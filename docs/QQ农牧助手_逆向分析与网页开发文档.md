# QQ农牧助手（QQHelper_1547.exe）逆向分析与网页端开发文档

> 分析对象：`C:\workspace\qqhelper\QQHelper_1547.exe`（SHA-256 `3a4b0fbd…d9c04a6`，1,966,080 字节，x86 PE32 GUI）
> 分析工具：REA 6.9.0（Ghidra 12.2 provider）+ capstone/unicorn 模拟执行 + pefile + 自研 TPF0/资源解析脚本 + Windows 原生运行截屏验证
> 文档版本：2026-12-06 · 第 2 版（逆向完成 + 网页端开发进行中，见 §12）

---

## 目录

- **0. 交付物与证据索引**
- **1. 软件概述**
- **2. 逆向方法与工具链**（2.1 加壳结构 / 2.2 unicorn 模拟 / 2.3 Ghidra 全量反编译 / 2.4 资源·DFM 解析 / 2.5 原生运行验证）
- **3. 技术栈与依赖**
- **4. 数据层**（4.1 Data.mdb / 4.2 配置文件 / 4.3 官方 XML / 4.4 运行时产物）
- **5. 网络层**（5.1 登录 / 5.2 农场 CGI / 5.3 牧场 CGI / 5.4 其它）
- **6. UI 清单（24 窗体）**（6.1 TMain 布局 / 6.2 组件库 / 6.3 右键菜单·托盘·定时器）
- **7. 功能详解**（7.1 登录 / 7.2 农场 / 7.3 牧场 / 7.4 鱼塘 / 7.5 偷取监控 / 7.6 好友 / 7.7 数据网格 / 7.8 商店 / 7.9 背包仓库 / 7.10 设置 / 7.11 系统 / 7.12 工具）
- **8. 运行模型（并发与循环）**
- **9. 网页端移植设计（Docker · 服务端挂机）**
- **10. 未决问题**
- **11. 附录：关键地址**
- **12. 开发进度（网页端）**

---

## 0. 交付物与证据索引

| 证据 | 路径 | 说明 |
|---|---|---|
| 解包后 PE | `QQHelper_unpacked.exe` | 用 unicorn 模拟 loader 解包后重建的 PE（5,521,408 字节，SHA-256 `6d528355…833f`），Ghidra 分析目标 |
| 解包段镜像 | `_unpacked2/{code,data,bss,idata,rsrc}.bin` | loader 导入解析**之前**的原始段内存镜像 |
| 解包段镜像（运行后） | `_unpacked/*.bin` + `image_flat.bin` | 程序运行到 RTL 初始化后的镜像 |
| 全量伪代码 | `_decomp/functions/*.c`（9,909 个）+ `_decomp/decompile-index.json`（10,504 函数） | `rea decompile-all` 输出 |
| 反汇编/模拟脚本 | `_un1.py _un2.py _un3.py _emu1/2/3.py _mkpe.py _dfm.py _strs.py _handlers.py` | capstone/unicorn/DFM 解析 |
| 资源树 | `_restree.txt`、`_dfmtree.txt`（24 窗体组件树） | 资源目录 + TPF0 DFM 全解析 |
| 字符串表 | `_names_ident.txt _names_cjk.txt _cjk_clean.txt _names_other.txt _strs_code_nul.txt` | CODE/DATA 段 NUL 终止串（GBK/UTF-16/标识符） |
| 运行截图 | `_shot1.png` | 原生运行原始 exe 的截屏（主窗体+登录框） |
| 导入/调用日志 | `_emu_log.txt _emu3_log.txt` | 597 次 GetProcAddress、24 次 GetModuleHandleA、loader 全流程 |

---

## 1. 软件概述

- **产品名**：QQ农牧助手（版本资源 `FileDescription/InternalName/ProductName = QQ农牧助手`，`FileVersion = 1.5.4.603`，`OriginalFilename = QQHelper.exe`，公司/版权 `www.QQHelper.net`）
- **关闭提示窗标题**：`QQ农牧餐三合一助手`（农场 + 牧场 + 鱼塘/蜂巢等"三合一"）
- **主窗体标题**（运行时）：`QQ农牧助手 V1.547 PID:…`（自带版本号与 PID）
- **本质**：Delphi VCL 桌面程序，**QQ 农场 + QQ 牧场 + 鱼塘/蜂巢/时光农场 的一体化挂机（idle）机器人**。通过 Indy HTTP 直接调用 QQ 农场/牧场 CGI 接口（`farm.*.qq.com/cgi-bin/cgi_farm_*`、`cgi_fish_*`、`mc.*.qq.com/cgi_buy_animal`），下载并解析 QQ 官方 XML 游戏数据（作物/动物/活动配置），用 ADO+Jet MDB 存本地数据，多线程轮询执行播种/收获/施肥/偷取/喂动物/签到/宝箱/潜艇等动作，并带完整设置体系、好友社交、商店/背包/仓库管理、自动升级器。
- **年代特征**：资源时间戳 2019-04；登录走 `ssl.ptlogin2.qq.com`（含扫码 ptqrlogin）；TWebBrowser=IE 内核；User-Agent 为 Chrome 76。

---

## 2. 逆向方法与工具链

### 2.1 加壳结构（为什么 Ghidra 直接分析只看到 23 个函数）

原始 PE 的 CODE 段熵值 8.000（压缩），`.rsrc` 同样压缩；入口点 `0x968001` 在 `.help` 段内 —— 这是一个**手写 loader**：

```
.help 段布局（VA）：
  968001  入口：pushad; call/pop EIP-dance ×2（取自身 EIP=0x968013、image base=0x400000，存 [968435]）
  96802F  jne 96839A（重入分支）
  968035  GetModuleHandleA("kernel32.dll") → [968426]
  96804F  GetProcAddress(hK32,"VirtualAlloc") → [968560]
  968060  GetProcAddress(hK32,"VirtualFree")  → [968564]
  96806F  jmp 96808A（island A：解包主循环）
  968071  字符串区（VirtualAlloc/VirtualFree/kernel32.dll/ExitProcess/user32.dll/MessageBoxA/wsprintfA/LOADER ERROR/…）
  968F5C  IAT（GetProcAddress/GetModuleHandleA/LoadLibraryA）
  968FAC  20 个导入描述符（loader 自用的 22 函数）
  969150  19 个 DLL 名 + 9692CA 19 个函数名（内嵌应用导入表名）
  96977E  版本资源；969ADD 清单 XML（DelphiApplication）
```

**解包表**（VA `0x96857C`，**8 字节记录**，0 终止）：

| 记录 | src VA | 展开尺寸 | 内容 |
|---|---|---|---|
| 0 | `0x401000`（CODE 压缩体） | `0x373400` | 程序代码+RTTI+字符串 |
| 1 | `0x775000`（DATA） | `0x12800` | 全局变量/RTL 数据 |
| 2 | `0x78E000`（.idata） | `0x3600` | 真正的 597 函数导入表 |
| 3 | `0x7CA468`（.rsrc 内） | `0x19D398` | Jet MDB 模板 + PNG + 24 个 DFM 窗体 |

**Island A（0x96808A）**：逐记录 `VirtualAlloc(0,0x1800)` 工作区 + `VirtualAlloc(0,size+0x10E)` 输出缓冲 → `call 0x96866C`（内含 0x968A28 位级 Huffman/自解压核心，58 路位累积循环）→ 在输出缓冲内扫描 `E8/E9` 字节做 rel32 重定位（`sub eax, ebx`）→ `rep movsd/movsb` 拷回 src VA（**就地展开**）→ `VirtualFree`。
**Island B（0x9681CE）**：应用重定位表（类型 1=word/2=word/3=dword 加法）→ 遍历展开后 `.idata`（0x14 字节描述符 ×23）→ 逐 thunk `GetModuleHandleA/LoadLibraryA/GetProcAddress` → 写 IAT 槽（**597 个导入**）。
**Island C（0x96839A）**：`popal; jne; mov eax,1; ret 0xC / push 0; ret` —— 正常收尾返回 OS 启动代码；错误路径走 wsprintfA+MessageBoxA("LOADER ERROR")+ExitProcess(-1)。

