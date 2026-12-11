# QQHelper 1.5.4.603 牧场功能对照

原件 `QQHelper_1547.exe` 的 Windows 文件版本为 `1.5.4.603`，SHA-256 为 `3a4b0fbd0863bd48e204af4d0106a9ab983755597a857146edbc25679d9c04a6`。下文地址属于重建的 32 位 PE，SHA-256 为 `6d528355e775659a3398dbc5deb34e9c9cee9cf42c3bab523ccc0c58d169833f`。原版 RTTI 中有 95 个牧场动作，设置窗有 108 个审计控件。每个编号的状态和每个控件的原值、网页字段及代码位置可分别查表。[95 个动作](QQHelper_1547_Action_Audit.md#mc) · [108 个控件](QQHelper_1547_Option_Audit.md#tmcoptionform)

| 功能 | 原版入口或条件 | 网页实现和验证范围 |
|---|---|---|
| 自家普通动物 | Enter 后处理补草、清理、赶产、成熟动物与副产品；到期计时器另判阶段、剩余草量、科研和空栏 | 已接入批量收获、副产品延迟、库存不足时按设置买草，以及新首页上的续派。重复栏位回包的现场表现待验。[自家到期](QQHelper_1547_Function_Parity.md#desktop-ranch-own-clock) · [补草](QQHelper_1547_Function_Parity.md#desktop-ranch-own-grass) |
| 智能喂罐头 | 维护计时器在判断自家首页到期之前检查 MCUseTool，逐只比较下一阶段与所选罐头减时 | 本轮改为独立巡检，普通赶产关闭时仍可喂食。库存和目录已知时只比较缓存；窗口边界、并发及读回顺序经隔离测试。[原版证据与实现](QQHelper_1547_Function_Parity.md#desktop-ranch-can-clock) |
| 普通窝棚、金钻窝棚、刷经验与科研 | 窝棚有独立容量、选种和科研目标；普通窝可在补栏时留一个训练空位。金钻窝棚独立判断资格 | 商店、放养、捐赠、购苗、窝棚升级和科研使用各自的库存、资格及开关。背包优先保留旧排行后备，实号采购余额及失败后恢复待验。[补栏策略](QQHelper_1547_Function_Parity.md#desktop-ranch-stock-fallback) · [牧场科研](QQHelper_1547_Function_Parity.md#牧场普通窝棚科研) |
| 好友列表、首次翻阅、周期小手及到期回访 | 等级门槛、名单、帮忙上限、白名单、守卫和当前动物阶段分别控制读取、清理、赶产、补草和偷取 | 网页支持多选补草、缓存详情、账号隔离及旧 Animals 迁移。普通好友和定时白名单分支分别核对。TMCUser +0xa0 活动时间的赋值来源和真实历史库待验。[好友回访](QQHelper_1547_Function_Parity.md#desktop-ranch-friend-clock) · [小手](QQHelper_1547_Function_Parity.md#desktop-ranch-periodic-small-hand) · [活动时点](QQHelper_1547_Function_Parity.md#desktop-ranch-activity-time) |
| 仓库、背包、商店与自动出售 | 副产品和幼崽分别使用名单及保留量。放养锁、出售锁和全部出售各有独立入口 | 支持名单内超量出售、手动选择、锁定、购买与库存回读。成交、超时和跨设备库存待服务端验证。[牧场背包](QQHelper_1547_Function_Parity.md#desktop-ranch-bag-lists) · [仓库](QQHelper_1547_Function_Parity.md#desktop-fruit-product-storage) · [资金恢复](QQHelper_1547_Function_Parity.md#desktop-ranch-funds-recovery) |
| 普通图鉴、金钻图鉴 | 普通系列按历史与领取状态累计并选种；金钻另有章节、兑换、翻牌、点亮及领奖 | 普通图鉴按正数历史更新星级。科研、三星幼崽名单及补栏读取星形文本。原版目录在重开或切号后的生命周期仍待运行核对。[图鉴历史](QQHelper_1547_Function_Parity.md#desktop-ranch-atlas-history-label) · [图鉴累计](QQHelper_1547_Function_Parity.md#desktop-ranch-atlas-counters) |
| 饲养大厅 | 高级动物收获、喂食、补料、首槽加速、出售和好友抚摸 | 网页按库存和已启用币种购料，已核金币优先及点券后备。好友抚摸的名单顺序和上限有隔离回放。[补料](QQHelper_1547_Function_Parity.md#desktop-ranch-high-feed-fallback) · [好友抚摸](QQHelper_1547_Function_Parity.md#desktop-ranch-high-friend-order) |
| 栖息大树 | 大树首页、树和鸟升级、派遣、求助、好友飞鸟、收果、出售、背包和碎片购买 | 到期按牧场时间判断，同轮处理后的状态更新与失败分支已离线核对。占槽、扣费及实收果实待验。[飞鸟续派](QQHelper_1547_Function_Parity.md#desktop-ranch-bird-reentry) · [动作确认](QQHelper_1547_Function_Parity.md#desktop-ranch-bird-action-cache) |
| 精灵花园 | 初开登记、首页、背包、玩耍、排行、组队比赛、领奖、玩具及药水 | 使用已核实的首页和比赛动作。旧动作 12–14 只有枚举证据。药水库存、花园登记、比赛回读已隔离验证，实号奖励待验。[药水与登记](QQHelper_1547_Function_Parity.md#desktop-ranch-sprite-potion-cache) · [动作核对](QQHelper_1547_Function_Parity.md#desktop-action-entry-audit) |
| 日常、寻宝、新手任务与统计 | 登录及午夜分时派发黄钻、VIP、签到、福袋、敲罐、免费精灵等；寻宝另有到期时钟，新手任务按状态推进 | 已接入自家任务、两种任务表单、挖掘、开箱、领奖、今日统计恢复和操作频率警告。多日归档、实号奖励、任务池交错待验。[日常](QQHelper_1547_Function_Parity.md#desktop-ranch-early-daily-dispatch) · [寻宝](QQHelper_1547_Function_Parity.md#desktop-ranch-treasure) · [新手任务](QQHelper_1547_Function_Parity.md#desktop-ranch-tasks) · [统计](QQHelper_1547_Function_Parity.md#desktop-ranch-today-import) |
| 设置、工作时段及校时 | TMCOptionForm 加载、保存及还原默认分别有自己的原版入口。关闭时最小化依赖桌面宿主 | 网页按账号保存工作阶段，独立刷新牧场。全局校时开关控制两小时定时查询；正常读取牧场首页也会按回包校时。关闭窗口时的托盘最小化仍待宿主支持。[设置逐项表](QQHelper_1547_Option_Audit.md#tmcoptionform) |

## 网页附加行为及旧编号

补查原版牧场发送函数 `0x69a0c4` 的其他引用：重建镜像的 CODE 中没有直接跳往该入口的 `E9 rel32`，CODE、DATA、IDATA、RSRC 中也没有该地址的四字节绝对值。108 个直接调用点覆盖 87 个动作编号。其余 8 个编号仍缺少发送证据；这次扫描不能排除运行时计算的间接地址。另有 2 个旧礼物编号虽有直接调用点，但原版入口回放绕过了发送。网页回归确认这 10 个编号均不发包。[发送点扫描和旧礼物回放](../tools/qqhelper-ranch-action-calls.py) · [网页调用验证](../web/backend/test/cgi-frequency.test.mjs)

**新手任务接取与领奖。** 原版在 `0x6ae1b4` 和 `0x6ae39c` 分别将 `act=1` 和 `act=2` 交给牧场发送器。两步各自最多发送四次，遇精确的 `timeOut`、整数 `ecode=-10000` 或不可读回包时重试。第四次可解码时由任务例程取 `ecode` 文本，等于「0」才接续。成功接取后只检查任务号或标志是否为正，即使接取状态与前一轮相同也继续推进。网页已改用同一重试入口和续接条件，同账号并发读回共用任务链。待验用例覆盖接取和领奖分别重试、206 与截断正文、第四次回包续接、重复状态后再次推进及相应的领奖日志。实际奖励到账待实号核对。[原版接取](../_decomp/functions/0x6ae1b4.c#L52) · [原版领奖](../_decomp/functions/0x6ae39c.c#L56) · [任务用例](../web/backend/test/ranch-tasks.test.mjs)

牧场 2.0 的精灵扩展、牧场家族和老农梦境托管开关共用设置保存入口。授权更新后，旧保存回执不会覆盖当前界面，三个面板会重新读取当前账号状态。离线 Chrome 以精灵扩展开关验证：第一次保存尚未返回时切换授权，再次保存后，页面只应用第二次的设置。此项覆盖网页附加托管设置的回显。[浏览器回归](../web/frontend/test/ranch-bird-table.mjs)

**新手任务的首页字段。** `0x6a55d7–0x6a564e` 通过整数访问器读取 `task.taskId` 和 `task.taskFlag`，再比较完整 64 位值。有效首页没有 `task` 或缺少字段时，访问器按零处理。网页现依该值派发，缺少任务对象时进入接取，有标志 1 但缺任务号时先推进。任务号达到 10 或标志超出 0、1、2 时跳过。本轮待验用例覆盖缺对象、空对象、缺子字段及低位为零的长任务号。既有回归还覆盖数值 0.5 按文本「0」确认奖励、字符串「00」结束，以及原样记录未加引号的长整数任务描述。[REA 首页派发](evidence/QQHelper_1547_Ranch_Task_Home_Dispatch.json) · [任务用例](../web/backend/test/ranch-tasks.test.mjs)

**牧场时钟取值。** 原版从首页嵌套字段 `serverTime.time` 读出 64 位整数，整值为零时跳过校时。计算时差的函数取其低 32 位并作符号扩展。网页的牧场分支已移除根字段 `time`、数值型 `serverTime` 和十亿秒下限。隔离首页返回未加引号的 9007199254740993 时，会话时钟从第 1 秒起算；2147483648 转为 -2147483648，4294967296 则从第 0 秒起算。根字段单独出现、嵌套值为零时均不触发校时。[原版首页整数判断](../_decomp/functions/0x69a0c4.c#L257) · [时差函数](../_decomp/functions/0x6e4e18.c) · [会话时钟回归](../web/backend/test/ranch-atlas.test.mjs)

**牧场请求的 HTTP 状态与校时。** 原版共用发送函数 `0x69a0c4` 先经 `0x6cd3e4` 接收正文，再从首页的 `serverTime.time` 校时。接收函数只在状态 200 时读取正文，返回空接口时发送函数检查重试次数。网页现对动作表中启用的 85 个 MC 动作统一检查状态，按各入口既有的重试次数处理。隔离首页先以 206 返回快 1000 秒的时刻，再以 200 返回正确时刻，只有第二次触发校时。动物点亮分享以 206 返回 `code=1` 时，经验和奖励日志均无增加。网页对授权失效、好友关系和限流仍有单独处理。[原版发送与校时](../_decomp/functions/0x69a0c4.c#L248) · [原版重试判断](../_decomp/functions/0x69a0c4.c#L492) · [原版分享确认](../_decomp/functions/0x6adda0.c#L53) · [HTTP 分支回放](../tools/qqhelper-ranch-gold-book-stars-replay.py) · [首页与分享回归](../web/backend/test/ranch-atlas.test.mjs)

**牧场黄钻与 VIP 日礼。** 自家首页 `0x6a5385–0x6a53a3` 以嵌套的 `user.yellowstatus` 完整整数是否非零决定黄钻资格。`0x6a5284–0x6a52ac` 将根字段 `vip` 的低 32 位保存为等级，并用完整的 `last_t` 转换到期时间。原版 JSON 访问器回放中，布尔值 true 读为 1，原始数值 9007199254740995 存入等级后为 3，文本「$7fffffff」读为 2147483647。黄钻日礼、VIP 特权、VIP 礼包各自按回执 `ecode` 的文本比较「0」。隔离登录和凌晨分时均依次发出三笔请求，分别返回数值 0.5、文本「00」、数值 0.75，仅记录第一和第三笔成功。网页补草与金钻窝棚也复用同一等级、到期字段的读法。另一组回归在黄钻回包到达前切换授权，原批次终止，旧结果没有记到新会话。[原版黄钻日礼](../_decomp/functions/0x6a6b88.c#L51) · [VIP 两笔回执](../_decomp/functions/0x6b3fdc.c) · [日礼回归](../web/backend/test/ranch-daily.test.mjs) · [草槽与窝棚回归](../web/backend/test/ranch-harvest.test.mjs)

黄钻领取在 `0x6a6beb` 进入共用发送器。VIP 的 `0x6b4074` 和 `0x6b4108` 均使用动作 4，URL 分别带 `act=get` 和 `act=daygift`。特权回包解析异常在 `0x6b40cc` 收尾，随后仍发每日礼包。网页此前分走通用地址与单次发送。现在三笔各自最多尝试四次，第四次可解析时按业务字段记录，特权请求耗尽后继续领礼包，授权变化则结束旧批次。待验用例覆盖 206、截断正文、末次超时仍有业务确认、三笔的提交次序及 `pays=3` 表单。[REA 两笔 VIP 派发](evidence/QQHelper_1547_Ranch_Vip_Gift_Dispatch.json) · [日礼用例](../web/backend/test/ranch-daily.test.mjs)

**牧场月签到与敲罐子。** 月签首页、签到、领奖都走共用发送器，并按布尔 `code` 确认。首页 `today_signin` 只按文本「0」触发签到。签到回包和原首页各自按完整 `can_draw` 与 `month_days` 的有符号低位选档，两份回包指向同一档也分别提交。网页此前用数值等于 1 并合并同档，现按原版处理。敲罐子入口先发 `0x11`、再发 `0x10`，首页回包耗尽重试仍继续敲罐。奖品名称和数量由文本访问器读取，缺数量时得到空文本。待验用例覆盖同档次序、布尔业务码、末次超时回包及保留长整数奖品数量。实际奖励到账仍待实号核对。[原版月签首页](../_decomp/functions/0x6ba380.c#L61) · [原版月签签到](../_decomp/functions/0x6b9e8c.c#L60) · [原版敲罐子](../_decomp/functions/0x6bc744.c#L70) · [签到与敲罐用例](../web/backend/test/desktop-signin.test.mjs)

**牧场旧版签到与黄钻追加礼。** `0x6a770f`、`0x6a797d`、`0x6a7acd` 与 `0x6a7c40` 将首页、连续礼、首笔日礼及后续领取交给牧场发送器，各自最多尝试四次。首页或连续礼的末次正文仍不可解析时，旧签到例程结束。连续礼资格只检查完整的整数 `code=1` 与 `bonus>0`。`days` 先按文本读取，再由 `0x40d250` 转成 32 位整数。非零使用连续礼表单，零使用日礼表单。首笔日礼需确认成功才启动追加领取，此后 `0x6a7c71` 和 `0x6a7d9d` 对每次可解析回包均以完整的 `canNum>0` 决定是否续领。网页已移除自己添加的次数递减和负 `code` 提前退出条件。待验用例包含连续礼十六进制天数、追加次数持平、追加回包拒绝及末次超时确认。[REA 连续礼与追加分支](evidence/QQHelper_1547_Ranch_Classic_Signin_Receipts.json) · [原版参数选择](../_decomp/functions/0x6e0d04.c) · [旧签到用例](../web/backend/test/desktop-signin.test.mjs)

旧签到奖励表首次在 XML 加载成功后初始化。原版先访问表对象，再查领奖 ID。表尚未建立时，已确认的奖励会使旧签到例程提前结束。已有表而领奖 ID 查无匹配时，日志分支处理越界后仍继续按回包判断。网页现区分这两种情况，并按当前授权保存已加载表。待验用例覆盖未加载奖励表、已加载空表、损坏 XML、同一授权复用及换号。实际领奖到账仍待实号核对。[奖励表装载和查找](../_decomp/functions/0x6a7644.c) · [列表越界分支](../_decomp/functions/0x428d5c.c) · [旧签到用例](../web/backend/test/desktop-signin.test.mjs)

**手机版签到与 QQ 闹钟。** `0x6ae6d1` 对 Hydra 签到资格只请求一次。`0x6ae714–0x6ae72d` 按完整 64 位 `login.count=1` 判定资格，即使首页另带负业务码也按该字段判断。手机签到与闹钟分别以完整整数 `ecode=0` 确认。签到收到非零业务码仍会领取闹钟。正文无法解码、成功回包缺奖品数组，或类型 101 的幼崽查不到目录时，原版在外层异常收尾，跳过本次闹钟，也跳过尚未组装完成的奖励日志。网页现按相同顺序处理。类型 101 以编号低 32 位查幼崽并记录一份，类型 106 按完整整数判断数量为正，日志再取 `val` 或 `num` 的原始文本。待验用例覆盖单次资格读取、高位非零的次数和奖品类型、长整数与前导零、已确认部分奖励之后出现目录缺项，以及账号失效。实际奖励到账待实号核对。[原版直接查询](../_decomp/functions/0x6ae5a4.c) · [REA 资格与奖励分支](evidence/QQHelper_1547_Ranch_Mobile_Gifts.json) · [目录查找](../_decomp/functions/0x698d4c.c) · [手机版用例](../web/backend/test/desktop-login-rewards.test.mjs)

**免费精灵、玩具购买与背包。** 原版首页、领取、购买、背包分别用动作 18、19、11、10 调用 `0x69a0c4`。网页现为每笔请求采用该发送器的最多四次尝试，并允许业务分支判断第 4 次已解码但仍标超时的回包。四处都按 `+0x4c` 文本访问器读 `ecode`，仅文本「0」确认。免费精灵首页再用 `+0x2c` 读 `free`，成功领取按回包的 `s` 文本记日志。玩具按金币、金钻顺序购买，每种币最多确认四笔，首笔无法确认的购买结束当前币种，两种币后重查背包。[REA 领取与购买分支](evidence/QQHelper_1547_Ranch_Sprite_Daily_Receipts.json) · [购买循环](../_decomp/functions/0x6b7bd0.c#L20) · [发送器末次回执](evidence/QQHelper_1547_Ranch_Sale_Final_Receipt.json)

背包在 `0x6b6226` 检查 `type` 的完整 64 位等于 37，随后按道具编号和数量的有符号低 32 位记库存，同一编号以后出现的一行为准。网页已移除成功码的通用数值比较、奖品文字去标签和去空格，以及精灵背包的数量非负限制。已写入待验用例，覆盖四次请求、第四次的超时标记、`ecode` 数值小数与字符串前导零、数字奖品文本、同号道具和 64 位类型筛选。实号扣款和实际到账仍待现场记录。[原版背包](../_decomp/functions/0x6b60e8.c#L86) · [精灵日常用例](../web/backend/test/ranch-sprite-daily.test.mjs)

**花园登记、昨日排名、星奖和用药。** 原版对首页的 `ecode` 与 `regStamp` 都按文本比较。「0」才进入对应分支。首页与两步登记各自采用共用发送器。第一步尝试结束后，原版解码但不读取成功码，仍从 1、3、4 中选一只提交第二步。网页采用相同顺序，并保留授权失效时停止后续请求的处理。花园已开通时，原版读完背包后检查完整的 `GiftGold` 是否为正，再从同份首页记录 `rankNo`、`GiftMcexp`、`GiftGold`、`GiftRenqi`。网页现补上该日志。[原版花园首页与登记](../_decomp/functions/0x6b43f0.c#L283) · [REA 昨日排名和星奖判断](evidence/QQHelper_1547_Ranch_Sprite_Garden_Receipts.json)

累计星奖按有符号 64 位 `l_star` 与 9 至 45 星的门槛比较，用 `l_draw` 的低 32 位统计已领档数。每档领奖走共用发送器，确认时记录 `s` 原文，业务未确认的回包记录正文后再看下一档。药水也按文本确认，成功后本地只扣所选档一瓶，日志记录实得经验和已缓存的三档库存。已补待验用例覆盖首页两种零值、登记第一步不可解码、昨日排名的长整数、星奖失败后继续和用药第四份有效回包。[原版星奖门槛](../_decomp/functions/0x6b43f0.c#L408) · [原版星奖领取](../_decomp/functions/0x6bc500.c#L54) · [原版用药](../_decomp/functions/0x6b7508.c#L115) · [花园用例](../web/backend/test/ranch-sprite-garden.test.mjs)

**经典玩耍和比赛。** `0x6b5d3d`、`0x6b6def` 与 `0x6b717e` 都用一般牧场发送器。网页将玩耍、比赛查规则和逐场比赛改为每笔最多四次尝试，第四次仍可按正文确认。写入成功都要求 `ecode` 的文本等于「0」。玩耍记录正数的 `add_exp`、`add_coin`、`add_mcExp`，并显示扣一件后的三种玩具数。比赛将得分和四项收益作为有符号 64 位值记录。三类场次都达到五场时，原版仍查规则并在 `0x76a02d` 回读花园，网页已补齐。待验用例覆盖三类请求的第四份回包、长整数收益、库存扣量和满场只读。[REA 玩耍与比赛回包](evidence/QQHelper_1547_Ranch_Sprite_Play_Contest_Receipts.json) · [处理代码](../web/backend/src/workers/modules/ranchSpriteGarden.ts) · [花园用例](../web/backend/test/ranch-sprite-garden.test.mjs)

原版玩耍收到 `-103` 时在 `0x6b5f3f` 回读花园，返回后在 `0x6b6789` 前进到下一栏，使用当时的精灵列表和玩具库存。第一次遍历的栏数沿用开轮时的值。比赛收到 `-102` 时也回读，随后按新计数继续发当前比赛的原队伍；下一类比赛再用已选栏位查新列表上的实例编号。`-10000` 只更新时间戳，当前批次继续，五分钟内的下一轮才跳过比赛。发送器耗尽重试仍不可解码时，两种操作均返回当前循环，轮末回读。网页已补齐这些分支，并在重复读回同一个落后计数时结束该类，避免持续发同一队伍。待验用例覆盖在途授权变更、首轮栏数、换栏及换玩具、重读场次、后续队伍取最新实例、重复落后计数、不可读正文及五分钟限额。[REA 玩耍与比赛续轮](evidence/QQHelper_1547_Ranch_Sprite_Continuation.json) · [续轮用例](../web/backend/test/ranch-sprite-garden.test.mjs#L147)

玩耍成功会立即修改原版的玩具库存，轮末花园首页被拒时保留已扣的本地数量。网页现将这笔减量写回当前账号缓存。同一授权已有更新的背包回执时，继续使用更新的库存。已补待验用例，确认轮末首页被拒后，下一轮按减量后的库存决定是否玩耍。[原版库存分支](evidence/QQHelper_1547_Ranch_Sprite_Play_Contest_Receipts.json) · [网页花园库存](../web/backend/src/workers/scheduler.ts) · [库存用例](../web/backend/test/ranch-sprite-garden.test.mjs)

原版在 `0x6b44c3` 先查排行榜，从 `rankList` 逐行按 `QQ` 文本查自己的名次，取第一条匹配的行号。成功的排行榜回包若找不到自己则清空名次，业务拒绝保留原值，并继续读花园。网页现在登录、手动刷新和玩耍比赛后的回读均走同一顺序，花园概览显示当前名次或未上榜。换授权时清除旧数据。已补待验用例，覆盖第一条匹配、长 QQ、前导零、拒绝及账号隔离。[原版排行读取](../_decomp/functions/0x6b43f0.c#L235) · [花园排行用例](../web/backend/test/ranch-sprite-garden.test.mjs)

**旧好友礼物与牧场福袋。** 从收礼入口 `0x6aad58`、送礼入口 `0x6ab390` 分别用空字符串和合成好友编号执行原版指令，四次都经过无条件跳转和清理代码后返回。59 号收礼和 61 号送礼的提交点均未执行。网页离线回归也确认调用这两项不会发包。[原版收礼入口](../_decomp/functions/0x6aad58.c) · [原版送礼入口](../_decomp/functions/0x6ab390.c) · [四次入口回放](../tools/qqhelper-ranch-action-calls.py)

60 号牧场福袋在 `0x6b7e30` 实际提交。回包的 `ecode` 按原版 JSON 文本与「0」比较，确认后继续开启同种福袋。原版访问器将数值 0.5 读为「0」、-0.5 读为「-0」，字符串「00」保留前导零。奖品编号用整数的低 32 位查询动物目录。隔离回归收到未加引号的编号 9007199254741699，查到 707 号布偶猫并继续开袋；查不到名称时按原版只记录开袋成功。该验证覆盖客户端的奖励识别与循环，实际奖励到账仍待核验。[原版开袋与两种日志](../_decomp/functions/0x6b7d90.c#L78) · [福袋回归](../web/backend/test/desktop-lucky-bags.test.mjs)

牧场开袋现也走共用发送器，单次开袋最多发四次。第四次可解码时，由福袋例程按 `ecode` 文本判断。成功后 `0x6b80f5`、`0x6b8105`、`0x6b8115` 和 `0x6b8125` 各自回到当前袋型，失败才换下一类。待验用例让简单福袋第四次带超时提示但业务确认，随后同类又耗尽四次，最后按顺序发一般、挑战、随机福袋。实际扣袋和幼崽到账待现场记录。[共用发送器](evidence/QQHelper_1547_Ranch_AutoSale_Retry.json) · [末次正文证据](evidence/QQHelper_1547_Ranch_Sale_Final_Receipt.json) · [开袋回归](../web/backend/test/desktop-lucky-bags.test.mjs)

对重建样本的整个代码段枚举指向牧场发送入口 `0x69a0c4` 的 x86 直接调用，逐处读取调用前的动作参数。共 108 处，覆盖 RTTI 中的 87 个不同编号。105 处用 `mov dl,立即数`，其余三处在 `0x69c8da`、`0x6a1396`、`0x6a5209` 发送前清零 EDX，动作均为 0。95 个编号中，只有 12、13、14、41、58、88、89、90 未出现在这些调用中。59 和 61 虽有调用点，还须结合原版提前返回判断可达性。这个结果限定于该版本的直接发送路径；八个旧编号的历史 URL 仍无从确认。离线 CGI 回归验证八个入口均返回「原版端点未确认」，并在调用已核实动作前检查网络请求数为零。[逐编号调用点复核脚本](../tools/qqhelper-ranch-action-calls.py) · [原版动作入口核对](QQHelper_1547_Function_Parity.md#desktop-action-entry-audit) · [CGI 回归](../web/backend/test/cgi-frequency.test.mjs)

- 网页大循环原来会在开工后第 15 秒及以后每 10 分钟，以手动领取模式扫一遍牧场活动目录。其中含已经由桌面登录和分时入口负责的九宫格、月签、黄钻与 VIP 日礼。本轮移除了大循环里的无条件整表领取。手动活动面板和已启用插件仍有各自入口。[原版登录和分时](QQHelper_1547_Function_Parity.md#desktop-ranch-early-daily-dispatch) · [网页后台任务](../web/backend/src/workers/nativeSubsystems.ts)
- 网页新建账号曾同时默认开启好友快筛、扩展福袋、牧场家族、老农梦境、精灵金树及领主日礼。这些是网页扩展的派发条件。现在首次创建桌面配置时关闭这六项；原版福袋继续由 NOMCFullBag 控制。已保存的扩展配置沿用原值，未显式保存完整配置的历史网页账号仍适用兼容默认值。[新账号初始化](../web/backend/src/desktopOptionDefaults.ts) · [后台调度回归](../web/backend/test/desktop-option-defaults.test.mjs)
- 网页用 SQLite 按账号保存好友快照与统计，并将同账号动物写入串行化。罐头写入被中断后，同一条动物记录不会被下一轮盲目重发。开启智能喂食时，网页登录先查工具目录，有效首页后查库存。若工作中途开启且缺缓存，首次出现候选时补读。原版登录 0x7672f6 调用目录装载器，巡检直接取内存索引。[网页罐头巡检](../web/backend/src/workers/modules/ranchCanClock.ts)
- 牧场家族、老农梦境及精灵表演场的扩展配置独立于上述 108 个桌面控件。大厅、科研、栖息大树和精灵花园的原版行为按实际入口核对，网页页签上的“2.0”分组本身不能判定其来源。[网页设置](../web/frontend/src/data/settingsSchema.ts)
- 牧场动作 59、61 的原版送收礼物分支提前跳过。动作 12–14、41、58、88–90 的端点尚无可靠证据。实际精灵花园、碎片购买和签到走已核编号。网页保留旧编号及停用状态。[动作入口证据](QQHelper_1547_Function_Parity.md#desktop-action-entry-audit)

## 旧版牧场设置迁移

**出售名单的读取。** 原版打开设置时在 `0x692158` 和 `0x692161` 分别填入动物及副产品名单和三星幼崽名单。两个库存复选框在 `0x6916c1` 和 `0x691850` 用当前勾选值再次调用相同的填表函数。REA 确认三星幼崽填表的两个引用为开窗和筛选调用点。两个填表函数都读取当时已装入内存的资料。网页设置中的名单现在沿用当次授权已读到的图鉴、背包和仓库，开窗及切换库存筛选都只访问网页后端。旧版 API 调用仍可主动刷新。[REA 引用记录](evidence/QQHelper_1547_Ranch_CubSale_Entry.json)

动物及副产品名单勾选库存筛选后逐行显示已排序的仓库，保留同号行。取消筛选后按物种目录顺序先列动物成品，再列它的副产品，数量取仓库中首个同号行，缺席显示零。网页待验用例准备了同号两行、一个类型 8 的仓库项和一个无库存物种，分别核对两种列表的行序、库存与等级。三星名单的待验用例检查切换筛选时仍按已读取的图鉴及背包返回，并断言没有游戏请求。[原版窗体初始化](../_decomp/functions/0x692110.c#L24) · [动物及副产品填表](../_decomp/functions/0x690ef8.c#L82) · [三星幼崽填表](../_decomp/functions/0x691a3c.c#L75) · [仓库名单用例](../web/backend/test/ranch-storage.test.mjs) · [幼崽名单用例](../web/backend/test/ranch-cub-bag.test.mjs)

牧场仓库「全部出售」和幼崽背包「全部回收」都以回执金币的有符号低 32 位大于零确认。单项售崽另有判断：原版 `0x6e3f99–0x6e3fa9` 读取 `ecode` 文本，等于「0」才记录该只幼崽的回收收益。已将这两种判断与传输状态分开。逐项回执缺少 `ecode` 或其值为其他文本时，本行不记收益，继续下一行；要求重新登录则停止。已补入第一行只有金额、第二行文本零并返回 7 金币，以及全部回收返回 13 金币并带长负业务码的用例，待统一运行。[原版逐项与全部回收](../_decomp/functions/0x6e2554.c#L1055) · [背包回归用例](../web/backend/test/ranch-cub-bag.test.mjs)

**锁定提示与成交金额。** 原版单项出售在 `0x6a64eb` 搜索原始回包中的「被锁定」。有提示时更新出售名单，随后仍从 `0x6a65af` 调用金额处理器。网页此前在移除名单项后提前返回，会漏计同一回执里已确认的金币或金钻。现已分开处理这两项结果。正常解码的对象没有正金额时，单项记失败并继续下一行；超时、重新登录及传输失败仍中止。待运行用例中，空回执之后两行分别返回「锁定提示、12 金币、3 金钻」和「仅 4 金钻」，窗口预期合计两笔、12 金币和 7 金钻。[原版金额分支](../_decomp/functions/0x6e2554.c#L907) · [逐项出售用例](../web/backend/test/ranch-storage.test.mjs)

**自动出售取数时点。** 原版副产品和幼崽循环分别从牧场当前仓库、背包取库存。网页识别出需要补读时，现在会在读取返回后再取工作器当前库存；其间若有另一笔写操作使库存失效，本批跳过出售。仓库窗口返回自己那份回执的内容，同一回执不会再次写入公共缓存。这处理了网页观察回执与调用方继续执行之间的间隔。待运行用例以保留量 10、旧数量 17 为起点，覆盖新数量 12 时仅出售 2、新数量 9 时跳过，以及库存再次失效时跳过。[自动出售实现](../web/backend/src/workers/ranchEngine.ts) · [库存交错用例](../web/backend/test/ranch-storage.test.mjs)

牧场自动出售逐项检查库存编号。副产品在 `0x6ad812`、幼崽在 `0x6adbfe` 取同名首项的值，随后与文本「1」比较。旧网页导入器遇到一个无关项就放弃整份名单，导致有效品种丢失，或者沿用账号原来的名单。现按原版逗号文本分项，识别引号内逗号、成对引号和 ASCII 空白，遇 NUL 停止读取。例如 `31=0,?,31=1,"32=1"` 只选中 32。两类名单的解析用例及「导入、重开、按库存选择」用例已更新，待统一运行。[原版分项](../_decomp/functions/0x42b0d4.c#L46) · [原版取值](../_decomp/functions/0x42a880.c#L34) · [迁移用例](../web/backend/test/desktop-planting-import.test.mjs) · [库存用例](../web/backend/test/ranch-storage.test.mjs)

副产品和幼崽两处保留量控件的 DFM 均为五位数字、范围 0 至 99999、步长 100。设置窗读取文本，空文本分支装入字面值「0」；保存时在 `0x68b66a` 和 `0x68b83d` 直接取编辑框文本，再分别写回两个键。网页已改用相同步长和输入长度，并在导入、编辑和保存时保留五位以内的前导零。旧库中已保存的长整数仍可原样显示。已补入「00007」、上界步进和 SQLite 重开用例，待统一运行。[副产品控件](QQHelper_1547_UI_Inventory.md#L747) · [幼崽控件](QQHelper_1547_UI_Inventory.md#L761) · [设置装载](../_decomp/functions/0x68c840.c#L416) · [浏览器用例](../web/frontend/test/ranch-sale-filters.mjs)

原版设置窗分别读取 MCAutoSale 和 MCCubAutoSale。网页现在按相同布尔读法解析显式值。隔离测试从压缩配置读入副产品开关文本 "false"、有效名单和保留量 10，重新打开 SQLite 后只提交 32 号的超量 7 件。随后仅导入数值 0 即可关闭出售，名单和保留量仍在。幼崽测试以数值 1 开启，对库存 5、保留 2 的 31 号提交 3 只。原版分别读取开关、名单和保留量。此前网页要求一次导入三项才能开启，现支持仅导入开关并沿用账号原有名单和保留量。同批显式给出的名单或保留量无法解析时，仍跳过该次开启。单独导入开关的修改待统一验证。[原版复选框](../_decomp/functions/0x68c840.c#L435) · [控件回放](../tools/qqhelper-ranch-bird-reward-settings-replay.py) · [设置导入与出售回归](../web/backend/test/ranch-storage.test.mjs)

副产品名单另经实际工作器的自动出售入口验证。导入原版格式的两份名单、开启副产品自动出售并设置保留 10，再重开 SQLite。仓库里 32 号有 17 件，205 号和 7 号分别有 10 件和 9 件，另有两种名单外库存。工作器只提交一笔出售 32 号 7 件，随后回读仓库。再单独导入空的 `MC.Sale`，下一轮没有出售请求，幼崽名单仍为「32,1605,83」。测试拦截了游戏请求，未验证线上成交。[设置导入至出售表单的回归](../web/backend/test/ranch-storage.test.mjs)

原有出售编号 31、32 均转为保留时，原版仍调用配置写入接口，对应的 `MC.Sale` 或 `MC.CubSale` 值为空文本。网页导入区分空值和缺键：只提供一个空名单键时，该名单清空，另一份仍保留此前的编号与次序。两个方向分别在隔离 SQLite 库重开后验证。[原版空名单回放](../tools/qqhelper-ranch-sale-save-replay.py) · [导入与重开回归](../web/backend/test/desktop-planting-import.test.mjs)

多项出售名单沿用原版逗号分隔的写入格式。保留已选的隐藏编号 32，依次追加两个可见编号后，原版向 `MC.Sale` 写入「32=1,205=1,7=1」，向 `MC.CubSale` 写入「32=1,1605=1,83=1」。将这两段原样文本封装为压缩设置，经网页导入并重开隔离 SQLite 库，两份名单分别读回「32,205,7」和「32,1605,83」。本例未提供自动出售开关，导入后两项仍关闭。[原版序列化回放](../tools/qqhelper-ranch-sale-save-replay.py) · [导入与重开回归](../web/backend/test/desktop-planting-import.test.mjs)

设置保存回放从编号 31 和 32 均标为售出的内存名单开始。模拟库存筛选后，31 在当前保留列表，32 未出现在两个可见列表中。执行原版保存循环及字符串序列化，副产品和幼崽两次传给配置写入接口的键分别为 `MC.Sale` 和 `MC.CubSale`，值均为 `32=1`。可见的 31 被移除，隐藏的 32 保留，与网页筛选后「全部保留」的浏览器结果一致。回放截取写入参数，未修改实际账号配置文件。[原版保存回放](../tools/qqhelper-ranch-sale-save-replay.py) · [网页筛选回归](../web/frontend/test/ranch-sale-filters.mjs)

行搬移后的 `0x690d44` 调整列表选中行，再按页签调用 `0x690e80` 或 `0x691db0` 更新按钮。两页各回放四种列表组合：保留侧非空才启用售出按钮，出售侧非空才启用保留按钮，两侧为空则全部禁用。网页「全部售出」「全部保留」现按库存筛选所得候选的勾选状态分别启用。Chrome 验证了已全部勾选、已全部取消、两种状态混合的情况。最终写入的键值另见下方设置保存回放。[原版按钮回放](../tools/qqhelper-ranch-sale-lists-replay.py) · [网页按钮回归](../web/frontend/test/ranch-sale-filters.mjs)

「全部保留」绑定原版 `AllRTLClick`（`0x690bd8`）。在保留页预置一行，出售页分别放入 0、1、3 行，以内存替身承接列表控件调用，执行原版页签分支和搬移循环。副产品和幼崽两页共六组回放均按原顺序将出售列表的名称与对象指针对追加到本页保留列表，然后清空本页出售列表，另一页未被改动。这组回放止于后续处理 `0x690d44` 之前。[原版行搬移回放](../tools/qqhelper-ranch-sale-lists-replay.py) · [网页筛选与保存回归](../web/frontend/test/ranch-sale-filters.mjs)

原版出售设置的「仅显示仓库有的」和「仅显示背包有的」都绑定 `OnlyIHaveClick`。牧场窗体的方法地址为 `0x6914ec`，在 `0x69152c–0x691537` 按当前出售页选择分支。网页两种名单各自读取候选，已修复打开幼崽名单时短暂显示上一份副产品候选的问题。离线 Chrome 从两份都勾选 31、32 的名单开始，仅显示库存 31 时点击「全部保留」，取消筛选后确认 32 仍勾选；最终点击「保存设置」才写入两份名单。该回归覆盖网页的隐藏勾选行为。[原版窗体控件](QQHelper_1547_UI_Inventory.md#L745) · [网页筛选和保存回归](../web/frontend/test/ranch-sale-filters.mjs)

原版设置窗在 `0x68c840` 按键装载自家牧场、普通和金钻窝棚、两种购料币种、飞鸟奖励、精灵、科研和售出设置。`0x68b637/0x68b80a` 将出售选择序列化为逗号分隔的编号和值，再分别保存到 `MC.Sale` 与 `MC.CubSale`。`0x6ad812` 按编号取值，只有值为 `1` 才进入超量出售。[设置窗](../_decomp/functions/0x68c840.c) · [原版分隔符](../_decomp/functions/0x42b23c.c)

网页现可导入补草和购草开关、窝棚开关及指定幼崽、背包优先及后备排行、图鉴、大厅币种、两套飞鸟奖励、精灵玩具、科研目标、工作休息时间及两份出售名单。明确的空名单会清空该类选择，格式损坏的名单沿用旧值。自动出售可以单独导入开关，文件中缺少的名单和保留量沿用账号设置。同批显式给出无法解析的名单或保留量时，跳过开启操作。回归使用压缩的设置样本，用户历史文件仍待联验。[迁移实现](../web/backend/src/desktopRanchSettings.ts) · [迁移回归](../web/backend/test/desktop-planting-import.test.mjs)

旧版出售名单按文本名称匹配。原版将库存编号转成十进制文本，再由 `0x42a880` 按名称查值。导入时 `031=1` 不会误选编号 31；带双引号的标准条目和同名首条优先都在压缩样本中验证。副产品与幼崽默认保留量在原版初始化时分别写为 200。[原版按名读取](../_decomp/functions/0x42a880.c) · [保留量初始化](../_decomp/functions/0x6bec70.c#L78)

出售时，副产品和幼崽分别在 `0x6ad7e2`、`0x6adbce` 起比较库存与保留量的高低两部分。幼崽分支在 `0x6adbb8` 调用 JSON 整数访问器。网页导入按相同的整数读法恢复保留量。隔离回归从压缩配置导入副产品保留量「+$A」，重开数据库后，17 件库存提交出售 7 件，恰有 10 件的库存跳过。幼崽保留量 2.5 取偶为 2，5 只库存提交出售 3 只。隔离样本中，100005 只幼崽保留 100002 只后出售 3 只，保留 9007199254740993 时两类库存均跳过出售。该值重开 SQLite 后仍完整，离线 Chrome 也验证了修改名单时保留量原文不变。[浏览器回归](../web/frontend/test/ranch-sale-filters.mjs) · [导入及出售回归](../web/backend/test/ranch-storage.test.mjs)

**旧配置的负数和出售数量位宽。** 原版将库存的有符号 32 位数扩展到 64 位再与保留量比较。达到出售条件后，在 `0x6ad847` 和 `0x6adc33` 作 32 位减法。网页导入现保留完整的有符号 64 位保留量，并按原版计算表单数量。待验样例中，17 件库存遇到旧配置「-$1」提交 18 件，遇到 -2147483648 则提交 -2147483631。幼崽保留量 -9223372036854775808 以十进制文本保存，100005 只库存减去保留量的低位后提交 100005。仓库窗口也按显示行的有符号数量提交。另有回包数量 4294967295 的样例，显示和提交均为 -1，业务拒绝后回读。设置窗的保留量编辑范围为 0 至 99999。上述数量是客户端表单值，服务端接受范围和扣减结果待验。[REA 机器码](evidence/QQHelper_1547_Ranch_Signed_Sale_Reserve.json) · [原版出售参数](../_decomp/functions/0x6e0d04.c#L489) · [仓库及幼崽用例](../web/backend/test/ranch-storage.test.mjs)

**关闭时最小化的导入。** 原版牧场设置窗在 0x68d475–0x68d494 将 CloseIsMin 的布尔读取结果交给复选框。网页将这一共享键解析一次并写入同一账号的农、牧两页。压缩配置以文本 "false" 建号时两页均开启，缺键导入及重开 SQLite 后均保留；再以数值 0 导入，两页都关闭，另一账号保持开启。此处验收的是配置迁移，浏览器标签页关闭仍由浏览器处理。[原版设置读取](../_decomp/functions/0x68c840.c#L569) · [设置导入回归](../web/backend/test/desktop-planting-import.test.mjs) · [桌面托盘分派回放](../tools/qqhelper-tray-close-replay.py)

**定时到达动作的选择值。** 在原版 0x68d459–0x68d470 回放设置读取，整数访问器返回的低 32 位作为下拉框索引。文本 "00" 和数值 0.5 得 0；文本 "01"、"+$1"、布尔真及未加引号的 9007199254740993 均得 1。网页导入现分别恢复“退出程序”和“关闭电脑”的设置值；缺键或索引超出两个支持项时保留原设置。测试在原版控件调用前停止，网页端只检查解码结果。[原版读取](../_decomp/functions/0x68c840.c#L564) · [索引回放](../tools/qqhelper-ranch-bird-reward-settings-replay.py) · [导入回归](../web/backend/test/desktop-planting-import.test.mjs)

**定时结束在重新开窗时的显示。** 原版先读 OnlyOneTime，开启时将 WorkUntil 的复选框清零，关闭时才以保存的 WorkUntil 值显示。导入应分别恢复两个共享配置值，不能提前将保存的定时结束开关清零。网页现在按原版布尔读法导入显式数值、文本和 null；缺键仍保留旧值。离线 Chrome 逐一重开四种组合，验证仅本次有效的勾选、定时停止的显示以及打开页面时没有保存请求。这些检查未执行退出或关闭电脑动作。[原版设置读取](../_decomp/functions/0x68c840.c#L538) · [控件指令回放](../tools/qqhelper-ranch-bird-reward-settings-replay.py) · [导入回归](../web/backend/test/desktop-planting-import.test.mjs) · [浏览器回归](../web/frontend/test/ranch-research-options.mjs)

牧场设置的定时结束、仅本次有效、时长、动作及关闭时最小化也可从原版设置文件迁移。窗体分别读取 `WorkUntil`、`OnlyOneTime`、`WaitTimeDoApp`、`DoTypeApp` 和 `CloseIsMin`。两个布尔值分别保存，重新打开设置窗时按原版规则显示勾选。动作索引 0 和 1 对应退出程序和关闭电脑；网页运行时仍执行账号级停止。最小化设置值可迁移，浏览器托盘行为仍是环境差异。[原版窗体读取](../_decomp/functions/0x68c840.c#L538) · [动作索引](QQHelper_1547_UI_Inventory.md#tmcoptionform)

## 牧场寻宝的发送、回读和宝箱时刻

寻宝首页、挖掘和开箱分别以 `0x1c`、`0x1d`、`0x1e` 调用共用牧场发送器。网页此前对挖掘和开箱只发一次，首页也未按不可读正文重试。现在三种动作分别使用最多四次的发送流程，识别无法解码的正文、精确的 `timeOut` 与 64 位整数 `ecode=-10000`。第四次可解码时，动作回调仍按 `ecode` 的文本值「0」确认。其他业务拒绝直接结束发送。挖掘和开箱返回失败时，`0x6b9c23` 与 `0x6b9aec` 各回读首页一次。若该读回也失败，原版保留旧地图给下一次巡检，网页已恢复这一点。[原版首页](../_decomp/functions/0x6b812c.c#L79) · [REA 挖掘与开箱](evidence/QQHelper_1547_Ranch_Treasure_Dispatch.json) · [共用重试](evidence/QQHelper_1547_Ranch_AutoSale_Retry.json) · [寻宝用例](../web/backend/test/ranch-treasure.test.mjs)

原版用两个镐头字段的低 32 位相加，按有符号结果决定能否挖掘。网页已采用相同合计。回读宝箱使用服务器 `stamp` 转换后的 Delphi 日期，开启后用确认时的牧场日期加等待秒数。巡检严格比较已保存日期，原始 Unix 秒相等时仍需以该日期比较为准。开箱回执里的 `pkg[].name` 和 `num` 按文本读取，保留长整数和数量前导零。待验场景覆盖 206、截断正文、末次仍带超时提示但业务成功、回读失败后续挖、镐头溢出及首次开箱的日期差。实际地图和奖励到账待实号核对。[寻宝对照](QQHelper_1547_Function_Parity.md#desktop-ranch-treasure) · [工作器实现](../web/backend/src/workers/modules/ranchTreasure.ts) · [寻宝用例](../web/backend/test/ranch-treasure.test.mjs)

## 首页金钻余额与概览显示

网页切换授权时也会清除自家首页的昵称、等级、草量、进度、动物列表和科研槽。回归中，旧账号有 72 棵牧草、一只动物和一个科研槽；清除授权后，工作器立即返回空昵称、零等级和草量、空动物及科研列表。随后返回的旧账号首页也未恢复这些字段。此处验证网页账号隔离，原版同进程切号行为仍按文末场景验收。[工作器回归](../web/backend/test/ranch-atlas.test.mjs)

**首页金钻余额。** 原版在 `0x6a52c7–0x6a52da` 读取根字段 `goldDiamond`，把整数的低位和高位分别写入牧场对象 `+0x38` 与 `+0x3c`。网页购崽与补栏现以完整整数比较余额，金钻栏的悬浮提示可显示完整数值。隔离首页依次返回未加引号的 9007199254740993、文本「+$2A」和零，购崽余额分别为 9007199254740993、42 和 0。最后一份回包另带 `wage=999`，金钻栏仍显示零。[首页与余额回归](../web/backend/test/ranch-atlas.test.mjs) · [购崽余额读取](../web/backend/src/workers/modules/ranchShop.ts)

离线 Chrome 回归同时挂载主工作区和牧场 2.0。两处「金钻 / 猎人」的悬浮提示均显示「9,007,199,254,740,993 · 猎人甲」。同一页面依次刷新为 42 和 0 后，两处提示都采用新余额。该用例以网页状态为输入，与下文从 CGI 读取余额的回归分别验证显示和解析。[浏览器回归](../web/frontend/test/ranch-gold-balance.mjs)

网页更换或清除账号授权时会清空牧场的「金钻 / 猎人」栏。此前精确金钻字段已清空，概览仍会显示上个账号的近似余额和猎人状态。工作器回归在旧首页请求尚未返回时清除授权，确认栏位立即复位，迟到首页也无法恢复旧值。离线 Chrome 验证两套概览均显示「0 · —」。这是网页的账号隔离行为；原版同进程切号后的状态仍待现场验证。[工作器回归](../web/backend/test/ranch-atlas.test.mjs) · [浏览器回归](../web/frontend/test/ranch-gold-balance.mjs)

## 金钻窝棚容量与自家补草

**喂罐、延迟收获与自动训练的导入。** 原版设置窗分别读取 MCUseTool、NOHarvest、AutoMCFreshExp、AutoMCFreshExpOnly。网页现在对这四个牧场键使用相同的布尔读法。压缩设置中数值零关闭智能喂罐，空字符串关闭延迟收获，文本 "0" 开启每日训练，null 关闭另一训练模式。另一次隔离登录从文本 "0" 开启喂罐，先请求工具目录，成功读取自家首页后再读背包，重复登录初始化没有再次取目录。共享键 NOHarvest 的农场导入逻辑保持原有规则。[原版设置读取](../_decomp/functions/0x68c840.c#L99) · [指令回放](../tools/qqhelper-ranch-bird-reward-settings-replay.py) · [配置导入](../web/backend/test/desktop-planting-import.test.mjs) · [登录请求顺序](../web/backend/test/ranch-daily.test.mjs)

**工作休息与定时校时。** 原版设置窗分别将 MCWorkRest 和 MCCheckTime 的布尔读取结果交给工作休息及校时控件。网页此前导入非布尔值时只恢复分钟数，两个开关沿用目标账号旧值。三组压缩配置验证了单独启用任一项及两项都关闭；工作 30 分钟、休息 7 分钟、每 240 分钟校时均独立保留，也没有写入农场配置。这里核对的是设置装载与导入；原版运行中保存设置后实际触发的时刻仍待现场验收。[原版工作休息读取](../_decomp/functions/0x68c840.c#L479) · [原版校时读取](../_decomp/functions/0x68c840.c#L521) · [控件回放](../tools/qqhelper-ranch-bird-reward-settings-replay.py) · [设置导入回归](../web/backend/test/desktop-planting-import.test.mjs)

**关闭自动签到。** 原版设置窗将 MCLoginSign 的布尔读取结果直接交给复选框。网页旧设置导入现在区分数值 0 与非空文本 "0"：数值 0 或 null 允许旧版签到和月签，文本 "0" 或 "false" 关闭两者。四次隔离回归均从相反的账号设置开始，逐项核对登录签到入口发出的请求。移动礼包查询和敲罐的查询、提交在两种开关状态下均执行。[原版窗体读取](../_decomp/functions/0x68c840.c#L124) · [签到入口对照](QQHelper_1547_Function_Parity.md#desktop-signin) · [登录回归](../web/backend/test/ranch-daily.test.mjs)

**不开福袋与自动寻宝。** 原版设置窗在 0x68ca30–0x68ca6e 依次读取 NOMCFullBag 和 AutoXunBao，前者勾选即禁止开袋，后者勾选即允许自动寻宝。网页此前忽略文本或数值形式的设置，可能在导入要求禁用福袋后继续尝试四种福袋。四组压缩配置从相反的已有设置导入，逐组检查四种福袋的尝试次数以及一个已到期初级宝箱的领取请求。两项都关闭自动动作时没有开袋或领取请求；只允许其中一项时仅发送对应动作。这里核对的是请求，未认定奖励到账。[原版设置读取](../_decomp/functions/0x68c840.c#L129) · [设置窗回放](../tools/qqhelper-ranch-bird-reward-settings-replay.py) · [工作器回归](../web/backend/test/desktop-lucky-bags.test.mjs)

**首页自动刷新与猎人保护。** 原版设置窗分别读取 RefreshMyPasture 和 isHunter。网页现在将非空文本按开启、数值零按关闭导入。隔离测试先用文本 "0" 启用每 37 分钟刷新，再以数值 0 关闭并保存 59 分钟；已安装的 37 分钟回调仍读首页一次，操作频率采样使用新值 59，没有另装 59 分钟计时器。好友用例以文本 "false" 加载猎人保护，在守卫和草量门槛下核对补草请求。[原版设置窗](../_decomp/functions/0x68c840.c#L54) · [控件指令回放](../tools/qqhelper-ranch-bird-reward-settings-replay.py) · [刷新回归](../web/backend/test/scheduler-domain-rest.test.mjs) · [守卫与补草回归](../web/backend/test/ranch-friends.test.mjs)

**一键设置的档位索引。** 原版在 0x68d3af–0x68d3c6 取 MCOneKeySet 整数的低 32 位作为控件索引。网页此前只导入普通非负整数，现能从文本和超过 JavaScript 安全整数范围的原始数值恢复档位。压缩设置回归中，"00" 选默认、9007199254740993 选秒偷、"+$2" 选安全；缺键或索引 3 不导入档位。只加载已有档位时，另存的偷取延时仍按自己的开关恢复。农场编号独立读取。[原版控件读取](../_decomp/functions/0x68c840.c#L533) · [控件索引回放](../tools/qqhelper-ranch-bird-reward-settings-replay.py) · [档位导入回归](../web/backend/test/desktop-planting-import.test.mjs)

**批次休息与偷取延时。** 原版设置窗独立读取 MCScanFriendRest 和 MCScroungeDelay。网页旧配置导入曾忽略数值零与非空文本。隔离回归从关闭批次休息开始，导入文本 "0" 后按每两位符合条件的好友休息；固定随机数时，在第二位与第三位之间请求等待 15 秒，低等级好友留给后续定时器。另一个开关以数值 0 关闭，仍保留牧场自己的 600 毫秒延时上限，同一配置的农场 900 毫秒没有覆盖它。该用例记录调度请求的等待时长，不依赖真实等待。[原版批次休息](../_decomp/functions/0x68c840.c#L504) · [原版偷取延时](../_decomp/functions/0x68c840.c#L161) · [控件回放](../tools/qqhelper-ranch-bird-reward-settings-replay.py) · [好友回归](../web/backend/test/ranch-friends.test.mjs)

**好友等级门槛与周期小手。** 原版设置窗分别读取 MCLowLevel 和 MCHelpScan，两项均使用布尔访问器。压缩旧配置把前者写作数值 1、后者写作非空文本 "false" 时，网页现能从原先均关闭的状态启用两项。隔离工作器使用牧场的 3 级门槛与 21 分钟间隔；只访问达到门槛的好友，距首次查询 21 分钟尚差 1 毫秒时不再查询，到达该时刻后才发第二次小手请求。同份配置中的农场 17 分钟间隔没有影响牧场。[原版设置窗](../_decomp/functions/0x68c840.c#L139) · [指令回放](../tools/qqhelper-ranch-bird-reward-settings-replay.py) · [导入至定时巡检回归](../web/backend/test/ranch-friends.test.mjs)

**白名单与全局禁偷的导入。** MCNoScrounge 是全局开关；MCWhiteNoScrounge、MCWhiteNoHelp 和 MCWhiteGift 各有独立的原版复选框。导入现在区分数值零、空字符串和非空文本。隔离回归保持全局禁偷关闭，启用白名单禁偷与禁止帮忙：一位好友用精确长 UID 保护，另一位用旧 QQ 保护，普通牧场仅进入未受保护的好友。大厅另用数值 1 开启白名单禁止帮忙，仍读取名单内好友的大厅详情，但只对名单外好友发起抚摸。旧送礼开关随设置保存，原版旧送礼入口已停用。[原版设置读取](../_decomp/functions/0x68c840.c#L464) · [控件回放](../tools/qqhelper-ranch-bird-reward-settings-replay.py) · [普通好友回归](../web/backend/test/ranch-friends.test.mjs) · [大厅抚摸回归](../web/backend/test/ranch-high-hall.test.mjs)

**好友清理、赶产和补草。** 设置窗分别装载 MCFriendHelp、FriendPost、FullPost 和 AutoFeed。压缩旧配置中，数值 0 关闭好友清理，非空文本 "false" 开启好友赶产，非空文本 "0" 开启补草，空字符串关闭满经验赶产。隔离回归让打蚊经验已满、好友草量为 5：读取好友名单与首页后没有补草；随后只导入 FullPost=1，工作器向同一好友提交补草 5 棵。模拟授权失效回执终止了后续读回。[原版设置读取](../_decomp/functions/0x68c840.c#L151) · [原版控件回放](../tools/qqhelper-ranch-bird-reward-settings-replay.py) · [好友工作器回归](../web/backend/test/ranch-friends.test.mjs)

**自家清理与赶产。** 原版设置窗在 0x68c8a3–0x68c8e1 分别将 MyMCHelp 和 MyPost 读入两个复选框。旧设置导入现在能用数值零或空字符串关闭，也能用非空文本开启。隔离工作器从两个相反的设置出发，同时提供蚊子、便便和可赶产动物；四组回归分别核对清理与赶产。只开启清理时先打蚊再收便便，只开启赶产时仅提交一次赶产，两者关闭时均未派发。[原版设置读取](../_decomp/functions/0x68c840.c#L64) · [控件回放](../tools/qqhelper-ranch-bird-reward-settings-replay.py) · [请求回归](../web/backend/test/ranch-friends.test.mjs)

**补草与购草的旧配置。** 原版设置窗分别将 AutoBuyFood 和 AutoBuyFeed 读到补草、缺草时购买两个控件。补草例程先检查前者，再比较草槽阈值；背包不足时才读取购草开关。网页现按原版布尔读法导入这两个键。隔离工作器从相反配置开始，导入数值零关闭补草后，即使购草开启且草槽为空也没有发包。仅开启补草时，草量等于阈值 500，读取背包后添加 24 棵；同时开启购草时，模拟 VIP 草槽缺口 2100 棵、首次购买报参数错误，工作器改购 1000 棵并读包，再添加 2100 棵。测试核对了请求和返回数据，实际余额和库存仍待实号记录。[原版补草例程](../_decomp/functions/0x6a66b8.c#L74) · [设置窗指令回放](../tools/qqhelper-ranch-bird-reward-settings-replay.py) · [导入至补草回归](../web/backend/test/ranch-harvest.test.mjs)

**自家首页缺少草量。** 原版在 `0x6a54bd` 读取 `animalFood`，将其低 32 位保存到草槽，按有符号值小于 5 设置缺草标记。原版指令回放覆盖 0、4、5、8 和低位全为 1。网页此前在有效首页缺少该字段时跳过补草，并会用 `grass` 替代显示。现按原版读为零。隔离首页只带 `grass=999` 时显示 0；开启自动补草后读到库存 8 棵，提交 8 棵，回读草槽为 8 后解除缺草限制。[原版取值与门槛回放](../tools/qqhelper-ranch-cache-clock-replay.py) · [显示与补草回归](../web/backend/test/ranch-harvest.test.mjs)

购草动作 74 的每笔回包先进入 `0x6e2554` 的统计分支，再由购草例程判断是否暂停或改买 1000 棵。原版以完整整数 `code=1` 确认购买，只在清理后的 `direction` 非空时写该文本。原版格式化例程回放确认，标签两侧的空格保留；遇到空标签 `<>` 时移除该标签并结束这一轮清理，NUL 后的内容保留。网页以前只处理最后一笔购买回包，还会添加「购买牧草：」前缀或使用通用提示。隔离补草回归中，2100 棵回包和随后 1000 棵回包按顺序分别确认；第二笔只有通用提示时不多写日志，确认结果仍允许接着添加牧草。[原版购草](../_decomp/functions/0x6a743c.c#L51) · [统计分支](../_decomp/functions/0x6e2554.c#L1143) · [文本清理](../_decomp/functions/0x6cc8a8.c) · [购草回归](../web/backend/test/ranch-harvest.test.mjs)

背包读取例程只在找到牧草行时写库存字段 `+0x1c4`。隔离执行原版 `0x6a3384`，依次返回两条牧草（40 和 24）、空数组、仅含其他道具、明确的零库存、再次为空，五次读出的库存依次为 24、24、24、0、0。网页已让同一授权下的背包观察和自动补草共享最后一次确认的牧草数量。关闭购草时，先读到 24、再收到无牧草行的有效背包，补草仍提交 24；明确返回零库存后只读背包。网页重新授权时清空该缓存，避免使用上一账号的数据。这里核对的是客户端发包，服务器能否实际添加取决于当时库存。[原版库存写入](../_decomp/functions/0x6a3384.c#L201) · [补草数量读取](../_decomp/functions/0x6a66b8.c#L103) · [会话与补草回归](../web/backend/test/ranch-harvest.test.mjs)

补草回执的 `total` 按低 32 位写入草槽，`added` 以完整有符号 64 位判断是否已添加，成功日志保留数量文本。原版访问器回放中，「0024」确认添加 24 棵并显示「添加牧草+0024」。一般业务负码与正添加量可以同时出现，添加结果取正添加量。购草前以 64 位牧场余额比较「本次数量 × 60」的有符号 32 位结果。购买超过 1000 棵且回包同时含「请求参数错误」和「金币不够」时，资金恢复先执行。已加入四次 HTTP 503 耗尽的待验场景，预期草槽保留原值。[原版补草](../_decomp/functions/0x6a66b8.c#L125) · [原版购草](../_decomp/functions/0x6a743c.c#L51) · [补草回归](../web/backend/test/ranch-harvest.test.mjs)

**自家补草和购草的发送与回读。** 两个入口在 `0x6a6833` 和 `0x6a74a4` 调用通用牧场发送器。网页现复用该发送器的四次上限。不可解码、精确的 `timeOut` 和完整的 `ecode=-10000` 会重试，第四份可解码的超时回包由各自的动作字段判定。HTTP 非 200 的正文按传输失败处理。补草收到可解码回包后，`0x6a685b` 写入草量，缺失的 `total` 和 `added` 均按零读取，`0x6a685e` 标记此次需要首页回读。仅补草传输重试耗尽时没有这个标志。购草确认取 `code=1`。首轮补草进入购草分支后，`0x6a6997–0x6a69a6` 直接重新读包并补草一次。网页移除了原先对购草确认结果和第二份库存数量的额外限制。待验场景覆盖第四份超时回包、缺失草量后改按新缺口申请、购买未确认且库存仍不足，以及第二轮仍失败并购草后结束补草作业。[REA 补草回执与续轮](evidence/QQHelper_1547_Ranch_Own_Grass_Receipt.json) · [原版购草入口](../_decomp/functions/0x6a743c.c#L48) · [待验用例](../web/backend/test/ranch-harvest.test.mjs)

**背包读回失败后的库存。** `0x6a677a` 调用背包读取，返回后直接检查牧场对象中已有的牧草库存。背包解析失败时经 `0x6a3ac7` 收尾，原先记在 +0x1c4 的库存仍有效。补草回包表示失败后，`0x6a6982–0x6a6992` 再读取该库存来决定是否购草。网页已在背包传输失败后沿用上次库存，并在补草失败后采用此时最新的库存。待验场景分别模拟背包四次 HTTP 503 后沿用 24 棵，以及添加请求期间库存从 20 增至 900 棵、满足 700 棵缺口而跳过购草。[原版背包解析](../_decomp/functions/0x6a3384.c#L100) · [原版补草](../_decomp/functions/0x6a66b8.c#L179) · [待验用例](../web/backend/test/ranch-harvest.test.mjs)

**普通牧场的金钻窝棚与补草。** 自家首页 `0x6a53c5–0x6a54bd` 对窝和棚分别检查根字段：`wo_zj/peng_zj` 的完整有符号整数大于 1，或对应的 `wo_tj/peng_tj` 完整整数等于 6，即给一栏。两条件同时满足仍只给一栏。有效 VIP 一级给窝另加一栏，三级给棚另加一栏。原版指令回放固定 VIP 判定，分别得到窝/棚 2/2、0/1、2/1；模拟首页原文覆盖了最大有符号 64 位数，以及低位等于 6、全值却不等于 6 的 4294967302。补栏回归核对了扣除在养动物后的实际放养顺序。[原版首页字段与容量](QQHelper_1547_Function_Parity.md#desktop-ranch-stock-fallback) · [补栏回归](../web/backend/test/ranch-harvest.test.mjs)

原版把首页 `animalFood` 的低 32 位写入牧场对象，按有符号值小于 5 设置缺草标志。背包逐行匹配完整的 `type=4`、`tId=40`，最后一条匹配行的 `amount` 低 32 位作为库存。在关闭自动购草的隔离回归中，首页草量 9007199254741491 对应 499，背包库存 9007199254741017 对应 25。其后两行编号仅低位相同，实际仍只添加 25 棵。草槽缺口按有符号 32 位减法计算，回绕为非正数时只读背包。有效首页缺少草量时按零处理。[原版库存读取](../_decomp/functions/0x6a3384.c#L201) · [原版补草数量](../_decomp/functions/0x6a66b8.c#L102) · [补草回归](../web/backend/test/ranch-harvest.test.mjs)

## 饲养大厅列表

大厅抚摸扫描在 `0x6af7d5`、`0x6af7da` 分别比较候选 QQ 与名册 QQ 的高、低 32 位。网页此前把长 QQ 转成 Number 后丢弃，连大厅详情都没有读取。现在候选和名册按完整号码匹配，详情与抚摸表单也保留十进制原值。白名单继续按具体 UID 保护同号的不同好友。待验用例含两个相邻的长 QQ，以及同号的一位名单内好友和一位名单外好友。[候选遍历](QQHelper_1547_Function_Parity.md#desktop-ranch-high-friend-order) · [大厅用例](../web/backend/test/ranch-high-hall.test.mjs)

普通动物表在 `0x75b763` 读取记录中的阶段日期，正值才在 `0x75b796` 交给日期格式化函数。该日期已包含牧场的八小时时差。网页此前用 Unix 时间和浏览器的上海历史时区格式化，1990 年夏季会额外加一小时。普通动物、科研、大厅和飞鸟的绝对时间现直接格式化保存的牧场日期；旧快照仅有毫秒时间时按固定八小时时差还原。已加入 1990-07-01 00:00 UTC 显示为 08:00 的浏览器用例，待统一运行。[原版日期换算](../_decomp/functions/0x6cdb5c.c) · [网页格式化](../web/frontend/src/utils/friendListTime.ts) · [动物表用例](../web/frontend/test/ranch-animal-table.mjs)

自家大厅在收获、购料、喂养、加速及逐项出售的函数入口分别检查代管标志。原先网页只在每轮开始时检查，若购料等待期间另一份自家首页开启代管，仍会继续喂养。现每次提交前读取当前标志，已确认操作仍按本轮结果记账并回读。已为五个操作分别加入中途进入代管的离线用例，待统一运行。[购料入口](../_decomp/functions/0x69fd68.c#L63) · [喂养入口](../_decomp/functions/0x6a044c.c#L57) · [加速入口](../_decomp/functions/0x6a0b58.c#L59) · [收获入口](../_decomp/functions/0x6a0124.c#L65) · [出售入口](../_decomp/functions/0x6a06a8.c#L58) · [大厅用例](../web/backend/test/ranch-high-hall.test.mjs)

原版金钻罐头购买经过购料入口 `0x69fd68`，该入口和好友抚摸均读取当前自家牧场的代管标志。网页已有的大厅回读失败分支保留最后一份确认首页，因此仍可阻止购罐头。本次另修正了自家大厅作业排队以及好友详情返回后仍引用旧首页的问题。作业开始时重新取自家大厅，好友额度在好友轮开始时读取，每只动物提交抚摸前重新检查当前代管标志。已补上两项待验用例：大厅回读失败后购罐头请求数为零，以及两栏之间进入代管后仅向第一栏提交抚摸。[购料入口](../_decomp/functions/0x69fd68.c#L63) · [抚摸入口](../_decomp/functions/0x6a08dc.c#L57) · [大厅用例](../web/backend/test/ranch-high-hall.test.mjs)

原版解析自家大厅时比较代管到期日期与当前牧场时钟，并把结果保存到牧场对象的 +0x1bc。收获、购料、喂养、加速、出售和好友抚摸均读取此标志。网页原先每次处理都按当前时间重算，可能在同一份大厅首页上提前恢复操作。现按确认回执保存代管状态，下一份确认的自家大厅首页重新计算，计算保留牧场时钟的毫秒。已加入跨过到期点 250 毫秒后分别使用旧首页和重新读取首页的待验用例。[原版标志写入](../_decomp/functions/0x69f248.c#L437) · [收获入口](../_decomp/functions/0x6a0124.c#L65) · [抚摸入口](../_decomp/functions/0x6a08dc.c#L57) · [工作器用例](../web/backend/test/ranch-high-hall.test.mjs)

大厅首页把 `feedListJson[].stamp` 经 `0x6cdb5c` 换算后写入每栏记录的 +0x10；成功喂养的回执也更新该字段。自家收获比较牧场时钟是否已到这个日期，好友抚摸在 `0x69fa1a–0x69fa21` 比较同一字段，相等即跳过。网页的巡检、收获、首槽加速、好友抚摸及列表显示现均使用换算后的日期。大厅快照保留毫秒时间以支持绝对时间显示。新增待验场景区分新快照在日号 45000 的整秒边界显示 6 秒与旧快照显示 5 秒。[原版大厅首页](../_decomp/functions/0x69f248.c#L327) · [喂养回执](../_decomp/functions/0x6a044c.c#L82) · [自家收获](../_decomp/functions/0x6af230.c#L60) · [大厅实现](../web/backend/src/workers/modules/ranchHighHall.ts) · [浏览器用例](../web/frontend/test/ranch-bird-table.mjs)

科研槽的 `endtime` 在窝、棚两处分支都经 `0x6cdb5c` 换算后才写入槽记录。与实时普通动物按读取时钟加相对秒数的算法不同，这里先存 UTC 日期再加八小时。网页现以此日期判断自家巡检和科研收取是否到期，并随快照传给科研表。旧网页快照仍可用毫秒时间显示。日号 45000 当天第 1 秒查看第 7 秒结束的科研，按此回包日期换算应显示 6 秒；同一时刻用旧快照换算显示 5 秒。两种快照以及恰在结束秒的巡检分支都已加入待验用例。[原版科研解析](../_decomp/functions/0x6a8ae4.c#L150) · [网页科研表](../web/frontend/src/components/System20View.tsx) · [浏览器用例](../web/frontend/test/ranch-bird-table.mjs)

科研计时、大厅收获倒计时、栖息和觅食飞鸟分别在 `0x75bba3`、`0x75bd73`、`0x75bf92`、`0x75c006` 调用同一个日期差格式化函数。网页三个页面现按 Delphi 日期差显示整时、整分和整秒；到期时仍显示各自的「科研完毕」「空闲」或「可收获」。飞鸟快照另保留从开始日期加上时长得到的到期日期，休息状态先加两小时，再应用 VIP 减时。科研和大厅在绝对时间模式下也会把非正 Delphi 日期显示为空。新增浏览器场景在 Delphi 第 45000 天零点开始，以第 1 秒查看第 7 秒的截止时刻，三个页面均预期显示 5 秒。以上分支已静态核对，统一回归尚待运行。[原版格式化](../_decomp/functions/0x6ccc0c.c) · [休息日期计算](../_decomp/functions/0x6af940.c#L345) · [浏览器用例](../web/frontend/test/ranch-bird-table.mjs)

原版从 `gameVIPJson` 分别写入各等级的牧草容量、抚摸次数和免费加速次数，按等级文本构造键。原版文本访问器回放中，数值 3.7 读成「3」，字符串「03」保留前导零。网页此前要求两项大厅额度同时为整数，缺一项会连同草槽容量一起丢弃。现在三个字段独立读取。有效 VIP 查不到对应等级时，大厅帮助额度和草槽容量均按零处理；到期后恢复普通账号的五次抚摸和容量 1000。随附 XML 包含等级 1 到 8。隔离用例中，有效九级账号在补草阈值内只读背包，未下单买草。[原版分项装载](../_decomp/functions/0x6ddef8.c#L90) · [VIP 容量替换](../_decomp/functions/0x6a66b8.c#L89) · [补草回归](../web/backend/test/ranch-harvest.test.mjs)

高级动物目录按 XML 数组顺序装入，原版 `0x699a88` 从头查找编号，命中即返回。原版指令回放放入编号 2、1、2 的三条记录，查 2 得到第一条，查 1 得到第二条，查 3 返回空。网页此前用后一条同编号记录覆盖前一条，还会因缺少魔力棒减时而跳过整种动物。现按原版整数宽度取编号和价格，首条匹配决定名称、单价和减时。隔离回归验证了 120 秒使用两支魔力棒，另一种无减时动物仍可收获并按单价记日志。随附 XML 中三个编号各出现一次，重复编号仅见于本次构造样本。[原版装载](../_decomp/functions/0x699600.c#L62) · [原版查找](../_decomp/functions/0x699a88.c#L34) · [目录与调度回归](../web/backend/test/ranch-high-hall.test.mjs)

原版填表从 1 连续编号，操作高级动物时仍使用其在 `feedListJson` 中的原位置。等级列的星数由该物种目录的 `star` 数组长度减一决定，再按当前星级填入 ★ 和 ☆；例如澳洲金鸡有三个星位。饲料列显示记录 +0x18 的有符号库存数量。取不到物种时原版显示「空位」。`0x75bd36–0x75be20` 在倒计时模式显示时分秒，到期时状态 1 的有效栏位显示「可收获」，状态 0 显示「空闲」。网页五列均可排序，并与科研、飞鸟共用「显示成熟时间」。隔离 Chrome 用实际位置 2、5 验证显示编号 1、2，以及饲料数量 10 与 9 的排序、星形和时间切换。[原版目录读取](../_decomp/functions/0x699600.c#L86) · [饲料库存来源](../_decomp/functions/0x69f248.c#L267) · [大厅回归](../web/backend/test/ranch-high-hall.test.mjs) · [浏览器回归](../web/frontend/test/ranch-bird-table.mjs)

原版用完整的 64 位 `aid` 判空，再用低 32 位查动物目录。星级和饲料库存分别取 `animalJson`、`toolJson` 中第一条完整编号匹配的记录。状态和星级各占一字节，库存为有符号 32 位。喂养、收获、加速和抚摸提交的槽号均为原始数组下标的低字节加一。隔离用例从 CGI 原文读入超过 JavaScript 安全整数的饲料数量 9007199254740995，得到库存 3；该槽直接喂养，无购料请求。整个饲料数组或时间戳缺失时，网页仍保留未知值。[原版槽位读取](../_decomp/functions/0x69f248.c#L168) · [喂养表单](../_decomp/functions/0x6a044c.c#L63) · [大厅回归](../web/backend/test/ranch-high-hall.test.mjs)

自动出售按 `cubJson` 的行序逐行处理，包括没有在养槽的物种。原版先以 64 位判断数量大于零，将动物编号和数量的低 32 位传给出售例程，再查物种目录。网页此前按编号去重，会漏掉同一物种的第二行。隔离回包包含两行同物种库存，依次提交 2 和 5；目录外编号和缺少 `aid` 的行均跳过。数量截取后为零或负数时，网页保留跳过该行的保护。实际成交数量待实号核验。[原版遍历](../_decomp/functions/0x69f248.c#L507) · [出售前查目录](../_decomp/functions/0x6a06a8.c#L78)

助手代管使用正的 64 位 `helperWorkTime` 和晚于当前牧场时间的 `helperVailTime`。魔力棒库存和已用 VIP 次数取低 32 位，剩余次数按有符号 32 位减法计算。缺少 `helptimes` 时，普通用户从五次抚摸额度开始。离线用例核对了到期等号、库存回绕为零、VIP 免费加速和抚摸次数溢出。[原版大厅首页](../_decomp/functions/0x69f248.c#L427) · [大厅回归](../web/backend/test/ranch-high-hall.test.mjs)

原版大厅好友循环按 `highanimal` 的文本键遍历，转换为 QQ 号后逐键匹配名册。键值通过 JSON 整数访问器比较完整的 64 位值。原版指令回放中，`true`、`"0x1"`、`1.49` 均读为 1，`1.5` 读为 2，`4294967297` 保留高位。网页此前只接受十进制整数并按 QQ 号去重。隔离用例在额度充足时，以 `16`、`$10`、`016` 三个键匹配同一名册记录，分别取得大厅详情并提交抚摸。原版对应地址为 `0x6af7af–0x6af82d`。[名册读取与顺序](QQHelper_1547_Function_Parity.md#desktop-ranch-high-friend-order) · [大厅好友回归](../web/backend/test/ranch-high-hall.test.mjs)

**首槽魔力棒用量。** 独立计时器、喂养成功后的首槽和已经饲养的首槽都先对两个 Delphi 日期求整秒差，再除以目录的每支减时并向上取整。用原版 x87 控制字 0x1332 回放三条路径，在六个未来到期时点共核对 18 个数量。每支减时 60 秒时，剩余 0.5、59.5、60.5、61.5 秒分别取 0、1、1、2 支。首页和喂养回执在 0x6cdb5c 先将 UTC 日期存为双精度，再加八小时。将这段原版转换也纳入回放后，在 Unix 时刻 1935770700，对应未来 61 秒和 121 秒的回执均取 2 支。先前用直接构造的本地日期回放，61 秒的用量少算了 1 支。网页现从带毫秒的牧场时钟计算，定时器判库存与实际提交共用同一函数。独立工作器回归中，库存仅一支，开始时剩余 61 秒未发包，半秒后提交一支。[三条指令路径回放](../tools/qqhelper-ranch-gold-can-setting-replay.py) · [库存及提交数量回归](../web/backend/test/ranch-high-hall.test.mjs)

喂养成功后的路径直接从回执写入的槽位日期计算绝对整秒差。原版已有饲养记录的路径另有未来日期判断。隔离回放把刚喂养的回执日期分别设为过去 90.5 秒、1.5 秒和 0.5 秒，在有一次免费额度时传给加速例程的用量分别为 2、1、0；例程跳过非正数量。网页对明确的正时间戳已对齐这三个结果，缺少或非正时间戳仍跳过加速。现场是否会收到这类回执、实际扣除多少库存或额度，仍需实号记录。[喂养回执写槽](../_decomp/functions/0x6a044c.c#L80) · [加速入口数量判断](../_decomp/functions/0x6a0b58.c#L64) · [原版指令回放](../tools/qqhelper-ranch-gold-can-setting-replay.py)

**高级动物首槽的自动加速开关。** 设置窗在 `0x68cc64` 读取 `AutoHighTool`。对已经饲养中的首槽，`0x6af4de` 先检查开关，再判断到期时刻和可用额度。刚刚喂养成功时，`0x6af41d` 先查 VIP 免费次数；没有免费次数才在 `0x6af45b` 检查开关和魔力棒库存。网页原先导入时会忽略数字零，导致原先开启的账号仍发出加速请求。修正后，显式零可关闭首槽自动加速；刚喂养且有免费次数时仍会提交加速。12 组原版设置回放核对了复选框和两个读取开关的分支，五组压缩配置至大厅请求的回归覆盖了开关、喂养状态和免费次数。[原版加速判断](../_decomp/functions/0x6af230.c#L130) · [指令回放](../tools/qqhelper-ranch-gold-can-setting-replay.py) · [工作器请求回归](../web/backend/test/ranch-high-hall.test.mjs)

**高级动物副产品的自动出售开关。** 设置窗在 `0x68cc45` 读取 `AutoSaleHigh` 并覆盖复选框；大厅在 `0x69f7fe` 读取同一个键，开启后才遍历 `cubJson`。12 组回放分别检查了复选框实参及是否进入出售列表。缺键、布尔假、数值零及空字符串均关闭，非空字符串（包括 "false"）开启。网页此前导入时忽略数值和文本，可能沿用账号原先开启的自动出售。压缩设置至大厅请求的回归中，显式 0 和空字符串均可关闭原先开启的出售，文本 "false" 则开启并只提交物种 3 的两件副产品；部分导入缺键时沿用目标账号原值。测试使用模拟回执。[原版大厅出售](../_decomp/functions/0x69f248.c#L470) · [开关分支回放](../tools/qqhelper-ranch-gold-can-setting-replay.py) · [导入至出售请求回归](../web/backend/test/ranch-high-hall.test.mjs)

**饲养大厅购料的币种与库存。** 原版在 `0x6af2cb–0x6af3a7` 依次读自动喂养、金币购料和点券购料开关。每次确认购买只把槽内的有符号库存加一。初值为零且两种币种都开启时，金币购料成功便可喂食；金币明确被拒则尝试点券。若首页库存低 32 位为 -1，两笔成功购买后才有一份可喂；为 -2 时两笔购买后仍是零，跳过喂食。网页现按每笔确认更新数量。压缩配置导入也按原版解释这三个开关，例如自动喂养为字符串 "0"、金币开关为字符串 "false"、点券开关为空数组时，三项均开启。九组原版分支回放使用替身返回购买结果；网页回归核对购料表单的币种、数量和后续喂食，实际扣款仍待现场记录。[原版大厅处理](../_decomp/functions/0x6af230.c#L77) · [币种及库存回放](../tools/qqhelper-ranch-gold-can-setting-replay.py) · [大厅请求回归](../web/backend/test/ranch-high-hall.test.mjs)

牧场设置窗将“金币购买饲料”和“点券购买饲料”显示为两个可独立切换的开关，对应原版窗体的 +0x528 和 +0x52c。网页此前将两项放在同一个下拉菜单。离线 Chrome 从仅用金币开始，依次打开点券、关闭金币、关闭点券、打开金币，每次点击保存后重新载入，四种组合均恢复正确。单独切换时未发送设置写入；显式保存时只提交现有的 highFeedBuyMode 字段。[原版窗体读取](../_decomp/functions/0x68c840.c#L206) · [浏览器保存与重开回归](../web/frontend/test/ranch-research-options.mjs)

**金钻购买罐头的有效开关。** 窗体资源勾选了这一项。打开设置窗时，原版在 `0x68cc83` 读取账号的 `JZBuyTools`，并将所得布尔值交给复选框。缺键时显示关闭，登录和分时检查也均跳过购买。回放对 12 组设置分别核对了复选框实参和两个购买分支：显式 false、null、数字 0 和空字符串关闭；非零数字、非空字符串（包括 "0" 和 "false"）、数组和对象开启。网页现按此规则导入显式值；部分导入缺键时沿用原有账号设置。测试在购买调用前停止，未发起实号购买。[原版设置加载](../_decomp/functions/0x68c840.c#L226) · [三个入口的回放](../tools/qqhelper-ranch-gold-can-setting-replay.py) · [压缩设置导入回归](../web/backend/test/desktop-planting-import.test.mjs)

大厅首页、购料（含金钻罐头包）、喂养、收获、出售、抚摸和加速均以完整的 64 位整数 `code=1` 确认。原版 JSON 访问器回放中，布尔值 `true`、文本 `"+$1"` 及数字 `1.49` 均读为 1；`1.5` 读为 2，`4294967297` 保留高位。网页此前会漏认前三种回执；同时带一般负业务码的成功收获还会漏记今日经验。登录读取、定时大厅、好友详情和各项操作现共用确认规则。抚摸先判断成功，失败时才以完整的 `ecode=-101` 清零余量。离线回归覆盖成功后继续加速、HTTP 503 后停止、金钻购罐后回读背包及抚摸次数。[原版首页](../_decomp/functions/0x69f248.c#L124) · [购料两种确认分支](../_decomp/functions/0x69fd68.c#L87) · [抚摸回执](../_decomp/functions/0x6a08dc.c#L80) · [大厅回归](../web/backend/test/ranch-high-hall.test.mjs)

收获日志显示副产品名、回包 `add` 的低 32 位数量、该数量乘以目录 `sale` 的金钻金额，以及完整的 64 位 `exp`。今日收获经验只累计 `exp` 的低 32 位；展示的金钻金额不计入牧场金币。网页也已补回购料币种与花费、喂养所用饲料、VIP 免费加速与普通魔力棒消耗、出售金额及抚摸提示。以澳洲金鸡为例，目录内一份饲料为 100000 金币或 300 点券，金鸡蛋单价为 40 金钻。隔离回归分别核对了收获三个副产品时的日志金额 120，以及大整数经验值的分项记账。[原版目录价格](../_decomp/functions/0x699600.c#L67) · [收获记录](../_decomp/functions/0x6a0124.c#L84) · [今日经验](../_decomp/functions/0x6e2554.c#L602) · [统计回归](../web/backend/test/ranch-daily.test.mjs)

原版在大厅首页确认成功后才清空并重建槽位数组。网页此前在一次读取被拒后清空计时器的数据，即使上一份首页已有到期动物，后续巡检也失去了重读条件。现在保留最后一次确认的槽位供显示和到期判断，普通工作批次只对已确认的首页执行操作。隔离计时器在第 5 秒收到拒绝后保留「可收获」，到第 10 秒重新读取，确认后收获一次。网页另以读取序号处理并发，较早请求晚到时不会覆盖新槽位。[原版确认和重建顺序](../_decomp/functions/0x69f248.c#L124) · [定时与并发回归](../web/backend/test/ranch-high-hall.test.mjs)

## 飞鸟求助候选与回执

飞鸟求助在 `0x6b02a8` 检查牧场名册长度。请求构造器按原顺序各遍历一次，将完整 UID 和 QQ 分别写入 `friend_uids` 与 `friend_uins`。候选评分前比较 QQ 的高、低 32 位，最终将选中键转为整数提交。网页已移除按数字 QQ 大于零预过滤名册的逻辑，保留长 QQ 的原值及零号行的位置。新增用例在两个相邻长 QQ 之间插入零号行，并检查带前导零的候选被选中后提交的十进制号码。[原版两次遍历](../_decomp/functions/0x6e0d04.c#L384) · [原版候选匹配](../_decomp/functions/0x6b0684.c#L122) · [网页求助用例](../web/backend/test/ranch-bird-tree.test.mjs)

飞鸟主表在 `0x76d5f0–0x76d611` 分别读取栏记录中的名称和等级文本填入相邻两列。网页名称栏已移除空名占位符「⋯」和协助鸟的附加徽标；有编号但缺名时仍可按栏号打开菜单。协助鸟的升级限制继续由菜单显示。已补浏览器用例，核对空名零级鸟的前三格为「5」、空文本、「[](0级)」，并核对协助鸟名称列只含原名。[主表实现](../web/frontend/src/components/System20View.tsx) · [浏览器用例](../web/frontend/test/ranch-bird-table.mjs)

主窗体在 `0x76d5b6` 写入行号，在 `0x76d5c7` 检查飞鸟编号的低字节。编号非零即填入名称和等级文本。首页把等级存成有符号 32 位值，品阶只有 1 至 4 对应字母，缺省时仍可生成「[](0级)」。网页已去掉正等级、正品阶两项额外筛选。自家和协助鸟均保留原栏位，正在觅食的自家鸟仍计入占槽。待验用例覆盖缺等级、负等级、零品阶，以及仅提供编号的协助鸟。[原版首页字段](../_decomp/functions/0x6af940.c#L271) · [网页解析与用例](../web/backend/test/ranch-bird-tree.test.mjs)

大树首页重建飞鸟数组时，普通 `list` 仅在状态 1、2 下读取 `work_t`。普通列表里的状态 3 保留 Delphi 零日期，另行追加的 `fbird` 才用 `ftime` 加四小时。网页已移除普通状态 3 根据 `work_t` 自行计算的四小时期限。独立计时器在 `0x6b3651–0x6b365e` 和 `0x6b371c–0x6b3729` 都要求日期大于零，首页收取循环直接比较当前日期与栏位日期。已加入同一回包中普通状态 3 和真实协助鸟并存的待验用例。[首页读取](../_decomp/functions/0x6af940.c#L345) · [首页收取](../_decomp/functions/0x6b26fc.c#L228) · [飞鸟用例](../web/backend/test/ranch-bird-tree.test.mjs)

协助收果成功时，原版 `0x6b1d04` 读取回执的名称、数量和精力点写日志，函数内没有清空鸟栏或改写到期日期。网页在新首页回来前也保留该栏。本次补齐名称字段的转换：大树首页的飞鸟名称和协助收果的产物名称都使用 JSON 文本访问器，裸数字名称须在解析时保留原始数值。已加入收果回执名称为 9007199254740993、数量为 9007199254740995 且首页回读无结果的待验用例。[首页名称](../_decomp/functions/0x6af940.c#L286) · [收果成功分支](../_decomp/functions/0x6b1d04.c#L80) · [离线用例](../web/backend/test/ranch-bird-tree.test.mjs)

栖息和觅食截止日期先由服务器的 `work_t`（协助鸟用 `ftime`）经 `0x6cdb5c` 转换，再按小时加时。网页原先向列表提供日期，却按 Unix 整秒计算巡检、收取和派遣资格；派遣成功后也只更新 Unix 时刻，首页回读失败时列表仍用旧日期。现占槽计数及到期判断都采用保存的日期，派遣成功按确认时的牧场时钟同时更新两种时点。已加入栖息结束秒内推进 250 毫秒、派遣成功后回读缺失的待验用例。[首页日期与占槽](../_decomp/functions/0x6af940.c#L345) · [派遣回执](../_decomp/functions/0x6b1670.c#L101) · [工作器用例](../web/backend/test/ranch-bird-tree.test.mjs)

飞鸟目录按物种编号、品阶和等级文本组合键，分别登记升级所需神羽、羽毛碎片和派遣费用。等级文本「01」与「1」对应不同的键。同一物种再次出现时，只更新该行登记的键。网页原先要求两种升级材料都存在，缺一项就连同派遣费用一并跳过。原版整数与文本访问器回放中，缺失材料读零，碎片值「$5」读为 5，派遣费用 9007199254740993 保留完整十进制文本。隔离回归中，一级飞鸟需五枚碎片、已有两枚，先购买三枚再升级；二级飞鸟只消耗三根神羽。随附 XML 的 17 种飞鸟、545 条品阶等级记录均已逐条核对，目录本身无缺项或重复等级键。[原版目录写入](../_decomp/functions/0x6dec90.c#L329) · [原版派遣费用显示](../_decomp/functions/0x6b1670.c#L138) · [升级和派遣回归](../web/backend/test/ranch-bird-tree.test.mjs)

原版按等级文本分别保存 `help_flybird` 和 `flybird_idle`。求助次数先以有符号 64 位取一与配置值的较大者，再以低 32 位作为上限比较已用次数；栖息减时独立读取。蓝岚的等级要求取自账号，每次自动升级或派遣蓝岚时都比较牧场时钟与 VIP 到期时间。网页此前会因权益目录缺级而丢失账号等级，也会在一次工作中沿用已过期的资格。隔离测试复现了先派普通鸟、回包时 VIP 到期、随后又派蓝岚的多余请求。修正后仅提交普通鸟。另已验证仅有栖息减时的配置可缩短 1800 秒，仅有求助额度的配置可发起第三次求助。[原版权益装载](../_decomp/functions/0x6ddef8.c#L141) · [原版求助上限](../_decomp/functions/0x6af940.c#L441) · [蓝岚逐只检查](../_decomp/functions/0x6b26fc.c#L108) · [飞鸟回归](../web/backend/test/ranch-bird-tree.test.mjs)

大树等级的升级门槛 `lvlup_power` 和派遣槽数 `slot` 也按等级文本分别写入。网页此前会丢弃只含其中一项的整条等级记录。隔离回包中，一级只有门槛 20，二级只有两个槽；大树以 20 精力升至二级，随后使用二级容量派遣。字符串等级「02」独立于「2」。[原版大树目录](../_decomp/functions/0x6ddc70.c#L66) · [升级与派遣](../_decomp/functions/0x6b26fc.c#L261) · [飞鸟回归](../web/backend/test/ranch-bird-tree.test.mjs)

栖息大树列表在原版窗体中有「编号、飞鸟名称、等级、倒计时」四列，使用公共表头排序与行右键菜单。首页写入记录的等级文本采用 `0x6b05b8` 的「[%s](%d级)」。网页已将原先单列的品阶并回等级列，移除独立操作列；点击名称或右键当前行均能打开操作菜单。隔离 Chrome 用两只同编号、同名、同为三级的飞鸟验证：首次点击等级列后，[S](3级) 排到 [A](3级) 之前，右键升级提交原来的第 2 栏；取得新首页后重新按栏位排列。计时器通过主窗体 +0x5a0 找到该表。0x75bf41–0x75c0aa 在当前牧场时间早于到期时，以时分秒加「(休息中)」或「(觅食中)」显示；相等或已过期时，栖息鸟显示「空闲」，自家和协助觅食鸟显示「可收获」。勾选「显示成熟时间」后，0x75beb1–0x75bf12 对有效时点按 YYYY-MM-DD HH:NN:SS 显示。网页已接入两种显示，切换不会打乱原行序。隔离 Chrome 验证了剩余 61.5 秒显示 00:01:01(休息中)、到期等号、北京时间及排序后右键选中栏位。另在 0x76d59b–0x76d61e 确认：原版会为零编号槽填行号，其他列留空。网页现随首页保留这些栏位，空行不计入飞鸟数量。隔离 Chrome 在两只同号飞鸟之间加入空的第 2 栏，验证了空行四格、右键空行不派发、排序升级仍提交原第 3 栏，以及只剩空栏时保留行号。[窗体列与事件](QQHelper_1547_UI_Inventory.md#tmain) · [原版等级文本](../_decomp/functions/0x6af940.c#L318) · [浏览器回归](../web/frontend/test/ranch-bird-table.mjs)

自家飞鸟在栖息或觅食状态下按整数访问器读取 `work_t`，协助鸟读取首页的 `ftime`。原版对得到的时间直接加两小时或四小时；栖息时间另扣有效 VIP 减免。网页此前把缺失及部分非正起始时间当作没有到期时间，会漏掉这些栏位。原版时间转换、加小时和转回秒的八组指令回放覆盖 -1、0、1 和正常时间。隔离首页中，自家零时间、缺时间和负时间的三只觅食鸟依次收取，接着收协助鸟，最后派遣缺时间的栖息鸟。[原版自家时间读取](../_decomp/functions/0x6af940.c#L341) · [协助时间读取](../_decomp/functions/0x6af940.c#L527) · [到期作业回归](../web/backend/test/ranch-bird-tree.test.mjs)

首次开通大树时，原版在 `0x6afae6–0x6afb12` 分别检查登记字段 `reg` 的高、低 32 位。两者都为零才发 `xs` 并重读首页。七组原版指令回放覆盖零、负数、只有高位非零和有符号 64 位两端。隔离工作器先收到 false 和「0x0」，各发一次登记；即使登记接口返回业务拒绝，也由下一份首页决定。随后分别返回 -1、4294967296 和 9223372036854775807，三组测试都采用了新首页的树等级并结束登记。网页对完全缺少 `reg` 的回包仍保留“未取得有效首页”的处理。[原版登记判断](../_decomp/functions/0x6af940.c#L195) · [登记请求](../_decomp/functions/0x6b25e4.c#L52) · [隔离回归](../web/backend/test/ranch-bird-tree.test.mjs)

栖息大树的代管标志要求完整有符号整数 `sz_s > 0`，且牧场当前秒严格小于 `sz_t`。原版在 `0x6afa49–0x6afa78` 取牧场时钟，将北京时间的 Delphi 日期转回 UTC，然后用 x87 的 `FISTP` 舍入到秒。网页此前先向下取整，到期附近可能多跳过一轮自家作业。现保留毫秒到日期转换结束。固定种子的 256 组秒边界样本逐组对照原版转换指令；隔离 CGI 另确认负代管标志和截止秒相等时可派遣，未来截止且标志为正时跳过派遣。[原版代管判断](../_decomp/functions/0x6af940.c#L147) · [日期转换](../_decomp/functions/0x6cc9f0.c) · [代管回归](../web/backend/test/ranch-bird-tree.test.mjs)

原版先把候选键转成 64 位整数，与好友 QQ 比较。原键仍决定同分时的遍历顺序，最终的 `fuin` 使用所选 QQ 的数值。原版转换例程回放中，「000910002」「+$DE2B2」和「910002」都得到 910002。品阶和等级分别取低 32 位，以有符号 32 位运算计算「品阶 × 100 + 等级」。网页现对直接返回和以字符串包裹的候选均走相同转换。两种隔离回包中，好友 910002 同为三阶但高一级，均被选中；请求携带十进制 QQ，成功后按原版只记「请求最高级飞鸟协助成功」。自家首页缺少 `flimit` 时按零比较，协助位的编号按完整整数判空。[原版候选筛选](../_decomp/functions/0x6b0684.c#L120) · [求助回执](../_decomp/functions/0x6b1fb4.c) · [派发回归](../web/backend/test/ranch-bird-tree.test.mjs)

## 飞鸟果实出售

**普通建筑自动升级。** 原版设置窗在 0x68c8e1–0x68c91f 分别读取 UpWo 和 UpPe。网页旧配置导入此前会略过数值零和非空文本，使本应关闭的建筑仍发起报价。隔离回归以三层窝、六层棚开始，导入只开棚、只开窝和全部关闭三种配置，确认只向开启的建筑报价、升级并回读首页。窝的请求类型为 1，棚为 2；两者都关闭时三类请求均为零。[原版控件](../_decomp/functions/0x68c840.c#L74) · [设置窗指令回放](../tools/qqhelper-ranch-bird-reward-settings-replay.py) · [导入至升级请求回归](../web/backend/test/ranch-research.test.mjs)

**窝棚科研与扩槽。** 原版在 0x68d0a1–0x68d11d 依次读取 WoResearch、PeResearch、UpWoKY、UpPeKY。网页导入原先会忽略数值零和非空文本，沿用该账号原先的开关。隔离回归从相反的窝棚设置开始，导入后仅启动窝科研，窝和棚已到期的科研均可收取。单独开启棚科研扩槽后，只查询棚的升级报价，通过等级、余额及冷却检查后才提交升级并回读首页。[原版复选框](../_decomp/functions/0x68c840.c#L396) · [设置窗指令回放](../tools/qqhelper-ranch-bird-reward-settings-replay.py) · [导入至科研及扩槽请求回归](../web/backend/test/ranch-research.test.mjs)

**窝棚的背包优先与后备排行。** 原版设置窗在 0x68cf2d–0x68d0a1 分别加载窝和棚的六个选项：自动补栏、三个排行、指定种类、背包优先。旧设置中的非空文本或非零数字也可以开启它们。网页现按同一读法导入各栏，保留指定种类优先，以及背包用尽后按等级、金币、经验选种的次序。隔离工作器从压缩配置读取“窝按金币、棚按经验”，两个栏各有两个空位和一只库存幼崽，实际顺序为窝放养 31、购买 34，棚放养 32、购买 36。设置回归还核对了两栏各自关闭自动补栏与多个排行同时出现的优先级。[原版加载](../_decomp/functions/0x68c840.c#L336) · [原版选种依据](QQHelper_1547_Function_Parity.md#desktop-ranch-stock-fallback) · [控件回放](../tools/qqhelper-ranch-bird-reward-settings-replay.py) · [请求顺序回归](../web/backend/test/ranch-harvest.test.mjs)

窝棚的指定幼崽和科研下拉框均用完整的 64 位设置值匹配目录编号。网页导入现在识别前导零和十六进制文本，超出有效编号范围时跳过该字段。隔离工作器从旧配置读入「+$22」后先放养 1 只 34 号库存幼崽，再购买 2 只同种幼崽；窝科研读入「01100」后提交 1100。此处的宽度指设置窗匹配，科研执行另有取低位的分支。[原版窝幼崽](../_decomp/functions/0x68e038.c) · [棚幼崽](../_decomp/functions/0x68e924.c) · [窝科研](../_decomp/functions/0x68fa14.c) · [棚科研](../_decomp/functions/0x68f764.c) · [导入](../web/backend/test/desktop-planting-import.test.mjs) · [补栏](../web/backend/test/ranch-harvest.test.mjs) · [科研](../web/backend/test/ranch-research.test.mjs)

**图鉴开关的导入与保存。** 原版设置窗在 0x68ceb1–0x68cf2d 依次读取点亮图鉴、点亮金钻窝棚图鉴、点亮三星、自动放养金钻动物四项。网页此前只接受布尔类型，导入文本或数值时会沿用账号旧值。现在逐键按原版布尔读法恢复。隔离工作器从压缩配置打开普通图鉴和金钻放养后，先放养 31、购入 34、放养 32，回读后才放养金钻动物 2002。浏览器回归另外确认，关闭普通图鉴再保存重开，两个子选项保留勾选但无法编辑；重新开启后可编辑，独立的金钻放养开关保持原值。[原版设置读取](../_decomp/functions/0x68c840.c#L316) · [设置回放](../tools/qqhelper-ranch-bird-reward-settings-replay.py) · [补栏请求](../web/backend/test/ranch-harvest.test.mjs) · [浏览器保存](../web/frontend/test/ranch-research-options.mjs)

**精灵玩耍与两种玩具币种。** 设置窗在 0x68ce54–0x68ceb1 将 SpritePlayGame、AutoBuyToyJZ 和 AutoBuyToyJB 分别赋给三个复选框。原版购买例程先查金币，再查金钻，均购买 400 号玩具。网页旧配置导入此前会忽略数值零或非空文本，可能沿用原账号的币种开关。现在三项按原版布尔读法分别恢复。四组压缩配置覆盖两种币种的全部组合；从相反设置开始导入后，工作器的玩耍开关值与预期一致，登录只按已开启币种提交购买。购买回执由测试模拟，实际余额与库存仍待验收。[原版设置窗](../_decomp/functions/0x68c840.c#L301) · [原版购买顺序](../_decomp/functions/0x6b7bd0.c#L20) · [复选框回放](../tools/qqhelper-ranch-bird-reward-settings-replay.py) · [导入至登录回归](../web/backend/test/ranch-sprite-daily.test.mjs)

**飞鸟求助与果实出售。** 原版将 AutoCallFlyHelp 和 AutoSaleFly 分别读入设置窗的两个复选框。大树首页用前者决定是否检查求助额度和协助槽，工作循环用后者决定是否进入果实出售流程。网页以前忽略导入的数值零，已开启的账号可能继续请求帮手或出售。现在两项分别按原版布尔读法导入。将这两个复选框与十二个奖励筛选一起逐项单选，14 轮原版回放核对了全部 196 个状态。网页隔离回归从相反设置开始导入，四种组合分别核对了好友候选查询、发送求助、读果实背包和出售的请求次数。[原版求助入口](../_decomp/functions/0x6af940.c#L542) · [原版出售入口](../_decomp/functions/0x6b26fc.c#L286) · [设置窗回放](../tools/qqhelper-ranch-bird-reward-settings-replay.py) · [工作器回归](../web/backend/test/ranch-bird-tree.test.mjs)

**派遣与升级的奖励筛选。** 两组各有金钻、金币、经验、精力、点券和奇遇币六项。原版设置窗在 0x68cce0–0x68ce54 依次读取十二个独立键；逐项单选回放核对了 144 个复选框状态。非空文本（含 "false" 和 "0"）可开启选项。网页此前遇到一个非布尔值就略过整组。现在逐项读取，部分导入中缺少整组时保留该组，显式全关时清空。压缩配置至工作器的隔离回归中，仅升级金币飞鸟，派遣按金钻、金币、经验顺序各提交一次。[原版设置加载](../_decomp/functions/0x68c840.c#L241) · [原版执行分支](../_decomp/functions/0x6b26fc.c#L123) · [复选框回放](../tools/qqhelper-ranch-bird-reward-settings-replay.py) · [导入至派遣回归](../web/backend/test/ranch-bird-tree.test.mjs)

栖息大树设置页按原版两个分组框显示奖励。派遣与升级各有六个复选框，网页现以固定的奖励顺序保存各自的名单。离线 Chrome 从“派遣经验、升级金币”开始，给派遣增加金钻后保存并刷新，升级仍只勾选金币；再取消升级金币并刷新，派遣仍保留金钻与经验。两次操作均只在点击保存后发送对应名单，分别核对了重开后的十二个复选框。[原版分组及控件](QQHelper_1547_UI_Inventory.md#农牧设置页签) · [浏览器回归](../web/frontend/test/ranch-research-options.mjs)

派遣成功时，原版将当前栏位的觅食时点设为牧场当前时间加四小时，再按物种编号、品阶和等级从目录取 `cost` 写入日志。网页已补齐这笔费用和栏位信息。隔离回归中，同为金丝雀的两个 A 品阶栏位先后派遣，一级记录 24000 金币，二级记录 27000 金币，即使两份模拟回包都附带 `cost: 1`；第三栏被拒，时点保持原值，也没有成功日志。这些数字是客户端目录费用，实扣仍待核验。[原版目录装载](../_decomp/functions/0x6dec90.c#L441) · [原版派遣](../_decomp/functions/0x6b1670.c) · [同号栏位回归](../web/backend/test/ranch-bird-tree.test.mjs)

收果日志的两种格式取自 `0x6b0d90` 和 `0x6b1f7c`。自家收果使用首页记录的品阶、原名和等级，按物种编号查目录的果实名，再从回执读取 `output` 和 `power`。只有 `feather` 的整数值为正才追加神羽，其数量按回执文本显示，例如「03」。协助收果则直接使用回执的 `name`、`num` 和 `power`。网页已补齐两种日志，并保留自家飞鸟原名中的空格，缺名显示为空；协助鸟在大树列表中的名称取自目录。隔离回归依次收取两只自家鸟和一只协助鸟，逐条核对了日志、长整数及请求顺序。[原版自家收果](../_decomp/functions/0x6b09e4.c#L101) · [原版协助收果](../_decomp/functions/0x6b1d04.c#L82) · [隔离回归](../web/backend/test/ranch-bird-tree.test.mjs)

原版读取 `BirdBag.rep`，在 `0x6b22af–0x6b22bb` 比较完整的有符号 64 位数量。每条正数行分别调用出售；`0x6b22e1` 与 `0x6b2306–0x6b230c` 只传数量和编号的低 32 位。网页现按同一顺序处理同号库存。隔离 CGI 中，数量为 0 和 -1 的行跳过，原始整数 9007199254740995 则提交 3 个。[原版背包循环](../_decomp/functions/0x6b21a4.c#L81) · [出售顺序回归](../web/backend/test/ranch-bird-tree.test.mjs)

出售确认后，原版用目录的 `oname`、`sale_type` 和 `sale_price` 生成日志。1 至 4 类分别显示金钻、经验、金币和精力，`0x6b1411` 取单价与数量乘积的有符号低 32 位。例如随附目录中金苹果单价为 4 金钻。对第 5、6 类及未识别类别，`0x6b116f` 直接转至同一格式化例程，果实名和收益名称为空，单价为零。隔离执行原版初始化、分支及格式化指令，分别得到「卖出×2  +0」「卖出×3  +0」「卖出×4  +0」。网页已移除这些类别原先附加的果实名，仍逐行请求出售。日志中的零只反映客户端格式化时的单价，实际到账待实号验证。[原版出售日志](../_decomp/functions/0x6b1050.c#L114) · [飞鸟目录](../xml/mcini_qzone.xml) · [出售回归](../web/backend/test/ranch-bird-tree.test.mjs)

## 飞鸟碎片购买和升级回执

飞鸟升级请求在途时更换授权，网页会解除旧操作的忙碌状态。离线 Chrome 先在旧授权提交升级，切换后重新打开同一栏位的菜单，再放行旧回执并提交新请求。只有新授权的回执更新页面状态，旧回执的提示也没有显示。该测试使用隔离回包，实际扣费另行验收。[切号与延迟升级回执回归](../web/frontend/test/ranch-bird-table.mjs)

网页牧场 2.0 在更换账号或更新授权时关闭已打开的右键菜单。离线 Chrome 回归在第 3 栏飞鸟的升级菜单打开时切换授权，保留相同的账号编号、物种、栏号及大树首页版本。旧菜单消失，期间未提交升级；重新打开后只向选中的第 3 栏提交升级。此项验证覆盖网页授权切换时的菜单行为。[飞鸟菜单回归](../web/frontend/test/ranch-bird-table.mjs)

协助鸟的升级菜单在 `0x76e015–0x76e049` 读取当前选中的行，状态为 3 时显示「无法升级好友协助的飞鸟」并保持禁用。网页前后端均按选中栏位判断。隔离用例中，自家第 1 栏和协助第 2 栏同为 2 号，选第 2 栏、栏位无效或省略有歧义的栏位都不发请求；选第 1 栏只升级一次，再回读大树。旧网页接口省略栏位时仍可升级唯一匹配的自家鸟。[工作器回归](../web/backend/test/ranch-bird-tree.test.mjs) · [菜单回归](../web/frontend/test/ranch-bird-table.mjs)

原版升级菜单 `0x76e0dc–0x76e166` 直接用「所需碎片减库存」乘十显示金钻，所以需要 6 片、库存 8 片时显示「升级该飞鸟需要：飞鸟神羽×2 金钻×-20」。这是菜单报价。点击时 `0x76de97–0x76decc` 再查神羽并调用购碎片例程，缺口非正即跳过购买，直接提交升级；只有确认后才扣材料。手动入口不要求两项材料之和为正，自动入口另有该条件。网页已按不同入口核对。隔离浏览器验证负数报价可点击、神羽不足的报价禁用；模拟 CGI 验证碎片富余时只发升级请求，没有金钻返还动作。[碎片购买条件](../_decomp/functions/0x6b1acc.c#L55) · [自动升级条件](../_decomp/functions/0x6b26fc.c) · [菜单回归](../web/frontend/test/ranch-bird-table.mjs)

栖息大树升级比较当前精力与目录的 `lvlup_power`。附带目录的 20 级有 20 个派遣位，升级门槛为 0。对 `0x6b2add–0x6b2b11` 的六组指令回放确认，精力等于门槛就进入升级调用；返回成功才给缓存等级加一。网页已修正把零门槛当作缺失的判断，大树首页的等级、精力、碎片及神羽按原字段低 32 位读取。隔离回归中，20 级、精力 0 时发出一次 `treelv`。模拟确认后本轮按 21 级查容量，目录中没有该级，所以没有派遣；模拟拒绝后保留 20 级，可继续派遣。原版成功日志只写「升级栖息大树成功」。真实服务器是否允许 20 级继续升级待现场核验。[升级调用和等级递增](../_decomp/functions/0x6b26fc.c) · [原版回执](../_decomp/functions/0x6b2414.c#L64) · [大树回归](../web/backend/test/ranch-bird-tree.test.mjs)

大树首页把飞鸟编号写为一个字节，等级和状态写入 32 位字段，品阶按低 32 位选择 C、B、A、S。原版升级成功日志在 `0x6b0ec9–0x6b0f38` 按本次栏位读取品阶、名称和当前等级，格式为「升级飞鸟 [品阶]名称(等级级) 成功」。网页以前直接把等级加一写入日志，现在使用升级前已读取的等级，回读新首页后再更新列表。隔离测试放入两只同编号飞鸟，一只三级、一只一级；手动选择第二栏和自动按材料升级均只发一笔 2 号升级，日志记录第二栏的 C 级品阶、原名和 1 级。补买 4 个碎片的日志记录金钻支出 40。[原版首页字段](../_decomp/functions/0x6af940.c#L271) · [升级回执](../_decomp/functions/0x6b0df4.c#L79) · [手动与自动升级回归](../web/backend/test/ranch-bird-tree.test.mjs)

购碎片入口 `0x6b1acc` 派发 42 号动作 `BirdBuyPiece`。原版调用 JSON 文本访问器读取 `ecode`，与文本「0」比较。大树首页、飞鸟升级、派遣、求助、收果、果实背包、出售和大树升级也分别使用这一比较，九处常量均已核对。网页此前把字符串「00」和「-0」都当作成功，可能继续提交升级。现用原版文本比较的结果判定。十二组隔离回执逐项检查请求顺序，包含购买确认后发出升级、购买未确认时只发一笔购买。原版回放还核实了数字 0.5 转为「0」、-0.5 转为「-0」的差别。41 号动作 `BirdBuy` 的端点仍无直接调用证据。[原版购碎片](../_decomp/functions/0x6b1acc.c#L70) · [原版升级回执](../_decomp/functions/0x6b0df4.c#L73) · [飞鸟请求顺序回归](../web/backend/test/ranch-bird-tree.test.mjs)

## 智能喂罐头的指令回放

原版按背包装载时的目录为罐头匹配减时。网页兼容接口一次返回幼崽和罐头，缺少资料时还可单独补查目录。现将每份成功的目录回执与当时已登记的条目关联：补查先返回一号、另一份目录随后增加二号时，本次补查只显示一号名称，下一份背包可读取两种名称。若目录在等待幼崽历史时已到达，合并接口直接使用已收到的目录。原版页签和巡检继续按背包行自己的减时处理。已加入两份目录先后到达的待验用例。[原版工具目录](../_decomp/functions/0x6a811c.c#L94) · [背包装载](../_decomp/functions/0x6a3384.c#L344) · [窗口用例](../web/backend/test/ranch-cub-bag.test.mjs)

罐头窗口按库存行编号。原版在填表时写入数组下标加一，再从该行取数量。网页按每次填表的行序编号，不合并同编号工具；点击数量表头后，数量和编号随对应行一起移动。若窗口原已填好，重开仍保留已填列表；空表从内存填充时才显示其间确认的扣减。浏览器待验样例从同一工具编号的两行开始，数量为 0 和 123456，排序后核对两行，再刷新为单行并核对编号重新从 1 开始。[原版填表](../_decomp/functions/0x692c68.c#L55) · [窗口用例](../web/frontend/test/ranch-bag-cells.mjs)

原版选罐索引指向牧场对象 +0x1c8 的库存行，成功回执扣减选中行的数量；背包窗口也从同一行的 +4 字段取数。网页此前把巡检库存和窗口数量分别从回执构造，成功喂食后、下一份背包返回前开窗仍会看到旧数。现在两处共用本次背包解析出的库存行，原始回执另行保留。新增待验场景使用两条同编号库存，数量分别为 1 和 4，喂食一次后开窗应显示 0 和 4；回读只剩第二行时窗口随之更新。[原版选罐](../_decomp/functions/0x6a3384.c#L350) · [窗口数量](../_decomp/functions/0x692c68.c#L68) · [开窗用例](../web/backend/test/ranch-cub-bag.test.mjs)

原版自家刷新在 `0x6abb22` 先检查服务器时间，在 `0x6abb69` 读取普通动物数组，随后在 `0x6abc9e` 单独读取科研槽数组。网页常规首页可以接收带服务器时间、但缺少普通动物列表的回包；此前巡检会提前退出，导致服务器时钟过期或已知科研槽到期都无法触发回读。现在这两项可独立触发。缺少普通动物列表时，窝棚容量仍为未知。已补部分首页、科研到期、缺草和时钟过期的待验用例；原版遇到相同残缺网络回包后的完整异常处理仍未验证。[网页巡检](../web/backend/src/workers/scheduler.ts) · [部分首页用例](../web/backend/test/ranch-harvest.test.mjs)

智能喂罐头巡检已经使用带毫秒的牧场时钟；紧接着的自家首页到期判断此前先舍去毫秒。原版 `0x6dd1dc` 从系统计时换算当前日期，`0x6abb07` 的刷新间隔检查及 `0x6abce3` 的科研槽比较均调用此函数。网页现将毫秒保留到日期比较结束，科研状态显示和实际收取也使用带毫秒的时钟。待验用例在同一整秒内推进 250 毫秒，分别覆盖首页刷新间隔、科研到期及实际收取请求。[牧场当前日期](../_decomp/functions/0x6dd1dc.c) · [原版科研比较](../_decomp/functions/0x6a8ae4.c#L164) · [巡检用例](../web/backend/test/ranch-harvest.test.mjs) · [收取用例](../web/backend/test/ranch-research.test.mjs)

巡检之后的自家刷新有两处日期判断。服务器回包在 `0x69a2c7` 保存日期，`0x6cdb5c` 先取已存为双精度的 UTC 日期，再加八小时。`0x6abb22–0x6abb35` 取这个日期与牧场当前时钟的绝对整分钟差，大于 10 才触发刷新。网页现与大厅共用回包日期换算。普通动物的阶段日期在 `0x6abb9f–0x6abbcb` 须大于零且已到期，内部阶段 3 则在 `0x6abbd3` 单独进入赶产开关判断。已按此修正时钟回拨时的待产栏和无效日期判断。待验用例覆盖回包时间 1800000000 后第 660、661 秒的刷新门槛，以及回拨时开启和关闭赶产的两种结果。[回包日期换算](../_decomp/functions/0x6cdb5c.c) · [绝对整分钟](../_decomp/functions/0x4ad538.c) · [自家巡检用例](../web/backend/test/ranch-harvest.test.mjs)

两处自动作业也按作出决定时的库存取数。训练等待首次读包时，若工作器已收到更新的幼崽库存，续轮按更新后的数量选择放养或补买。自家补草则读取原版账户的牧草字段 `+0x1c4`；网页同一回执只更新该字段一次，补草恢复执行时读取当前值。待运行用例分别设置「旧包无羊、新包一只」和「旧包 40 棵、后到 24 棵且关闭购草」，预期只放养一只、只补 24 棵。[原版补草比较](../_decomp/functions/0x6a66b8.c#L104) · [训练用例](../web/backend/test/ranch-training-menu.test.mjs) · [补草用例](../web/backend/test/ranch-harvest.test.mjs)

网页的牧场 CGI 会先把背包回执交给工作器，再把同一回执返回给开窗、巡检或登录初始化的调用方。原先两处都会重建库存。如果旧回执已经到达工作器、但其窗口请求尚未返回，后到的库存可能被旧库存再次覆盖，旧行也可能引用后来载入的目录。现在每份有效背包回执绑定该次库存行和当时的目录。窗口取自己回执的内容，后续开窗、训练、自动出售及喂罐读取工作器最近收到的库存。已加入「旧请求读到 4 份且缺目录，新回执读到 2 份且有名称，旧请求随后返回」的用例，待统一运行。这是网页异步调用的修正。[原版背包装载](../_decomp/functions/0x6a3384.c#L344) · [缓存实现](../web/backend/src/workers/modules/ranchCanClock.ts) · [开窗回归](../web/backend/test/ranch-cub-bag.test.mjs)

**重复栏号与等待回执时的背包变更。** 巡检按当前动物行的阶段日期判断窗口，在 `0x769ec4` 只将栏号字节交给喂罐函数。该函数在发包前调用 `0x69f1d8`，从占栏数组开头查找第一个相同栏号，保存其地址。成功回执改写这条记录的阶段时刻与已处理标志；`-50013` 只写标志。工具编号在 `0x6a8636` 存入请求，而成功后的库存扣减和日志分别在 `0x6a86ad`、`0x6a86f2` 重新读取当前背包选中项。网页已按这两个取值时机修改。新增用例包含原始栏号 4 和 260 对应同一字节，以及发送 1 号后背包改选 2 号。指令回放与工作器用例均待统一运行；在途替换场景尚无实号记录。[原版分支回放脚本](../tools/qqhelper-ranch-can-receipts-replay.py) · [工作器用例](../web/backend/test/ranch-friends.test.mjs)

原版 HTTP 接收函数仅在状态为 200 时读取正文。隔离巡检让 12、13 号栏同时进入窗口，12 号栏连续四次收到 HTTP 206，正文均为 `{"ecode":0}`。网页四次请求均指向 12 号，随后依次回读背包和首页；当轮未向 13 号提交喂食，两栏缓存的阶段时刻均保持原值。该用例覆盖客户端对部分响应的处理，实际是否扣罐头仍需服务器前后库存判定。[原版 HTTP 读取](../_decomp/functions/0x6cd3e4.c#L106) · [独立巡检回归](../web/backend/test/ranch-harvest.test.mjs)

**喂罐请求中的编号。** 原版动作 94 把已选工具的 32 位编号转换为带符号的十进制文本，再写入表单。对 12 号栏分别使用编号 0 和 -1 时，截获的字段为 `tid=0, serial=12` 和 `tid=-1, serial=12`。网页独立巡检以目录编号 4294967296 和 4294967295 匹配相应库存，经 CGI 客户端编码后，模拟 HTTP 接口各收到一次相同的工具编号和栏号。服务器是否接受这些构造编号仍无现场记录。[原版表单回放](../tools/qqhelper-ranch-can-receipts-replay.py) · [网页请求回归](../web/backend/test/ranch-harvest.test.mjs)

**目录和库存怎样匹配罐头编号。** 工具目录按编号的低 32 位登记。原版目录写入、追加和查找指令回放中，4294967296 与 4294967295 分别按 0 和 -1 的位型查到原记录。网页此前在目录和背包两处额外要求编号为正，丢失了这些行。修正后，模拟 HTTP 返回的两条目录记录分别匹配库存的 0 号和 -1 号，背包保留各自的名称和数量；三种罐头中 -1 号的正减时最小，因而入选。这些编号用于验证客户端字段转换，未在真实服务器上投喂。[原版目录注册](../_decomp/functions/0x6a811c.c) · [编号查找回放](../tools/qqhelper-ranch-can-clock-replay.py) · [原始 JSON 背包回归](../web/backend/test/ranch-cub-bag.test.mjs)

**背包先于新增罐头编号读回。** 原版读取库存时按编号查工具目录，将结果存入该库存行。回放中，目录已有 1 号，背包先读到 2 号，行内目录指针为零。随后向目录追加 2 号，旧库存行仍为零；再次读取该行才写入 2 号记录的指针。网页此前在打开缓存背包时用最新目录补填旧行，现在沿用该次库存取得的目录。隔离工作器中，缺项行保持空名称和说明，下次库存回读后才显示新增名称和说明，与自动选罐使用新编号的时机一致。缺项时显示空单元格是网页的处理方式；本次原版回放验证的是库存行的目录引用。[原版库存回放](../tools/qqhelper-ranch-can-clock-replay.py) · [窗口填表](../_decomp/functions/0x692c68.c) · [背包缓存回归](../web/backend/test/ranch-cub-bag.test.mjs)

**减时为零或负数的库存。** 原版初次选罐要求减时大于零。当前罐头用尽时，已进入窗口的这一栏改用背包中第一份数量为正的罐头，此处只检查数量。下一栏再按换用后的减时判断。指令回放和网页隔离巡检均覆盖减时为 0 和 -1 的情况：只有这类库存时不会开始投喂；先用完 5 秒罐头后，两种都可被换用一次。下一栏恰好到期时，0 秒罐头可以继续使用，-1 秒罐头则跳过。样本用于核对客户端分支，尚无这种库存的实号记录。[原版选罐与换用回放](../tools/qqhelper-ranch-can-clock-replay.py) · [网页巡检回归](../web/backend/test/ranch-friends.test.mjs)

**阶段日期的下界。** 原版在计算喂罐窗口之前先检查动物记录中的 Delphi 日期是否大于零。把当前牧场时刻和阶段时刻设为相同，在日期零点前 1 秒、零点、零点后 1 秒分别回放，只有第三种进入喂食函数。网页此前会把零或负日期作为候选，库存未知时会多查一次工具目录和背包。现在巡检在查询前过滤这两种日期，库存已知时也使用同一判断。[原版日期回放](../tools/qqhelper-ranch-can-clock-replay.py) · [网页巡检回归](../web/backend/test/ranch-friends.test.mjs)

**动物编号在物种目录中缺失。** 原版首页以物种编号查目录，并将查找结果保存在动物记录中。巡检先读目录名称，再进入单栏的阶段和时间判断。按该版本的静态指令，缺项会从整段扫栏的异常出口 `0x769f34` 继续到自家到期检查，跳过 `0x769f0b` 起的背包和首页回读。网页已按此顺序处理。隔离回归中，「已知、缺项、已知」仅向第一栏投喂，「缺项、已知」没有投喂请求。首栏成功后阶段时刻立即更新；本例关闭自家赶产时没有后续请求，开启时自家到期检查单独读一次首页，两种情况都没有回读背包。[原版目录查找](../_decomp/functions/0x698d4c.c) · [巡检指令证据](evidence/QQHelper_1547_Ranch_Can_Clock.json) · [网页扫栏回归](../web/backend/test/ranch-shop.test.mjs) · [工作器请求顺序](../web/backend/test/ranch-harvest.test.mjs)

**CGI 解析对投喂结果的影响。** 原版喂罐函数收到 `{"ecode":-0.5}` 时按整数零处理；收到只有 `errorCode=-7` 的对象时，读取缺失的 `ecode` 也得到零。原版两次都扣一份本地库存并将动物阶段时刻改为当前牧场时间。`ecode=-1.5` 则保留原时刻和数量。网页此前在通用 CGI 解析处把前两种回执提前判为失败。现在喂罐使用原版的整数字段判断。三份原始 JSON 经模拟 HTTP 返回给实际工作器，第 55 秒投喂后，前两种将阶段时刻更新为第 55 秒，第三种保留第 60 秒，三种均回读一次背包和首页。[原版回执回放](../tools/qqhelper-ranch-can-receipts-replay.py) · [CGI 至巡检回归](../web/backend/test/ranch-harvest.test.mjs)

**喂食回执缺少业务码。** 原版在 `0x6a8695` 取 `ecode` 的 64 位整数值。对 `{}`、`[]`、`{"code":1}`、`{"ecode":null}`、`{"ecode":0.5}` 和文本 `"+$0"` 的业务码均得到零：原版扣一份本地库存，把动物阶段时刻改为当前牧场时间，标记该栏已处理并要求回读。业务码 -50013 只标记已处理；4294917283 与 -7 均保留库存、时刻和栏位标记，并要求回读。网页修正了成功解析的对象或数组缺码时漏记成功的问题；空响应和截断文本仍回读确认。这里验证的是客户端库存处理，真实扣罐另待现场核对。[原版回执回放](../tools/qqhelper-ranch-can-receipts-replay.py) · [网页回执回归](../web/backend/test/ranch-friends.test.mjs)

**整秒边界。** 巡检从动物记录读取已保存的 Delphi 到期日期，与当前牧场日期相减，再换算成秒并截去小数。以 Delphi 日期 45000 的零点读取首页、动物剩余 7 秒、罐头减时 5 秒为例，1 秒后巡检得到约 5.9999995 秒，进入喂食分支。把首页读取和巡检同时推迟 1 秒，得到约 6.0000001 秒，跳过该栏。网页此前直接减 Unix 秒，两次都会跳过；现按原版日期计算。8 组离线对照覆盖到期前后及读取时间移动的边界。[原版窗口回放](../tools/qqhelper-ranch-can-clock-replay.py) · [网页巡检回归](../web/backend/test/ranch-friends.test.mjs)

**首页未给出剩余秒数。** 从自家首页入口 `0x6a5577` 取出动物数组，执行原版解析器，再把生成的动物记录交给 `0x769e27` 的巡检判断。3 号栏从阶段 2 转到阶段 3，选中的罐头减时为 5 秒。在读取首页的同一时刻，`growTimeNext=90` 时原版跳过该栏，省略该字段时原版向喂食函数传入栏号 3。网页此前会漏掉后一种动物，现按零秒计算阶段时刻。工作器回归中只对缺字段的栏位提交一次模拟喂食请求；巡检推迟到读取后 6 秒时，两栏均在窗口外。[原版首页到巡检回放](../tools/qqhelper-ranch-friend-enter-activity-replay.py) · [网页巡检回归](../web/backend/test/ranch-friends.test.mjs)

**喂食窗口的起点。** 原版解析动物记录时调用 `0x6dd1dc` 取当前牧场时间，再加到下一阶段的剩余秒数。该函数在 `0x6dd1e9` 从当前时间减去已保存的校时时差。网页现在在读取有效自家首页时保存这份动物记录的解析时刻，后续巡检沿用它。隔离回归以十六进制文本传入整秒首页时间，解析时牧场时钟已过 0.75 秒。动物还有 60 秒转阶段，罐头减时 5 秒：第 54.5 秒仍相差 6.25 秒，没有投喂；第 55 秒相差 5.75 秒，按原版取整后进入窗口，并发两次巡检只提交一次。[原版动物解析](../_decomp/functions/0x69d728.c#L441) · [原版牧场取时](../_decomp/functions/0x6dd1dc.c) · [巡检回归](../web/backend/test/ranch-harvest.test.mjs)

喂罐成功日志在 `0x6a86d8–0x6a8726` 用本次提交的动物栏号和选中罐头的目录名称拼成「对自己牧场第 [栏号] 号动物喂罐头[道具名]」。普通巡检与训练间隙巡检现共用该日志。隔离回归中，同批三次成功分别记录 0、2、3 号栏及实际换用的三种罐头；目录缺名时保留空括号，明确的非零业务码不写成功日志。原版在成功回执到达时将当前动物的下一阶段时刻更新为牧场当前时间。网页已同步这一步。隔离回归中，动物原定第 60 秒转阶段，第 55 秒喂罐成功，随后首页返回业务拒绝。旧记录立即触发到期检查；下一拍只回读首页，新首页仍报第 60 秒到期，时钟即以它为准。普通拒绝和 -50013 均保留原阶段时刻。[回读失败与恢复回归](../web/backend/test/ranch-harvest.test.mjs) [巡检实现](../web/backend/src/workers/modules/ranchCanClock.ts) · [换罐与日志回归](../web/backend/test/ranch-friends.test.mjs)

**喂罐回执的 JSON 标量。** 回放原版 JSON 解码、发包器的超时判断和喂罐处理器后，数字 0、-1、1.5，布尔值 true、false，以及 null、字符串 "error" 和空字符串这八种正文都直接进入业务处理。它们没有命名字段，原版读取的 ecode 为零，扣一份本地库存并更新该栏时刻。网页此前会向同一栏重发；现在八组双栏工作器回归均只向首栏提交一次，随后喂第二栏，并回读背包和首页。HTTP 空正文与 JSON 空字符串已分别测试，只有空正文会耗尽四次尝试。这里验证的是客户端对这几种回执的解释。[原版回放](../tools/qqhelper-ranch-can-receipts-replay.py) · [双栏工作器回归](../web/backend/test/ranch-harvest.test.mjs)

**同一栏的喂罐重试。** 原版发包器在 `0x69a8c0–0x69a90e` 对无法解析的正文、完全匹配的 `errorType="timeOut"`、或按有符号 64 位整数读取等于 -10000 的 `ecode` 检查尝试次数。初次计为 1，第 2、3、4 次各先等 1000 毫秒。同一栏最多尝试四次。网页巡检按这一边界执行，每次重试前重新检查账号、工作状态、喂食开关与首页。隔离测试依次给 12 号栏返回 HTTP 503、截断 JSON、明确超时和成功，四次均发往同一账号、同一栏和同一罐头；收到成功回执后才给 13 号栏喂食。等待中关闭喂食只发出首笔请求。[原版发送循环](../_decomp/functions/0x69a0c4.c#L231) · [工作器回归](../web/backend/test/ranch-harvest.test.mjs)

第四次回执仍含超时标志时，原版在 `0x69ab68` 将可解析的正文原样交回喂罐处理器。分别回放第四次分支、正文复制和喂罐判断，只有 `errorType="timeOut"` 时，喂罐处理器读取缺省业务码零，在客户端扣一份库存；明确的 `ecode=-10000` 则保留库存。双栏工作器回归验证两种情况都可以继续扫下一栏，只有前一种更新首栏时刻。连续四份截断正文则结束写入并回读背包、首页。`timeout`、`TIMEOUT` 和单独的 `errorCode=-10000` 均不触发上述重试。本地扣罐只表示客户端如何解释最后一份回执，服务端对各次请求的实际扣减需用实号库存核对。[指令回放](../tools/qqhelper-ranch-can-receipts-replay.py) · [双栏回归](../web/backend/test/ranch-harvest.test.mjs)

喂罐回执在 `0x6a8698` 比较完整 64 位业务码是否为零，在 `0x6a873a–0x6a8744` 分别比较高位 -1 和低位 0xffff3ca3，识别 -50013。网页巡检现按相同整数读法区分两条分支。隔离回归中，文本「+$0」确认喂食，「-$c35d」只标记当前栏；正数 4294917283 虽然低位相同，仍走普通拒绝后的回读。网页保留回包未确认时的恢复处理：四次后仍无法读取回执时结束本批写入，重新读取背包及首页。模拟最终 HTTP 503 即使附带 -50013，也不会继续向下一栏投罐。[巡检实现](../web/backend/src/workers/modules/ranchCanClock.ts) · [回执回归](../web/backend/test/ranch-friends.test.mjs)

目录从 `name` 和 `description` 读取名称和备注。背包填表依次使用目录名称、背包数量和目录备注。库存的 `tDesc` 用于筛掉含「仅能」的道具。用原版文本访问器回放这三个键，null、false 和 1.5 分别读为空文本、「false」和「1」，对象和数组读为 JSON 文本。网页已移除从库存借用名称和备注的逻辑。隔离样本中，1 秒道具的库存备注对象含「仅能」，因此窗口与巡检都跳过它，巡检选中下一种 10 秒罐头。缺目录项时网页仍显示库存数量，名称与备注留空；原版遇到缺失目录指针后的窗体状态待现场核验。[原版目录字段](../_decomp/functions/0x6a811c.c#L111) · [活动道具过滤](../_decomp/functions/0x6a3384.c#L330) · [背包填表](../_decomp/functions/0x692c68.c#L59) · [窗口与选罐回归](../web/backend/test/ranch-cub-bag.test.mjs)

罐头目录指针保存在进程的 BSS 地址 `0x78daf8`，数据段的 `0x7864e8` 指向该位置。重建 PE 的 BSS 无文件载荷，新进程从零开始。回放原版 `0x6a8171–0x6a818f` 时，空指针进入构造器调用点，随后把返回的列表地址写入 BSS；已有列表时直接跳过构造，保留原地址。对代码段和数据段检索这两个绝对地址，代码内六处直接引用均属于目录加载和编号查找，唯一直接写入目录指针的是 `0x6a818d`。这一检查无法排除间接清理。切号验收需要同一进程在切号前、退出账号后、再次装载目录前三个时刻的指针和列表记录；网页继续按授权隔离。[原版构造条件](../_decomp/functions/0x6a811c.c#L68) · [冷启动与复用回放](../tools/qqhelper-ranch-can-clock-replay.py)

目录列表仍存活时，再次成功读取 `MCTool` 会向末尾追加记录。按编号查找从第 0 条开始，所以旧编号沿用最早的名称、说明和减时值，新编号从此次读取起可查。原版列表追加与查找指令回放中，依次登记「1 号 20 秒、1 号 3 秒、2 号 5 秒」，查到的仍为 1 号 20 秒、2 号 5 秒。网页背包显示和巡检现在共用当前授权的目录；重复目录回包也不会重置巡检的库存数量或立即改选罐头。隔离巡检验证了 2 号在下一次读取背包时才入选。跨授权仍按网页的账号隔离策略清空目录，原版切号时列表的实际寿命待验证。[原版登记](../_decomp/functions/0x6a811c.c#L121) · [原版指令回放](../tools/qqhelper-ranch-can-clock-replay.py) · [背包名称和说明回归](../web/backend/test/ranch-cub-bag.test.mjs) · [巡检选罐回归](../web/backend/test/ranch-friends.test.mjs)

捐赠训练每轮结束后，若当日经验仍未满，`0x764ae5–0x764af4` 以延时 0 为下一轮登记回调。计时器在 `0x583348–0x583363` 检查到期后才把它投到工作池。巡检直接投给同一工作池：镜像指针 `[0x7874d8]` 指向 `0x78ce8c`。两者最终进入 `0x5799b0`，巡检按回调地址去重，训练续轮的包装任务关闭此项去重。已接受的任务追加到待执行列表，工作线程从第 0 项取任务。因此，若巡检先入队且两项都尚未取走，它会排在训练续轮之前；入队顺序本身不能证明多线程下实际喂食和捐赠的完成顺序。已用原始代码和数据段回放两条提交路径，核对回调地址、任务池指针、延时和去重标志。[训练续轮](../_decomp/functions/0x764918.c) · [到期判断](../_decomp/functions/0x583430.c) · [工作线程取队首](../_decomp/functions/0x57a010.c#L35) · [指令回放](../tools/qqhelper-ranch-can-clock-replay.py)

原版道具目录在 `0x6a8212` 只比较类型的低 32 位，背包在 `0x6a38e3` 比较完整的 64 位类型。背包数量大于零才入表，入表后只存低 32 位。喂食入口在 `0x6a855f` 按有符号库存检查可用量，耗尽时查找第一条正库存。隔离巡检用三个到期栏位核对：数量 4294967296 和 4294967295 的两行分别存为 0 和 -1，另一行 4294967298 存为 2；只有最后一种罐头发出两次请求。网页已按各自字段宽度处理。[原版库存与巡检指令回放](../tools/qqhelper-ranch-can-clock-replay.py) · [三栏位派发回归](../web/backend/test/ranch-friends.test.mjs)

原版在 `0x76a4be–0x76a4e5` 检查牧场对象及计数后，将巡检回调 `0x769d48` 交给任务队列。回调逐只调用喂食入口。对入口 `0x6a84c4–0x6a8508` 的八组指令回放表明，只有训练标志置位、`MCToday.FreshExp` 为假且动物序号等于训练序号时，这一分支才提前返回。相邻栏位进入后续喂食开关检查。网页在捐赠训练两轮之间处理已到期的巡检。上一轮收到确认序号后复核喂食开关和工作阶段；当天训练未满时跳过该序号，也跳过同一首页中已经捐出的旧动物。隔离用例在放养回执返回前连续触发两次维护时钟，确认后只给相邻的 14 号栏位喂一次，先读背包和首页，再继续下一轮捐赠。关闭喂食或工作阶段更换时，已排的巡检不发请求。网页按轮次串行处理；原版多线程请求在真实账号上的完成顺序仍待观察。[训练与喂食联合回归](../web/backend/test/ranch-training-menu.test.mjs) [原版任务入队](../_decomp/functions/0x582f0c.c) · [训练序号与当日标志回放](../tools/qqhelper-ranch-can-clock-replay.py)

罐头目录将 JSON 整数访问器读出的 `effect` 低 32 位存入道具记录，选罐时按有符号秒数比较。原版解析器回放中，4294967301 得到 5 秒，4294967295 得到 -1，2.5 得到 2。网页现以相同值比较：与 20 秒罐头并存时，5 秒和 2 秒的罐头优先，-1 秒和零秒不入选。[原版目录写入](../_decomp/functions/0x6a811c.c#L115) · [候选比较](../_decomp/functions/0x6a3384.c#L354) · [选罐回归](../web/backend/test/ranch-cub-bag.test.mjs)

原版载入类型 7 的道具时，即使缺少名称也登记编号和减时值。背包按编号查目录时命中首条。隔离样本中，同编号首条缺名、减时 5，第二条有名、减时 30，另一种罐头减时 10。网页现选中首条对应的 5，与原版读取和比较顺序一致。[目录登记](../_decomp/functions/0x6a811c.c#L111) · [首条编号查找](../_decomp/functions/0x6a31ec.c#L24) · [选罐回归](../web/backend/test/ranch-cub-bag.test.mjs)

原版扫描类型 7 的背包行时先检查 `amount` 为正，再检查 `tDesc` 是否含「仅能」，最后以 `tId` 匹配罐头目录。网页已移除这三步的替代字段。隔离回归中，仅带 `num` 或 `count` 的行不会被当成库存；仅在 `desc` 中写了「仅能」的有效罐头仍可入选。[原版库存与说明检查](../_decomp/functions/0x6a3384.c#L317) · [罐头选取回归](../web/backend/test/ranch-cub-bag.test.mjs)

REA 从重建 PE 的 `0x769d48` 起完整读取 563 字节，证据编号为 `ev_42bcf9dbdc74f4fedb1dde3ab8a2fc2633748063b6723521d447bd2a94eeb596`。回放先匹配该范围的机器码，再执行 `0x769e49–0x769edc` 的比较分支和原始秒差函数。牧场时钟和喂食返回值由替身提供。12 种输入覆盖正负 5.5 秒、正负 6.5 秒、到点、已处理栏位、无选中工具，以及是否需要刷新。效果为 5 秒时，两侧的 5.5 秒均能派发，6.5 秒均跳过。网页端另测登录初始化、停工、农场忙时的独立牧场派发、并发合并、换罐和操作后的回读。[REA 记录](evidence/QQHelper_1547_Ranch_Can_Clock.json) · [x86 回放](../tools/qqhelper-ranch-can-clock-replay.py) · [调度测试](../web/backend/test/ranch-harvest.test.mjs)

## 牧场防掉线刷新与设置保存

牧场登录在 `0x7675f0` 检查 RefreshMyPasture，开启时以 RefreshMyPastureNum 乘 60000 设置主窗体 +0x46c 的间隔，再启用计时器。设置确认路径在 `0x68a5a4/0x68a5c9` 写开关和分钟数。此路径的 `0x68b9ad` 读取的是**设置窗体**的 +0x46c，用于保存 CloseIsMin。主窗体 +0x488 则属于定时结束。保存后投递的 `0x69224c` 排队出售并检查建筑和玩具。在所查直接引用中，保存没有重新安装牧场刷新计时器。已经触发的刷新回调在 `0x76bebe` 直接读取当前分钟数，用于操作频率判断。[原版主窗体及设置控件](QQHelper_1547_UI_Inventory.md) · [操作频率证据](QQHelper_1547_Function_Parity.md#desktop-ranch-operation-frequency)

网页注册计时器时保留实际间隔，回调按当前设置的分钟数计算频率。测试先注册 37 分钟，再关闭开关并将配置改为 59 分钟；原回调仍读一次牧场，日志显示 37 分钟，频率计算收到 59 分钟。原版开关与 30、37、120 分钟的六种组合已通过 x86 指令回放。[REA 计时器字节](evidence/QQHelper_1547_Ranch_Refresh_Install.json) · [安装分支回放](../tools/qqhelper-ranch-daily-tail-replay.py) · [调度回归](../web/backend/test/scheduler-domain-rest.test.mjs)

## 牧场好友名册回读

合并联系人接口现与牧场主表共用 `GetMCFriend` 的单行解析，按牧场 UID 保留首条合格记录。同一 QQ 下的不同牧场 UID 各有一行。跨域合并先匹配 UID 和 QQ，两个域的 UID 不同时只使用能唯一定位牧场记录的 QQ。牧场等级取该牧场行；好友详情有有效时钟时改用首页经验，只有名册时沿用名册等级，两者都缺失时显示 0。网页原有的合并联系人视图继续提供跨域显示。这次重构还将其右键补草目标限定为已关联的牧场 UID。原版名册依据见下方，接口合并与快捷菜单的改动待统一验收。[名册解析](../web/backend/src/workers/modules/ranchFriends.ts) · [合并联系人接口](../web/backend/src/server.ts) · [快捷菜单回归](../web/frontend/test/ranch-white-roster.mjs)

原版名册装载例程读取独立的 `GetMCFriend` 回包。网页此前在首次取得名册前还会递归搜索自家首页，把任意层的 `friends` 或 `friendList` 数组当作好友行。由此显示的行没有进入工作器名册，且跳过了 `pf` 与 UID 检查。现已移除这条取数路径，主表、好友数和顺序均由名册更新。回归样例先仅刷新含嵌套好友数组的自家首页，再取得正式名册，待统一运行。[原版名册装载](../_decomp/functions/0x6a3d2c.c#L74) · [名册回读用例](../web/backend/test/ranch-friends.test.mjs)

**刷新失败时的详情显示。** 详情接口在有效牧场时钟下接受新动物列表，缺列表时可以显示保留的实时或 Animals 动物行。明确的空数组可以清空旧行。回包被拒绝、缺有效时钟或缺列表且没有可沿用的记录时，网页弹窗在同一牧场授权内保留上次显示的牧场数据，同时接收本次农场结果；跨授权的失败响应显示「牧场资料暂不可用」。离线浏览器先显示一只羊，刷新失败后仍显示该行，随后补草成功并回读到有效空栏、草量 93，再切换授权模拟读取失败，旧草量随之清除。部分回包的详情显示另有待验用例。[原版时钟及空栏回放](../tools/qqhelper-ranch-friend-enter-activity-replay.py) · [工作器回归](../web/backend/test/ranch-friends.test.mjs) · [弹窗回归](../web/frontend/test/ranch-white-roster.mjs)

**好友详情中的同栏记录。** 原版动物表按数组位置加一显示编号。网页详情此前把栏号同时用作显示编号和行标识，两条记录映射到同一栏号时会重号。现在按列表位置编号，分页时接续上一页。离线浏览器用两条栏号均为 7 的记录验证，分别显示为第 1、2 行；手动刷新只返回一只羊后，列表也只剩这一行。[原版填表](../_decomp/functions/0x760284.c#L90) · [网页详情回归](../web/frontend/test/ranch-white-roster.mjs)

**网页弹窗的打开与刷新。** 从实际名册双击好友甲，浏览器详情请求携带农场 UID 201、牧场 UID 101 和打开标志；点击弹窗刷新仍使用同一对 UID，并省略打开标志。刷新未返回时关闭弹窗，打开好友乙，请求改为农场 UID 208、牧场 UID 207，并携带打开标志。最后送达甲的刷新回包，乙的动物行保持不变。空动物列表提示已删除旧版手动拍蚊和清便便入口的说明。[离线浏览器回归](../web/frontend/test/ranch-white-roster.mjs)

**好友详情何时补读。** 原版有效首页把 `items["2"].lv` 写到好友 +0xb4，把 `items["3"].lv` 写到 +0xb8。窝等级非零时直接显示现有记录。窝等级为零时先进入 Animals 缓存读取入口，再检查好友标志 +0x80 和上次读取时间 +0x98。缓存读完后，只要标志非零或时间为零，就调用好友 Enter。8 组指令回放均符合此顺序。网页的手动刷新会请求服务器，正常重开则按窝等级、待重读标志和读取日期决定是否发包。清除授权后会重新读取。仅有旧库摘要时按末行读取日期恢复动物列表，详见下文旧 Animals 的首行门槛。后续巡检重新置位的条件仍待完整核对。[原版首页字段](../_decomp/functions/0x69e408.c) · [收尾与显示分支回放](../tools/qqhelper-ranch-friend-enter-activity-replay.py) · [详情工作器测试](../web/backend/test/ranch-friends.test.mjs)

**零窝等级下的零时钟与补草。** 原版 `0x69c997` 在时钟为零时调用 Delphi 收尾助手 `0x404cfc`。助手从栈中取 `0x69cb19`，跳过 5 字节的异常处理入口，执行 `0x69cb1e → 0x69cafd`，清除 +0x80。写入 +0x98 的路径从 `0x69c9a9` 开始，因此零时钟保留原日期。普通补草从 `0x69bc96` 清除动物的饥饿字节，原有草量和读取日期保留。网页现在保留同一授权下已读的实时详情，待重读触发的零时钟回包可沿用之前的资料，下一次重开复用仍有日期的快照。首次读取零时钟后仍会补读。休息时补草成功后的重开沿用已读草量，手动刷新可取得新草量。三种场景均已添加待验用例。零窝等级重开时原版会重新加载 Jet 动物记录，真实历史库中动物更新、写库和开窗的先后仍待实测。[REA 收尾字节](evidence/QQHelper_1547_Ranch_Friend_Enter_Finally.json) · [REA 打开详情字节](evidence/QQHelper_1547_Ranch_Friend_Detail_Nest.json) · [原版 Jet 读取](../_decomp/functions/0x69c588.c) · [待验用例](../web/backend/test/ranch-friends.test.mjs)

**白名单免帮好友到期时的阶段更新。** 原版定时分支在 `0x69ece5` 调用 `0x69cd5c` 从好友对象 +0xad 读取白名单标志。命中后，`0x69ecf3–0x69ed20` 取牧场时钟，将所选栏位的阶段更新为当前 4、下一 3，到期设为 15 秒后，再重选候选并退出。普通好友从 `0x69ed37` 设置 Enter 待办，随后由首页处理链决定是否赶产。网页移除了免帮分支自行提交的赶产，现更新实时或 Animals 缓存中的阶段。已加入两次到期后无请求、重开工作器续用快照，以及按栏保留导入日期的待验场景。[REA 定时分支字节](evidence/QQHelper_1547_Ranch_Whitelist_Stage.json) · [原版白名单标志](../_decomp/functions/0x69cd5c.c) · [原版重选](../_decomp/functions/0x69be68.c) · [待验用例](../web/backend/test/ranch-friends.test.mjs)

**定时补草的待重读标志。** `0x69ec14` 的补草调用返回后，`0x69ec1c` 置好友的 +0x80，之后才派发 Enter。网页现在在定时补草与回读之间保存待重读状态，再由 Enter 收尾清除。待验用例分别给出成功和普通拒绝回包，检查发首页请求时标志已置位，首页失败返回后标志被清除。[定时补草行为](QQHelper_1547_Function_Parity.md#desktop-ranch-cached-feed) · [待验用例](../web/backend/test/ranch-friends.test.mjs)

同一计时器在 `0x69eb79–0x69ec06` 先判断动物饥饿及好友草量，命中后若自动补草、自家草量或经验门槛不允许补草，则进入 `0x69edb2` 后的迟到回访判断。网页已用待补草数量门控普通到期赶产与偷取回读。四组待验用例覆盖缺草、饥饿、自家只有四棵草，以及草量充足的对照组，分别检查阶段到期和按 UID 排定的迟到回访。[定时补草行为](QQHelper_1547_Function_Parity.md#desktop-ranch-cached-feed) · [待验用例](../web/backend/test/ranch-friends.test.mjs)

**先扫描，再按好友查标志派发。** 原版 `0x76a0f4` 先遍历整个牧场名单，`0x69ea6e` 检查 +0x80 和 +0xae，已有待办的好友跳过新一轮判定。随后 `0x6af1d6–0x6af20a` 每轮读取当前好友的两个标志，其一置位就调用 Enter，等待一秒再继续。首页收尾 `0x69cafd` 清除两者。首读与普通阶段读回用 +0x80，迟到回访与农场唤醒共用 +0xae。扫描和派发均按完整名单处理，登录首次翻阅和小手巡检另有等级门槛。网页现保留定时待办，派发前逐人复核，手动读取完成而清除标志的好友不再被同批重复读取。已排队的农场唤醒沿用置位时的决定。SQLite 认领仅消费所派发的迟到回访，普通阶段读回继续保留原有迟到时点。新增待验场景在第一位好友读取期间手动刷新第二位，两位均低于首次翻阅的等级门槛，总计应发两次首页请求。[REA 扫描字节](evidence/QQHelper_1547_Ranch_Friend_Timer_Scan.json) · [REA 派发字节](evidence/QQHelper_1547_Ranch_Friend_Timer_Dispatch.json) · [待验用例](../web/backend/test/ranch-friends.test.mjs)

**下一拍准备标志的整秒比较。** 原版 `0x69edc9–0x69efb0` 以选中动物的阶段日期和逐栏读取日期为准。没有候选或读取日期不大于 Delphi 零时保留原 +0xac。候选已经到期时，仍活跃的好友或当前阶段未到终态的动物维持置位。未来候选在 `0x69eeec` 使用 `0x4ad568` 取两个 Delphi 日期差的整秒，结果小于 20 才置位。补草条件满足时可单独置位。网页改用同一套日期表示。待验用例取 Animals 阶段时点 1800000022 与检查时点 1800000002，两份存储精度的日期相减并截断为 19 秒，预期这一拍置位，到期时直接读回。[原版整秒运算](../_decomp/functions/0x4ad568.c) · [待验用例](../web/backend/test/ranch-friends.test.mjs)

**安全档和休息的检查位置。** 原版 `0x76a14e` 先扫描整个好友名单，`0x69ec14` 在扫描中调用补草，`0x69ed11` 在扫描中更新白名单动物的阶段。扫描完成后，`0x76a185–0x76a1aa` 才读取牧场休息标志和 `MCOneKeySet`，决定是否投递第二段 Enter。网页现先执行符合条件的补草和阶段更新，再按名册派发首页。牧场安全预设和定时自动休息期间只保留已置位的首页待办，复工后继续派发。补草结束时保留补草前的候选，以便延后收到的有效首页继续使用相应的阶段。网页的全账号手动休息、全局安全模式、工作停止和授权变更仍门控自动写入。待验用例覆盖两位好友的先补草再读回、切出安全档按名册读回、休息期间重复扫描无重复补草，以及复工后读取一次。[REA 扫描与派发门控](evidence/QQHelper_1547_Ranch_Friend_Timer_Gates.json) · [REA 单好友扫描](evidence/QQHelper_1547_Ranch_Friend_Timer_Scan.json) · [待验用例](../web/backend/test/ranch-friends.test.mjs)

**好友补草发送重试。** `0x69bc64–0x69bc68` 将动作 `0x4b` 交给通用牧场发送器。该发送器在 `0x69a8c0` 对无法解码的正文、精确文本 `timeOut` 或有符号 64 位 `ecode=-10000` 最多提交四次，从第二次起每次等待一秒。可解码的第四份回包即使带超时字段，也会由 `0x69bc91` 交给补草统计入口，读取完整的 `code`，按 `code=1` 确认并保存 `added` 的原文本。网页的定时补草和手动补满已共用该发送器。待验用例覆盖截断 JSON、十六进制超时码、第四份超时回包确认添加「004」棵、普通业务字段和可解码的 JSONP 标量。自动休息时的重试沿用扫描许可，换号会中断手动补满的剩余重试及后续读回。[REA 补草派发与回包](evidence/QQHelper_1547_Ranch_Friend_Feed_Receipt.json) · [原版发送器](../_decomp/functions/0x69a0c4.c#L492) · [原版补草统计](../_decomp/functions/0x6e2554.c#L1162) · [待验用例](../web/backend/test/ranch-friends.test.mjs)

**补草失败时的好友列表暂停。** 动作 `0x4b` 在 `0x69ac03` 继续走发送器共用的好友列表检查。原版检索回包 `direction` 中的「好友列表」，并在 `0x69ac4c` 确认完整 `code` 为零后写好友读取暂停标志 +0xaf。网页现在让手动和定时补草共用好友读取暂停。待验用例以 `code=0` 和 `code=4294967296` 分别检查是否派发后续首页，并检查换日后重新开放。[原版发送器收尾](../_decomp/functions/0x69a0c4.c#L616) · [待验用例](../web/backend/test/ranch-friends.test.mjs)

**部分首页保留的窝等级。** `0x69e408` 在 `items` 缺键时保留窝棚等级，只有棚键的对象将窝等级写为零。原版共享的点号访问器在 `items:null` 等非对象根上对 `2.lv` 取数值前缀 2。网页按好友保存窝等级，后续有效部分首页可复用旧动物。打开详情时，已知非零窝等级直接使用已装载的实时或 Animals 动物行，不消费待重读标志，也不要求旧库末行动物的读取日期非零。手动刷新和补草后的详情会显示这次首页的资料及仍可用的旧动物行。待验用例覆盖 `items` 缺键、只有棚、显式 null、标记已置位及读取日期为零的旧库行。[REA 打开详情分支](evidence/QQHelper_1547_Ranch_Friend_Detail_Nest.json) · [查窝棚等级的原版回放](../tools/qqhelper-ranch-friend-enter-activity-replay.py) · [网页回归](../web/backend/test/ranch-friends.test.mjs)

**已有窝等级时重开详情。** `0x75ff59` 检查到非零窝等级后直接跳到显示代码，读取留在好友对象中的草量和动物。零时钟回包在 `0x69c997` 已退出，补草尾段在 `0x69bc96–0x69bcb5` 清除饥饿字节并保留已读草量，赶产在 `0x69ba4b–0x69ba66` 更新所选动物的阶段。网页现在保留已有窝等级好友的详情资料，重开时将当前动物记录合入界面。手动刷新仍提交首页，收到非好友回包时移除已读缓存。待验场景包含零时钟后重开、休息期补草后重开，以及赶产后直接显示更新的阶段。[REA 打开详情分支](evidence/QQHelper_1547_Ranch_Friend_Detail_Nest.json) · [原版零时钟入口](evidence/QQHelper_1547_Ranch_Friend_Enter_Admission.json) · [原版赶产写回](evidence/QQHelper_1547_Ranch_Friend_Enter_Actions.json) · [网页回归](../web/backend/test/ranch-friends.test.mjs)

**动物表如何替换旧行。** 原版填表函数在清空列表控件后，按来包数组长度调整主窗体自己的数组（+0x7d8），每只动物复制 72 字节。回放以 7 号和 14 号栏作为输入，窗体取得独立的两行数组，栏号、阶段日期和目录引用均按原顺序复制。7 号栏有动物，显示行号 1、目录名称、等级「未知」及生产次数「3/6」，行数据绑定窗体副本中的第一条记录。14 号栏的物种编号为零，显示行号 2 和「空位」，行数据为空。随后传入空数组，窗体清除旧行。原版单元格参数在控件接口处截取；直到逐行填充结束，源记录字节未变，好友的 +0x98 和 +0xa0 均无写入。网页普通动物表的离线浏览器回归也验证了未知等级、生产次数、空位以及排序后的菜单目标。[原版填表循环](../_decomp/functions/0x760284.c#L69) · [行数据和单元格回放](../tools/qqhelper-ranch-friend-enter-activity-replay.py) · [网页普通动物表](../web/frontend/test/ranch-animal-table.mjs)

**窗口收到刷新通知时的焦点。** 将同一条 `0x7ff` 消息交给原版分派指令。分派表命中 `0x762dc4`，取出消息中的好友对象，传给 `0x75fd38`。在牧场页上，标题取自处理消息时主窗体当前选中的好友，动物表入口 `0x760284` 则接收消息所带好友的动物数组。给甲、乙分别配置不同数组，发送甲的消息：焦点仍在甲时，标题和数组同属甲；处理前改选乙时，标题含乙的昵称，数组仍属甲；清空焦点后直接进入清理分支。三次回放截至动物表调用前或空焦点退出，均未写入消息所带好友的 +0x98 和 +0xa0。此处使用已装载记录；窗口绘制和表内处理未执行。网页详情弹窗按账号、好友 UID、牧场 UID 和 QQ 重新创建组件，切换好友后旧请求所属实例与新实例分开。这是网页与原版排队通知的差异。[原版分派与数组参数回放](../tools/qqhelper-ranch-friend-enter-activity-replay.py) · [网页详情实例](../web/frontend/src/components/FriendInspectModal.tsx#L25)

**首页末尾的旧礼物和窗口通知。** 原版回放分别切换自动送礼和当前窗口选中的好友，两项条件交叉得到四种结果。开启自动送礼时，首页将当前好友和配置中的礼物编号 42 传给旧送礼入口；该入口直接清理返回。无论是否开启送礼，只有当前窗口选中的正是本次读回的好友对象时，才向主窗体投递一次 `0x7ff` 消息，参数中带有该对象。直到消息投递返回，四种组合均未写好友上次读取时间 +0x98 或活动时间 +0xa0。本次截获了消息参数，窗口收到消息后的处理仍需另查。[首页末尾回放](../tools/qqhelper-ranch-friend-enter-activity-replay.py) · [旧送礼入口回放](../tools/qqhelper-ranch-action-calls.py)

**首页解析后的好友动作。** 原版好友对象的虚方法表将 `0x69caad` 的调用定位到 `0x69b8b0`。在无可偷副产品、关闭赶产和清理的回放中，四份有效首页均进入此方法并经过清理入口，返回前只在解析首页时写过上次读取时间 +0x98，活动时间 +0xa0 保持原值。另对已解析的动物设置可赶产阶段并开启赶产，以无奖励的替身返回值代替发包：原版仍把该动物改为内部阶段 4、下一阶段 3，在牧场当前时间后 15 秒回访，再经过清理入口。这一步也没有写入好友的两个日期。网页对赶产确认和业务拒绝的两项回访测试均通过。实际发包内部及其他好友动作仍不能据此排除。[原版回放](../tools/qqhelper-ranch-friend-enter-activity-replay.py) · [网页回访测试](../web/backend/test/ranch-friends.test.mjs)

**零时钟回包。** 原版在写入好友上次读取时间（+0x98）前，对时间值的高、低 32 位都做比较。x86 分支回放中，0 进入提前退出路径，1、4294967296 和 -1 均继续。网页正式 CGI 入口在时钟缺失或为零时拒收好友首页。检查小手、定时回访和手动补草后的回读共用该入口。隔离回归先保存有效快照，30 秒后收到带零时钟、两类待清理项目及新经验的回包，仅观察到一次 Enter，原快照时间、等级不变。[原版分支回放](../tools/qqhelper-ranch-cache-clock-replay.py) · [好友回归](../web/backend/test/ranch-friends.test.mjs)

**进入好友牧场后的等级。** 名册初建时取 `pastrueExp`。进入好友牧场后，原版在 `0x69c980–0x69c9a9` 判断 `serverTime.time` 是否非零，再于 `0x69c9bd–0x69c9ec` 将 `user.exp` 写入当前好友对象并调用等级函数。网页现在在有效好友首页返回后更新该 UID 的内存等级，详情和主表随之显示新值；零时钟回包保留已有名册等级。离线回归将初始名册等级设为 2，好友首页同时给出 `level=99`、`pastrueExp=2000` 和未加引号的 `user.exp=9007199254741591`。详情和主表均显示低 32 位经验 599 对应的 1 级。第二次首页虽含 1200 经验，但时钟为零，两处仍沿用 1 级。[等级回放](../tools/qqhelper-ranch-cache-clock-replay.py) · [好友详情回归](../web/backend/test/ranch-friends.test.mjs)

**输入 QQ 加入白名单。** 原版在主表勾选具体行，`0x765847–0x76585a` 将该牧场好友对象 +0x20/+0x24 的完整游戏 UID 写入 `uId`。网页的 QQ 输入框是额外入口。此前输入普通长度的 QQ 会保存旧式数字 QQ，而输入长 QQ 才会保存对应 UID。现在两者在牧场名册中唯一匹配时均保存 UID。同一 QQ 匹配多行时，输入框提示从主表选择具体好友；已有的数字 QQ 记录继续生效。浏览器回归核对了实际提交的名单，包括短 QQ 305 保存为字符串 UID「105」，以及已按旧格式保存的 QQ 306 不重复添加。[输入及名单保存](../web/frontend/src/components/FriendsView.tsx) · [浏览器回归](../web/frontend/test/ranch-white-roster.mjs)

**白名单取当前牧场名册。** 原版按已保存的白名单 UID 逐项查询牧场内存对象，找到才建行，昵称和等级取自该对象。网页此前从农牧合并联系人里找显示值，好友在新回包中改名或缺席时可能与牧场主表不同，同一个 QQ 下的两个牧场 UID 也可能合成一行。现在牧场白名单用与主表相同的账号名册。浏览器回归验证了两个共用 QQ 的 UID 各自显示原昵称和等级、仅在联系人回包中的 UID 隐藏，以及输入超过 JavaScript 安全整数范围的 QQ 时保存正确的牧场 UID。清空账号名册后隐藏全部对应行，已保存的白名单仍在。[原版查找与填表](../_decomp/functions/0x68f31c.c#L94) · [浏览器回归](../web/frontend/test/ranch-white-roster.mjs)

**昵称。** 原版从名册行的 `userName` 读取文本，写入好友对象 +0x18；牧场白名单直接显示这个字段。构造函数回放中，只有 `nick`、`nickname` 和 QQ 号的行得到空名，显式空串也得到空名，首尾空格及全空格名称均保留。网页好友名册、主表和牧场白名单已取消昵称栏的备用值。隔离 Chrome 从模拟游戏回包经过后端加载了三位好友，核对两张表的三个昵称单元格都分别显示空名、保留首尾空格的「  牧友  」、空名。若回包用数字充当昵称，网页现在按数字原文区分整数、至多四位小数的定点数，以及浮点数。原版对浮点数先取 15 位有效数字，再去掉小数点及后面的文本。隔离 Chrome 验证两张表分别将 0.000001、0.000012 和 -0.5 显示为「1E-6」「1」「-0」。JSON 与 JSONP 回归另覆盖同值数字写成整数、小数或指数时的差别。360 个固定种子的离线样本中，359 个取得原版文本，均与网页一致；其余一个大尾数带负指数的样本未在 x86 回放环境中取得返回值，仍未核实。[好友对象写入](../_decomp/functions/0x69e504.c#L45) · [白名单取值](../_decomp/functions/0x68f31c.c#L112) · [名册昵称回归](../web/backend/test/ranch-friends.test.mjs)

**入列条件。** 原版读取名单行的 `pf` 时调用 JSON 布尔访问器。用原版 x86 JSON 解析器和访问器回放，缺失、null、false、数值零和空字符串均不入列；字符串「0」「False」、非零数值、数组和对象均可入列。随后用完整游戏 UID 排除自己和重复行。网页先前默认缺少 `pf` 的好友已开通牧场，并按 QQ 额外排除同号行。现在工作器按原版规则判断，合并好友清单接口也对牧场来源应用相同的开通标记。[原版筛选与 UID 比较](../_decomp/functions/0x6a3d2c.c#L95) · [网页回归](../web/backend/test/ranch-friends.test.mjs)

**显示等级。** 原版名单只读取 `pastrueExp`。构造函数回放中，仅带 `level=10` 或 `pastureExp=200` 的行均为零级；经验 199 为零级，199.5 经整数访问器舍入为 200 后为一级。等级函数取经验的有符号低 32 位，先加 25、整除 100，再估算并复核下一级门槛。原版指令中，加 25 的有符号溢出使 2147483622 和 2147483623 分别得到 4633 级和 1 级。网页名册和好友清单的牧场等级均已按此计算，未加引号的长经验值在解析时保留低位。[原版字段](../_decomp/functions/0x69e504.c) · [等级函数回放](../tools/qqhelper-ranch-cache-clock-replay.py) · [网页回归](../web/backend/test/ranch-friends.test.mjs)

原版 `GetMCFriend` 从已有数组长度开始。每个合格的来行先按完整 UID 查找，命中时沿用原对象，未命中才追加。回包缺席的好友仍在名单里。读取结束后，原版对整个数组按等级交换排序。网页此前用最新回包替换名单，同一授权下会丢失缺席好友，也会用重复 UID 的昵称和等级覆盖旧值。现在保留已有行，并把新行按回包顺序加入后一起排序。工作器回归覆盖重复 UID 改名、缺席好友、空回包、同级好友在交换排序后的位置，以及旧请求在重新授权后才返回。[原版名册读取](../_decomp/functions/0x6a3d2c.c#L83) · [UID 查找](../_decomp/functions/0x6a5a8c.c#L33) · [整表排序](../_decomp/functions/0x6a3c54.c#L42) · [工作器回归](../web/backend/test/ranch-friends.test.mjs)

新建好友的活动时间字段 `TMCUser +0xa0` 初值已确认。用原版 JSON 解析器和构造函数回放时，先将待分配内存填为 `0xa5`。对象大小为 208 字节；从分配到构造返回，监测到 `0x4043ca` 分别向 +0xa0 和 +0xa4 写入四字节零。名单行中的金币 678 和经验 200 均进入各自字段；同一行带有 `last` 和 `lastUpdate` 也没有改变这个日期。该回放覆盖新建对象。之后哪些操作会写入非零日期仍待查证。[好友构造](../_decomp/functions/0x69b1e4.c) · [名单行字段](../_decomp/functions/0x69e504.c) · [活动判断](../_decomp/functions/0x69f108.c)

**空栏好友首页的回读。** 给已有好友的上次读取时间（+0x98）和活动时间（+0xa0）预填两个不同日期，监测相邻 16 字节的写入。模拟首页同时带有 `last`、`lastUpdate` 和 `user.last`。当 `serverTime.time` 为 0 时，原版在检查处退出，两个日期均保留，也未投递缓存任务。取 1780000000 或 4294967296 时，原版均在 `0x69c9b6` 把当前牧场时钟写入 +0x98，同时更新经验和草量。直到守卫解析返回，+0xa0 均无写入。回放使用固定牧场时钟。[好友首页日期写入回放](../tools/qqhelper-ranch-friend-enter-activity-replay.py)

**好友的缓存任务。** 两次有效的空栏首页均将同一好友对象传给回调 `0x69d418`。用捕获的地址和对象执行回调，模拟 Jet 查询该 UID 后返回 0 行或 2 行。前者只生成一次按 `sId` 排序的查询，后者依次生成查询、按该 UID 删除、再次查询。两次回调均正常返回，均未写入好友的 +0x98 或 +0xa0。[空栏回调回放](../tools/qqhelper-ranch-friend-enter-activity-replay.py)

在同一好友对象中放入两条动物记录，并模拟数据库已有一行，回调先编辑旧行、再追加新行。两次传给字段设置函数的 `HarvestTime` 和 `UpdateTime` 都是该动物自己的日期，分别取自动物记录 +0x20 和 +0x40，好友的 +0x98 和 +0xa0 均无写入。网页读取临时 Jet MDB 中的相同四个日期值，逐行还原到对应的时刻。原版回放替代了数据库接口并略过行内标量的清理，网页测试使用实际 Jet 引擎创建的样本库。历史 MDB 整库仍待核对。[原版逐行保存](../_decomp/functions/0x69d168.c) · [回调回放](../tools/qqhelper-ranch-friend-enter-activity-replay.py) · [网页 MDB 读取测试](../web/backend/test/desktop-animals-import.test.mjs)

**有动物的好友首页。** 原版解析器跳过购买时间为零的行，把 3 号栏的 21 号动物与目录匹配并选为候选。对当前阶段 2、下一阶段 3 的回包，`growTimeNext=90` 时到期日为读取时刻后 90 秒；省略该字段时仍选中同一动物，到期日等于读取时刻。两次同步解析都更新了上次读取时间 +0x98，直到守卫解析结束均未写入好友活动时间 +0xa0。网页此前在缺少剩余秒数时丢弃该候选，现已修正好友的到期计算和主表时间显示。[原版解析回放](../tools/qqhelper-ranch-friend-enter-activity-replay.py) · [好友候选回归](../web/backend/test/ranch-friends.test.mjs)

将动物候选指针清零，单独回放 `0x69f134–0x69f19a`，可以复验活动字段本身的效果。手工设定的活动日期为当天、过去或未来 30.5 天时，三次都判为活跃；恰好过去或未来 31 天时，两次都判为不活跃。网页目前仅依据动物快照判断活动期，尚无对应此字段的已核实数据来源。[五组原版指令回放](../tools/qqhelper-ranch-cache-clock-replay.py) · [活动字段与受影响入口](QQHelper_1547_Function_Parity.md#desktop-ranch-activity-time)

**两小时回读。** 原版在 `0x740f13` 调用农场名册读取，返回后于 `0x740f18–0x740f29` 检查牧场对象指针，非空才调用牧场名册读取。用原版代码和数据段回放，分别在农场读回前后设置或清除指针，四种组合均以返回时的指针为准。网页现将本次授权已有自家牧场首页作为牧场初始化凭据。两域工作时先等农场名册，只开牧场时直接按牧场条件读取。关闭网页校时开关仍可刷新名单；同一授权有定时回读在途时不会重复派发牧场请求。工作器回归覆盖农场请求期间牧场才初始化、牧场停工、旧授权回包和重新授权后尚无首页的情况。[原版定时任务回放](../tools/qqhelper-ranch-daily-tail-replay.py) · [网页定时器回归](../web/backend/test/scheduler-domain-rest.test.mjs)

## 好友空栏与罐头异常回包复核

手动打开好友详情时，网页也从首页 `status` 取低 32 位，再按该编号查目录中的阶段文字。隔离 CGI 回归同时验证了两条已占栏记录：无目录的 31 号动物收到原始数值 9007199254740997，显示「阶段5」；有目录的 32 号动物收到文本「+$100000003」，显示目录第三项「生产期」。查看详情只读该好友的牧场首页。[原版阶段装载](../_decomp/functions/0x69d728.c#L253) · [详情与目标 UID 回归](../web/backend/test/ranch-friends.test.mjs)

普通动物首页的 `status` 在 `0x69daed` 按整数低 32 位选择分支，再将转换后的阶段写入动物记录。自家成熟收获在 `0x6a221d` 识别内部阶段 5，自家赶产在 `0x6a22ce` 识别内部阶段 3 后复核饥饿标志。网页现在对自家和好友赶产、成熟收获、阶段计时和好友休眠使用同一映射。隔离回归中，文本「+$100000003」可作为首个未饥饿的赶产目标；原始阶段 4294967302 可触发一笔批量成熟收获。[原版阶段装载](../_decomp/functions/0x69d728.c#L253) · [自家成熟与休眠回归](../web/backend/test/ranch-harvest.test.mjs) · [好友选栏回归](../web/backend/test/ranch-friends.test.mjs)

**首页待清理数量。** 原版 `0x69e31c` 依次取 `badinfo[0].num` 和 `badinfo[1].num`，把整数访问器的低 32 位写入蚊子和便便计数。清理入口按有符号正数派发。回放同一访问器时，原始数值 9007199254740997 的低位为 5，文本「+$100000002」为 2，4294967295 的低位按有符号值为 -1，数值 1.5 和 2.5 均读为 2。网页好友详情显示可清理数量，自家和好友清理共用这一读法。自家回归中，首页解出 3 只蚊子和 2 份便便，依次提交蚊子栏 1 两只、栏 2 一只，再清理便便位置 0 和 1；好友详情经过完整 CGI 解析后显示 5 和 2。[原版首页装载](../_decomp/functions/0x69e31c.c) · [原版清理派发](../_decomp/functions/0x69b2a0.c#L107) · [首页、详情与分槽回归](../web/backend/test/ranch-friends.test.mjs)

**不完整的清理名单。** 好友首页 `0x69ca52` 和自家首页 `0x6a5572` 共用装载器。缺少 `badinfo` 键时，`0x69e34b/0x69e350` 清零两项；显式 null、非数组或空数组会在第一项写入前中断，保留两项。只有第一个数组项时，`0x69e385` 先写蚊子数，便便数保留。数组内显式 null 可读作该项的零值。网页分别按自家及好友保留计数，好友详情与自动清理共用该状态。通常的清理流程结束后按 `0x69b779–0x69b780` 清零两项。在途清理期间取得的新首页仍保留自己的计数。已补充两端的待验场景和原版指令回放，回放在异常指令前核对写入，完整 Windows 异常派发待现场核实。[REA 清理名单机器码](evidence/QQHelper_1547_Ranch_BadInfo_Counters.json) · [原版清理收尾](../_decomp/functions/0x69b2a0.c#L276) · [待验指令回放](../tools/qqhelper-ranch-friend-enter-activity-replay.py) · [网页回归](../web/backend/test/ranch-friends.test.mjs)

**打蚊和清便便的计数与收益。** 原版用回执 `num` 的完整有符号 64 位值判断是否发生了清理，结合奖励是否为零，决定是否登记该好友用于帮忙上限判断。打蚊日志的数量和经验各取低 32 位。清便便在 `0x6e31f5` 把奖励份数 `repNum` 乘以 30，只保留有符号低 32 位；乘积为正时显示收益日志，今日其他金币累加该乘积。隔离回归中，`num=4294967296`、`repNum=4294967296` 可以登记无奖励好友；原始份数 9007199254740994 记 60 金币，随后份数 143165576 的乘积为 -16，累计变为 44，后一笔没有正收益日志。上述金额来自客户端回执统计。[原版计价和日志](../_decomp/functions/0x6e2554.c#L731) · [好友上限分支](../_decomp/functions/0x6e2554.c#L1279) · [日志和上限回归](../web/backend/test/ranch-friends.test.mjs) · [收益回归](../web/backend/test/ranch-daily.test.mjs)

**普通赶产的逐只日志和帮忙经验。** 原版 `0x69cd64` 检查完整整数 `code=1`。`0x6e3277–0x6e3400` 只为完整整数 `status=4` 的动物写日志，按回执顺序取物种编号的低 32 位查名。没有动物数组时写「一键抓取」，空数组不写动物日志。今日帮忙经验一次累计 `addExp` 的有符号低 32 位。逐只日志从同一金额起算，自家每只扣 5、好友每只扣 2，扣后非负才显示对应经验。用三只生产动物和 5 点经验回放原版分支，自家只在首只显示「经验+5」，好友在前两只显示「经验+2」。网页已按此记账和显示。隔离回归另覆盖重复物种、错误状态的高位非零、长整数经验、普通业务码与超时回包。[原版赶产确认](../_decomp/functions/0x69cd64.c#L58) · [原版逐只输出](../_decomp/functions/0x6e2554.c#L780) · [日志回归](../web/backend/test/ranch-friends.test.mjs) · [今日经验回归](../web/backend/test/ranch-daily.test.mjs)

普通动物按完整的有符号 64 位购买时间占栏。原版在 `0x69d7f0` 同时检查高、低半部。六组原始 JSON 回放中，0 和 0.5 跳过，1.5、-1、文本「0x100000000」和 9007199254740993 均入栏。好友休眠另按转成本地 Delphi 日期后大于零判断。网页的自家与好友列表、补草、阶段巡检及成熟收获计价均使用已占栏记录。网页菜单把超出安全整数范围的购买时间保留为十进制文本；回读时若同栏同物种的时间从 9007199254740993 变为 9007199254740992，旧菜单会停止捐赠。[原版装载](../_decomp/functions/0x69d728.c#L121) · [日期换算](../_decomp/functions/0x6cdb5c.c) · [占栏回归](../web/backend/test/ranch-harvest.test.mjs) · [菜单回归](../web/backend/test/ranch-training-menu.test.mjs)

原版从同一记录取栏号的低 8 位和物种编号的低 32 位。智能喂罐按该物种编号查名称并跳过金钻，普通动物的「+$101」栏号发为 1。网页自动训练、自家菜单和好友详情也使用记录栏号；手动捐赠遇到两只已占栏动物映射到同一栏号时停止，避免向无法区分的目标提交。这是网页附加的复核。成熟收获的回执则按同栏第一只占栏动物计价。[栏号和物种装载](../_decomp/functions/0x69d728.c#L143) · [原版训练选栏](../_decomp/functions/0x6aa7fc.c#L68) · [喂罐与好友详情回归](../web/backend/test/ranch-friends.test.mjs) · [收获计价回归](../web/backend/test/ranch-daily.test.mjs)

**普通副产品的剩余产量与收取标记。** 原版按 `stealflag` 对象的文本键查物种，`0x40d250` 将键转为 32 位整数；「031」和「+$1f」均匹配 31，超出范围的十进制键 4294967327 被拒绝。标记取整数低 32 位，值为 3 才检查该物种已占栏动物的剩余产量；`totalCome` 以有符号低 32 位大于零为准。原版 JSON 访问器回放中，标记 9007199254740995 和产量 9007199254740993 分别得到 3 和 1，产量 4294967295 则为 -1。网页自家延时起算与好友巡检现共用这一匹配，好友另检查金钻物种与猎人。隔离测试覆盖原始长整数、前导零、十六进制键、越界键、自家延时收获和好友收取后的回读。[原版标记遍历](../_decomp/functions/0x69e72c.c#L77) · [原版整数键](../_decomp/functions/0x403ca0.c) · [自家收获回归](../web/backend/test/ranch-harvest.test.mjs) · [好友回归](../web/backend/test/ranch-friends.test.mjs)

## 好友补草与猎人状态

**清理回执跨过午夜。** 在原版连续两个换日分支中截取限额设置和清单清除调用：打蚊、清便便两个上限均置零，清除方法的目标均为打蚊好友表（+0x1d8），清便便好友表（+0x1dc）保留。网页此前在请求前确定游戏日，午夜后返回的第四位好友可能把两类上限写到昨日。现在在处理好友清理回执时重新核对牧场游戏日。隔离回归中，前三位好友在午夜前清理成功但无奖励，第四位好友的打蚊回执在午夜后到达：清便便在第四位达到上限，打蚊在第七位达到上限，两次均写入新日。这个测试固定了回执与午夜的先后，实际桌面线程的调度顺序仍待现场记录。[换日分支回放](../tools/qqhelper-ranch-daily-tail-replay.py) · [回执按好友登记](../_decomp/functions/0x6e2554.c#L1279) · [跨午夜工作器回归](../web/backend/test/ranch-friends.test.mjs)

**补草确认后重新打开详情。** 原版动作 75 用回执的 `added` 写添加数量日志，随后清除各栏的饥饿标记。对 0、1、3 栏回放清除循环，初始草量 9 均保持不变。网页在休息时允许手动补草并推迟首页回读；此前重新打开详情仍可能显示补草前的草量。现在确认补草后清除目标好友的实时首页缓存。两位好友起初均为 9 棵，甲的回执确认添加 4 棵，下一次服务器首页给出 18 棵。隔离测试中，打开乙沿用 9，打开甲单次请求得到 18，再开甲沿用 18。这里的缓存失效是网页处理推迟回读的规则。[原版回执](../_decomp/functions/0x6e2554.c#L1162) · [清除循环回放](../tools/qqhelper-ranch-cache-clock-replay.py) · [工作器回归](../web/backend/test/ranch-friends.test.mjs)

**详情弹窗手动补草。** 网页先完成当前详情读取再允许补草，补草及其回读完成前也禁用弹窗刷新，避免旧草量覆盖新首页。离线浏览器从农场 UID 208、牧场 UID 207 的好友打开详情，按钮提交的补草目标为 207。回执提供草量 93 和空动物列表时，弹窗直接显示这两个值，没有再次请求详情。按钮间的等待是网页弹窗处理并发请求的行为。[浏览器请求与显示回归](../web/frontend/test/ranch-white-roster.mjs)

**受限好友的恢复时刻。** 原版 `0x69eacf–0x69eb0e` 将两份 Delphi 日期的绝对差转换为整分钟，结果超过 5 才放行。用原版日期差函数回放，以 Unix 秒 1800000000 为起点，经过 360 秒时仍等待，360.001 秒时放行；起点后移五秒，恰好 360 秒即可放行。网页现在用相同的日期表示比较，定时回访和收取前检查共用这一条件。这里验证的是客户端允许发起下一笔操作的时刻，实际发包还取决于下一次巡检。[六组原版边界回放](../tools/qqhelper-ranch-cache-clock-replay.py) · [回访与批量收取回归](../web/backend/test/ranch-friends.test.mjs)

用原版 JSON 解析器从 `0x69cf7c` 执行至重发、记录等待时点或结束三个分支，核对了 12 组回包与尝试次数。相同的 `ecode=-20000` 在首次尝试时先重发，第二次才进入记录等待时点的分支。单独给出 `errorCode=-10000` 则首次直接记录等待，而 `ecode=-10000` 在第二次尝试时结束。同低位的正数也按高位正确区分。回放终点在分支入口；六分钟的恢复时刻由网页计时回归另验。[十二组原版指令回放](../tools/qqhelper-ranch-steal-retry-replay.py) · [网页计时回归](../web/backend/test/ranch-friends.test.mjs)

好友副产品收取在 `0x69cf89–0x69cf96` 比较 `ecode` 的高、低两部分，首笔明确返回非零值时再提交一次。随后按完整错误码判断该好友是否进入六分钟等待。隔离回归中，首笔文本「+$100000000」虽低位为零，仍触发第二笔；文本「-$4e20」匹配 -20000，而低位相同的正数 4294947296 不会触发等待。[收取与等待回归](../web/backend/test/ranch-friends.test.mjs)

好友副产品成功行逐行写日志。原版从目录记录 `+0x0c` 取副产品名称，从 `+0x30` 取单位，按金钻标志选择「金币+」或「金钻+」。网页现在按回包顺序穿插成功行和错误行，成功行使用该行实际记账时的数量与估值。回归依次得到「鸡蛋 ×2枚 金币+18」、中间错误消息和「鸡蛋 ×1枚 金币+9」。另用负单价验证乘法低 32 位回绕，估值为零也能保留。这里的金额是按目录或仓库售价计算的估值。[原版名称装载](../_decomp/functions/0x69804c.c#L160) · [原版日志](../_decomp/functions/0x6e2554.c#L678) · [逐行日志回归](../web/backend/test/ranch-friends.test.mjs) · [估值回归](../web/backend/test/ranch-daily.test.mjs)

好友副产品错误行的物种编号低 32 位为负数。原版读取该行第二项的文本，将其中每处「你在」替换为「在 【好友昵称】 的牧场」后写日志。隔离回归覆盖无替换词、含两处替换词以及错误与副产品混排的回包。物种编号有效时，原版直接将有符号数量乘以单价，零和负数也进入逐行日志及估值。网页在单价 9、数量依次为 4294967295 和 0 时，读出估值 -9 和 0，当日估值合计减少 9。网页巡检另按本次回包是否有正数量记录收取次数。[原版错误行](../_decomp/functions/0x6e2554.c#L635) · [原版计价](../_decomp/functions/0x6e2554.c#L679) · [回执与巡检回归](../web/backend/test/ranch-friends.test.mjs) · [估值回归](../web/backend/test/ranch-daily.test.mjs)

好友副产品收取回执按行读取物种编号和数量。原版在 `0x6e2736` 按编号的有符号低 32 位区分错误行，在 `0x6e286b` 取数量低位用于计价和日志。网页现在保留原始 JSON 长整数再取低位。隔离 CGI 返回编号 9007199254741023、数量 9007199254740995，成功收取明细读为物种 31、数量 3；另一行编号「+$20」、数量 2.5 读为物种 32、数量 2。此项核对覆盖正数量明细，原版对错误行另有日志分支。[原版回执](../_decomp/functions/0x6e2554.c#L607) · [好友副产品回归](../web/backend/test/ranch-friends.test.mjs)

**概览中的猎人名称。** 自家首页在 `0x6a55b0` 取 `guard`，于 `0x6a55c3` 调用与好友共用的解析函数。该函数将 `name` 的文本写入对象 `+0x8c`，另存 `striketime`。网页自家概览和好友详情现从 `guard.name` 取名。隔离回归同时提供根字段 `hunter` 和巡游标志，验证两处均保留守卫名称的首尾空格，在守卫对象缺名时显示为空。守卫的拦截时间为零仍可显示名称。[原版守卫解析](../_decomp/functions/0x69e218.c#L46) · [概览与详情回归](../web/backend/test/ranch-atlas.test.mjs)

**连续首页的猎人状态。** 用原版 JSON 解析器、首页的字段查找方法及 `0x69e218` 连续更新同一个牧场对象。省略 `guard` 时，已有名称和拦截时间均保留。显式 `null`、空对象和字符串均使名称清空、拦截时间归零。网页自家概览和同一好友的定时补草限制已区分缺键与空值。数值型 `guard.name` 经原版文本访问器读取时，9007199254740993、-0.5 和 0.000001 分别得到「9007199254740993」「-0」和「1E-6」。网页自家概览与好友详情现按相同的原始 JSON 数字显示。[九份原版回包](../tools/qqhelper-ranch-guard-replay.py) · [自家概览与好友详情](../web/backend/test/ranch-atlas.test.mjs) · [好友补草](../web/backend/test/ranch-friends.test.mjs)

好友详情也沿用该好友在本次授权下最近一次读到的猎人名称。隔离回归先读取甲的猎人「巡护员甲」，再读省略 `guard` 的乙，乙的名称为空。回到甲后，缺键仍显示「巡护员甲」，显式 `null` 则清空。手动查看与补草后回读共用同一份按 UID 保存的名称。[好友详情回归](../web/backend/test/ranch-friends.test.mjs)

好友副产品收取也读取当前好友记录中的猎人拦截时间。连续回包测试先给出空名称和 `striketime=-1`，再给出有可收副产品、但缺少 `guard` 的首页；开启避开猎人后，两次都只读取首页。第三次明确返回 `guard:null`，才提交一笔收取并回读。补草仍要求名称非空且拦截时间为正，收取则检查拦截时间是否非零。[原版守卫读取与保留](../tools/qqhelper-ranch-guard-replay.py) · [好友副产品收取回归](../web/backend/test/ranch-friends.test.mjs)

**好友草量、饥饿和猎人。** 原版好友首页在 `0x69c9f1–0x69ca21` 保存草量整数的低 32 位，按有符号值小于等于 5 设置补草标记。指令回放中，未加引号的 9007199254740997 写为 5 并置位，文本「$100000006」写为 6 并清除，4294967295 写为 -1 并置位。网页好友详情和定时补草现使用相同的数值转换；旧缓存缺少草量时仍保留未知状态。`0x69dc48` 用 JSON 布尔访问器读取各栏 `hungry`。原版回放中字符串「false」和「0」都表示饥饿，空字符串、布尔 false 和 null 均表示未饥饿。隔离回归验证了草量 5 的无饥饿好友申请 5 棵、草量 6 的单只饥饿动物申请 4 棵，以及手动回读详情显示完整编号低位对应的 300 棵。猎人字段 `striketime` 同样以有符号低 32 位保存，定时补草要求它为正且猎人名非空。[原版动物布尔读取](../_decomp/functions/0x69d728.c#L319) · [原版猎人读取](../_decomp/functions/0x69e218.c#L46) · [好友详情与补草回归](../web/backend/test/ranch-friends.test.mjs)

有效好友首页带非零 `serverTime.time`，但缺少 `animalFood` 时，原版整数访问器给出的草量是零。网页现在将它保存为本次观察到的零草量。隔离巡检中，好友有一只未饥饿动物，工作器提交一笔 5 棵的补草请求；从旧快照恢复时，缺少草量仍保留未知状态。补草请求的数量与服务端实际添加量分别记录。[好友补草回归](../web/backend/test/ranch-friends.test.mjs)

**好友补草失败后的自动开关。** 好友补草返回后，原版 `0x69bc91` 调用动作 75 的回执处理。完整整数 `code=1` 时，成功日志使用回包 `added` 的文本。回归中申请 8 棵、回包返回「004」，日志记录实际添加「004 棵」，随后回读好友首页。业务拒绝时，原版检查失败提示是否包含「仓库牧草存量不足」，并检查自家背包库存是否小于 1000；任一满足即将 `AutoFeed` 写为 0 并保存。原版指令回放验证了普通拒绝时 999 棵关闭、1000 棵保留，以及库存 1200 棵但收到仓库不足提示时关闭。网页已在定时补草和手动加满两条路径接入此判断，原先只记录了部分成功回执。隔离手动回归同时检查了该账号 SQLite 设置和运行中的开关。传输失败或授权已变更时保留现有设置。[原版成功日志](../_decomp/functions/0x6e2554.c#L1162) · [原版关闭并保存开关](../_decomp/functions/0x6e2554.c#L1205) · [定时与手动回归](../web/backend/test/ranch-friends.test.mjs)

**好友补草后的饥饿标记。** `0x69bc91` 处理补草回执，随后 `0x69bc96–0x69bcb5` 遍历该好友的动物记录，逐栏清除偏移 `+0x10` 的饥饿字节。原版指令回放检查空栏列表、一条和三条记录，并逐字节验证其余字段保留原值。网页原先要等好友首页回读成功才更新饥饿状态。现在手动和定时补草收到有效回执（含普通业务拒绝）后更新当前会话中的栏位；首页回读失败时，列表和后续按栏位判断的操作使用这个状态。下一份含动物列表的首页重新决定各栏是否饥饿。隔离测试验证了申请 8 棵、只确认 2 棵，以及收到业务拒绝两种情况；另一项测试验证手动补草只影响目标好友，回读失败时 SQLite 仍保留上次从服务器得到的快照。该标记反映原版客户端行为，实际添加量取自回包。[原版循环回放](../tools/qqhelper-ranch-cache-clock-replay.py) · [手动与定时回归](../web/backend/test/ranch-friends.test.mjs)

## 好友回访与动物缓存

批量手动补草区分提交回执和随后的好友首页回读。在首位补草已确认、首页尚未返回时换授权，网页保留这笔确认，停止下一位并报告「好友补草确认 1/2 · 账号授权已变更」。此前只显示确认数量。手动入口也按完整数值判断目标是否为自己，避免账号 UID 带前导零时向自家提交好友补草。已加入两种情况的待验用例。[批量入口](../web/backend/src/workers/scheduler.ts) · [补草用例](../web/backend/test/ranch-friends.test.mjs)

牧场好友主表从勾选、打开详情到批量补草均按当前账号授权处理。网页原先只在换账号或搜索时清除勾选，同账号更换授权后可能留着旧详情，正在等待的补草请求也能回写旧消息和状态。现在切换授权即关闭该表的好友菜单和详情，清除勾选及忙碌标志，迟到的补草回执不再更新新会话。已加入同一好友同时存在于前后两份名册的浏览器用例，待统一运行。这是网页授权隔离的修正。[好友主表](../web/frontend/src/components/MainWorkspace.tsx) · [浏览器用例](../web/frontend/test/ranch-gold-balance.mjs)

普通动物表对目录缺项和已知空位有不同显示。原版目录查找未命中时返回空指针，首页在 `0x69d8af` 把查找结果存入栏记录。填表先在 `0x760394` 写编号，再于 `0x7603a9` 读目录编号。目录指针为空会转入整段填表的异常处理，已写编号保留，后续行不再加入；有效目录记录的编号非正时才填「空位」。网页现对正物种号查不到目录的栏位单独标记，普通动物表仅显示到该栏编号，禁用该行菜单。此处理限于显示，首页快照仍保存全部动物。依据为静态指令，含中间栏缺项的浏览器用例待统一运行。[原版查目录](../_decomp/functions/0x698d4c.c) · [原版填表](../_decomp/functions/0x760284.c#L90) · [浏览器用例](../web/frontend/test/ranch-animal-table.mjs)

好友记录的活动日期 +0xa0 和所选动物的购买日期是两条独立判断。复核 `0x69f134–0x69f14e`，前者单独传给整日差例程；四处形如 `fstp qword ptr [寄存器+0xa0]` 的直接写入分属 `0x51d130`、`0x51d184` 与 `0x6c3144` 的数值计算，均未提供好友日期来源。动物的购买日期则有明确赋值路径：实时首页把 `buyTime` 经 `0x6cdb5c` 换算后保存，选择动物时 `0x69c1bc` 检查其日期为正，对饥饿或终态动物取与牧场当前日期的绝对整日差。网页已修正休眠判断。以购买秒 1797321600、当前秒 1800000000 为例，换算后的日期差略小于 31 天，再过一秒才满足休眠门槛。该边界用例待运行。[首页购买日期](../_decomp/functions/0x69d728.c#L167) · [休眠分支](../_decomp/functions/0x69be68.c#L235) · [好友用例](../web/backend/test/ranch-friends.test.mjs)

好友表在 `0x75c1ce` 将牧场时钟与选中动物的双精度阶段日期比较，相等即取到期文字。对未来日期，`0x75c205` 调用 `0x6ccc0c`，分别截取日期差的累计小时、分钟和秒，再计算显示的分、秒。网页现将阶段日期从后端传至好友表。实时首页在读取日期上加剩余秒数，旧 Animals 库则从所选动物的绝对时刻还原日期。无此字段的旧网页快照继续按 Unix 时间显示。待验用例覆盖实时缓存恢复、Jet 小数秒，以及日号 45000 当天第 1 秒查看第 7 秒到期的好友时显示「00:00:05→饥饿」、到第 7 秒切换为阶段文字。[原版格式化](../_decomp/functions/0x6ccc0c.c) · [实时缓存用例](../web/backend/test/ranch-friend-observations.test.mjs) · [Jet 用例](../web/backend/test/desktop-animals-import.test.mjs) · [好友表用例](../web/frontend/test/ranch-gold-balance.mjs)

原版好友主表在 `0x75c19e` 先检查读取日期是否大于 Delphi 零；不大于零时写「=」。日期有效时，`0x75c1ce` 先比较当前时钟与选中动物的阶段日期，未来时点直接显示倒计时，到期后才按阶段编号取文字。活跃判断 `0x69f108` 分别检查独立活动日期与候选动物的阶段、购买日期。网页现保留旧库未知阶段的未来时点，活跃判断直接用动物记录。已加入阶段编号 255、购买日在未来 35 天，以及末行读取日期为 Delphi 零和零后 250 毫秒的用例，待统一运行。原版在 0x75c2e0 对未知阶段跳过文字赋值，0x75c372 读取局部字符串，0x75c4d5 跳回处理下一行。已知到期阶段会写这个字符串；倒计时、空地与「=」分支不写。饥饿后缀和特殊的「收获期」覆盖只改单元格。网页现按当前列表的行序、在分页前处理：前行若是「待产期」被覆盖为「收获期」，后面的未知阶段仍沿用「待产期」，再按自身标志添加饥饿后缀。计时回调 0x758390 入栈时清零局部字符串。在好友表之前，0x75b67a 取得普通动物表，0x75b6c8 取动物记录 +9 的下一阶段，每个可识别阶段在 0x75b6f2–0x75b745 写入同一字符串。网页现以普通动物表最后写入的下一阶段作为初值；空表从空字符串开始。普通动物表已排序时保留其行序所产生的初值，换账号或重建名册后重新取值。浏览器场景让搜索结果只剩一条未知阶段且饥饿的好友，预期显示前一张动物表留下的「成长期→饥饿」。这段交接已作静态核对，运行效果待统一验证。另修正牧场主表搜索及打开详情时读取完整 QQ 文本。新增浏览器用例待统一运行。[原版活跃判断](../_decomp/functions/0x69f108.c) · [迁移用例](../web/backend/test/desktop-animals-import.test.mjs)

本次沿牧场 UID 查找例程 `0x6a5a8c` 复核了重建 CODE 中的六个直接调用点。联动计时在 `0x6f32d3` 把查到的牧场对象存入农场好友的 `+0xe0`，在 `0x6f32ec` 查询牧场活跃状态。另一处 `0x6f3477` 设置的是牧场休眠标志 `+0xce`；其后的 `0x6f3537` 已重新从栈取农场对象，读取该对象的 `+0xa0` 数组长度。它不能作为牧场活动日期的写入证据。牧场日期首次非零的来源仍待查明。[牧场 UID 查找](../_decomp/functions/0x6a5a8c.c#L30) · [联动计时](../_decomp/functions/0x6f2e74.c#L354)

继续检查将日期拆成高、低双字写入的可能。对重建 CODE 线性解码，筛选同一基址寄存器在相距 24 字节内直接写 `+0xa0` 与 `+0xa4` 的指令，得到 18 组。`0x4eb40a` 的一组只写零；其余落在复选框与控件回调、数值对象或其他构造路径。牧场函数区 `0x69a000–0x6bafff` 在此扫描中只找到活跃判断读取两个位置。经偏移后的指针、复制整块记录或其他间接写入仍需追查，网页继续以已验证的动物候选时间计算活跃。[活跃字段读取](evidence/QQHelper_1547_Ranch_Friend_Activity_Clock.json) · [复选框字段](../_decomp/functions/0x4c93a4.c#L48) · [控件回调写入](../_decomp/functions/0x520d04.c#L34) · [另一对象构造](../_decomp/functions/0x61c904.c#L26)

联动唤醒先排除活跃的牧场好友，再在 `0x6f3323` 计算当前牧场时钟与末次读取日期的绝对整小时。达到两小时才在 `0x6f333e` 置位。网页此前按单向秒差判断，导入的旧库读取日期若在牧场时钟之后，会一直被当成尚未到期。现已按 Delphi 日期差计算，并保留末行动物读取时间的毫秒。已为过去和未来各加入相差 7199.75 秒与 7200.25 秒的用例，指令回放和工作器用例待统一运行。[绝对日期差](../_decomp/functions/0x4ad5c8.c) · [整小时转换](../_decomp/functions/0x4ad508.c) · [回放脚本](../tools/qqhelper-ranch-cache-clock-replay.py) · [牧场唤醒用例](../web/backend/test/ranch-friends.test.mjs)

**旧库只更新部分动物时的回访。** 原版逐行读取各自的 `UpdateTime`。此前网页重复导入同一好友时，会要求每一行都比旧快照里最新的一行更晚，导致一个未动的栏位阻止其他栏位更新。迁移现在对相同的有序 `sId` 列表逐行比较：至少一行较新、其余行相同才可更新，时间倒退或同时间内容冲突时保留原快照。栏位列表发生增减时仍沿用整份快照比较。用 Jet 模板副本构造两个栏位，经 CLI 首次导入后只推迟第一栏的到期时间，第二次导入后 SQLite 选中第二栏，回访时点为 18:01:30；第三次导入同一文件保留快照。此规则用于网页迁移时处理新旧数据冲突。[原版逐行日期](../_decomp/functions/0x69c280.c#L110) · [迁移实现](../web/backend/src/desktopAnimalsImport.ts) · [回归](../web/backend/test/desktop-animals-import.test.mjs)

**Jet 读取与重复导入。** 原版将动物的 `HarvestTime`、`UpdateTime` 写为日期，读回后按双精度日期保存。用原版 `BIN/DATABASE/2052` 模板副本写入 18:00:00.250 后，32 位 Access ODBC 驱动直接读取日期列返回 18:00:00.000，读取该列的 OLE 日期数值则仍含 250 毫秒。迁移现在从这两个数值还原毫秒。隔离 CLI 首次读取 18:00:00.250 的记录，再导入更新于 18:00:00.750 的同一栏，SQLite 的回访时刻从 18:00:22.750 更新到 18:00:26.500。第三次导入相同文件保留快照，三次导入各自前后的源文件 SHA-256 都一致。旧库快照之间比较毫秒；遇到网页实时快照时沿用整秒内优先保留实时记录的迁移规则。[原版写库](../_decomp/functions/0x69d168.c#L102) · [原版读库](../_decomp/functions/0x69c280.c#L104) · [Jet 读取](../web/backend/src/desktopDatabase.ts) · [重复导入回归](../web/backend/test/desktop-animals-import.test.mjs)

**旧缓存与实时首页的回访栏位。** 原版 `0x69c152–0x69c19f` 将组内后续动物与首只的 Delphi 日期传给 `SecondsBetween`，整秒差小于 15 时继续选下一栏。钟面相差 15 秒的两个时点可以得到 14 或 15，原先直接比较 Unix 秒会在边界提前停止。原版指令回放中，北京时间 2026-12-08 18:00:00.000 和 18:00:15.000 选中第二栏；两端同时推迟 250 毫秒则选中第一栏。网页迁移回归将两行倒序输入，核对了 SQLite 中保存的栏位和回访时刻。实时首页从同一读取时钟加上各自动物的剩余秒数，也已按原版 `IncSecond` 构造的两组边界作了核对。这些样本验证时间换算和栏位选择，用户历史库的整库验收仍待现场样本。[原版选择](../_decomp/functions/0x69be68.c#L186) · [原版指令回放](../tools/qqhelper-ranch-cache-clock-replay.py) · [迁移回归](../web/backend/test/desktop-animals-import.test.mjs) · [实时首页回归](../web/backend/test/ranch-friends.test.mjs)

**实时好友快照的毫秒。** 原版在 `0x69dc5c` 和 `0x69de26` 取当前牧场时钟计算分阶段到期，在 `0x69df32` 另取时钟写动物的读取日期。网页按每份好友快照取一次带毫秒的牧场时间，并用它保存及判断到期。赶产后的预测也保留毫秒，服务器回包中的剩余时间继续按整数读取。待验场景在第 0.250 秒收到剩余 1 秒的候选，重建执行器后第 1.125 秒不发请求，第 1.250 秒派发并消费 SQLite 候选。另有预测时间经缓存序列化再读回的用例。[REA 机器码](evidence/QQHelper_1547_Ranch_Friend_Animal_Clock.json) · [原版动物读取](../_decomp/functions/0x69d728.c#L321) · [牧场时钟](../_decomp/functions/0x6e7914.c) · [候选回归](../web/backend/test/ranch-friend-observations.test.mjs)

原版 `0x69f108` 接受阶段时点尚未过去的候选；阶段已过时，购买时刻和牧场当前时间的**绝对整日差**须小于 31 天。网页此前只保存最晚有效时刻，若缓存的购买时间在未来 32 天，会把中间一整天误算为活跃。现在迟到回访、休眠唤醒判断和活跃好友计数都考虑这个间隔；没有可恢复阶段的旧摘要继续沿用其已知截止时点。将另一个尚待追踪的好友活动字段 +0xa0 设为零，在原版指令上验证了阶段等号、阶段后 1 秒及购买前后两个 31 日边界，共 6 种时点。[原版判断](../_decomp/functions/0x69f108.c) · [网页计时与回归](../web/backend/test/ranch-friends.test.mjs)

**31 天与迟到回访的毫秒边界。** 有原始候选的实时和 Animals 快照现直接使用所选动物的阶段及购买日期判断活跃。阶段判断比较存下的 Delphi 日期，日期相等时仍有效。活跃和休眠均按原版用换算后的 Delphi 日期求绝对整日差。实时购买秒经 UTC 日期加八小时后保存为双精度值，Animals 的购买日直接来自库内日号。以实时购买秒 1797321600、当前秒 1800000000 为例，Unix 秒相差 31 天，换算后的日期差略小于 31 天，下一毫秒才达到门槛。两组时点均向后移一秒时，换算后的日期差恰满 31 天。迟到回访用所选动物的读取时点计算绝对整分钟差。旧快照保存的整秒截止值不会提前拦下末秒内的派发，已原子消费的候选仍用空标记识别。待验用例覆盖双精度阶段日期的等号、上述两个购买边界和未来购买日期越过门槛后的首个毫秒。只有摘要的旧记录继续用保存的时点判断。[REA 机器码](evidence/QQHelper_1547_Ranch_Friend_Activity_Clock.json) · [原版活动判断](../_decomp/functions/0x69f108.c) · [阶段时点计算](../_decomp/functions/0x4ad774.c) · [购买日期换算](../_decomp/functions/0x6cdb5c.c) · [原版分钟差](../_decomp/functions/0x4ad538.c) · [网页回归](../web/backend/test/ranch-friends.test.mjs)

**所选动物的读取日期。** 原版在 `0x69edda–0x69ede6` 检查所选动物 `+0x40` 的读取日期，只有大于 Delphi 零时才继续检查迟到回访。网页现在在生成及恢复回访候选时执行该检查。三组待验迁移样例让所选动物的读取时间分别落在 Delphi 零前 250 毫秒、恰好为零、零后 250 毫秒，末行动物都带有正常读取时间。前两组仍可依据阶段日期计入活跃好友，迟到回访均跳过，包含旧库已经保存回访候选的情况。两个工作器同时恢复同一候选的用例也改用该好友 UID 对应的 20 小时 31 分钟间隔，预期经过 Delphi 的整分钟换算后，只在达到门槛时认领一次。[REA 机器码](evidence/QQHelper_1547_Ranch_Friend_Revisit.json) · [网页迁移回归](../web/backend/test/desktop-animals-import.test.mjs) · [并发认领回归](../web/backend/test/ranch-friend-observations.test.mjs)

好友首页完全缺少 serverTime 时，原版指令回放在 0x69c997 退出更新分支，日期、草量和经验均保留旧值，也没有提交动物缓存任务。网页此前虽在详情界面报告读取失败，后台仍用回包里的空动物数组覆盖 SQLite 中已有的候选和补草量。现在好友首页的 CGI 入口先核对时钟，缺失或为零时保留失败回包供错误处理。隔离回归在已有两只有效动物的账号上返回缺时钟的空栏，确认整条持久记录保持不变。[原版指令回放](../tools/qqhelper-ranch-friend-enter-activity-replay.py) · [好友详情与持久记录回归](../web/backend/test/ranch-friends.test.mjs)

时钟有效时，原版处理明确的空 animal 数组会清除上一份动物行和候选指针，并排入一次缓存更新。完全缺少 animal 时，回放在 0x69d768 捕获到空接口，此时旧行和候选仍在，也尚未排入缓存更新；该回放止于解引用之前，未执行 Windows 异常处理。网页用同一好友的三份连续首页验证：先写入非空库存，缺动物字段的回包保留 SQLite 中的动物快照和候选，再收到空数组才清除候选。[原版动物装载](../_decomp/functions/0x69d728.c#L105) · [连续回包回放](../tools/qqhelper-ranch-friend-enter-activity-replay.py) · [网页持久记录回归](../web/backend/test/ranch-friends.test.mjs)

**部分首页与旧动物的计时。** `0x69c9b6` 写入好友读首页时刻，然后 `0x69ca6d` 才进入动物装载器。在动物装载器的空接口处，旧动物仍带原来的 `+0x20` 阶段日期和 `+0x40` 读取日期。网页先前保留了旧动物行，却用本次首页时刻重算其中的相对阶段秒数。现在 SQLite 记录两份时间的差异，好友最新的读取时刻可由只带有效时钟的首页更新，保留动物的阶段、迟到回访及缓存赶产继续使用原来的读取时刻。候选认领也检查该时间。待验用例覆盖连续两份部分首页、SQLite 关闭重开、原定时点派发，以及有效空数组清除旧候选。升级前已被部分首页覆盖的动物读取时刻无法从旧行单独恢复，后续完整首页会重新取得时间。[REA 机器码](evidence/QQHelper_1547_Ranch_Friend_Partial_Enter_Clock.json) · [原版动物装载](../_decomp/functions/0x69d728.c#L321) · [后端回归](../web/backend/test/ranch-friend-observations.test.mjs)

**部分首页的补草量。** 好友首页在 `0x69ca03–0x69ca1a` 先保存草量并写入 `<=5` 标志，再进入动物装载器。定时补草在 `0x69eb79–0x69eb92` 和 `0x69ef15–0x69ef2e` 取当前草量标志与所选动物的饥饿标志。所选动物的当前和下一阶段均为终态时跳过，每只饥饿动物计四棵。网页现在用本次有效首页的草量刷新补草候选，同时保留原来的选中栏、阶段时间和回访。实时快照和 Animals 导入记录均使用保留的动物行计算数量。待验用例覆盖草量 5、6、缺键时的 0、两只饥饿动物提交八棵、无饥饿动物时的五棵，以及终态栏位跳过。[首页草量写入](evidence/QQHelper_1547_Ranch_Friend_Partial_Enter_Clock.json) · [REA 补草计时器](evidence/QQHelper_1547_Ranch_Friend_Grass_Timer.json) · [定时补草行为](QQHelper_1547_Function_Parity.md#desktop-ranch-cached-feed) · [工作器回归](../web/backend/test/ranch-friends.test.mjs) · [Animals 迁移回归](../web/backend/test/desktop-animals-import.test.mjs)

**部分首页后的副产品收取与赶产。** 在 `0x5e6d10`，JSON 值类型为数组才返回数组指针。字段缺失时动物装载器在 `0x69d768` 遇到空接口，字段存在但类型为非数组时则在 `0x69d770` 遇到空数组指针，两处都在清空旧行之前。装载器的异常处理入口 `0x69df91` 完成局部清理后，好友首页继续处理本次 `stealflag`、守卫及虚方法。收取先比较本次物种标记和旧动物的剩余产量，赶产再扫描第一只当前阶段为 3 且未饥饿的动物。网页自动访问已接入这条路径。Animals 缓存提供赶产用的阶段和饥饿值，库内没有收取所需的剩余产量。手动补草前会先恢复好友快照，迟到的赶产回执会保留后来取得的完整首页。待验用例覆盖非数组回包、旧动物先收取再赶产、明确空数组、旧库栏位和在途赶产期间的新首页。原版待验脚本以异常处理完成后的 `0x69df9b` 为起点复跑后续动作。Windows 完整异常派发仍待现场核实。[REA 好友动作机器码](evidence/QQHelper_1547_Ranch_Friend_Enter_Actions.json) · [原版动物装载](../_decomp/functions/0x69d728.c#L93) · [收取标记](../_decomp/functions/0x69e72c.c#L74) · [指令回放](../tools/qqhelper-ranch-friend-enter-activity-replay.py) · [网页回归](../web/backend/test/ranch-friends.test.mjs)

原版好友首页在 0x69c8f5 读取错误字段，匹配限流或繁忙时累加好友对象 +0xa8，其余可解析的根值经 0x69c97a 清零。原始指令回放验证了数字 0、null、空数组和普通对象均能清除计数，残缺正文「{」没有解析出接口。网页此前只在对象回包后更新计数。隔离回归在连续三次限流后插入不同回包，再读取好友：可解析标量和空数组打断连续计数，残缺正文与 HTTP 503 则保留计数。[原版分支回放](../tools/qqhelper-ranch-friend-enter-activity-replay.py) · [工作器回归](../web/backend/test/ranch-friends.test.mjs)

网页的逐好友暂停按回包当天登记。隔离回归在北京时间 23:59:59 发出第四次读取，次日 00:00:01 收到繁忙回包。此前下一次访问会先执行跨日恢复，清掉刚设置的暂停。现在处理回包时先完成日期切换，当日只发出原来的四次请求，到再下一天才恢复。原版计时线程在该午夜交错下的顺序仍待实测。[跨日回包回归](../web/backend/test/ranch-friends.test.mjs)

**好友首页的业务码与解析结果。** 原版更新繁忙计数后，`0x69c980–0x69c9a9` 只检查 `serverTime.time` 的完整整数是否非零，再更新经验、草量和动物。网页好友详情与自动访问现在共用这一判断。HTTP 失败、授权过期、非好友、封禁和冷却继续由各自分支处理。发送器按 `0x69a8c0` 对无法解码的正文、精确文本 `timeOut` 或完整整数 `ecode=-10000` 重试；成功解码的标量可以更新繁忙计数，JSONP 包裹的 null 也记为已解码。重试耗尽仍取得带有效时钟的正文时，好友首页继续处理最后一份。待验场景覆盖根 `errorCode=-10000` 及小写 `timeout` 不触发重试、十六进制文本 `ecode` 和 `timeOut` 触发重试，以及普通负码回包更新等级、显示动物或派发赶产。[REA 好友首页入口](evidence/QQHelper_1547_Ranch_Friend_Enter_Admission.json) · [原版发送重试](../_decomp/functions/0x69a0c4.c#L492) · [网页回归](../web/backend/test/ranch-friends.test.mjs)

原版在 0x69ac18 读取 direction，找到「好友列表」后才调用整数访问器读取 code，并在 0x69ac4c 至 0x69ac54 检查高低两部分是否都为零。网页现在也能识别缺失业务码的好友列表异常。隔离工作器收到该提示后发完当批清理、保留已读记录、暂停后续读取该好友，跨日恢复。另验低 32 位为零但高位非零的业务码不会触发暂停。[判断与跨日回归](../web/backend/test/ranch-friends.test.mjs)

小手状态的 b、p、t 以有符号 64 位时间和最后读首页的时间比较。赶产日期 g 在 0x6a438b 读为整数，在 0x6a43ab 转为日期数与牧场时钟比较。网页现在能识别十六进制文本，收到超出界面可显示日期范围的值时，也保留其过去或未来的判断。隔离 CGI 返回最大有符号 64 位的 p 和 g：已读好友仅开启赶产时跳过，开启打蚊子时回访，未读好友因未来的 g 进入首次回访。[工作器实现](../web/backend/src/workers/modules/ranchFriends.ts) · [原始响应回归](../web/backend/test/ranch-friends.test.mjs)

手动小手检查首次补读牧场名册时，网页现在沿用常规名册加载入口更新当前授权的内存名单和显示顺序。隔离回归在停工时完成一次手动检查，启动工作后再次检查，两次检查各取一份小手状态，共用一次名册读取。首次没有派发好友访问，第二次按当次回包访问两位好友。[原版名单写入](../_decomp/functions/0x6a3d2c.c#L113) · [手动检查与恢复回归](../web/backend/test/scheduler-domain-rest.test.mjs)

网页手动小手检查另验了两个切号时点。旧账号的名册请求仍在途时切号，新账号只向自己的好友 202 查询小手；旧账号已发出好友 101 的状态请求时切号，新账号仍可在旧请求返回前完成对 202 的检查。两种情况下迟到的旧检查均返回失败，新账号的名单只保留 202。此项为合成会话回归，原版同进程切号仍待现场验收。[两种在途回包回归](../web/backend/test/scheduler-domain-rest.test.mjs)

网页刷新授权时也会释放旧账号占用的好友访问队列。隔离工作器挂起旧账号的好友首页请求，并在它后面排入小手访问；切号后，新账号立即发出自己的首页请求。旧回包返回时，新账号的第二笔访问仍等第一笔完成，旧小手没有发出访问。此项验证工作器的账号隔离。[在途好友访问与排队小手回归](../web/backend/test/ranch-friends.test.mjs)

名单刷新以整数 UID 排除自己和已存在的记录。原版构造回放将「+$20000000000001」写为 9007199254740993，将 QQ「004660」写为 4660。网页现统一正编号的写法后再比较。隔离 CGI 用十六进制文本表示自己、以 JSON 长整数和前导零文本分别表示同一好友，最终只保留首条好友的昵称及完整 16 位 QQ。工作器另验了刷新时沿用已有好友等级与昵称。[原版去重](../_decomp/functions/0x6a3d2c.c#L98) · [构造回放](../tools/qqhelper-ranch-friend-enter-activity-replay.py) · [名册回归](../web/backend/test/ranch-friends.test.mjs)

好友名单新建记录时，回放实际分配构造函数并预填非零内存。读取名单中的经验 600、金币 123 后，最后读首页日期和独立活动日期均为零，空候选判为不活跃。对同一对象预置两个不同日期，再调用名单资料更新函数，金币从 17 恢复为 123，两个日期逐字节保留。由此确认新建时的初值，并排除了这条资料更新路径给独立活动日期赋新值。[名单新建调用](../_decomp/functions/0x6a3d2c.c#L113) · [好友构造](../_decomp/functions/0x69b1e4.c) · [资料更新](../_decomp/functions/0x69e504.c) · [指令回放](../tools/qqhelper-ranch-friend-enter-activity-replay.py)

另以空候选直接运行原版活动判断。分别将最后读首页日期设为当天和较早日期，两组中独立活动日期距今过去或未来 30.75 天均为活跃，恰满 31 天均失效，当天为活跃。10 组回放确认最后读首页日期不能代替该字段。字段写入来源仍待核对。[好友活动回放](../tools/qqhelper-ranch-friend-enter-activity-replay.py) · [活动字段调用点](QQHelper_1547_Function_Parity.md#desktop-ranch-activity-time)

重建镜像的五个节中，`TMCUser` 类指针位置 `0x699f08` 只有两处四字节引用。`0x6a3ee2` 加载类指针，并在 `0x6a3ee6` 调用好友构造函数。`0x69a040` 是自家牧场类 `TMyMCU` 的父类元数据。`0x69b1e4` 的直接调用扫描只命中该好友名单入口。这个结果确认了可见的新建入口，也保留了其他路径经对象别名修改活动日期的可能。[好友名单入口](../_decomp/functions/0x6a3d2c.c#L113) · [好友构造函数](../_decomp/functions/0x69b1e4.c)

`TMCUser` 的实例虚方法表在 `0x699f54`，两项牧场方法分别进入好友首页与首页后的动作处理。`0x699f5c` 的初始化描述登记六个受管理字段，偏移为 `+0x10`、`+0x18`、`+0x68`、`+0x6c`、`+0x7c` 和 `+0x88`。复查好友实例方法范围、名单装载及农场联动中相邻偏移的取址指令，`0x69e27b` 取得的 `+0x8c` 用于保存守卫名称。活动判断的三个直接调用分别用于过期栏回访、活跃人数计数和农场联动唤醒。此轮静态核对缩小了已知入口，`+0xa0` 的非零赋值仍待实际对象记录或可追踪的写入指令确认。[REA 类型与初始化描述](evidence/QQHelper_1547_Ranch_Friend_User_Fields.json) · [守卫名称写入](../_decomp/functions/0x69e218.c) · [活动判断](../_decomp/functions/0x69f108.c)

好友、自家首页均经 `0x69d7f0` 读购买时间，非零才追加动物记录。网页原先将好友回包中缺少购买时间的行保留给赶产和偷取判断，缺字段和数字零走了不同分支。现按同一规则建立好友观察缓存；隔离回放中，有产量、可赶产、却没有购买时间的行只产生首次好友读取。[原版动物读取](../_decomp/functions/0x69d728.c#L121) · [好友回归](../web/backend/test/ranch-friends.test.mjs)

罐头例程在 `0x6a8687` 设置本次操作需要回读，`0x6a8698–0x6a86d4` 对成功栏位扣减库存并置位。`0x6a8749–0x6a874d` 对 `-50013` 仅置位并清除本次回读标志。维护计时器在 `0x769eff` 继续遍历。网页回归使用带业务错误码的失败响应，确认 `-50013` 与普通明确拒绝后均可给下一栏使用原库存；最终回执不可读时结束写入并先读回。普通明确拒绝仍要求该批回读背包及牧场。[原版巡检记录](evidence/QQHelper_1547_Ranch_Can_Clock.json) · [罐头实现](../web/backend/src/workers/modules/ranchCanClock.ts)

## 牧场装饰的有效期与购买回读

**成交计数。** 原版 `0x6a9e1f–0x6a9e3e` 读取 `ecode` 的文本并与单字符「0」比较。以该字段地址回放原版 JSON 访问器，数值 0.5 返回「0」，-0.5 返回「-0」，1e-6 返回「1E-6」，字符串「00」保持两位。网页现在按同一比较确认牧场装饰。双件订单回归中，0.5 确认两件，而「00」、-0.5 和 1e-6 均逐件记拒绝。网页对超时、HTTP 503 或缺少状态的回包结束当批，避免把传输失败累计成资金恢复所用的拒绝次数。[成交分支回归](../web/backend/test/ranch-shop.test.mjs)

**名称缺失的目录行。** 原版在 `0x6aa119–0x6aa120` 用 JSON 文本访问器读取 `itemName`。装饰表检查价格后建行，再从该行 +8 读取名称。原版解析器回放中，缺失和 null 得到空串，「  shop  」保留两端空格，数字 0.000001 得到「1E-6」。网页此前直接跳过名称缺失或为数字的商品。现在这些行仍显示原名称文本；同编号首行没有名称时，有效期仍归首行，购买次行的日志显示「购买装饰 []」。Chrome 回归核对了空名称单元格和对应行的勾选控件。[原版填表](../_decomp/functions/0x695540.c#L77) · [商店回归](../web/backend/test/ranch-shop.test.mjs) · [窗口回归](../web/frontend/test/ranch-shop-hourly.mjs)

**性价比列。** 原版在 `0x69569a–0x6956bf` 用两个有符号整数算出扩展精度的价格／经验，再按 `0.0000` 格式显示。网页此前先把商写成双精度数再调用 `toFixed(4)`，价格 10001、经验 20000 会显示 0.5000，原版得到 0.5001。现在直接用整数余数判定第四位舍入；排序和显示共用同一段文本。Chrome 回归也核对了 -3／20000 显示 -0.0002、1／-30000 显示 0.0000。零经验用例在 Unicorn 回放中继续执行并生成 INF 或 -INF，但原版默认 x87 控制字 0x1332 未屏蔽除零异常。模拟器返回的字符串不足以确定 Windows 窗口实际完成填表，网页暂留空，该项仍待实机观察。[原版填表](../_decomp/functions/0x695540.c) · [浏览器性价比列](../web/frontend/test/ranch-shop-hourly.mjs)

**逐笔购买日志。** 原版 `0x6a9e42–0x6a9e74` 先按商品编号查目录，用首个同编号物品的名称写入回执的 `Name`，再调用动作 78 的回执处理。因此即使下单选了第二行，或第一行为零价隐藏行，日志仍显示第一行名称。处理器比较完整整数 `code`，等于 1 才报告「购买装饰 [名称] 经验+… 金币…」。经验与金币按各自字段的有符号低 32 位显示，经验计入今日收获经验，日志中的金币不计作收入。购买笔数另按 `ecode` 确认。隔离回归核对了普通拒绝与详情日志同时出现、低位等于 1 但完整 code 不等于 1、以及超时后不记账。[原版处理器](../_decomp/functions/0x6e2554.c#L1219) · [商店回归](../web/backend/test/ranch-shop.test.mjs) · [今日统计回归](../web/backend/test/ranch-daily.test.mjs)

**同编号行。** 已购回包在 `0x6aa41b` 调用 `0x6a9f50`，从第零行起逐项比较编号，首次命中即返回。因此同编号行中只有目录首行取得有效期；即使首行是零价、未显示，也不会把它的有效期转交给后续行。网页现在保存每项在同编号记录中的顺序，排序后仍能独立勾选。下单时重新读取目录、匹配行序并复核总价；旧式仅含编号的订单若匹配多行，会要求重新确认。后端回归覆盖隐藏首行、多个同号选项、已生效行和报价上限。Chrome 回归验证仅选第二行并排序后，提交的仍是第二行的 20 金币报价。[原版逐行填表](../_decomp/functions/0x695540.c#L77) · [购买回归](../web/backend/test/ranch-shop.test.mjs) · [浏览器回归](../web/frontend/test/ranch-shop-hourly.mjs)

**目录字段与已购匹配。** 原版 `0x6aa0bd`、`0x6aa19e` 和 `0x6aa1d1` 分别写入经验、价格和编号的低 32 位，已购列表在 `0x6aa416–0x6aa41b` 用相同宽度的编号查找装饰。网页两份回包均保留长整数原文，再按有符号低位换算。原版比价指令回放得到 101 金币 / 2 经验为 50.5，7 金币 / -1 经验为 -7。工作器经模拟 CGI 收到长整数编号后正确认出已生效的第一件，选择两件时只给第二件发送购买请求。网页现按原版逐行显示非零价格，同编号各行分别保留。负价行可见；网页的购买入口仍要求正价。[原版装饰表](../_decomp/functions/0x695540.c#L77) · [商店回归](../web/backend/test/ranch-shop.test.mjs)

原版在 `0x6aa441–0x6aa44e` 读取 `itemValidTime`，将整数的低 32 位写入装饰记录 +0x18。商店把这个字段当作有符号秒数：须为正，且严格晚于当前牧场时钟，才显示有效期。网页此前按无符号范围判断，会把 2147483648 当作未来日期。模拟回包验证了等于当前秒时已过期、2147483647 与 2147483648 分别生效和失效，以及未加引号的长整数仍按低位保留 1 秒有效期。无法读取的字段继续标记为未知。[原版显示分支](../_decomp/functions/0x695540.c#L93) · [有效期回归](../web/backend/test/ranch-shop.test.mjs)

网页下单前分别读取装饰价格和已购装饰。现在每笔回包都复核发起请求的授权；旧目录返回时停止后续读取，旧有效期返回时结束旧订单。隔离工作器分别挂起两种请求，在同账号重新授权并发起新订单后送达旧授权过期回包。两次均只有新订单发出购买请求，在它完成前重复下单仍受限。此项验证网页请求交错，真实服务端扣费与到账仍待现场回读。[装饰商店工作器](../web/backend/src/workers/scheduler.ts) · [授权交错回归](../web/backend/test/ranch-shop.test.mjs)

## 幼崽购买失败后的余额与恢复

**黄钻日礼与牧场 VIP 日礼。** 登录入口在 `0x767319`、凌晨入口在 `0x6b9d0c` 检查农牧共用黄钻标记。置位时调用黄钻领奖，返回后才分别在 `0x767331`、`0x6b9d1a` 检查当前牧场对象的 VIP 等级与到期时间。网页原先两步都使用任务开始时的牧场首页。现在按各自检查时刻取值：正常农场首页可以开启或清除黄钻领取资格；黄钻请求在途时到达的新牧场首页可以改变接下来的 VIP 请求。原版登录和凌晨两个入口的八种开关组合均已回放，网页回归另覆盖请求期间 VIP 从有效变无效及从无效变有效。[原版 VIP 判定](../_decomp/functions/0x6b3fb0.c) · [派发顺序回放](../tools/qqhelper-ranch-daily-tail-replay.py) · [日礼回归](../web/backend/test/ranch-daily.test.mjs)

**黄钻商品资格。** 自家农场在 `0x6fd1d1–0x6fd1ef`、自家牧场在 `0x6a5385–0x6a53a3` 读取各自的 `user.yellowstatus`，按完整整数是否非零写入同一字节 `0x78db88`。窝商店、棚商店和购崽入口均读取该字节，因此最近一次有效首页决定黄钻资格。网页此前优先沿用牧场首页，只有字段缺失才尝试农场值。现让牧场商店、自动补栏和训练留位选种读取共用资格。原版指令交错写入四次，验证仅高 32 位非零也会置位。网页回归覆盖农场开启后牧场清除、牧场开启后农场清除，以及零经验农场首页和其他 UID 不改资格。补栏另以与当前资格相反的旧牧场首页，分别验证普通幼崽和黄钻幼崽的实际选购编号。[原版商店筛选](../_decomp/functions/0x694a5c.c#L79) · [原版购崽门槛](../_decomp/functions/0x6a0e04.c#L77) · [原版交错回放](../tools/qqhelper-ranch-cub-recovery-replay.py) · [商店回归](../web/backend/test/ranch-atlas.test.mjs) · [补栏回归](../web/backend/test/ranch-harvest.test.mjs)

**自家等级与商店门槛。** 原版 `0x6a5330–0x6a5343` 读取 `user.exp` 写入八字节经验字段，随即在 `0x6a5380` 调用与好友名册相同的等级函数。该函数只用有符号低 32 位计算等级和级内进度。网页现在让首页、商店和好友名册复用同一算法。模拟首页报出未加引号的 9007199254741191 时，级内经验为 199，一级幼崽隐藏；随后返回 199.5，经原版整数访问器舍入为 200，等级升到一、进度归零，商品出现。两份首页均另带 `level=99`。再次核对原版指令后，已移除仅用 user.level 决定等级的网页逻辑。现对已取得的 user 对象按原版整数访问器读取 exp；缺少该字段时经验和等级回到零。已将「上一份经验够二级，下一份仅有 level=99」加入首页和商店用例，待统一验证。[等级计算回放](../tools/qqhelper-ranch-cache-clock-replay.py) · [首页至商店回归](../web/backend/test/ranch-atlas.test.mjs)

原版购崽回执用整数访问器读取 `num`，只在其有符号低 32 位大于零时写成交日志。以原版 x86 解析器回放，未加引号的 9007199254740993 读为 1，字符串「+$100000002」与数值 2.5 均读为 2，4294967295 读为 -1。网页商店和自动补栏现按同一规则换算数量，并保留网页的成交确认条件：缺失、不可读或超出本笔请求量的数量均不计入成交。整单改购一只后只能确认至多一只。[原版成交日志](../_decomp/functions/0x6e2554.c#L252) · [商店回归](../web/backend/test/ranch-shop.test.mjs) · [补栏回归](../web/backend/test/ranch-harvest.test.mjs)

原版目录把 `price` 和 `goldprice` 的低 32 位分别存入物种记录 +0x14、+0x18。网页商店和补栏共用同一报价表，金币报价也与训练使用同一读法。隔离回归中，金币报价「9007199254741192」显示为 200，金钻报价「+$10000000a」显示为 10。网页对缺失或不可读的金币单价、换算后为负的价格保留不下单的限制，避免把异常报价当作免费商品。[原版价格装载](../_decomp/functions/0x69804c.c#L383) · [商店报价回归](../web/backend/test/ranch-shop.test.mjs)

训练中整批购崽被拒并改购一只后，原版在单只回执返回时才从物种记录的 +0x14 取金币单价。目录装载时该字段保存 `price` 的低 32 位。网页手动和自动训练现在也在这一步读取当前报价。隔离测试以余额 199、初始羊价 199 开始，单只回执在途时目录更新为 9007199254741192，低 32 位为 200。回执返回后先触发金币不足恢复，再处理回包中的等级提示。[原版单只回执判断](../_decomp/functions/0x6a0e04.c#L119) · [目录价格写入](../_decomp/functions/0x69804c.c#L390) · [训练改单回归](../web/backend/test/ranch-training-menu.test.mjs)

手动商店、窝棚补栏和捐赠训练共用原版购崽例程。首笔 `errorCode` 非负走普通回执。明确负码且原数量大于 1 时，改为购入一只。任一笔收到 `-11015` 都先补收副产品并退出。改购一只返回后，在处理这一笔回执之前，`0x6a100e–0x6a1075` 对 `cType=1` 比较共享金币和目录 `price`，对 `cType=2` 比较牧场金钻和 `goldprice`。余额严格小于**一只**的价格才调用恢复例程，等于单价可通过。原订单本来就只买一只时跳过余额比较。[购崽分支](../_decomp/functions/0x6a0e04.c#L118) · [目录币种与价格](../_decomp/functions/0x69804c.c#L384) · [REA 字节记录](evidence/QQHelper_1547_Ranch_Cub_Recovery.json)

进入拒绝分支后，`0x6a1088–0x6a10bf` 搜索最后一笔原始回包的“金币”“等级”“不足”，任一命中就调用同一恢复例程。所以一次改购可以先因余额调用一次，再因文字调用一次。实际出售排队或暂停由当时的牧场状态决定。48 组 x86 回放覆盖两种币种、其他 cType、严格小于和相等、超过 32 位的余额、原始文字、单笔和改购。回放替换回执处理及恢复函数，直接记录原版调用顺序。[原版指令回放](../tools/qqhelper-ranch-cub-recovery-replay.py)

原版 `0x6a0f0b–0x6a0f1b` 根据完整 `errorCode` 的符号分流，`0x6a0f2e–0x6a0f38` 比较 `-11015` 时同时核对高、低 32 位。网页购崽现在在 JSON 解码时保存超出安全整数范围的业务码，成交、改单与补收副产品均按同一有符号 64 位读法判定。待验用例用原始 HTTP 正文覆盖最大正数确认、最小负数改购一只，以及十六进制 `-11015` 补收。[REA 购崽指令](evidence/QQHelper_1547_Ranch_Cub_Recovery.json) · [实际 CGI 路径用例](../web/backend/test/ranch-harvest.test.mjs)

**购崽重试、业务改单与放养。** 原版购崽先在 `0x6a0ee3` 进入共用发送器，`0x6a0f99` 按单只量提交时再走同一发送器。放养在 `0x6a6d90` 进入同一路径。正文不可解析、精确 `timeOut` 或全宽 `ecode=-10000` 时，发送器最多重发同一表单三次，每次间隔一秒；HTTP 非 200 的正文不会进入业务处理。购崽发送器交回最终正文后，购买例程才读 `errorCode`。即使 `errorCode=-10000`，它仍属于负业务码，原数量大于一时改为一只。只有 `ecode=-10000` 且没有负 `errorCode` 的终态不会改购。网页现在按这两个阶段执行。放养的副产品待收判断改为比较完整 `ecode=-11015`，只在发送器交回该回包后补收。待验用例覆盖相同数量重试、重试上限后回读、原数量拒绝后改单、HTTP 部分响应，以及放养最后一次回包触发补收。实际扣减仍待实号记录。[REA 放养发送](evidence/QQHelper_1547_Ranch_Raise_Send.json) · [共用重试](evidence/QQHelper_1547_Ranch_AutoSale_Retry.json) · [购崽业务分支](../_decomp/functions/0x6a0e04.c) · [购崽和放养用例](../web/backend/test/ranch-harvest.test.mjs)

网页手动商店、普通及金钻补栏、训练备栏、捐赠训练复用购崽例程。没有可信余额或训练用幼崽的目录单价时，跳过相应的金额比较；授权或工作许可失效时终止重试。正常回包的恢复条件已经过离线验证。购崽现在读取已观察到的自家牧场及农场首页金币，普通牧场图鉴奖励另计。跨域事件及真实扣费的核对范围见下节。[共用购买实现](../web/backend/src/workers/modules/ranchShop.ts) · [商店回归](../web/backend/test/ranch-shop.test.mjs) · [自动补栏回归](../web/backend/test/ranch-harvest.test.mjs) · [训练回归](../web/backend/test/ranch-training-menu.test.mjs)

## 购崽共用金币与牧场对象余额

重建 PE 的 DATA 表项 `0x786598` 指向八字节余额 `0x78dc88`。自家牧场首页在 `0x6a5356–0x6a536c` 将金币写入本对象 +0x30/+0x34，再复制到共用余额。自家农场首页在 `0x6fd30d–0x6fd323` 同样写入农场对象后复制。购崽 `0x6a1022–0x6a102c` 直接读取共用余额。普通牧场图鉴领奖 `0x6ac8ae–0x6ac8b4` 只给牧场对象加金币，两个位置可以不同。农场 307–309 活动包确认首项数量为 1000 时，`0x70a4d0–0x70a4db` 则直接向共用余额加 1000。[原版牧场领奖](../_decomp/functions/0x6ac644.c#L143) · [原版活动包奖励](../_decomp/functions/0x70a300.c#L119)

两处首页都通过 JSON 整数访问器取得金币，分别在 `0x6a5350` 和 `0x6fd307` 调用。网页购崽余额现沿用同一转换规则。待验用例让有效牧场首页中的 `+$20000000000001` 以 `9007199254740993` 入账，并让随后的有效农场首页金额 `198.5` 按取偶规则成为购崽余额 `198`。不可读金额继续沿用最近一笔可信余额。[原版金币写入回放](../tools/qqhelper-ranch-cub-recovery-replay.py#L78) · [余额用例](../web/backend/test/ranch-atlas.test.mjs)

原版六步指令回放依次写入牧场 2000、牧场图鉴奖励 700、农场首页 4294967295、农场图鉴奖励 700、活动包奖励 1000、牧场首页零余额。农场图鉴领奖在 `0x7085bd` 只给农场对象加 700，共用余额仍为 4294967295。活动包后，共用余额变为 4294968295，农场对象仍为 4294967995。网页农场的钱包显示会累加这两种奖励，单看其余额变化无法区分来源。网页商店、补栏及训练在单只回执到达时读取采购余额，明确的零参与比较，缺少可信金额时跳过比较。当前牧场端在读取时核对最新可见农场快照，旧授权及非本账号快照隔离。已有可信采购余额时，现将同一授权期间确认的活动包金币增量计入采购余额。隔离登录回归以 350 金币起步，先领 1000 金币再领 25 经验，采购余额为 1350；另一组在 1000 金币回执到达前收到余额 1450 的新首页，采购继续使用 1450，避免重复累加。采购余额在工作器内部按有符号 64 位保留。有效牧场首页中的原始金额 9007199254740995 可直接用于购崽比较；农场快照金额 9007199254740993 加活动包 1000 后为 9007199254741993。最大有符号值加同一笔奖励后回绕为 -9223372036854774809。缺少可信基数时仍保留未知余额。[活动包与牧场采购回归](../web/backend/test/desktop-login-rewards.test.mjs) [农场图鉴写入](../_decomp/functions/0x708348.c#L147) · [原版回放](../tools/qqhelper-ranch-cub-recovery-replay.py) · [网页钱包回归](../web/backend/test/ranch-atlas.test.mjs) · [补栏回执时点](../web/backend/test/ranch-harvest.test.mjs)

普通牧场系列奖励回执在 `0x6ac836–0x6ac8b4` 按正数 `num` 记入牧场对象，此段未检查一般业务负码。网页以前用 CGI 的通用成功标志过滤，会漏计带一般业务负码但明确返回数量的回执。隔离登录回放按目录顺序收到三种响应：一般业务负码且数量 700、超时且数量 800、HTTP 503 且数量 900。网页牧场余额从 2000 到 2700，购崽余额保持 2000。超时和传输错误沿用网页的未确认处理。该验证限于客户端记账。[原版系列奖励](../_decomp/functions/0x6ac644.c#L127) · [隔离登录回归](../web/backend/test/ranch-atlas.test.mjs)

已点亮系列的「已领」位由名单置位。连续四轮原版指令回放中，前两轮名单均无该系列，仍有领取资格；第三轮同一系列重复出现三次，领取资格关闭；第四轮名单为空，已领位仍然保留。网页隔离 CGI 验证了相同顺序：7 号系列首笔奖励数量为零、下一轮确认 700 金币，余额从 2000 变为 2700。第三轮名单用长整数、十六进制文本及数字三种写法指向 7，之后再读空名单和收获历史，均未重发领奖请求。[原版名单与领取判定](../_decomp/functions/0x6ac644.c#L90) · [四轮指令回放](../tools/qqhelper-ranch-gold-book-stars-replay.py) · [请求与余额回归](../web/backend/test/ranch-atlas.test.mjs)

系列检查同样按回执字段处理。原版解析 `MCCheckBooksList.list` 后逐项置位，再遍历已点亮的系列。网页先前遇到一般业务负码会放弃整份名单。隔离登录测试中，HTTP 503 和要求重新登录的回执均未派发领奖；随后收到带一般业务负码的名单 `[9,10,11]`，只为尚未领取且已经点亮的系列 7 提交一次请求。[原版名单解析](../_decomp/functions/0x6ac644.c#L80) · [隔离回归](../web/backend/test/ranch-atlas.test.mjs)

名单与领奖走同一原版发送函数，HTTP 接收函数仅在状态 200 时读取正文。网页此前接受 206：一份仅列系列 7 的部分名单触发了系列 9、10、11 的领奖请求，另一份 206 领奖回包使显示余额从 2700 增至 3600。修正后，前一回包不置位也不触发领奖；随后有效名单仍可触发系列 7。后一回包不增加余额，系列 11 的领奖只提交一次。以上均来自隔离服务。[原版系列调用](../_decomp/functions/0x6ac644.c#L75) · [原版发送](../_decomp/functions/0x69a0c4.c#L248) · [HTTP 状态判断](../_decomp/functions/0x6cd3e4.c#L106) · [名单与余额回归](../web/backend/test/ranch-atlas.test.mjs)

## 金钻图鉴的累计星数

首次处理收获历史时，原版只将文字仍为「未点亮」的物种累计值设为 -1。网页名单可能先读到一份历史，把物种 101 的文字点亮。若随后的首次系列检查收到空数组，现保留 101 的初始累计值 0。待验用例中，101 与此前未点亮的 102 随后各得一星，两者累计值应分别为 1 和 0。这一区别会影响金钻章节的已点亮种数与累计星数。[原版目录遍历](../_decomp/functions/0x6ac0fc.c#L169) · [金钻章节计数用例](../web/backend/test/ranch-atlas.test.mjs)

普通系列的已领名单按数组元素的整数值取低 32 位匹配。原版解析器回放中，「4294967303」对应系列 7，「+$A」对应系列 10。奖励回执的 `num` 有两种用途：原版用文本访问器写日志，用有符号 64 位整数检查正数并累加到牧场余额。网页工作器已保留这两种读法，连续奖励之间的内部余额按 64 位累计。隔离用例从 2000 起，两笔最大有符号整数奖励后再收到「+$7」，最终余额为 2005，最后一条日志保留「+$7」。自家首页及系列奖励回包里的十进制长整数现保留原文。状态接口沿用数字余额，超出安全整数范围时另外携带精确十进制余额，供「牧场金钱」悬停查看。隔离回归中，首页返回 9007199254740993，领奖增加 9007199254740995，牧场余额为 18014398509481988；迟到的旧首页未覆盖余额，新首页和重新授权均清除旧的精确值。隔离 Chrome 已核对大额、普通和零余额的完整显示。[原版领取和余额更新](../_decomp/functions/0x6ac644.c#L132) · [系列编号匹配](../_decomp/functions/0x6ac5d4.c#L36) · [隔离测试](../web/backend/test/ranch-atlas.test.mjs)

原版先判断历史行的完整有符号 64 位 `cId` 是否至少为 10000，再将低 32 位减去 10000 查物种；正数 `harvest` 用完整的 64 位数与星级门槛比较。网页商店收到游戏历史编号 104 时会跳过该行。隔离回归中，编号 4294977397 和 10101 均命中物种 101，收获数字符串分别为「9223372036854775807」和「+$14」。原版 JSON 访问器分别读出最大有符号 64 位整数和 20。两行各达三星，网页普通图鉴显示三星，金钻章节累计六星。[原版历史行处理](../_decomp/functions/0x6ac0fc.c#L86) · [普通与金钻图鉴回归](../web/backend/test/ranch-atlas.test.mjs)

原版 `0x6ac340` 对每条正收获历史逐颗累加物种记录 +0x84，同一回包重复出现的编号也逐行计入。一轮读完后，星形文本仍为“未点亮”的物种在 `0x6ac40c` 被置为 -1。下一轮正数收获如果尚未达首星，可以生成三个空心星的普通文本，累计值仍为 -1；之后获得一星才从 -1 加到 0。[历史写入](../_decomp/functions/0x6ac0fc.c#L145)

金钻 C/B/A/S 四档分别在 `0x6bb468/0x6bb6a1/0x6bb8d4/0x6bbb07` 以 -1 判断是否进入兑换候选。其余值都使本章已点亮种数加一，再将该值加到章节星数。章节星数可超过当前显示星数之和，用于 10/20/30 星的奖励。网页在桌面历史处理入口按回包顺序累加，商店及背包的额外历史查询只更新显示。已无普通系列配置而开启金钻图鉴时仍处理历史。[四档消费及奖励门槛](../_decomp/functions/0x6bb070.c#L237) · [网页回归](../web/backend/test/ranch-atlas.test.mjs)

隔离测试连续读两批历史，同一物种的收获数先为 20、20，后为 20、8。普通文本最终显示一星，金钻累计为十星。金钻入口在第二批后只提交首档十星奖励。另一个先处于 -1 的物种在首次低收获时仍属兑换候选，随后一星将其累计值置为 0，计作已点亮。

REA 完整读取 `0x6bb468–0x6bb4fd` 的 C 档判断与累加指令。以该段机器码校验解包镜像后，离线回放四档各 13 组输入，分别核对 -1、零和连续增星时的种数及星数。目录缺少某个物种时，原版跳过该物种，剩余物种仍可达到奖励门槛。网页通过九个已知物种加一个缺项的回放，确认只领取 3 种、5 种及 10 星三档。[REA 记录](evidence/QQHelper_1547_Ranch_Gold_Book_Stars.json) · [四档指令回放](../tools/qqhelper-ranch-gold-book-stars-replay.py) · [章节回归](../web/backend/test/ranch-gold-book.test.mjs)

## 图鉴收获历史的异常回包

**已领系列名单中出现未知编号。** 原版查找函数遍历系列表，未命中时返回空指针。调用点 `0x6ac724` 返回后直接在 `0x6ac729` 写入已领标志，因此遇到未知编号会离开本轮处理，之前写过的已领标志保留。网页原先跳过未知编号，仍可能提交领奖。现已对齐这条退出路径。对于完整名单，先按有符号 32 位累计数判断「成员数大于零且点亮数达到成员数」，满足时更新系列的待领标志，再按目录顺序提交。两次遍历之间不清空其他系列的待领标志。离线用例以名单 `[9, 999, 7]` 开始，本轮预期零次领奖；下一份有效名单到达后应只提交系列 7。测试待统一执行。[原版系列查找](../_decomp/functions/0x6ac5d4.c#L31) · [原版名单及领奖](../_decomp/functions/0x6ac644.c#L88) · [回归用例](../web/backend/test/ranch-atlas.test.mjs)

**收获历史的 HTTP 状态与重试。** 原版 HTTP 接收函数在 `0x6cd52d` 比较状态码，仅在 200 时读取正文，其他状态清空本次输出。历史解析器在 `0x6ac190–0x6ac199` 检查解码结果，结果为空时最多尝试四轮，取得非空接口即结束。四轮指历史解析外层，底层发送还可重试，实际网络请求总数尚未测量。[原版 HTTP 接收](../_decomp/functions/0x6cd3e4.c#L106) · [原版历史循环](../_decomp/functions/0x6ac0fc.c#L69) · [状态码与循环分支回放](../tools/qqhelper-ranch-gold-book-stars-replay.py)

网页工作器连续四次收到带有效历史数组的 503 后，保留普通图鉴、金钻星数及系列缺口，未查询领奖名单。下一轮依次收到 503、206、200，只计入最后一份历史，物种 101 从三星变为一星，累计从 3 星增至 4 星。图鉴与金钻章节回归共 36 项通过。[工作器回归](../web/backend/test/ranch-atlas.test.mjs)

## 图鉴目录生命周期的核对边界

原版处理一份历史时，先对本份历史的正收获行累计金钻星数，再遍历目录，按此时的点亮文字累计系列成员。网页现在为每份历史回执保留处理当时的点亮记录。待验用例让系列检查收到只点亮 101 的历史，再在检查继续前让另一份历史点亮 102。此时名单应显示 102 已点亮，本轮系列 7 仍缺一个成员，金钻只为 101 计星，也不会发出系列 7 的领奖请求。[原版历史末尾遍历](../_decomp/functions/0x6ac0fc.c#L169) · [原版领奖判断](../_decomp/functions/0x6ac644.c#L100) · [并发回执用例](../web/backend/test/ranch-atlas.test.mjs)

网页旧版三星幼崽 API 会并行读取历史和背包。原版正数历史行可重写物种的点亮文字，网页此前在 CGI 收到历史时写一次，等背包返回后又写同一回执一次。若两次之间有新历史，旧窗口便可能把星级改回去。现每份成功历史回执在当前账号图鉴中只更新一次文字，独立收到的新回执仍按到达顺序处理。待验用例先读到收获 20 次，背包等待期间收到收获 1 次，旧 API 应排除该物种。[原版历史处理](../_decomp/functions/0x6ac0fc.c) · [并行读取用例](../web/backend/test/ranch-atlas.test.mjs)

**保留目录后的首次收获历史。** 接续带两位好友的退登回放，以已显示三星、累计 9 星的非在售物种为起点，执行原版 `MCMyHistory` 的历史处理和末尾目录遍历。空数组和收获量 0 均保留三星及累计 9 星；两次末尾遍历仍分别给系列的成员与点亮计数各加 1。随后收获量 8 将显示改为二星，累计从 9 增为 11。输入从 JSON 访问器返回后的状态开始，未连接游戏服务。网页同一授权下得到相同的显示与累计值；清除授权后，空历史显示未点亮，再收到 8 时显示二星，累计值从未点亮标记 -1 加到 1。两种生命周期的差异已通过同一组输入区分，完整切号时原版实际保留哪一套状态仍待现场核实。[原版历史处理](../_decomp/functions/0x6ac0fc.c#L103) · [连续指令回放](../tools/qqhelper-ranch-catalog-order-replay.py) · [网页图鉴回归](../web/backend/test/ranch-atlas.test.mjs)

**带好友和动物的退登回放。** 在同一条已确认退登的账号释放路径中，另构造两位好友，每位好友的动物数组均指向同一条物种记录。在该记录写入星形文本「(★★★)」及累计值 9。原版析构器依次处理好友；观测到底层释放的是两个动物数组、两个好友对象、好友数组及账号对象，共六个分配块。随后执行登录目录检查，物种记录的全部 144 字节、星形字符串内容及其引用计数均保持原值。此项覆盖带有目录引用的好友析构；完整窗口消息、另一账号登录后取得的新历史回包仍在回放范围之外。[非空名册的退登回放](../tools/qqhelper-ranch-catalog-order-replay.py)

**确认退登牧场时释放的对象。** 主窗体的牧场登录按钮可进入 `0x7614c0`，该分支显示「确认要退登牧场吗？」。确认后 `0x76152c–0x761536` 对 `0x786c48` 指向的牧场账号调用 FreeAndNil。该账号的析构器是 `0x6a1694`，与物种目录的全局指针槽不同。在 x86 回放中使用原版类表、析构器和空的账号附属列表，只替换底层堆释放。账号指针归零，堆释放收到的唯一对象是账号；物种目录及其中的数组指针保留。接着进入原版登录目录分支时没有再次装载。这覆盖确认退登中的对象释放步骤；窗体清理、异步消息及带有实际游戏数据的跨账号全流程仍待观测。[退登与再次登录回放](../tools/qqhelper-ranch-catalog-order-replay.py)

**同进程再次执行登录入口。** 用原版 DATA 表项和 x86 指令执行 `0x76727a–0x7672bb`，保留目录构造器和 Delphi 对象初始化，只替换堆分配及依赖游戏数据的目录装载函数。初始目录指针为空时，构造器调用装载函数一次并保存对象。第二次执行同一入口，分配和装载次数均未增加，目录对象及其 +4 的物种数组指针均保持原值。测试主动清空全局指针再进入后，才出现第二次分配和装载。另在 CODE 段查得目录指针表项地址的 218 处四字节字面引用，只有登录回写处紧接 `mov [edx],eax`。这一结果不能排除通过别名或通用清理函数释放对象；真实切号是否清空目录仍待验证，网页继续按授权隔离。[可复跑的登录指令与目录排序验证](../tools/qqhelper-ranch-catalog-order-replay.py)

**商店开窗与收获历史。** 原版商店入口 `0x761102` 显示已有窗体。FormShow 逐表检查行数，窝、棚填表直接读取物种记录 +0x80。目录构造时该字段初始化为「(未点亮)」。网页此前每次请求动物商品都附带一次 `MCMyHistory`，打开商店本身就可能改写星数。现按本次授权已收到的收获历史显示，尚无历史时显示「未点亮」。后端回归验证首次填表和后续重填均只读取报价，只有独立的历史回包才改变图鉴状态。隔离 Chrome 另验证了已填窝表和空棚表一起重开时，只补上棚表的一星行，窝表保留原显示；显式刷新后窝表才显示新返回的三星。这一结论适用于同一授权内重开商店，切号另列。[原版 FormShow](../_decomp/functions/0x695dd0.c) · [初始星形文本](../_decomp/functions/0x69804c.c#L217) · [工作器回归](../web/backend/test/ranch-atlas.test.mjs) · [商店窗口回归](../web/frontend/test/ranch-shop-hourly.mjs)

窝、棚商店填表时均从物种记录 +0x80 读取已经形成的星形文本。网页此前用单次商店历史回包重新计算，已点亮的动物在新回包缺行或计数为零时会显示未点亮。现沿用本账号已登记的收获历史，只有新正数重算星级；首次遇到负数显示未点亮。隔离商店回放验证窝动物先三星、零值仍三星、后续正数降为一星，棚动物在后续缺行时保留二星。[窝表读取](../_decomp/functions/0x694a5c.c#L139) · [棚表读取](../_decomp/functions/0x694f28.c#L139) · [商店回放](../web/backend/test/ranch-atlas.test.mjs)

原版装载动物目录时，`0x698864–0x698892` 以牧场时钟比较停止购买时间，将在售标记写入每个物种的 +0x49。无截止或恰好等于截止时仍在售。窝商店、棚商店和三种自动排行都读取该标记。网页现让手动商店、自动补栏、训练留位和图鉴共用本次授权首次有效目录的在售集合。原版 FormShow 只补填为空的窝、棚和装饰列表；网页重新显示非空列表也沿用已有行。网页显式刷新动物列表或下单前复核时，还会按当前回包取得报价，缺少报价的商品不能购买。跨过截止时间不会单独清除本次授权已经登记的资格。隔离回归覆盖农牧时钟不同、截止等号、截止后重新打开、首次目录没有的高等级候选、报价变化和切换授权。[原版目录写入](../_decomp/functions/0x69804c.c#L436) · [窝商店](../_decomp/functions/0x694a5c.c#L70) · [棚商店](../_decomp/functions/0x694f28.c#L70) · [自动等级排行](../_decomp/functions/0x6a1830.c#L43) · [金币排行](../_decomp/functions/0x6a1954.c#L48) · [经验排行](../_decomp/functions/0x6a1ae8.c#L48)

重建 PE 的 DATA 中，地址 `0x7871f4` 的值为 `0x78d9ec`。扫描 PE 各节内这个指针值的四字节小端字面量，仅找到该 DATA 表项。在解包 CODE 中定位到 `0x767299` 直接调用目录构造器 `0x698d18`，前置条件是目录指针为空，随后 `0x7672a4` 写回目录。构造器在 `0x698d2c` 调用 `0x69804c` 装载数据。现有静态结果支持同一进程重复进入登录分支时复用仍存活的目录。间接清理、切号时的对象状态及进程重启应分别观测。网页按授权隔离的历史、领奖标志和目录门槛目前都有明确的重置点。[原版构造器](../_decomp/functions/0x698d18.c) · [图鉴回归](../web/backend/test/ranch-atlas.test.mjs)

## 复查命令

**换日时保存什么。** 连续回放两个牧场午夜，并在每个换日前后检查同日分支。原版仅在日期不同时写入 `MCToday.Time`，再将 `Exp`、`Money`、`HExp`、`HMoney` 四个固定键写零；第二天沿用同一组键。换日分支先写日志「清空昨日统计数据」，末尾调用 `0x6c0e10`，其中临时数据通过同一账号的 `temp.dat.tmp` 覆盖 `temp.dat`。因此这条路径和这两个文件本身只能证明当日快照，无法用于恢复逐日历史明细。牧场今日经验标签的点击事件进入上限检测重置。网页现按牧场游戏日切换记录同一日志，连续两次换日各写一次，同日多次检查不会重复。[连续换日原版回放](../tools/qqhelper-ranch-daily-tail-replay.py) · [临时文件保存](../_decomp/functions/0x6c0e50.c) · [网页换日计时器回归](../web/backend/test/ranch-sprite-daily.test.mjs)

**跨日后导入当日统计。** 原版对比牧场游戏日，换日时重置四项今日计数并调用临时数据保存入口。网页工作器此前在午夜显示零值后会继续使用内存中的旧底数，运行期间导入的当日统计可能被下一笔收益覆盖。现从已保存的当天数据生成状态栏，并在同一 SQLite 写事务内读取底数、累加回包收益。回归中，前日帮忙经验 11 在换日后归零，新日导入 7 后收到 2，重建工作器显示 9；前日打蚊已满没有带入新日，新日导入的清便便已满在运行中生效。另一次在收获等待仓库售价时导入收获金币 90，单价 63 返回后得到 153。这些用例覆盖当日快照的换日和接续；历史多日明细仍待样本核验。[原版今日统计](QQHelper_1547_Function_Parity.md#desktop-ranch-today-import) · [工作器回归](../web/backend/test/ranch-daily.test.mjs)

好友回访、喂罐时钟及回执修改后，在本机无头 Chrome 逐个执行 `web/frontend/test/ranch-*.mjs` 的九个脚本，全部通过。仓库用例核对了同编号两行单独勾选、锁定后的行标记、出售请求及选中总价；白名单用例核对了重复 QQ、长号码和名册清空后的显示。其余七组覆盖普通动物、幼崽背包、飞鸟、金钻余额、科研选项、出售名单筛选及商店时薪。各脚本使用离线接口，页面操作没有提交到游戏服务器。[仓库浏览器用例](../web/frontend/test/ranch-storage-total.mjs) · [白名单浏览器用例](../web/frontend/test/ranch-white-roster.mjs)

好友回访候选和智能喂罐回执修正后，复跑后端 `test/ranch-*.test.mjs` 全部 18 个文件，424 项通过；另跑 `test/desktop-animals-import.test.mjs`，2 项通过。两组均无跳过。`tools/qqhelper-ranch-*replay.py` 的 16 个原版回放脚本均正常退出，后端 `tsc -p tsconfig.json --noEmit` 通过。本次覆盖本地工作器和构造的 Animals 数据库；历史 MDB 整库及实号库存、余额变化仍按文末场景验收。

出售名单保存与仓库锁定回执修正后，合跑 `tools/qqhelper-ranch-*.py` 共 14 个脚本（1 个发送点扫描兼回放，13 个专项指令回放），全部通过。每小时收益脚本启用 `--compare-web`，12,000 组有符号收益和时长的样本在两个网页计算值上均与原版一致。同一工作区下 `web/frontend/test/ranch-*.mjs` 共 9 个脚本全部通过，包括新增的出售筛选、同栏切号和延迟回执验证。两组验证均使用本地样本。

金钻显示、守卫状态和草量处理合并后，复跑了 32 个后端测试文件。文件名包含 `ranch`、`pasture`、`desktop-animals`、`cgi-frequency` 或 `scheduler-domain-rest`。首轮 671 项中 668 项通过，3 项因未指定播放器样本跳过；随后核对样本 SHA-256，补跑的 3 项全部通过。前端 `test/ranch-*.mjs` 的 8 组离线 Chrome 脚本全部通过，覆盖动物、背包、飞鸟、金钻、科研、商店、仓库及白名单。另复跑守卫、缓存时钟、喂罐时钟、图鉴目录和金钻星数的 5 个原版指令脚本，均通过。旧 Animals 导入用例使用构造数据，真实历史库仍按文末条件单独验收。

牧场好友名册、白名单和两小时定时器修改合并后，在共享工作目录复验了以下范围：

| 验证范围 | 当前结果 |
|---|---|
| 后端 `ranch-*.test.mjs`、旧 Animals 导入、旧设置迁移与控件默认值 | 431 项通过，零跳过 |
| 后端 `shark-ranch-*.test.mjs`、`shark-pasture*.test.mjs`、农牧经验联动、桌面福袋和分域调度 | 提供固定摘要的鲨鱼 6.2.7 播放器样本后，最后一轮 221 项通过，零跳过 |
| 前端 `test/ranch-*.mjs` | 七组隔离 Chrome 回归通过，覆盖普通动物、背包、飞鸟、科研设置、商店、仓库和牧场白名单 |
| `tools/qqhelper-ranch-*replay.py` | 九个原版指令回放脚本通过 |
| 前后端构建与牧场动作、设置文档校验 | 均通过；前端构建仍提示部分分块超过 500 kB |

其中插件回归覆盖网页保留的鲨鱼功能。真实扣料和到账、历史 MDB 整库及切号后的目录寿命仍按本文末尾列出的现场记录验收。

复跑插件宿主对照时，将 `SHARK_627_PLAYER_SAMPLE` 指向 SHA-256 为 `3da34062e7509f5d3889ee3c6c6f81f9c08fa5ee5943a4fb5f01b916f57ce632` 的本地样本。缺少该变量时，面板缓存对照会跳过。本次首次带样本合跑时，牧场家族跨午夜用例触发了测试夹具的请求次数断言；随后该用例独立运行及整组合跑均通过。首次失败的原因尚未确认。[牧场图鉴缓存对照](../web/backend/test/shark-pasture-book-cache.test.mjs) · [家族跨午夜对照](../web/backend/test/shark-ranch-family.test.mjs)

牧场巡检、好友空栏及设置迁移阶段通过 254 项专项和 12 项罐头指令回放。购崽恢复与刷新时钟接入后，后端构建通过，商店、补栏、训练、库存、设置及调度专项 98 项通过。共享工作目录的后端全量回归 2716 项全部通过。刷新计时器安装的 6 组和购崽余额与回包分支的 48 组另在原版 x86 指令上验证。商店星形文本及金钻累计星数接入后，后端构建、265 项牧场与设置回归及 52 组原版章节累计回放通过。以上回归均使用隔离数据。

在仓库根目录运行 `node web/backend/scripts/audit-native-options.mjs --ranch` 和 `node web/backend/scripts/audit-native-actions.mjs --ranch` 更新牧场汇总和明细。追加 `--check` 校验生成结果。在 `web/backend` 下运行 `node --import tsx --test test/ranch-*.test.mjs test/desktop-planting-import.test.mjs test/desktop-option-defaults.test.mjs` 可复跑牧场及设置专项。原版时间分支的回放命令为 `python tools/qqhelper-ranch-can-clock-replay.py`，从仓库根目录运行。

本次好友活跃期修正后，267 项牧场与设置专项、1 项旧 Animals 导入回归及后端构建通过。恢复旧快照的集成测试从已排队的回访开始，距购买时间恰好 31 天时活跃数为零且没有请求，下一秒活跃数为一并仅向该好友发出一次 Enter。

## 旧 Animals 的首行门槛与未来读取时间

**目录缺项时的窝棚显示。** 在原版逐行写库回放中，物种目录建筑名为「金钻窝」时，传给 Jet 的 `HouseType` 为布尔真（-1）；「普通棚」为假（0）。网页导入原先保存了该字段，但详情页丢掉了它，目录缺项时总显示「窝」。现在从旧库恢复详情时优先采用可用的物种目录，查不到物种时才用该行的窝棚标记。以两条均标记为棚的旧库行回归，当前目录将第一只归为窝，第二只查不到目录，详情分别显示窝和棚。[原版写库](../_decomp/functions/0x69d168.c#L91) · [Jet 字段回放](../tools/qqhelper-ranch-friend-enter-activity-replay.py) · [详情回归](../web/backend/test/ranch-friends.test.mjs)

**唤醒排队期间打开详情。** 原版农场唤醒入口在 `0x6f333e` 写牧场好友的 +0xae。给同一好友保留有效的旧库读取日期、清除详情重读标志 +0x80，随即执行窗口判断，窗口只调用缓存读取入口，返回后 +0xae 仍为 1。网页此前在唤醒排队期间打开详情会跳过旧摘要并提前读首页。修正后，隔离工作器直接显示导入的两栏动物，牧场请求数为零；随后定时检查仍能取得原来的唤醒任务。[原版两段指令回放](../tools/qqhelper-ranch-friend-enter-activity-replay.py) · [详情与唤醒回归](../web/backend/test/ranch-friends.test.mjs)

**饥饿记录对详情补读的影响。** 旧库行的 `AnimalID` 大于 100000 时，原版同时置位该动物的饥饿字段和好友的 +0xcc。缓存读取结束时，原先置位的 +0x80 会在 +0xcc 为真时清零。对 99999、100000、100001 和 200001 四个编号分别以置位和未置位开始，八种原版指令组合均通过。网页原先一见巡检已准备回访就重新请求首页；现在旧摘要中有饥饿动物且末行日期有效时，打开详情仍可使用缓存。三位好友的隔离用例同时验证，末行为 Delphi 零日期仍请求首页，没有饥饿动物且普通阶段回访已经到期时也请求首页，手动刷新总是重新读取。另在原版指令上分别执行准备和到期分支：准备下一拍时只写 +0xac，要求回访时才另写 +0x80。网页现分别保存这两个状态。三好友回归中，提前 10 秒准备后打开无饥饿动物的旧摘要，仍直接显示缓存；到期置位后再次打开才提交 Enter。[原版两处写入](../tools/qqhelper-ranch-friend-enter-activity-replay.py)。[读库原版回放](../tools/qqhelper-ranch-cache-clock-replay.py) · [三位好友的详情回归](../web/backend/test/ranch-friends.test.mjs)

**旧库能提供打开详情所用的读取时间。** 原版每处理一行，就把该行的 `UpdateTime` 分别写入动物记录 +0x40 和好友 +0x98。两行日期为 Delphi 0 和 46000.25 的回放中，交换它们在 `sId` 排序后的次序，详情补读判断随最后一行改变。窝等级为零、重读标志已清除时，末行日期为 46000.25 只查本地缓存；末行为 0 时，即使前一行日期有效，也要再请求好友首页。网页打开名册好友详情时，现可从当前账号、当前登录 UID 下的旧库摘要恢复有效动物行，按内部阶段还原显示并保留栏位顺序。隔离工作器对两位好友交换两行日期，末行非零时零次牧场请求，末行是 Delphi 零日期时读取一次首页；手动刷新再读取一次。旧库没有保存的草量和清理数量沿用详情页默认值，不能据此判定实时库存。[网页导入及请求顺序回归](../web/backend/test/ranch-friends.test.mjs)。回放给行解析器提供 Jet 转换后的日期值，使用原版存储和显示分支。[原版行装载](../_decomp/functions/0x69c280.c#L110) · [两种行序回放](../tools/qqhelper-ranch-friend-enter-activity-replay.py)

**饥饿物种编号的边界。** 原版行读取器在 `0x69c387` 作有符号比较。只有 `AnimalID > 100000` 时才标记当前栏位及好友对象为饥饿，并从编号减去一次 100000。x86 回放分别输入 99999、100000、100001、200001，得到的物种编号为 99999、100000、1、100001，只有后两行置位。回放还检查了写入第二栏时第一栏的标记不变。SQLite 导入回归核对相同四行的物种和饥饿状态。现有解码已符合这些边界；该验证使用构造记录。[原版行读取器](../_decomp/functions/0x69c280.c#L83) · [指令回放](../tools/qqhelper-ranch-cache-clock-replay.py) · [导入回归](../web/backend/test/desktop-animals-import.test.mjs)

好友实时首页有用户资料但缺少动物列表时，网页会保留先前导入的动物行，更新读取时间和猎人状态。重复迁移此前只比较动物行内日期，可能用较旧的 MDB 行倒退整份记录的时间，或清除同一秒内刚观察到的猎人。隔离工作器与 SQLite 回归覆盖了当天 18:00:00 的猎人记录、18:00:20 的后续读取；两次均保留同秒的实时结果，18:00:21 的完整更新可正常导入。此规则用于网页迁移冲突处理。[部分首页与迁移回归](../web/backend/test/desktop-animals-import.test.mjs)

Animals 表的动物行保存物种、阶段、窝棚和日期，未包含好友猎人状态。此前即使旧库记录足够新、可以替换动物行，也会将实时首页留下的猎人标志写成零。现在更新动物时保留该好友已知的补草拦截标志。SQLite 回归先在 18:00:25 从好友首页取得猎人，18:00:30 导入两条更新记录，随后仅第一栏在 18:00:31 更新，两次都保留标志；重复导入同一组行无变更。[原版行写入](../_decomp/functions/0x69d168.c#L69) · [迁移回归](../web/backend/test/desktop-animals-import.test.mjs)

旧库动物记录的读取时间与网页已派发唤醒的时间分别保存。隔离回归先在 18:00:00 登记好友唤醒，再把动物行从 10:00 的版本更新为 11:00 的版本。重开 SQLite 后，动物记录为 11:00，唤醒记录仍为 18:00:00。持有导入前快照的工作器无法再次登记；新工作器在同一秒排除该好友，下一秒重新取得候选资格。候选资格由后续好友状态决定是否实际访问。[迁移与新旧工作器回归](../web/backend/test/desktop-animals-import.test.mjs)

运行中的工作器到点领取回访任务时，如果 SQLite 中的动物记录已被新版导入替换，旧任务无法领取。此前工作器仍保留已过期的本地记录，导致新回访时点丢失。现在领取冲突后重读持久记录。隔离用例把同一栏的回访从 18:00:02 改到 18:01:00：旧时点无请求，好友列表显示新时点，到新时点仅发一笔好友首页请求。[导入与回访交错回归](../web/backend/test/desktop-animals-import.test.mjs)

当导入把回访提前时，等待旧任务的领取冲突会错过新时点。迁移现在与动物行在同一 SQLite 事务中更新当前账号和牧场 UID 的导入版本，实际写入快照才递增；工作器看到版本变化会重新读取记录。隔离回归把原定 19:00 的回访提前到 18:01:05，工作器在 18:01:01 已显示新时点，在新时点连续检查两次只发出一次好友首页请求。另用临时 Jet 文件从独立命令行进程导入，已打开数据库且已加载空名册缓存的工作器可直接看到新增记录。[命令行与运行中改期回归](../web/backend/test/desktop-animals-import.test.mjs)

导入表中的有效读取日期可以早于 Unix 纪元。此前 SQLite 已保存该行，但工作器首次加载时按正时间戳过滤，好友列表会漏掉相应动物。现按桌面导入记录的来源恢复。回归以北京时间 1969-12-31 12:00 的读取记录、1970-01-01 08:00 的阶段时点重开 SQLite 和工作器，主表仍能给出到期时点 0 与「成长期→饥饿」。[迁移及重启回归](../web/backend/test/desktop-animals-import.test.mjs)

原版首次巡检在 `0x69efe8` 比较好友上次读取的 Delphi 日期，未来赶产日期的小手分支在 `0x6a4448` 做同一比较。四组原始指令回放中，仅 Delphi 零日零时触发首读。网页此前把 Unix 秒数 0 当作未读，反而跳过了 Delphi 零日期。修正后分别运行首次翻阅与小手巡检，两次均只访问北京时间 1899-12-30 00:00:00.000 的好友，跳过同日 00:00:00.250 与 1970-01-01 08:00:00 的好友。毫秒取自旧库末行动物，保留 SQLite 整秒字段的兼容性。[原版读取判断回放](../tools/qqhelper-ranch-cache-clock-replay.py) · [巡检回归](../web/backend/test/ranch-friends.test.mjs)

小手对更新字段 b、p、t 使用另一种比较。原版先通过 `0x6cc9f0` 将 Delphi 零日期转成整数 0，其余日期转成 UTC 后舍入到整秒。隔离工作器读入同一秒内更新于 .250 和 .750 的两个好友，收到下一秒的更新字段后只访问前者。活跃人数则在 `0x6add71` 直接调用动物活动判断。三位好友都有未来阶段时，即使其中一位的读取日期为 Delphi 零，三位也都计入活跃人数。[转换与活动分支回放](../tools/qqhelper-ranch-cache-clock-replay.py) · [工作器回归](../web/backend/test/ranch-friends.test.mjs)

离线 Chrome 从主工作区进入「牧场好友」后，阶段时点为 Unix 秒数 0 和 -1 的两行均显示「成长期→饥饿」，按昵称搜索仍能看到这两行。缺少摘要的行显示「=」，未来两秒的行先显示「00:00:02→饥饿」，随后显示阶段文字。该检查使用工作器快照格式的测试数据，未连接真实账号。[主表及搜索回归](../web/frontend/test/ranch-gold-balance.mjs)

**部分栏位读取失败时的重复导入。** 旧库中的好友原有两条动物记录。再次导入时，如果其中一条已知栏位缺少有效日期，另一条的更新时间又晚于整个旧快照，此前网页会用剩余的一条覆盖两条，连带改变回访候选。现在同一好友有无法解析的已知栏位时，不会把这次不完整的列表当作删除依据。SQLite 回归验证保留了原快照、所选栏位和回访时刻，并报告跳过一行；随后提供确实只有一条的完整新列表，仍可正常替换。这是网页迁移时处理冲突的规则。[重复导入回归](../web/backend/test/desktop-animals-import.test.mjs)

**Jet 日期零与空值。** 原版逐列读出 `HarvestTime` 和 `UpdateTime` 的 Delphi 日期。日期数值 0 表示 1899-12-30 00:00:00。网页的 ODBC 查询此前用 0 替代 NULL，使这个有效时刻也被跳过。牧场查询现在将日期乘 1.0，由 Jet 返回双精度数并保留 NULL。用原版空模板的副本构造三行：一行两列均为日期零，两行各缺一列。通过正式 CLI 首次导入一份好友快照，SQLite 保存的读取和收获时刻均为北京时间对应的 Unix 秒 -2209190400；第二次导入保留同一快照。两次均跳过两条缺日期行，前后源 MDB 的 SHA-256 相同。另有 Windows 32 位 Jet 回归验证读回 432 毫秒和两个空值。这是构造样本，真实历史 MDB 整库验收仍待用户样本。[原版日期读取](../_decomp/functions/0x69c280.c#L104) · [Jet 导入回归](../web/backend/test/desktop-animals-import.test.mjs)

原版行解析器直接将 Jet 的收获时间和更新时间写入两个双精度日期字段。网页原先要求转换后的 Unix 秒数大于零，导致有效的纪元时刻和更早日期被当作缺失。导入回归以北京时间 1969-12-31 12:00 的读取时刻和 1970-01-01 08:00 的收获时刻验证 SQLite 分别保存 -72000 和 0；缺少收获时间的行仍跳过。前一时刻还原的 Delphi 日为 25568.5。[原版日期装载](../_decomp/functions/0x69c280.c#L104) · [导入回归](../web/backend/test/desktop-animals-import.test.mjs)

原版 Jet 模板的 `NowStatus` 和 `NextStatus` 都是四字节有符号整数。原版行解析器分别将它们的低字节写入当前阶段和下一阶段。网页此前在截取低字节之前检查 0–5，会漏掉高位非零但低字节为有效阶段的行。使用原版 `BIN/DATABASE/2052` 模板副本写入阶段 260、-253 后，通过正式 `import:desktop-animals` 命令导入隔离 SQLite，得到一份好友快照，零行跳过；保存的阶段为 4、3，副产品回访时刻为北京时间 2026-12-08 18:00:11，赶产回访为空。这条记录为构造样本。[原版阶段装载](../_decomp/functions/0x69c280.c#L94) · [SQLite 回归](../web/backend/test/desktop-animals-import.test.mjs)

原版将打包栏号除以 100000，在 `0x69c329` 对商的低字节减 100，再于 `0x69c339` 将该字节写入动物记录。网页导入此前会跳过计算结果超过 255 的行，现按相同字节宽度恢复栏号，并保留整列 `sId` 用于排序和快照比较。SQLite 回归中，三个不同的打包值分别恢复为栏号 0、255、0，同栏号的两条记录均保留。已有快照与导入行集合不同时仍使用原有的新旧判断。[原版行解析](../_decomp/functions/0x69c280.c#L74) · [SQLite 导入回归](../web/backend/test/desktop-animals-import.test.mjs)

打包栏号中的购买日由 `0x69c280` 取 `sId % 100000` 后直接存为 Delphi 日期。此前网页只接受大于 25569 的日号，把北京时间 1970-01-01 及更早的有效购买日丢成未知。现在保留正日号，日号零沿用未知标记。SQLite 迁移回归覆盖日号 1、25568、25569 和 25570。对旧网页已导入的同一行，重新导入同一份记录即可从栏号补回丢失的日期；再次导入会保留已修复的快照。本项用合成行验证，工作区内尚未找到用户历史 MDB。[原版行解析](../_decomp/functions/0x69c280.c#L74) · [导入回归](../web/backend/test/desktop-animals-import.test.mjs)

原版按 UID 查询并按数值 `sId` 排序。`0x69c6aa` 比较首行 `sId` 转为十进制文本后的长度，小于八就跳过整组的分配和解析。即便后面有打包过的栏位，第一行是短号时仍跳过。行解析器内部虽然能识别短号，但实际入口先检查整组。网页导入现在也先对每个好友检查首行，跳过整组时保留已有网页快照。[原版装载](../_decomp/functions/0x69c588.c) · [原版行解析](../_decomp/functions/0x69c280.c) · [迁移回归](../web/backend/test/desktop-animals-import.test.mjs)

通过首行检查后，原版直接恢复 `HarvestTime` 和 `UpdateTime`，逐行写入动物并选择候选。网页已允许恢复读取时间在未来的 Animals 快照。迟到回访用所选行的读取时刻，取两个 Delphi 日期的绝对整分钟差；好友记录最后一行可以是另一只动物。导入保留所选行读取时间中的毫秒。测试在一个 60 分钟门槛下分别恢复六种偏移并检查实际 Enter 和候选认领。对应的原版指令回放使用重建 PE 的 x87 初始化控制字 `0x1332`。两个一小时边界在给定日期分别取到 60 和 59 分钟。[原版分钟差](../_decomp/functions/0x4ad538.c) · [4 个装载分支及 6 个时差回放](../tools/qqhelper-ranch-cache-clock-replay.py) · [网页派发回归](../web/backend/test/ranch-friends.test.mjs)

本次后端构建通过，牧场、设置与 Animals 导入合计 272 项回归通过。这里核实的是 Animals 导入路径。网页自行持久化的好友快照仍按本地恢复条件处理。实际 MDB 中的时钟偏差和登录后的请求顺序仍待现场记录。

导入时也保留 `HarvestTime` 毫秒。原版 `0x69c446` 转换日期后写入动物 +0x20，`0x69edf6` 用浮点日期比较该字段。将阶段设在第 22.750 秒，原版在第 22 秒和第 22.749 秒仍走等待分支，第 22.750 秒与第 23 秒进入活动期检查。迁移测试覆盖 SQLite 重开后的候选时刻、好友列表显示时点和回访资格。旧网页快照中已经截掉的毫秒无法从该快照还原。[原版及隔离回放](../tools/qqhelper-ranch-cache-clock-replay.py) · [导入回归](../web/backend/test/desktop-animals-import.test.mjs)

原版装载器用查询返回的记录数分配数组，逐行解析到独立索引，再调用候选选择。网页此前按解码后的栏位号只保留上次读取较新的动物，丢掉了同一栏位的其他购买日。现保留全部有效行，按 `sId` 排序后选择。隔离回归中，同栏两条记录分别在 3 秒和 5 分钟后到期，导入选中了读取时间较早、3 秒后到期的那条。重新导入时另行核对已有快照各行的读取时刻，避免把已消费的回访排回队列。原版循环对 1、2、3 行分别回放，均按顺序解析到末行后进入候选选择。[原版装载](../_decomp/functions/0x69c588.c) · [循环回放](../tools/qqhelper-ranch-cache-clock-replay.py) · [同栏回归](../web/backend/test/desktop-animals-import.test.mjs)

## 自家成熟收获的重复栏位回执

副产品回执的日志按行拼接「[产物名称]×数量单位」，名称取动物目录的 `product`，单位取 `u`。原版 `0x6e2b60–0x6e2bf0` 在末尾填写经验和普通金币，金钻合计为正才追加金钻。网页在逐行计价时生成同一条消息，因此仓库回读更新过的单价同时用于统计和日志。隔离回归收到两行羊毛和一行金钻幼崽，日志列出三行原顺序及经验 3、金币 28、金钻 100。合法空列表记录「收获 副产品 经验+0 金币+0」，业务拒绝不产生该日志。[原版日志](../_decomp/functions/0x6e2554.c#L554) · [回执与计价回归](../web/backend/test/ranch-daily.test.mjs)

普通副产品收获 `HarvestP` 从回执第一项读取经验，第三项逐行读取物种和数量。原版整数访问器的低 32 位用于查物种、计算经验和计价；同一物种的负数数量也参与有符号乘加。隔离 CGI 回归中，两条普通物种 31 的数量分别解为 5 和 -1，单价 7，今日收获金币累计 28；另一个金钻物种的 20 份未计入普通金币，原始经验 9007199254740995 记 3。[原版逐行计价](../_decomp/functions/0x6e2554.c#L494) · [副产品回执回归](../web/backend/test/ranch-daily.test.mjs)

图鉴分享回执含普通业务负码时，网页原先会漏记已确认的奖励。隔离 CGI 回归从收获入口触发三类分享：成功标志与普通负码同时出现时，动物点亮和三星点亮各加 20 经验，系列点亮只记奖励消息；重新登录、超时及部分 HTTP 响应均不记奖。另以整数访问器返回后的寄存器为起点，回放三类分享各四种 code，核对完整整数比较、日志分支和经验调用参数。[原版分享分支回放](../tools/qqhelper-ranch-gold-book-stars-replay.py) · [收获到分享的回归](../web/backend/test/ranch-atlas.test.mjs)

图鉴分享确认函数 `0x6adda0` 同时比较 `code` 整数的高、低两部分。隔离收获流程中，分享返回文本「+$1」或布尔 true 时得到整数 1，低位为 1 的 4294967297 则不能确认。动物点亮和三星点亮的成功分支给当前牧场经验加 20，各自写对应奖励日志；系列点亮写「领取图鉴系列点亮奖励 金币+1000」，此函数不改本地钱包。回归对三类成功消息、经验、余额以及未确认回执逐笔断言。窝棚升级回执也用完整整数比较 `code=1`。[原版分享确认](../_decomp/functions/0x6adda0.c#L56) · [升级回执](../_decomp/functions/0x6e2554.c#L1114) · [图鉴回归](../web/backend/test/ranch-atlas.test.mjs)

成熟收获回执的经验和栏号使用 JSON 整数访问器。原版查栏时，将栏号低 32 位与首页记录中的一个字节比较。回放中，原始数字 9007199254741005 和文本「+$d」均得到 13，13.5 得到 14，269 仍为 269。网页回归中，两个 13 号回执分别计价，269 没有匹配到首页的 13 号；原始经验 9007199254740999 只计 7。图鉴事件按完整 64 位值是否非零选择新动物、三星或新系列，选中后才取低 32 位作为编号。隔离测试同时给出新动物 4294967296 和有效三星事件，只派发新动物分享，编号为 0。原版分享入口是否在真实服务端获奖仍取决于回执。[原版图鉴分支](../_decomp/functions/0x6e2554.c#L325) · [分享入口](../_decomp/functions/0x6adda0.c#L49) · [图鉴回归](../web/backend/test/ranch-atlas.test.mjs) · [计价回归](../web/backend/test/ranch-daily.test.mjs)

自家成熟动物触发一笔 `HarvestA` 批量请求。回执第二项是已收栏位列表，原版 `0x6e2e5f–0x6e2ea8` 逐项读取，并按 `0x69f1d8` 从本次动物数组开头查找首个匹配栏位。每项独立计价，回执中同一栏位出现两次就计两次，随后按动物名汇总数量。网页此前用集合去重，统计模块还将重复栏位映射到最后一只动物。现在日志和收益使用相同的逐项匹配。隔离回归中，13 号栏的两笔回执均以首只占栏动物单价 60 计价，另一只同名动物单价 70；日志按首次出现顺序汇总为「[绵羊]×3 [金钻羊]×1」，附经验 7、金币 190、金钻 10。普通金币和金钻分别按各物种价计算，经验只记一次；批量请求的固定表单也通过回归。这些金额是客户端统计，实际库存和到账仍需现场核对。[原版回执](../_decomp/functions/0x6e2554.c#L388) · [原版栏位查找](../_decomp/functions/0x69f1d8.c) · [收益回归](../web/backend/test/ranch-daily.test.mjs) · [批量派发回归](../web/backend/test/ranch-harvest.test.mjs)

**回执混有未知栏位时的收获记账。** 原版在 `0x69f215` 用记录的无符号字节栏号与回执的整型栏号比较，269 无法匹配 13。查找失败返回空指针，`0x6e2eae` 随即解引用。该循环的异常清理入口为 `0x6e30ad`，外层异常分支 `0x6e4363–0x6e43a1` 记录错误并退出，跳过正常收获日志和今日统计写入。网页此前对 `[13,99,13]` 累计两只已知动物的收益，现遇到无法匹配的栏号便跳过整笔收益记账。待验用例覆盖未知栏位在首、中、末三处，以及下一份完整回执正常入账。此处依据客户端静态控制流，真实异常回执仍待现场核对。[原版查找](../_decomp/functions/0x69f1d8.c) · [原版计价](../_decomp/functions/0x6e2554.c#L399) · [收益用例](../web/backend/test/ranch-daily.test.mjs)

### 回执中的零售价与逐项补价

成熟收获、副产品收获和好友偷取分别在原版回执循环中检查该物种售价是否等于零。零价就读取仓库，之后才按币种和数量统计该行。仓库回包可同时改写其他物种的价格；已算完的行保留当时的金额。网页此前把有零值的价格当成已知价，整批回执共用最后一次报价，而且会在查价前排除金钻物种。现按行处理，已知金钻物种的零售价也可触发仓库读取。隔离用例给出两个金钻零价行，第一次仓库回包把另一普通动物的售价从 60 改为 90。普通动物在回执首尾各一只，两次仓库查询后，今日收获记 150 金币和 7 经验。[原版成熟动物](../_decomp/functions/0x6e2554.c#L409) · [仓库刷新售价](../_decomp/functions/0x6a4930.c#L226) · [网页回执回归](../web/backend/test/ranch-daily.test.mjs)

物种目录和报价回包的重复编号有不同效果。原版 `0x698d4c` 返回调用时目录中的首个匹配物种。初始化期间，`GetAnimals` 按 XML 顺序查找物种并写入报价，同编号的后续回包行会更新同一条记录。随后目录按等级交换排序。仓库类型 2 用原编号写副产品价，类型 3 将编号减 10000 后写成品价，两者都查找排序后的目录；类型 8 仅更新仓库条目。写价在读取库存数量之前发生，数量为零仍有效。专项回归覆盖目录排序前后命中不同记录、两行报价、零库存及类型 8 与动物编号相同的情况。[目录匹配](../_decomp/functions/0x698d4c.c) · [报价写入](../_decomp/functions/0x69804c.c#L375) · [仓库读价](../_decomp/functions/0x6a4930.c#L166) · [统计回归](../web/backend/test/ranch-daily.test.mjs)

原版按 `animals` 节点中的动物逐条读取目录。网页读取器原先遇到自闭合动物后紧跟带阶段子节点的动物时，会将两行合成一条。现回归验证 `31、32、31` 三条均保留，阶段秒数只归入 32 号，按编号查 31 号仍得到首条。用独立 XML 解析器对照仓库所附 `xml/animal.xml`，1588 个动物编号的数量和顺序全部一致。所附目录在修正前的条目数也为 1588，合并问题由混合写法的隔离用例复现。[原版目录读取](../_decomp/functions/0x69804c.c#L116) · [网页目录回归](../web/backend/test/ranch-daily.test.mjs)

## 金钻动物名称与智能罐头候选

装载目录时，原版检索窝棚字段中的“金钻”。命中后，`0x6982e4` 写物种标志，`0x698308–0x69830d` 把字面量 `(金钻)` 加在原动物名前。网页原先只写标志，按名称排除金钻的罐头巡检因此会将金钱龟、树蛙、蜂猴列入候选。现按原版登记动物名。用所附目录验证四种金钻动物都跳过巡检，同阶段的普通动物仍可进入；原名已含金钻的貔貅显示为“(金钻)金钻貔貅”。[原版目录处理](../_decomp/functions/0x69804c.c#L178) · [实际目录回归](../web/backend/test/ranch-shop.test.mjs)

## 普通窝棚的容量上限

原版 `0x6aac68` 和 `0x6aacec` 分别计算普通窝、棚空位，两者先调用 `0x43da8c` 取设施等级与 8 的较小值。网页此前用实际设施等级直接加二，九级以上会多算普通栏位。现在普通窝棚均在八级达到十个总栏位，金钻动物不占普通栏。科研仍读取实际设施等级。原版指令回放在窝、棚各占一栏的条件下分别验证 0、2、3、7、8、9、12 级，共 14 组；九级和十二级均返回九个剩余普通栏位。[原版窝](../_decomp/functions/0x6aac68.c) · [原版棚](../_decomp/functions/0x6aacec.c) · [取较小值](../_decomp/functions/0x43da8c.c) · [网页空位回归](../web/backend/test/ranch-harvest.test.mjs)

首页占栏计数从零开始。原版 `0x69d8a9` 按物种编号查目录；未找到时记录异常信息，只有匹配到物种的分支才按窝棚字段增加普通窝或棚的占用数。网页此前把缺少目录的动物默认算进普通窝，可能少算一个可补栏位置。现已修正，专项回归在窝、棚各养一只普通动物时，再加入一只金钻动物和一个未知编号，七种设施等级下的普通空位均保持原值。[原版首页解析](../_decomp/functions/0x69d728.c#L173) · [普通空位计算](../web/backend/src/workers/modules/ranchStock.ts) · [回归](../web/backend/test/ranch-harvest.test.mjs)

## 金钻会员栏位的有效时点

原版解析自家首页时，`0x6a5423` 和 `0x6a549f` 分别判断金钻窝、棚的会员资格，并将可用数写入牧场对象。会员有效要求牧场时钟严格早于到期时刻；窝需要至少一级会员，棚需要至少三级。网页现在按该次有效首页被接收时的牧场时钟计算容量。隔离回归中，一级会员在到期前一秒取得空窝首页，到期瞬间处理该首页时仍派发一次放养；到期瞬间重新取得的首页不再提供该会员栏位。徽章提供的栏位单独计算。[原版会员判断](../_decomp/functions/0x6b3fb0.c) · [金钻栏位回归](../web/backend/test/ranch-harvest.test.mjs)

## 「牧场养殖」插件概览与桌面栏位的区别

自家首页在 0x6a5557 把 items 交给原版建筑读取函数。传入对象时，分别取 3.lv 和 2.lv 写入棚、窝等级，缺少的键取零。网页普通补栏现按这个条件计算：有效时钟下收到空 items，空窝可用一栏，空棚为零；只提供一级棚时，空棚可用三栏。旧网页快照提供的 woNum、peNum 或 woMax、peMax 继续用于兼容。回放同一牧场对象在 0x6a5541 至 0x6a555c 的连续读取：先写入窝四级、棚七级，下一份省略 items 时两级保留；传入只含三级棚的对象后变为窝零级、棚三级，再次省略时保留，空对象则清零。网页现在按当前授权记住两级，在有效首页完全省略该键时供补栏和科研使用；清除授权后不沿用。同一对象上连续回放显式 JSON null、八级窝和六级棚、null、缺键、空对象、null，等级依次为（2，3）、（8，6）、（2，3）、（2，3）、（0，0）、（2，3）。网页现按此处理 null，空栏时可用窝三栏、棚五栏，下一份缺键首页仍沿用两级。另在相同入口传入数组（含下标 2 的等级对象）、布尔值和字符串，窝棚均读为二、三级。补栏和科研现共用这一读取逻辑。已启用普通升级时，空对象对应两笔零级报价，只含四级窝时分别按四级和零级报价，数组、布尔值、字符串及 null 则按二、三级报价。[报价请求回归](../web/backend/test/ranch-research.test.mjs) · [十组原版连续读取](../tools/qqhelper-ranch-friend-enter-activity-replay.py) · [原版建筑读取](../_decomp/functions/0x69e408.c) · [补栏回归](../web/backend/test/ranch-harvest.test.mjs)

直接对原版窝、棚两个空位例程分别输入 0 至 9 级，搭配占用 0、2、5、10、11 栏，共 100 个返回值。空窝容量依次为 1、2、3、5、6、7、8、9、10、10，空棚为 0、3、4、5、6、7、8、9、10、10。正常满栏时两者均返回零。超容时原版有异常返回值：一、二级窝可返回负数，非零级棚可返回 2147483647。网页在这类快照中将可补数量归零。已用相同的 50 组等级与占用组合覆盖网页的两栏结果；原版自家刷新判断在 0x6abdbb 检查棚空位是否为正，再读取 PeAnimal；开启时写「触发自家刷新」日志并将结果置一。自动训练在 0x6aab0b 使用同一正值条件决定是否继续等待补栏。网页已对齐这两个判断：一级棚三只时视为满栏，四只且启用棚补栏时重查。网页实际购崽和放养仍以可容纳数量为限；异常棚状态下的原版采购数量与服务器处理仍待验收。[原版窝](../_decomp/functions/0x6aac68.c#L30) · [原版棚](../_decomp/functions/0x6aacec.c) · [网页容量回归](../web/backend/test/ranch-harvest.test.mjs)

原版自家批次在 `0x6a2135` 保存棚空位返回值，两处购崽调用在 `0x6a2bb2`、`0x6a2d1f` 从同一位置取剩余空位。若进入指定在售幼崽的购买分支且未先放养，超容时 `2147483647` 会原样传入 `BuyAnimal` 的数量字段。网页识别超容并重读首页，可购买数量仍为零。该分支未向服务器发请求，实际拒绝、截断或扣减仍待现场记录。[REA 自家补栏字节](evidence/QQHelper_1547_Ranch_Ordinary_Stock_Quantity.json) · [原版购崽表单](../_decomp/functions/0x6a0e04.c#L67)

一级棚的训练等待分支另以 2、3、4 只占栏和补栏开关两种状态交叉回放。开启时，2 只和 4 只均回到等待循环，3 只结束等待；关闭时三组均结束等待。隔离工作器从 4 只开始，首拍没有请求；本地显示 3 只但回读仍为 4 只时，仅发一次首页查询。下次本地与回读均为 3 只时，才捐赠新首页的 4 号栏并继续训练，整个样本未购崽。[原版等待分支回放](../tools/qqhelper-ranch-can-clock-replay.py) · [自动训练请求顺序](../web/backend/test/ranch-training-menu.test.mjs)

网页番茄牧场插件自动养殖时按插件容量表计算普通窝棚的空位；概览返回普通窝棚的等级。概览中的「金窝位」「金棚位」显示总容量；插件算图鉴加位时要求章节大于一，或章节等于一且图鉴进度等于六。桌面首页在章节未超过一时只检查进度是否等于六。普通窝一级时，插件容量表给三栏，桌面例程给两栏。插件入口、设置与原包对跑有独立回归，这些差异归入网页扩展。[插件概览返回字段](../web/backend/src/shark/pasture/aquaculture.js#L1036) · [养殖空位计算](../web/backend/src/shark/pasture/aquaculture.js#L174) · [插件容量表](../web/backend/src/shark/pasture/tables.ts#L2) · [桌面普通容量](../_decomp/functions/0x6aac68.c#L30)

该插件还提供按 XML 名称查询物种的接口。网页主目录为四种金钻动物补上桌面显示前缀后，插件按原名查询会失配。现让插件读取 XML 原名，主目录继续使用桌面名称。隔离回归用金钱龟、金钻貔貅、树蛙、蜂猴分别验证插件名称检索及按金钻物种编号取名。[插件名称回归](../web/backend/test/shark-pasture.test.mjs) · [桌面罐头候选回归](../web/backend/test/ranch-shop.test.mjs)

## 科研槽的首页刷新、收取和随机选择

科研提示由动作和回执共同决定。原版开始科研时用所选物种的目录名称拼出「开始科研 [动物名]」；收取成功时只按窝、棚选择固定文字「收获所有窝内科研动物」或「收获所有棚内科研动物」。每笔收取请求仍提交当前槽序号，回读后再检查下一槽。原版按完整 64 位整数判断 `ecode`，有效回包对象缺少该字段时读为零。网页回归核对了两种收取提示、开始提示、同槽回读去重，以及十进制 -11007 和文本「-$2aff」触发同一条金币不足日志。[原版科研回执](../_decomp/functions/0x6a91c8.c#L210) · [科研回归](../web/backend/test/ranch-research.test.mjs)

主窗体科研列表（窗体字段 +0x510）有「编号、动物名称、等级、科研计时」四列。内部记录保存服务器 index，但 `0x76502d–0x765051` 取行序加一填编号。空槽名称为「空位」、等级留空；已占槽读取物种当前等级，负数显示「未知」。计时器 `0x75bb66–0x75bc14` 对未来时点显示时分秒，到期时显示「科研完毕」。勾选「显示成熟时间」后改用绝对时间，与飞鸟页共用该开关。隔离浏览器以重复的服务端编号验证连续行号、空槽、未知等级、排序、到期等号及切页时的时间模式。[原版窗体列](QQHelper_1547_UI_Inventory.md#tmain) · [内部记录](../_decomp/functions/0x6a8ae4.c#L128) · [浏览器回归](../web/frontend/test/ranch-bird-table.mjs)

维护计时器在 `0x6abc9e–0x6abcf7` 遍历已保存的科研槽，只要动物编号为正且结束时刻已到，就触发首页刷新。读取首页后，窝、棚的实际收取仍检查槽序号小于建筑等级减八。网页此前把收取的等级限制也用于刷新，因而会漏掉已到期的记录。新回归覆盖九级窝的第二个槽触发刷新，以及重新读取后只收取已开放的槽。原版 JSON 访问器对缺少的结束时间和明确零值均返回零，随后按 Unix 时间换算，已占且已开放的槽进入到期处理。物种和内部编号保存低 32 位；棚的内部编号再加窝槽总数，操作仍使用各自数组内从零开始的序号。回放和隔离 CGI 测试核对了原始编号 9007199254740993、物种文本「+$10000044c」及跨 32 位的结束时间 4294967297。原版计时指令回放覆盖零时间、到期前一秒、到期等号、高序号与空槽。[原版首页解析与收取](../_decomp/functions/0x6a8ae4.c#L150) · [刷新回归](../web/backend/test/ranch-harvest.test.mjs) · [科研回归](../web/backend/test/ranch-research.test.mjs)

原版随机科研先从候选编号中抽取，再按编号重新查找物种，复核科研资格和建筑等级。网页已对齐第二次查找。附带目录的 1588 个物种编号互不重复，科研字段为 1 的有 29 条，为 0 的有 1455 条；重复编号通过隔离样本核对。若首条同编号记录未获科研资格或超过建筑等级，后续同编号记录被抽到也不会发起科研。[原版随机与复核](../_decomp/functions/0x6a91c8.c) · [物种编号查找](../_decomp/functions/0x698d4c.c)

科研开始回包的 `ecode=-11007` 调用牧场共用的资金恢复例程。若本次授权的出售标记尚未置位，先排入出售任务，当前批次仍可尝试下一空槽。若出售已排过，则设置牧场暂停，跳过剩余空槽，仍允许当前批次收取到期动物并回读首页。收取回执仅在 `ecode=0` 时记录成功。隔离工作器验证连续两次开槽返回余额不足后，出售只排一次，第三个已到期的槽仍收到收取和首页回读。HTTP 503 即使带相同业务码也不会触发恢复。[原版科研回执](../_decomp/functions/0x6a91c8.c#L219) · [资金恢复入口](../_decomp/functions/0x6b7c94.c) · [工作器回归](../web/backend/test/ranch-harvest.test.mjs)

原版指令回放另核对 10 组业务码比较和 4 次资金恢复调用：有农场对象时，第一次依次投递两项牧场和三项农场任务；无农场对象时仅投递两项牧场任务。第二次都只写暂停标记并投递暂停消息。回放截获投递，未执行出售。[可复跑的原版指令验证](../tools/qqhelper-ranch-research-recovery-replay.py)

## 普通窝棚升级的报价与回执

升级提交后，原版在 `0x6e3c29` 和 `0x6e3c32` 依次核对回执中 `code` 的高、低两部分。四份回执都带普通业务码 `ecode=-7`：`code=1` 和文本「+$1」把窝三级、棚六级更新为窝四级、棚七级；`code=0` 和 `4294967297` 保留原等级。网页现将同一确认结果用于本批棚报价、账号缓存和升级日志。此前有效回执会漏记窝升级，后续首页缺少建筑时仍沿用三级窝。[原版回执分支](../_decomp/functions/0x6e2554.c#L1114) · [指令回放](../tools/qqhelper-ranch-house-quote-replay.py) · [等级回归](../web/backend/test/ranch-atlas.test.mjs) · [日志与报价回归](../web/backend/test/ranch-research.test.mjs)

窝、棚各用十份报价回放原版解析和判断指令，停在提交升级调用之前或跳过升级的分支。报价与余额同为 9007199254740995、等级恰好达标且没有冷却时，两栏均进入提交分支；多一金币、差一级、价格为零或负数、冷却字段为非空文本「0」时均跳过。带普通业务码 `ecode=-7` 的已解码报价仍按等级、价格和冷却判断。网页此前会丢弃这份报价。隔离 HTTP 回归另外确认，状态 206、503 或要求重新登录的回包均不会触发升级。[原版报价分支](../_decomp/functions/0x6a6fa4.c#L81) · [两栏指令回放](../tools/qqhelper-ranch-house-quote-replay.py) · [工作器请求回归](../web/backend/test/ranch-research.test.mjs)

原版在升级成功时立即把回执的 `3.lv` 写入当前窝等级、`2.lv` 写入棚等级。网页此前仅在当前批次使用新等级，随后首页省略 `items` 时又恢复旧等级。隔离工作器从窝三级、棚六级开始，收到成功回执后变为窝四级、棚七级。随后三次首页均省略建筑字段，后两笔升级均遭拒绝；三次窝报价分别提交三级、四级、四级，拒绝回执中的零值没有覆盖已确认的等级。[原版等级回写](../_decomp/functions/0x6e2554.c#L1123) · [连续报价回归](../web/backend/test/ranch-atlas.test.mjs)

原版查询窝、棚升级费用后，以完整的有符号 64 位整数比较报价、当前牧场余额及等级门槛。网页现在从牧场钱包读取精确余额，报价也从原始 JSON 保留整数精度。隔离回归中，余额和窝报价都是 9007199254740995 金币，窝提交一次升级；棚报价多一金币，仅查询。这两笔报价转换为 JavaScript 普通数值后相等。[原版报价比较](../_decomp/functions/0x6a6fa4.c#L82) · [账号钱包与实际派发回归](../web/backend/test/ranch-atlas.test.mjs)

窝、棚在报价通过等级和余额检查后，都用 JSON 布尔访问器读取 `iscdtime`。原版回放中，布尔 false、数值 0、空字符串和 null 的结果为 0；非空字符串「0」和「false」、数值 0.1、布尔 true、数组及对象均为 1。后者会阻止升级。网页此前把两种非空字符串当作可以升级，已改正。隔离回归验证两者都只查询报价，空字符串则提交升级，随后回读首页。[原版冷却检查](../_decomp/functions/0x6a6fa4.c#L93) · [窝棚报价回归](../web/backend/test/ranch-research.test.mjs)

原版先查询窝的报价，再查询棚。每次报价返回后，分别读取牧场对象中的当前等级和金币。正报价等于余额时允许升级，比较用的是牧场本地余额。普通图鉴奖励会增加这笔余额，购崽读取的共享余额另计。网页此前在请求前从旧首页固定了等级和金币。隔离回归中，首页金币为 2000，领取图鉴奖励后为 3000，首笔报价返回时经验从 590 增至 600，牧场升到二级。需要二级和 3000 金币的窝发出升级请求，需要 3001 金币的棚只查询报价。[原版报价分支](../_decomp/functions/0x6a6fa4.c) · [工作器回归](../web/backend/test/ranch-atlas.test.mjs)

窝升级回执确认成功时，原版把 `2.lv` 写到棚等级、`3.lv` 写到窝等级。首页的同名字段采用另一种对应关系。网页在本批后续棚报价中使用回执更新后的等级，二者处理完再回读首页。回归覆盖棚等级从 6 更新到 8 后跳过普通升级、科研升级按 8 查询，以及窝升级被拒后仍按 6 查询。原版指令另核对了 12 组余额比较及两次等级写入；余额样本包含跨 32 位边界的值。[升级回执](../_decomp/functions/0x6e2554.c#L1114) · [首页等级](../_decomp/functions/0x69e408.c) · [窝棚顺序回归](../web/backend/test/ranch-research.test.mjs)

原版 JSON 访问器将 `2.lv` 作为嵌套路径。回放时，只有字面键 `"2.lv":8` 得到 0；嵌套等级为 6 时，即使同一对象还带字面键 8，仍得到 6。网页在成功回执上使用嵌套值的低 32 位，缺失按零写入。隔离回归验证了窝升级后棚按 0 或 8 重新报价，以及失败时保留原等级 6。[原版回执](../_decomp/functions/0x6e2554.c#L1114) · [窝棚顺序回归](../web/backend/test/ranch-research.test.mjs)

升级成功日志取回执 `money` 的低 32 位，按有符号十进制拼到“升级窝等级成功 金币”或“升级棚等级成功 金币”之后。原版访问器对缺失金额返回零，网页也显示“金币0”。隔离回归中两笔报价均为 50000 金币，窝回执的原始数值 9007203549708286 显示为 -2，棚仍以原余额提交。这个日志金额不会改写本地牧场钱包。[原版回执](../_decomp/functions/0x6e2554.c#L1114) · [有符号转换](../_decomp/functions/0x40d05c.c) · [日志回归](../web/backend/test/ranch-research.test.mjs)

## 目录排序对图鉴和科研的影响

REA 读取了 `0x697f5c` 开始的 66 字节，其中包含两条目录记录的等级比较和进入交换的分支。对照解包镜像回放四种排列，确认在售标记随记录移动，并核对排序前后两次按编号查找的结果。[REA 字节记录](evidence/QQHelper_1547_Ranch_Catalog_Order.json)

原版在报价装载后调用 `0x697efc`。每当后面的动物等级更高，就交换两条完整的物种记录，报价、在售标记和图鉴状态随记录移动。随后收获历史按排序后的首个同编号物种更新。普通图鉴仍逐条统计系列成员，同编号的另一记录可以继续未点亮。隔离用例中，低等级记录获得报价，高等级记录得到 10 次收获：商店只显示低等级记录的零星，高等级记录以非在售门槛得到三星，只有高等级记录所属系列达到领奖条件。仓库能为后续收获匹配的记录补入独立售价。[目录交换](../_decomp/functions/0x697efc.c) · [原版历史处理](../_decomp/functions/0x6ac0fc.c#L93) · [目录顺序指令回放](../tools/qqhelper-ranch-catalog-order-replay.py)

科研名单也是先排序整张目录，再按窝棚、科研资格、建筑等级和经验动物标记筛选。交换可能改变同等级动物之间的顺序。用附带的 1588 个物种和十三级设施核对，窝的 12 个候选中有 8 个位置不同于 XML 顺序，棚的 15 个中有 13 个位置不同。随机抽取保留原有未满三星权重。游戏配置以 XML 原名查询的插件继续使用它自己的目录接口。[科研候选](../_decomp/functions/0x6a91c8.c) · [图鉴回归](../web/backend/test/ranch-atlas.test.mjs) · [随机科研回归](../web/backend/test/ranch-research.test.mjs)

## 幼崽每小时收益和自动补栏排行

**指定在售幼崽的购买入口。** 原版在 `0x6a2799–0x6a27b5` 和 `0x6a2b9f–0x6a2bbb` 只检查指定物种的在售位，再将剩余空位交给购崽入口。等级与金钻余额由回执路径处理；黄钻资格仍在购崽入口发包前检查。在售位也允许使用指定物种的本机锁定库存。网页现为指定选种读取在售目录，等级、黄钻和金钻余额的候选筛选继续用于自动排行。待验用例覆盖等级不足和金钻不足时先用指定库存，再尝试按原数量与单只购买；另覆盖非黄钻账号可放养已有库存，但不会提交该物种的购买请求。[原版在售位](../_decomp/functions/0x6990a0.c) · [原版库存判断](../_decomp/functions/0x6a6394.c) · [原版购崽入口](../_decomp/functions/0x6a0e04.c) · [工作器补栏用例](../web/backend/test/ranch-harvest.test.mjs)

原版购崽入口遇到黄钻资格不足时，在 `0x6a0eac` 写入 `0x6a1214` 的说明，随后经 `0x766628` 投递牧场退登确认消息 `0x802`。网页补栏在同一条件下写日志，在牧场页显示继续工作和确认停止入口。确认只停止牧场，警告随牧场停止或授权更换清除。待验用例涵盖计时器触发、继续工作、旧警告作废、只停止牧场，以及浏览器的两种确认请求。[原版购崽入口](../_decomp/functions/0x6a0e04.c#L76) · [原版消息投递](../_decomp/functions/0x766628.c) · [工作器用例](../web/backend/test/ranch-harvest.test.mjs) · [浏览器用例](../web/frontend/test/ranch-gold-balance.mjs)

**补栏后的背包和首页回读。** 原版窝、棚购崽入口返回后，分别在 `0x6a27bf`、`0x6a2bc0` 置本轮操作位，无需读取购崽函数的返回值。普通放养也在调用后置位。本轮操作位触发 `0x6a2ed3` 读背包，工作状态允许时由 `0x6a5761–0x6a577d` 一秒后重读自家首页。网页现在把补栏尝试与成交确认分开。拒绝、未知结果，以及触发停止确认的黄钻资格不足均进入回读，授权或工作许可失效时结束旧批次。只有明确成交才写成功日志。待验用例核对不变快照下一次读取不会重发、回读发现已有一栏动物时只按实际剩余一栏续轮，以及写入在途时许可失效。服务端对超时订单的实际结算仍待实号核对。[REA 普通补栏调用](evidence/QQHelper_1547_Ranch_Ordinary_Stock_Quantity.json) · [REA 批末回读](evidence/QQHelper_1547_Ranch_Stock_Readback.json) · [工作器回归](../web/backend/test/ranch-harvest.test.mjs)

**最后一个窝位备栏。** 原版 `0x6a2e25` 尝试放养肉鸡或 `0x6a2e4d` 尝试购入一只后，均进入 `0x6a2e52`；任务投递在 `0x6a2e6a`，随后置本轮操作位。网页此前会在备栏回执未确认时停止当天自动训练。现在备栏尝试结束后进入自动训练的补栏等待，并回读背包与首页。到等待时点仍有普通空位时继续等待，不立即开始捐赠。待验场景覆盖购崽缺少确认字段和放养被拒，均检查一次备栏请求、一次批末回读及已进入等待。[REA 训练任务投递](evidence/QQHelper_1547_Ranch_Stock_Readback.json) · [备栏回归](../web/backend/test/ranch-training-menu.test.mjs)

物种报价的编号和黄钻标志使用不同的位宽。原版在 `0x6986e7` 取编号后把低 32 位交给目录查找；`0x6988be` 读取的完整整数等于 1 时才把物种 +0x4a 置位。同批后到的同号报价更新价格，未带黄钻标志的行会保留先前的置位。网页商店和补栏现按此生成候选。隔离回归中，两条报价均匹配 6010 号，黄钻账号看到后一条价格 215，普通账号看不到该物种。单独提供标志 4294967297 时普通账号可见。捐赠训练的羊价也按编号低位匹配。[原版报价读取](../_decomp/functions/0x69804c.c#L374) · [黄钻标志写入](../_decomp/functions/0x69804c.c#L459) · [商店回归](../web/backend/test/ranch-shop.test.mjs) · [训练回归](../web/backend/test/ranch-training-menu.test.mjs)

商店目录用同一个 JSON 整数访问器读取买价、成品售价、副产品售价、两种收获经验及产量，每项写入物种记录的低 32 位。对原版六个键地址回放，记录只有买价 200 时，其余五项均读为 0。网页原先因此将小时收益留空。现在某物种成熟需 8 小时、经历两次产出时，该样本的小时金币为 -25，小时经验为 1.25。第二组回放中，成品售价字符串「+$190」读为 400，副产品售价 24.5 读为 24，产量字符串「4294967299」存为 3。隔离商店回归核对了售价和两项收益。下单前的报价复核沿用现有流程。[原版目录赋值](../_decomp/functions/0x69804c.c#L385) · [商店回归](../web/backend/test/ranch-shop.test.mjs)

REA 读取了 `0x698950–0x6989ff` 的 176 字节，包括两次收益计算及其结果写入；指令回放运行前会核对解包镜像中的这段机器码。[REA 字节记录](evidence/QQHelper_1547_Ranch_Hourly_Rates.json)

原版完成目录排序后，仅为在售普通动物计算每小时金币和经验，分别写入物种记录 +0x58 与 +0x60。窗体和自动排行读取已经登记的数值。网页此前在每次收到新报价时重新计算，两种动物的收益顺序可以在同一授权内翻转。现在首次有效目录登记这两项收益。后续报价仍用于购买金额，成品售价由仓库同步，重新授权后再计算小时收益。隔离回归使窝的金币排行和棚的经验排行同时反转，实际补栏仍各购买首次排名靠前的物种。[原版目录计算](../_decomp/functions/0x69804c.c#L478) · [金币排行](../_decomp/functions/0x6a1954.c) · [经验排行](../_decomp/functions/0x6a1ae8.c) · [补栏回归](../web/backend/test/ranch-harvest.test.mjs)

两种排行均要求候选每小时收益严格大于当前最佳值。原版先作 32 位有符号整数运算，再用 x87 扩展精度计算时长和每小时收益，最后存为双精度数。净收益 15、成熟 30000 秒和净收益 18、成熟 36000 秒的两个候选都得到每小时 1.8，保留原目录中靠前的一只。先按网页双精度计算小时数会将第一只算为 1.7999999999999998。九组原版指令覆盖该同分、整数溢出、金钻与下架分支、扩展精度舍入边界。运行 `python tools/qqhelper-ranch-hourly-rates-replay.py --compare-web` 可另用固定种子的 12000 组金额和时长，逐位核对两项网页结果。[原版指令回放](../tools/qqhelper-ranch-hourly-rates-replay.py) · [网页计算](../web/backend/src/workers/modules/ranchHourlyRates.ts) · [商店回归](../web/backend/test/ranch-shop.test.mjs)

窝、棚商店填表时用 `0.0000` 格式显示两个小时收益，自动排行仍使用完整数值。隔离浏览器验证了 1.80001 与 1.80004 都显示为 1.8000，点击「金钱/小时」后两个等文本行保持顺序；1500.5 显示为 1500.5000。[原版商店填表](../_decomp/functions/0x694a5c.c#L126) · [网页表格回归](../web/frontend/test/ranch-shop-hourly.mjs)

## 商店与今日统计使用的仓库售价

原版幼崽商店填入的成品售价取自物种记录 +0x1c，成熟动物收获也从这里取价。仓库类型 3 在 `0x6a4cf4` 改写此字段，类型 2 在 `0x6a4b50` 改写副产品价 +0x20。网页现在以首次有效目录登记售价，以成功的仓库回包逐行更新；刷新幼崽购价不会盖掉这两个字段。隔离商店回放将幼崽购价从 50 改为 60，初始成品售价仍为 90；收到仓库同一物种的两条记录后，成品售价变为最后一条的 63，即使库存数是零。售价明确为零会显示零，HTTP 503 或回包缺行会保留上次有效值。重复编号分别命中报价行和收获行的情形亦已核对。[原版商店取价](../_decomp/functions/0x694a5c.c#L121) · [REA 仓库写价记录](evidence/QQHelper_1547_Ranch_Storage_Price.json) · [商店回归](../web/backend/test/ranch-atlas.test.mjs)

统计按当前授权与该物种的仓库售价估值。原版先用 32 位有符号数计算单个收获或偷取回执的金额，再将其符号扩展后加到当日累计。指令回放验证了价格字段互不覆盖、单批金额回绕及跨 32 位的日累计。另一项工作器回归在仓库读取途中切换授权，新授权按 63 独立计价，旧授权下迟到的 900 和旧批次经验均未入账。此处核实的是客户端统计；实际出售所得仍以交易回执为准。[原版仓库及计价回放](../tools/qqhelper-ranch-storage-price-replay.py) · [收益与切换授权回归](../web/backend/test/ranch-daily.test.mjs)

## 牧场仓库选中行的总价

原版与网页工作器共用 6 份原始 JSON 文本，保留未加引号的大整数。原版回放保留解析器、字段访问器和成功日志判断，跳过中间的日志拼接。网页分别从仓库和幼崽背包的逐项、全部出售入口接收相同回执，24 个成功或拒绝判断均与原版一致。例如，收到 `ecode=0.5, money=4294967296, goldDiamond=7` 时，动作 56 逐项出售副产品和动作 70 逐项售崽进入成功分支，动作 57 全售副产品和动作 71 全收幼崽均进入拒绝分支。回放和工作器测试均在离线环境执行，实际到账仍待现场核对。[共享回执与预期](../web/backend/test/support/ranch-sale-receipts.json) · [原版回放](../tools/qqhelper-ranch-sale-receipts-replay.py) · [仓库入口测试](../web/backend/test/ranch-storage.test.mjs) · [幼崽背包入口测试](../web/backend/test/ranch-cub-bag.test.mjs)

全部出售回执中的 `errorContent` 使用原版文本访问器。隔离回归在金币为零时分别返回未加引号的 9007199254740993 和 -0.5，网页窗口与日志均显示完整的「9007199254740993」和「-0」。[原版拒绝原因读取](../_decomp/functions/0x6e2554.c#L931) · [仓库回归](../web/backend/test/ranch-storage.test.mjs)

逐项出售有明确拒绝回执时，动作 56 将「卖出动物失败：」与 `errorContent` 的文本拼成一条日志。锁定回包也进入该日志处理入口 `0x6a65bd`。网页隔离回归连续处理三行，依次记录完整数字原因「9007199254740993」、锁定原因「已被锁定」以及下一行卖出 1 件便便的成功日志。[原版拒绝分支](../_decomp/functions/0x6e2554.c#L907) · [逐行回归](../web/backend/test/ranch-storage.test.mjs)

逐项出售副产品使用动作 56。成功日志读取同编号仓库记录的名称和本次提交数量，1506 号固定写「便便」。金币为零而金钻为正时，原版将金钻数复制到日志的金币栏，随后再追加金钻栏。网页回归中，回执仅有 7 金钻，日志为「卖出 [鸵鸟蛋] ×7 金币+7 金钻+7」，窗口成交摘要只计金钻 +7。库存 12 件的 1506 号只卖 3 件时，即使回包中的仓库名是别名，也记录「卖出 [便便] ×3 金币+27」。[原版名称、数量及金额拼接](../_decomp/functions/0x6e2554.c#L857) · [仓库回归](../web/backend/test/ranch-storage.test.mjs)

全部出售副产品的动作 57 在回执金币为正时记录「一键卖出成功 金币+金额」，金额不足 1 时取服务器的拒绝说明。网页在仓库回读前写入这条回执日志，窗口仍返回操作摘要。隔离回归验证了「没有可出售项」及「一键卖出成功 金币+20」两条日志。[原版动作 57](../_decomp/functions/0x6e2554.c#L921) · [仓库日志回归](../web/backend/test/ranch-storage.test.mjs)

原版处理单项出售和全部出售的回执时，按金额分支选择成功日志。网页此前遇到一般业务负码就跳过金额判断。隔离回归中，全部出售回包带 `ecode=-7` 和 18 金币，单项回包带 `errorCode=-9`、零金币和 3 金钻，两笔分别显示对应金额。回包若标为超时或要求重新登录，即使附带 18 金币也不会确认。此处只核验客户端回执处理。[原版金额分支](../_decomp/functions/0x6e2554.c#L907) · [隔离仓库回归](../web/backend/test/ranch-storage.test.mjs)

出售回执的金额与首页钱包使用不同位宽。单项出售在 `0x6e3709–0x6e3719` 取金币与金钻的有符号低 32 位，金币为零时才允许用正金钻确认；全部出售按金币低位大于零确认。网页现保留 JSON 整数原文再取低位。隔离仓库回包中，全部出售收到金币 9007199254740993 显示「金币 +1」；金币 4294967296 配正金钻无法确认全部出售，但同样金币配金钻 9007199254740999 可确认单项出售并显示「金钻 +7」。该金额来自客户端回执。[原版单项与全部出售回执](../_decomp/functions/0x6e2554.c#L877) · [仓库回归](../web/backend/test/ranch-storage.test.mjs)

原版仓库 `0x6940b4` 只遍历勾选的行，锁定状态不影响合计。`0x69414b` 以数量乘售价，随后的 `cdq` 将乘积的低 32 位解释为有符号整数，再累加到 64 位总数。网页此前直接用任意精度整数相乘，单行金额跨过 32 位边界时会显示不同的总价。现按原版逐行计算，结果以无千位分隔符的十进制显示。隔离浏览器验证单价 2147483647、数量 2 的行显示 -2；全选含一条锁定行与一条零库存行时，四行合计为 4294967292。取消勾选和反选后的金额也逐项核实。[原版累计与显示](../_decomp/functions/0x6940b4.c) · [四步指令回放](../tools/qqhelper-ranch-storage-price-replay.py) · [网页仓库回归](../web/frontend/test/ranch-storage-total.mjs)

## 牧场仓库列值和库存类别

原版填表时，锁字节为零写空串，有锁写 `√`。等级、数量与售价均由 `0x40d0a8` 转为十进制整数，填表结束的 `0x6e60a0` 按内容计算列宽。网页已移除牧场数量与售价的千位分隔符。隔离 Chrome 样本直接核对了数量 `12345`、售价 `2147483647` 和锁记号；锁列降序时锁定行排首，升序时排末，勾选仍在原行，合计保持 -2。[原版填表](../_decomp/functions/0x693a7c.c#L75) · [十进制转换](../_decomp/functions/0x40d05c.c) · [列宽计算](../_decomp/functions/0x6e60a0.c#L58) · [浏览器回归](../web/frontend/test/ranch-storage-total.mjs)

原版读取仓库时只接收类型 2、3、8。网页此前还接收缺少类型或类型为空的行，现已排除。成品行（类型 3）始终以 `cId - 10000` 查物种目录。类型 2 或 3 找不到目录时跳过写入并保留未覆盖的槽位。类型 8 的名称取自回包的 `cName`。[原版类型和编号分支](../_decomp/functions/0x6a4930.c#L158) · [仓库回包回归](../web/backend/test/ranch-storage.test.mjs)

## 牧场仓库同号库存与窗口锁记号

网页在单项出售请求尚未返回时允许保存设置。隔离回归先从「6/7/8」提交 7 号出售，随后将名单改为「9/7/6」、保留量改为 30、幼崽名单改为「72」。7 号的锁定回包抵达后，工作器和 SQLite 中的副产品名单都为「9/6」，新保留量和幼崽名单也都保留，出售只提交一次。[在途回包与设置保存回归](../web/backend/test/ranch-storage.test.mjs)

单项出售的名单移除条件在 `0x6a64e3–0x6a64f2` 直接搜索发送函数返回的原文，匹配字面文本「被锁定」。网页隔离测试中，HTTP 200 回包的 `direction` 含这三个字时移除该项；若 `errorContent` 通过 JSON Unicode 转义表示相同文字，窗口显示解码后的拒绝原因，出售名单仍保留该编号。[持久名单和错误提示回归](../web/backend/test/ranch-storage.test.mjs)

单项出售只有收到 HTTP 200 的锁定提示才可触发名单移除。之前非 200 正文虽被丢弃，网页仍会从诊断原文匹配「被锁定」，错误修改设置并继续提交。隔离回归选择 7、8 两项，首笔分别返回 503 和 206，两次均只提交 7 号，SQLite 名单保持「6/7/8」。随后 200 回包明确报告锁定，名单才改为「6/8」，另一账号仍保持原名单。[原版 HTTP 接收](../_decomp/functions/0x6cd3e4.c#L106) · [出售与持久化回归](../web/backend/test/ranch-storage.test.mjs)

三类库存都从 `lock` 键调用 JSON 接口偏移 `+0x2c`。原版解析器回放中，缺键、null、false、数值 0 和空字符串得到未锁定；非零数值、非空字符串、数组及对象得到已锁定。字符串 `"0"` 和 `"false"` 均显示锁记号。只有 `isLock` 时显示未锁定。网页已按这组结果读取锁定状态，并以三种库存各十二个样本检查表格数据与下一次锁定或解锁请求。[原版三个读取分支](../_decomp/functions/0x6a4930.c#L178) · [仓库回归](../web/backend/test/ranch-storage.test.mjs)

仓库读取器通过 JSON 接口偏移 `+0x34` 取 `price`、`lv` 和 `amount`，把低 32 位写入对应行。用原版解析器和仓库的三个键地址回放空对象及显式 null，三项均返回零。网页现保留缺数量的零库存行，缺售价或等级时也显示零。空仓库回包保留原有物种售价，仓库中已有该物种的成品行而缺售价时则把商店成品售价改为零。[原版读字段](../_decomp/functions/0x6a4930.c#L186) · [仓库回归](../web/backend/test/ranch-storage.test.mjs) · [商店回归](../web/backend/test/ranch-atlas.test.mjs)

原版在 `0x693f05` 检查当前行是否勾选，从该行的数据指针读取数量（+8）和商品编号（+0），在 `0x693f5e` 提交。锁按钮在 `0x69421e` 读取所选行当前显示的锁记号，提交后直接写回同一行。网页现可单独勾选同号库存，并保持排序后的选中状态。隔离回归使用两条编号 6 的库存，数量分别为 7 和 12。服务器回读换序后，只选 7 个的行提交 7 个；两行都选并再次确认，提交一次全部卖出。自动出售保留 2 个时逐行提交 5 个和 10 个。[原版指令证据](evidence/QQHelper_1547_Ranch_Storage_Selected_Rows.json) · [工作器回归](../web/backend/test/ranch-storage.test.mjs) · [浏览器回归](../web/frontend/test/ranch-storage-total.mjs)

窗口锁记号在锁定例程返回后翻转，确认数和库存缓存则取服务器回执。再次点击按当前窗口记号决定锁定方向。原版逐项出售从窗口行读取编号和数量，`0x6a649f–0x6a64c8` 将两者交给动作 0x38，数量为零也进入派发。网页牧场窗口按显示行提交。隔离样本中，窗口显示 7 个，后台库存变为 3 个，锁定只发一笔锁请求，卖出提交 7 个，随后回读显示 3 个。选中零库存行时提交 0。确认窗口中的全部行时只发一笔全部出售，再回读。没有携带窗口状态的旧接口仍在写前重读库存。真实服务端只收到商品编号和操作参数，同号请求在服务器端如何扣库存仍待现场回包核对。

**仓库和幼崽的锁定回执。** 两类窗口均以动作 `0x42` 在 `0x6a9ac3` 调用牧场发送器。第四份可解析回包按有符号 64 位 `code=1` 确认，`0x6a9c33` 在锁定例程内接住不可解码的结果，清理后返回窗口。幼崽在 `0x69348f` 或 `0x6934d5` 更新行记号，副产品在 `0x694258` 或 `0x6942a4` 更新，随后各自遍历下一行。网页仓库窗口现也可重试四次。两类窗口在非授权中断的末次失败后继续处理下一行，只有确认回包增加确认数。幼崽本机名单仍逐行先保存，再提交同步。待验用例覆盖 206、截断正文、末次超时带 `code=1`、仅低 32 位为 1 的回包，以及后续行继续办理。服务端锁变更待实号核对。[共用发送器](evidence/QQHelper_1547_Ranch_AutoSale_Retry.json) · [REA 锁定例程](evidence/QQHelper_1547_Ranch_Lock_Callback.json) · [仓库用例](../web/backend/test/ranch-storage.test.mjs) · [幼崽用例](../web/backend/test/ranch-cub-bag.test.mjs)

副产品自动出售在 `0x6ad765` 读取牧场对象 +0x100 仓库，`0x6ad858` 按行提交超量部分，任一行进入出售后才在 `0x6ad887` 回读一次。网页资金恢复任务现使用该授权的仓库记录。隔离回归中，仓库有 8 个、保留 5 个时提交 3 个；回读得到 5 个后，再次运行没有仓库请求。[仓库回读例程](../_decomp/functions/0x6a4930.c) · [资金恢复回归](../web/backend/test/ranch-bird-tree.test.mjs)

**出售的末次回包与回读。** 四种出售分别在 `0x6a64c8`、`0x6aa71f`、`0x6a89e2`、`0x6ada13` 进入同一发送器。无法解码、`errorType` 为「timeOut」或 64 位整数 `ecode=-10000` 时最多发送四次。`0x69ab68` 交回末次正文，四个调用方解码后分别进入动作回调。逐项出售副产品按金币或金钻确认，两种全部出售按正金币确认，逐项售崽按 `ecode` 的文本「0」确认。网页自动出售与窗口出售现按各自的业务字段处理第四次可解析回包。末次正文损坏或 HTTP 非 200 时仍无可确认的回包。自动出售在 `0x6ad85d` 和 `0x6adc49` 继续遍历，最后按是否进入过出售函数决定回读；网页遇到失效授权、重新登录或服务端冷却时停止旧批次。待验用例覆盖 206、损坏回包、JSON null、末次带金额或业务码的超时、逐行继续和库存回读。实际到账及扣库存需实号前后记录确认。[REA 重试](evidence/QQHelper_1547_Ranch_AutoSale_Retry.json) · [REA 末次正文复制](evidence/QQHelper_1547_Ranch_Sale_Final_Receipt.json) · [四个原版出售回调](../_decomp/functions/0x6e2554.c#L857) · [幼崽发送入口](../_decomp/functions/0x6a891c.c#L53) · [仓库用例](../web/backend/test/ranch-storage.test.mjs) · [幼崽用例](../web/backend/test/ranch-cub-bag.test.mjs)

**手动出售的超时与回读。** 原版仓库逐项在 `0x693f5e`、幼崽逐项在 `0x692b28` 的循环中调用同一出售助手。仓库全部出售在 `0x6aa71f` 以动作 57 进入共用发送函数，全部回收幼崽在 `0x6ada13` 以动作 71 进入。网页仓库与背包窗口的四个入口均沿用原版重试，仓库直接点击「全部卖出」也携带窗口操作标记。逐项出售耗尽重试后继续处理后续勾选行，界面汇报未确认项数，批末只回读一次同类库存。切换授权会中止重试、后续写入与回读。旧接口维持原有的单次提交。待验用例分别覆盖仓库首项耗尽重试而后续成交、两种全部出售入口重试、背包逐项重试和重试前切换授权。[仓库调用证据](evidence/QQHelper_1547_Ranch_Storage_Selected_Rows.json) · [原版全部回收](../_decomp/functions/0x6ad9b0.c) · [仓库用例](../web/backend/test/ranch-storage.test.mjs) · [幼崽用例](../web/backend/test/ranch-cub-bag.test.mjs) · [仓库窗口用例](../web/frontend/test/ranch-storage-total.mjs)

仓库按完整的 64 位整数识别类型 2、3、8。编号取 `cId`，数量、等级和售价取 `amount`、`lv` 和 `price`，四个字段均存低 32 位。用原版 JSON 访问器和仓库键地址回放，编号字符串 4294967302 读为 6，数量 3.5 读为 4，等级 2.5 读为 2，售价「+$19」读为 25。网页仓库与图鉴售价回写已使用相同的整数转换。数量低位为 -1 的行保留显示，自动出售时跳过。缺少可用正编号的行仍由网页过滤。类型 8 只读 `cName`，缺字段或 null 时名称为空，原版文本访问器对 1.5 返回「1」，对 false 返回「false」。八组名称样本已在隔离仓库验证。[原版仓库读字段](../_decomp/functions/0x6a4930.c#L107) · [类型 8 名称](../_decomp/functions/0x6a4930.c#L294) · [仓库和出售回归](../web/backend/test/ranch-storage.test.mjs)

**背包与仓库的回包入口。** `0x6a33ef` 的背包读取和 `0x6a4993` 的仓库读取均调用通用发送器。原版由 `0x69a8c0` 对不可解码、精确的 `timeOut` 和完整的 `ecode=-10000` 最多提交四次。发送结束后，库存装载器才通过 JSON 接口偏移 +0x90 取得数组。网页现在区分解码失败和已解码的非数组回包。非数组保留上一份有效库存，明确的空数组清空对应库存。HTTP 非 200 的正文不进入授权和库存判定。待验用例覆盖两类请求的四次尝试、标量一次返回、HTTP 206 中的伪授权错误、旧库存保留和空数组清空。仓库为空时，已写入物种目录的历史售价继续保留。[REA 仓库发送与装载](evidence/QQHelper_1547_Ranch_Storage_Admission.json) · [原版背包装载](../_decomp/functions/0x6a3384.c#L100) · [待验请求用例](../web/backend/test/cgi-frequency.test.mjs) · [待验库存用例](../web/backend/test/ranch-storage.test.mjs)

**特殊道具数字名称。** 类型 8 的 `cName` 在 `0x6a4ee4` 使用原版文本访问器。网页现从原始 JSON 数字复用同一文本规则，避免在显示前丢失长整数或科学计数文本。新增待验样本分别期望「9007199254740993」「1E-6」和「-0」。[原版名称读取](../_decomp/functions/0x6a4930.c#L294) · [待验名称用例](../web/backend/test/ranch-storage.test.mjs)

**仓库目录缺项与未覆盖的栏位。** 原版用符合类型的条目数预先定长。`0x406888` 保留新长度内的旧槽位，新增的部分清零。类型 2 和 3 缺目录时，在 `0x6a4b50`、`0x6a4cf4` 写物种售价时触发该行的异常处理。输入索引继续递增，写入索引只在成功完成条目时递增。随后按等级排列整个数组。网页现在按这个顺序保留未覆盖的旧行和新增的零值空槽。清空库存或更换账号授权后，旧数组随之清空。仓库窗口可按原版选中空槽并提交单项编号 0、数量 0，自动出售则继续按保存的名单和保留量筛选。待验用例覆盖冷启空槽、增减长度、排列后保留的旧行参与自动出售、空槽逐项出售及锁定。服务端对编号 0 的返回仍待实号核对。[REA 数组调整](evidence/QQHelper_1547_Ranch_Storage_Array_Resize.json) · [原版仓库数组](../_decomp/functions/0x6a4930.c#L123) · [原版窗口填表](../_decomp/functions/0x693a7c.c#L52) · [工作器用例](../web/backend/test/ranch-storage.test.mjs) · [窗口用例](../web/frontend/test/ranch-storage-total.mjs)

## 捐赠训练的同号幼崽

训练入口以 `0x6a6394` 检查是否存在任一正库存，再用 `0x6a5da8` 取排序后的首个同号行，按 32 位递减。网页此前把正数相加；现保留各行数量。隔离棚训练中，首行低 32 位为 0，后行有 1 只。首轮放养确认后，次轮继续放养；服务端拒绝时停止。首轮使用当前授权的有效背包；后续轮次若收到新的有效背包，则按新表判断。两轮各耗一只的隔离用例中，中间更新库存后，两轮都有放养请求，没有购崽或额外读背包。网页在缺少可靠初始库存时会主动读取背包，再决定是否下单。购后会回读库存，真实到账待验证。[训练入口](../_decomp/functions/0x764918.c#L76) · [正库存检查](../_decomp/functions/0x6a6394.c#L35) · [首行查找](../_decomp/functions/0x6a5da8.c#L34) · [训练回归](../web/backend/test/ranch-training-menu.test.mjs)

## 牧场原始回包的整数读取

原版整数解析器在 `0x40678e–0x4067e5` 逐位读取十进制数字，每次乘十前检查已累计的值。原版回放中，未加引号的 9007199254740999 完整读入，库存字段取低 32 位后为 7；9223372036854775808 读成负数，不能通过幼崽正库存门槛；18446744073709551615 读为 1844674407370955161，存入库存后为 -1717986919。网页此前在通用 JSON 解码时丢失低位。现从原始回包读取这些整数字面量，再按字段分别判断类型、查编号、计算售价和库存。模拟 CGI 使用原始 JSON 和回调包裹的 JSON，验证幼崽编号 31、库存 7、每只售价 3，以及 1 号罐头库存 3、减时 5。物种报价和收获历史也从原始整数读编号，隔离商店中两份回包正确匹配同一物种 101。[原版背包读取](../_decomp/functions/0x6a3384.c#L235) · [原始背包和工具目录回归](../web/backend/test/ranch-cub-bag.test.mjs) · [原始仓库回归](../web/backend/test/ranch-storage.test.mjs) · [报价和历史匹配](../web/backend/test/ranch-atlas.test.mjs)

整数边界回放用固定种子构造了 116 组正负十进制样本，107 组在原版解析器与逐位计算之间一致。其余 9 组的数字文本含符号超过 31 个字符，当前指令回放环境未能完成解析，原版对此类超长输入的处理仍待核验。已领系列名单的原始 JSON 数组也实测了未加引号的 9007199254740999，按低位匹配系列 7，此后名单暂缺该项时仍保留已领状态。[已领名单回归](../web/backend/test/ranch-atlas.test.mjs)

## 幼崽背包出售锁

「全部回收幼崽」成功时，原版动作 71 写入「一键回收幼崽成功 金币+金额」；金额不足 1 时取 `errorContent` 写拒绝日志。网页保留窗口的确认摘要，并将成功或明确的拒绝原因写入牧场日志。隔离回归逐条核对了 +80、+7 的成功日志及两条服务器拒绝说明。[原版日志](../_decomp/functions/0x6e2554.c#L1093) · [窗口与日志回归](../web/backend/test/ranch-cub-bag.test.mjs)

动作 70 的成功日志从回执读取名称 `name` 和数量文本 `num`，金币则按有符号低 32 位显示。手动与自动逐项售崽共用这条日志。隔离回归中请求售出一只，确认回包给出「绵羊」、数量「002」及 7 金币，日志为「回收幼崽 绵羊×002 金币+7」；同批未确认行没有回收成功日志。[原版日志拼接](../_decomp/functions/0x6e2554.c#L1063) · [背包回归](../web/backend/test/ranch-cub-bag.test.mjs)

半价回收回包带普通业务负码时，动作 71 的原版日志分支仍取 `money` 判断。网页隔离回归分别提交五次独立回收：`ecode=-7` 且金币为 12 时确认 +12；超时码、超时类型、要求重新登录及 HTTP 206 虽然均带同样金额，也未确认。五次操作各只提交一笔。[原版回收分支](../_decomp/functions/0x6e2554.c#L1093) · [背包回归](../web/backend/test/ranch-cub-bag.test.mjs)

半价全部回收走动作 71。原版读取 `money` 的有符号低 32 位，大于零时写成功日志，否则读取 `errorContent`。隔离回归中，未加引号的 9007199254740999 显示金币 +7，4294967295 按 -1 处理并显示服务器的拒绝说明，文本「+$100000000」按零处理。六份回包各只提交一次全部回收表单。[原版动作 71](../_decomp/functions/0x6e2554.c#L1093) · [半价回收回归](../web/backend/test/ranch-cub-bag.test.mjs)

逐项出售幼崽使用动作 70。原版 `0x6e3f99–0x6e3fbc` 按文本「0」核对 `ecode`，成功时按有符号低 32 位读取金币。隔离回归中，两栏各售一只，第一笔返回字符串「00」和 40 金币，第二笔返回数值 0.5 和未加引号的 9007199254740999 金币；工作器最终只确认第二笔，显示金币 +7。[原版逐项售崽](../_decomp/functions/0x6e2554.c#L1055) · [背包出售回归](../web/backend/test/ranch-cub-bag.test.mjs)

自动售崽在 `0x6adbbd–0x6adc4f` 逐行比较库存与保留量，严格超出且编号在名单时，将该行的数量减去保留量后交给 `0x6a891c`。该函数检查当前本机出售锁。回放保留 5 只时的四行库存，进入出售函数的参数依次为（31，3）、（32，6）、（31，7）；等于 5 的第四行跳过。本机另锁 32 号时，网页只有两笔 31 号请求。已进入出售函数的行即使全部被本机锁跳过，原版也置位批末背包回读。原版循环起始在 `0x6adb4e–0x6adb5c` 取牧场对象 +0xfc 的库存。网页工作器现从同一授权的最近有效背包开始，取得队列执行权后才读取缓存。新授权尚无库存、名单为空或数量未超限时均无请求。出售后若批末回读没有取得有效数组，网页保留窗口数据，下次出售前先补读。此失败恢复是网页行为。[原版锁检查](../_decomp/functions/0x6a891c.c#L53) · [自动售崽与保留量回归](../web/backend/test/ranch-cub-bag.test.mjs)

同一物种在背包中出现两行时，原版按当前表序检查勾选，读取该行的锁记号，在同一行写回相反记号。放养锁的检查和写回位于 `0x69324b–0x693309`，出售锁位于 `0x693413–0x6934f7`。网页现按勾选行传递各自的显示状态。同编号行可以分别显示锁定和解锁，直到刷新重建列表；本机名单按物种保存，最后处理的一行决定该编号的最终状态。工作器回归对两条 31 号依次发出出售锁定与解锁，放养锁仅写本机。隔离浏览器验证了只选一行时另一行的记号保留，以及两行同时反转后各自的显示结果。旧接口的编号集合仍按编号去重。[工作器回归](../web/backend/test/ranch-cub-bag.test.mjs) · [浏览器回归](../web/frontend/test/ranch-bag-cells.mjs)

原版窗口在确认出售后遍历勾选行，从每行的数据指针取编号和数量；出售入口按物种查询本机出售锁。网页窗口现按该顺序逐行提交，已显示的同号行可单独勾选，后台库存变化不会改写这次提交的数量。服务器锁仍由游戏端判定。隔离回归中，两条 31 号分别提交 7 和 3，中间带本机出售锁的 32 号跳过，随后只读一次背包。全部回收和空选确认也各回读一次；取消确认无请求。授权切换时停止剩余写入及回读。旧接口调用方继续使用读库存后限量出售的流程。真实服务端对同号或过量请求的扣减待现场验证。[原版窗口行遍历](../_decomp/functions/0x692b28.c#L44) · [本机出售锁](../_decomp/functions/0x6a891c.c#L53) · [工作器回归](../web/backend/test/ranch-cub-bag.test.mjs) · [浏览器回归](../web/frontend/test/ranch-bag-cells.mjs)

原版登录在 0x7672f6 读取 MCTool，道具目录的取得独立于智能喂食开关。幼崽填表读取物种记录的图鉴标志，罐头填表读取道具记录的名称及说明。网页现按同样时机获取目录；打开背包时即使尚缺历史或目录，也不会额外发起游戏查询。库存先于本次授权的第一份目录到达时，网页此前会在目录到达后追填旧行，并把罐头纳入巡检。现在只有下一次背包回读才绑定新目录。幼崽的点亮状态仍随历史更新。开窗和巡检的回归用例已按这一先后顺序更新，待统一运行。旧版合并背包接口仍可为本次响应补取元数据，补取结果不会改写已缓存的背包行。原版目录初始化把地址 0x698b78 的「(未点亮)」写入物种 +0x80，填表时比较地址 0x692ae8 的同一文本。网页对目录中已有的幼崽默认留空，取得正数收获历史后才显示勾。[初始图鉴标志](../_decomp/functions/0x69804c.c#L217) [目录请求](../_decomp/functions/0x6a811c.c#L76) · [幼崽图鉴字段](../_decomp/functions/0x6926fc.c#L101) · [罐头名称字段](../_decomp/functions/0x692c68.c#L67) · [开窗回归](../web/backend/test/ranch-cub-bag.test.mjs)

原版幼崽刷新在 `0x6926c4` 读取背包并调用幼崽填表；罐头刷新在 `0x6936cc` 读取背包，随后在 `0x6936d4` 调用罐头填表。网页现按按钮所属页刷新。原版两个按钮均只调用一次背包读取，再填当前表；即使本地缺图鉴历史或道具目录，网页也只发 MCGetBag。专项回归分别覆盖缓存缺失和已载入两种状态，确认按钮不会附带 MCMyHistory 或 MCTool 请求。隔离 Chrome 回归验证：罐头库存从 123456 变为 4 后，已选幼崽、排序及总价 24690000 均保留；再刷新幼崽得到空表，罐头仍显示 4。两次切页都没有读取请求。重新进入同一账号的背包时，网页按原版保留已填列表的页签、勾选与排序，只为仍为空的表请求当前授权的内存库存。首页初始化在 0x6a550c 读背包，随后在 0x6a5514 读副产品仓库。开窗等待已启动的预读；即使缓存为空也不另发游戏库存请求。显式刷新仍读取游戏背包。Chrome 回归验证了两表非空时重开零请求、幼崽表清空后重开只补幼崽、重新授权后清除窗口状态。工作器回归另验证空回包覆盖旧库存、失败回包保留上次结果、重新授权清空库存。[预读与授权回归](../web/backend/test/ranch-cub-bag.test.mjs) [原版打开窗口](../_decomp/functions/0x69360c.c#L30) · [幼崽刷新入口](../_decomp/functions/0x692698.c#L29) · [罐头填表](../_decomp/functions/0x692c68.c) · [浏览器回归](../web/frontend/test/ranch-bag-cells.mjs)

幼崽背包的「窝/棚」列取目录记录 +0x2c 的原文。随附目录中有两个「金钻窝」物种和两个「金钻棚」物种。网页此前将它们显示为普通窝棚，现保留目录文字，并按该文字排序。隔离浏览器验证了窝棚列、点亮列和两种锁列换列排序后勾选仍在原行；背包找不到物种且没有图鉴状态时，网页保留提示符「—」，并按其显示文字排序。[目录装载](../_decomp/functions/0x69804c.c#L174) · [原版填表](../_decomp/functions/0x6926fc.c#L75) · [目录样本回归](../web/backend/test/ranch-cub-bag.test.mjs) · [浏览器回归](../web/frontend/test/ranch-bag-cells.mjs)

牧场背包的幼崽和罐头数量、幼崽卖价均显示无分组符的整数。不卖、不养两列有锁时显示 `√`，无锁时留空；原版空说明也留空。隔离浏览器核对了单价 12345、库存 2000 的幼崽，勾选后合计 24690000；切换到罐头页后，库存显示 123456。[幼崽填表](../_decomp/functions/0x6926fc.c#L86) · [罐头填表](../_decomp/functions/0x692c68.c#L68) · [浏览器回归](../web/frontend/test/ranch-bag-cells.mjs)

原版先以完整的有符号 64 位整数检查 `type = 9`、`amount > 0`，再把 `tId` 和数量的低 32 位写入幼崽记录。网页背包显示、补栏、捐赠训练、金钻图鉴和自动售崽现在共用这套字段读取。缺少类型或只有 `cId/num/count` 的行不能提供幼崽库存。原版机器码回放覆盖五种类型、八种数量和五次记录写入。模拟回包中，原始数量 4294967299 写为 3，保留 1 只时仅提交 2 只；4294967296 写为 0，4294967295 写为 -1，这两行均未触发自动出售。[原版类型与数量检查](../_decomp/functions/0x6a3384.c#L227) · [原版可用库存查找](../_decomp/functions/0x6a6394.c#L35) · [背包和自动出售回归](../web/backend/test/ranch-cub-bag.test.mjs)

幼崽背包在 `0x6a385d` 压入 64 位除数 2，读取回包的 `price` 后在 `0x6a388a` 执行有符号整数除法，将商的低 32 位存为每只卖价。网页此前直接显示回包原价，现按此换算。回包价 25 时，每只卖价为 12，勾选 3 只的总价为 36；成交金币另取出售回执。[原版背包换算](../_decomp/functions/0x6a3384.c#L290) · [除法例程](../_decomp/functions/0x406420.c) · [背包回归](../web/backend/test/ranch-cub-bag.test.mjs)

幼崽等级由背包的 `lv` 决定。`0x6a37d0` 将 JSON 整数访问器结果的低 32 位写入背包行，再由 `0x6a3240` 排序。原版解析器回放验证：只有 `level` 或 `lv` 为空时读零，`4294967295` 写为 -1，数值 1.5 和 2.5 均读为 2。网页已去除背包展示等级对目录等级的回退，回归逐项核对十五种输入的等级及整表顺序。原版在 `0x6a3846` 把等级写回按编号查到的物种记录 +0x10。窝养和棚养商店均读取该字段，先按账号等级筛选，再填写等级列。网页已在当前账号的目录中逐行记录有效幼崽的等级。隔离回归中，同一物种先报 99 再报 2，商店从隐藏变为显示 2 级；零库存、非幼崽、空包及失败回包均保留上次等级。重新授权后恢复原始目录等级。窝、棚科研列表均以物种记录 +0x4c 的建筑要求决定入选，再取 +0x10 的当前物种等级，拼出「[等级级]动物名」。随机抽取后的复核也比较 +0x4c。网页科研选项已补上等级。隔离回归中，背包把窝动物改为 99 级，一级窝仍可研究该动物；棚动物改为 0 级，但要求二级棚，一级棚仍不显示它。[窝列表](../_decomp/functions/0x68fa14.c#L73) · [棚列表](../_decomp/functions/0x68f764.c#L73) · [科研派发复核](../_decomp/functions/0x6a91c8.c#L185) [窝养商店](../_decomp/functions/0x694a5c.c#L71) · [棚养商店](../_decomp/functions/0x694f28.c#L71) · [商店门槛回归](../web/backend/test/ranch-atlas.test.mjs) [背包字段读取和物种回写](../_decomp/functions/0x6a3384.c#L269) · [幼崽背包回归](../web/backend/test/ranch-cub-bag.test.mjs)

幼崽背包的类型 9 分支在 `0x6a3806` 将 JSON 布尔访问器对 `lock` 的结果写入记录。原版解析器回放中，字符串 `"false"` 和 `"0"` 都返回 1，数值 0 返回 0。网页用该字段显示背包锁记号。复核自动售崽入口后确认，决定是否提交出售的是本机 AnimalsSaleLock，服务端锁由出售回执判定。隔离用例中，仅带服务端锁的 31 号按行提交并收到拒绝；本机已锁的 32 号跳过，其余两笔收到确认。[原版背包读取](../_decomp/functions/0x6a3384.c#L277) · [背包与自动出售回归](../web/backend/test/ranch-cub-bag.test.mjs)

## 科研目标的显示与保存

原版 `0x692110` 在同一窗体初始化流程中依次填窝、棚科研名单。网页打开含科研设置的窗体时读取一次当前账号候选，切换页签沿用已加载的名单。在隔离 Chrome 中，从科研页切到大厅保存，失配窝目标写为 0；直接打开大厅并保存，失配棚目标也写为 0，有效窝目标保留。[原版窗体初始化](../_decomp/functions/0x692110.c#L21) · [浏览器回归](../web/frontend/test/ranch-research-options.mjs)

原版先加入编号 0 的「随机」，再加入当前窝或棚的合格动物。已保存编号未命中时选中第 0 项。保存处理在 `0x68b13e–0x68b1a7`（窝）及对应的棚分支读取当前下标；第 0 项写入数字 0，有效动物项写入物种编号。网页在候选列表成功加载后采用同样的回退，保存时提交配置字符串 `"0"`。隔离 Chrome 样本验证了打开和重载均未写入设置，点击保存只更改失配的窝目标，棚目标仍为 202。旧网页配置中的「不科研」继续保留其停用语义。[窝列表](../_decomp/functions/0x68fa14.c#L99) · [棚列表](../_decomp/functions/0x68f764.c#L99) · [浏览器回归](../web/frontend/test/ranch-research-options.mjs)

## 普通动物主页、排序与赶产计时

原版普通动物的相对计时调用 `0x6ccc0c`，从两个 Delphi 日期分别取整小时、整分钟和整秒，再减去高位单位，按 `%.2d:%.2d:%.2d` 输出。小时数跨天继续累计。网页以前直接减 Unix 毫秒，整秒边界有时会多显示一秒。普通动物快照现携带从该行读取时刻和剩余秒数计算的阶段日期，网页按同一日期差显示；旧快照仍能显示原有时间。浏览器用例覆盖 30 小时及已知的 7 秒阶段边界，待统一运行。[原版倒计时](../_decomp/functions/0x6ccc0c.c) · [浏览器用例](../web/frontend/test/ranch-animal-table.mjs)

**空栏之后的计时单元格。** 原版填表时清空各行的计时文字，空栏的行数据指针保持为零。计时器在 `0x75b6b2–0x75b6c3` 取行指针并复制 72 字节；遇到空指针时，异常处理出口位于整个普通动物循环之后，随后进入科研计时。因此新表中空栏之后的计时保持空白；排序若将原先刷新过的动物移到空栏后，它保留上次的文字。网页已按排序后的完整行序刷新，分页只影响可见行。倒计时模式对已到期的非正 Delphi 日期也沿用旧文字，绝对时间模式则清空该格。静态分支已核对，包含排序、切换显示模式和首页重建的 Chrome 用例待统一运行。[原版填表](../_decomp/functions/0x760284.c#L90) · [动物表实现](../web/frontend/src/components/RanchAnimalTable.tsx) · [浏览器用例](../web/frontend/test/ranch-animal-table.mjs)

原版 `AnimalList` 位于主窗体 +0x50c，五个表头共用点击与比较事件。填表时 `0x760387` 取行序加一显示编号，行数据另指向动物记录，菜单使用记录中的栏号。网页现按原始行序编号，收到新首页时重建列表。点击动物名称或右键可打开菜单。隔离 Chrome 中，两只同名羊的栏号为 7 和 14，二者之间有一行空位。按编号降序后，点击第 3 行的捐赠项仍提交栏号 14、物种 1501 和完整购买时间 9007199254740993；空位没有可用菜单。[原版窗体事件](QQHelper_1547_UI_Inventory.md#tmain) · [原版填表](../_decomp/functions/0x760284.c#L90) · [浏览器回归](../web/frontend/test/ranch-animal-table.mjs)

等级小于零时显示「未知」。生产次数显示「当前轮次/总轮次」。目录 `nextTime` 的第 4、5 项之和给出周期，总轮次取第 3 项除以周期向上取整。当前轮次初值为 1；除幼仔和生产期外，周期为正时，按生长时间减去前两项之和再除以周期，向上取整，最小为 1。回归样本的剩余产量为 987，生长时间 71 秒，周期 20 秒，从第 30 秒开始生产，因此本列显示 3/6。[目录换算](../_decomp/functions/0x697c50.c#L57) · [轮次写入](../_decomp/functions/0x69d728.c#L340) · [首页回归](../web/backend/test/ranch-training-menu.test.mjs)

计时器在 `0x75b69c–0x75ba47` 读取行记录内的下一阶段、阶段时点和饥饿标志。到期前显示时分秒，待产期转收获期追加「→收获期」，饥饿时先追加「→饥饿」。到期时该转换统一显示「收获期」。切换「显示成熟时间」后使用北京时间的绝对时刻，普通动物、科研、高级动物和飞鸟共用此开关。Chrome 回归核对了剩余八秒、到期等号、绝对时间，并确认切换显示模式保留排序。[网页列表](../web/frontend/src/components/RanchAnimalTable.tsx) · [普通动物浏览器回归](../web/frontend/test/ranch-animal-table.mjs) · [科研、饲养大厅与飞鸟回归](../web/frontend/test/ranch-bird-table.mjs)

普通动物列表原版另用颜色区分窝棚。`AnimalListCustomDrawItem` 在 `0x760e5b–0x760ec2` 检查记录的牧场日期严格介于 40000 与 60000 之间，再以目录建筑名是否包含「窝」选色。网页使用现有主题的靛色和绿色标记动物名称，并提供窝养或棚养的文字提示。四个边界样本验证了两个等号均不着色，向区间内移动一秒即着色。[日期与窝棚回归](../web/backend/test/ranch-training-menu.test.mjs)

## 捐赠菜单与训练选种

**训练使用本机锁定的幼崽。** 共用训练回调在 `0x7649dc–0x7649e6` 和 `0x764a52–0x764a5c` 分别把肉鸡 `1040`、羊 `1501` 同时作为库存编号与放养锁的豁免编号传给 `0x6a6394`。两参数相同会在 `0x6a6400` 跳过本机锁查询。最后一栏备栏也在 `0x6a2dfe–0x6a2e0d` 使用同一肉鸡编号。库存有余就直接放养，缺库存按训练入口的购买数量处理。网页已移除捐赠训练、每日自动训练和备栏路径上的本机放养锁拦截。背包的普通放养仍拒绝已锁幼崽，普通补栏的锁规则沿用其各自的原版入口。待验覆盖手动棚使用已有锁定库存、手动窝缺库存时采购、每日训练，以及备栏后的回读和等待。[REA 训练回调](evidence/QQHelper_1547_Ranch_Training_Lock.json) · [原版库存例程](../_decomp/functions/0x6a6394.c#L46) · [REA 训练备栏](evidence/QQHelper_1547_Ranch_Stock_Readback.json) · [训练回归](../web/backend/test/ranch-training-menu.test.mjs)

网页背包的手动放养和单项副产品锁定现分别在取得仓库队列、收到写入回执时复核授权。已确认的幼崽出售若在最后一次背包回读期间切换授权，窗口和旧接口均只返回会话变更提示。待运行用例覆盖旧放养回执报告授权过期、新授权不被注销、排队的锁定不发出，以及出售后回读跨授权。此处核对网页队列隔离；原账号的实际库存仍以服务端记录为准。[工作器实现](../web/backend/src/workers/scheduler.ts) · [授权交错用例](../web/backend/test/ranch-cub-bag.test.mjs)

自家首页在 `0x6a5340` 和 `0x6a5343` 分别写入累计经验的低位和高位。公共回执会把有符号经验增量加到这两个字段，等级函数仅读低 32 位。网页工作器已保留有符号 64 位累计值，计算等级和级内进度时才取低位。好友聊天资料继续读取工作器算出的牧场等级。跨 32 位进位、借位和有符号 64 位上界的用例已加入，待统一运行。[原版经验加法](../_decomp/functions/0x69e4c4.c#L24) · [等级读取](../_decomp/functions/0x69e650.c#L34) · [首页与回执用例](../web/backend/test/ranch-atlas.test.mjs)

**经验回执与等级门槛。** 原版公共回执在 `0x6e421a` 将本次有符号经验加到牧场账户，随后重算等级。商店列举幼崽时读取账户等级字段，训练在每轮入口检查是否达到三级。网页以前会忽略负经验，部分补栏和训练分支也会重新采用上次首页的等级。现已改为读取当前账号的等级，商店在报价返回后筛选商品。已补入一个待运行的回归场景：自家 590 经验，取得报价前增加 10 点，二级幼崽应显示；下一次报价前经验低位为 -1，该幼崽应隐藏。[经验加法](../_decomp/functions/0x69e4c4.c) · [回执收尾](../_decomp/functions/0x6e2554.c#L1353) · [商店等级比较](../_decomp/functions/0x694a5c.c#L72) · [训练入口](../_decomp/functions/0x764918.c#L36) · [商店场景](../web/backend/test/ranch-atlas.test.mjs)

网页在授权更新时关闭旧动物菜单，并丢弃已提交菜单操作随后返回的旧状态。离线 Chrome 让新旧授权使用同一个本地账号、栏号、物种和购买时间：切换后旧菜单消失，旧捐赠回执也没有覆盖当前牧场，重新打开菜单提交的新回执则正常显示。该验证覆盖网页界面状态，未连接游戏服务。[浏览器回归](../web/frontend/test/ranch-gold-balance.mjs)

购崽与放养各读取两次回执的 `addExp`。今日经验累计取整数访问器的有符号低 32 位，训练上限 `MCToday.FreshExp` 则取文本访问器与字面值「0」的比较结果。原版访问器回放中，数值 0.5 读作「0」，-0.5 读作「-0」，文本「00」仍为「00」。网页购崽、放养和操作计数现在共用同一上限判断。隔离测试中，0.5 结束本次训练，文本「00」允许按有效栏号续轮；下一笔捐赠是否计数取决于刚更新的上限。另用原始 JSON 验证两种回执的今日经验：1.5 和 2.5 均记 2，9007199254740995 记 3，4294967295 记 -1。[原版购崽处理](../_decomp/functions/0x6e2554.c#L240) · [原版放养处理](../_decomp/functions/0x6e2554.c#L1020) · [训练回归](../web/backend/test/ranch-training-menu.test.mjs) · [计数回归](../web/backend/test/ranch-operation-frequency.test.mjs) · [记账回归](../web/backend/test/ranch-daily.test.mjs)

**购崽与放养的经验处理入口。** 原版首次购崽的 `errorCode` 非负时进入经验处理。改购一只返回后先比较币种余额，再进入经验处理，即使改单回包仍带普通业务负码。放养的最终可解析回包也进入经验处理，`ecode=-11015` 转入补收并跳过该处理。两个经验分支都先用请求中的物种编号查目录，再读 `addExp`；目录缺项时跳过该笔经验。网页现在按各入口更新当前等级、今日经验和训练上限，购崽成交与放养成功继续按各自的回执条件确认。待验用例覆盖首次负码不入账、改单负码入账、余额检查先于入账、放养负码更新到限、缺目录和补收分支跳过经验。训练若因此收到已经到限的标志，会结束本轮，同时不记录未确认的放养。[REA 经验处理](evidence/QQHelper_1547_Ranch_Cub_Experience.json) · [原版购崽入口](../_decomp/functions/0x6a0e04.c#L86) · [原版放养入口](../_decomp/functions/0x6a6d04.c#L65) · [记账用例](../web/backend/test/ranch-daily.test.mjs) · [训练用例](../web/backend/test/ranch-training-menu.test.mjs)

放养回执和首页使用不同宽度的栏号。原版放养函数先保存上一轮目标，在 `0x6a6e18–0x6a6e80` 只取回执的第一只动物。其 `serial` 文本非空时，原版将整数的低 32 位写为下一轮目标。以旧目标 11 回放原版 JSON 解析和这段指令：原始数值 9007199254741251 写入 259，文本「+$109」写入 265，4294967295 写入 -1，4294967296 写入 0，空字符串保留 11。网页已改为按首行的有符号栏号进入下一轮：空文本沿用当前栏号，非正栏号使下一轮跳过开头的捐赠。回归样例覆盖 259、265、-1、0 和空文本，第二行另放入栏号 7。修改后的用例待统一运行。[原版放养回执](../_decomp/functions/0x6a6d04.c#L78) · [端到端训练回归](../web/backend/test/ranch-training-menu.test.mjs)

训练到达经验上限后，原版在 0x764b75 从本轮保存的栏号取清理目标。五组原始指令回放停在捐赠调用之前：关闭仅补栏训练时跳过清理；开启且指定窝养肉鸡 1040 时也跳过；其他三组均传入原栏号 12，包含完整编号为 4294968336 的情况。网页已移除同栏核验。放养到限或购崽后回读背包到限，都按设置决定是否捐赠本轮开始时保存的栏号。原栏 6、回执栏 7 及购崽后清理原栏 4 的回归样例已更新，待统一运行。清理日志仍按捐赠回执的低 32 位金币记账。[原版设置分支](../_decomp/functions/0x764918.c#L108) · [指令回放](../tools/qqhelper-ranch-can-clock-replay.py) · [清理回归](../web/backend/test/ranch-training-menu.test.mjs)

原版先结束续轮并写今日训练完成日志，再按设置捐赠原栏。`0x764b78` 调用捐赠后直接进入 `0x764b7d` 的主页回读，清理回执只影响该次捐赠的日志和收益。网页原先把未确认的清理当成整次训练失败；现在保留上限结果，另标出清理未确认，并回读首页。待验用例以放养经验到限、清理超时为输入，检查主页回读、当日上限和两条状态。[原版训练收尾](../_decomp/functions/0x764918.c#L96) · [原版捐赠回执处理](../_decomp/functions/0x6aa548.c#L56) · [清理状态用例](../web/backend/test/ranch-training-menu.test.mjs)

普通捐赠回执在 `0x6e3d17` 将 `money` 的低 32 位写入本次金币，零值直接退出，非零值以有符号整数写进「捐赠 [动物名] 金币+金额」日志。动物名由回执的 `cId` 查目录。今日其他金币在 `0x6e4311` 将这笔金额符号扩展后累加。原版 JSON 访问器与对应分支回放的五组结果为：9007199254740993 得 1，4294967296 得 0，4294967295 得 -1，文本「+$10」得 16，1.5 得 2。网页日志、今日统计和手动捐赠确认均按低 32 位非零金额处理。训练例程在共用发送器返回可解析回包后检查幼崽库存。普通负码配 16 金币时记录捐赠并继续放养，金额低位为零、空对象或可解析标量时仍读包，但不记捐赠成功。要求重新登录或重试后仍无可解析回包时结束本轮训练。这里核对的是客户端记账，实号钱包到账另待验收。[原版训练分支](../_decomp/functions/0x764918.c#L65) · [原版捐赠回执](../_decomp/functions/0x6e2554.c#L1252) · [菜单请求回归](../web/backend/test/ranch-training-menu.test.mjs) · [回执及记账回归](../web/backend/test/ranch-daily.test.mjs)

**捐赠发送与重试。** `0x6aa5c6–0x6aa5d3` 以动作 `0x5c` 进入牧场共用发送器。正文无法解析、精确文本 `timeOut` 或有符号 64 位 `ecode=-10000` 时最多提交四次，第二次起间隔一秒。HTTP 非 200 的正文不进入动作回执；普通业务拒绝可直接结束重试。原版动作回调接收发送器最终返回的正文，第四次仍超时但正文可解析时也会读取其中的金币。网页的普通捐赠、训练捐赠和最后清理现走同一入口，只将最终返回的回包交给记账与操作计数。授权更换或工作许可变化会停止重发。待验用例覆盖同栏与账号、混合 HTTP 和回包错误、第四次回包记账，以及中止时的回包丢弃。多次提交的实际扣减仍待实号核对。[REA 捐赠发送](evidence/QQHelper_1547_Ranch_Donation_Send.json) · [REA 共用重试](evidence/QQHelper_1547_Ranch_AutoSale_Retry.json) · [菜单请求用例](../web/backend/test/ranch-training-menu.test.mjs) · [记账用例](../web/backend/test/ranch-daily.test.mjs)

原版自动训练在 `0x6aaab7` 写入主窗体的训练标志，然后才等待普通窝棚补栏；手动训练在 `0x7648a9` 设置同一标志。回放 `PastureMenuPopup` 的原版指令，记录传给菜单启用方法的参数：查看好友、未选行时两项均停用；选中自家动物时两项均可用；训练标志置位后只停用「捐赠刷经验」。网页菜单和接口都检查训练状态。自动训练等待补栏及已提交捐赠的两段时间，重复训练均未发包。网页继续将同账号写操作串行执行；训练期间提交的普通捐赠排到队首后重读首页，栏内个体被替换时不提交捐赠。[原版弹出菜单](../_decomp/functions/0x764eb0.c) · [菜单启用方法](../_decomp/functions/0x46c534.c) · [后端并发回归](../web/backend/test/ranch-training-menu.test.mjs) · [菜单浏览器回归](../web/frontend/test/ranch-animal-table.mjs)

手动训练读取所选物种的目录建筑原文，`0x7649c0–0x764a5c` 与「窝」完整比较，再查训练幼崽库存。回放原版比较指令至库存查询入口，「窝」查肉鸡 1040，「棚」「金钻窝」「金钻棚」均查羊 1501。网页此前将金钻窝按普通窝刷肉鸡。隔离回归用随附目录中的肉鸡、羊、树蛙、蜂猴核对实际放养表单。自动训练优先选肉鸡，再在普通窝中按阶段时间选目标；此处也按目录原文识别普通窝。[目录装载](../_decomp/functions/0x69804c.c#L174) · [手动训练](../_decomp/functions/0x764918.c#L65) · [自动选栏](../_decomp/functions/0x6aa7fc.c#L63) · [选种回归](../web/backend/test/ranch-training-menu.test.mjs)

自动选栏在 `0x6aa7fc` 对每只候选动物比较牧场当前时刻与记录中的阶段时点，必须仍在未来。网页现在与巡检共用从首页读取时刻计算的阶段时点。回归中，首行是棚动物，第二行窝动物距读首页还需 181 秒转阶段：在第 180 秒选第二行，恰到第 181 秒则回退到首行。优先选择肉鸡的分支仍先于时刻比较。[原版选择分支](../_decomp/functions/0x6aa7fc.c#L70) · [选栏回归](../web/backend/test/ranch-training-menu.test.mjs)

原版 `0x6aa8bb–0x6aa8da` 直接比较动物记录里的双精度日期，候选最大值的初值是 Delphi 零。网页现在复用巡检所用的牧场日期计算。待验样例让两只动物的 Unix 秒数相同，分别从不同读取时刻加到期秒数，按保存的日期选第二栏。另在 `0x6aa885` 比较肉鸡编号前会解引用目录指针。若缺项，选栏的异常收尾保留初值 `-1`；调用方仍将其交给训练入口。网页按这个路径结束选栏，训练跳过开头的捐赠。若已在缺项之前选中肉鸡，则沿用已返回的栏号。异常路径依据静态控制流，完整 Windows 异常派发仍待验。[REA 选栏及调用](evidence/QQHelper_1547_Ranch_Training_Target.json) · [选栏与训练用例](../web/backend/test/ranch-training-menu.test.mjs)

### 补买幼崽后的巡检与续轮

训练补买和放养分属两轮。用肉鸡 1040、羊 1501 各回放“已满”和“未满”两种分支，原版在库存检查返回空时先调用购买（30 只）和背包回读，再读 `MCToday.FreshExp`。已满走收尾，未满到达续轮登记调用。回放替代了购买、背包和设置读取三个外部调用，覆盖从缺货判断到续轮分支的原始指令。[原版训练](../_decomp/functions/0x764918.c#L67) · [四组指令回放](../tools/qqhelper-ranch-can-clock-replay.py)

购崽入口返回后，肉鸡分支在 `0x764a44`、羊分支在 `0x764ab7` 直接调用背包读取。网页此前在购崽缺少确认时跳过该次读取。现在保留读回步骤，训练当天未到限且库存已出现时按新背包续轮。新库存仍空或读取失败时，本轮停止续派；购崽未确认也不会记录成交。待验用例覆盖超时后背包仍空，以及超时后确认有一只、继续放养且只提交一次购崽。[REA 训练购买与读回](evidence/QQHelper_1547_Ranch_Training_Lock.json) · [训练请求用例](../web/backend/test/ranch-training-menu.test.mjs)

网页此前在补买回读后直接放养，购买期间到期的罐头巡检可能一直等到放养之后。现在购崽未刷满时，已排队的巡检在下一次放养前运行。工作器回归中，3 号动物已捐出，巡检只给 14 号喂食。巡检后的背包仍有肉鸡时才发放养；若背包已空，则重新进入补买分支；购崽已刷满时，回读背包后进入收尾。此次重构将购崽和放养作为各自独立的一轮。购崽回读后重新读取当天牧场训练上限，未满才登记续轮；该轮从保存的栏号开始，正栏号会再次提交捐赠。这段新请求顺序待统一回归。原版实号在两轮间的栏位变化和库存到账仍待现场记录。[工作器请求顺序回归](../web/backend/test/ranch-training-menu.test.mjs)

### 运行中导入牧场今日训练上限

网页手动「捐赠」或「捐赠刷经验」等待回执时更换授权，旧命令返回会话已变化，不再把旧捐赠的结果写入当前牧场日志。另一组隔离用例让捐赠先确认，最后一次首页查询跨过切号时点：迟到的旧首页保留在旧请求中，新账号仍显示自己的 9 号栏，没有再次提交捐赠。此项覆盖网页会话隔离；旧账号实际扣除动物与否须用该账号的服务端记录判定。[手动捐赠与训练回归](../web/backend/test/ranch-training-menu.test.mjs)

网页切换授权时清除旧训练的忙标志和巡检回调。旧捐赠在途时，新账号可登记训练，实际写操作仍按队列执行。隔离回归先挂起甲账号对 4 号栏的捐赠，再由乙账号登记训练；旧回包抵达后，乙账号只对自己的 9 号栏提交捐赠，新训练结束才解除忙标志。原版同进程切号时序仍待现场核对。[网页双账号训练回归](../web/backend/test/ranch-training-menu.test.mjs)

原版训练在每轮结束时读取 `MCToday.FreshExp`，据此决定是否登记下一轮。智能喂罐头也读取同一标志，决定是否避开训练栏。网页的桌面快照导入与工作器可以同时运行。此前，等待补栏的工作器会继续使用导入前的上限，其他经验标志的写入也可能覆盖已导入的牧场值。现在牧场判断读取当前账号的持久值，共享经验记录在同一 SQLite 写事务内读取并更新。自动训练取得动物队列及回读首页后均重新检查上限。[原版训练](../_decomp/functions/0x764918.c#L96) · [原版训练栏指令回放](../tools/qqhelper-ranch-can-clock-replay.py)

隔离回归在等待训练的一秒内导入“今日刷满”，随后用持有旧状态的写入方更新农场经验，牧场下一拍没有发出请求。同日手动重置可重新进入等待，重复导入旧快照不会恢复已清除的标志。另一用例在首页回读期间导入，确认回读后没有提交捐赠。[工作器与 SQLite 回归](../web/backend/test/ranch-daily.test.mjs)

牧场工作、休息与校时分钟框读取文本；工作和休息调度在 0x761cf3 和 0x761d77 另取整数。以数值 30.75、2.5、9.75 导入后，工作器在第 31 分钟进入休息，第 33 分钟到达恢复时点。系统设置显示工作 30、休息 2，保存时写回 30、2 和校时 9。回归覆盖十进制小数在 0.0001 至 999 范围内的导入路径；原版主窗体在 0x75dce0 以 7200000 毫秒初始化校时计时器，0x75dcf7 启用。离线调度测试导入关闭牧场校时及分钟数 9.75，仅允许牧场工作，确认注册两小时回调；全局取时开启时，网页通过牧场首页采样。采样在途时若更换授权、停工或关闭全局取时，网页不会将迟到样本登记为本次校时完成。原版运行中是否还存在间接改写周期的路径，仍待现场记录确认。[原版设置读取](../_decomp/functions/0x68c840.c#L484) · [整数与文本回放](../tools/qqhelper-ranch-bird-reward-settings-replay.py) · [调度回归](../web/backend/test/scheduler-domain-rest.test.mjs) · [保存回归](../web/frontend/test/ranch-research-options.mjs)

牧场设置保存函数在 0x68b35b 至 0x68b3c1 依次读取工作、休息两个输入框，分别写回 MCWorkTime 和 MCRestTime。回放以控件文本代替 Windows 窗口，运行原版文本转换和两个 JSON 写入调用，再用调度器的整数访问器读回。离线 Chrome 从 30.75/2.5 打开，只改工作为 17 时提交 17/2，只改休息为 7 时提交 30/7；编辑期间没有提交请求，各次保存后重开均显示该组整数。[原版保存回放](../tools/qqhelper-ranch-bird-reward-settings-replay.py) · [浏览器单项修改回归](../web/frontend/test/ranch-research-options.mjs)

## 待验收的现场行为

三星幼崽名单按已排序的物种目录遍历，逐种查背包。原版查到首条同号幼崽即返回，名单从该行取数量，从物种目录取等级。背包先逐行用库存等级更新目录，再对库存按等级交换排序，因此数量和等级可来自不同的同号行。待验样例中 31 号幼崽的「数量、等级」依次为（5、2）、（7、9）、（3、4），另有同号罐头 20 份。名单应显示库存 7、等级 4。此前台账将库存误记为网页附加的合计数，现已按名单入口更正。旧版 API 主动查询背包失败时，完整名单提示「库存未知」，仅看库存模式返回读取错误。[名单填表](../_decomp/functions/0x691a3c.c#L75) · [首条库存查找](../_decomp/functions/0x6a5da8.c#L34) · [背包等级写入](../_decomp/functions/0x6a3384.c#L284) · [库存排序](../_decomp/functions/0x6a3240.c#L53) · [幼崽名单用例](../web/backend/test/ranch-cub-bag.test.mjs)

定时取样还有第二处写入。自家首页正常返回时，工作器会保存本次服务器时间，供自家刷新比较绝对整分钟差。此前关闭取时后，迟到的样本虽已跳过时差调整，仍可通过回执观察器覆盖这个时间，让过期的首页被视为刚读过。现在自动自家首页会在通知工作器前重新检查该次请求的工作许可。调度用例同时检查旧时间保留、正常样本更新、时差写入及完成日志，待统一运行。[首页回执入口](../web/backend/src/qq/cgi.ts) · [巡检与服务器时间](../web/backend/src/workers/scheduler.ts) · [调度用例](../web/backend/test/scheduler-domain-rest.test.mjs)

网页两小时定时取样过去只在写完成日志前检查全局取时开关，CGI 层可能已经用迟到回执改了牧场时钟。现在仅牧场工作时发出的定时采样会在提交前、应用时差前和记录完成前检查授权、工作状态与全局开关。普通首页仍按请求自身的工作条件校时。已将原先替换首页方法的调度用例改为经实际 CGI 客户端接收离线 HTTP 响应，同时核对时差写入和日志；三种失效场景与一次正常采样均待统一运行。[定时器](../web/backend/src/workers/scheduler.ts) · [回执校时](../web/backend/src/qq/cgi.ts) · [调度用例](../web/backend/test/scheduler-domain-rest.test.mjs)

原版在 `0x6e4087` 起比较目标 UID 与自家 UID 的高、低两部分，自家回执不进入两张无奖励好友表。好友无奖励时将完整 UID 格式化为十进制键，重复清理同一好友仍只计一次。网页现在也按 UID 的数值区分自家和好友，名册和无奖励计数共用相同转换。已加入长 UID 带前导零、同一好友使用两种写法，以及自家有奖励回执夹在第三和第四位好友之间的待验场景。[原版名单更新](../_decomp/functions/0x6e2554.c#L1277) · [好友清理用例](../web/backend/test/ranch-friends.test.mjs)

清理例程在灭蚊开始前读取灭蚊上限，完成灭蚊槽后才读取清便上限。网页会在每一类有任务的清理开始时同步当天状态，因此灭蚊期间导入的清便上限能在同一轮生效。已加入一次处理两个灭蚊槽、两槽之间恢复上限、随后跳过清便的待验用例。[原版两个判断点](../_decomp/functions/0x69b2a0.c#L102) · [清理分支用例](../web/backend/test/ranch-friends.test.mjs)

灭蚊与清便的到限状态分别从 `setting.dat` 的 `TodayMCExpFull`、`TodayLuckFull` 读取。两个原版入口都调用 JSON 布尔访问器。网页此前只在至少一项为 JSON 布尔值时导入，并把所有文本都当作未到限。现在两个标记各按自己的值恢复，非空文本表示已到限，数字零和 null 表示未到限；两键均缺失时沿用不导入这对状态的规则。命令行与备用文件的待验用例分别覆盖只限制灭蚊和只限制清便。[原版灭蚊读取](../_decomp/functions/0x6ae0a0.c#L27) · [原版清便读取](../_decomp/functions/0x6adff4.c#L27) · [迁移用例](../web/backend/test/ranch-daily.test.mjs)

牧场当日存档以嵌套的 `MCToday` 对象为准。训练在 `0x764add` 前经布尔访问器读取 `MCToday.FreshExp`，收获记账则经整数访问器读四项累计值。网页导入现沿用这两种访问器的语义：非空文本「0」表示经验已满，显式 null 清除标记；累计值接受带符号十六进制文本，数值小数按取偶规则舍入。对应嵌套字段缺失时仍兼容旧网页的顶层点号键。混合格式、同名字段冲突和小数取偶用例待统一运行。[训练上限读取](../_decomp/functions/0x764918.c#L96) · [累计字段读取](../_decomp/functions/0x6e2554.c#L1360) · [共用访问器回放](../tools/qqhelper-farm-json-level-replay.py#L152) · [牧场导入用例](../web/backend/test/ranch-daily.test.mjs)

牧场今日的收获经验、帮忙经验、收获金币和其他金币各自累加为有符号 64 位整数。原版先把单笔的 32 位增量符号扩展，再用低位加法与高位带进位加法写回。网页现为超出安全整数范围的总数保存十进制原文；SQLite 读回、后续加减和主窗体千分位显示都使用精确值。旧账号只有数值字段时以已保存值为起点。已写入从压缩的原始 JSON 导入 `9223372036854775807`、收获 1 点经验后回绕到负下界、重建工作器读回及负金币重新进入安全范围的用例。浏览器另覆盖两项长整数的完整显示，均待统一运行。[原版统计写回](../_decomp/functions/0x6e2554.c#L1360) · [牧场收益用例](../web/backend/test/ranch-daily.test.mjs) · [浏览器用例](../web/frontend/test/ranch-gold-balance.mjs)

原版普通收获先计价并写日志，再在 `0x6e4224` 调用经验累加例程；成熟动物和副产品的零价补读都发生在累加之前。网页原先收到回执便发布经验，仓库尚未返回时就可能显示升级。现将这两类收获的经验发布延至计价结束。同一授权中，如果此时已接纳一份更新的自家首页，则以该首页的经验为准；补价期间切换授权也会丢弃旧增量。这两项属于网页并发处理。已补充等待仓库、重新授权、首页校准与 SQLite 当日统计并行导入的待验断言。[原版记账顺序](../_decomp/functions/0x6e2554.c#L1353) · [经验累加](../_decomp/functions/0x69e4c4.c) · [网页收益回归](../web/backend/test/ranch-daily.test.mjs)

原版处理成熟动物及副产品时，在每行的零售价分支分别调用 `0x6a4930` 读取仓库，之后才查找下一行。前两项修正中的整笔记账条件仍成立；若后续行缺失，先前已执行的补价读取仍应保留。网页现只为首个缺项之前的有效行补价，跳过本笔收获日志、经验和收益。两类回执均已加入待验用例：缺项在首行时仓库读取为零，两个零价行后出现缺项时读取两次。[成熟动物补价](../_decomp/functions/0x6e2554.c#L411) · [副产品补价](../_decomp/functions/0x6e2554.c#L555) · [收益用例](../web/backend/test/ranch-daily.test.mjs)

副产品收获按回执第 3 项中的物种行逐条计价。`0x6e2a61` 取得物种目录指针后直接读取副产品名称，全部行处理完才写收获日志并进入共用统计分支。目录缺项会中途进入异常处理。网页原先跳过未知行，仍登记整份回执的经验及其余行的收益。现检查完整明细，空数组仍是有效收获，缺少明细、残缺行或目录查找失败会跳过本次记账。待验用例包含已知行之间夹有未知物种、未知物种数量为零，以及错误回执后正常累计的情形。[原版副产品计价](../_decomp/functions/0x6e2554.c#L531) · [记账实现](../web/backend/src/workers/modules/ranchDaily.ts) · [收益用例](../web/backend/test/ranch-daily.test.mjs)

重复收获栏号的首条匹配也影响记账。原版在 `0x69f215–0x69f223` 命中栏号便返回，`0x6e2eae` 读取该行动物的物种指针，`0x6e2eba` 再读物种名称。若首条已占栏行缺少目录记录，后面的同号动物无法替代它。网页此前会跳过非正物种号，或对目录缺项的收获继续登记经验。现两种情况均跳过整笔收益。待验用例覆盖首条物种号为零、正编号缺目录，以及首条购买时间为零时正常选到下一条。[原版查找](../_decomp/functions/0x69f1d8.c) · [原版取物种](../_decomp/functions/0x6e2554.c#L406) · [收益用例](../web/backend/test/ranch-daily.test.mjs)

校时开关和分钟数分别保存。原版在 0x68b489 写入复选框状态后，继续在 0x68b498 读取分钟框文本，在 0x68b4bc 写回。回放分别以关闭、开启保存，读取到的分钟文本均为「47」。离线 Chrome 从 120 改为 47，关闭开关后分钟框禁用，点击保存前没有请求；保存后重开仍禁用，再启用时显示 47。[原版保存回放](../tools/qqhelper-ranch-bird-reward-settings-replay.py) · [浏览器回归](../web/frontend/test/ranch-research-options.mjs)

补草阈值另用本地 HTTP 服务和临时账号库核对了保存路径。导入 9007199254741027 后，只修改自动补草开关会保留原阈值。提交新阈值 9、6601、35.5、文本「35」或空值时，设置接口返回 HTTP 400 并保留旧值；提交整数 10、6600、35 均成功。关闭服务并重新打开 SQLite 后读得 35。[设置接口](../web/backend/src/server.ts#L680) · [字段校验与旧值兼容回归](../web/backend/test/desktop-planting-import.test.mjs)

原版补草巡检以完整的有符号 64 位阈值比较首页草量。设置窗另取有符号低 32 位，将显示值限制在 10 至 6600。网页现在在导入时保存完整值，打开设置只改变显示，点击保存才写回控件值。原始 JSON 数字 9007199254741027 经压缩导入和 SQLite 重开后保留全部数字；在草量为 100 时触发读包，打开设置显示 35。离线 Chrome 另验了 5 和 6700 分别显示并保存为 10 和 6600。对常规阈值「+$1F4」，草量恰为 500 时从库存补入 24 份再回读首页。[原版阈值判断](../_decomp/functions/0x6a66b8.c#L80) · [原版设置读取](../_decomp/functions/0x68c840.c#L89) · [控件范围](../_decomp/functions/0x6634dc.c) · [导入重开](../web/backend/test/desktop-planting-import.test.mjs) · [补草回归](../web/backend/test/ranch-harvest.test.mjs) · [浏览器回归](../web/frontend/test/ranch-research-options.mjs)

重构前的跨模块合跑覆盖当时全部 18 个后端 `ranch-*.test.mjs` 文件、两份桌面导入测试和调度休息测试，588 项通过、零跳过。19 份牧场原版指令回放也已整组通过。首轮发现两份手动补草测试的首页样本缺少服务器时间，另有猎人回放未初始化原版浮点控制字、出售名单回放重复挂接 CharNextA；修正样本与回放环境后重新合跑通过。当时全部 9 个 `ranch-*.mjs` 离线 Chrome 脚本通过，覆盖动物列表、背包、栖息大树与大厅、金钻余额、设置保存、出售名单、商店、仓库和好友白名单。

修正旧库首读与小手整秒比较后，同一范围的后端合跑共 598 项通过，零跳过。19 份原版牧场回放和 9 份离线 Chrome 脚本也通过。随后对活跃人数再作定点核对，三组原版未来阶段回放及相应工作器回归通过。

上述数字是历史基线。其后的罐头巡检、好友时钟、大树和大厅、统计导入、收获计价、授权切换、仓库出售和锁定、新手任务均有代码变更。当前版本的编译、整组原版回放、后端回归和离线浏览器回归，留待全部重构完成后统一执行。

设置逐控件表包含 108 项，其中明确标为行为缺失的是“关闭时最小化”。8 组关闭命令及托盘分派、5 组菜单与恢复入口的原版指令回放均通过；回放替代了操作系统窗口与图标效果。项目交付形态为浏览器和服务端，设置页已说明关闭标签页由浏览器处理。网页保存该键和隐藏工作区的测试不能作为 Windows 托盘最小化的验收依据。[牧场逐控件表](QQHelper_1547_Option_Audit.md#tmcoptionform) · [原版托盘回放](../tools/qqhelper-tray-close-replay.py) · [网页版交付范围](../web/README.md)

旧库导入的命令行入口已用临时 Jet MDB 验证。对同一份文件连续运行两次 `importDesktopCache.ts --animals`，首次导入后重新打开 SQLite，17 位好友 UID 和两栏各自的到期、读取时刻均完整保留。第二次报告新增 0 份，两次读出的好友快照一致，源 MDB 的字节也与导入前一致。该文件由测试创建；历史库与对应好友首页的验收仍需下表中的配套记录。[命令行迁移回归](../web/backend/test/desktop-animals-import.test.mjs)

| 场景 | 能判定结果的记录 |
|---|---|
| 喂罐头、幼崽出售或购买失败 | 同一操作前后的背包与自家首页、请求顺序、服务器时间、业务码及余额。超时后单看客户端日志无法判定是否已扣库存或货币。 |
| 图鉴与好友历史 | 同账号重新登录、同进程切号、退出后重开的三组记录，包含目录、收获历史、系列计数和已领取位。旧 Animals 数据库另需样本行与紧接着一次好友 Enter。 |
| 好友清理、抚摸、日常和新手奖励 | 连续请求的目标、动作、额度与收益字段，以及操作后的首页。账号和好友编号可用前后一致的代号。 |
| 校时和窗口行为 | 设置窗保存后实际触发的计时器、农牧时钟，以及在桌面宿主关闭窗口后的状态。网页当前按账号停止工作；浏览器标签关闭不能提供 Windows 托盘最小化。 |

当前工作区的 `web/frontend` 和 `web/backend` 分别交付浏览器界面与服务端，未找到项目自有的 Windows 窗口或托盘宿主。仓库的 [托盘回放](../tools/qqhelper-tray-close-replay.py) 用于核对原版分派。另检索了工作区中的 MDB、ACCDB、temp.dat 和 JSON 回执文件，[牧场出售回执样本](../web/backend/test/support/ranch-sale-receipts.json) 只包含离线输入及各动作的预期判断，没有同一笔操作前后的库存与余额。以上现场验收仍需可关联的记录。

## 2026-12-11 牧场去插件化与静态补证归档（WP-C / WP-E）

- **原生门面与界面融合**：已彻底拆除旧牧场插件壳（`PasturePanel`、`RanchFamilyRules`、`/api/accounts/:id/pasture/:action`、`/api/gamedata/pasture/animal-id`、`/api/shark/ranch-family/fields`），收口为原生门面 [ranchNative.ts](../web/backend/src/workers/modules/ranchNative.ts)、原生动态字段端点 `/api/gamedata/ranch-family/fields`、原生图鉴组件 [RanchBookPanel.tsx](../web/frontend/src/components/RanchBookPanel.tsx) 与精灵榜位组件 [SpriteRankBadge.tsx](../web/frontend/src/components/SpriteRankBadge.tsx)。
- **精灵昨日榜位与 64 位奖励回显**：`MCGetSprite` 解析出的 `rankNo`、`GiftMcexp`、`GiftGold`、`GiftRenqi` 全程按完整 64 位整数十进制文本输出至 `status.ranch.spriteYesterdayRank` 与 `status.ranch.spriteRankReward`，并在授权变更或退出时（`clearRanchSession`）即时清空。
- **`MCGetBooksGift` / `MCBooksShare` 发送器重试对齐**：两项图鉴动作均已纳入 `ranchMutation` 并按 `0x69a0c4` / `0x69ab68` 最多重试 4 次（第 4 次有效 HTTP 200 JSON 回执交调用方评估，非 200 一律拒绝）。
- **静态补证边界**：8 个无直接调用点旧牧场动作（12、13、14、41、58、88、89、90）与 `TMCUser +0xa0` 活动时点来源维持静态取证边界记录；牧场表演场仓库自动出售与精灵宝库锁已统一接入 `withAccountKeyedLock` / `withPastureTreasury` 互斥锁；实号服务端实扣与 Win32 Jet MDB 历史库实测归入外部验收边界。