**程序真入口 = `0x773CC0`**（unicorn 模拟 + 反汇编双重确认）：
```
773CC0  push ebp; mov ebp,esp; mov ecx,12; (清零循环 push 0 ×24)
773CCF  push ecx/ebx/esi/edi; mov eax,0x7731E0（异常表）; call 0x407AB0（RTL 初始化）
773CDD  SEH 链：xor eax; push 0x774268; push fs:[0]; mov fs:[0],esp; …
```

### 2.2 模拟执行验证（unicorn）

`_emu3.py`：映射整幅镜像 + 栈 + stub 区 + 堆（bump 分配）+ 0 页（FS/TLS）+ sentinel；IAT 打 stdcall stub；从 0x968001 执行到程序 RTL 初始化（`GetKeyboardType/GetCommandLineA/GetStartupInfoA` 被调用），共 2.29 亿指令。由此得到 `_unpacked2/*` 干净段镜像，并用 `_mkpe.py` 重建 `QQHelper_unpacked.exe`（段表/入口/导入目录修正）。

### 2.3 Ghidra 全量反编译

`rea decompile-all QQHelper_unpacked.exe --output _decomp`：**10,504 函数（9,909 写入 + 595 外部），0 失败**。Delphi 无符号表 → 全部 `FUN_*` 命名；功能定位靠：字符串交叉引用 + DFM 事件名 + RTTI 类名 + VMT。

### 2.4 资源/DFM 解析

`.rsrc` 前 0x3468 字节为未压缩资源目录（CURSOR×8/ICON×4/GROUP_ICON×7/FONT×129/VERSION/STRING），rec3 展开区内含 **24 个 TPF0 DFM**（自 0x8371F0 起连续）+ Jet MDB 头（`Standard Jet DB`）+ PNG。自研解析器 `_dfm.py` 实现 TPF0 语法：`object := [len]类名 [len]实例名 属性表(00终止) 子组件表(00终止)`；值标记 `02`=i8、`03`=i16、`06`=ANSI 串、`07`=符号/事件引用、`08/09`=True/False、`0A`=二进制块(u32 长)、`0B`=集合(00 终止)、`0E`=集合/面板、`12`=宽串(u32 字符数+UTF-16)、`14`=UTF-8 串(u32 字节长)。产出 `_dfmtree.txt`（4,446 行组件树）。

### 2.5 原生运行验证

Windows 主机直接 `Start-Process QQHelper_1547.exe`：主窗体（工具栏 5 按钮 + "打赏助手"横幅 Image1 + 页签 + FarmList + 状态栏）+ 登录框（QQ号码/QQ密码/记住/品红 NOV 提示/农场·牧场勾选/登录后自动）—— 与 DFM 完全吻合（`_shot1.png`）。

---

## 3. 技术栈与依赖

| 层 | 组件 | 证据 |
|---|---|---|
| UI 框架 | Delphi VCL（ TForm/TPageControl/TListView/TRichEdit/THotKey/TWebBrowser…） | DFM 树、597 导入 |
| 皮肤 | **TsSkinProvider**（"Ts*" 组件族：TsPanel/TsLabel/TsButton/TsCheckBox/TsComboBox/TsListView/TsSpeedButton/TsStatusBar/TsPageControl/TsTabSheet/TsSpinEdit/TsEdit/TsWebLabel/TsBitBtn/TsColorsPanel/TsMonthCalendar/TsCurrencyEdit/TsMaskEdit/TsDragBar/TsAlphaImageList/TsGroupBox）+ AlphaControls 支持串 | `"TsSkinProvider component may be used with forms only!"`、`"contact the AlphaControls support"` |
| 工具栏定制 | **Raize/RemoteWareZ**：TRzFrmCustomizeToolbar/TRzButton/TRzLabel | DFM |
| 自动升级 | **TauAutoUpgrader**：TauAutoUpgraderPasswordForm/UpgradeMessageForm/WizardForm + TauHTTP* RTTI | DFM + 字符串 |
| HTTP | **Indy**（TIdHTTP/TIdHTTPRequest/TIdHTTPResponse/TIdHTTPHeaderInfo/TIdMetaHTTPEquiv）+ wininet.dll 导入 | RTTI 串 + 导入表 |
| TLS/加密 | **OpenSSL**（TLSv1_1/1_2 method、EVP_DigestUpdate） | 字符串 |
| 数据库 | **ADO 晚期绑定 + Jet 4.0 MDB**（TADOConnection/TCustomADODataSet/ADODB；`Provider=Microsoft.Jet.OLEDB.4.0;Password="";Data Source=…\Data.mdb;Persist Security Info=True`；`JRO.JetEngine` 压缩） | 字符串 + CoInitialize |
| XML | **NativeXml** + TsdXmlParser | RTTI 串 |
| 内嵌网页 | TWebBrowser×3（WebBrowser_JS 登录用隐藏 0×0、TipsWB 提示页、登录框内） | DFM |
| 并发 | CreateThread（农场登录线程/牧场登录线程/监控线程）、TTimer×3（含 500ms `Timer_login`）、MCRestTimer | 导入 + DFM + 字符串"农场登录线程错误/牧场登录线程错误" |
| 日志 | RTF：`\农场日志.rtf`、`\牧场日志.rtf` | 字符串 |
| 配置 | `Options.dat`、`setting.dat`、`user.dat`(+`.cnt`)、`temp.dat`；"配置文件损坏，正在从备份恢复/重新初始化" | 字符串 |
| 更新服务器 | `http://dl.qqfarmer.com.cn/`、`http://down.qqfarmer.com.cn/`；"检测到新版本！助手将关闭，请重开升级！" | 字符串 |

---

## 4. 数据层

### 4.1 Data.mdb（Jet 4.0）

- 内嵌模板：rec3 展开区开头 `Standard Jet DB` + "4.0" 头。
- 已见 SQL（CODE 字符串）：
  - `SELECT * FROM Animals WHERE uId=… ORDER BY sId`、`DELETE * FROM Animals WHERE uId=…`
  - `SELECT * FROM Lands WHERE uId=… ORDER BY LandID`、`DELETE * FROM Lands WHERE uId=…`
- 语义：**按 QQ 号（uId）缓存动物表、土地表**（作物/好友等其余数据在内存/其它结构）。
- 维护：`JRO.JetEngine` 压缩（"数据库压缩错误"）、损坏恢复逻辑。

### 4.2 配置文件

`Options.dat`（选项）、`setting.dat`（设置）、`user.dat`/`user.dat.cnt`（账号/计数）、`temp.dat`（临时）。损坏时"从备份恢复/重新初始化配置"。

### 4.3 官方 XML 游戏数据（下载并解析）

- `appimg.qq.com/happyfarm/data/{crop_data,load_main,data_zh_CN,activityConfig,addon,others}.xml`（农场作物/主数据/语言/活动/插件/其它）
- `appimg.qq.com/mc/data/{animal,mcini_qzone}.xml`（牧场动物）
- `http://%s/xml/{NCaddon,NCdata_zh_CN,NCload_main,animal,crop,other,encrypt.js,UCConfig.json,activity,mcini_qzone}.xml`（按区服 `%s`）
- 用途：种子/作物/动物属性、活动配置、加密脚本（encrypt.js → 发包签名）。

### 4.4 原软件运行时产物（原生运行截屏时落在 exe 同目录 —— 忠实度金矿）

| 产物 | 内容 |
|---|---|
| `xml/`（13 文件） | activity.xml / animal.xml(1.16MB) / **crop.xml(2.66MB)** / **encrypt.js(17.8KB 发包签名)** / **libeay32.dll+ssleay32.dll（OpenSSL 运行时释放）** / mcini_qzone.xml / NCaddon.xml / **NCdata_zh_CN.xml(4.93MB)** / NCload_main.xml / other.xml / **UCConfig.json(788KB kubi 配置)** |
| `xml/NCdata_zh_CN.xml` | 内嵌 JSON 对象：**id→name（3885 条作物/装扮中文名）+ cropGrow 阶段时长 + nextText 阶段文字（种子,发芽,小叶子,大叶子,初熟,成熟）+ lv/qd/sr/harvestNum** —— 名称与阶段文案来源（网页端提取为 `cropNames.ts`） |
| `user.dat` / `.tmp` | **zlib 流**：`t=<服务器时间因子>,LoginCnt=2`（登录计数+时间） |
| `user.dat.cnt` | INI：`[svrls] s=YWQucXFmYXJtZXIuY29tLmNu` = base64(**ad.qqfarmer.com.cn**) 服务器列表 |
| `官方网站.url` / `?.url` | www.qqhelper.net/?lnk 与 /faq.html（关于/反馈链接） |
| `xml/encrypt.js` | **CGI 签名套件**：MD5（`$.Encryption.md5`）+ TEA + RSA（1024 位公钥 `e=0x10001`）+ 变形 base64（`/`→`-`、`+`→`*`、`=`→`_`）；`getEncryption(a,b,c)`/`getRSAEncryption`/`uin2hex`。网页端移植时按真账号回包校准哪些参数需签名 |
| `debug.log` | 空（调试开关未开） |

---

## 5. 网络层

### 5.1 登录（ssl.ptlogin2.qq.com）

- 密码登录：`https://ssl.ptlogin2.qq.com/login?u=%s&verifycode=%s&pt_vcode_v1=%d&pt_verifysession_v1=%s&p=%s&pt_…`（验证码图片 + "读取验证码"LoginTips 面板；`VCodeEdtKeyPress/ChangeVClick` 重试）
- 扫码登录：`ptqrlogin?u1=…&ptqrtoken=…`（QR_Image + QRScanTip + QRWarning；"扫码登录已升级【不掉线】授权后的帐号显示在列表中，授权后无需每次扫码，选中列表直接点登录"）
- 快速登录：SpeedLoginList（列：QQ/昵称；OnDblClick=SpeedLoginListDblClick）
- 登录成功跳转：`qzs.qzone.qq.com/qzone/v5/loginsucc.html?para=izone`、`appbase.qzone.qq.com/…appbase_run_unity.cgi?appid=353…`
- 失败处理："登录超时，请重新登录"、"被腾讯限制登录，暂时无法进入网页版 30分钟后再尝试"、"帐号或密码不正确"、"由于长期未登录，此帐号已被回收"、`aq.qq.com/007`（安全）
- 登录轮询：`Timer_login`（500ms，Timer_loginTimer）+ 隐藏 WebBrowser_JS。

### 5.2 农场 CGI（farm.%s.qq.com / farm.qzone.qq.com，`/cgi-bin/`）

`cgi_farm_buyseed`（?mod=repertory&act=buySeed）、`cgi_farm_gettools?mod=usertool&act=getTools`、`cgi_farm_getuserseed?mod=repertory&act=getUserSeed`、`cgi_farm_reclaim`、`cgi_farm_reclaimpay`、`cgi_farm_seed_list`、`cgi_farm_seed_sell`、`cgi_farm_upgrade`、`cgi_farm_upgrade_black/_gold_land/_lan/_zi/_newblack`（黑/金/蓝/紫晶/新黑土地升级）、`cgi_farm_buy_tools`、`cgi_farm_buyitem`、`cgi_farm_getallinfo?mod=chat&act=getAllInfo`、`cgi_farm_getpackage`、`cgi_farm_money_coupon_change`、`cgi_farm_set_lock`、`cgi_farm_shop?mod=item&act=shop`、`cgi_farm_show_useritems?mod=item&act=getUserItems`、`cgi_farm_task_accept/update?mod=task`、`cgi_fish_buy/_register/_rep_lock/_sale/_unlock/_user_rep`（鱼塘）。

### 5.3 牧场 CGI

`mc.%s.qq.com/cgi-bin/cgi_buy_animal` 等（+ 字符串"牧场发包错误"表明独立发包通道）。

### 5.4 其它

- User-Agent（base64 存储）：`Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/76.0.3809.87 Safari/537.36`
- "服务器时间校对/自动校验服务器时间/服务器时间：" —— 以服务器时间为准计算成熟倒计时。
- 操作频率保护："农场操作频率过快，请检查设置/警告：…防降级自动退出农场"、"牧场操作频率过快…"。

---

## 6. UI 清单（24 窗体）

| # | 类 / 实例 | 尺寸 | 标题 | 作用 |
|---|---|---|---|---|
| 1 | TMain / Main | 706×604 | （系统菜单+最小化） | **主窗体**：NC 农场页 + MC 牧场页 + FarmFishHivePage（菜地/时光/鱼塘/蜂巢） |
| 2 | TLogin / Login | 292×297 | 登录 | 普通登录(QQ号/密码/清除/记住/读取验证码)+快速登录(SpeedLoginList)+扫码登录(QR_Image)；AutoWork"登录后自动工作"、NC 农场、MC 牧场勾选 |
| 3 | TChat / Chat | 659×495 | 互加好友 | ChatBox 列表（Hint"双击添加好友"，列含"信息"）+ MyInfo"我的信息："+ **SendBtn"发送(5秒一次)"** + **NoticeBox"(TMemo)"说明你可能无法与互加好友平台连接 或者服务器正在维护"** + **ALive"接收"** + **ClearBtn"清空"** |
| 4 | THotKeyForm / HotKeyForm | 273×111 | 设置老板键 | THotKey 控件（Ctrl/Alt 修饰）+ OKBtn |
| 5 | TCloseTipsFrm / CloseTipsFrm | 375×125 | QQ农牧餐三合一助手 | "距离自动关机还剩 %d 秒" + 立即关机/取消关机 + Timer 倒计时 |
| 6 | TTipsForm / TipsForm | 300×390 | — | TipsWB（TWebBrowser 全客户区）+ ApplicationEvents + Timer_login(500ms) |
| 7 | TWebForm / WebForm | 307×158 | 网页版 | 验证码读取：VCodeImg + VCodeEdt + "验证码读取中"/重试 + 确定/取消 |
| 8 | TNCOptionForm / NCOptionForm | 675×465 | 农场设置 | 见 §7.10 |
| 9 | TMCOptionForm / MCOptionForm | 538×575 | 牧场设置 | 见 §7.10 |
| 10 | TNCShopForm / NCShopForm | 637×457 | 农场商店 | ShopPages：普通种子(NormalViews+NormalBuy)/红钻种子(RedViews)…；列可排序 |
| 11 | TMCShopForm / MCShopForm | 557×441 | 牧场商店 | WoAnimal 窝养动物(WoAnimalView+WoBuyBtn)/PeAnimal 棚养动物 |
| 12 | TMyBags / MyBags | 480×405 | 我的背包（农场） | 我的种子(MySeedsViews+全选/反选/卖出/刷新/锁种植/锁出售+总价)/我的鱼苗(Fishes+刷新)/我的工具(ToolsViews+BuyTools)/我的鱼具(FishsToolViews) |
| 13 | TMyMCBags / MyMCBags | 593×466 | 我的背包（牧场） | 我的幼崽(MyBagViews+全选/反选+选定总价)… |
| 14 | TMyStorage / MyStorage | — | 我的仓库（农场） | 作物/成鱼/副产品/加工坊成品 出售（"锁定的无法卖出"） |
| 15 | TMyMCStorage / MyMCStorage | — | 我的仓库（牧场） | 幼崽/副产品 半价回收等 |
| 16 | TAboutForm / AboutForm | 381×129 | 关于 | 图标 + VersionText + Label_Law（"本软件仅供学习交流之用…"）+ 官方网站 www.qqhelper.net（TsWebLabel，URL 点击） |
| 17-19 | TauAutoUpgrader{Password,UpgradeMessage,Wizard}Form | — | — | 自动升级：密码/升级确认（自动升级·退出）/向导（下载进度、速率、剩余时间） |
| 20 | TPathDialogForm / PathDialogForm | — | Select directory | 目录选择（FileURL + ShellTreeView + OpenBtn） |
| 21 | TRzFrmCustomizeToolbar | — | Customize Toolbar | 工具栏定制（Raize） |
| 22 | TsCalcForm / sCalcForm | — | Calculator | 内置计算器（0-9 +−×÷ % sqrt MR/MS/MP/M+ ± =，DragBar 拖动） |
| 23 | TsColorDialogForm / sColorDialogForm | 532×385 | Color | 调色板（MainPal/AddPal + Hex/Decimal 编辑 + OK/Cancel） |
| 24 | TsPopupCalendar / sPopupCalendar | 189×132 | Mgn | 月历弹出（Copy/Paste/OK/Cancel 菜单） |

### 6.1 TMain 布局（核心）

- **NCTopPanel 工具栏**：NCLoginBtn"登录"(Hint 登录QQ农场) / NCBag"背包"(我的物品) / NCStorage"仓库"(我的仓库) / NCShop"商店"(查看商店) / NCOption"设置"(农场设置) —— 均 TsSpeedButton + ImageIndex（MainUI 图列）；**Image1** 230×50 横幅（"打赏助手"，OnClick/Image1MouseMove）。
- **NC 页状态栏**：NCTodayExpL/R"经验："（Hint 收获+帮忙，OnClick=NCTodayExpRClick）、NCTodayMoneyL/R"金币："（Hint 收获+偷取）、NCTodayDQL/R"点券："（Hint 收获+偷取）、BBSNCText（TsWebLabel 链接）。
- **NCBottomLog**：NCLog（TRichEdit，垂直滚动条）= 农场日志。
- **NCBStatusBar**：NCUserNameL/NCUserName、NCLevelL/NCLevel、NCMoneyL/NCMoney、NCExpText"0/0"、RPTextL/RPText"点券："、isHungryL/isHungry"狗粮："、DogL/Dog"狗狗："、NCLeftInfo。
- **FarmFishHivePage**（327×287，OnChange=FarmFishHivePageChange）：**FarmPage"菜地"**（FarmList：vsReport、11 列、FarmMenu 右键、排序+自绘 FarmListCustomDrawItem；列=编号/作物名称/等级/季/成熟计时）/ **FarmTimePage"时光"**（FarmTimeList 同构）/ **FishPage"鱼塘"**（Pearl"珍珠："/FishPearl"抽奖倒计时："/NewPoolLvel"等级："/Mussle"珍珠蚌计时：+ **FishList** 列=编号/鱼苗名称/成熟计时）/ 蜂巢页（"蜂巢…倒计时："标签）/ **NC20Page"常规"**（TsTabSheet+列表；caption 已恢复="常规"）。
- **MC 页**（松散扫描恢复）：MCTopPanel（MCLoginBtn/MCBag/MCStorage/MCShop/MCOption + 各自 Click）、**MCStartStopBtn"开始工作"**、MCRest/MCRestTimer（休息）、MCRefresh"刷新数据"、**MCFRe Hint"检查小手列表" Caption"检查"**、**MCFriendList（列=昵称/等级/赶产倒计时；Hint"右键菜单更精彩"；OnClick/OnColumnClick/OnCompare/OnCustomDrawItem）**、MCSearch/MCSearchEdt/MCSearchFriendList（好友搜索）、MCScanOver/MCScanProcessBar（扫描进度）、MCExpBar/MCExpText、MCProcessL/MCProcessText、MCLog/MCBottomLog、MCTStatusBar/MCBStatusBar（**操作次数：/在线时间：/服务器时间：/昵称：/金币：/等级：/工资：isWorkOff/猎人：Hunter/牧草：**）、MCLeftInfo/MCRightInfo/MCPanel/MCShowTimeStyle/MCTimer/MCBtn。
- **TipsPanel/PanelTips**：TipsText"→请稍候←" + TipsProgress（Max=12）—— 启动/同步进度提示。

### 6.2 组件库（"Ts*"= TsSkin 皮肤包）

TsPanel/TsLabel/TsButton/TsCheckBox/TsComboBox/TsEdit/TsSpinEdit/TsListView/TsSpeedButton/TsStatusBar/TsPageControl/TsTabSheet/TsWebLabel/TsBitBtn/TsColorsPanel/TsMonthCalendar/TsCurrencyEdit/TsMaskEdit/TsDragBar/TsAlphaImageList/TsGroupBox —— 全部带 `SkinData.SkinSection`（PANEL/CHECKBOX/EDIT/COMBOX→COMBOBOX/BUTTON/SPEEDBUTTON/STATUSBAR/PAGECONTROL/TOOLBAR/DRAGBAR…）与 `SkinData.SkinSection/CustomColor/CustomFont`，即**整站换肤**。另有 `TsSkinManager`（SkinDirectory/SkinInfo 皮肤目录）与 AlphaControls 支持串。

### 6.3 右键菜单 / 托盘 / 附加定时器（DFM 松散扫描恢复）

| 菜单 | 项（OnClick 处理器） |
|---|---|
| **TrayMenu**（托盘） | 最小化 / 显示 / 退出 |
| **WhiteMenu**（好友白名单） | 加入白名单 / 从白名单去除 / 给好友加满牧草 / 加入祝福(加工次数)名单 / … |
| **FarmMenu**（菜地） | 翻地 / 翻地刷经验 / … |
| **PastureMenu**（牧场动物） | 捐赠 / 捐赠刷经验 / … |
| **FishMenu**（鱼塘） | 捞取 / … |
| **OrderMenu**（订单） | 提交订单 / 刷新订单 / 使用刷新卡 |
| **QTOrderMenu** | 刷新订单 |
| **FuseMenu**（合成） | 合成 / 刷新 |
| **XTMenu**（小摊） | 打广告 / 下架 |
| **BirdMenu**（飞鸟） | 升级飞鸟 |
| **SpriteMenu**（动物/精灵） | 使用精灵药水×10 / ×100 / ×500 |
| **MagicPoolMenu**（魔法池） | 洗练到任意一项为0 / 把所有项都洗到0 |
| 应用菜单 | 打开助手所在目录 / 重启助手 / 新开助手 / 老板键 / 问题反馈 |

附加组件/定时器：**TNMPing**（Indy ping，OnHostUnreachable/OnTimeOut —— 服务器可达性）、**TIdAntiFreeze**、**TTimer MyRefresh**、**TTimer CheckTime**、**TTimer TimerCheckUpdate**（升级检查）、**TApplicationEvents.OnException**（全局异常）、**Shell_NotifyIconA**（托盘图标）。

网页端对应：行右键菜单 = 通用 CtxMenu 组件（FarmMenu/PastureMenu/SpriteMenu 已接）；托盘 = 浏览器通知（可选）；TNMPing = 后端心跳；CheckTime = 服务器时间校对。

---

## 7. 功能详解（行为 + 实现）

### 7.1 登录与账号

- 三通道：密码+验证码（ptlogin2 login）、扫码（ptqrlogin，授权后入 SpeedLoginList 免扫码）、快速登录（列表双击）。
- "记住"RememberCheck；QQEdt 为 combobox（历史账号）；"清除"ClearTextClick。
- 登录后选择：**AutoWork"登录后自动工作"**（"您选择了登陆不自动工作，请手动点击'开始工作'"）、NC 农场、MC 牧场 三个勾选。
- 会话保持："被腾讯限制登录…30分钟后再尝试"、"重新登录农场"、"登录超时"、掉线防护 = **每 N 分钟刷新我的农场/牧场（防掉线）**（RefreshMyFarm/RefreshMyPasture + SpinEdit 默认 30，上限 120/30）。

### 7.2 农场自动化（NC）

设置项（TNCOptionForm，全部 TsCheckBox/TsSpinEdit/TsComboBox）：

- **普通农地 GroupBox_Farm**：RefreshMyFarm"每[N]分钟刷新我的农场（防掉线）"；MyHelp；土地类型开关 OpenLand/OpenRedLand(红)/OpenBlackLand(黑)/OpenGlodLand(金)/OpenPurpleLand(紫晶)/OpenBlueLand(蓝晶)/OpenBlackGoldLand(黑晶)/OpenVIPLand(VIP土地)；**施肥规则** AutoToolCmb（不施肥/普通化肥/高级化肥…）+ NCToolFirst"优先施肥" FirstToolBox；**鱼食规则** AutoFishToolCmb（不喂食…）+ AutoFishTool；**自动升**（级）AutoUpgradeText；**AutoFreshExpOnly"挖地后刷经验(刷完按设置播种)"**；**AutoFreshExp"每天自动刷经验（最后一块地只种牧草）"**；**NOHarvest"延迟[N]分钟收获(适合小号)"**（1..2880，默认 30）。
- **许愿树 GroupBox_WishTree**：WishGiftBox"优先化肥/高级化肥/…"；NOMakeWish"不许愿"；NOToSelfWish"不给自己许愿"；NOAllStars"不摘星"；WishPoolEdt"优先许愿余下进阶/…"。运行行为："给【%s】的农场许愿树祝福 金币+%d 自家许愿树(%d级)成长值%d/%d"、"在许愿树收获愿望/摘星成功"、"祝福进阶许愿树成功 许愿星-"。
- **蜂巢 GroupBox_Hive**：AutoHiveUpgrade"升级蜂巢到[N]级"(默认 2，上限 25)；AutoFeedHive"自动喂"；NOPayFeed"付费喂"；NOPayFeedButFree"只喂免费的"；AutoSellHoneyBox"保留/卖出"。运行："自动用花粉喂养蜜蜂,缩短…分钟 花粉-"/"金币不足以喂养蜜蜂"/"在蜂巢收获[蜂蜜]×"/"自动出售蜂蜜×"。
- 运行期动作（字符串证据）：播种（"]号地播种失败：未打钩自动播种/种子信息无效/颜色土地不匹配/无法购买"）、**铲地**（"正在挖[%d级]地 坐标：(%d) 镐头：%d"、"铲地获得种子概率/节气点"）、**浇水/除草/偷菜/偷取/帮忙**、**节气种子**（雨水/春分/谷雨/小满/芒种/小暑/大暑/白露/秋分/小雪/大雪/小寒/大寒 + "节气种子偷取已到上限"）、**种子精华提取**（"您还没设置种子精华要提取什么，请指定种子"、"开始提取种子精华 消耗["）、**种子合成**（"种子合成成功"/"刷新合成种子列表成功 点券-200"）、**加工坊**（"在加工坊收获[%s]×%d 点券+%d 额外收获+%d"、"购买秘方"、"升级加工坊[N]级"、"接收[%s]送的加工次数并回赠"、"根据订单等级确认需要升级加工坊"）、**小摊**（"%d号货架上架/下架/打广告/出售/升级"、"在%s小摊购买"、"领取小摊NPC完成奖励"、"给老伯和小妞"）、**魔法池**（开地/播种/收获/拾取奖励/魔法土地升级/贵族每日礼包/神奇绿液）、**魔法竞技场**（每日/上月奖励、上阵/下阵/挑战/匹配/晶石兑换）、**家族**（签到+1/个人贡献+10、任务领奖、商店兑换仙币、申请审批、踢不活跃成员、摇钱树）、**通天塔**（开地/小喽啰/BOSS/宝箱/上阵槽位/上楼/下降5层/低于6层关闭省体力）、**深海探险**（潜艇出发/返航/深度/解锁、订单提交/刷新、燃油/扳手、初/中/高/超级零件、"自动给%s号潜艇升级并加深度到…最大等级:%d 最大深度:%d"）、**宝箱/挖掘**（初/中/高级宝箱坐标+开启秒数 60/150/300）、**签到**（每日/连续/黄钻/每月签到板/手机农场/手机牧场/QQ闹钟应用奖励/大转轮）、**福袋**（一般/银/金福袋"打开%s获得%s"）、**订单**（"订单]成功 奖励大暴击["、"今日订单(含特殊):"）、**等级评估**（"[土地:%s]+[作物:%s]+[鱼:%s]+[装饰:%s%%]+[狗:%s%%]=[总分:%s]"、村/区/市/省/国/洲级）、**点券商店**（鱼苗/种子/高速化肥礼包/高级鱼食礼包、"VIP用户才能购买"）、**阳光商店/节气点/阳光值**、**时光农场**（开垦[N]号土地 银子-、播种、施肥监控、收获监控、"时光农场加成土地今日无法成熟，所以时光种子种在其他土地"、NPC答题、时光庭院：访客任务/房间奖励/供奉/小摊/情谊录/退房/每周口令/神铸灵宝/玄元种子排行榜/补领体力溢出）。

### 7.3 牧场自动化（MC）

设置项（TMCOptionForm）：

- **我的牧场 MyPasture**：RefreshMyPasture"每[N]分钟刷新我的牧场（防掉线）"(30..120)；MyHelp"自动打蚊子和收集便便"；MyPost"赶动物生产"；UpWo"自动升级窝"/UpPe"自动升级棚"；AutoBuyFood"当牧草小于[N]棵时加满"(10..6600, 步长 10, 默认 100)+AutoBuy"牧草不足花钱购买"；UseTool"可赶产前智能喂罐头立即赶产收获"；AutoFreshExp"每天自动刷经验（窝动物刷肉鸡）"；AutoFreshExpOnly"收获动物后刷经验(刷完按设置放养)"；CloseLoginSign"关闭自动签到"；NOHarvest"延迟[N]分钟收获副产品(适合小号)"；NOMCFullBag"不开福袋"；AutoXunBao"自动寻宝"。
- **好友牧场 FriendPasture**：HelpScan"[N]分钟刷新可偷、可打蚊子列表（小手）"；FriendHelp"自动打蚊子和收集便便"；LowLevel"不扫描等级低于[N]级的好友"；ScroungeDelay"偷取延时[N]至[M]毫秒"；FriendPost/FullPost/AutoFeed/NoScrounge/ScroungeDelayH/isHunter/HelpScanEdt。
- **动物选择**：Animals/HouseWo/WoAnimal/**WoAnimalsView**（TsListView，OnSelectItem=WoAnimalsViewSelectItem）+ 策略单选 **WoBag/WoBagFirst/TopLevelWoAnimal/TopMoneyWoAnimal/TopExpWoAnimal**；HousePe/PeAnimal/**PeAnimalsView**（PeAnimalsViewSelectItem）—— 窝/棚分列，按 背包优先/等级/金钱/经验 选放养动物。
- 运行期动作：**放养/收获动物**（"喂养[%s]成功 %s-1"、"收获[%s]副产品成功 %s×%d 金钻+%d 经验+%d"、"在【%s】的饲养大厅 抚摸[%s]成功 牧草+100"、"牧场VIP免费加速高级动物成功"）、**幼崽**（"您还没设置窝放养什么，请指定幼崽"/棚、"出售背包中的幼崽吗"、"半价回收仓库中的全部幼崽"）、**饲料/罐头/牧草**（"购买[%s]饲料×%d 点券-%d/金币-%d"、"购买[普通罐头]×5 金钻-400"、"购买饲养大厅饲料失败…请卖出仓库动物后再刷新"、"当前金钱不足以购买牧草"）、**科研**（"开始科研["、"收获所有窝内/棚内科研动物"）、**图鉴**（"您选择了[点亮图鉴]或[点亮3星]，正在放养[未点亮]或[未3星]幼崽"、"领取动物点亮奖励 经验+20"、"领取动物(★★★)奖励 经验+20"、"领取图鉴系列点亮奖励 金币+1000"）、**飞鸟**（"派遣飞鸟 去觅食 金币-"、"在栖息大树收获[%s]%s(%d级) %s+%d 精力值+%d"、"飞鸟神羽+"、"购买[羽毛碎片]×%d 金钻-%d"、"请求最高级飞鸟协助成功"、"升级栖息大树成功"、"无法升级好友协助的飞鸟"、"升级该飞鸟需要：飞鸟神羽×%d 金钻×%d"）、**比赛/玩耍/天赋**（"与[%s]玩耍 %s (小:%d 中:%d 大:%d)"、"比赛成功 分数:%d 金币+%d 金钻+%d 花园经验+%d 玩具+%d"、"给[%s]使用精灵药水×%d 经验+%d"、"购买精灵玩具(小)"）、**守卫洗练**（"给守卫[%s]使用%s×%d 经验+%d 等级:%d"、"该守卫已经有一项为0，不建议再洗"）、**签到/VIP/黄钻**（"今日签到成功，领取[/连续[N]天，并额外领取签到奖励"、"今日黄钻签到成功"、"领取牧场VIP每日特权奖励/每日礼包"、"领取牧场黄钻每日奖励"、"手机牧场签到成功"、"领取牧场每日QQ闹钟应用奖励"）、**潜水艇**（同农场深海探险）、**金钻/金钻窝/金钻棚**、**偷取/小手**（"牧场收获监控错误"、"开始分析可偷、可拍蚊子收便便列表（小手）"、"牧场UI小手检查错误"）、**罢工**（"罢工(可能金币或点券不足)"/"罢工(可能金币、点券或金钻不足)"）。

### 7.4 鱼塘

开启鱼塘、解锁鱼/鱼苗（"解锁鱼失败（资金或水晶不足）"）、喂鱼食（"对自己渔场第[N]号鱼喂鱼食["）、鱼苗选择策略（"您选择了[背包优先饲养]。自动为您饲养背包鱼苗["、"从商店购买最赚点券的鱼苗"）、**配对**（"公鱼/母鱼"、"%s配对成功 获得%s"、"%s配对成功并获得奖励"）、**碎片组合**（"碎片组合成功 获得%s"）、**免费抽奖**（"鱼塘免费抽奖成功 获得%s"）、**珍珠蚌**（"在珍珠蚌 收获珍珠+%d"、"购买珍珠蚌普通食物×1 点券-300"、"喂养珍珠蚌"）、**营养液**（红/黄/白、"鱼塘商店兑换成功：黄色营养液+1 珍珠-50"）、鱼塘升级（"鱼塘升级成功 消耗%s"）、鱼塘商店兑换、偷鱼上限（"今天偷鱼的次数已达到上限，现在只监控自己鱼塘收获"）。

### 7.5 偷取与监控（"小手"机制）

- "开始分析所有好友" → 逐好友农场/渔场扫描可偷/可拍蚊子/可收便便（**UI 小手图标列表**）→ "农场小手列表错误/牧场小手列表错误"。
- 监控线程群（错误串即线程名）：农场许愿树监控1/2、农场蜂巢监控、农场种子精华监控、农场小摊监控、农场鱼塘监控、农场潜艇监控、农场施肥监控1/2/3/11、时光农场施肥/收获监控、农场收获监控、渔场收获监控、农场偷取监控1、渔场偷取监控2、牧场偷取监控、牧场罐头监控、牧场收获监控、金猪。
- "监控中……"、"监控超时:"、"农场刷新倒计时错误/牧场刷新倒计时错误"。
- 好友过滤：等级低于 N 不扫描；偷取延时区间（毫秒）防封；白名单/祝福/送礼名单（"将清空白名单好友，是否继续？"、"将添加所有空间好友到白名单"、"将清祝福名单"、"将清送礼名单"、"将清空白名单好友"）。

### 7.6 好友与社交

- **互加好友** TChat：ChatBox 列表双击添加；"好友达到腾讯规定最大数量1500个"；"删除好友["；"】的农场/】的渔场"。
- 自动通过加好友请求（"【设置】【基础设置】【好友增删】未勾选【自动通过加好友请求】"）。
- 好友数据入 MDB/内存（FarmList/FriendList 展示；"[%s] 已经%d天没有收种农场了"、"因数据异常正在重新读取[%s]的农场"）。
- 帮忙：NCTodayExpR Hint"收获+帮忙"（给好友供作物/喂动物）；"在好友[%s]农场遇到无法识别种子，请重开助手同步数据识别"。

### 7.7 数据网格（11 个 TsListView）

SpeedLoginList×2（登录账号）、FarmList（菜地：地块/作物/状态/倒计时…11 列，FarmMenu 右键，列排序+自绘）、FarmTimeList（时光）、Fishes（鱼苗）、WoAnimalsView/PeAnimalsView（窝/棚动物）、MySeedsViews（我的种子：MultiSelect+锁）、MyBagViews（幼崽）、MyProductViews/MyCropsViews（仓库作物/副产品）、NormalViews/RedViews（商店种子）。公共行为：`ListView_ViewColumnClick/ListView_ViewCompare`（点列排序）、`FarmListCustomDrawItem`（自绘行）、`MySeedsViewsClick/MouseUp`（选择+总价）。

### 7.8 商店

- 农场商店：普通种子/红钻种子/点券种子/VIP 种子分页；列可排序；NormalBuy"购买"；"确定要大量购买吗？"/"大量购入容易封号，确定要继续购买吗？"/"当前金币不足！"；黄钻/VIP 专属种子校验（"您设置了黄钻种子，购买失败。请确认您是否开通黄钻"/"VIP用户才能购买"）。
- 牧场商店：窝养动物/棚养动物分页 + WoBuyBtn"购买"；"购买动物失败（金币或金钻不足）…"。
- 背包内：卖出（"您确定要出售背包中的种子吗？"/"卖出种子后只能花金币购买种子，是否继续？"/"种子若上锁，则无法用于播种"/"您确定要出售仓库中的作物吗(锁定的无法卖出)？"/成鱼/加工坊成品/副产品/幼崽）、锁（种植/出售）、全选/反选、刷新（"刷新列表将消耗 200点券！"）、"与老伯小妞收购相同"。

### 7.9 背包 / 仓库

见 §6 表 12-15。要点：选定总价实时计算（MoneyText/Money）、锁标记（锁种植=不播种、锁出售=不卖出）、半价回收、仓库分类（作物/成鱼/副产品/加工坊成品/幼崽）。

### 7.10 设置体系

- 农场设置/牧场设置两窗体（§7.2/§7.3 全清单）+ **ReSetAll"还原默认设置"**（ReSetAllClick/reAllClick）+ "确实要还原默认设置吗？"。
- 热键：老板键（THotKeyForm）。
- 皮肤/颜色/日历/计算器/工具栏定制（工具组件）。
- 配置落盘：setting.dat/Options.dat + 备份恢复。

### 7.11 系统特性

- **自动关机/退出**：CloseTipsFrm 倒计时"距离自动关机还剩%d秒"/"距离[自动退出]还剩%d秒" + 立即关机/取消。
- **自动升级**：TauAutoUpgrader（检查 qqfarmer.com.cn → 密码保护升级 → 向导下载 → "检测到新版本！助手将关闭，请重开升级！"）。
- **服务器时间**：自动校验/校对（倒计时全按服务器时间）。
- **安全模式**："安全模式不监控成熟倒计时，防止被检测"；"你已被系统检测出多次使用外挂，系统将自动关闭你的农场/牧场一段时间"。
- **防降级/防封**：操作频率过快 → 自动退出农场/检查设置；偷取延时区间；"罢工"。
- **状态机文案**：开始工作/工作中……/休息中……/休息完毕，开启工作/监控中……/空闲中%s/罢工/农场自动休息错误/牧场自动休息错误/退出错误/是否退出/清空昨日统计数据/在线时间：/服务器时间：/操作次数：/最后动作：/快来试试吧！
- **作物/动物状态文案**：生病中/出售中/已售出/广告中/已收获/可收获/材料不足/成长期/生产中/收获期/→收获期/(觅食中)/(休息中)/采蜜中/加工中/冷却中/未开通(开通条件不足)/可抽奖/今日免费次数已用完/祝福次数用完/愿望已收获/[黄钻]/[有机]/(未点亮)/空闲/满级"%d(满级)"。

### 7.12 工具组件

计算器（TsCalcForm）、调色板（TsColorDialogForm + TsColorsPanel）、月历（TsPopupCalendar）、工具栏定制（TRzFrmCustomizeToolbar）、目录选择（TPathDialogForm + ShellTreeView）、提示网页（TTipsForm + TipsWB）、网页版验证码（TWebForm）。

---

## 8. 运行模型（并发与循环）

```
主线程 UI（VCL 消息循环）
 ├─ 农场登录线程（"农场登录线程错误"）── ptlogin2/扫码/快速 ─→ cookie/pt4token/ gtk
 ├─ 牧场登录线程（"牧场登录线程错误"）── 同上（mc 通道）
 ├─ 农场工作线程：小循环（高频动作：播种/收获/施肥/喂…）/ 大循环（低频全量：扫描好友/统计/日志）
 ├─ 牧场工作线程：同上 + 扫描进度（MCScanProcessBar）
 ├─ 监控线程群：许愿树/蜂巢/种子精华/小摊/鱼塘/潜艇/施肥/收获/偷取/小手/金猪/罐头…
 ├─ TTimer：Timer_login 500ms（登录态轮询）；RefreshMyFarm/RefreshMyPasture N 分钟防掉线；MCRestTimer 休息；CloseTips Timer 关机倒计时
 └─ 监控/休息/罢工状态机 + 防降级（频率过快自动退农场）+ 安全模式
```

- 发包错误处理："农场发包错误/牧场发包错误/请求参数错误/无法连接服务器，请稍后再试/无法与服务器同步，请稍后再试"。
- 日志：NCLog/MCLog（TRichEdit）+ `\农场日志.rtf`/`\牧场日志.rtf` 落盘；"清空昨日统计数据"。

---

## 9. 网页端移植设计（Docker · 服务端挂机）

### 9.1 总体架构

```
┌─ Docker 容器 ─────────────────────────────────────────────┐
│  backend（Node/Python 常驻服务）                            │
│   ├─ session 管理：ptlogin2 cookie/pt4token/QR 扫码态       │
│   ├─ 调度器：每 QQ 号一组 worker（农场/牧场/监控/刷新 定时器）│
│   ├─ QQ CGI 客户端：cgi_farm_*/cgi_fish_*/cgi_buy_animal    │
│   ├─ XML 数据：crop/animal/activity（缓存+定时刷新）         │
│   ├─ 存储：SQLite（替代 Jet MDB：Lands/Animals/配置/日志）   │
│   └─ REST/WS API：状态推送、日志流、控制命令                 │
│  web UI（SPA）                                             │
│   ├─ 主面板 = TMain（NC/MC 页 + 菜地/时光/鱼塘/蜂巢）        │
│   ├─ 登录页 = TLogin（密码+验证码 / 扫码 / 快速登录列表）     │
│   ├─ 设置页 = NC/MCOptionForm 全控件                        │
│   ├─ 商店/背包/仓库 = 分页列表（排序/多选/锁/总价）           │
│   └─ 日志面板 = RichEdit 日志（WS 流式）                     │
└────────────────────────────────────────────────────────────┘
卷：./data（sqlite + 配置 + 日志 rtf 兼容导出）
```

### 9.2 模块映射表

| 原件 | 网页端实现 |
|---|---|
| Delphi VCL 窗体 | SPA 组件（页签/列表/表单/开关/数字输入） |
| TsListView（排序/自绘/右键） | 数据表格（列排序、行选择、上下文菜单、虚拟滚动） |
| TRichEdit 日志 + rtf | 日志面板 + 服务端滚动文件（保留 rtf 导出兼容） |
| TTimer（500ms/N 分钟） | 服务端调度器（node-cron/setInterval）+ WS 推送 |
| CreateThread 农场/牧场/监控 | worker 队列（每账号：farm-worker/ranch-worker/monitor-worker） |
| Indy HTTP + OpenSSL | **httpx.ts**（node:http/https + 跟随重定向 + 自带 Agent 绕宿主死代理）+ cookie jar |
| ADO + Jet MDB（Lands/Animals） | SQLite（同表结构 uId/LandID/sId） |
| Options/setting/user.dat | SQLite 配置表 / JSON 文件（保留备份+损坏恢复语义） |
| TWebBrowser（登录/验证码/提示） | 后端无头渲染或前端 iframe + 验证码图片接口 |
| ptlogin2 密码+验证码+扫码 | 后端登录服务（验证码图片 base64、QR 图片轮询、cookie 持久化） |
| 皮肤（TsSkin/AlphaControls） | CSS 主题（可选多皮肤） |
| 自动升级器 | 容器镜像版本 + 启动自检（保留"检测到新版本"提示语义） |
| 老板键/关机倒计时/计算器等小工具 | 可选 Web 小部件（非核心） |
| TChat 互加好友 | 好友管理页（列表+双击添加+白名单/祝福/送礼名单） |

### 9.3 关键移植决策

1. **不加自己的逻辑**：worker 动作序列 = 原软件字符串/处理器顺序（播种→施肥→收获→偷取→喂→签到的优先级按 §7.2/§7.3 原文）；设置默认值照抄（刷新 30 分钟、延迟收获 30、牧草阈值 100、蜂巢 2 级…）。
2. **会话与反封**：保留"操作频率过快→自动退农场""偷取延时区间""安全模式不监控成熟倒计时"三个防封机制。
3. **服务器时间**：所有倒计时以服务器时间为准（原软件"自动校验服务器时间"）。
4. **状态机文案**：开始工作/休息中/监控中/罢工/空闲 等文案与状态转移照抄 §7.11。
5. **数据兼容**：SQLite 表名/字段照抄 MDB（Lands(uId,LandID)、Animals(uId,sId)），便于对照。

### 9.4 Docker 部署要点

- 多阶段构建（backend 依赖安装 → 运行时镜像）；`VOLUME /data`；单容器 = 后端+前端静态服务；健康检查 = 调度器心跳。
- 挂机模式：容器常驻，worker 按定时器跑；崩溃自动重启；日志卷持久化。
- 多账号：配置内多 QQ 号，每号独立 worker 组（原软件 user.dat 多账号语义）。

---

## 10. 未决问题 / 风险

1. **小手（UI 图标扫描）**：原软件读 QQ 网页/客户端的小手图标列表 —— 网页端需确认数据源（CGI 返回 vs 网页解析）；`encrypt.js` 签名细节需抓包对照。
2. **MDB 其余表**：除 Lands/Animals 外的表（作物/好友缓存？）未从二进制直接读出 —— 移植时以 SQLite 设计为准，保留同名列。
3. **TMain DFM 解析器在状态栏面板/部分集合处失步**：MC 页细节靠松散扫描恢复（控件名齐全，个别属性值缺）；必要时补解析。**已恢复**：NC20Page caption="常规"（FarmFishHivePage 第 4 页）；**SkinDirectory=`c:\Skins`、SkinInfo="N/A"**（TsSkinManager 从外部皮肤目录加载，捆绑信息为 N/A）；老板键 THotKey 修饰符含 hkCtrl/hkAlt（**默认键值未决**）。
4. **登录态保持**：ptlogin2 的 cookie/pt4token 过期策略需运行期抓包确认（原软件"被腾讯限制登录…30分钟"）。
5. **REA 工具缺口**（已记录）：Windows 主机无 JEB/IDA/Kuna/Hopper、gdb/rizin 仅 Linux、无 Windows 原生 UI 观察器（observe_native_ui 仅 macOS）—— 用 capstone/unicorn + 原生截屏补齐，不影响结论。

---

## 11. 附录：关键地址

| 项 | 地址/值 |
|---|---|
| 原 PE 入口（loader） | `0x968001`（.help） |
| 解包表 | `0x96857C`（8 字节记录 ×4 + 终止） |
| Island A/B/C | `0x96808A / 0x9681CE / 0x96839A` |
| 程序入口（解包后） | `0x773CC0` |
| RTL 初始化 | `0x407AB0`（call from 0x773CD8） |
| 版本 | FileVersion 1.5.4.603；ProductVersion 1.0.0.0 |
| 导入 | 597 函数 / 23 DLL（解包 .idata `0x78E000`） |
| 函数总数（Ghidra） | 10,504（9,909 反编译成功） |

---

## 12. 开发进度（网页端）

| 阶段 | 状态 | 说明 |
|---|---|---|
| 逆向分析 + 文档 | ✅ 完成 | 本文档 §1-§11 |
| 后端骨架 | ✅ 跑通 | express + node:sqlite；accounts/settings/lands/animals/logs；ptlogin2 会话（密码/扫码/快速登录）；CGI 客户端；GameData XML（本地 xml/crop.xml 2125 作物 + xml/animal.xml 1588 动物 主源）；worker 状态机（空闲/工作中/休息中/监控中/罢工）+ 小/大循环 + 防掉线刷新 + 自动关机；SSE 日志流 + 落库持久化 |
| 前端骨架 | ✅ 跑通 | React+Vite；登录页（普通/扫码/快速）；主面板（农场/牧场页 + 菜地/时光/鱼塘/蜂巢 + 状态栏 + 工具栏 + 日志）；设置页（NC/MC/全局全选项 + 还原默认） |
| Docker | ✅ 跑通 | 多阶段构建（daocloud 镜像源 `docker.m.daocloud.io/library/node:24-alpine`）；`docker compose up -d` 冒烟 ✓（卷持久化 ✓ health ✓ index 200 ✓） |
| 右键菜单/托盘/定时器 | ✅ 恢复+部分接线 | §6.3；前端 CtxMenu 组件接 FarmMenu/PastureMenu/SpriteMenu（/action 端点） |
| 好友视图 | ✅ | 白名单/祝福/送礼/互加好友（TChat+WhiteMenu 对应）；/friends 端点 + settings.friends 持久化 |
| 小循环行为 | ✅ 首版 | 动作序列+条件照抄 §7.2/§7.3（收获→播种→施肥→浇水除草→喂鱼食→偷取→延时收获→刷经验；牧场：收获→放养→加满牧草→赶产→打蚊子→偷取→签到→福袋→寻宝）；日志可见序列验证 |
| 验证码 | ⏳ iframe 回退 | 登录页"验证码(网页读取)"= iframe 嵌 xui.ptlogin2（原软件用 WebBrowser_JS 抓取） |
| 作物中文名 | ✅ | NCdata_zh_CN.xml → cropNames.ts（3885 条）；商店/背包/菜地显示名称 |
| 更新检查 | ✅ | /api/update-check 解析 www.qqhelper.net 首页"更新说明(2026.6.3)"（GB2312→gb18030 解码）；侧栏版本徽标 + "检测到新版本！助手将关闭，请重开升级！"文案；dl/down.qqfarmer.com.cn 403、ad.qqfarmer.com.cn 站点暂停（原软件更新源现状） |
| 系统动作 | ✅ | 清空昨日统计 / 休息5分钟（MCRestTimer 语义）/ 重启助手 / 问题反馈(faq.html) / bbs；worker.clearYesterdayStats/restNow + /system 端点；监控态"监控中……" + 罢工变体"罢工(可能金币、点券或金钻不足)" |
| 会话过期 | ✅ | 小循环开头 !loggedIn → cookie 恢复 / "登录超时，请重新登录"（防刷屏） |
| 网络层 httpx | ✅ | src/httpx.ts：node:http/https + **跟随重定向**（appimg 301→https）+ **自带 Agent**（绕开 globalAgent 初始化时吃掉的宿主死代理 7890）；session/gamedata/update-check 全走它 |
| 游戏数据主源 | ✅ | **原软件运行时下载的 xml/crop.xml(2125 作物)+xml/animal.xml(1588 动物)** 为确定性主源；远程 appimg 为升级源（30min 定时 + 空数据 60s 补试）；compose 挂 ../xml:/xml:ro |
| 冒烟脚本 | ✅ | web/smoke.mjs：13 项断点全过（health/accounts/options 默认值/shop+names/bag/friends/system/options 存/更新/日志） |
| 视图巡览 | ✅ | 六视图 headless 截图：`_tour_main/_friends/_shop/_bag/_storage/_opts.png`；商店=2125 种+中文名+购买/搜索/分页；设置=原 DFM 默认值全对 |
| MC 搜索/标题徽标 | ✅ | MCSearchEdt 语义搜索框；document.title = 状态文案 · qq（托盘语义网页化） |
| 日志持久化 | ✅ | LogHub→db.logs + /log/history + 前端回灌（重启不丢） |
| Git 快照 | ✅ | 初始提交 145d889（18.2 MiB；.gitignore 排除 _pylibs/_wheels/_tmp/_decomp/node_modules/dist/日志） |
| 品牌标识 | 🗑 已删 | 用户指令：删除"打赏助手"横幅（原 Image1）与侧栏关于块（V1.547/官方网站/仅供学习交流）—— 网页端不留品牌标识 |
| 待开发 | ⏳ | ① 真账号 CGI 回包校准 + encrypt.js 签名参数；② 商店/背包/仓库接真数据；③ 文案状态机逐条核对；④ 托盘/通知等桌面特性取舍 |

**部署卫生备忘**：宿主 8080 曾被 docker compose 容器占用（旧镜像）导致"路由像是没生效"；重启后端用 cmdline 匹配 `dist/server.js` 杀进程（`Get-Process node` 会误杀 REA MCP server）。

运行方式：`web/README.md`（dev：backend :8080 + frontend :5173；docker compose up -d）。