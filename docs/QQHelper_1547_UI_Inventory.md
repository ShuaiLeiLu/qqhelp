# QQHelper 1547 原版窗体、操作入口与设置清单

本清单记录 QQHelper 1547 的 24 个 Delphi DFM 窗体和 1268 个子组件。按窗体、组件路径、原版资源地址或事件名搜索，可以定位操作入口和选项。

## 证据与取值

- 发行文件 [QQHelper_1547.exe](../QQHelper_1547.exe) 的 SHA-256 为 `3a4b0fbd0863bd48e204af4d0106a9ab983755597a857146edbc25679d9c04a6`。部分资源 RVA 位于原始文件的打包区，对应展开长度超出 PE 文件后备范围。
- 重建分析文件 [QQHelper_unpacked.exe](../QQHelper_unpacked.exe) 的 SHA-256 为 `6d528355e775659a3398dbc5deb34e9c9cee9cf42c3bab523ccc0c58d169833f`。REA 的 PE 资源证据为 `ev_878c078018576e75d58e94ab106479737ab67121cfbc4d40aaa0805d8f675e31`，包含 235 个资源数据叶。
- 重建文件的 `.rsrc` 与 [资源段转储](../_unpacked2/rsrc.bin) 字节一致，段 SHA-256 为 `d673de5464069ee907f05159f21db1041fc67830da0c93ae9857dc0bfb66a432`。24 个 `RT_RCDATA` 数据项的资源名、语言、RVA 与声明长度均与发行文件的目录项一致，每个解码都读到其声明边界，并覆盖资源段内全部 `TPF0` 起点。
- 表内的 VA 以映像基址 `0x400000` 相加得出，组件偏移相对重建 PE 文件。窗体表中的 SHA-256 校验各自整段 DFM。
- 属性按窗体内序列化值读取。布尔码 `0x08` 为 `false`，`0x09` 为 `true`。`—` 表示本列无序列化值。类默认值、启动加载的用户配置与事件计算值需要代码或受控运行证据。[Delphi TValueType](https://docwiki.embarcadero.com/Libraries/Athens/en/System.Classes.TValueType)
- 组件清单展示交互相关属性和事件绑定。菜单项可能引用公共事件，页签可由程序切换可见性，定时器间隔也可由选项覆盖。当前取值均来自资源。

可在仓库根目录重新生成或核对。

```powershell
node tools/qqhelper-dfm-inventory.mjs
node tools/qqhelper-dfm-inventory.mjs --check
node tools/qqhelper-dfm-inventory.mjs --json
```

`--json` 向标准输出写出可查询的完整窗体树节点，其中保留属性标签、解码值和文件偏移。二进制块仅记录字节数及偏移。

## 窗体索引

| 窗体类 | 标题 | VA | 重建 PE 偏移 | 字节数 | 子组件 | DFM SHA-256 |
|---|---|---:|---:|---:|---:|---|
| [TAboutForm](#taboutform) | 关于 | `0x8371F0` | `0x3FB7F0` | 100868 | 5 | `ea15d34056439482197b9c13250d2b05299de9fe849bcd6c0bccf01a6972011d` |
| [TauAutoUpgraderPasswordForm](#tauautoupgraderpasswordform) | — | `0x84FBF4` | `0x4141F4` | 162899 | 9 | `02db7a89e52674a26e18e5ad822c0618caaaa4535890478c2af9bfaf6b611e55` |
| [TauAutoUpgraderUpgradeMessageForm](#tauautoupgraderupgrademessageform) | — | `0x877848` | `0x43BE48` | 162712 | 6 | `b747effc474647479d58edded6dd8eeea9cf17752e10b01a12952e7ae2cb553a` |
| [TauAutoUpgraderWizardForm](#tauautoupgraderwizardform) | — | `0x89F3E0` | `0x4639E0` | 105198 | 19 | `d4b9f1ebacb793f205228cb31b2f36030560947404fe39978477061809ae2d31` |
| [TChat](#tchat) | 互加好友 | `0x8B8ED0` | `0x47D4D0` | 1630 | 9 | `3075409b4f7ac5a57f6956a16dbcb0f1b23245e6b55cecc582df4c24836ef4a8` |
| [TCloseTipsFrm](#tclosetipsfrm) | QQ农牧餐三合一助手 | `0x8B9530` | `0x47DB30` | 841 | 4 | `f48cfe0aa51c6e8a46c1f801d64c9dac8a261e88221ba8ede72b65af190aec36` |
| [THotKeyForm](#thotkeyform) | 设置老板键 | `0x8B987C` | `0x47DE7C` | 641 | 3 | `c3b4c3fc2ef2b18c1e0c53221ebf576398929ab98779b2085bc524fd10cbc5c6` |
| [TLogin](#tlogin) | 登录 | `0x8B9B00` | `0x47E100` | 5074 | 25 | `45372c901ca4756d09c279cb7dfbd37d9d045dbafbace99c96fda5a4d929831d` |
| [TMain](#tmain) | — | `0x8BAED4` | `0x47F4D4` | 503313 | 309 | `76519e907de9ac2c8ca0844c62c4b69681046eec1ea8e3eea4140687b8b80b61` |
| [TMCOptionForm](#tmcoptionform) | 牧场设置 | `0x935CE8` | `0x4FA2E8` | 33013 | 167 | `ecf976df88026731eea25306edcdd14d53dc570a656e177465ccad18427ff377` |
| [TMCShopForm](#tmcshopform) | 牧场商店 | `0x93DDE0` | `0x5023E0` | 4617 | 18 | `7424878cba620a8071e310fab69ad53ae2ce28393e47eb1f710cf0e29658c087` |
| [TMyBags](#tmybags) | 我的背包 | `0x93EFEC` | `0x5035EC` | 5446 | 21 | `656d28bc0c6f516fe7774e5384456eaca794a38857addb1fca08eefa251c79d3` |
| [TMyMCBags](#tmymcbags) | 我的背包 | `0x940534` | `0x504B34` | 3711 | 15 | `c76b3ed51af9752c5f6b0301422475d7e3ab3a3d2c28cffe5c7c2a7069a4a49f` |
| [TMyMCStorage](#tmymcstorage) | 我的仓库 | `0x9413B4` | `0x5059B4` | 2445 | 10 | `cfb0ecb91e27b9b5b4964a7ab2e8a22babe2174da42939d5bd78d846d9548afa` |
| [TMyStorage](#tmystorage) | 我的仓库 | `0x941D44` | `0x506344` | 6944 | 31 | `29d5d6689f72638ae02ffd8367da6ec23b974ccbbb5b63143ccfd0122836ca92` |
| [TNCOptionForm](#tncoptionform) | — | `0x943864` | `0x507E64` | 107839 | 474 | `ffbd7a49fd160eca73894c224c8e4431018c6a3e69f3f0f9e31606df06f9a515` |
| [TNCShopForm](#tncshopform) | 农场商店 | `0x95DDA4` | `0x5223A4` | 12571 | 45 | `a5545e4c24bf31040f862e514a42c6936073cfb440b047d3cc6ee783fab451e4` |
| [TPathDialogForm](#tpathdialogform) | Select directory | `0x960EC0` | `0x5254C0` | 1600 | 8 | `f3552201e6e8edfe0109ed42311357ff11ce45da2806be0ad07550a292d3483e` |
| [TRzFrmCustomizeToolbar](#trzfrmcustomizetoolbar) | Customize Toolbar | `0x961500` | `0x525B00` | 4844 | 10 | `18fa6062f10c9f4a201a95b8e98f77e5abbfcf08183ccd2034b604d04bd008ea` |
| [TsCalcForm](#tscalcform) | Calculator | `0x9627EC` | `0x526DEC` | 6919 | 38 | `728be65c253c459ddc69024603a403a279bd791b5cc8a3868ce88419fef0dd2e` |
| [TsColorDialogForm](#tscolordialogform) | Color | `0x9642F4` | `0x5288F4` | 8155 | 25 | `594fc4b4bd17081d089011df7f66d28287492b7650781b32edd67fbfe4bcf859` |
| [TsPopupCalendar](#tspopupcalendar) | Mgn | `0x9662D0` | `0x52A8D0` | 755 | 6 | `91396eee22ec18a6ea1714099ffa0decbf7ab3c683b3b7a830fd0b625d544c34` |
| [TTipsForm](#ttipsform) | — | `0x9665C4` | `0x52ABC4` | 935 | 3 | `9c5e68228c9a1a4b0c54004d1f94949fedf72ee67c486285d8f2e0962f69d4c6` |
| [TWebForm](#twebform) | 网页版 | `0x96696C` | `0x52AF6C` | 1697 | 8 | `f8390649e4b58098cd898264c56c0c26b43bddb688421bb6ad398bd99a8980c6` |

## 主窗体与设置统计

| 窗体 | 页签 | 子组件 | 输入与选择类控件 | 列表视图 | 按钮类 | 菜单容器 | 菜单项（含分隔） | 定时器 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| `TMain` | 21 | 309 | 4 | 20 | 18 | 13 | 43 | 10 |
| `TNCOptionForm` | 26 | 474 | 344 | 11 | 13 | 1 | 2 | 0 |
| `TMCOptionForm` | 9 | 167 | 105 | 3 | 12 | 0 | 0 | 0 |

计数按 DFM 组件类统计。输入与选择类含编辑框、组合框、列表框、复选框和单选控件等。农场的 355 项和牧场的 108 项设置控件分别计入各自的列表视图。主窗体的 13 个菜单容器和 43 个菜单项合计为 56 个菜单相关组件。

## 主窗体页签

| 路径 | 标题 | 序列化可见性 |
|---|---|---|
| `Main/MainPages/NC` | 农场 | — |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/FarmPage` | 菜地 | — |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/FarmTimePage` | 时光 | — |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/FishPage` | 鱼塘 | — |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page` | 2.0系统 | — |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/Normal` | 常规 | — |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/Order` | 订单 | — |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/Fuse` | 精华 | — |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/OnSale` | 小摊 | — |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/MagicPool` | 魔法池 | — |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/MagicPool/MPLandHero/MPLand` | 土地 | — |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/MagicPool/MPLandHero/MPHero` | 守卫 | — |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/NCQTPages` | 探险 | — |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/NCQTPages/NCQTPages_innerPages/NCQTMarinePage` | 潜艇 | — |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/NCQTPages/NCQTPages_innerPages/NCQTOrderPage` | 订单 | — |
| `Main/MainPages/MC` | 牧场 | — |
| `Main/MainPages/MC/MCLeftInfo/ResearchAnimalsPage/Animals_page` | 动物 | — |
| `Main/MainPages/MC/MCLeftInfo/ResearchAnimalsPage/Research_page` | 科研 | — |
| `Main/MainPages/MC/MCLeftInfo/ResearchAnimalsPage/HightAnimal_Page` | 大厅 | — |
| `Main/MainPages/MC/MCLeftInfo/ResearchAnimalsPage/Tree` | 大树 | — |
| `Main/MainPages/MC/MCLeftInfo/ResearchAnimalsPage/Sprite` | 精灵 | — |

## 主窗体弹出菜单

| 菜单 | 组件与绑定属性 | 条目（含分隔） | 分隔线 |
|---|---|---:|---:|
| `TrayMenu` | `RzTrayIcon.PopupMenu` | 3 | 0 |
| `WhiteMenu` | `NCFriendList.PopupMenu`、`NCSearchFriendList.PopupMenu`、`MCFriendList.PopupMenu`、`MCSearchFriendList.PopupMenu` | 9 | 3 |
| `FarmMenu` | `FarmList.PopupMenu`、`FarmTimeList.PopupMenu` | 3 | 1 |
| `PastureMenu` | `AnimalList.PopupMenu` | 3 | 1 |
| `FishMenu` | `FishList.PopupMenu` | 1 | 0 |
| `OrderMenu` | `OrderListView.PopupMenu` | 3 | 0 |
| `PopupMenu_Speed` | `RzMenuButton_Speed.DropDownMenu` | 9 | 2 |
| `FuseMenu` | `ExchangeView.PopupMenu` | 3 | 1 |
| `XTMenu` | `XTListView.PopupMenu` | 2 | 0 |
| `BirdMenu` | `TreeListView.PopupMenu` | 1 | 0 |
| `SpriteMenu` | `SpriteListView.PopupMenu` | 3 | 0 |
| `MagicPoolMenu` | `MPHeroView.PopupMenu` | 2 | 0 |
| `QTOrderMenu` | `NCQTOrderViewList.PopupMenu` | 1 | 0 |

## 主窗体定时器

| 定时器 | 间隔（毫秒） | 启用 | 事件 |
|---|---:|---|---|
| `Timer` | — | — | TimerTimer |
| `MyRefresh` | 900000 | false | — |
| `CheckTime` | 7200000 | false | CheckTimeTimer |
| `LinkTime` | 100 | false | LinkTimeTimer |
| `MyNC` | 600000 | false | MyNCTimer |
| `MyMC` | 600000 | false | MyMCTimer |
| `NCRest` | 7200000 | false | NCRestTimer |
| `MCRest` | 7200000 | false | MCRestTimer |
| `ExitApp` | — | false | ExitAppTimer |
| `TimerCheckUpdate` | 7200000 | — | TimerCheckUpdateTimer |

## 农牧设置页签

| 页签路径 | 标题 | 输入与选择类控件 |
|---|---|---:|
| `NCOptionForm/SettingTabs/Base` | 基本设置 | 197 |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage` | 我的农场 | 61 |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/FriendFarmPage` | 好友农场 | 23 |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_Family` | 家族 | 51 |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_QianTing` | 深海探险 | 32 |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/Friends_Pages` | 好友增删 | 2 |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/HandBook_Pages` | 节气系统 | 23 |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/TimeFarm_Pages` | 时光农场 | 5 |
| `NCOptionForm/SettingTabs/FarmsPage` | 播种设置 | 10 |
| `NCOptionForm/SettingTabs/FarmsPage/PlantPages/NormalLandsTab` | 普通土地 | 5 |
| `NCOptionForm/SettingTabs/FarmsPage/PlantPages/TimeLandsTab` | 时光土地 | 5 |
| `NCOptionForm/SettingTabs/FishTab` | 鱼塘设置 | 11 |
| `NCOptionForm/SettingTabs/Work` | 加工坊 | 10 |
| `NCOptionForm/SettingTabs/SeedFuse` | 种子精华 | 8 |
| `NCOptionForm/SettingTabs/XiaoTan` | 路边小摊 | 20 |
| `NCOptionForm/SettingTabs/XiaoTan/XTPages/XTSaleSet` | 出售设置 | 7 |
| `NCOptionForm/SettingTabs/XiaoTan/XTPages/XTBuySet` | 买入设置 | 10 |
| `NCOptionForm/SettingTabs/MagicPool` | 魔法池 | 54 |
| `NCOptionForm/SettingTabs/Sale` | 出售设置 | 14 |
| `NCOptionForm/SettingTabs/Sale/SalePages/Crops_Page` | 果实 | 7 |
| `NCOptionForm/SettingTabs/Sale/SalePages/Seeds_Page` | 种子 | 6 |
| `NCOptionForm/SettingTabs/Sale/SalePages/Fishes_Page` | 成鱼 | 1 |
| `NCOptionForm/SettingTabs/WhiteList` | 白名单 | 3 |
| `NCOptionForm/SettingTabs/GiftWishTab` | 祝福列表 | 0 |
| `NCOptionForm/SettingTabs/GiftWishTab/GiftWish/Wish` | 祝福名单 | 0 |
| `NCOptionForm/SettingTabs/System` | 系统设置 | 16 |
| `MCOptionForm/SettingTabs/Base` | 基本设置 | 30 |
| `MCOptionForm/SettingTabs/Animals` | 动物设置 | 16 |
| `MCOptionForm/SettingTabs/HighAinmalsTree` | 大厅&#124;大树&#124;花园 | 23 |
| `MCOptionForm/SettingTabs/Research` | 科研设置 | 6 |
| `MCOptionForm/SettingTabs/Sale` | 出售设置 | 10 |
| `MCOptionForm/SettingTabs/Sale/SalePages/Product_Page` | 动物 | 5 |
| `MCOptionForm/SettingTabs/Sale/SalePages/Cub_Page` | 幼崽 | 5 |
| `MCOptionForm/SettingTabs/WhiteList` | 白名单 | 3 |
| `MCOptionForm/SettingTabs/System` | 系统设置 | 16 |

## 逐窗体组件清单

### TAboutForm

资源 `10/TABOUTFORM/0`，VA `0x8371F0`。

| 组件路径 | 类 | 标题或提示 | 交互属性及事件 | 重建 PE 偏移 |
|---|---|---|---|---:|
| `AboutForm` | `TAboutForm` | 关于 | `Position="poScreenCenter"` · `OnShow="FormShow"` | `0x3FB7F4` |
| `AboutForm/Image` | `TImage` | — | — | `0x3FB94C` |
| `AboutForm/VersionText` | `TsLabel` | — | — | `0x413EEF` |
| `AboutForm/Label_Law` | `TLabel` | 本软件仅供学习交流之用，不可私自传播。<br>若无意伤害你的权益，请联系我们将立刻配合处理！ | — | `0x413F23` |
| `AboutForm/WebSiteL` | `TsLabel` | 官方网站： | — | `0x414023` |
| `AboutForm/WebSiteR` | `TsWebLabel` | www.qqhelper.net<br>点击访问网站 | — | `0x41406B` |

### TauAutoUpgraderPasswordForm

资源 `10/TAUAUTOUPGRADERPASSWORDFORM/0`，VA `0x84FBF4`。

| 组件路径 | 类 | 标题或提示 | 交互属性及事件 | 重建 PE 偏移 |
|---|---|---|---|---:|
| `auAutoUpgraderPasswordForm` | `TauAutoUpgraderPasswordForm` | — | `Position="poScreenCenter"` · `OnClose="FormClose"` | `0x4141F8` |
| `auAutoUpgraderPasswordForm/Label1` | `TLabel` | label | — | `0x41433F` |
| `auAutoUpgraderPasswordForm/Image1` | `TImage` | — | — | `0x414386` |
| `auAutoUpgraderPasswordForm/BottomPanel` | `TPanel` | — | — | `0x43BC1C` |
| `auAutoUpgraderPasswordForm/BottomPanel/UsernameLab` | `TLabel` | User | — | `0x43BC7D` |
| `auAutoUpgraderPasswordForm/BottomPanel/PasswordLab` | `TLabel` | Pass | — | `0x43BCBE` |
| `auAutoUpgraderPasswordForm/BottomPanel/UsernameEdit` | `TEdit` | — | — | `0x43BCFF` |
| `auAutoUpgraderPasswordForm/BottomPanel/PasswordEdit` | `TEdit` | — | `PasswordChar="*"` | `0x43BD3E` |
| `auAutoUpgraderPasswordForm/BottomPanel/OKBtn` | `TButton` | — | `Default=true` · `ModalResult=1` · `OnClick="OKBtnClick"` | `0x43BD8D` |
| `auAutoUpgraderPasswordForm/BottomPanel/CancelBtn` | `TButton` | — | `Cancel=true` · `ModalResult=2` | `0x43BDF1` |

### TauAutoUpgraderUpgradeMessageForm

资源 `10/TAUAUTOUPGRADERUPGRADEMESSAGEFORM/0`，VA `0x877848`。

| 组件路径 | 类 | 标题或提示 | 交互属性及事件 | 重建 PE 偏移 |
|---|---|---|---|---:|
| `auAutoUpgraderUpgradeMessageForm` | `TauAutoUpgraderUpgradeMessageForm` | — | `Position="poScreenCenter"` · `OnClose="FormClose"` · `OnShow="FormShow"` | `0x43BE4C` |
| `auAutoUpgraderUpgradeMessageForm/Label1` | `TLabel` | label | — | `0x43BFB0` |
| `auAutoUpgraderUpgradeMessageForm/Icon` | `TImage` | — | — | `0x43BFF7` |
| `auAutoUpgraderUpgradeMessageForm/BottomPanel` | `TPanel` | — | — | `0x463881` |
| `auAutoUpgraderUpgradeMessageForm/BottomPanel/YesBtn` | `TButton` | 自动升级 | `Default=true` · `ModalResult=6` | `0x4638E2` |
| `auAutoUpgraderUpgradeMessageForm/BottomPanel/LaterBtn` | `TButton` | 退出 | `OnClick="LaterBtnClick"` | `0x463948` |
| `auAutoUpgraderUpgradeMessageForm/Timer` | `TTimer` | — | `OnTimer="TimerTimer"` | `0x4639AE` |

### TauAutoUpgraderWizardForm

资源 `10/TAUAUTOUPGRADERWIZARDFORM/0`，VA `0x89F3E0`。

| 组件路径 | 类 | 标题或提示 | 交互属性及事件 | 重建 PE 偏移 |
|---|---|---|---|---:|
| `auAutoUpgraderWizardForm` | `TauAutoUpgraderWizardForm` | — | `Position="poScreenCenter"` · `OnClose="FormClose"` | `0x4639E4` |
| `auAutoUpgraderWizardForm/Bevel1` | `TBevel` | — | — | `0x463B27` |
| `auAutoUpgraderWizardForm/WizardTitle` | `TLabel` | — | — | `0x463B68` |
| `auAutoUpgraderWizardForm/AboutShadow` | `TLabel` |   | — | `0x463C25` |
| `auAutoUpgraderWizardForm/AboutLabel` | `TLabel` | — | — | `0x463CDD` |
| `auAutoUpgraderWizardForm/AfterNote` | `TLabel` | — | — | `0x463D93` |
| `auAutoUpgraderWizardForm/Panel1` | `TPanel` | — | — | `0x463DDA` |
| `auAutoUpgraderWizardForm/Panel1/Image1` | `TImage` | — | — | `0x463E29` |
| `auAutoUpgraderWizardForm/LCurrentFile` | `TGroupBox` | — | — | `0x47D0B6` |
| `auAutoUpgraderWizardForm/LCurrentFile/LDownloadingFileFrom` | `TLabel` | — | — | `0x47D0F9` |
| `auAutoUpgraderWizardForm/LCurrentFile/EstimatedTimeLeftLab` | `TLabel` | — | — | `0x47D135` |
| `auAutoUpgraderWizardForm/LCurrentFile/TransferRateLab` | `TLabel` | — | — | `0x47D171` |
| `auAutoUpgraderWizardForm/LCurrentFile/FileSizeLab` | `TLabel` | — | — | `0x47D1A8` |
| `auAutoUpgraderWizardForm/LCurrentFile/ProgressCurrentFile` | `TProgressBar` | — | — | `0x47D1DB` |
| `auAutoUpgraderWizardForm/LCurrentFile/FileURL` | `TEdit` | — | `Visible=false` · `OnKeyPress="FileURLKeyPress"` | `0x47D228` |
| `auAutoUpgraderWizardForm/LAllFiles` | `TGroupBox` | — | — | `0x47D32C` |
| `auAutoUpgraderWizardForm/LAllFiles/AllDownloading` | `TLabel` | — | — | `0x47D36D` |
| `auAutoUpgraderWizardForm/LAllFiles/ProgressAllFiles` | `TProgressBar` | — | — | `0x47D3A3` |
| `auAutoUpgraderWizardForm/FinishBtn` | `TButton` | — | `Enabled=false` · `OnClick="FinishBtnClick"` | `0x47D3EE` |
| `auAutoUpgraderWizardForm/CancelBtn` | `TButton` | — | `Cancel=true` · `Default=true` · `ModalResult=2` · `Visible=false` · `OnClick="CancelBtnClick"` | `0x47D44E` |

### TChat

资源 `10/TCHAT/0`，VA `0x8B8ED0`。

| 组件路径 | 类 | 标题或提示 | 交互属性及事件 | 重建 PE 偏移 |
|---|---|---|---|---:|
| `Chat` | `TChat` | 互加好友 | `OnCreate="FormCreate"` · `OnShow="FormShow"` | `0x47D4D4` |
| `Chat/MyInfo` | `TLabel` | 我的信息： | — | `0x47D627` |
| `Chat/ChatBox` | `TListView` | 双击添加好友 | `Columns=[{"Caption":"昵称","MaxWidth":180,"MinWidth":180,"Width":180},{"Caption":"信息","MaxWidth":440,"MinWidth":440,"Width":440}]` · `ReadOnly=true` · `OnDblClick="ChatBoxDblClick"` | `0x47D66D` |
| `Chat/SendBtn` | `TButton` | 发送(5秒一次) | `OnClick="SendBtnClick"` | `0x47D79F` |
| `Chat/NoticeBox` | `TMemo` | — | `Lines.Strings=["如果看到这段文字","说明你可能无法与互加好友平台连接","或者服务器正在维护"]` · `ReadOnly=true` | `0x47D80E` |
| `Chat/ALive` | `TCheckBox` | 接收 | `OnClick="ALiveClick"` | `0x47D8C3` |
| `Chat/ClearBtn` | `TButton` | 清空 | `OnClick="ClearBtnClick"` | `0x47D924` |
| `Chat/AutoSendChk` | `TCheckBox` | 每5分钟发送一次   | `Checked=true` · `State="cbChecked"` · `OnClick="AutoSendChkClick"` · `OnKeyPress="AutoSendChkKeyPress"` | `0x47D98A` |
| `Chat/ClientSocket` | `TClientSocket` | — | `OnRead="ClientSocketRead"` · `OnError="ClientSocketError"` | `0x47DA42` |
| `Chat/Timer` | `TTimer` | — | `Enabled=false` · `Interval=300000` · `OnTimer="TimerTimer"` | `0x47DAE4` |

### TCloseTipsFrm

资源 `10/TCLOSETIPSFRM/0`，VA `0x8B9530`。

| 组件路径 | 类 | 标题或提示 | 交互属性及事件 | 重建 PE 偏移 |
|---|---|---|---|---:|
| `CloseTipsFrm` | `TCloseTipsFrm` | QQ农牧餐三合一助手 | `Position="poScreenCenter"` · `OnShow="FormShow"` | `0x47DB34` |
| `CloseTipsFrm/TipsL` | `TLabel` | 距离自动关机还剩 %d 秒 | — | `0x47DCB2` |
| `CloseTipsFrm/Now` | `TButton` | 立即关机 | `ModalResult=1` | `0x47DD78` |
| `CloseTipsFrm/Later` | `TButton` | 取消关机 | `Default=true` · `OnClick="LaterClick"` | `0x47DDD2` |
| `CloseTipsFrm/Timer` | `TTimer` | — | `Enabled=false` · `OnTimer="TimerTimer"` | `0x47DE3E` |

### THotKeyForm

资源 `10/THOTKEYFORM/0`，VA `0x8B987C`。

| 组件路径 | 类 | 标题或提示 | 交互属性及事件 | 重建 PE 偏移 |
|---|---|---|---|---:|
| `HotKeyForm` | `THotKeyForm` | 设置老板键 | `Position="poScreenCenter"` · `OnShow="FormShow"` | `0x47DE80` |
| `HotKeyForm/HotKeyL` | `TsLabel` | 设置老板键： | — | `0x47DFD5` |
| `HotKeyForm/HotKeyEdt` | `THotKey` | — | `HotKey=49233` | `0x47E01E` |
| `HotKeyForm/OKBtn` | `TsButton` | 确定 | `OnClick="OKBtnClick"` | `0x47E080` |

### TLogin

资源 `10/TLOGIN/0`，VA `0x8B9B00`。

| 组件路径 | 类 | 标题或提示 | 交互属性及事件 | 重建 PE 偏移 |
|---|---|---|---|---:|
| `Login` | `TLogin` | 登录 | `Position="poScreenCenter"` · `OnCreate="FormCreate"` · `OnDestroy="FormDestroy"` · `OnShow="FormShow"` | `0x47E104` |
| `Login/LoginSelect` | `TsLabel` | 登录选择： | — | `0x47E29B` |
| `Login/LoginTabs` | `TsPageControl` | — | `ActivePage="NormalLogin"` · `OnChange="LoginTabsChange"` | `0x47E2E7` |
| `Login/LoginTabs/NormalLogin` | `TsTabSheet` | 普通登录 | — | `0x47E392` |
| `Login/LoginTabs/NormalLogin/QQL` | `TsLabel` | QQ帐号 | — | `0x47E3EA` |
| `Login/LoginTabs/NormalLogin/PWDL` | `TsLabel` | QQ密码 | — | `0x47E42B` |
| `Login/LoginTabs/NormalLogin/ClearText` | `TsLabel` | 清除 | `OnClick="ClearTextClick"` | `0x47E46D` |
| `Login/LoginTabs/NormalLogin/NOV` | `TsLabel` | 扫码登录已升级【不掉线】<br>授权后的帐号显示在列表中<br>授权后无需每次扫码<br>选中列表直接点登录 | — | `0x47E55B` |
| `Login/LoginTabs/NormalLogin/PWDEdt` | `TsEdit` | 请输入您的QQ密码 | `MaxLength=16` · `PasswordChar="*"` | `0x47E67D` |
| `Login/LoginTabs/NormalLogin/RememberCheck` | `TsCheckBox` | 记住 | `Checked=true` · `State="cbChecked"` | `0x47E805` |
| `Login/LoginTabs/NormalLogin/LoginTips` | `TsPanel` | 读取验证码 | `Visible=false` | `0x47E8B0` |
| `Login/LoginTabs/NormalLogin/QQEdt` | `TsComboBox` | 请输入您的QQ号 | `ItemIndex=-1` · `OnChange="QQEdtChange"` · `OnExit="QQEdtExit"` · `OnKeyPress="VCodeEdtKeyPress"` | `0x47E92A` |
| `Login/LoginTabs/NormalLogin/WebBrowser_JS` | `TWebBrowser` | — | — | `0x47EB2E` |
| `Login/LoginTabs/SpeedLogin` | `TsTabSheet` | 快速登录 | — | `0x47EC21` |
| `Login/LoginTabs/SpeedLogin/SpeedLoginList` | `TsListView` | — | `Columns=[{"Caption":"QQ","Width":100},{"Caption":"昵称","Width":-2,"WidthType":[-2]}]` · `ReadOnly=true` · `OnDblClick="SpeedLoginListDblClick"` | `0x47EC78` |
| `Login/LoginTabs/QRLogin` | `TsTabSheet` | 扫码登录 | — | `0x47EE84` |
| `Login/LoginTabs/QRLogin/QR_Image` | `TImage` | — | `OnClick="QR_ImageClick"` | `0x47EED8` |
| `Login/LoginTabs/QRLogin/QRScanTip` | `TsLabel` | 请使用【手机QQ】扫码登录 | — | `0x47EF1F` |
| `Login/LoginTabs/QRLogin/QRWarning` | `TsLabel` | 扫码登录已升级，超长挂机不掉线 | — | `0x47EFEE` |
| `Login/AutoWork` | `TsCheckBox` | 登录后自动工作 | `Checked=true` · `State="cbChecked"` | `0x47F0BE` |
| `Login/NC` | `TsCheckBox` | 农场 | `Checked=true` · `State="cbChecked"` | `0x47F16E` |
| `Login/MC` | `TsCheckBox` | 牧场 | `Checked=true` · `State="cbChecked"` | `0x47F20E` |
| `Login/LoginBtn` | `TsButton` | 登录<br>登录助手 | `Default=true` · `OnClick="LoginBtnClick"` | `0x47F2AF` |
| `Login/CloseBtn` | `TsButton` | 取消<br>取消登录 | `Cancel=true` · `OnClick="CloseBtnClick"` | `0x47F34D` |
| `Login/Timer` | `TTimer` | — | `Interval=10` · `OnTimer="TimerTimer"` | `0x47F3EB` |
| `Login/ClientSocket` | `TClientSocket` | — | `OnConnect="ClientSocketConnect"` · `OnRead="ClientSocketRead"` · `OnError="ClientSocketError"` | `0x47F428` |

### TMain

资源 `10/TMAIN/0`，VA `0x8BAED4`。

| 组件路径 | 类 | 标题或提示 | 交互属性及事件 | 重建 PE 偏移 |
|---|---|---|---|---:|
| `Main` | `TMain` | — | `Position="poScreenCenter"` · `OnCloseQuery="FormCloseQuery"` · `OnCreate="FormCreate"` · `OnDestroy="FormDestroy"` · `OnShow="FormShow"` | `0x47F4D8` |
| `Main/TipsPanel` | `TsPanel` | — | `Visible=false` | `0x47F688` |
| `Main/PanelTips` | `TPanel` | — | `Visible=false` | `0x47F757` |
| `Main/PanelTips/TipsText` | `TLabel` | →请稍候← | — | `0x47F7B0` |
| `Main/PanelTips/TipsProgress` | `TProgressBar` | — | `Max=12` | `0x47F86F` |
| `Main/MainPages` | `TsPageControl` | — | `ActivePage="NC"` | `0x47F8CB` |
| `Main/MainPages/NC` | `TsTabSheet` | 农场 | — | `0x47F961` |
| `Main/MainPages/NC/NCTopPanel` | `TsPanel` | — | — | `0x47F9AC` |
| `Main/MainPages/NC/NCTopPanel/NCBag` | `TsSpeedButton` | 背包<br>我的物品 | `OnClick="NCBagClick"` | `0x47FA23` |
| `Main/MainPages/NC/NCTopPanel/NCStorage` | `TsSpeedButton` | 仓库<br>我的仓库 | `OnClick="NCStorageClick"` | `0x47FAD7` |
| `Main/MainPages/NC/NCTopPanel/NCShop` | `TsSpeedButton` | 商店<br>查看商店 | `OnClick="NCShopClick"` | `0x47FB94` |
| `Main/MainPages/NC/NCTopPanel/NCOption` | `TsSpeedButton` | 设置<br>农场设置 | `OnClick="NCOptionClick"` | `0x47FC4B` |
| `Main/MainPages/NC/NCTopPanel/NCLoginBtn` | `TsSpeedButton` | 登录<br>登录QQ农场 | `OnClick="NCLoginBtnClick"` | `0x47FD06` |
| `Main/MainPages/NC/NCTopPanel/Image1` | `TImage` | — | `OnClick="ImageClick"` · `OnMouseMove="Image1MouseMove"` | `0x47FDC8` |
| `Main/MainPages/NC/NCBottomLog` | `TsPanel` | — | — | `0x47FE2A` |
| `Main/MainPages/NC/NCBottomLog/NCLog` | `TRichEdit` | — | `ReadOnly=true` | `0x47FE97` |
| `Main/MainPages/NC/NCTStatusBar` | `TsStatusBar` | — | `Panels=[]` | `0x47FF76` |
| `Main/MainPages/NC/NCTStatusBar/NCPanel` | `TsPanel` | — | — | `0x47FFF4` |
| `Main/MainPages/NC/NCTStatusBar/NCPanel/BBSNCText` | `TsWebLabel` | — | — | `0x480072` |
| `Main/MainPages/NC/NCTStatusBar/NCPanel/NCTodayMoneyR` | `TsLabel` | 0<br>收获+偷取 | — | `0x4801BF` |
| `Main/MainPages/NC/NCTStatusBar/NCPanel/NCTodayMoneyL` | `TsLabel` | 金币： | — | `0x480215` |
| `Main/MainPages/NC/NCTStatusBar/NCPanel/NCTodayExpR` | `TsLabel` | 0<br>收获+帮忙 | `OnClick="NCTodayExpRClick"` | `0x48025E` |
| `Main/MainPages/NC/NCTStatusBar/NCPanel/NCTodayExpL` | `TsLabel` | 经验： | — | `0x4802DF` |
| `Main/MainPages/NC/NCTStatusBar/NCPanel/NCTodayDQL` | `TsLabel` | 点券： | — | `0x480326` |
| `Main/MainPages/NC/NCTStatusBar/NCPanel/NCTodayDQR` | `TsLabel` | 0<br>收获+偷取 | — | `0x48036D` |
| `Main/MainPages/NC/NCBStatusBar` | `TsStatusBar` | — | `Panels=[{"Width":220},{"Text":"操作次数：","Width":110},{"Text":"在线时间：","Width":120},{"Text":"服务器时间：","Width":249}]` | `0x4803C2` |
| `Main/MainPages/NC/NCLeftInfo` | `TsPanel` | — | — | `0x4804A9` |
| `Main/MainPages/NC/NCLeftInfo/NCUserNameL` | `TsLabel` | 昵称： | — | `0x480513` |
| `Main/MainPages/NC/NCLeftInfo/NCUserName` | `TsLabel` | — | — | `0x48055A` |
| `Main/MainPages/NC/NCLeftInfo/NCLevelL` | `TsLabel` | 等级： | — | `0x480597` |
| `Main/MainPages/NC/NCLeftInfo/NCLevel` | `TsLabel` | — | — | `0x4805DC` |
| `Main/MainPages/NC/NCLeftInfo/NCMoneyL` | `TsLabel` | 金币： | — | `0x48060D` |
| `Main/MainPages/NC/NCLeftInfo/NCMoney` | `TsLabel` | — | — | `0x480652` |
| `Main/MainPages/NC/NCLeftInfo/NCExpText` | `TsLabel` | 0/0 | — | `0x480683` |
| `Main/MainPages/NC/NCLeftInfo/Dog` | `TsLabel` | — | — | `0x4806C3` |
| `Main/MainPages/NC/NCLeftInfo/DogL` | `TsLabel` | 狗狗： | — | `0x4806EF` |
| `Main/MainPages/NC/NCLeftInfo/isHungryL` | `TsLabel` | 狗粮： | — | `0x48072F` |
| `Main/MainPages/NC/NCLeftInfo/isHungry` | `TsLabel` | — | — | `0x480774` |
| `Main/MainPages/NC/NCLeftInfo/RPTextL` | `TsLabel` | 点券： | — | `0x4807A5` |
| `Main/MainPages/NC/NCLeftInfo/RPText` | `TsLabel` | — | — | `0x4807E9` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage` | `TsPageControl` | — | `ActivePage="FarmPage"` · `OnChange="FarmFishHivePageChange"` | `0x480819` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/FarmPage` | `TsTabSheet` | 菜地 | — | `0x4808BC` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/FarmPage/FarmList` | `TsListView` | — | `Columns=[{"Caption":"编号","Width":40},{"Caption":"作物名称","Width":100},{"Caption":"等级","Width":40},{"Caption":"季","Width":30},{"Caption":"成熟计时","Width":-2,"WidthType":[-2]}]` · `ReadOnly=true` · `PopupMenu="FarmMenu"` · `OnColumnClick="ListView_ViewColumnClick"` · `OnCompare="ListView_ViewCompare"` · `OnCustomDrawItem="FarmListCustomDrawItem"` | `0x48090D` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/FarmTimePage` | `TsTabSheet` | 时光 | — | `0x480C49` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/FarmTimePage/FarmTimeList` | `TsListView` | — | `Columns=[{"Caption":"编号","Width":40},{"Caption":"作物名称","Width":100},{"Caption":"等级","Width":40},{"Caption":"季","Width":30},{"Caption":"成熟计时","Width":-2,"WidthType":[-2]}]` · `ReadOnly=true` · `PopupMenu="FarmMenu"` · `OnColumnClick="ListView_ViewColumnClick"` · `OnCompare="ListView_ViewCompare"` · `OnCustomDrawItem="FarmListCustomDrawItem"` | `0x480C9E` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/FishPage` | `TsTabSheet` | 鱼塘 | — | `0x480FDE` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/FishPage/Pearl` | `TsLabel` | — | — | `0x48102F` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/FishPage/PearlL` | `TsLabel` | 珍珠： | — | `0x48105D` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/FishPage/FishPearl` | `TsLabel` | — | — | `0x48109F` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/FishPage/FishPearlL` | `TsLabel` | 抽奖倒计时： | — | `0x4810D2` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/FishPage/NewPoolLvel` | `TsLabel` | — | — | `0x48111F` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/FishPage/NewPoolLvelL` | `TsLabel` | 等级： | — | `0x481153` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/FishPage/Mussle` | `TsLabel` | — | — | `0x48119B` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/FishPage/MussleL` | `TsLabel` | 珍珠蚌计时： | — | `0x4811CB` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/FishPage/FishList` | `TsListView` | — | `Columns=[{"Caption":"编号","Width":40},{"Caption":"鱼苗名称","Width":100},{"Caption":"成熟计时","Width":-2,"WidthType":[-2]}]` · `ReadOnly=true` · `PopupMenu="FishMenu"` · `OnColumnClick="ListView_ViewColumnClick"` · `OnCompare="ListView_ViewCompare"` · `OnCustomDrawItem="FishListCustomDrawItem"` | `0x481215` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page` | `TsTabSheet` | 2.0系统 | — | `0x48151D` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages` | `TsPageControl` | — | `ActivePage="Normal"` | `0x481573` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/Normal` | `TsTabSheet` | 常规 | — | `0x4815FC` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/Normal/GroupBox_Tree` | `TGroupBox` | 许愿树 | — | `0x48164B` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/Normal/GroupBox_Tree/WishTreeLevel` | `TsLabel` | — | — | `0x4816AE` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/Normal/GroupBox_Tree/WishTreeLevelL` | `TsLabel` | 等级： | — | `0x4816E4` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/Normal/GroupBox_Tree/NCTreeTime` | `TsLabel` | — | — | `0x48172E` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/Normal/GroupBox_Tree/NCTreeTimeL` | `TsLabel` | 祝福倒计时： | — | `0x481762` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/Normal/GroupBox_Tree/NCTreeStarTime` | `TsLabel` | — | — | `0x4817B0` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/Normal/GroupBox_Tree/NCTreeStarTimeL` | `TsLabel` | 摘星倒计时： | — | `0x4817E8` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/Normal/GroupBox_Tree/MagicStar` | `TsLabel` | — | — | `0x48183A` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/Normal/GroupBox_Tree/MagicStarL` | `TsLabel` | 魔法棒： | — | `0x48186C` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/Normal/GroupBox_Hive` | `TGroupBox` | 蜂巢 | — | `0x4818B5` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/Normal/GroupBox_Hive/NCHiveTimeL` | `TsLabel` | 倒计时： | — | `0x481919` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/Normal/GroupBox_Hive/NCHiveTime` | `TsLabel` | — | — | `0x481963` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/Normal/GroupBox_Hive/NCHiveStatusL` | `TsLabel` | 状态： | — | `0x481997` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/Normal/GroupBox_Hive/NCHiveStatus` | `TsLabel` | — | — | `0x4819E0` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/Normal/GroupBox_Hive/NCHiveLevelL` | `TsLabel` | 等级： | — | `0x481A15` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/Normal/GroupBox_Hive/NCHiveLevel` | `TsLabel` | — | — | `0x481A5E` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/Normal/GroupBox_Hive/NCHiveHoneyL` | `TsLabel` | 蜂蜜量： | — | `0x481A93` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/Normal/GroupBox_Hive/NCHiveHoney` | `TsLabel` | — | — | `0x481ADD` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/Normal/GroupBox_Hive/NCHiveHuaFen` | `TsLabel` | — | — | `0x481B11` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/Normal/GroupBox_Hive/NCHiveHuaFenL` | `TsLabel` | 花粉： | — | `0x481B47` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/Normal/GroupBox_Work` | `TGroupBox` | 加工坊 | — | `0x481B92` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/Normal/GroupBox_Work/NCWorkNumL` | `TsLabel` | 剩加工次数： | — | `0x481BF9` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/Normal/GroupBox_Work/NCWorkNum` | `TsLabel` | — | — | `0x481C45` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/Normal/GroupBox_Work/NCWorkStatusL` | `TsLabel` | 状态： | — | `0x481C77` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/Normal/GroupBox_Work/NCWorkStatus` | `TsLabel` | — | — | `0x481CC0` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/Normal/GroupBox_Work/NCWorkLevelL` | `TsLabel` | 等级： | — | `0x481CF5` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/Normal/GroupBox_Work/NCWorkLevel` | `TsLabel` | — | — | `0x481D3E` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/Normal/GroupBox_Work/RecipeNumL` | `TsLabel` | 我的秘方： | — | `0x481D73` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/Normal/GroupBox_Work/RecipeNum` | `TsLabel` | — | — | `0x481DBD` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/Normal/GroupBox_Work/NCWorkTime` | `TsLabel` | — | — | `0x481DEF` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/Normal/GroupBox_Work/NCWorkTimeL` | `TsLabel` | 倒计时： | — | `0x481E23` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/Normal/GroupBox_Work/NCWorkCD` | `TsLabel` | — | — | `0x481E6D` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/Normal/GroupBox_Work/NCWorkCDL` | `TsLabel` | 冷却剂： | — | `0x481E9F` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/Order` | `TsTabSheet` | 订单 | — | `0x481EE9` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/Order/NCOrderCD` | `TsLabel` | — | — | `0x481F37` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/Order/NCOrderCDL` | `TsLabel` | 刷新卡： | — | `0x481F6A` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/Order/OrderLevelL` | `TsLabel` | 等级： | — | `0x481FB3` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/Order/OrderLevel` | `TsLabel` | — | — | `0x481FFA` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/Order/OrderListView` | `TsListView` | — | `Columns=[{"Caption":"编号","Width":40},{"Caption":"订单详情","Width":120},{"Caption":"订单奖励(+加成)","Width":80},{"Caption":"冷却计时","Width":-2,"WidthType":[-2]}]` · `ReadOnly=true` · `PopupMenu="OrderMenu"` · `OnColumnClick="ListView_ViewColumnClick"` · `OnCompare="ListView_ViewCompare"` · `OnCustomDrawItem="OrderListViewCustomDrawItem"` | `0x48202D` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/Fuse` | `TsTabSheet` | 精华 | — | `0x482369` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/Fuse/FuseSeed` | `TGroupBox` | 种子精华：0 | — | `0x4823B6` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/Fuse/FuseSeed/FuseView` | `TsListView` | — | `Columns=[{"Caption":"编号","Width":40},{"Caption":"种子名称","Width":100},{"Caption":"提取倒计时","Width":-2,"WidthType":[-2]}]` · `ReadOnly=true` · `OnColumnClick="ListView_ViewColumnClick"` · `OnCompare="ListView_ViewCompare"` | `0x48241A` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/Fuse/ExchangeSeed` | `TGroupBox` | 合成区(右键列表进行操作) | — | `0x4826E6` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/Fuse/ExchangeSeed/ExchangeView` | `TsListView` | — | `Columns=[{"Caption":"编号","Width":40},{"Caption":"种子名称","Width":100},{"Caption":"精华","Width":40},{"Caption":"图鉴","Width":-2,"WidthType":[-2]}]` · `ReadOnly=true` · `PopupMenu="FuseMenu"` · `OnColumnClick="ListView_ViewColumnClick"` · `OnCompare="ListView_ViewCompare"` | `0x482760` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/OnSale` | `TsTabSheet` | 小摊 | — | `0x482A5A` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/OnSale/XTExp` | `TsLabel` | — | — | `0x482AA9` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/OnSale/XTExpL` | `TsLabel` | 活力点： | — | `0x482AD8` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/OnSale/XTLevelL` | `TsLabel` | 等级： | — | `0x482B1D` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/OnSale/XTLevel` | `TsLabel` | — | — | `0x482B61` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/OnSale/XTFriCnt` | `TsLabel` | — | — | `0x482B91` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/OnSale/XTStrCnt` | `TsLabel` | — | — | `0x482BC2` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/OnSale/XTStrCntL` | `TsLabel` | 陌生人： | — | `0x482BF4` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/OnSale/XTFriCntL` | `TsLabel` | 好友： | — | `0x482C3C` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/OnSale/XTListView` | `TsListView` | — | `Columns=[{"Caption":"编号","Width":40},{"Caption":"等级","Width":40},{"Caption":"货架","Width":120},{"Caption":"冷却计时","Width":80},{"Caption":"广告计时","Width":-2,"WidthType":[-2]}]` · `ReadOnly=true` · `PopupMenu="XTMenu"` · `OnColumnClick="ListView_ViewColumnClick"` · `OnCompare="ListView_ViewCompare"` · `OnCustomDrawItem="XTListViewCustomDrawItem"` | `0x482C81` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/MagicPool` | `TsTabSheet` | 魔法池 | — | `0x482FC1` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/MagicPool/MPPoolLevel` | `TsLabel` | — | — | `0x483015` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/MagicPool/MPPoolLevelL` | `TsLabel` | 等级： | — | `0x483049` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/MagicPool/MPPKScoreL` | `TsLabel` | 晶石： | — | `0x483091` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/MagicPool/MPPKScore` | `TsLabel` | — | — | `0x4830D7` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/MagicPool/MPPKTimes` | `TsLabel` | — | — | `0x483109` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/MagicPool/MPPKTimesL` | `TsLabel` | 剩余挑战次数： | — | `0x48313C` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/MagicPool/MPLandHero` | `TsPageControl` | — | `ActivePage="MPLand"` | `0x48318B` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/MagicPool/MPLandHero/MPLand` | `TsTabSheet` | 土地 | — | `0x483215` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/MagicPool/MPLandHero/MPLand/MPLandView` | `TsListView` | — | `Columns=[{"Caption":"编号","Width":40},{"Caption":"作物名称","Width":100},{"Caption":"成熟计时","Width":-2,"WidthType":[-2]}]` · `ReadOnly=true` · `OnColumnClick="ListView_ViewColumnClick"` · `OnCompare="ListView_ViewCompare"` | `0x483264` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/MagicPool/MPLandHero/MPHero` | `TsTabSheet` | 守卫 | — | `0x483531` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/MagicPool/MPLandHero/MPHero/MPHeroView` | `TsListView` | — | `Columns=[{"Caption":"编号","Width":40},{"Caption":"守卫名称","Width":100},{"Caption":"攻击力(可洗练)","Width":60},{"Caption":"防御力(可洗练)","Width":60},{"Caption":"体力(可洗练)","Width":-2,"WidthType":[-2]}]` · `ReadOnly=true` · `PopupMenu="MagicPoolMenu"` · `OnColumnClick="ListView_ViewColumnClick"` · `OnCompare="ListView_ViewCompare"` | `0x483580` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/NCQTPages` | `TsTabSheet` | 探险 | — | `0x4838BC` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/NCQTPages/NCQTExp` | `TsLabel` | — | — | `0x48390E` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/NCQTPages/NCQTExpL` | `TsLabel` | 经验： | — | `0x48393F` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/NCQTPages/NCQTUnlockArea` | `TsLabel` | — | — | `0x483983` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/NCQTPages/NCQTUnlockAreaL` | `TsLabel` | 解锁海域： | — | `0x4839BB` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/NCQTPages/NCQTLevel` | `TsLabel` | — | — | `0x483A0A` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/NCQTPages/NCQTLevelL` | `TsLabel` | 等级： | — | `0x483A3C` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/NCQTPages/NCQTMoney` | `TsLabel` | — | — | `0x483A82` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/NCQTPages/NCQTMoneyL` | `TsLabel` | 探险金币： | — | `0x483AB4` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/NCQTPages/NCQTMyOil` | `TsLabel` | — | — | `0x483AFE` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/NCQTPages/NCQTMyOilL` | `TsLabel` | 总燃油： | — | `0x483B31` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/NCQTPages/NCQTPages_innerPages` | `TsPageControl` | — | `ActivePage="NCQTMarinePage"` | `0x483B7A` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/NCQTPages/NCQTPages_innerPages/NCQTMarinePage` | `TsTabSheet` | 潜艇 | — | `0x483C16` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/NCQTPages/NCQTPages_innerPages/NCQTMarinePage/NCQTViewList` | `TsListView` | — | `Columns=[{"Caption":"编号","Width":40},{"Caption":"潜艇状态","Width":195},{"Caption":"倒计时","Width":-2,"WidthType":[-2]}]` · `ReadOnly=true` · `OnColumnClick="ListView_ViewColumnClick"` · `OnCompare="ListView_ViewCompare"` | `0x483C6D` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/NCQTPages/NCQTPages_innerPages/NCQTOrderPage` | `TsTabSheet` | 订单 | — | `0x483F3B` |
| `Main/MainPages/NC/NCLeftInfo/FarmFishHivePage/NC20Page/NC20Pages/NCQTPages/NCQTPages_innerPages/NCQTOrderPage/NCQTOrderViewList` | `TsListView` | — | `Columns=[{"Caption":"编号","Width":40},{"Caption":"订单详情","Width":195},{"Caption":"冷却计时","Width":-2,"WidthType":[-2]}]` · `ReadOnly=true` · `PopupMenu="QTOrderMenu"` · `OnColumnClick="ListView_ViewColumnClick"` · `OnCompare="ListView_ViewCompare"` | `0x483F91` |
| `Main/MainPages/NC/NCLeftInfo/NCRefresh` | `TsButton` | 刷新数据 | `OnClick="NCRefreshClick"` | `0x484282` |
| `Main/MainPages/NC/NCLeftInfo/MyNCBtn` | `TsButton` | 我的农场 | `OnClick="MyNCBtnClick"` | `0x48430B` |
| `Main/MainPages/NC/NCLeftInfo/NCExpBar` | `TProgressBar` | — | — | `0x484399` |
| `Main/MainPages/NC/NCLeftInfo/NCShowTimeStyle` | `TsCheckBox` | 显示成熟时间 | — | `0x4843DB` |
| `Main/MainPages/NC/NCRightInfo` | `TsPanel` | — | — | `0x484477` |
| `Main/MainPages/NC/NCRightInfo/NCSearch` | `TsLabel` | 查找好友： | — | `0x4844E4` |
| `Main/MainPages/NC/NCRightInfo/NCProcessL` | `TsLabel` | 进度： | — | `0x48452D` |
| `Main/MainPages/NC/NCRightInfo/NCProcessText` | `TsLabel` | 0/0 | — | `0x484574` |
| `Main/MainPages/NC/NCRightInfo/NCScanOver` | `TsLabel` | 工作中…… | `Visible=false` | `0x4845B9` |
| `Main/MainPages/NC/NCRightInfo/NCFRe` | `TsLabel` | 检查<br>检查小手列表 | `OnClick="NCFReClick"` | `0x484677` |
| `Main/MainPages/NC/NCRightInfo/NCFriendList` | `TsListView` | 右键菜单更精彩 | `Columns=[{"Caption":"偷/ID"},{"Caption":"昵称","MinWidth":160,"Width":160},{"Caption":"等级","MaxWidth":53,"MinWidth":53,"Width":53},{"Caption":"成熟倒计时","MinWidth":80,"Width":80}]` · `MultiSelect=true` · `ReadOnly=true` · `PopupMenu="WhiteMenu"` · `OnClick="NCFriendListClick"` · `OnColumnClick="ListView_ViewColumnClick"` · `OnCompare="ListView_ViewCompare"` · `OnCustomDrawItem="NCSearchFriendListCustomDrawItem"` · `OnMouseUp="NCFriendListMouseUp"` | `0x484782` |
| `Main/MainPages/NC/NCRightInfo/NCSearchFriendList` | `TsListView` | 右键菜单更精彩 | `Columns=[{"Caption":"偷/ID"},{"Caption":"昵称","MinWidth":160,"Width":160},{"Caption":"等级","MaxWidth":53,"MinWidth":53,"Width":53},{"Caption":"成熟倒计时","MinWidth":80,"Width":80}]` · `MultiSelect=true` · `ReadOnly=true` · `PopupMenu="WhiteMenu"` · `Visible=false` · `OnClick="NCFriendListClick"` · `OnColumnClick="ListView_ViewColumnClick"` · `OnCompare="ListView_ViewCompare"` · `OnCustomDrawItem="NCSearchFriendListCustomDrawItem"` · `OnMouseUp="NCFriendListMouseUp"` | `0x484B26` |
| `Main/MainPages/NC/NCRightInfo/NCStartStopBtn` | `TsButton` | 开始工作 | `OnClick="NCStartStopBtnClick"` | `0x484ED9` |
| `Main/MainPages/NC/NCRightInfo/NCSearchEdt` | `TsEdit` | — | `OnChange="NCSearchEdtChange"` | `0x484FF9` |
| `Main/MainPages/NC/NCRightInfo/NCScanProcessBar` | `TProgressBar` | — | `Max=0` | `0x4851E1` |
| `Main/MainPages/MC` | `TsTabSheet` | 牧场 | — | `0x485234` |
| `Main/MainPages/MC/MCTopPanel` | `TsPanel` | — | — | `0x48527F` |
| `Main/MainPages/MC/MCTopPanel/MCBag` | `TsSpeedButton` | 背包<br>我的物品 | `OnClick="MCBagClick"` | `0x4852F6` |
| `Main/MainPages/MC/MCTopPanel/MCStorage` | `TsSpeedButton` | 仓库<br>我的仓库 | `OnClick="MCStorageClick"` | `0x4853AA` |
| `Main/MainPages/MC/MCTopPanel/MCShop` | `TsSpeedButton` | 商店<br>查看商店 | `OnClick="MCShopClick"` | `0x485467` |
| `Main/MainPages/MC/MCTopPanel/MCOption` | `TsSpeedButton` | 设置<br>牧场设置 | `OnClick="MCOptionClick"` | `0x48551E` |
| `Main/MainPages/MC/MCTopPanel/MCLoginBtn` | `TsSpeedButton` | 登录<br>登录QQ牧场 | `OnClick="MCLoginBtnClick"` | `0x4855D9` |
| `Main/MainPages/MC/MCTopPanel/Image2` | `TImage` | — | `OnClick="ImageClick"` | `0x48569B` |
| `Main/MainPages/MC/MCBottomLog` | `TsPanel` | — | — | `0x4856E0` |
| `Main/MainPages/MC/MCBottomLog/MCLog` | `TRichEdit` | — | `ReadOnly=true` | `0x48574D` |
| `Main/MainPages/MC/MCTStatusBar` | `TsStatusBar` | — | `Panels=[]` | `0x48582C` |
| `Main/MainPages/MC/MCTStatusBar/MCPanel` | `TsPanel` | — | — | `0x4858AA` |
| `Main/MainPages/MC/MCTStatusBar/MCPanel/BBSMCText` | `TsWebLabel` | — | — | `0x485928` |
| `Main/MainPages/MC/MCTStatusBar/MCPanel/MCTodayExpR` | `TsLabel` | 0<br>收获+帮忙 | `OnClick="MCTodayExpRClick"` | `0x485A75` |
| `Main/MainPages/MC/MCTStatusBar/MCPanel/MCTodayMoneyR` | `TsLabel` | 0<br>收获+偷取 | — | `0x485AF6` |
| `Main/MainPages/MC/MCTStatusBar/MCPanel/MCTodayMoneyL` | `TsLabel` | 金币： | — | `0x485B4C` |
| `Main/MainPages/MC/MCTStatusBar/MCPanel/MCTodayExpL` | `TsLabel` | 经验： | — | `0x485B96` |
| `Main/MainPages/MC/MCBStatusBar` | `TsStatusBar` | — | `Panels=[{"Width":220},{"Text":"操作次数：","Width":110},{"Text":"在线时间：","Width":120},{"Text":"服务器时间：","Width":249}]` | `0x485BDF` |
| `Main/MainPages/MC/MCLeftInfo` | `TsPanel` | — | — | `0x485CC6` |
| `Main/MainPages/MC/MCLeftInfo/MCUserNameL` | `TsLabel` | 昵称： | — | `0x485D30` |
| `Main/MainPages/MC/MCLeftInfo/MCUserName` | `TsLabel` | — | — | `0x485D77` |
| `Main/MainPages/MC/MCLeftInfo/MCMoneyL` | `TsLabel` | 金币： | — | `0x485DB4` |
| `Main/MainPages/MC/MCLeftInfo/MCMoney` | `TsLabel` | — | — | `0x485DF9` |
| `Main/MainPages/MC/MCLeftInfo/MCLevelL` | `TsLabel` | 等级： | — | `0x485E2A` |
| `Main/MainPages/MC/MCLeftInfo/MCLevel` | `TsLabel` | — | — | `0x485E6F` |
| `Main/MainPages/MC/MCLeftInfo/MCExpText` | `TsLabel` | 0/0 | — | `0x485EA0` |
| `Main/MainPages/MC/MCLeftInfo/isWorkOffL` | `TsLabel` | 工资： | — | `0x485EE0` |
| `Main/MainPages/MC/MCLeftInfo/isWorkOff` | `TsLabel` | — | — | `0x485F26` |
| `Main/MainPages/MC/MCLeftInfo/HunterL` | `TsLabel` | 猎人： | — | `0x485F58` |
| `Main/MainPages/MC/MCLeftInfo/Hunter` | `TsLabel` | — | — | `0x485F9B` |
| `Main/MainPages/MC/MCLeftInfo/FoodL` | `TsLabel` | 牧草： | — | `0x485FCA` |
| `Main/MainPages/MC/MCLeftInfo/FoodR` | `TsLabel` | 0 | — | `0x48600C` |
| `Main/MainPages/MC/MCLeftInfo/MCRefresh` | `TsButton` | 刷新数据 | `OnClick="MCRefreshClick"` | `0x486046` |
| `Main/MainPages/MC/MCLeftInfo/MyMCBtn` | `TsButton` | 我的牧场 | `OnClick="MyMCBtnClick"` | `0x4860CF` |
| `Main/MainPages/MC/MCLeftInfo/MCExpBar` | `TProgressBar` | — | — | `0x486154` |
| `Main/MainPages/MC/MCLeftInfo/ResearchAnimalsPage` | `TsPageControl` | — | `ActivePage="Animals_page"` | `0x486196` |
| `Main/MainPages/MC/MCLeftInfo/ResearchAnimalsPage/Animals_page` | `TsTabSheet` | 动物 | — | `0x48621F` |
| `Main/MainPages/MC/MCLeftInfo/ResearchAnimalsPage/Animals_page/AnimalList` | `TsListView` | — | `Columns=[{"Caption":"编号","Width":40},{"Caption":"动物名称","Width":60},{"Caption":"等级"},{"Caption":"生产次数","Width":80},{"Caption":"赶产计时","Width":-2,"WidthType":[-2]}]` · `ReadOnly=true` · `PopupMenu="PastureMenu"` · `OnColumnClick="ListView_ViewColumnClick"` · `OnCompare="ListView_ViewCompare"` · `OnCustomDrawItem="AnimalListCustomDrawItem"` | `0x486274` |
| `Main/MainPages/MC/MCLeftInfo/ResearchAnimalsPage/Research_page` | `TsTabSheet` | 科研 | — | `0x4865B5` |
| `Main/MainPages/MC/MCLeftInfo/ResearchAnimalsPage/Research_page/ResearchList` | `TsListView` | — | `Columns=[{"Caption":"编号","Width":40},{"Caption":"动物名称","Width":60},{"Caption":"等级"},{"Caption":"科研计时","Width":-2,"WidthType":[-2]}]` · `ReadOnly=true` · `OnColumnClick="ListView_ViewColumnClick"` · `OnCompare="ListView_ViewCompare"` · `OnCustomDrawItem="AnimalListCustomDrawItem"` | `0x48660B` |
| `Main/MainPages/MC/MCLeftInfo/ResearchAnimalsPage/HightAnimal_Page` | `TsTabSheet` | 大厅 | — | `0x486918` |
| `Main/MainPages/MC/MCLeftInfo/ResearchAnimalsPage/HightAnimal_Page/GoldDL` | `TsLabel` | 金钻： | — | `0x486971` |
| `Main/MainPages/MC/MCLeftInfo/ResearchAnimalsPage/HightAnimal_Page/GoldD` | `TsLabel` | 0 | — | `0x4869B3` |
| `Main/MainPages/MC/MCLeftInfo/ResearchAnimalsPage/HightAnimal_Page/HighAnimalList` | `TsListView` | — | `Columns=[{"Caption":"编号","Width":40},{"Caption":"动物名称","Width":60},{"Caption":"等级"},{"Caption":"饲料"},{"Caption":"收获倒计时","Width":-2,"WidthType":[-2]}]` · `ReadOnly=true` · `OnColumnClick="ListView_ViewColumnClick"` · `OnCompare="ListView_ViewCompare"` | `0x4869EC` |
| `Main/MainPages/MC/MCLeftInfo/ResearchAnimalsPage/Tree` | `TsTabSheet` | 大树 | — | `0x486CE5` |
| `Main/MainPages/MC/MCLeftInfo/ResearchAnimalsPage/Tree/GoldB` | `TsLabel` | 0 | — | `0x486D32` |
| `Main/MainPages/MC/MCLeftInfo/ResearchAnimalsPage/Tree/GoldBL` | `TsLabel` | 金钻： | — | `0x486D6B` |
| `Main/MainPages/MC/MCLeftInfo/ResearchAnimalsPage/Tree/TreeLv` | `TsLabel` | 0 | — | `0x486DAD` |
| `Main/MainPages/MC/MCLeftInfo/ResearchAnimalsPage/Tree/TreeLvL` | `TsLabel` | 大树等级： | — | `0x486DE8` |
| `Main/MainPages/MC/MCLeftInfo/ResearchAnimalsPage/Tree/Piece` | `TsLabel` | 0 | — | `0x486E30` |
| `Main/MainPages/MC/MCLeftInfo/ResearchAnimalsPage/Tree/PieceL` | `TsLabel` | 羽毛碎片： | — | `0x486E69` |
| `Main/MainPages/MC/MCLeftInfo/ResearchAnimalsPage/Tree/Feather` | `TsLabel` | 0 | — | `0x486EAF` |
| `Main/MainPages/MC/MCLeftInfo/ResearchAnimalsPage/Tree/FeatherL` | `TsLabel` | 飞鸟神羽： | — | `0x486EEB` |
| `Main/MainPages/MC/MCLeftInfo/ResearchAnimalsPage/Tree/TreeListView` | `TsListView` | — | `Columns=[{"Caption":"编号","Width":40},{"Caption":"飞鸟名称","Width":60},{"Caption":"等级"},{"Caption":"倒计时","Width":-2,"WidthType":[-2]}]` · `ReadOnly=true` · `PopupMenu="BirdMenu"` · `OnColumnClick="ListView_ViewColumnClick"` · `OnCompare="ListView_ViewCompare"` | `0x486F34` |
| `Main/MainPages/MC/MCLeftInfo/ResearchAnimalsPage/Sprite` | `TsTabSheet` | 精灵 | — | `0x487228` |
| `Main/MainPages/MC/MCLeftInfo/ResearchAnimalsPage/Sprite/Renqi` | `TsLabel` | 0 | — | `0x487277` |
| `Main/MainPages/MC/MCLeftInfo/ResearchAnimalsPage/Sprite/RenqiL` | `TsLabel` | 人气： | — | `0x4872B1` |
| `Main/MainPages/MC/MCLeftInfo/ResearchAnimalsPage/Sprite/GardenLevel` | `TsLabel` | 0 | — | `0x4872F4` |
| `Main/MainPages/MC/MCLeftInfo/ResearchAnimalsPage/Sprite/GardenLevelL` | `TsLabel` | 花园等级： | — | `0x487334` |
| `Main/MainPages/MC/MCLeftInfo/ResearchAnimalsPage/Sprite/PlayTime` | `TsLabel` | 0/0 | — | `0x487381` |
| `Main/MainPages/MC/MCLeftInfo/ResearchAnimalsPage/Sprite/PlayTimeL` | `TsLabel` | 比赛次数： | — | `0x4873BF` |
| `Main/MainPages/MC/MCLeftInfo/ResearchAnimalsPage/Sprite/MyRate` | `TsLabel` | 0 | — | `0x487408` |
| `Main/MainPages/MC/MCLeftInfo/ResearchAnimalsPage/Sprite/MyRateL` | `TsLabel` | 我的排名： | — | `0x487442` |
| `Main/MainPages/MC/MCLeftInfo/ResearchAnimalsPage/Sprite/SpriteListView` | `TsListView` | — | `Columns=[{"Caption":"编号","Width":40},{"Caption":"精灵名称","Width":60},{"Caption":"等级"},{"Caption":"活力值"},{"Caption":"亲密"},{"Caption":"三围"},{"Caption":"特长"}]` · `ReadOnly=true` · `PopupMenu="SpriteMenu"` · `OnColumnClick="ListView_ViewColumnClick"` · `OnCompare="ListView_ViewCompare"` | `0x487489` |
| `Main/MainPages/MC/MCLeftInfo/MCShowTimeStyle` | `TsCheckBox` | 显示成熟时间 | — | `0x4877A5` |
| `Main/MainPages/MC/MCRightInfo` | `TsPanel` | — | — | `0x487841` |
| `Main/MainPages/MC/MCRightInfo/MCSearch` | `TsLabel` | 查找好友： | — | `0x4878AE` |
| `Main/MainPages/MC/MCRightInfo/MCScanOver` | `TsLabel` | 工作中…… | `Visible=false` | `0x4878F7` |
| `Main/MainPages/MC/MCRightInfo/MCProcessText` | `TsLabel` | 0/0 | — | `0x4879B5` |
| `Main/MainPages/MC/MCRightInfo/MCProcessL` | `TsLabel` | 进度： | — | `0x4879FA` |
| `Main/MainPages/MC/MCRightInfo/MCFRe` | `TsLabel` | 检查<br>检查小手列表 | `OnClick="MCFReClick"` | `0x487A41` |
| `Main/MainPages/MC/MCRightInfo/MCStartStopBtn` | `TsButton` | 开始工作 | `OnClick="MCStartStopBtnClick"` | `0x487B4C` |
| `Main/MainPages/MC/MCRightInfo/MCFriendList` | `TsListView` | 右键菜单更精彩 | `Columns=[{"Caption":"偷/ID"},{"Caption":"昵称","MinWidth":155,"Width":155},{"Caption":"等级","MaxWidth":53,"MinWidth":53,"Width":53},{"Caption":"赶产倒计时","MinWidth":85,"Width":85}]` · `MultiSelect=true` · `ReadOnly=true` · `PopupMenu="WhiteMenu"` · `OnClick="MCFriendListClick"` · `OnColumnClick="ListView_ViewColumnClick"` · `OnCompare="ListView_ViewCompare"` · `OnCustomDrawItem="MCSearchFriendListCustomDrawItem"` · `OnMouseUp="MCFriendListMouseUp"` | `0x487C6C` |
| `Main/MainPages/MC/MCRightInfo/MCSearchEdt` | `TsEdit` | — | `OnChange="MCSearchEdtChange"` | `0x488010` |
| `Main/MainPages/MC/MCRightInfo/MCSearchFriendList` | `TsListView` | 右键菜单更精彩 | `Columns=[{"Caption":"偷/ID"},{"Caption":"昵称","MinWidth":155,"Width":155},{"Caption":"等级","MaxWidth":53,"MinWidth":53,"Width":53},{"Caption":"赶产倒计时","MinWidth":85,"Width":85}]` · `MultiSelect=true` · `ReadOnly=true` · `PopupMenu="WhiteMenu"` · `Visible=false` · `OnClick="MCFriendListClick"` · `OnColumnClick="ListView_ViewColumnClick"` · `OnCompare="ListView_ViewCompare"` · `OnCustomDrawItem="MCSearchFriendListCustomDrawItem"` · `OnMouseUp="MCFriendListMouseUp"` | `0x488188` |
| `Main/MainPages/MC/MCRightInfo/MCScanProcessBar` | `TProgressBar` | — | `Max=0` | `0x48853B` |
| `Main/ChatBtn` | `TsButton` | 互加好友 | `OnClick="ChatBtnClick"` | `0x48858F` |
| `Main/ADWindow` | `TWebBrowser` | — | `OnNewWindow2="ADWindowNewWindow2"` | `0x48867F` |
| `Main/RzMenuButton_Speed` | `TRzMenuButton` | 快捷操作 | `OnClick="RzMenuButton_SpeedClick"` · `DropDownMenu="PopupMenu_Speed"` | `0x48878D` |
| `Main/RzTrayIcon` | `TRzTrayIcon` | — | `Enabled=false` · `PopupMenu="TrayMenu"` · `RestoreOn="ticLeftClick"` | `0x488896` |
| `Main/MainUI` | `TsAlphaImageList` | — | `Items=[{"ImageFormat":"ifICO","PixelFormat":"pf24bit","ImgData":{"binary":{"offset":4753781,"size":100663}}},{"ImageFormat":"ifPNG","ImgData":{"binary":{"offset":4854478,"size":19394}}},{"ImageFormat":"ifPNG","ImgData":{"binary":{"offset":4873906,"size":14775}}},{"ImageFormat":"ifPNG","ImgData":{"binary":{"offset":4888715,"size":18240}}},{"ImageFormat":"ifPNG","ImgData":{"binary":{"offset":4906989,"size":22144}}},{"ImageFormat":"ifPNG","ImgData":{"binary":{"offset":4929167,"size":21255}}},{"ImageFormat":"ifPNG","ImgData":{"binary":{"offset":4950456,"size":22378}}},{"ImageFormat":"ifPNG","ImgData":{"binary":{"offset":4972868,"size":13892}}},{"ImageFormat":"ifPNG","ImgData":{"binary":{"offset":4986794,"size":22332}}},{"ImageFormat":"ifPNG","ImgData":{"binary":{"offset":5009160,"size":25632}}},{"ImageFormat":"ifPNG","ImgData":{"binary":{"offset":5034826,"size":28886}}},{"ImageFormat":"ifPNG","ImgData":{"binary":{"offset":5063746,"size":16694}}},{"ImageFormat":"ifPNG","ImgData":{"binary":{"offset":5080474,"size":22482}}},{"ImageFormat":"ifPNG","ImgData":{"binary":{"offset":5102990,"size":21366}}}]` | `0x4888F3` |
| `Main/DishTypeImgList` | `TsAlphaImageList` | — | `Items=[{"ImageFormat":"ifPNG","ImgData":{"binary":{"offset":5124505,"size":10444}}},{"ImageFormat":"ifPNG","ImgData":{"binary":{"offset":5134983,"size":12450}}},{"ImageFormat":"ifPNG","ImgData":{"binary":{"offset":5147467,"size":12750}}},{"ImageFormat":"ifPNG","ImgData":{"binary":{"offset":5160251,"size":12556}}},{"ImageFormat":"ifPNG","ImgData":{"binary":{"offset":5172841,"size":12891}}},{"ImageFormat":"ifPNG","ImgData":{"binary":{"offset":5185766,"size":13405}}},{"ImageFormat":"ifPNG","ImgData":{"binary":{"offset":5199205,"size":13358}}}]` | `0x4E3123` |
| `Main/Timer` | `TTimer` | — | `OnTimer="TimerTimer"` | `0x4F89B2` |
| `Main/auAutoUpgrader` | `TauAutoUpgrader` | — | — | `0x4F89E4` |
| `Main/TrayMenu` | `TPopupMenu` | — | — | `0x4F8AA1` |
| `Main/TrayMenu/N13` | `TMenuItem` | 最小化 | `OnClick="N13Click"` | `0x4F8AF7` |
| `Main/TrayMenu/N1` | `TMenuItem` | 显示 | `OnClick="N1Click"` | `0x4F8B2C` |
| `Main/TrayMenu/N2` | `TMenuItem` | 退出 | `OnClick="N2Click"` | `0x4F8B5D` |
| `Main/MyRefresh` | `TTimer` | — | `Enabled=false` · `Interval=900000` | `0x4F8B8F` |
| `Main/CheckTime` | `TTimer` | — | `Enabled=false` · `Interval=7200000` · `OnTimer="CheckTimeTimer"` | `0x4F8BC8` |
| `Main/WhiteMenu` | `TPopupMenu` | — | `OnPopup="WhiteMenuPopup"` | `0x4F8C19` |
| `Main/WhiteMenu/N3` | `TMenuItem` | 加入白名单 | `OnClick="N3Click"` | `0x4F8C9F` |
| `Main/WhiteMenu/N4` | `TMenuItem` | 从白名单去除 | `OnClick="N4Click"` | `0x4F8CD6` |
| `Main/WhiteMenu/N7` | `TMenuItem` | - | — | `0x4F8D0F` |
| `Main/WhiteMenu/N8` | `TMenuItem` | 给好友加满牧草 | `OnClick="N8Click"` | `0x4F8D29` |
| `Main/WhiteMenu/N14` | `TMenuItem` | - | — | `0x4F8D64` |
| `Main/WhiteMenu/N15` | `TMenuItem` | 加入祝福(加工次数)名单 | `OnClick="N15Click"` | `0x4F8D7F` |
| `Main/WhiteMenu/N32` | `TMenuItem` | 赠送加工次数 | `OnClick="N32Click"` | `0x4F8DC6` |
| `Main/WhiteMenu/N38` | `TMenuItem` | - | — | `0x4F8E01` |
| `Main/WhiteMenu/N39` | `TMenuItem` | 删除好友 | `OnClick="N39Click"` | `0x4F8E1C` |
| `Main/LinkTime` | `TTimer` | — | `Enabled=false` · `Interval=100` · `OnTimer="LinkTimeTimer"` | `0x4F8E54` |
| `Main/ADOConnection` | `TADOConnection` | — | — | `0x4F8EA0` |
| `Main/MyNC` | `TTimer` | — | `Enabled=false` · `Interval=600000` · `OnTimer="MyNCTimer"` | `0x4F8F82` |
| `Main/MyMC` | `TTimer` | — | `Enabled=false` · `Interval=600000` · `OnTimer="MyMCTimer"` | `0x4F8FC8` |
| `Main/NCRest` | `TTimer` | — | `Enabled=false` · `Interval=7200000` · `OnTimer="NCRestTimer"` | `0x4F900F` |
| `Main/MCRest` | `TTimer` | — | `Enabled=false` · `Interval=7200000` · `OnTimer="MCRestTimer"` | `0x4F9059` |
| `Main/ExitApp` | `TTimer` | — | `Tag=1800` · `Enabled=false` · `OnTimer="ExitAppTimer"` | `0x4F90A3` |
| `Main/FarmMenu` | `TPopupMenu` | — | `OnPopup="FarmMenuPopup"` | `0x4F90E9` |
| `Main/FarmMenu/N6` | `TMenuItem` | 翻地 | `OnClick="N6Click"` | `0x4F916C` |
| `Main/FarmMenu/N9` | `TMenuItem` | - | — | `0x4F919D` |
| `Main/FarmMenu/N10` | `TMenuItem` | 翻地刷经验 | `OnClick="N10Click"` | `0x4F91B7` |
| `Main/PastureMenu` | `TPopupMenu` | — | `OnPopup="PastureMenuPopup"` | `0x4F91F1` |
| `Main/PastureMenu/MenuItem1` | `TMenuItem` | 捐赠 | `OnClick="MenuItem1Click"` | `0x4F927B` |
| `Main/PastureMenu/N11` | `TMenuItem` | - | — | `0x4F92BA` |
| `Main/PastureMenu/N12` | `TMenuItem` | 捐赠刷经验 | `OnClick="N12Click"` | `0x4F92D5` |
| `Main/FishMenu` | `TPopupMenu` | — | `OnPopup="FishMenuPopup"` | `0x4F930F` |
| `Main/FishMenu/MenuItem2` | `TMenuItem` | 捞取 | `OnClick="MenuItem2Click"` | `0x4F9392` |
| `Main/ApplicationEvents` | `TApplicationEvents` | — | `OnException="ApplicationEventsException"` | `0x4F93D2` |
| `Main/NMPing` | `TNMPing` | — | `OnInvalidHost="NMPingInvalidHost"` · `OnHostUnreachable="NMPingHostUnreachable"` · `OnPing="NMPingPing"` · `OnTimeOut="NMPingTimeOut"` | `0x4F9430` |
| `Main/OrderMenu` | `TPopupMenu` | — | `OnPopup="OrderMenuPopup"` | `0x4F94E6` |
| `Main/OrderMenu/N16` | `TMenuItem` | 提交订单 | `OnClick="N16Click"` | `0x4F9555` |
| `Main/OrderMenu/N17` | `TMenuItem` | 刷新订单 | `OnClick="N17Click"` | `0x4F958C` |
| `Main/OrderMenu/N18` | `TMenuItem` | 使用刷新卡 | `OnClick="N18Click"` | `0x4F95C3` |
| `Main/PopupMenu_Speed` | `TPopupMenu` | — | `OnPopup="PopupMenu_SpeedPopup"` | `0x4F95FD` |
| `Main/PopupMenu_Speed/N21` | `TMenuItem` | 打开助手所在目录 | `OnClick="N21Click"` | `0x4F9677` |
| `Main/PopupMenu_Speed/N19` | `TMenuItem` | 重启助手 | `OnClick="N19Click"` | `0x4F96B6` |
| `Main/PopupMenu_Speed/N20` | `TMenuItem` | 新开助手 | `OnClick="N20Click"` | `0x4F96ED` |
| `Main/PopupMenu_Speed/N22` | `TMenuItem` | - | — | `0x4F9724` |
| `Main/PopupMenu_Speed/N23` | `TMenuItem` | 老板键 | `OnClick="N23Click"` | `0x4F973F` |
| `Main/PopupMenu_Speed/N24` | `TMenuItem` | 问题反馈 | `OnClick="N24Click"` | `0x4F9774` |
| `Main/PopupMenu_Speed/N25` | `TMenuItem` | - | — | `0x4F97AB` |
| `Main/PopupMenu_Speed/N26` | `TMenuItem` | 使用条例 | `OnClick="N26Click"` | `0x4F97C6` |
| `Main/PopupMenu_Speed/N30` | `TMenuItem` | 帮助 | `OnClick="N30Click"` | `0x4F97FD` |
| `Main/FuseMenu` | `TPopupMenu` | — | `OnPopup="FuseMenuPopup"` | `0x4F9831` |
| `Main/FuseMenu/N27` | `TMenuItem` | 合成 | `OnClick="N27Click"` | `0x4F989E` |
| `Main/FuseMenu/N28` | `TMenuItem` | - | — | `0x4F98D1` |
| `Main/FuseMenu/N29` | `TMenuItem` | 刷新 | `OnClick="N29Click"` | `0x4F98EC` |
| `Main/XTMenu` | `TPopupMenu` | — | `OnPopup="XTMenuPopup"` | `0x4F9920` |
| `Main/XTMenu/N33` | `TMenuItem` | 打广告 | `OnClick="N33Click"` | `0x4F9989` |
| `Main/XTMenu/N35` | `TMenuItem` | 下架 | `OnClick="N35Click"` | `0x4F99BE` |
| `Main/BirdMenu` | `TPopupMenu` | — | `OnPopup="BirdMenuPopup"` | `0x4F99F2` |
| `Main/BirdMenu/N34` | `TMenuItem` | 升级飞鸟 | `OnClick="N34Click"` | `0x4F9A5F` |
| `Main/SpriteMenu` | `TPopupMenu` | — | `OnPopup="SpriteMenuPopup"` | `0x4F9A97` |
| `Main/SpriteMenu/N109` | `TMenuItem` | 使用精灵药水×10 | `OnClick="N109Click"` | `0x4F9B08` |
| `Main/SpriteMenu/N110` | `TMenuItem` | 使用精灵药水×100 | `OnClick="N110Click"` | `0x4F9B4B` |
| `Main/SpriteMenu/N101` | `TMenuItem` | 使用精灵药水×500 | `OnClick="N101Click"` | `0x4F9B90` |
| `Main/MagicPoolMenu` | `TPopupMenu` | — | — | `0x4F9BD6` |
| `Main/MagicPoolMenu/MenuItem3` | `TMenuItem` | 洗练到任意一项为0 | `OnClick="MenuItem3Click"` | `0x4F9C30` |
| `Main/MagicPoolMenu/N36` | `TMenuItem` | 把所有项都洗到0 | `OnClick="N36Click"` | `0x4F9C7D` |
| `Main/TimerCheckUpdate` | `TTimer` | — | `Interval=7200000` · `OnTimer="TimerCheckUpdateTimer"` | `0x4F9CBD` |
| `Main/sSkinManager` | `TsSkinManager` | — | — | `0x4F9D13` |
| `Main/QTOrderMenu` | `TPopupMenu` | — | `OnPopup="OrderMenuPopup"` | `0x4FA12A` |
| `Main/QTOrderMenu/MenuItem4` | `TMenuItem` | 刷新订单 | `OnClick="MenuItem4Click"` | `0x4FA19A` |
| `Main/IdAntiFreeze` | `TIdAntiFreeze` | — | — | `0x4FA1DE` |
| `Main/IdSSLIOHandlerSocketOpenSSL1` | `TIdSSLIOHandlerSocketOpenSSL` | — | — | `0x4FA218` |

### TMCOptionForm

资源 `10/TMCOPTIONFORM/0`，VA `0x935CE8`。

| 组件路径 | 类 | 标题或提示 | 交互属性及事件 | 重建 PE 偏移 |
|---|---|---|---|---:|
| `MCOptionForm` | `TMCOptionForm` | 牧场设置 | `Position="poScreenCenter"` · `OnCreate="FormCreate"` · `OnShow="FormShow"` | `0x4FA2EC` |
| `MCOptionForm/ReSetAll` | `TsLabel` | 还原默认设置 | `OnClick="ReSetAllClick"` | `0x4FA459` |
| `MCOptionForm/SettingTabs` | `TsPageControl` | — | `ActivePage="Base"` | `0x4FA547` |
| `MCOptionForm/SettingTabs/Base` | `TsTabSheet` | 基本设置 | — | `0x4FA5DE` |
| `MCOptionForm/SettingTabs/Base/MyPasture` | `TsGroupBox` | 我的牧场 | — | `0x4FA62F` |
| `MCOptionForm/SettingTabs/Base/MyPasture/RefreshMyFarmR` | `TsLabel` | 分钟刷新我的牧场（防掉线） | — | `0x4FA6CC` |
| `MCOptionForm/SettingTabs/Base/MyPasture/AutoBuyFoodM` | `TsLabel` | 棵时加满 | — | `0x4FA72B` |
| `MCOptionForm/SettingTabs/Base/MyPasture/RefreshMyPasture` | `TsCheckBox` | 每 | `Checked=true` · `State="cbChecked"` · `OnClick="RefreshMyPastureClick"` | `0x4FA776` |
| `MCOptionForm/SettingTabs/Base/MyPasture/RefreshMyPastureEdt` | `TsSpinEdit` | — | `MaxLength=3` · `Text="30"` · `MaxValue=120` · `MinValue=30` · `Value=30` | `0x4FA840` |
| `MCOptionForm/SettingTabs/Base/MyPasture/MyHelp` | `TsCheckBox` | 自动打蚊子和收集便便 | `Checked=true` · `State="cbChecked"` | `0x4FA9E7` |
| `MCOptionForm/SettingTabs/Base/MyPasture/UpWo` | `TsCheckBox` | 自动升级窝 | — | `0x4FAA9B` |
| `MCOptionForm/SettingTabs/Base/MyPasture/UpPe` | `TsCheckBox` | 自动升级棚 | — | `0x4FAB28` |
| `MCOptionForm/SettingTabs/Base/MyPasture/MyPost` | `TsCheckBox` | 赶动物生产 | `Checked=true` · `State="cbChecked"` | `0x4FABB5` |
| `MCOptionForm/SettingTabs/Base/MyPasture/AutoBuyFood` | `TsCheckBox` | 当牧草小于 | `Checked=true` · `State="cbChecked"` | `0x4FAC5F` |
| `MCOptionForm/SettingTabs/Base/MyPasture/AutoBuyFoodLow` | `TsSpinEdit` | — | `MaxLength=4` · `Text="100"` · `Increment=10` · `MaxValue=6600` · `MinValue=10` · `Value=100` | `0x4FAD0D` |
| `MCOptionForm/SettingTabs/Base/MyPasture/AutoBuy` | `TsCheckBox` | 牧草不足花钱购买 | — | `0x4FAEBD` |
| `MCOptionForm/SettingTabs/Base/MyPasture/UseTool` | `TsCheckBox` | 可赶产前智能喂罐头立即赶产收获 | — | `0x4FAF54` |
| `MCOptionForm/SettingTabs/Base/MyPasture/AutoFreshExp` | `TsCheckBox` | 每天自动刷经验（窝动物刷肉鸡） | `OnClick="AutoFreshExpClick"` | `0x4FAFF9` |
| `MCOptionForm/SettingTabs/Base/MyPasture/AutoFreshExpOnly` | `TsCheckBox` | 收获动物后刷经验(刷完按设置放养) | `OnClick="AutoFreshExpOnlyClick"` | `0x4FB0BF` |
| `MCOptionForm/SettingTabs/Base/MyPasture/CloseLoginSign` | `TsCheckBox` | 关闭自动签到 | — | `0x4FB192` |
| `MCOptionForm/SettingTabs/Base/MyPasture/NOHarvest` | `TsCheckBox` | 延迟               分钟收获副产品(适合小号) | `OnClick="NOHarvestClick"` | `0x4FB22C` |
| `MCOptionForm/SettingTabs/Base/MyPasture/NOHarvestEdt` | `TsSpinEdit` | — | `Enabled=false` · `MaxLength=3` · `Text="30"` · `MaxValue=120` · `MinValue=1` · `Value=30` | `0x4FB306` |
| `MCOptionForm/SettingTabs/Base/MyPasture/NOMCFullBag` | `TsCheckBox` | 不开福袋 | — | `0x4FB4B0` |
| `MCOptionForm/SettingTabs/Base/MyPasture/AutoXunBao` | `TsCheckBox` | 自动寻宝 | `Checked=true` · `State="cbChecked"` | `0x4FB543` |
| `MCOptionForm/SettingTabs/Base/FriendPasture` | `TsGroupBox` | 好友牧场 | — | `0x4FB5F0` |
| `MCOptionForm/SettingTabs/Base/FriendPasture/LowLevelR` | `TsLabel` | 级的好友 | — | `0x4FB692` |
| `MCOptionForm/SettingTabs/Base/FriendPasture/ScroungeDelayTo` | `TsLabel` | 至 | — | `0x4FB6DA` |
| `MCOptionForm/SettingTabs/Base/FriendPasture/ScroungeDelayR` | `TsLabel` | 毫秒 | — | `0x4FB722` |
| `MCOptionForm/SettingTabs/Base/FriendPasture/HelpScanR` | `TsLabel` | 分钟刷新可偷、可打蚊子列表（小手） | — | `0x4FB76B` |
| `MCOptionForm/SettingTabs/Base/FriendPasture/FriendHelp` | `TsCheckBox` | 自动打蚊子和收集便便 | `Checked=true` · `State="cbChecked"` | `0x4FB7CD` |
| `MCOptionForm/SettingTabs/Base/FriendPasture/LowLevel` | `TsCheckBox` | 不扫描等级低于 | `OnClick="LowLevelClick"` | `0x4FB885` |
| `MCOptionForm/SettingTabs/Base/FriendPasture/LowLevelEdt` | `TsEdit` | — | `Enabled=false` · `MaxLength=3` · `Text="0"` · `OnKeyPress="LowLevelEdtKeyPress"` | `0x4FB932` |
| `MCOptionForm/SettingTabs/Base/FriendPasture/ScroungeDelay` | `TsCheckBox` | 偷取延时 | `Checked=true` · `State="cbChecked"` · `OnClick="ScroungeDelayClick"` | `0x4FBAD8` |
| `MCOptionForm/SettingTabs/Base/FriendPasture/ScroungeDelayL` | `TsSpinEdit` | — | `Enabled=false` · `MaxLength=3` · `ReadOnly=true` · `Text="100"` · `MaxValue=0` · `MinValue=100` · `Value=100` | `0x4FBBA3` |
| `MCOptionForm/SettingTabs/Base/FriendPasture/ScroungeDelayH` | `TsSpinEdit` | — | `MaxLength=5` · `Text="1000"` · `Increment=100` · `MaxValue=99999` · `MinValue=500` · `Value=1000` | `0x4FBD5A` |
| `MCOptionForm/SettingTabs/Base/FriendPasture/isHunter` | `TsCheckBox` | 有工资不偷 | — | `0x4FBF10` |
| `MCOptionForm/SettingTabs/Base/FriendPasture/HelpScan` | `TsCheckBox` | 每 | `Checked=true` · `State="cbChecked"` · `OnClick="HelpScanClick"` | `0x4FBFA1` |
| `MCOptionForm/SettingTabs/Base/FriendPasture/HelpScanEdt` | `TsSpinEdit` | — | `MaxLength=3` · `Text="60"` · `Increment=5` · `MaxValue=999` · `MinValue=10` · `Value=60` | `0x4FC05B` |
| `MCOptionForm/SettingTabs/Base/FriendPasture/FriendPost` | `TsCheckBox` | 赶动物生产 | `Checked=true` · `State="cbChecked"` · `OnClick="FriendPostClick"` | `0x4FC207` |
| `MCOptionForm/SettingTabs/Base/FriendPasture/FullPost` | `TsCheckBox` | 满经验也赶产 | `Checked=true` · `State="cbChecked"` | `0x4FC2CE` |
| `MCOptionForm/SettingTabs/Base/FriendPasture/AutoFeed` | `TsCheckBox` | 赶产时好友牧草不足帮其添加 | — | `0x4FC37C` |
| `MCOptionForm/SettingTabs/Base/FriendPasture/NoScrounge` | `TsCheckBox` | 不偷取副产品 | `OnClick="NoScroungeClick"` | `0x4FC41E` |
| `MCOptionForm/SettingTabs/Animals` | `TsTabSheet` | 动物设置 | — | `0x4FC4CE` |
| `MCOptionForm/SettingTabs/Animals/HouseWo` | `TsGroupBox` | 窝 | — | `0x4FC522` |
| `MCOptionForm/SettingTabs/Animals/HouseWo/WoAnimal` | `TsCheckBox` | 自动放养动物 | `Checked=true` · `State="cbChecked"` | `0x4FC5CD` |
| `MCOptionForm/SettingTabs/Animals/HouseWo/WoAnimalsView` | `TsListView` | — | `Columns=[{"Caption":"选定"},{"Caption":"动物名称","Width":80},{"Caption":"等级"},{"Caption":"每小时金钱","Width":80},{"Caption":"每小时经验","Width":80},{"Caption":"特殊"},{"Caption":"图鉴"}]` · `ReadOnly=true` · `OnColumnClick="ListView_ViewColumnClick"` · `OnCompare="ListView_ViewCompare"` · `OnSelectItem="WoAnimalsViewSelectItem"` | `0x4FC67A` |
| `MCOptionForm/SettingTabs/Animals/HouseWo/WoBag` | `TRadioButton` | 只放养打钩的幼崽 | — | `0x4FC95D` |
| `MCOptionForm/SettingTabs/Animals/HouseWo/TopLevelWoAnimal` | `TRadioButton` | 放养最高级动物 | — | `0x4FC9C1` |
| `MCOptionForm/SettingTabs/Animals/HouseWo/TopMoneyWoAnimal` | `TRadioButton` | 放养最多金钱动物 | — | `0x4FCA25` |
| `MCOptionForm/SettingTabs/Animals/HouseWo/TopExpWoAnimal` | `TRadioButton` | 放养最多经验动物 | — | `0x4FCA8C` |
| `MCOptionForm/SettingTabs/Animals/HouseWo/WoBagFirst` | `TRadioButton` | 背包内幼崽(按等级高到低) | — | `0x4FCAF1` |
| `MCOptionForm/SettingTabs/Animals/HousePe` | `TsGroupBox` | 棚 | — | `0x4FCB67` |
| `MCOptionForm/SettingTabs/Animals/HousePe/PeAnimal` | `TsCheckBox` | 自动放养动物 | `Checked=true` · `State="cbChecked"` | `0x4FCC13` |
| `MCOptionForm/SettingTabs/Animals/HousePe/PeAnimalsView` | `TsListView` | — | `Columns=[{"Caption":"选定"},{"Caption":"动物名称","Width":80},{"Caption":"等级"},{"Caption":"每小时金钱","Width":80},{"Caption":"每小时经验","Width":80},{"Caption":"特殊"},{"Caption":"图鉴"}]` · `ReadOnly=true` · `OnColumnClick="ListView_ViewColumnClick"` · `OnCompare="ListView_ViewCompare"` · `OnSelectItem="PeAnimalsViewSelectItem"` | `0x4FCCC0` |
| `MCOptionForm/SettingTabs/Animals/HousePe/PeBag` | `TRadioButton` | 只放养打钩的幼崽 | — | `0x4FCFA3` |
| `MCOptionForm/SettingTabs/Animals/HousePe/TopLevelPeAnimal` | `TRadioButton` | 放养最高级动物 | — | `0x4FD007` |
| `MCOptionForm/SettingTabs/Animals/HousePe/TopMoneyPeAnimal` | `TRadioButton` | 放养最多金钱动物 | — | `0x4FD06B` |
| `MCOptionForm/SettingTabs/Animals/HousePe/TopExpPeAnimal` | `TRadioButton` | 放养最多经验动物 | — | `0x4FD0D2` |
| `MCOptionForm/SettingTabs/Animals/HousePe/PeBagFirst` | `TRadioButton` | 背包内幼崽(按等级高到低) | — | `0x4FD137` |
| `MCOptionForm/SettingTabs/Animals/MCBookAnimal` | `TsCheckBox` | 点亮图鉴<br>点亮后会按照下面设置放养 | `OnClick="MCBookAnimalClick"` | `0x4FD1AD` |
| `MCOptionForm/SettingTabs/Animals/LightAllAnimals` | `TsCheckBox` | 点亮3星<br>点亮后会按照下面设置放养 | — | `0x4FD27D` |
| `MCOptionForm/SettingTabs/Animals/AutoGoldAnimal` | `TsCheckBox` | 自动放养金钻窝棚动物<br>点亮后会按照下面设置放养 | — | `0x4FD335` |
| `MCOptionForm/SettingTabs/Animals/MCHBookAnimal` | `TsCheckBox` | 点亮金钻窝棚图鉴<br>点亮后会按照下面设置放养 | — | `0x4FD3FA` |
| `MCOptionForm/SettingTabs/HighAinmalsTree` | `TsTabSheet` | 大厅&#124;大树&#124;花园 | — | `0x4FD4BA` |
| `MCOptionForm/SettingTabs/HighAinmalsTree/HighAinmals` | `TGroupBox` | 饲养大厅 | — | `0x4FD51E` |
| `MCOptionForm/SettingTabs/HighAinmalsTree/HighAinmals/AutoFeedHigh` | `TsCheckBox` | 自动饲养高级动物 | `Checked=true` · `State="cbChecked"` · `OnClick="AutoFeedHighClick"` | `0x4FD581` |
| `MCOptionForm/SettingTabs/HighAinmalsTree/HighAinmals/AutoSaleHigh` | `TsCheckBox` | 自动出售高级动物副产品 | `Checked=true` · `State="cbChecked"` | `0x4FD651` |
| `MCOptionForm/SettingTabs/HighAinmalsTree/HighAinmals/CoinsBuyFeed` | `TRadioButton` | 金币购买饲料 | — | `0x4FD70D` |
| `MCOptionForm/SettingTabs/HighAinmalsTree/HighAinmals/DQBuyFeed` | `TRadioButton` | 点券购买饲料 | — | `0x4FD76C` |
| `MCOptionForm/SettingTabs/HighAinmalsTree/HighAinmals/AutoHighTool` | `TsCheckBox` | 自动使用魔力棒(只用于第一个槽) | `Checked=true` · `State="cbChecked"` | `0x4FD7C8` |
| `MCOptionForm/SettingTabs/HighAinmalsTree/HighAinmals/JZBuyTools` | `TCheckBox` | 金钻购买罐头 | `Checked=true` · `State="cbChecked"` | `0x4FD88F` |
| `MCOptionForm/SettingTabs/HighAinmalsTree/Tree` | `TGroupBox` | 栖息大树 | — | `0x4FD904` |
| `MCOptionForm/SettingTabs/HighAinmalsTree/Tree/AutoCallFlyHelp` | `TsCheckBox` | 自动求助最高级飞鸟协助 | `Checked=true` · `State="cbChecked"` | `0x4FD961` |
| `MCOptionForm/SettingTabs/HighAinmalsTree/Tree/AutoSaleFly` | `TsCheckBox` | 自动出售果实 | `Checked=true` · `State="cbChecked"` | `0x4FDA21` |
| `MCOptionForm/SettingTabs/HighAinmalsTree/Tree/grp_AutoFly` | `TGroupBox` | 自动派遣哪种奖励的飞鸟觅食 | — | `0x4FDAD1` |
| `MCOptionForm/SettingTabs/HighAinmalsTree/Tree/grp_AutoFly/BirdJZ` | `TsCheckBox` | 金钻 | `Checked=true` · `State="cbChecked"` | `0x4FDB39` |
| `MCOptionForm/SettingTabs/HighAinmalsTree/Tree/grp_AutoFly/BirdJB` | `TsCheckBox` | 金币 | `Checked=true` · `State="cbChecked"` | `0x4FDBDC` |
| `MCOptionForm/SettingTabs/HighAinmalsTree/Tree/grp_AutoFly/BirdJY` | `TsCheckBox` | 经验 | `Checked=true` · `State="cbChecked"` | `0x4FDC7F` |
| `MCOptionForm/SettingTabs/HighAinmalsTree/Tree/grp_AutoFly/BirdJL` | `TsCheckBox` | 精力 | `Checked=true` · `State="cbChecked"` | `0x4FDD22` |
| `MCOptionForm/SettingTabs/HighAinmalsTree/Tree/grp_AutoFly/BirdDQ` | `TsCheckBox` | 点券 | `Checked=true` · `State="cbChecked"` | `0x4FDDC6` |
| `MCOptionForm/SettingTabs/HighAinmalsTree/Tree/grp_AutoFly/BirdQYB` | `TsCheckBox` | 奇遇币 | `Checked=true` · `State="cbChecked"` | `0x4FDE69` |
| `MCOptionForm/SettingTabs/HighAinmalsTree/Tree/grp_AutoLevelUp` | `TGroupBox` | 自动升级哪种奖励的飞鸟 | — | `0x4FDF10` |
| `MCOptionForm/SettingTabs/HighAinmalsTree/Tree/grp_AutoLevelUp/LevelUpJZ` | `TsCheckBox` | 金钻 | `Checked=true` · `State="cbChecked"` | `0x4FDF79` |
| `MCOptionForm/SettingTabs/HighAinmalsTree/Tree/grp_AutoLevelUp/LevelUpJB` | `TsCheckBox` | 金币 | `Checked=true` · `State="cbChecked"` | `0x4FE01F` |
| `MCOptionForm/SettingTabs/HighAinmalsTree/Tree/grp_AutoLevelUp/LevelUpJY` | `TsCheckBox` | 经验 | `Checked=true` · `State="cbChecked"` | `0x4FE0C5` |
| `MCOptionForm/SettingTabs/HighAinmalsTree/Tree/grp_AutoLevelUp/LevelUpJL` | `TsCheckBox` | 精力 | `Checked=true` · `State="cbChecked"` | `0x4FE16B` |
| `MCOptionForm/SettingTabs/HighAinmalsTree/Tree/grp_AutoLevelUp/LevelUpDQ` | `TsCheckBox` | 点券 | `Checked=true` · `State="cbChecked"` | `0x4FE212` |
| `MCOptionForm/SettingTabs/HighAinmalsTree/Tree/grp_AutoLevelUp/LevelUpQYB` | `TsCheckBox` | 奇遇币 | `Checked=true` · `State="cbChecked"` | `0x4FE2B8` |
| `MCOptionForm/SettingTabs/HighAinmalsTree/Sprite` | `TGroupBox` | 精灵花园 | — | `0x4FE363` |
| `MCOptionForm/SettingTabs/HighAinmalsTree/Sprite/SpritePlayGame` | `TsCheckBox` | 自动玩耍和比赛(无法玩耍时才比赛) | `Checked=true` · `State="cbChecked"` | `0x4FE3C2` |
| `MCOptionForm/SettingTabs/HighAinmalsTree/Sprite/AutoBuyToy` | `TGroupBox` | 自动购买玩具 | — | `0x4FE48C` |
| `MCOptionForm/SettingTabs/HighAinmalsTree/Sprite/AutoBuyToy/AutoBuyToyJZ` | `TsCheckBox` | 金钻 | `Checked=true` · `State="cbChecked"` | `0x4FE4E5` |
| `MCOptionForm/SettingTabs/HighAinmalsTree/Sprite/AutoBuyToy/AutoBuyToyJB` | `TsCheckBox` | 金币 | `Checked=true` · `State="cbChecked"` | `0x4FE58E` |
| `MCOptionForm/SettingTabs/Research` | `TsTabSheet` | 科研设置 | — | `0x4FE63A` |
| `MCOptionForm/SettingTabs/Research/WoResearchBox` | `TsGroupBox` | 窝科研设置 | — | `0x4FE68F` |
| `MCOptionForm/SettingTabs/Research/WoResearchBox/WoResearchList` | `TsComboBox` | — | `ItemIndex=-1` | `0x4FE709` |
| `MCOptionForm/SettingTabs/Research/WoResearchBox/WoResearch` | `TsCheckBox` | 自动科研 | `Checked=true` · `State="cbChecked"` | `0x4FE8CD` |
| `MCOptionForm/SettingTabs/Research/WoResearchBox/UpWoKY` | `TsCheckBox` | 自动升级窝科研 | — | `0x4FE979` |
| `MCOptionForm/SettingTabs/Research/PeResearchBox` | `TsGroupBox` | 棚科研设置 | — | `0x4FEA0D` |
| `MCOptionForm/SettingTabs/Research/PeResearchBox/PeResearchList` | `TsComboBox` | — | `ItemIndex=-1` | `0x4FEA87` |
| `MCOptionForm/SettingTabs/Research/PeResearchBox/PeResearch` | `TsCheckBox` | 自动科研 | `Checked=true` · `State="cbChecked"` | `0x4FEC4B` |
| `MCOptionForm/SettingTabs/Research/PeResearchBox/UpPeKY` | `TsCheckBox` | 自动升级棚科研 | — | `0x4FECF7` |
| `MCOptionForm/SettingTabs/Sale` | `TsTabSheet` | 出售设置 | — | `0x4FED8C` |
| `MCOptionForm/SettingTabs/Sale/SalePages` | `TsPageControl` | — | `ActivePage="Product_Page"` | `0x4FEDDD` |
| `MCOptionForm/SettingTabs/Sale/SalePages/Product_Page` | `TsTabSheet` | 动物 | — | `0x4FEE6C` |
| `MCOptionForm/SettingTabs/Sale/SalePages/Product_Page/SaveText` | `TsLabel` | 保留规则 | — | `0x4FEEC1` |
| `MCOptionForm/SettingTabs/Sale/SalePages/Product_Page/SaleText` | `TsLabel` | 售出规则 | — | `0x4FEF07` |
| `MCOptionForm/SettingTabs/Sale/SalePages/Product_Page/Dish_Tips` | `TsLabel` | 注：上锁的动物或幼崽无法按本规则出售 | — | `0x4FEF4E` |
| `MCOptionForm/SettingTabs/Sale/SalePages/Product_Page/MCSave` | `TsListBox` | — | `MultiSelect=true` | `0x4FF01D` |
| `MCOptionForm/SettingTabs/Sale/SalePages/Product_Page/MCSale` | `TsListBox` | — | `MultiSelect=true` | `0x4FF191` |
| `MCOptionForm/SettingTabs/Sale/SalePages/Product_Page/AllLTR` | `TsButton` | &gt;&gt;<br>全部售出 | `OnClick="AllLTRClick"` | `0x4FF306` |
| `MCOptionForm/SettingTabs/Sale/SalePages/Product_Page/LTR` | `TsButton` | &gt;<br>售出 | `OnClick="LTRClick"` | `0x4FF3AC` |
| `MCOptionForm/SettingTabs/Sale/SalePages/Product_Page/RTL` | `TsButton` | &lt;<br>保留 | `OnClick="RTLClick"` | `0x4FF448` |
| `MCOptionForm/SettingTabs/Sale/SalePages/Product_Page/AllRTL` | `TsButton` | &lt;&lt;<br>全部保留 | `OnClick="AllRTLClick"` | `0x4FF4E4` |
| `MCOptionForm/SettingTabs/Sale/SalePages/Product_Page/OnlyIHave` | `TsCheckBox` | 仅显示仓库有的 | `Checked=true` · `State="cbChecked"` · `OnClick="OnlyIHaveClick"` | `0x4FF58B` |
| `MCOptionForm/SettingTabs/Sale/SalePages/Product_Page/AutoSale` | `TsCheckBox` | 自动卖出并保留动物或副产品数量 | — | `0x4FF654` |
| `MCOptionForm/SettingTabs/Sale/SalePages/Product_Page/LowEdt` | `TsSpinEdit` | — | `MaxLength=5` · `Text="200"` · `Increment=100` · `MaxValue=99999` · `MinValue=0` · `Value=200` | `0x4FF6FC` |
| `MCOptionForm/SettingTabs/Sale/SalePages/Cub_Page` | `TsTabSheet` | 幼崽 | — | `0x4FF8AA` |
| `MCOptionForm/SettingTabs/Sale/SalePages/Cub_Page/sLabel1` | `TsLabel` | 保留规则 | — | `0x4FF8FB` |
| `MCOptionForm/SettingTabs/Sale/SalePages/Cub_Page/sLabel3` | `TsLabel` | 售出规则 | — | `0x4FF940` |
| `MCOptionForm/SettingTabs/Sale/SalePages/Cub_Page/Cub_Tips` | `TsLabel` | 注：上锁的动物或幼崽无法按本规则出售 | — | `0x4FF986` |
| `MCOptionForm/SettingTabs/Sale/SalePages/Cub_Page/Only3Star` | `TsLabel` | 注：以上列表幼崽都是已经3星，未3星幼崽不会显示 | — | `0x4FFA54` |
| `MCOptionForm/SettingTabs/Sale/SalePages/Cub_Page/MCCubSave` | `TsListBox` | — | `MultiSelect=true` | `0x4FFB2F` |
| `MCOptionForm/SettingTabs/Sale/SalePages/Cub_Page/MCCubSale` | `TsListBox` | — | `MultiSelect=true` | `0x4FFCA6` |
| `MCOptionForm/SettingTabs/Sale/SalePages/Cub_Page/CubAllLTR` | `TsButton` | &gt;&gt;<br>全部售出 | `OnClick="AllLTRClick"` | `0x4FFE1E` |
| `MCOptionForm/SettingTabs/Sale/SalePages/Cub_Page/CubLTR` | `TsButton` | &gt;<br>售出 | `OnClick="LTRClick"` | `0x4FFEC7` |
| `MCOptionForm/SettingTabs/Sale/SalePages/Cub_Page/CubRTL` | `TsButton` | &lt;<br>保留 | `OnClick="RTLClick"` | `0x4FFF66` |
| `MCOptionForm/SettingTabs/Sale/SalePages/Cub_Page/CubAllRTL` | `TsButton` | &lt;&lt;<br>全部保留 | `OnClick="AllRTLClick"` | `0x500005` |
| `MCOptionForm/SettingTabs/Sale/SalePages/Cub_Page/CubOnlyIHave` | `TsCheckBox` | 仅显示背包有的 | `Checked=true` · `State="cbChecked"` · `OnClick="OnlyIHaveClick"` | `0x5000AF` |
| `MCOptionForm/SettingTabs/Sale/SalePages/Cub_Page/AutoCubSale` | `TsCheckBox` | 自动卖出并保留幼崽数量 | — | `0x50017B` |
| `MCOptionForm/SettingTabs/Sale/SalePages/Cub_Page/LowCubEdt` | `TsSpinEdit` | — | `MaxLength=5` · `Text="200"` · `Increment=100` · `MaxValue=99999` · `MinValue=0` · `Value=200` | `0x50021E` |
| `MCOptionForm/SettingTabs/WhiteList` | `TsTabSheet` | 白名单 | — | `0x5003D1` |
| `MCOptionForm/SettingTabs/WhiteList/WhiteListView` | `TsListView` | 双击删除 | `Columns=[{"Caption":"编号","MaxWidth":50,"MinWidth":50},{"Caption":"昵称","MaxWidth":120,"MinWidth":120,"Width":120},{"Caption":"等级","MaxWidth":50,"MinWidth":50},{"Caption":"好友类型","MaxWidth":80,"MinWidth":80,"Width":80}]` · `MultiSelect=true` · `ReadOnly=true` · `OnColumnClick="ListView_ViewColumnClick"` · `OnCompare="ListView_ViewCompare"` · `OnDblClick="WhiteListViewDblClick"` · `OnKeyDown="WhiteListViewKeyDown"` | `0x500425` |
| `MCOptionForm/SettingTabs/WhiteList/DeleteWhite` | `TsButton` | 清空 | `OnClick="DeleteWhiteClick"` | `0x500734` |
| `MCOptionForm/SettingTabs/WhiteList/NoQzoneBtn` | `TsButton` | 全部空间好友 | `OnClick="NoQzoneBtnClick"` | `0x5007BE` |
| `MCOptionForm/SettingTabs/WhiteList/MCWhiteNoHelp` | `TsCheckBox` | 不赶产、不打蚊子、不收集粪便和不抚摸高级动物 | `Checked=true` · `State="cbChecked"` | `0x50084E` |
| `MCOptionForm/SettingTabs/WhiteList/MCWhiteNoScrounge` | `TsCheckBox` | 不偷 | `Checked=true` · `State="cbChecked"` | `0x500922` |
| `MCOptionForm/SettingTabs/WhiteList/MCWhiteGift` | `TsCheckBox` | 不送礼 | `Checked=true` · `State="cbChecked"` | `0x5009D1` |
| `MCOptionForm/SettingTabs/System` | `TsTabSheet` | 系统设置 | — | `0x500A7D` |
| `MCOptionForm/SettingTabs/System/ScanFriendRestText` | `TsLabel` | 个好友休息 | — | `0x500AD0` |
| `MCOptionForm/SettingTabs/System/ScanFriendRestTo` | `TsLabel` | 至 | — | `0x500B22` |
| `MCOptionForm/SettingTabs/System/ScanFriendRestR` | `TsLabel` | 秒 | — | `0x500B6B` |
| `MCOptionForm/SettingTabs/System/ScanFriendDelayText` | `TsLabel` | 翻阅好友牧场间隔 | — | `0x500BB3` |
| `MCOptionForm/SettingTabs/System/ScanFriendDelayTo` | `TsLabel` | 至 | — | `0x500C0C` |
| `MCOptionForm/SettingTabs/System/sLabel2` | `TsLabel` | 毫秒 | — | `0x500C56` |
| `MCOptionForm/SettingTabs/System/CheckServerTimeText` | `TsLabel` | 分钟 | — | `0x500C98` |
| `MCOptionForm/SettingTabs/System/RestDelayM` | `TsLabel` | 分钟休息 | — | `0x500CE6` |
| `MCOptionForm/SettingTabs/System/RestDelayR` | `TsLabel` | 分钟 | — | `0x500D2E` |
| `MCOptionForm/SettingTabs/System/WorkUntilR` | `TsLabel` | 分钟自动执行 | — | `0x500D73` |
| `MCOptionForm/SettingTabs/System/ScanFriendRest` | `TsCheckBox` | 每翻阅 | `Checked=true` · `State="cbChecked"` · `OnClick="ScanFriendRestClick"` | `0x500DC0` |
| `MCOptionForm/SettingTabs/System/ScanFriendEdt` | `TsEdit` | — | `MaxLength=3` · `Text="30"` · `OnKeyPress="LowLevelEdtKeyPress"` | `0x500E8A` |
| `MCOptionForm/SettingTabs/System/ScanFriendRestL` | `TsSpinEdit` | — | `MaxLength=2` · `ReadOnly=true` · `Text="15"` · `MaxValue=20` · `MinValue=10` · `Value=15` | `0x501029` |
| `MCOptionForm/SettingTabs/System/ScanFriendRestH` | `TsSpinEdit` | — | `MaxLength=2` · `Text="20"` · `MaxValue=45` · `MinValue=25` · `Value=20` | `0x5011D7` |
| `MCOptionForm/SettingTabs/System/ScanFriendDelayL` | `TsSpinEdit` | — | `MaxLength=3` · `ReadOnly=true` · `Text="500"` · `MaxValue=999` · `MinValue=500` · `Value=500` | `0x50137B` |
| `MCOptionForm/SettingTabs/System/ScanFriendDelayH` | `TsSpinEdit` | — | `MaxLength=5` · `Text="1000"` · `Increment=100` · `MaxValue=10000` · `MinValue=1000` · `Value=1000` | `0x50152D` |
| `MCOptionForm/SettingTabs/System/CheckServerTime` | `TsCheckBox` | 自动校对时间 间隔 | `Checked=true` · `State="cbChecked"` · `OnClick="CheckServerTimeClick"` | `0x5016E3` |
| `MCOptionForm/SettingTabs/System/CheckServerTimeEdt` | `TsEdit` | — | `MaxLength=3` · `Text="120"` · `OnKeyPress="LowLevelEdtKeyPress"` | `0x5017BB` |
| `MCOptionForm/SettingTabs/System/RestDelay` | `TsCheckBox` | 每工作 | `Checked=true` · `State="cbChecked"` | `0x501961` |
| `MCOptionForm/SettingTabs/System/WorkEdt` | `TsEdit` | — | `MaxLength=3` · `Text="120"` · `OnKeyPress="LowLevelEdtKeyPress"` | `0x501A09` |
| `MCOptionForm/SettingTabs/System/RestDelayEdt` | `TsEdit` | — | `MaxLength=3` · `Text="30"` · `OnKeyPress="LowLevelEdtKeyPress"` | `0x501BA3` |
| `MCOptionForm/SettingTabs/System/WorkUntil` | `TsCheckBox` | 工作 | `Checked=true` · `State="cbChecked"` · `OnClick="WorkUntilClick"` | `0x501D42` |
| `MCOptionForm/SettingTabs/System/TimeEdt` | `TsEdit` | — | `MaxLength=4` · `Text="360"` · `OnKeyPress="LowLevelEdtKeyPress"` | `0x501E01` |
| `MCOptionForm/SettingTabs/System/DoType` | `TsRadioGroup` | 动作 | `ItemIndex=0` · `Items.Strings=["退出程序","关闭电脑"]` | `0x501F9B` |
| `MCOptionForm/SettingTabs/System/OnlyOneTime` | `TsCheckBox` | 仅本次有效 | `Checked=true` · `State="cbChecked"` | `0x50206F` |
| `MCOptionForm/SettingTabs/System/CloseIsMin` | `TsCheckBox` | 关闭时最小化 | — | `0x50211F` |
| `MCOptionForm/OneKeySet` | `TsRadioGroup` | 一键设置 | `Columns=3` · `ItemIndex=0` · `Items.Strings=["默认","秒偷","安全"]` · `OnChanging="OneKeySetChanging"` | `0x5021B7` |
| `MCOptionForm/OKBtn` | `TsButton` | 确定 | `Default=true` · `OnClick="OKBtnClick"` | `0x5022C8` |
| `MCOptionForm/CancelBtn` | `TsButton` | 取消 | `Cancel=true` · `OnClick="CancelBtnClick"` | `0x50234E` |

### TMCShopForm

资源 `10/TMCSHOPFORM/0`，VA `0x93DDE0`。

| 组件路径 | 类 | 标题或提示 | 交互属性及事件 | 重建 PE 偏移 |
|---|---|---|---|---:|
| `MCShopForm` | `TMCShopForm` | 牧场商店 | `Position="poScreenCenter"` · `OnCreate="FormCreate"` · `OnShow="FormShow"` | `0x5023E4` |
| `MCShopForm/ShopPages` | `TsPageControl` | — | `ActivePage="WoAnimal"` | `0x50254D` |
| `MCShopForm/ShopPages/WoAnimal` | `TsTabSheet` | 窝养动物 | — | `0x5025D8` |
| `MCShopForm/ShopPages/WoAnimal/WoAnimalView` | `TsListView` | — | `Columns=[{"Caption":"编号"},{"Caption":"动物名称","Width":120},{"Caption":"等级"},{"Caption":"购价"},{"Caption":"售价"},{"Caption":"金钱/小时","Width":80},{"Caption":"经验/小时","Width":80},{"Caption":"图鉴"}]` · `ReadOnly=true` · `OnColumnClick="ListView_ViewColumnClick"` · `OnCompare="ListView_ViewCompare"` | `0x50262D` |
| `MCShopForm/ShopPages/WoAnimal/WoBuyBtn` | `TsButton` | 购买 | `Default=true` · `OnClick="WoBuyBtnClick"` | `0x5028E1` |
| `MCShopForm/ShopPages/PeAnimal` | `TsTabSheet` | 棚养动物 | — | `0x50296F` |
| `MCShopForm/ShopPages/PeAnimal/PeAnimalView` | `TsListView` | — | `Columns=[{"Caption":"编号"},{"Caption":"动物名称","Width":120},{"Caption":"等级"},{"Caption":"购价"},{"Caption":"售价"},{"Caption":"金钱/小时","Width":80},{"Caption":"经验/小时","Width":80},{"Caption":"图鉴"}]` · `ReadOnly=true` · `OnColumnClick="ListView_ViewColumnClick"` · `OnCompare="ListView_ViewCompare"` | `0x5029C4` |
| `MCShopForm/ShopPages/PeAnimal/PoBuyBtn` | `TsButton` | 购买 | `Default=true` · `OnClick="PoBuyBtnClick"` | `0x502C78` |
| `MCShopForm/ShopPages/Items` | `TsTabSheet` | 装饰 | — | `0x502D06` |
| `MCShopForm/ShopPages/Items/Tips` | `TsLabel` | 温馨提示：性价比为得到1点经验所需金钱，越小越好 | — | `0x502D54` |
| `MCShopForm/ShopPages/Items/ItemsViews` | `TsListView` | — | `Columns=[{"Caption":"选定"},{"Caption":"装饰名称","Width":80},{"Caption":"购价"},{"Caption":"经验"},{"Caption":"性价比(购价÷经验)","Width":120},{"Caption":"我的有效期","Width":80}]` · `ReadOnly=true` · `OnColumnClick="ListView_ViewColumnClick"` · `OnCompare="ListView_ViewCompare"` · `OnCustomDrawItem="ItemsViewsCustomDrawItem"` | `0x502E2A` |
| `MCShopForm/ShopPages/Items/AutoBuyBtn` | `TsBitBtn` | 购买未购装饰 | `OnClick="AutoBuyBtnClick"` | `0x5030F7` |
| `MCShopForm/ShopPages/Items/ItemsBuyBtn` | `TsBitBtn` | 购买选中装饰 | `OnClick="ItemsBuyBtnClick"` | `0x503186` |
| `MCShopForm/ShopPages/Items/ReFreshItem` | `TsBitBtn` | 刷新 | `OnClick="ReFreshItemClick"` | `0x503218` |
| `MCShopForm/NumberTips` | `TsPanel` | — | `Visible=false` | `0x5032A4` |
| `MCShopForm/NumberTips/BuyText` | `TsLabel` | 购买数量 | — | `0x503309` |
| `MCShopForm/NumberTips/BuyEdt` | `TsSpinEdit` | — | `MaxLength=2` · `Text="1"` · `MaxValue=99` · `MinValue=1` · `Value=1` | `0x50334E` |
| `MCShopForm/NumberTips/OKBtn` | `TsButton` | 确定 | `OnClick="OKBtnClick"` | `0x5034E7` |
| `MCShopForm/NumberTips/CancelBtn` | `TsButton` | 取消 | `OnClick="CancelBtnClick"` | `0x503563` |

### TMyBags

资源 `10/TMYBAGS/0`，VA `0x93EFEC`。

| 组件路径 | 类 | 标题或提示 | 交互属性及事件 | 重建 PE 偏移 |
|---|---|---|---|---:|
| `MyBags` | `TMyBags` | 我的背包 | `Position="poScreenCenter"` · `OnCreate="FormCreate"` · `OnShow="FormShow"` | `0x5035F0` |
| `MyBags/ReFreshFishTool` | `TsPageControl` | — | `ActivePage="SeedsStore"` | `0x503751` |
| `MyBags/ReFreshFishTool/SeedsStore` | `TsTabSheet` | 我的种子 | — | `0x503855` |
| `MyBags/ReFreshFishTool/SeedsStore/MoneyText` | `TsLabel` | 选中的种子总价： | — | `0x5038AC` |
| `MyBags/ReFreshFishTool/SeedsStore/Money` | `TsLabel` | — | — | `0x5038FC` |
| `MyBags/ReFreshFishTool/SeedsStore/All` | `TsLabel` | 全选 | `OnClick="AllClick"` | `0x50392B` |
| `MyBags/ReFreshFishTool/SeedsStore/reAll` | `TsLabel` | 反选 | `OnClick="reAllClick"` | `0x503A1B` |
| `MyBags/ReFreshFishTool/SeedsStore/SaleSeed` | `TsButton` | 卖出 | `OnClick="SaleSeedClick"` | `0x503B0F` |
| `MyBags/ReFreshFishTool/SeedsStore/ReFreshSeeds` | `TsButton` | 刷新 | `OnClick="ReFreshSeedsClick"` | `0x503B92` |
| `MyBags/ReFreshFishTool/SeedsStore/LockSeedBtn` | `TsButton` | 锁（种植）<br>锁定后将不播种 | `OnClick="LockSeedBtnClick"` | `0x503C1E` |
| `MyBags/ReFreshFishTool/SeedsStore/LockSaleSeedBtn` | `TsButton` | 锁（出售）<br>锁定后将不卖出 | `OnClick="LockSaleSeedBtnClick"` | `0x503CC6` |
| `MyBags/ReFreshFishTool/SeedsStore/MySeedsViews` | `TsListView` | — | `Columns=[{"Caption":"选定"},{"Caption":"种子名称","Width":80},{"Caption":"不卖"},{"Caption":"不种"},{"Caption":"点亮"},{"Caption":"等级"},{"Caption":"评估分值"},{"Caption":"售价"},{"Caption":"数量"},{"Caption":"订"},{"Caption":"加"},{"Caption":"牧场"}]` · `MultiSelect=true` · `ReadOnly=true` · `OnClick="MySeedsViewsClick"` · `OnColumnClick="ListView_ViewColumnClick"` · `OnCompare="ListView_ViewCompare"` · `OnMouseUp="MySeedsViewsMouseUp"` | `0x503D76` |
| `MyBags/ReFreshFishTool/Fish` | `TsTabSheet` | 我的鱼苗 | — | `0x5040A6` |
| `MyBags/ReFreshFishTool/Fish/Fishes` | `TsListView` | — | `Columns=[{"Caption":"编号"},{"Caption":"鱼苗名称","Width":80},{"Caption":"等级"},{"Caption":"评估分值","Width":80},{"Caption":"数量"}]` · `MultiSelect=true` · `ReadOnly=true` · `OnColumnClick="ListView_ViewColumnClick"` · `OnCompare="ListView_ViewCompare"` | `0x5040F7` |
| `MyBags/ReFreshFishTool/Fish/ReFreshFish` | `TsButton` | 刷新 | `OnClick="ReFreshFishClick"` | `0x504369` |
| `MyBags/ReFreshFishTool/MyTools` | `TsTabSheet` | 我的化肥 | — | `0x5043F4` |
| `MyBags/ReFreshFishTool/MyTools/ToolsViews` | `TsListView` | — | `Columns=[{"Caption":"编号"},{"Caption":"化肥名称","Width":80},{"Caption":"数量"},{"Caption":"备注"}]` · `MultiSelect=true` · `ReadOnly=true` · `OnClick="MySeedsViewsClick"` · `OnColumnClick="ListView_ViewColumnClick"` · `OnCompare="ListView_ViewCompare"` | `0x504448` |
| `MyBags/ReFreshFishTool/MyTools/BuyTools` | `TsButton` | 年费黄钻&#124;VIP领满化肥 | `OnClick="BuyToolsClick"` | `0x5046BA` |
| `MyBags/ReFreshFishTool/MyTools/ReFreshTool` | `TsButton` | 刷新 | `OnClick="ReFreshToolClick"` | `0x504752` |
| `MyBags/ReFreshFishTool/MyFishTools` | `TsTabSheet` | 我的鱼食 | — | `0x5047DD` |
| `MyBags/ReFreshFishTool/MyFishTools/FishsToolViews` | `TsListView` | — | `Columns=[{"Caption":"编号"},{"Caption":"化肥名称","Width":80},{"Caption":"数量"},{"Caption":"备注"}]` · `MultiSelect=true` · `ReadOnly=true` · `OnClick="MySeedsViewsClick"` · `OnColumnClick="ListView_ViewColumnClick"` · `OnCompare="ListView_ViewCompare"` | `0x504835` |
| `MyBags/ReFreshFishTool/MyFishTools/sButton2` | `TsButton` | 刷新 | `OnClick="sButton2Click"` | `0x504AAB` |

### TMyMCBags

资源 `10/TMYMCBAGS/0`，VA `0x940534`。

| 组件路径 | 类 | 标题或提示 | 交互属性及事件 | 重建 PE 偏移 |
|---|---|---|---|---:|
| `MyMCBags` | `TMyMCBags` | 我的背包 | `Position="poScreenCenter"` · `OnCreate="FormCreate"` · `OnShow="FormShow"` | `0x504B38` |
| `MyMCBags/MyBagPages` | `TsPageControl` | — | `ActivePage="MyBag"` | `0x504C9D` |
| `MyMCBags/MyBagPages/MyBag` | `TsTabSheet` | 我的幼崽 | — | `0x504D97` |
| `MyMCBags/MyBagPages/MyBag/All` | `TsLabel` | 全选 | `OnClick="AllClick"` | `0x504DE9` |
| `MyMCBags/MyBagPages/MyBag/reAll` | `TsLabel` | 反选 | `OnClick="reAllClick"` | `0x504ED9` |
| `MyMCBags/MyBagPages/MyBag/MoneyText` | `TsLabel` | 当前选定动物总价： | — | `0x504FCD` |
| `MyMCBags/MyBagPages/MyBag/Money` | `TsLabel` | 0 | — | `0x50501F` |
| `MyMCBags/MyBagPages/MyBag/MyBagViews` | `TsListView` | — | `Columns=[{"Caption":"选定"},{"Caption":"动物名称","Width":120},{"Caption":"窝/棚"},{"Caption":"不卖"},{"Caption":"不养"},{"Caption":"点亮"},{"Caption":"等级"},{"Caption":"数量"},{"Caption":"卖价"},{"Caption":"说明"}]` · `ReadOnly=true` · `OnClick="MyBagViewsClick"` · `OnColumnClick="ListView_ViewColumnClick"` · `OnCompare="ListView_ViewCompare"` · `OnMouseUp="MyBagViewsMouseUp"` | `0x50505A` |
| `MyMCBags/MyBagPages/MyBag/SaleBtn` | `TsButton` | 卖出 | `OnClick="SaleBtnClick"` | `0x50535A` |
| `MyMCBags/MyBagPages/MyBag/ReFreshAnimals` | `TsButton` | 刷新 | `OnClick="ReFreshAnimalsClick"` | `0x5053DC` |
| `MyMCBags/MyBagPages/MyBag/LockAnimalsBtn` | `TsButton` | 锁（放养）<br>锁定后将不放养 | `OnClick="LockAnimalsBtnClick"` | `0x50546C` |
| `MyMCBags/MyBagPages/MyBag/LockSaleAnimalsBtn` | `TsButton` | 锁（出售）<br>锁定后将不卖出 | `OnClick="LockSaleAnimalsBtnClick"` | `0x50551A` |
| `MyMCBags/MyBagPages/MyBag/AllSale` | `TsButton` | 全部卖出<br>自动使用刷倍数卡，然后卖出周末翻倍动物 | `OnClick="AllSaleClick"` | `0x5055D0` |
| `MyMCBags/MyBagPages/MyTools` | `TsTabSheet` | 我的罐头 | — | `0x505687` |
| `MyMCBags/MyBagPages/MyTools/MyToolViews` | `TsListView` | — | `Columns=[{"Caption":"编号"},{"Caption":"罐头名称","Width":120},{"Caption":"数量"},{"Caption":"备注"}]` · `ReadOnly=true` · `OnColumnClick="ListView_ViewColumnClick"` · `OnCompare="ListView_ViewCompare"` | `0x5056DB` |
| `MyMCBags/MyBagPages/MyTools/ReFreshTool` | `TsButton` | 刷新 | `OnClick="ReFreshToolClick"` | `0x505926` |

### TMyMCStorage

资源 `10/TMYMCSTORAGE/0`，VA `0x9413B4`。

| 组件路径 | 类 | 标题或提示 | 交互属性及事件 | 重建 PE 偏移 |
|---|---|---|---|---:|
| `MyMCStorage` | `TMyMCStorage` | 我的仓库 | `Position="poScreenCenter"` · `OnCreate="FormCreate"` · `OnShow="FormShow"` | `0x5059B8` |
| `MyMCStorage/MoneyText` | `TsLabel` | 当前选定动物总价： | — | `0x505B23` |
| `MyMCStorage/Money` | `TsLabel` | 0 | — | `0x505B75` |
| `MyMCStorage/All` | `TsLabel` | 全选 | `OnClick="AllClick"` | `0x505BB0` |
| `MyMCStorage/reAll` | `TsLabel` | 反选 | `OnClick="reAllClick"` | `0x505CA0` |
| `MyMCStorage/MyProductViews` | `TsListView` | — | `Columns=[{"Caption":"选定"},{"Caption":"动物名称","Width":80},{"Caption":"锁"},{"Caption":"等级"},{"Caption":"数量"},{"Caption":"售价"}]` · `ReadOnly=true` · `OnClick="MyProductViewsClick"` · `OnColumnClick="ListView_ViewColumnClick"` · `OnCompare="ListView_ViewCompare"` · `OnMouseUp="MyProductViewsMouseUp"` | `0x505D94` |
| `MyMCStorage/SaleBtn` | `TsButton` | 卖出 | `OnClick="SaleBtnClick"` | `0x506050` |
| `MyMCStorage/ReFreshBtn` | `TsButton` | 刷新 | `OnClick="ReFreshBtnClick"` | `0x5060D1` |
| `MyMCStorage/LockBtn` | `TButton` | 锁定/解锁 | `OnClick="LockBtnClick"` | `0x506159` |
| `MyMCStorage/AllSale` | `TsButton` | 全部卖出<br>自动使用刷倍数卡，然后卖出周末翻倍动物 | `OnClick="AllSaleClick"` | `0x5061C3` |
| `MyMCStorage/WeekendSale` | `TsButton` | 翻倍卖出<br>自动使用刷倍数卡，然后卖出周末翻倍作物 | `Visible=false` · `OnClick="WeekendSaleClick"` | `0x506279` |

### TMyStorage

资源 `10/TMYSTORAGE/0`，VA `0x941D44`。

| 组件路径 | 类 | 标题或提示 | 交互属性及事件 | 重建 PE 偏移 |
|---|---|---|---|---:|
| `MyStorage` | `TMyStorage` | 我的仓库 | `Position="poScreenCenter"` · `OnCreate="FormCreate"` · `OnShow="FormShow"` | `0x506348` |
| `MyStorage/Pages` | `TsPageControl` | — | `ActivePage="Crops"` | `0x5064AF` |
| `MyStorage/Pages/Crops` | `TsTabSheet` | 果实 | — | `0x506533` |
| `MyStorage/Pages/Crops/MoneyText` | `TsLabel` | 选中的果实总价： | — | `0x506581` |
| `MyStorage/Pages/Crops/All` | `TsLabel` | 全选 | `OnClick="AllClick"` | `0x5065D1` |
| `MyStorage/Pages/Crops/reAll` | `TsLabel` | 反选 | `OnClick="reAllClick"` | `0x5066C1` |
| `MyStorage/Pages/Crops/Money` | `TsLabel` | 0 | — | `0x5067B5` |
| `MyStorage/Pages/Crops/MyCropsViews` | `TsListView` | — | `Columns=[{"Caption":"选定"},{"Caption":"果实名称","Width":80},{"Caption":"锁","Width":25},{"Caption":"等级"},{"Caption":"售价"},{"Caption":"数量"},{"Caption":"订"},{"Caption":"加"},{"Caption":"牧场"}]` · `MultiSelect=true` · `ReadOnly=true` · `OnClick="MyCropsViewsClick"` · `OnColumnClick="ListView_ViewColumnClick"` · `OnCompare="ListView_ViewCompare"` · `OnMouseUp="MyCropsViewsMouseUp"` | `0x5067EF` |
| `MyStorage/Pages/Crops/SaleCrop` | `TsButton` | 卖出 | `OnClick="SaleCropClick"` | `0x506AEF` |
| `MyStorage/Pages/Crops/ReFreshCrops` | `TsButton` | 刷新 | `OnClick="ReFreshCropsClick"` | `0x506B72` |
| `MyStorage/Pages/Crops/LockBtn` | `TButton` | 锁定/解锁 | `OnClick="LockBtnClick"` | `0x506BFE` |
| `MyStorage/Pages/Crops/WeekendSale` | `TsButton` | 翻倍卖出<br>自动使用刷倍数卡，然后卖出周末翻倍作物 | `Visible=false` · `OnClick="WeekendSaleClick"` | `0x506C68` |
| `MyStorage/Pages/Fish` | `TsTabSheet` | 成鱼 | — | `0x506D30` |
| `MyStorage/Pages/Fish/SelectAll` | `TsLabel` | 全选 | `OnClick="SelectAllClick"` | `0x506D7D` |
| `MyStorage/Pages/Fish/NoSelect` | `TsLabel` | 反选 | `OnClick="NoSelectClick"` | `0x506E79` |
| `MyStorage/Pages/Fish/FishesText` | `TsLabel` | 选中的成鱼总价： | — | `0x506F73` |
| `MyStorage/Pages/Fish/FishesMoney` | `TsLabel` | 0 | — | `0x506FC4` |
| `MyStorage/Pages/Fish/Fishes` | `TsListView` | — | `Columns=[{"Caption":"选定"},{"Caption":"鱼苗名称","Width":80},{"Caption":"等级"},{"Caption":"锁"},{"Caption":"售价"},{"Caption":"数量","MinWidth":40}]` · `MultiSelect=true` · `ReadOnly=true` · `OnClick="FishesClick"` · `OnColumnClick="ListView_ViewColumnClick"` · `OnCompare="ListView_ViewCompare"` · `OnMouseUp="FishesMouseUp"` | `0x507004` |
| `MyStorage/Pages/Fish/saleBtn` | `TsButton` | 卖出 | `OnClick="saleBtnClick"` | `0x5072C0` |
| `MyStorage/Pages/Fish/ReFreshBtn` | `TsButton` | 刷新 | `OnClick="ReFreshBtnClick"` | `0x507341` |
| `MyStorage/Pages/Fish/FishLockBtn` | `TButton` | 锁定/解锁 | `OnClick="FishLockBtnClick"` | `0x5073C9` |
| `MyStorage/Pages/Work` | `TsTabSheet` | 加工坊成品 | — | `0x50743C` |
| `MyStorage/Pages/Work/RecipeMoneyText` | `TsLabel` | 选中的成品总价： | — | `0x50748F` |
| `MyStorage/Pages/Work/RecipeMoney` | `TsLabel` | 0 | — | `0x5074E5` |
| `MyStorage/Pages/Work/AllRecipe` | `TsLabel` | 全选 | `OnClick="AllRecipeClick"` | `0x507525` |
| `MyStorage/Pages/Work/NORecipe` | `TsLabel` | 反选 | `OnClick="NORecipeClick"` | `0x507621` |
| `MyStorage/Pages/Work/MyRecipeView` | `TsListView` | — | `Columns=[{"Caption":"选定"},{"Caption":"成品名称","Width":80},{"Caption":"等级"},{"Caption":"数量"},{"Caption":"售价"}]` · `MultiSelect=true` · `ReadOnly=true` · `OnClick="MyRecipeViewClick"` · `OnColumnClick="ListView_ViewColumnClick"` · `OnCompare="ListView_ViewCompare"` · `OnMouseUp="MyRecipeViewMouseUp"` | `0x50771B` |
| `MyStorage/Pages/Work/SaleRecipeBtn` | `TsButton` | 卖出 | `OnClick="SaleRecipeBtnClick"` | `0x5079CD` |
| `MyStorage/Pages/Work/ReFreshRecipeBtn` | `TsButton` | 刷新 | `OnClick="ReFreshRecipeBtnClick"` | `0x507A5B` |
| `MyStorage/Pages/Qianting` | `TsTabSheet` | 深海探险矿石 | — | `0x507AF0` |
| `MyStorage/Pages/Qianting/MyStoneView` | `TsListView` | — | `Columns=[{"Caption":"矿石名称","Width":100},{"Caption":"数量","Width":80},{"Caption":"所需深度","Width":80},{"Caption":"产出海域","Width":-2,"WidthType":[-2]}]` · `MultiSelect=true` · `ReadOnly=true` · `OnColumnClick="ListView_ViewColumnClick"` · `OnCompare="ListView_ViewCompare"` | `0x507B49` |
| `MyStorage/Pages/Qianting/ReFreshStoneBtn` | `TsButton` | 刷新 | `OnClick="ReFreshStoneBtnClick"` | `0x507DCF` |

### TNCOptionForm

资源 `10/TNCOPTIONFORM/0`，VA `0x943864`。

| 组件路径 | 类 | 标题或提示 | 交互属性及事件 | 重建 PE 偏移 |
|---|---|---|---|---:|
| `NCOptionForm` | `TNCOptionForm` | — | `Position="poScreenCenter"` · `OnCreate="FormCreate"` · `OnShow="FormShow"` | `0x507E68` |
| `NCOptionForm/ReSetAll` | `TsLabel` | 还原默认设置 | `OnClick="ReSetAllClick"` | `0x507FCA` |
| `NCOptionForm/SettingTabs` | `TsPageControl` | — | `ActivePage="Base"` | `0x5080B8` |
| `NCOptionForm/SettingTabs/Base` | `TsTabSheet` | 基本设置 | — | `0x50814F` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base` | `TsPageControl` | — | `ActivePage="MyFarmPage"` | `0x5081A0` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage` | `TsTabSheet` | 我的农场 | — | `0x508235` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_Farm` | `TGroupBox` | 普通农地 | — | `0x50828C` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_Farm/NCToolFirst` | `TsLabel` | 优先施肥 | — | `0x5082E4` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_Farm/AutoTool` | `TsLabel` | 施肥规则 | — | `0x50832E` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_Farm/AutoFishTool` | `TsLabel` | 鱼食规则 | — | `0x508374` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_Farm/AutoUpgradeText` | `TsLabel` | 自动升 | `OnClick="ScroungeDelayClick"` | `0x5083BF` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_Farm/RefreshMyFarm` | `TsCheckBox` | 每                 分钟刷新我的农场（防掉线） | `Checked=true` · `State="cbChecked"` · `OnClick="RefreshMyFarmClick"` | `0x508440` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_Farm/RefreshMyFarmEdt` | `TsSpinEdit` | — | `MaxLength=3` · `Text="30"` · `MaxValue=120` · `MinValue=15` · `Value=30` | `0x50853E` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_Farm/MyHelp` | `TsCheckBox` | 自动除草、除虫、浇水 | `Checked=true` · `State="cbChecked"` | `0x5086E2` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_Farm/OpenLand` | `TsCheckBox` | 自动扩地 | — | `0x508797` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_Farm/OpenRedLand` | `TsCheckBox` | 红土地 | — | `0x508826` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_Farm/OpenBlackLand` | `TsCheckBox` | 黑土地 | — | `0x5088B7` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_Farm/OpenGlodLand` | `TsCheckBox` | 金土地 | — | `0x50894A` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_Farm/OpenPurpleLand` | `TsCheckBox` | 紫晶地 | — | `0x5089DC` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_Farm/FirstToolBox` | `TsComboBox` | — | `ItemIndex=-1` | `0x508A70` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_Farm/AutoFreshExpOnly` | `TsCheckBox` | 挖地后刷经验(刷完按设置播种) | `OnClick="AutoFreshExpOnlyClick"` | `0x508C32` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_Farm/AutoFreshExp` | `TsCheckBox` | 每天自动刷经验（最后一块地只种牧草） | `OnClick="AutoFreshExpClick"` | `0x508D00` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_Farm/NOHarvest` | `TsCheckBox` | 延迟                   分钟收获(适合小号) | `Checked=true` · `State="cbChecked"` · `OnClick="NOHarvestClick"` | `0x508DCB` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_Farm/NOHarvestEdt` | `TsSpinEdit` | — | `Enabled=false` · `MaxLength=4` · `Text="30"` · `MaxValue=2880` · `MinValue=1` · `Value=30` | `0x508EBA` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_Farm/OpenBlueLand` | `TsCheckBox` | 蓝晶地 | — | `0x509065` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_Farm/AutoToolCmb` | `TsComboBox` | — | `ItemIndex=0` · `Text="不施肥"` · `Items.Strings=["不施肥","收获前施肥","每阶段施肥"]` | `0x5090F7` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_Farm/AutoFishToolCmb` | `TsComboBox` | — | `ItemIndex=0` · `Text="不喂食"` · `Items.Strings=["不喂食","收获前喂食","每阶段喂食"]` | `0x509300` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_Farm/UseDQTool` | `TsCheckBox` | 使用点券肥 | — | `0x50950E` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_Farm/UseDQFishTool` | `TsCheckBox` | 使用点券鱼食 | — | `0x5095A1` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_Farm/OpenBlackGoldLand` | `TsCheckBox` | 黑晶地 | — | `0x50963A` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_Farm/OpenVIPLand` | `TsCheckBox` | VIP土地 | — | `0x5096D1` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_WishTree` | `TGroupBox` | 许愿树 | — | `0x509766` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_WishTree/WishGift` | `TsLabel` | 愿望奖励 | — | `0x5097C1` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_WishTree/NOMakeWish` | `TsCheckBox` | 不许愿 | `OnClick="NOMakeWishClick"` | `0x509807` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_WishTree/WishGiftBox` | `TsComboBox` | — | `ItemIndex=1` · `Text="优先化肥"` · `Items.Strings=["随机许愿","优先化肥","优先鱼食","优先种子","优先经验","优先晶石、扳手"]` | `0x5098B0` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_WishTree/NOToSelfWish` | `TsCheckBox` | 不祝福自家许愿树 | — | `0x509AE6` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_WishTree/NOAllStars` | `TsCheckBox` | 使用魔法棒 | — | `0x509B82` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_WishTree/WishPoolEdt` | `TsComboBox` | — | `ItemIndex=0` · `Text="优先许愿余下进阶"` · `Items.Strings=["优先许愿余下进阶","幸运星用于许愿","幸运星用于进阶","幸运星用于保留"]` | `0x509C16` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_Hive` | `TGroupBox` | 蜂巢 | — | `0x509E50` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_Hive/AutoSellHoney` | `TsLabel` | 蜂蜜用于 | `OnClick="ScroungeDelayClick"` | `0x509EA5` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_Hive/AutoHiveUpgrade` | `TsCheckBox` | 升级蜂巢到                级 | — | `0x509F27` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_Hive/AutoHiveUpgradeEdt` | `TsSpinEdit` | — | `MaxLength=2` · `Text="2"` · `MaxValue=25` · `MinValue=2` · `Value=2` | `0x509FD8` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_Hive/AutoFeedHive` | `TsCheckBox` | 花粉不足用金币加速 | `OnClick="ScroungeDelayClick"` | `0x50A17D` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_Hive/NOPayFeed` | `TsCheckBox` | 用光付费花粉 | `OnClick="NOPayFeedClick"` | `0x50A238` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_Hive/NOPayFeedButFree` | `TsCheckBox` | 免费花粉不足用付费补足 | — | `0x50A2E5` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_Hive/AutoSellHoneyBox` | `TsComboBox` | — | `ItemIndex=0` · `Text="保留"` · `Items.Strings=["保留","出售","升级蜂箱"]` | `0x50A38B` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_Order` | `TGroupBox` | 运输机 | — | `0x50A58F` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_Order/AutoFreshFly` | `TsLabel` | 保留 | — | `0x50A5E7` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_Order/AutoCommitFly` | `TsLabel` | 提交                                                                级订单 | — | `0x50A647` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_Order/AutoUseFlyTool` | `TsCheckBox` | 能提交时使用 | `Enabled=false` · `OnClick="AutoUseFlyToolClick"` | `0x50A6F4` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_Order/AutoCommitFlyID` | `TsComboBox` | — | `ItemIndex=0` · `Text="点券订单"` · `OnChange="AutoCommitFlyIDChange"` · `Items.Strings=["点券订单","点券和金币订单","点券和经验订单","金币订单","金币和经验订单","经验订单","所有订单(不换单)"]` | `0x50A7B4` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_Order/AutoCommit24` | `TsCheckBox` | 固定 | `OnClick="AutoCommit24Click"` | `0x50AA31` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_Order/NOWorkOrder` | `TsCheckBox` | 换掉劣质订单(只对省级及以上订单有效) | — | `0x50AADB` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_Order/AutoUseFlyToolEdt` | `TsComboBox` | — | `Enabled=false` · `ItemIndex=0` · `Text="免费刷新卡"` · `Items.Strings=["免费刷新卡","免费和付费刷新卡"]` | `0x50AB8D` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_Order/AutoFreshFlyEdt` | `TsComboBox` | — | `ItemIndex=0` · `Text="用免费刷新卡加速"` · `Items.Strings=["用免费刷新卡加速","不加速"]` | `0x50ADA5` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_Order/AutoCommit1` | `TsCheckBox` | 村 | `OnClick="AutoCommit24Click"` | `0x50AFB4` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_Order/AutoCommit3` | `TsCheckBox` | 区 | `OnClick="AutoCommit24Click"` | `0x50B05B` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_Order/AutoCommit5` | `TsCheckBox` | 市 | `OnClick="AutoCommit24Click"` | `0x50B102` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_Order/AutoCommit6` | `TsCheckBox` | 省 | `OnClick="AutoCommit24Click"` | `0x50B1AA` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_Order/AutoCommit7` | `TsCheckBox` | 国家 | `OnClick="AutoCommit24Click"` | `0x50B252` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_Order/AutoCommit8` | `TsCheckBox` | 洲际 | `OnClick="AutoCommit24Click"` | `0x50B2FC` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_Other` | `TGroupBox` | 杂项 | — | `0x50B3A7` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_Other/AutoBuy25Tool` | `TsCheckBox` | 【高速肥】少于             用点券买【高速肥礼包】 | `OnClick="AutoBuy25ToolClick"` | `0x50B3FD` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_Other/AutoBuy25ToolEdt` | `TsEdit` | — | `Enabled=false` · `MaxLength=8` · `Text="0"` · `OnKeyPress="LowLevelEdtKeyPress"` | `0x50B4E4` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_Other/AutoYearTool` | `TsCheckBox` | 【年黄钻&#124;VIP】领满【普通肥】 | `Checked=true` · `State="cbChecked"` | `0x50B68E` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_Other/CloseLoginSign` | `TsCheckBox` | 自动签到 | — | `0x50B755` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_Other/AutoExchangeDQ` | `TsCheckBox` | 点券＜              千万自动兑换 | `OnClick="AutoExchangeDQClick"` | `0x50B7EA` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_Other/AutoExchangeDQEdt` | `TsEdit` | — | `Enabled=false` · `MaxLength=3` · `Text="0"` · `OnKeyPress="LowLevelEdtKeyPress"` | `0x50B8BE` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_Other/AutoExchangeDQBox` | `TsComboBox` | — | `Enabled=false` · `ItemIndex=-1` | `0x50BA69` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_Other/NOFullBag` | `TsCheckBox` | 不开福袋 | — | `0x50BC3A` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_Other/AutoBuy25FishTool` | `TsCheckBox` | 【高级鱼食】少于             用点券买【高级鱼食礼包】 | `OnClick="AutoBuy25FishToolClick"` | `0x50BCCA` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_Other/AutoBuy25FishToolEdt` | `TsEdit` | — | `Enabled=false` · `MaxLength=8` · `Text="0"` · `OnKeyPress="LowLevelEdtKeyPress"` | `0x50BDBE` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_Other/BeikeExchangeYouji` | `TsCheckBox` | 贝壳自动兑换有机肥 | `Checked=true` · `State="cbChecked"` | `0x50BF6D` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_TimeFarm` | `TGroupBox` | 时光农地 | — | `0x50C02D` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_TimeFarm/AutoTimeUpgradeText` | `TsLabel` | 自动升 | `OnClick="ScroungeDelayClick"` | `0x50C089` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_TimeFarm/OpenTimeLand` | `TsCheckBox` | 自动扩地 | — | `0x50C10E` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_TimeFarm/AutoFreshTimeExpOnly` | `TsCheckBox` | 挖地后刷经验(刷完按设置播种) | — | `0x50C1A1` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_TimeFarm/Open1Land` | `TsCheckBox` | 1级土地 | — | `0x50C253` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_TimeFarm/Open2Land` | `TsCheckBox` | 2级土地 | — | `0x50C2E4` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_TimeFarm/TimeAutoTool` | `TsCheckBox` | 节气种子最后阶段施肥<br>第一季最后阶段加速5小时左右，智能选择化肥 | — | `0x50C375` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_TimeFarm/Open3Land` | `TsCheckBox` | 3级土地 | — | `0x50C44A` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/MyFarmPage/GroupBox_TimeFarm/Open4Land` | `TsCheckBox` | 4级土地 | — | `0x50C4DB` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/FriendFarmPage` | `TsTabSheet` | 好友农场 | — | `0x50C56E` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/FriendFarmPage/LowLevelR` | `TsLabel` | 级的好友 | — | `0x50C5C9` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/FriendFarmPage/ScroungeDelayTo` | `TsLabel` | 至 | — | `0x50C611` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/FriendFarmPage/ScroungeDelayR` | `TsLabel` | 毫秒 | — | `0x50C659` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/FriendFarmPage/HelpScanR` | `TsLabel` | 分钟刷新可偷、可除草虫列表（小手） | — | `0x50C6A2` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/FriendFarmPage/FriendHelp` | `TsCheckBox` | 自动除草、除虫、浇水 | `Checked=true` · `State="cbChecked"` | `0x50C704` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/FriendFarmPage/LowLevel` | `TsCheckBox` | 不偷取等级低于 | `OnClick="LowLevelClick"` | `0x50C7BC` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/FriendFarmPage/LowLevelEdt` | `TsEdit` | — | `Enabled=false` · `MaxLength=3` · `Text="0"` · `OnKeyPress="LowLevelEdtKeyPress"` | `0x50C868` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/FriendFarmPage/ScroungeDelay` | `TsCheckBox` | 偷取延时 | `Checked=true` · `State="cbChecked"` · `OnClick="ScroungeDelayClick"` | `0x50CA0D` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/FriendFarmPage/ScroungeDelayL` | `TsSpinEdit` | — | `Enabled=false` · `MaxLength=3` · `ReadOnly=true` · `Text="100"` · `MaxValue=0` · `MinValue=100` · `Value=100` | `0x50CAD7` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/FriendFarmPage/ScroungeDelayH` | `TsSpinEdit` | — | `MaxLength=5` · `Text="1000"` · `Increment=100` · `MaxValue=99999` · `MinValue=500` · `Value=1000` | `0x50CC8E` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/FriendFarmPage/isDog` | `TsCheckBox` | 有狗粮不偷 | — | `0x50CE44` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/FriendFarmPage/HelpScan` | `TsCheckBox` | 每 | `Checked=true` · `State="cbChecked"` · `OnClick="HelpScanClick"` | `0x50CED3` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/FriendFarmPage/HelpScanEdt` | `TsSpinEdit` | — | `MaxLength=3` · `Text="60"` · `Increment=5` · `MaxValue=999` · `MinValue=10` · `Value=60` | `0x50CF8D` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/FriendFarmPage/NoScrounge` | `TsCheckBox` | 不偷取果实 | `OnClick="NoScroungeClick"` | `0x50D139` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/FriendFarmPage/NoFish` | `TsCheckBox` | 不偷取鱼 | `OnClick="NoFishClick"` | `0x50D1E5` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/FriendFarmPage/ShangGong` | `TsCheckBox` | 给仙皇小仙等上供 | `OnClick="ShangGongClick"` | `0x50D288` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/FriendFarmPage/NoRedLand` | `TsCheckBox` | 不偷红土地 | — | `0x50D339` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/FriendFarmPage/AutoBad` | `TsCheckBox` | 自动放杂草 | `Checked=true` · `State="cbChecked"` | `0x50D3CC` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/FriendFarmPage/OnlyXianHuang` | `TsCheckBox` | 仅上供仙皇 | `Enabled=false` | `0x50D477` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/FriendFarmPage/NOWish` | `TsCheckBox` | 不帮祝福 | — | `0x50D517` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/FriendFarmPage/NOStealByValue` | `TsCheckBox` | 作物价值高于            才偷取(有狗也偷) | `OnClick="NOStealByValueClick"` | `0x50D5A5` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/FriendFarmPage/NOStealByValueEdt` | `TsEdit` | — | `Enabled=false` · `MaxLength=4` · `Text="0"` · `OnKeyPress="LowLevelEdtKeyPress"` | `0x50D686` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/FriendFarmPage/AlwaysGrass` | `TsCheckBox` | 必须偷牧草 | — | `0x50D832` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/FriendFarmPage/OnlyTuDiGong` | `TsCheckBox` | 仅上供土地公 | `Enabled=false` | `0x50D8C8` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/FriendFarmPage/Always20` | `TsCheckBox` | 必须偷2.0运输机和加工坊果实 | — | `0x50D969` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/FriendFarmPage/OnlyDQFish` | `TsCheckBox` | 只偷点券鱼 | — | `0x50DA11` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/FriendFarmPage/AlwaysDQ` | `TsCheckBox` | 必须偷点券作物 | — | `0x50DAA5` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_Family` | `TsTabSheet` | 家族 | — | `0x50DB3D` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_Family/JZTips` | `TsLabel` | 温馨提示：<br><br>想要晶钻签到的用户，请取消【自动签到】，自行在网页上手动签到 | — | `0x50DB95` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_Family/JZExchange` | `TsCheckBox` | 自动用贡献兑换 | `OnClick="JZExchangeClick"` | `0x50DC8B` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_Family/JZExchangeCmb` | `TsComboBox` | — | `Enabled=false` · `ItemIndex=3` · `Text="红色&白色营养液"` · `Items.Strings=["红色营养液","黄色营养液","白色营养液","红色&白色营养液","黄色&白色营养液"]` | `0x50DD3C` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_Family/AutoJoinFamily` | `TsCheckBox` | 自动申请加入家族 | — | `0x50DF8A` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_Family/GroupBox_Manager` | `TGroupBox` | 族长(副族长&#124;长老) | — | `0x50E027` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_Family/GroupBox_Manager/AutoAcceptFamily` | `TsCheckBox` | 自动审核农场50级以上家族申请 | `Enabled=false` | `0x50E08E` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_Family/GroupBox_Manager/AutoOutFamily` | `TsCheckBox` | 自动踢出不活跃[成员]身份族员(连续三天0贡献) | `Enabled=false` | `0x50E145` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_Family/AutoFamilySignJS` | `TsCheckBox` | 自动签到 | — | `0x50E20C` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_Family/GroupBox_Manager_shop` | `TGroupBox` | 自动用仙币兑换 | — | `0x50E2A4` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_Family/GroupBox_Manager_shop/MP_XB_HMJ` | `TsCheckBox` | 黑魔晶 | — | `0x50E30C` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_Family/GroupBox_Manager_shop/MP_XB_KJD` | `TsCheckBox` | 科技点 | — | `0x50E39A` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_Family/GroupBox_Manager_shop/MP_XB_XXS` | `TsCheckBox` | 星星石 | — | `0x50E428` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_Family/GroupBox_Manager_shop/MP_XB_ZQ` | `TsCheckBox` | 朱雀1阶 | — | `0x50E4B6` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_Family/GroupBox_Manager_shop/MP_XB_SDZZ` | `TsCheckBox` | 速度种子 | — | `0x50E546` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_Family/GroupBox_Manager_shop/MP_XB_SHLJS` | `TsCheckBox` | 深海蓝晶石 | — | `0x50E5D7` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_Family/GroupBox_Manager_shop/MP_XB_SHLBS` | `TsCheckBox` | 深海绿晶石 | — | `0x50E66B` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_Family/GroupBox_Manager_shop/MP_XB_SHHJS` | `TsCheckBox` | 深海黄晶石 | — | `0x50E6FF` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_Family/GroupBox_Manager_shop/MP_XB_QL` | `TsCheckBox` | 青龙1阶 | — | `0x50E793` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_Family/GroupBox_Manager_shop/MP_XB_BH` | `TsCheckBox` | 白虎1阶 | — | `0x50E823` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_Family/GroupBox_Manager_shop/MP_XB_XW` | `TsCheckBox` | 玄武1阶 | — | `0x50E8B3` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_Family/GroupBox_Manager_shop/MP_XB_JLZSJZ` | `TsCheckBox` | 精良战士戒指 | — | `0x50E943` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_Family/GroupBox_Manager_shop/MP_XB_JLZSSP` | `TsCheckBox` | 精良战士饰品 | — | `0x50E9DB` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_Family/GroupBox_Manager_shop/MP_XB_JLKZF` | `TsCheckBox` | 精良狂战斧 | — | `0x50EA73` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_Family/GroupBox_Manager_shop/MP_XB_JLKZRJ` | `TsCheckBox` | 精良狂战盔甲 | — | `0x50EB08` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_Family/GroupBox_Manager_shop/MP_XB_JLKZJZ` | `TsCheckBox` | 精良狂战戒指 | — | `0x50EBA0` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_Family/GroupBox_Manager_shop/MP_XB_JLZSHJ` | `TsCheckBox` | 精良战士盔甲 | — | `0x50EC38` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_Family/GroupBox_Manager_shop/MP_XB_JLZSCJ` | `TsCheckBox` | 精良战士长剑 | — | `0x50ECD0` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_Family/GroupBox_Manager_shop/MP_XB_SSZSJZ` | `TsCheckBox` | 史诗战士戒指 | — | `0x50ED68` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_Family/GroupBox_Manager_shop/MP_XB_SSKZRJ` | `TsCheckBox` | 史诗狂战刃甲 | — | `0x50EE00` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_Family/GroupBox_Manager_shop/MP_XB_GJBJSP` | `TsCheckBox` | 高级暴击碎片 | — | `0x50EE98` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_Family/GroupBox_Manager_shop/MP_XB_GJFYSP` | `TsCheckBox` | 高级格挡碎片 | — | `0x50EF30` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_Family/GroupBox_Manager_shop/MP_XB_SSZSSP` | `TsCheckBox` | 史诗战士饰品 | — | `0x50EFC9` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_Family/GroupBox_Manager_shop/MP_XB_SSKZF` | `TsCheckBox` | 史诗狂战斧 | — | `0x50F061` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_Family/GroupBox_Manager_shop/MP_XB_SSKZJZ` | `TsCheckBox` | 史诗狂战戒指 | — | `0x50F0F6` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_Family/GroupBox_Manager_shop/MP_XB_SSKZSP` | `TsCheckBox` | 史诗狂战饰品 | — | `0x50F18E` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_Family/GroupBox_Manager_shop/MP_XB_GJSBSP` | `TsCheckBox` | 高级闪避碎片 | — | `0x50F226` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_Family/GroupBox_Manager_shop/MP_XB_GJXXSP` | `TsCheckBox` | 高级吸血碎片 | — | `0x50F2BF` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_Family/GroupBox_Manager_shop/MP_XB_TJBJSP` | `TsCheckBox` | 特级暴击碎片 | — | `0x50F358` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_Family/GroupBox_Manager_shop/MP_XB_TJSBSP` | `TsCheckBox` | 特级闪避碎片 | — | `0x50F3F0` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_Family/GroupBox_Manager_shop/MP_XB_SSZSHJ` | `TsCheckBox` | 史诗战士护甲 | — | `0x50F489` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_Family/GroupBox_Manager_shop/MP_XB_TJXXSP` | `TsCheckBox` | 特级吸血碎片 | — | `0x50F521` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_Family/GroupBox_Manager_shop/MP_XB_TJQLSP` | `TsCheckBox` | 特级强力碎片 | — | `0x50F5BA` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_Family/GroupBox_Manager_shop/MP_XB_TJFYSP` | `TsCheckBox` | 特级格挡碎片 | — | `0x50F653` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_Family/GroupBox_Manager_shop/MP_XB_GJQLSP` | `TsCheckBox` | 高级强力碎片 | — | `0x50F6EC` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_Family/GroupBox_Manager_shop/MP_XB_JLKZSP` | `TsCheckBox` | 精良狂战饰品 | — | `0x50F785` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_Family/GroupBox_Manager_shop/MP_XB_SSZSCJ` | `TsCheckBox` | 史诗战士长剑 | — | `0x50F81D` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_Family/GroupBox_Manager_shop/MP_XB_XCMP` | `TsCheckBox` | 炫彩魔瓶 | — | `0x50F8B5` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_Family/GroupBox_Manager_shop/MP_XB_SSJH` | `TsCheckBox` | 三色精华 | — | `0x50F946` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_Family/GroupBox_Manager_shop/MP_XB_TJTLZZ` | `TsCheckBox` | 特级体力种子 | — | `0x50F9D7` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_Family/GroupBox_Manager_shop/MP_XB_TJJYZZ` | `TsCheckBox` | 特级经验种子 | — | `0x50FA6F` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_Family/GroupBox_Manager_shop/MP_XB_TMZZ` | `TsCheckBox` | 天命种子 | — | `0x50FB07` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_Family/GroupBox_Manager_shop/MP_XB_PTWCD` | `TsCheckBox` | 普通忘尘丹 | — | `0x50FB98` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_Family/GroupBox_Manager_shop/MP_XB_GJWCD` | `TsCheckBox` | 高级忘尘丹 | — | `0x50FC2D` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_Family/GroupBox_Manager_shop/MP_XB_TJWCD` | `TsCheckBox` | 特级忘尘丹 | — | `0x50FCC2` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_QianTing` | `TsTabSheet` | 深海探险 | — | `0x50FD5A` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_QianTing/QTTips` | `TsLabel` | 提醒：【付费扳手】仅在每天赠送次数用完，探险又缺油时使用领油以出航<br><br>领油规则：<br>一桶油平均值=能领的总量÷5<br>当前领取的油量＞领取次数×一桶油平均值=====&gt;刷新油桶<br><br>提交订单说明：<br>例如需要 [硼砂3个][大理岩5个]，则这个订单需要2种类的矿石<br>种类越多，收益越大。矿石消耗均匀，利于探险采矿的燃油利用率<br><br>探险区域选择规则：<br>库存中数量最少的矿石，选择能采集到它且等级高的区域去探险 | — | `0x50FDB8` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_QianTing/QTAuto` | `TsCheckBox` | 自动处理深海探险 | `Checked=true` · `State="cbChecked"` · `OnClick="QTAutoClick"` | `0x510001` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_QianTing/QTAutoOil` | `TsCheckBox` | 缺油使用付费扳手领油 | — | `0x5100C5` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_QianTing/QTAutoGo` | `TsCheckBox` | 自动探险 | — | `0x510163` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_QianTing/QTAutoOrder` | `TsCheckBox` | 自动提交矿石种类不低于            种的订单 | `OnClick="QTAutoOrderClick"` | `0x5101F2` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_QianTing/QTAutoUnlockQT` | `TsCheckBox` | 自动解锁潜艇 | — | `0x5102CD` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_QianTing/QTAutoUnlockOrder` | `TsCheckBox` | 自动解锁订单 | — | `0x510367` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_QianTing/QTExchange_GP` | `TGroupBox` | 商店自动购买 | — | `0x510404` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_QianTing/QTExchange_GP/QTExchange_CJLJ` | `TsCheckBox` | 初级零件 | — | `0x510461` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_QianTing/QTExchange_GP/QTExchange_ZJLJ` | `TsCheckBox` | 中级零件 | — | `0x5104F7` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_QianTing/QTExchange_GP/QTExchange_GJLJ` | `TsCheckBox` | 高级零件 | — | `0x51058D` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_QianTing/QTExchange_GP/QTExchange_TJLJ` | `TsCheckBox` | 超级零件 | — | `0x510624` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_QianTing/QTExchange_GP/QTExchange_DYSP` | `TsCheckBox` | 抵御碎片 | — | `0x5106BB` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_QianTing/QTExchange_GP/QTExchange_JSSP` | `TsCheckBox` | 加速碎片 | — | `0x510751` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_QianTing/QTExchange_GP/QTExchange_TSSP` | `TsCheckBox` | 探索碎片 | — | `0x5107E7` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_QianTing/QTExchange_GP/QTExchange_JNSP` | `TsCheckBox` | 节能碎片 | — | `0x51087E` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_QianTing/QTExchange_GP/QTExchange_White` | `TsCheckBox` | 白色营养液 | — | `0x510915` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_QianTing/QTExchange_GP/QTExchange_Yellow` | `TsCheckBox` | 黄色营养液 | — | `0x5109AF` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_QianTing/QTExchange_GP/QTExchange_Red` | `TsCheckBox` | 红色营养液 | — | `0x510A4A` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_QianTing/QTExchange_GP/QTExchange_HJS` | `TsCheckBox` | 红晶石 | — | `0x510AE2` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_QianTing/QTExchange_GP/QTExchange_LJS` | `TsCheckBox` | 蓝晶石 | — | `0x510B75` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_QianTing/QTExchange_GP/QTExchange_LVJS` | `TsCheckBox` | 绿晶石 | — | `0x510C08` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_QianTing/QTExchange_GP/QTExchange_HUJS` | `TsCheckBox` | 黄晶石 | — | `0x510C9D` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_QianTing/QTExchange_GP/QTExchange_LDSP` | `TsCheckBox` | 掠夺碎片 | — | `0x510D32` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_QianTing/QTExchange_GP/QTExchange_3se` | `TsCheckBox` | 三色精华 | — | `0x510DC9` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_QianTing/QTExchange_GP/QTExchange_7se` | `TsCheckBox` | 七彩精华 | — | `0x510E5F` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_QianTing/QTExchange_GP/QTExchange_GZJK` | `TsCheckBox` | 改装晶块 | — | `0x510EF5` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_QianTing/QTAutoOrderLow` | `TsSpinEdit` | — | `MaxLength=1` · `Text="2"` · `MaxValue=6` · `MinValue=2` · `Value=2` | `0x510F8D` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_QianTing/QTAutoLevelUpDeep` | `TsCheckBox` | 自动给            号潜艇升级并加深度到 | `OnClick="QTAutoLevelUpDeepClick"` | `0x51112F` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_QianTing/QTAutoLevelUpNumb` | `TsSpinEdit` | — | `MaxLength=2` · `Text="2"` · `OnChange="QTAutoLevelUpNumbChange"` · `MaxValue=15` · `MinValue=1` · `Value=2` | `0x511212` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_QianTing/QTAutoLevelUpToDeep` | `TsSpinEdit` | — | `MaxLength=3` · `Text="2"` · `MaxValue=118` · `MinValue=5` · `Value=2` | `0x5113D8` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_QianTing/QTBanNumbEdt` | `TsEdit` | — | `Enabled=false` · `OnKeyPress="XTQQNumEdtKeyPress"` | `0x51157F` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_QianTing/QTBanNumb` | `TsCheckBox` | 禁止探险的潜艇号(多个潜艇 / 隔开) | `OnClick="QTBanNumbClick"` | `0x5116FC` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/GroupBox_QianTing/QTAutoOrder_Much` | `TsCheckBox` | 订单出现库存量前2名的矿石必交(消耗库存太多的矿石) | — | `0x5117C3` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/Friends_Pages` | `TsTabSheet` | 好友增删 | — | `0x511889` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/Friends_Pages/GroupBox_DelFriends` | `TGroupBox` | 删除好友 | — | `0x5118E3` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/Friends_Pages/GroupBox_DelFriends/DelFriendsTips` | `TsLabel` | 温馨提示：<br><br>所有好友扫描完毕后执行！<br><br>增删好友均不会影响QQ聊天好友关系，是纯粹的农场互偷好友关系，可以放心删除！<br><br>长时间 不种菜，熟了没收，空地不种的玩家就可以安全删除了<br><br>如果想加活跃菜友可以在助手右上角【互加好友】里添加，农场规定好友上限1500个 | — | `0x511950` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/Friends_Pages/GroupBox_DelFriends/AutoDelFriends_Active` | `TsComboBox` | — | `ItemIndex=0` · `Text="不删除任何好友"` · `Items.Strings=["不删除任何好友","删除12个月没收种菜好友","删除6个月没收种菜好友","删除3个月没收种菜好友","删除1个月没收种菜好友"]` | `0x511B13` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/Friends_Pages/GroupBox_AddFriends` | `TGroupBox` | 添加好友 | — | `0x511D88` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/Friends_Pages/GroupBox_AddFriends/AcceptFriendsTips` | `TsLabel` | 温馨提示：<br><br>还会加好友说明还在玩农场，不要考虑农场等级了。<br><br>即便是新手也互加互助吧，孤立新玩家只会让农场衰败！ | — | `0x511DF4` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/Friends_Pages/GroupBox_AddFriends/AutoAcceptFriends` | `TsCheckBox` | 自动通过加好友请求 | `Checked=true` · `State="cbChecked"` | `0x511F20` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/HandBook_Pages` | `TsTabSheet` | 节气系统 | — | `0x511FDF` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/HandBook_Pages/HBHit` | `TsLabel` | 温馨提示：<br><br>非氪金玩家慎选这两项，仅提交特殊订单足以，如果实在有盈余勾选最后一天提交所有订单<br><br>想要积分的玩家，勾选【位数订单】：数值越小，意味着同样的果实获得更多积分。但是更难遇到<br>想要阳光的玩家，勾选【阳光系数】：数值越大，意味着同样的果实获得更多阳光，但是更难遇到<br><br>如果两个都勾选了，两个都满足才会提交。如果参数苛刻，会一直刷单难提交<br><br>当日特殊订单出完并全部提交后，才提交普通订单<br><br>当期最后一天的时候，为了避免浪费建议勾选提交所有订单<br><br>[周种子]：今日领取的种子中，数量最多的那个 | — | `0x51203A` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/HandBook_Pages/HBNormalOrderTips` | `TsLabel` | 今日特殊订单全部提交完毕后，提交普通订单的条件： | — | `0x5122EC` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/HandBook_Pages/HBOrderKeepCmb` | `TsComboBox` | — | `ItemIndex=0` · `Text="点券和节气订单"` · `Items.Strings=["点券和节气订单","点券和金币订单","金币和节气订单","金币订单","点券订单","节气订单","所有订单"]` | `0x512364` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/HandBook_Pages/AutoHBOrderCommit` | `TsCheckBox` | 自动提交特殊订单 | `Checked=true` · `State="cbChecked"` | `0x5125BC` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/HandBook_Pages/AutoHBCommitLastDay` | `TsCheckBox` | 当期最后一天自动提交所有订单 | `Checked=true` · `State="cbChecked"` | `0x512676` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/HandBook_Pages/HBOnlyWeekSeed` | `TsCheckBox` | 只偷[周种子] | `Checked=true` · `Enabled=false` · `State="cbChecked"` | `0x512740` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/HandBook_Pages/HBOrderLastOne` | `TsCheckBox` | 提交普通订单果实数量个位数≤                个(仔细阅读下方红字，避免造成负收益) | — | `0x5127FF` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/HandBook_Pages/HBOrderLastOneEdt` | `TsSpinEdit` | — | `MaxLength=1` · `Text="2"` · `MaxValue=9` · `MinValue=0` · `Value=2` | `0x5128EF` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/HandBook_Pages/HBOrderSunRadio` | `TsCheckBox` | 提交普通订单阳光系数≥                  (仔细阅读下方红字，避免造成负收益) | — | `0x512A94` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/HandBook_Pages/HBOrderSunRadioEdt` | `TsSpinEdit` | — | `MaxLength=2` · `Text="10"` · `MaxValue=14` · `MinValue=9` · `Value=10` | `0x512B82` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/HandBook_Pages/HBWeekSocreLimit` | `TsCheckBox` | 本周积分≥                    禁止提交所有订单 | `OnClick="HBWeekSocreLimitClick"` | `0x512D2A` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/HandBook_Pages/HBWeekSocreLimitEdt` | `TsSpinEdit` | — | `MaxLength=5` · `Text="1000"` · `MaxValue=10000` · `MinValue=200` · `Value=1000` | `0x512E14` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/HandBook_Pages/HBTodayOrderLimit` | `TsCheckBox` | 今日提交订单(含特殊)≥                    单就不再提交任何订单 | — | `0x512FC0` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/HandBook_Pages/HBTodayOrderLimitEdt` | `TsSpinEdit` | — | `MaxLength=3` · `Text="15"` · `MaxValue=999` · `MinValue=1` · `Value=15` | `0x5130A4` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/HandBook_Pages/HBOrderExcept` | `TsCheckBox` | 特殊订单未完也提交普通单 | — | `0x51324E` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/HandBook_Pages/HBNoScrougeSeed` | `TsCheckBox` | 不偷取节气种子 | `Checked=true` · `State="cbChecked"` · `OnClick="HBNoScrougeSeedClick"` | `0x5132F4` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/HandBook_Pages/HBAutoShopBuy` | `TsCheckBox` | 阳光商店自动兑换 | `Checked=true` · `State="cbChecked"` | `0x5133C8` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/HandBook_Pages/HBAutoShopBuyEdt` | `TsComboBox` | — | `ItemIndex=0` · `Text="节气点"` · `Items.Strings=["节气点","有机化肥","黄金手套","三色精华","七色精华","深海红晶石","深海蓝晶石","深海绿晶石","深海黄晶石","白色营养液","红色营养液","黄色营养液"]` | `0x51347F` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/HandBook_Pages/HBWishSkill` | `TsCheckBox` | 节气祝福自动升级 | `Checked=true` · `State="cbChecked"` | `0x51370D` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/HandBook_Pages/HBWishSkillEdt` | `TsComboBox` | — | `ItemIndex=0` · `Text="收获果实数量增加"` · `Items.Strings=["收获果实数量增加","铲地获得种子概率","铲地可能获得节气点数量","铲地获得节气点概率","成长速度","收获经验"]` | `0x5137C3` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/HandBook_Pages/HBOnlyWedGift` | `TsCheckBox` | 只在周三领取向日葵奖励 | `Checked=true` · `State="cbChecked"` | `0x513A29` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/HandBook_Pages/HBSPOrderMust` | `TsCheckBox` | 必交符合条件特殊订单 | `Enabled=false` | `0x513AE7` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/HandBook_Pages/HBFirstSeed` | `TsCheckBox` | 优先播种第                号种子 | `Checked=true` · `State="cbChecked"` | `0x513B92` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/HandBook_Pages/HBFirstSeedEdt` | `TsComboBox` | — | `ItemIndex=0` · `Text="1"` · `Items.Strings=["1","2","3","4"]` | `0x513C60` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/HandBook_Pages/HBFirstWeekSocreLimit` | `TsCheckBox` | 第一周积分≥2500禁止提交所有订单(其他周按上面设置限制) | `OnClick="HBWeekSocreLimitClick"` | `0x513E48` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/TimeFarm_Pages` | `TsTabSheet` | 时光农场 | — | `0x513F39` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/TimeFarm_Pages/TimeHit` | `TsLabel` | 温馨提示：<br><br>非充值玩家建议保持默认设置即最优<br><br>访客任务建议做，升级时光农场等级得繁荣，送蓝色礼物获得紫色礼物种子<br><br>情谊录送礼规则：<br>1、NPC住店，心愿和喜好相同时送金色礼物<br>2、NPC住店，心愿喜好不同时送紫色心愿，送完紫色不满10次用蓝色心愿补足<br>3、NPC不住店，送喜好蓝色礼物，NPC没有蓝色喜好则送库存最多的蓝色礼物<br><br>为何默认送不住店NPC礼物，是因为送礼有机会得司南，繁荣度和开地等需要司南 | — | `0x513F94` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/TimeFarm_Pages/AutoTimeLimitedSeed` | `TsCheckBox` | 每日处理限购时光种子(买,种,仅卖稻子) | — | `0x5141EE` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/TimeFarm_Pages/AutoTimeFriend` | `TsCheckBox` | 情谊录给NPC送礼 | `OnClick="AutoTimeFriendClick"` | `0x5142A9` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/TimeFarm_Pages/TimeOnlyInRoom` | `TsCheckBox` | 仅给住店NPC送心愿 | `Checked=true` · `Enabled=false` · `State="cbChecked"` | `0x514365` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/TimeFarm_Pages/TimeStopGift` | `TsCheckBox` | 不做访客的5次赠礼 | — | `0x51442A` |
| `NCOptionForm/SettingTabs/Base/sPageControl_Base/TimeFarm_Pages/TimeOnlyTopLand` | `TsCheckBox` | 时光种子只种最高级土地<br>着急种完送礼请勿勾选 | — | `0x5144C8` |
| `NCOptionForm/SettingTabs/FarmsPage` | `TsTabSheet` | 播种设置 | — | `0x51458F` |
| `NCOptionForm/SettingTabs/FarmsPage/PlantPages` | `TsPageControl` | — | `ActivePage="NormalLandsTab"` | `0x5145E5` |
| `NCOptionForm/SettingTabs/FarmsPage/PlantPages/NormalLandsTab` | `TsTabSheet` | 普通土地 | — | `0x514677` |
| `NCOptionForm/SettingTabs/FarmsPage/PlantPages/NormalLandsTab/LandTips` | `TsLabel` | 每块地独立设置：菜地编号 | — | `0x5146D2` |
| `NCOptionForm/SettingTabs/FarmsPage/PlantPages/NormalLandsTab/PlantWebSite` | `TsWebLabel` | 播种教程<br>点击访问教程 | — | `0x5147B7` |
| `NCOptionForm/SettingTabs/FarmsPage/PlantPages/NormalLandsTab/LandIdxCmb` | `TsComboBox` | — | `ItemIndex=-1` · `OnChange="LandIdxCmbChange"` · `OnDrawItem="LandIdxCmbDrawItem"` | `0x514960` |
| `NCOptionForm/SettingTabs/FarmsPage/PlantPages/NormalLandsTab/PlantBox` | `TGroupBox` | 详细设置 | — | `0x514B6A` |
| `NCOptionForm/SettingTabs/FarmsPage/PlantPages/NormalLandsTab/PlantBox/AutoPlantSeedTwo` | `TsLabel` | 前方设置没种子可播种时，播种<br>点亮后会按照下面设置种植 | — | `0x514BCE` |
| `NCOptionForm/SettingTabs/FarmsPage/PlantPages/NormalLandsTab/PlantBox/LandSetCmb` | `TsComboBox` | — | `Enabled=false` · `ItemIndex=0` · `Text="背包内最赚钱种子"` · `OnChange="LandSetCmbChange"` · `Items.Strings=["背包内最赚钱种子","列表打钩种子","订单缺少果实种子","加工坊秘方果实","最赚点券","最赚金币","最高经验","点亮图鉴","急速点亮(收获一季挖掉)","点亮3星图鉴","节气种子"]` | `0x514C6E` |
| `NCOptionForm/SettingTabs/FarmsPage/PlantPages/NormalLandsTab/PlantBox/AutoPlantSeed` | `TsCheckBox` | 自动播种<br>点亮后会按照下面设置种植 | `OnClick="AutoPlantSeedClick"` | `0x514F39` |
| `NCOptionForm/SettingTabs/FarmsPage/PlantPages/NormalLandsTab/PlantBox/SeedsView` | `TsListView` | 单击打钩，双击取消 | `Columns=[{"Caption":"选定","Width":31},{"Caption":"种子名称","Width":93},{"Caption":"等级","Width":31},{"Caption":"评估分值"},{"Caption":"每小时金钱","Width":31},{"Caption":"每小时经验","Width":31},{"Caption":"季数","Width":31},{"Caption":"订"},{"Caption":"加"},{"Caption":"特殊","Width":31},{"Caption":"图鉴"}]` · `ReadOnly=true` · `OnClick="SeedsViewClick"` · `OnColumnClick="ListView_ViewColumnClick"` · `OnCompare="ListView_ViewCompare"` · `OnCustomDrawItem="SeedsViewCustomDrawItem"` · `OnDblClick="SeedsViewDblClick"` | `0x51500B` |
| `NCOptionForm/SettingTabs/FarmsPage/PlantPages/NormalLandsTab/PlantBox/LandSetCmbTwo` | `TsComboBox` | — | `Enabled=false` · `ItemIndex=0` · `Text="订单缺少果实种子"` · `OnChange="LandSetCmbTwoChange"` · `Items.Strings=["订单缺少果实种子","加工坊秘方果实","最赚点券","最赚金币","最高经验"]` | `0x515394` |
| `NCOptionForm/SettingTabs/FarmsPage/PlantPages/NormalLandsTab/SameToPre` | `TsCheckBox` | 套用上一块地设置(没有上一块地)<br>点亮后会按照下面设置种植 | `Enabled=false` · `OnClick="SameToPreClick"` | `0x5155F9` |
| `NCOptionForm/SettingTabs/FarmsPage/PlantPages/TimeLandsTab` | `TsTabSheet` | 时光土地 | — | `0x5156E7` |
| `NCOptionForm/SettingTabs/FarmsPage/PlantPages/TimeLandsTab/TimeLandTips` | `TsLabel` | 每块地独立设置：菜地编号 | — | `0x515740` |
| `NCOptionForm/SettingTabs/FarmsPage/PlantPages/TimeLandsTab/TimeLandIdxCmb` | `TsComboBox` | — | `ItemIndex=-1` · `OnChange="TimeLandIdxCmbChange"` · `OnDrawItem="LandIdxCmbDrawItem"` | `0x515829` |
| `NCOptionForm/SettingTabs/FarmsPage/PlantPages/TimeLandsTab/TimePlantBox` | `TGroupBox` | 详细设置 | — | `0x515A3B` |
| `NCOptionForm/SettingTabs/FarmsPage/PlantPages/TimeLandsTab/TimePlantBox/AutoPlantTimeSeedTwo` | `TsLabel` | 前方设置没种子可播种时，播种<br>点亮后会按照下面设置种植 | — | `0x515AA3` |
| `NCOptionForm/SettingTabs/FarmsPage/PlantPages/TimeLandsTab/TimePlantBox/TimeLandSetCmb` | `TsComboBox` | — | `Enabled=false` · `ItemIndex=-1` · `OnChange="TimeLandSetCmbChange"` · `Items.Strings=["背包内最赚钱种子","列表打钩种子","订单缺少果实种子","加工坊秘方果实","最赚点券","最赚金币","最高经验","点亮图鉴","急速点亮(收获一季挖掉)","点亮3星图鉴","节气种子"]` | `0x515B47` |
| `NCOptionForm/SettingTabs/FarmsPage/PlantPages/TimeLandsTab/TimePlantBox/AutoPlantTimeSeed` | `TsCheckBox` | 自动播种<br>点亮后会按照下面设置种植 | `OnClick="AutoPlantTimeSeedClick"` | `0x515E00` |
| `NCOptionForm/SettingTabs/FarmsPage/PlantPages/TimeLandsTab/TimePlantBox/TimeSeedsView` | `TsListView` | 单击打钩，双击取消 | `Columns=[{"Caption":"选定","Width":31},{"Caption":"种子名称","Width":93},{"Caption":"等级","Width":31},{"Caption":"评估分值"},{"Caption":"每小时金钱","Width":31},{"Caption":"每小时经验","Width":31},{"Caption":"季数","Width":31},{"Caption":"订"},{"Caption":"加"},{"Caption":"特殊","Width":31},{"Caption":"图鉴"}]` · `ReadOnly=true` · `OnClick="TimeSeedsViewClick"` · `OnColumnClick="ListView_ViewColumnClick"` · `OnCompare="ListView_ViewCompare"` · `OnCustomDrawItem="SeedsViewCustomDrawItem"` · `OnDblClick="TimeSeedsViewDblClick"` | `0x515EDA` |
| `NCOptionForm/SettingTabs/FarmsPage/PlantPages/TimeLandsTab/TimePlantBox/TimeLandSetCmbTwo` | `TsComboBox` | — | `Enabled=false` · `ItemIndex=0` · `Text="订单缺少果实种子"` · `OnChange="TimeLandSetCmbTwoChange"` · `Items.Strings=["订单缺少果实种子","加工坊秘方果实","最赚点券","最赚金币","最高经验"]` | `0x51626F` |
| `NCOptionForm/SettingTabs/FarmsPage/PlantPages/TimeLandsTab/TimeSameToPre` | `TsCheckBox` | 套用上一块地设置(没有上一块地)<br>点亮后会按照下面设置种植 | `Enabled=false` · `OnClick="TimeSameToPreClick"` | `0x5164DC` |
| `NCOptionForm/SettingTabs/FishTab` | `TsTabSheet` | 鱼塘设置 | — | `0x5165D4` |
| `NCOptionForm/SettingTabs/FishTab/AutoBuyFish` | `TsCheckBox` | 自动放养 | `Checked=true` · `State="cbChecked"` · `OnClick="AutoBuyFishClick"` | `0x51663B` |
| `NCOptionForm/SettingTabs/FishTab/FishView` | `TsListView` | — | `Columns=[{"Caption":"选定","Width":31},{"Caption":"鱼苗名称","Width":93},{"Caption":"等级"},{"Caption":"成熟时间(小时)"},{"Caption":"购价","Width":47},{"Caption":"卖价","Width":47},{"Caption":"评估分值"},{"Caption":"金钱/小时"},{"Caption":"经验/小时"},{"Caption":"占用容量"}]` · `ReadOnly=true` · `OnClick="NormalSeedsViewClick"` · `OnColumnClick="ListView_ViewColumnClick"` · `OnCompare="ListView_ViewCompare"` | `0x516701` |
| `NCOptionForm/SettingTabs/FishTab/FishBag` | `TsCheckBox` | 背包优先放养 | `Checked=true` · `State="cbChecked"` | `0x516A2C` |
| `NCOptionForm/SettingTabs/FishTab/TopDQFish` | `TRadioButton` | 放养最赚点券 | — | `0x516AD8` |
| `NCOptionForm/SettingTabs/FishTab/TopMoneyFish` | `TRadioButton` | 放养最赚金币 | — | `0x516B3D` |
| `NCOptionForm/SettingTabs/FishTab/SelectedFish` | `TRadioButton` | 只下面打钩的鱼苗 | — | `0x516BA5` |
| `NCOptionForm/SettingTabs/FishTab/MustDouble` | `TsCheckBox` | 自动配对 | — | `0x516C10` |
| `NCOptionForm/SettingTabs/FishTab/LevelUpPool` | `TsCheckBox` | 自动升级鱼塘 | — | `0x516CA2` |
| `NCOptionForm/SettingTabs/FishTab/NOHarvestFish` | `TsCheckBox` | 不收获【稀有】成鱼用于配对 | `Checked=true` · `State="cbChecked"` · `OnClick="NOHarvestClick"` | `0x516D39` |
| `NCOptionForm/SettingTabs/FishTab/AutoMussles` | `TsCheckBox` | 自动处理珍珠蚌 | `Checked=true` · `State="cbChecked"` · `OnClick="AutoBuyFishClick"` | `0x516E13` |
| `NCOptionForm/SettingTabs/FishTab/AutoExchangeMussle` | `TsCheckBox` | 自动用珍珠兑换 | `OnClick="AutoExchangeMussleClick"` | `0x516EDF` |
| `NCOptionForm/SettingTabs/FishTab/AutoExchangeMussleEdt` | `TsComboBox` | — | `Enabled=false` · `ItemIndex=4` · `Text="白色&黄色营养液和升级所需稀有鱼碎片"` · `OnChange="LandSetCmbChange"` · `Items.Strings=["白色营养液","黄色营养液","升级所需稀有鱼碎片","白色&黄色营养液","白色&黄色营养液和升级所需稀有鱼碎片","未三星鱼碎片"]` | `0x516FA0` |
| `NCOptionForm/SettingTabs/Work` | `TsTabSheet` | 加工坊 | — | `0x517253` |
| `NCOptionForm/SettingTabs/Work/WorkView` | `TsListView` | 单击打钩，双击取消 | `Columns=[{"Caption":"选定","Width":31},{"Caption":"秘方名称","Width":93},{"Caption":"等级"},{"Caption":"库存"},{"Caption":"材料足够"},{"Caption":"我的秘方"},{"Caption":"秘方购价","Width":47},{"Caption":"成品售价","Width":47},{"Caption":"冷却时间(分钟)"},{"Caption":"点券/分钟"},{"Caption":"材料"}]` · `ReadOnly=true` · `OnClick="WorkViewClick"` · `OnColumnClick="ListView_ViewColumnClick"` · `OnCompare="ListView_ViewCompare"` | `0x5172B5` |
| `NCOptionForm/SettingTabs/Work/AutoWorkUpgrade` | `TsCheckBox` | 升级加工坊到                 级 | `Checked=true` · `State="cbChecked"` | `0x51760A` |
| `NCOptionForm/SettingTabs/Work/AutoWorkUpgradeEdt` | `TsSpinEdit` | — | `MaxLength=2` · `Text="2"` · `MaxValue=20` · `MinValue=1` · `Value=2` | `0x5176D9` |
| `NCOptionForm/SettingTabs/Work/AutoWorkRecipe` | `TsCheckBox` | 自动加工(每次             个) | `Checked=true` · `State="cbChecked"` | `0x51787E` |
| `NCOptionForm/SettingTabs/Work/AutoSaleRecipe` | `TsCheckBox` | 出售加工成品 | — | `0x51794A` |
| `NCOptionForm/SettingTabs/Work/WorkUseCDTool` | `TsCheckBox` | 材料足够时使用冷却剂 | `OnClick="WorkUseCDToolClick"` | `0x5179E4` |
| `NCOptionForm/SettingTabs/Work/AutoWorkRecipeEdt` | `TsSpinEdit` | — | `MaxLength=2` · `Text="2"` · `MaxValue=2` · `MinValue=1` · `Value=2` | `0x517AA2` |
| `NCOptionForm/SettingTabs/Work/RadioGroup_Work` | `TsRadioGroup` | 加工策略 | `ItemIndex=0` · `Items.Strings=["每个都加工达到库存              个","加工够材料中最赚点券的","加工下面打钩的"]` | `0x517C46` |
| `NCOptionForm/SettingTabs/Work/RadioGroup_WorkEdt` | `TsSpinEdit` | — | `MaxLength=2` · `Text="3"` · `MaxValue=99` · `MinValue=1` · `Value=3` | `0x517D51` |
| `NCOptionForm/SettingTabs/Work/NOPayWorkTool` | `TsCheckBox` | 使用付费冷却剂 | `Enabled=false` | `0x517EF7` |
| `NCOptionForm/SettingTabs/Work/ForZJOrder` | `TsCheckBox` | 为洲际订单备货（等级≥14） | — | `0x517F9B` |
| `NCOptionForm/SettingTabs/SeedFuse` | `TsTabSheet` | 种子精华 | — | `0x518043` |
| `NCOptionForm/SettingTabs/SeedFuse/FuseTips` | `TsLabel` | 不显示：[未点亮]种子、当期节气种子；卖出锁和种植锁，就算选中也不会分解，要保留的请在【背包】里上锁！ | — | `0x5180AB` |
| `NCOptionForm/SettingTabs/SeedFuse/FuseView` | `TsListView` | 单击打钩，双击取消 | `Columns=[{"Caption":"选定","Width":31},{"Caption":"种子名称","Width":93},{"Caption":"等级","Width":31},{"Caption":"数量","Width":31},{"Caption":"种植锁"},{"Caption":"卖出锁"},{"Caption":"季数","Width":31},{"Caption":"总成熟时间"},{"Caption":"图鉴"}]` · `Enabled=false` · `ReadOnly=true` · `OnClick="NormalSeedsViewClick"` · `OnColumnClick="ListView_ViewColumnClick"` · `OnCompare="ListView_ViewCompare"` | `0x5181BB` |
| `NCOptionForm/SettingTabs/SeedFuse/AutoFuse` | `TsCheckBox` | 自动提取种子精华 | `OnClick="AutoFuseClick"` | `0x5184EA` |
| `NCOptionForm/SettingTabs/SeedFuse/FuseSelected` | `TRadioButton` | 只下面打钩的种子 | `Enabled=false` | `0x518598` |
| `NCOptionForm/SettingTabs/SeedFuse/FuseLevelLow` | `TRadioButton` | 等级最低种子 | `Enabled=false` | `0x51860D` |
| `NCOptionForm/SettingTabs/SeedFuse/FuseMax` | `TRadioButton` | 数量最多种子 | `Enabled=false` | `0x51867E` |
| `NCOptionForm/SettingTabs/SeedFuse/FuseLongGrow` | `TRadioButton` | 成熟时间最长种子 | `Enabled=false` | `0x5186E1` |
| `NCOptionForm/SettingTabs/SeedFuse/FuseOnlyAllStars` | `TRadioButton` | 只用已3星种子 | `Checked=true` · `Enabled=false` | `0x518756` |
| `NCOptionForm/SettingTabs/SeedFuse/AutoSaleFuse` | `TsCheckBox` | 自动出售并保留精华个数 | — | `0x5187D6` |
| `NCOptionForm/SettingTabs/SeedFuse/AutoSaleFuseEdt` | `TsSpinEdit` | — | `MaxLength=5` · `Text="200"` · `Increment=100` · `MaxValue=99999` · `MinValue=0` · `Value=200` | `0x518878` |
| `NCOptionForm/SettingTabs/XiaoTan` | `TsTabSheet` | 路边小摊 | — | `0x518A2E` |
| `NCOptionForm/SettingTabs/XiaoTan/AutoSaleNPC` | `TsCheckBox` | 自动以               出售给老伯和小妞 | `OnClick="AutoSaleNPCClick"` | `0x518A82` |
| `NCOptionForm/SettingTabs/XiaoTan/AutoSaleNPCEdt` | `TsComboBox` | — | `ItemIndex=0` · `Text="点券"` · `Items.Strings=["点券","金币"]` | `0x518B57` |
| `NCOptionForm/SettingTabs/XiaoTan/XTNOFull` | `TsCheckBox` | 库存不足时不出售 | `Enabled=false` | `0x518D4A` |
| `NCOptionForm/SettingTabs/XiaoTan/XTPages` | `TsPageControl` | — | `ActivePage="XTSaleSet"` | `0x518DEB` |
| `NCOptionForm/SettingTabs/XiaoTan/XTPages/XTSaleSet` | `TsTabSheet` | 出售设置 | — | `0x518E75` |
| `NCOptionForm/SettingTabs/XiaoTan/XTPages/XTSaleSet/XTMoneyL` | `TsLabel` | 单价 | — | `0x518ECB` |
| `NCOptionForm/SettingTabs/XiaoTan/XTPages/XTSaleSet/XTTips1` | `TsLabel` | 优先卖出下方果实 | — | `0x518F0E` |
| `NCOptionForm/SettingTabs/XiaoTan/XTPages/XTSaleSet/XTTips2` | `TsLabel` | 左边不能卖时下方备选 | — | `0x518FCB` |
| `NCOptionForm/SettingTabs/XiaoTan/XTPages/XTSaleSet/XTSaleMoney` | `TsCheckBox` | 自动上架币种 | `OnClick="XTSaleMoneyClick"` | `0x51908E` |
| `NCOptionForm/SettingTabs/XiaoTan/XTPages/XTSaleSet/XTCropView` | `TsListView` | — | `Columns=[{"Caption":"选定","Width":40},{"Caption":"果实名称","Width":93},{"Caption":"等级","Width":40},{"Caption":"订"},{"Caption":"加"},{"Caption":"库存","Width":-2,"WidthType":[-2]}]` · `ReadOnly=true` · `OnClick="XTCropViewClick"` · `OnColumnClick="ListView_ViewColumnClick"` · `OnCompare="ListView_ViewCompare"` | `0x51913F` |
| `NCOptionForm/SettingTabs/XiaoTan/XTPages/XTSaleSet/ShelfIDEdt` | `TsComboBox` | — | `ItemIndex=-1` · `OnChange="ShelfIDEdtChange"` | `0x5193DD` |
| `NCOptionForm/SettingTabs/XiaoTan/XTPages/XTSaleSet/XTLevelUpShelf` | `TsCheckBox` | 升级货架 | `OnClick="XTLevelUpShelfClick"` | `0x5195B7` |
| `NCOptionForm/SettingTabs/XiaoTan/XTPages/XTSaleSet/XTLevelUpQuality` | `TsCheckBox` | 满级时升级品质 | `OnClick="XTLevelUpQualityClick"` | `0x519669` |
| `NCOptionForm/SettingTabs/XiaoTan/XTPages/XTSaleSet/XTMoneyEdt` | `TsComboBox` | — | `Enabled=false` · `ItemIndex=0` · `Text="最大"` · `OnClick="XTMoneyEdtClick"` · `Items.Strings=["最大","最小"]` | `0x519726` |
| `NCOptionForm/SettingTabs/XiaoTan/XTPages/XTSaleSet/XTAutoAD` | `TsCheckBox` | 打广告 | `OnClick="XTAutoADClick"` | `0x519938` |
| `NCOptionForm/SettingTabs/XiaoTan/XTPages/XTSaleSet/XTSaleEdt` | `TsComboBox` | — | `Enabled=false` · `ItemIndex=0` · `Text="点券"` · `OnClick="XTSaleEdtClick"` · `Items.Strings=["点券","金币"]` | `0x5199DD` |
| `NCOptionForm/SettingTabs/XiaoTan/XTPages/XTSaleSet/XTCropViewBak` | `TsListView` | — | `Columns=[{"Caption":"选定","Width":40},{"Caption":"果实名称","Width":93},{"Caption":"等级","Width":40},{"Caption":"订"},{"Caption":"加"},{"Caption":"库存","Width":-2,"WidthType":[-2]}]` · `ReadOnly=true` · `OnClick="XTCropViewBakClick"` · `OnColumnClick="ListView_ViewColumnClick"` · `OnCompare="ListView_ViewCompare"` | `0x519BED` |
| `NCOptionForm/SettingTabs/XiaoTan/XTPages/XTBuySet` | `TsTabSheet` | 买入设置 | — | `0x519EAF` |
| `NCOptionForm/SettingTabs/XiaoTan/XTPages/XTBuySet/FriendBuy` | `TGroupBox` | 购买好友 | — | `0x519F04` |
| `NCOptionForm/SettingTabs/XiaoTan/XTPages/XTBuySet/FriendBuy/QQTips` | `TsLabel` | 输入好友Q号(多个好友 / 隔开) | — | `0x519F66` |
| `NCOptionForm/SettingTabs/XiaoTan/XTPages/XTBuySet/FriendBuy/FriMoneyTips` | `TsLabel` | 购买币种 | — | `0x519FC6` |
| `NCOptionForm/SettingTabs/XiaoTan/XTPages/XTBuySet/FriendBuy/FriCropTips` | `TsLabel` | 购买果实 | — | `0x51A02A` |
| `NCOptionForm/SettingTabs/XiaoTan/XTPages/XTBuySet/FriendBuy/BuyFromFri` | `TsCheckBox` | 购买好友小摊 | `OnClick="BuyFromFriClick"` | `0x51A08E` |
| `NCOptionForm/SettingTabs/XiaoTan/XTPages/XTBuySet/FriendBuy/FriendType` | `TsComboBox` | — | `Enabled=false` · `ItemIndex=0` · `Text="任意好友"` · `OnChange="FriendTypeChange"` · `Items.Strings=["任意好友","指定好友"]` | `0x51A13C` |
| `NCOptionForm/SettingTabs/XiaoTan/XTPages/XTBuySet/FriendBuy/XTQQNumEdt` | `TsEdit` | — | `Enabled=false` · `OnKeyPress="XTQQNumEdtKeyPress"` | `0x51A35B` |
| `NCOptionForm/SettingTabs/XiaoTan/XTPages/XTBuySet/FriendBuy/BuyFriMoneyType` | `TsComboBox` | — | `Enabled=false` · `ItemIndex=0` · `Text="任意"` · `Items.Strings=["任意","点券","金币"]` | `0x51A4D6` |
| `NCOptionForm/SettingTabs/XiaoTan/XTPages/XTBuySet/FriendBuy/BuyFriCropType` | `TsComboBox` | — | `Enabled=false` · `ItemIndex=0` · `Text="任意"` · `OnChange="BuyFriCropTypeChange"` · `Items.Strings=["任意","指定"]` | `0x51A6DC` |
| `NCOptionForm/SettingTabs/XiaoTan/XTPages/XTBuySet/FriendBuy/XTFriListView` | `TsListView` | — | `Columns=[{"Caption":"选定","Width":40},{"Caption":"果实名称","Width":93},{"Caption":"等级","Width":40},{"Caption":"订"},{"Caption":"加"},{"Caption":"库存","Width":-2,"WidthType":[-2]}]` · `Enabled=false` · `ReadOnly=true` · `PopupMenu="PopupMenu_XT"` · `OnColumnClick="ListView_ViewColumnClick"` · `OnCompare="ListView_ViewCompare"` | `0x51A8F8` |
| `NCOptionForm/SettingTabs/XiaoTan/XTPages/XTBuySet/ADBuy` | `TGroupBox` | 购买广告 | — | `0x51ABBE` |
| `NCOptionForm/SettingTabs/XiaoTan/XTPages/XTBuySet/ADBuy/FriADTips` | `TsLabel` | 购买币种 | — | `0x51AC20` |
| `NCOptionForm/SettingTabs/XiaoTan/XTPages/XTBuySet/ADBuy/BuyADMoneyType` | `TsComboBox` | — | `Enabled=false` · `ItemIndex=0` · `Text="任意"` · `Items.Strings=["任意","点券","金币"]` | `0x51AC82` |
| `NCOptionForm/SettingTabs/XiaoTan/XTPages/XTBuySet/ADBuy/BuyFromAD` | `TsCheckBox` | 购买广告小摊 | `OnClick="BuyFromADClick"` | `0x51AE88` |
| `NCOptionForm/SettingTabs/XiaoTan/XTPages/XTBuySet/ADBuy/XTBuyOrder` | `TsCheckBox` | 购买订单缺少果实 | `Enabled=false` · `OnClick="BuyFromFriClick"` | `0x51AF34` |
| `NCOptionForm/SettingTabs/XiaoTan/XTPages/XTBuySet/ADBuy/XTBuyWork` | `TsCheckBox` | 购买加工缺少果实 | `Enabled=false` · `OnClick="BuyFromFriClick"` | `0x51AFF0` |
| `NCOptionForm/SettingTabs/XiaoTan/XTPages/XTBuySet/ADBuy/XTADListView` | `TsListView` | — | `Columns=[{"Caption":"选定","Width":40},{"Caption":"果实名称","Width":93},{"Caption":"等级","Width":40},{"Caption":"订"},{"Caption":"加"},{"Caption":"库存","Width":-2,"WidthType":[-2]}]` · `Enabled=false` · `ReadOnly=true` · `PopupMenu="PopupMenu_XT"` · `OnColumnClick="ListView_ViewColumnClick"` · `OnCompare="ListView_ViewCompare"` | `0x51B0AB` |
| `NCOptionForm/SettingTabs/XiaoTan/XTPages/XTBuySet/ADBuy/XTBuyLeast` | `TsCheckBox` | 购买库存最少果实 | `Enabled=false` · `OnClick="BuyFromFriClick"` | `0x51B36F` |
| `NCOptionForm/SettingTabs/MagicPool` | `TsTabSheet` | 魔法池 | — | `0x51B42F` |
| `NCOptionForm/SettingTabs/MagicPool/MPTips` | `TsLabel` | 玩法小贴士：<br>不升级魔法池，避免守不住。请先升级守卫等级后再网页手动升级魔法池<br>升级魔法池标准：<br>守卫能满血一刀秒怪物后才可以升一级魔法池<br>误升级魔法池：<br>不勾自动补充体力，全部播种经验果，勾选自动使用经验果<br>通天塔：<br>剩余次数＞【50】才会处理<br>不勾“打完BOSS立即上楼”则3个宝箱，3个小怪，1个BOSS都齐了才上楼 | — | `0x51B483` |
| `NCOptionForm/SettingTabs/MagicPool/MPXuanYuanFirst` | `TsLabel` | 每日【玄元种子】种              次(最高级土地) | — | `0x51B67D` |
| `NCOptionForm/SettingTabs/MagicPool/AutoMagicPool` | `TsCheckBox` | 自动处理魔法池(拾取奖励和收获果实) | `OnClick="AutoMagicPoolClick"` | `0x51B701` |
| `NCOptionForm/SettingTabs/MagicPool/MPOpenLand` | `TsCheckBox` | 自动开垦 | `Enabled=false` | `0x51B7CE` |
| `NCOptionForm/SettingTabs/MagicPool/MPAutoPlant` | `TsCheckBox` | 自动播种【体力果实】             块地 【洗练果实】             块地，其余播种【经验果实】 | `Enabled=false` · `OnClick="MPAutoPlantClick"` | `0x51B869` |
| `NCOptionForm/SettingTabs/MagicPool/MPLowHP` | `TsSpinEdit` | — | `Enabled=false` · `MaxLength=2` · `Text="1"` · `MaxValue=36` · `MinValue=0` · `Value=1` | `0x51B98B` |
| `NCOptionForm/SettingTabs/MagicPool/MPUseTool` | `TsCheckBox` | 自动给                   守卫使用经验果 | `Enabled=false` · `OnClick="MPUseToolClick"` | `0x51BB2F` |
| `NCOptionForm/SettingTabs/MagicPool/MPToolBox` | `TsComboBox` | — | `Enabled=false` · `ItemIndex=0` · `Text="最低级"` · `OnChange="LandSetCmbChange"` · `Items.Strings=["最低级","最高级"]` | `0x51BC0B` |
| `NCOptionForm/SettingTabs/MagicPool/MPAddFood` | `TsCheckBox` | 自动补充体力 | `Enabled=false` | `0x51BE24` |
| `NCOptionForm/SettingTabs/MagicPool/MPLowXL` | `TsSpinEdit` | — | `Enabled=false` · `MaxLength=2` · `Text="1"` · `MaxValue=36` · `MinValue=0` · `Value=1` | `0x51BEC2` |
| `NCOptionForm/SettingTabs/MagicPool/MPOnlyBag` | `TsCheckBox` | 只种背包内种子(不购买) | `Enabled=false` · `OnClick="MPOnlyBagClick"` | `0x51C066` |
| `NCOptionForm/SettingTabs/MagicPool/MPAutoPK` | `TsCheckBox` | 自动匹配挑战 | `Checked=true` · `State="cbChecked"` | `0x51C129` |
| `NCOptionForm/SettingTabs/MagicPool/AutoMPTower` | `TsCheckBox` | 自动处理通天塔(自动上下阵                    ) | `OnClick="AutoMPTowerClick"` | `0x51C1D7` |
| `NCOptionForm/SettingTabs/MagicPool/AutoDown5` | `TsCheckBox` | 到达               层时下降五层 | `OnClick="AutoDown5Click"` | `0x51C2B7` |
| `NCOptionForm/SettingTabs/MagicPool/OnlyBoss` | `TsCheckBox` | 打完BOSS立即上楼 | — | `0x51C380` |
| `NCOptionForm/SettingTabs/MagicPool/AutoDown5Blood` | `TsCheckBox` | 我方战斗损血                 以上时下降五层 | `OnClick="AutoDown5BloodClick"` | `0x51C41D` |
| `NCOptionForm/SettingTabs/MagicPool/AutoDown5BloodEdt` | `TsSpinEdit` | — | `Enabled=false` · `MaxLength=5` · `Text="1"` · `MaxValue=99999` · `MinValue=1` · `Value=1` | `0x51C502` |
| `NCOptionForm/SettingTabs/MagicPool/MPNOUP` | `TsCheckBox` | 打完通天塔不再上阵魔法池(适合误升级魔法池守不住的) | — | `0x51C6B4` |
| `NCOptionForm/SettingTabs/MagicPool/AutoMPTowerCmb` | `TsComboBox` | — | `Enabled=false` · `ItemIndex=0` · `Text="全上"` · `Items.Strings=["全上","1个","2个","3个","4个"]` | `0x51C76F` |
| `NCOptionForm/SettingTabs/MagicPool/AutoDown5Edt` | `TsSpinEdit` | — | `Enabled=false` · `MaxLength=3` · `Text="1"` · `MaxValue=999` · `MinValue=6` · `Value=1` | `0x51C988` |
| `NCOptionForm/SettingTabs/MagicPool/MPSpeedFirst` | `TsCheckBox` | 【速度种子】必种 | `Enabled=false` | `0x51CB32` |
| `NCOptionForm/SettingTabs/MagicPool/MPExchange_GP` | `TGroupBox` | 自动用晶石兑换 | — | `0x51CBD6` |
| `NCOptionForm/SettingTabs/MagicPool/MPExchange_GP/MPExchange_BJ` | `TsCheckBox` | 暴击碎片 | — | `0x51CC35` |
| `NCOptionForm/SettingTabs/MagicPool/MPExchange_GP/MPExchange_SB` | `TsCheckBox` | 闪避碎片 | — | `0x51CCC9` |
| `NCOptionForm/SettingTabs/MagicPool/MPExchange_GP/MPExchange_XX` | `TsCheckBox` | 吸血碎片 | — | `0x51CD5D` |
| `NCOptionForm/SettingTabs/MagicPool/MPExchange_GP/MPExchange_FY` | `TsCheckBox` | 防御碎片 | — | `0x51CDF2` |
| `NCOptionForm/SettingTabs/MagicPool/MPExchange_GP/MPExchange_GBJ` | `TsCheckBox` | 高级暴击碎片 | — | `0x51CE87` |
| `NCOptionForm/SettingTabs/MagicPool/MPExchange_GP/MPExchange_GSB` | `TsCheckBox` | 高级闪避碎片 | — | `0x51CF20` |
| `NCOptionForm/SettingTabs/MagicPool/MPExchange_GP/MPExchange_GXX` | `TsCheckBox` | 高级吸血碎片 | — | `0x51CFB9` |
| `NCOptionForm/SettingTabs/MagicPool/MPExchange_GP/MPExchange_GFY` | `TsCheckBox` | 高级防御碎片 | — | `0x51D053` |
| `NCOptionForm/SettingTabs/MagicPool/MPExchange_GP/MPExchange_White` | `TsCheckBox` | 白色营养液 | — | `0x51D0ED` |
| `NCOptionForm/SettingTabs/MagicPool/MPExchange_GP/MPExchange_Yellow` | `TsCheckBox` | 黄色营养液 | — | `0x51D187` |
| `NCOptionForm/SettingTabs/MagicPool/MPExchange_GP/MPExchange_Red` | `TsCheckBox` | 红色营养液 | — | `0x51D222` |
| `NCOptionForm/SettingTabs/MagicPool/MPExchange_GP/MPExchange_ZTL` | `TsCheckBox` | 中级体力果 | — | `0x51D2BA` |
| `NCOptionForm/SettingTabs/MagicPool/MPExchange_GP/MPExchange_GTL` | `TsCheckBox` | 高级体力果 | — | `0x51D351` |
| `NCOptionForm/SettingTabs/MagicPool/MPExchange_GP/MPExchange_ZJY` | `TsCheckBox` | 中级经验果 | — | `0x51D3E8` |
| `NCOptionForm/SettingTabs/MagicPool/MPExchange_GP/MPExchange_GJY` | `TsCheckBox` | 高级经验果 | — | `0x51D480` |
| `NCOptionForm/SettingTabs/MagicPool/MPExchange_GP/MPExchange_ZXL` | `TsCheckBox` | 中级洗练果 | — | `0x51D518` |
| `NCOptionForm/SettingTabs/MagicPool/MPExchange_GP/MPExchange_7Colors` | `TsCheckBox` | 七彩精华 | — | `0x51D5B0` |
| `NCOptionForm/SettingTabs/MagicPool/MPExchange_GP/MPExchange_3Colors` | `TsCheckBox` | 三色精华 | — | `0x51D64A` |
| `NCOptionForm/SettingTabs/MagicPool/MPExchange_GP/MPExchange_XXS` | `TsCheckBox` | 星星石 | — | `0x51D6E4` |
| `NCOptionForm/SettingTabs/MagicPool/MPExchange_GP/MPExchange_PTWCD` | `TsCheckBox` | 普通忘尘丹 | — | `0x51D777` |
| `NCOptionForm/SettingTabs/MagicPool/MPExchange_GP/MPExchange_GJWCD` | `TsCheckBox` | 高级忘尘丹 | — | `0x51D811` |
| `NCOptionForm/SettingTabs/MagicPool/MPExchange_GP/MPExchange_TJWCD` | `TsCheckBox` | 特级忘尘丹 | — | `0x51D8AB` |
| `NCOptionForm/SettingTabs/MagicPool/MPExchange_GP/MPExchange_JLZSHJ` | `TsCheckBox` | 精良战士护甲 | — | `0x51D944` |
| `NCOptionForm/SettingTabs/MagicPool/MPExchange_GP/MPExchange_JLZSCJ` | `TsCheckBox` | 精良战士长剑 | — | `0x51D9E1` |
| `NCOptionForm/SettingTabs/MagicPool/MPExchange_GP/MPExchange_JLZSJZ` | `TsCheckBox` | 精良战士戒指 | — | `0x51DA7E` |
| `NCOptionForm/SettingTabs/MagicPool/MPExchange_GP/MPExchange_JLZSSP` | `TsCheckBox` | 精良战士饰品 | — | `0x51DB1B` |
| `NCOptionForm/SettingTabs/MagicPool/MPUpgradeLand` | `TsCheckBox` | 自动升级土地 | — | `0x51DBB9` |
| `NCOptionForm/SettingTabs/MagicPool/MPDestinyFirst` | `TsCheckBox` | 【天命种子】必种 | — | `0x51DC52` |
| `NCOptionForm/SettingTabs/MagicPool/MPTowerNOFeed` | `TsCheckBox` | 刷塔中不加体力（有吸血技能才选，慎重） | — | `0x51DCF0` |
| `NCOptionForm/SettingTabs/MagicPool/MPSPGreen_EXP` | `TsCheckBox` | 神奇绿液秒熟【特级经验种子】 | — | `0x51DDA5` |
| `NCOptionForm/SettingTabs/MagicPool/MPSPGreen_HP` | `TsCheckBox` | 神奇绿液秒熟【特级体力种子】 | — | `0x51DE4E` |
| `NCOptionForm/SettingTabs/MagicPool/MPSPGreen_XL` | `TsCheckBox` | 神奇绿液秒熟【高级洗练种子】 | — | `0x51DEF7` |
| `NCOptionForm/SettingTabs/MagicPool/NOZhuZao` | `TsCheckBox` | 不自动神铸灵宝(每日免费依然会铸造) | — | `0x51DFA0` |
| `NCOptionForm/SettingTabs/MagicPool/MPSPGreen_XuanYuan` | `TsCheckBox` | 神奇绿液秒熟【玄元种子】 | — | `0x51E04E` |
| `NCOptionForm/SettingTabs/MagicPool/MPXuanYuanFirstEdt` | `TsSpinEdit` | — | `MaxLength=2` · `Text="20"` · `MaxValue=99` · `MinValue=0` · `Value=20` | `0x51E0F8` |
| `NCOptionForm/SettingTabs/Sale` | `TsTabSheet` | 出售设置 | — | `0x51E2A0` |
| `NCOptionForm/SettingTabs/Sale/SalePages` | `TsPageControl` | — | `ActivePage="Crops_Page"` | `0x51E2F1` |
| `NCOptionForm/SettingTabs/Sale/SalePages/Crops_Page` | `TsTabSheet` | 果实 | — | `0x51E37E` |
| `NCOptionForm/SettingTabs/Sale/SalePages/Crops_Page/SaveText` | `TsLabel` | 保留规则 | — | `0x51E3D1` |
| `NCOptionForm/SettingTabs/Sale/SalePages/Crops_Page/SaleText` | `TsLabel` | 售出规则 | — | `0x51E417` |
| `NCOptionForm/SettingTabs/Sale/SalePages/Crops_Page/Dish_Tips` | `TsLabel` | 注：[牧草]和[被锁定的果实]无法按本规则出售，时光果实，当期节气果实也不会显示 | — | `0x51E45E` |
| `NCOptionForm/SettingTabs/Sale/SalePages/Crops_Page/NCSave` | `TsListBox` | — | `MultiSelect=true` | `0x51E559` |
| `NCOptionForm/SettingTabs/Sale/SalePages/Crops_Page/NCSale` | `TsListBox` | — | `MultiSelect=true` | `0x51E6CD` |
| `NCOptionForm/SettingTabs/Sale/SalePages/Crops_Page/AllLTR` | `TsButton` | &gt;&gt;<br>全部售出 | `OnClick="AllLTRClick"` | `0x51E842` |
| `NCOptionForm/SettingTabs/Sale/SalePages/Crops_Page/LTR` | `TsButton` | &gt;<br>售出 | `OnClick="LTRClick"` | `0x51E8E8` |
| `NCOptionForm/SettingTabs/Sale/SalePages/Crops_Page/RTL` | `TsButton` | &lt;<br>保留 | `OnClick="RTLClick"` | `0x51E984` |
| `NCOptionForm/SettingTabs/Sale/SalePages/Crops_Page/AllRTL` | `TsButton` | &lt;&lt;<br>全部保留 | `OnClick="AllRTLClick"` | `0x51EA20` |
| `NCOptionForm/SettingTabs/Sale/SalePages/Crops_Page/OnlyIHave` | `TsCheckBox` | 仅显示仓库有的 | `Checked=true` · `State="cbChecked"` · `OnClick="OnlyIHaveClick"` | `0x51EAC7` |
| `NCOptionForm/SettingTabs/Sale/SalePages/Crops_Page/AutoSale` | `TsCheckBox` | 自动卖出并保留果实个数 | — | `0x51EB90` |
| `NCOptionForm/SettingTabs/Sale/SalePages/Crops_Page/LowEdt` | `TsSpinEdit` | — | `MaxLength=5` · `Text="200"` · `Increment=100` · `MaxValue=99999` · `MinValue=0` · `Value=200` | `0x51EC30` |
| `NCOptionForm/SettingTabs/Sale/SalePages/Crops_Page/ExceptMill` | `TsCheckBox` | 不卖牧场能用到的作物 | `Checked=true` · `State="cbChecked"` · `OnClick="ExceptMillClick"` | `0x51EDDD` |
| `NCOptionForm/SettingTabs/Sale/SalePages/Crops_Page/ExceptShop` | `TsCheckBox` | 不卖出2.0加工坊和订单的果实 | `Checked=true` · `State="cbChecked"` · `OnClick="ExceptShopClick"` | `0x51EEAF` |
| `NCOptionForm/SettingTabs/Sale/SalePages/Seeds_Page` | `TsTabSheet` | 种子 | — | `0x51EF8C` |
| `NCOptionForm/SettingTabs/Sale/SalePages/Seeds_Page/SaveSeedsText` | `TsLabel` | 保留规则 | — | `0x51EFDF` |
| `NCOptionForm/SettingTabs/Sale/SalePages/Seeds_Page/SaleSeedsText` | `TsLabel` | 售出规则 | — | `0x51F02A` |
| `NCOptionForm/SettingTabs/Sale/SalePages/Seeds_Page/Seeds_Tips` | `TsLabel` | 注：[牧草]和[被锁定的种子]无法按本规则出售 | — | `0x51F076` |
| `NCOptionForm/SettingTabs/Sale/SalePages/Seeds_Page/Only3Star` | `TsLabel` | 注：以上列表种子都是已经3星，未3星种子不会显示 | — | `0x51F150` |
| `NCOptionForm/SettingTabs/Sale/SalePages/Seeds_Page/SeedsSave` | `TsListBox` | — | `MultiSelect=true` | `0x51F22B` |
| `NCOptionForm/SettingTabs/Sale/SalePages/Seeds_Page/SeedsSale` | `TsListBox` | — | `MultiSelect=true` | `0x51F3A2` |
| `NCOptionForm/SettingTabs/Sale/SalePages/Seeds_Page/AllSeedsLTR` | `TsButton` | &gt;&gt;<br>全部售出 | `OnClick="AllLTRClick"` | `0x51F51A` |
| `NCOptionForm/SettingTabs/Sale/SalePages/Seeds_Page/SeedsLTR` | `TsButton` | &gt;<br>售出 | `OnClick="LTRClick"` | `0x51F5C5` |
| `NCOptionForm/SettingTabs/Sale/SalePages/Seeds_Page/SeedsRTL` | `TsButton` | &lt;<br>保留 | `OnClick="RTLClick"` | `0x51F666` |
| `NCOptionForm/SettingTabs/Sale/SalePages/Seeds_Page/AllSeedsRTL` | `TsButton` | &lt;&lt;<br>全部保留 | `OnClick="AllRTLClick"` | `0x51F707` |
| `NCOptionForm/SettingTabs/Sale/SalePages/Seeds_Page/OnlyIHaveSeeds` | `TsCheckBox` | 仅显示背包有的 | `Checked=true` · `State="cbChecked"` · `OnClick="OnlyIHaveClick"` | `0x51F7B3` |
| `NCOptionForm/SettingTabs/Sale/SalePages/Seeds_Page/AutoSaleSeeds` | `TsCheckBox` | 自动卖出并保留种子个数 | — | `0x51F881` |
| `NCOptionForm/SettingTabs/Sale/SalePages/Seeds_Page/LowEdtSeeds` | `TsSpinEdit` | — | `MaxLength=5` · `Text="200"` · `Increment=100` · `MaxValue=99999` · `MinValue=0` · `Value=200` | `0x51F926` |
| `NCOptionForm/SettingTabs/Sale/SalePages/Seeds_Page/ExceptMillSeeds` | `TsCheckBox` | 不卖农场2.0加工坊能用到的种子 | `Checked=true` · `State="cbChecked"` · `OnClick="ExceptMillSeedsClick"` | `0x51FAD8` |
| `NCOptionForm/SettingTabs/Sale/SalePages/Fishes_Page` | `TsTabSheet` | 成鱼 | — | `0x51FBC1` |
| `NCOptionForm/SettingTabs/Sale/SalePages/Fishes_Page/AutoSaleFishes` | `TsCheckBox` | 自动出售所有成鱼(上锁的无法卖出) | — | `0x51FC15` |
| `NCOptionForm/SettingTabs/WhiteList` | `TsTabSheet` | 白名单 | — | `0x51FCC8` |
| `NCOptionForm/SettingTabs/WhiteList/WhiteListTips` | `TsLabel` | 提示：在主界面[好友列表]，[鼠标右键]可以设置白名单选项 | — | `0x51FD1C` |
| `NCOptionForm/SettingTabs/WhiteList/WhiteListView` | `TsListView` | 双击删除 | `Columns=[{"Caption":"编号","MaxWidth":50,"MinWidth":50},{"Caption":"昵称","MaxWidth":120,"MinWidth":120,"Width":120},{"Caption":"等级","MaxWidth":50,"MinWidth":50}]` · `MultiSelect=true` · `ReadOnly=true` · `OnColumnClick="ListView_ViewColumnClick"` · `OnCompare="ListView_ViewCompare"` · `OnDblClick="WhiteListViewDblClick"` · `OnKeyDown="WhiteListViewKeyDown"` | `0x51FE0C` |
| `NCOptionForm/SettingTabs/WhiteList/DeleteWhite` | `TsButton` | 清空 | `OnClick="DeleteWhiteClick"` | `0x5200E6` |
| `NCOptionForm/SettingTabs/WhiteList/NoQzoneBtn` | `TsButton` | 所有空间好友 | `OnClick="NoQzoneBtnClick"` | `0x520170` |
| `NCOptionForm/SettingTabs/WhiteList/NCWhiteNoScrounge` | `TsCheckBox` | 不偷 | `Checked=true` · `State="cbChecked"` | `0x520200` |
| `NCOptionForm/SettingTabs/WhiteList/NCWhiteNoHelp` | `TsCheckBox` | 不除草、除虫和浇水 | `Checked=true` · `State="cbChecked"` | `0x5202AF` |
| `NCOptionForm/SettingTabs/WhiteList/NCWhiteNOBad` | `TsCheckBox` | 不放杂草 | `Checked=true` · `State="cbChecked"` | `0x520369` |
| `NCOptionForm/SettingTabs/GiftWishTab` | `TsTabSheet` | 祝福列表 | — | `0x520419` |
| `NCOptionForm/SettingTabs/GiftWishTab/GiftWish` | `TsPageControl` | — | `ActivePage="Wish"` | `0x520471` |
| `NCOptionForm/SettingTabs/GiftWishTab/GiftWish/Wish` | `TsTabSheet` | 祝福名单 | — | `0x5204F7` |
| `NCOptionForm/SettingTabs/GiftWishTab/GiftWish/Wish/WishTips` | `TsLabel` | 提示：在主界面[好友列表]，[鼠标右键]可以设置祝福选项 | — | `0x520548` |
| `NCOptionForm/SettingTabs/GiftWishTab/GiftWish/Wish/WishListView` | `TsListView` | 双击可以删除送礼设置 | `Columns=[{"Caption":"编号","MaxWidth":50,"MinWidth":50},{"Caption":"昵称","MaxWidth":120,"MinWidth":120,"Width":120},{"Caption":"等级","MaxWidth":50,"MinWidth":50}]` · `MultiSelect=true` · `ReadOnly=true` · `OnColumnClick="ListView_ViewColumnClick"` · `OnCompare="ListView_ViewCompare"` · `OnDblClick="WishListViewDblClick"` · `OnKeyDown="WishListViewKeyDown"` | `0x520631` |
| `NCOptionForm/SettingTabs/GiftWishTab/GiftWish/Wish/WishClearBtn` | `TsButton` | 清空 | `OnClick="WishClearBtnClick"` | `0x520914` |
| `NCOptionForm/SettingTabs/System` | `TsTabSheet` | 系统设置 | — | `0x5209A3` |
| `NCOptionForm/SettingTabs/System/ScanFriendRestText` | `TsLabel` | 个好友休息 | — | `0x5209F6` |
| `NCOptionForm/SettingTabs/System/ScanFriendRestTo` | `TsLabel` | 至 | — | `0x520A48` |
| `NCOptionForm/SettingTabs/System/ScanFriendRestR` | `TsLabel` | 秒 | — | `0x520A91` |
| `NCOptionForm/SettingTabs/System/ScanFriendDelayText` | `TsLabel` | 翻阅好友农场间隔 | — | `0x520AD9` |
| `NCOptionForm/SettingTabs/System/ScanFriendDelayTo` | `TsLabel` | 至 | — | `0x520B32` |
| `NCOptionForm/SettingTabs/System/sLabel2` | `TsLabel` | 毫秒 | — | `0x520B7C` |
| `NCOptionForm/SettingTabs/System/CheckServerTimeText` | `TsLabel` | 分钟 | — | `0x520BBE` |
| `NCOptionForm/SettingTabs/System/RestDelayM` | `TsLabel` | 分钟休息 | — | `0x520C0C` |
| `NCOptionForm/SettingTabs/System/RestDelayR` | `TsLabel` | 分钟 | — | `0x520C54` |
| `NCOptionForm/SettingTabs/System/WorkUntilR` | `TsLabel` | 分钟自动执行 | — | `0x520C99` |
| `NCOptionForm/SettingTabs/System/ScanFriendRest` | `TsCheckBox` | 每翻阅 | `Checked=true` · `State="cbChecked"` · `OnClick="ScanFriendRestClick"` | `0x520CE6` |
| `NCOptionForm/SettingTabs/System/ScanFriendEdt` | `TsEdit` | — | `MaxLength=3` · `Text="30"` · `OnKeyPress="LowLevelEdtKeyPress"` | `0x520DB0` |
| `NCOptionForm/SettingTabs/System/ScanFriendRestL` | `TsSpinEdit` | — | `MaxLength=2` · `ReadOnly=true` · `Text="15"` · `MaxValue=20` · `MinValue=10` · `Value=15` | `0x520F4F` |
| `NCOptionForm/SettingTabs/System/ScanFriendRestH` | `TsSpinEdit` | — | `MaxLength=2` · `Text="20"` · `MaxValue=45` · `MinValue=25` · `Value=20` | `0x5210FD` |
| `NCOptionForm/SettingTabs/System/ScanFriendDelayL` | `TsSpinEdit` | — | `MaxLength=3` · `ReadOnly=true` · `Text="500"` · `MaxValue=999` · `MinValue=500` · `Value=500` | `0x5212A1` |
| `NCOptionForm/SettingTabs/System/ScanFriendDelayH` | `TsSpinEdit` | — | `MaxLength=5` · `Text="1000"` · `Increment=100` · `MaxValue=10000` · `MinValue=1000` · `Value=1000` | `0x521453` |
| `NCOptionForm/SettingTabs/System/CheckServerTime` | `TsCheckBox` | 自动校对时间 间隔 | `Checked=true` · `State="cbChecked"` | `0x521609` |
| `NCOptionForm/SettingTabs/System/CheckServerTimeEdt` | `TsEdit` | — | `MaxLength=3` · `Text="120"` · `OnKeyPress="LowLevelEdtKeyPress"` | `0x5216C3` |
| `NCOptionForm/SettingTabs/System/RestDelay` | `TsCheckBox` | 每工作 | `Checked=true` · `State="cbChecked"` | `0x521869` |
| `NCOptionForm/SettingTabs/System/WorkEdt` | `TsEdit` | — | `MaxLength=3` · `Text="120"` · `OnKeyPress="LowLevelEdtKeyPress"` | `0x521911` |
| `NCOptionForm/SettingTabs/System/RestDelayEdt` | `TsEdit` | — | `MaxLength=3` · `Text="30"` · `OnKeyPress="LowLevelEdtKeyPress"` | `0x521AAB` |
| `NCOptionForm/SettingTabs/System/WorkUntil` | `TsCheckBox` | 工作 | `Checked=true` · `State="cbChecked"` · `OnClick="WorkUntilClick"` | `0x521C4A` |
| `NCOptionForm/SettingTabs/System/TimeEdt` | `TsEdit` | — | `MaxLength=4` · `Text="360"` · `OnKeyPress="LowLevelEdtKeyPress"` | `0x521D09` |
| `NCOptionForm/SettingTabs/System/DoType` | `TsRadioGroup` | 动作 | `ItemIndex=0` · `Items.Strings=["退出程序","关闭电脑"]` | `0x521EA3` |
| `NCOptionForm/SettingTabs/System/OnlyOneTime` | `TsCheckBox` | 仅本次有效 | `Checked=true` · `State="cbChecked"` | `0x521F77` |
| `NCOptionForm/SettingTabs/System/CloseIsMin` | `TsCheckBox` | 关闭时最小化 | — | `0x522027` |
| `NCOptionForm/OKBtn` | `TsButton` | 确定 | `Default=true` · `OnClick="OKBtnClick"` | `0x5220BF` |
| `NCOptionForm/CancelBtn` | `TsButton` | 取消 | `Cancel=true` · `OnClick="CancelBtnClick"` | `0x522146` |
| `NCOptionForm/OneKeySet` | `TsRadioGroup` | 一键设置 | `Columns=3` · `ItemIndex=0` · `Items.Strings=["默认","秒偷","安全"]` · `OnChanging="OneKeySetChanging"` | `0x5221D4` |
| `NCOptionForm/PopupMenu_XT` | `TPopupMenu` | — | — | `0x5222E5` |
| `NCOptionForm/PopupMenu_XT/N5` | `TMenuItem` | 全选 | `OnClick="N5Click"` | `0x52233F` |
| `NCOptionForm/PopupMenu_XT/N1` | `TMenuItem` | 反选 | `OnClick="N1Click"` | `0x522370` |

### TNCShopForm

资源 `10/TNCSHOPFORM/0`，VA `0x95DDA4`。

| 组件路径 | 类 | 标题或提示 | 交互属性及事件 | 重建 PE 偏移 |
|---|---|---|---|---:|
| `NCShopForm` | `TNCShopForm` | 农场商店 | `Position="poScreenCenter"` · `OnCreate="FormCreate"` · `OnShow="FormShow"` | `0x5223A8` |
| `NCShopForm/ShopPages` | `TsPageControl` | — | `ActivePage="NormalSeeds"` | `0x522511` |
| `NCShopForm/ShopPages/NormalSeeds` | `TsTabSheet` | 普通种子 | — | `0x52259F` |
| `NCShopForm/ShopPages/NormalSeeds/NormalViews` | `TsListView` | — | `Columns=[{"Caption":"编号"},{"Caption":"种子名称","Width":80},{"Caption":"等级"},{"Caption":"购价"},{"Caption":"季"},{"Caption":"评估分值","Width":80},{"Caption":"订"},{"Caption":"加"},{"Caption":"牧场"},{"Caption":"图鉴"}]` · `ReadOnly=true` · `OnColumnClick="ListView_ViewColumnClick"` · `OnCompare="ListView_ViewCompare"` | `0x5225F7` |
| `NCShopForm/ShopPages/NormalSeeds/NormalBuy` | `TsBitBtn` | 购买 | `OnClick="NormalBuyClick"` | `0x5228BA` |
| `NCShopForm/ShopPages/RedSeeds` | `TsTabSheet` | 红土种子 | — | `0x522941` |
| `NCShopForm/ShopPages/RedSeeds/RedViews` | `TsListView` | — | `Columns=[{"Caption":"编号"},{"Caption":"种子名称","Width":80},{"Caption":"等级"},{"Caption":"购价"},{"Caption":"季"},{"Caption":"评估分值","Width":80},{"Caption":"订"},{"Caption":"加"},{"Caption":"牧场"},{"Caption":"图鉴"}]` · `ReadOnly=true` · `OnColumnClick="ListView_ViewColumnClick"` · `OnCompare="ListView_ViewCompare"` | `0x522996` |
| `NCShopForm/ShopPages/RedSeeds/RedBuy` | `TsBitBtn` | 购买 | `OnClick="RedBuyClick"` | `0x522C56` |
| `NCShopForm/ShopPages/BlackSeeds` | `TsTabSheet` | 黑土种子 | — | `0x522CD7` |
| `NCShopForm/ShopPages/BlackSeeds/BlackViews` | `TsListView` | — | `Columns=[{"Caption":"编号"},{"Caption":"种子名称","Width":80},{"Caption":"等级"},{"Caption":"购价"},{"Caption":"季"},{"Caption":"评估分值"},{"Caption":"订"},{"Caption":"加"},{"Caption":"牧场"},{"Caption":"图鉴"}]` · `ReadOnly=true` · `OnColumnClick="ListView_ViewColumnClick"` · `OnCompare="ListView_ViewCompare"` | `0x522D2E` |
| `NCShopForm/ShopPages/BlackSeeds/BlackBuy` | `TsBitBtn` | 购买 | `OnClick="BlackBuyClick"` | `0x522FE8` |
| `NCShopForm/ShopPages/GoldSeeds` | `TsTabSheet` | 金土种子 | — | `0x52306D` |
| `NCShopForm/ShopPages/GoldSeeds/GoldViews` | `TsListView` | — | `Columns=[{"Caption":"编号"},{"Caption":"种子名称","Width":80},{"Caption":"等级"},{"Caption":"购价"},{"Caption":"季"},{"Caption":"评估分值"},{"Caption":"订"},{"Caption":"加"},{"Caption":"牧场"},{"Caption":"图鉴"}]` · `ReadOnly=true` · `OnColumnClick="ListView_ViewColumnClick"` · `OnCompare="ListView_ViewCompare"` | `0x5230C3` |
| `NCShopForm/ShopPages/GoldSeeds/GoldBuy` | `TsBitBtn` | 购买 | `OnClick="GoldBuyClick"` | `0x52337C` |
| `NCShopForm/ShopPages/PurpleSeeds` | `TsTabSheet` | 紫晶种子 | — | `0x5233FF` |
| `NCShopForm/ShopPages/PurpleSeeds/PurpleViews` | `TsListView` | — | `Columns=[{"Caption":"编号"},{"Caption":"种子名称","Width":80},{"Caption":"等级"},{"Caption":"购价"},{"Caption":"季"},{"Caption":"评估分值"},{"Caption":"订"},{"Caption":"加"},{"Caption":"牧场"},{"Caption":"图鉴"}]` · `ReadOnly=true` · `OnColumnClick="ListView_ViewColumnClick"` · `OnCompare="ListView_ViewCompare"` | `0x523457` |
| `NCShopForm/ShopPages/PurpleSeeds/PurpleBuy` | `TsBitBtn` | 购买 | `OnClick="PurpleBuyClick"` | `0x523712` |
| `NCShopForm/ShopPages/BlueSeeds` | `TsTabSheet` | 蓝晶种子 | — | `0x523799` |
| `NCShopForm/ShopPages/BlueSeeds/BlueViews` | `TsListView` | — | `Columns=[{"Caption":"编号"},{"Caption":"种子名称","Width":80},{"Caption":"等级"},{"Caption":"购价"},{"Caption":"季"},{"Caption":"评估分值"},{"Caption":"订"},{"Caption":"加"},{"Caption":"牧场"},{"Caption":"图鉴"}]` · `ReadOnly=true` · `OnColumnClick="ListView_ViewColumnClick"` · `OnCompare="ListView_ViewCompare"` | `0x5237EF` |
| `NCShopForm/ShopPages/BlueSeeds/BlueBuy` | `TsBitBtn` | 购买 | `OnClick="BlueBuyClick"` | `0x523AA8` |
| `NCShopForm/ShopPages/BlackGoldSeeds` | `TsTabSheet` | 黑晶种子 | — | `0x523B2B` |
| `NCShopForm/ShopPages/BlackGoldSeeds/BlackGoldViews` | `TsListView` | — | `Columns=[{"Caption":"编号"},{"Caption":"种子名称","Width":80},{"Caption":"等级"},{"Caption":"购价"},{"Caption":"季"},{"Caption":"评估分值"},{"Caption":"订"},{"Caption":"加"},{"Caption":"牧场"},{"Caption":"图鉴"}]` · `ReadOnly=true` · `OnColumnClick="ListView_ViewColumnClick"` · `OnCompare="ListView_ViewCompare"` | `0x523B86` |
| `NCShopForm/ShopPages/BlackGoldSeeds/BlackGoldBuy` | `TsBitBtn` | 购买 | `OnClick="BlackGoldBuyClick"` | `0x523E44` |
| `NCShopForm/ShopPages/Fishes` | `TsTabSheet` | 鱼苗 | — | `0x523ED1` |
| `NCShopForm/ShopPages/Fishes/FishBuyBtn` | `TsBitBtn` | 购买 | `OnClick="FishBuyBtnClick"` | `0x523F20` |
| `NCShopForm/ShopPages/Fishes/FishView` | `TsListView` | — | `Columns=[{"Caption":"编号"},{"Caption":"鱼苗名称","Width":80},{"Caption":"等级"},{"Caption":"评估分值","Width":80},{"Caption":"购价"},{"Caption":"金钱/小时","Width":80},{"Caption":"经验/小时","Width":80},{"Caption":"占用容量","Width":80}]` · `ReadOnly=true` · `OnColumnClick="ListView_ViewColumnClick"` · `OnCompare="ListView_ViewCompare"` | `0x523FA8` |
| `NCShopForm/ShopPages/Items` | `TsTabSheet` | 装饰 | — | `0x524271` |
| `NCShopForm/ShopPages/Items/Tips` | `TsLabel` | 温馨提示：性价比为得到1点经验所需金钱，越小越好 | — | `0x5242BF` |
| `NCShopForm/ShopPages/Items/ItemsViews` | `TsListView` | — | `Columns=[{"Caption":"选定"},{"Caption":"装饰名称","Width":80},{"Caption":"购价"},{"Caption":"经验"},{"Caption":"评估分值","Width":80},{"Caption":"性价比(购价÷经验)","Width":120},{"Caption":"我的有效期","Width":80}]` · `ReadOnly=true` · `OnColumnClick="ListView_ViewColumnClick"` · `OnCompare="ListView_ViewCompare"` · `OnCustomDrawItem="ItemsViewsCustomDrawItem"` | `0x524395` |
| `NCShopForm/ShopPages/Items/ItemsBuyBtn` | `TsBitBtn` | 购买选中装饰 | `OnClick="ItemsBuyBtnClick"` | `0x524681` |
| `NCShopForm/ShopPages/Items/AutoBuyBtn` | `TsBitBtn` | 购买未购装饰 | `OnClick="AutoBuyBtnClick"` | `0x524713` |
| `NCShopForm/ShopPages/Items/ReFreshItem` | `TsBitBtn` | 刷新 | `OnClick="ReFreshItemClick"` | `0x5247A3` |
| `NCShopForm/ShopPages/SeedsMix` | `TsTabSheet` | 杂交种子合成 | — | `0x52482E` |
| `NCShopForm/ShopPages/SeedsMix/MixSeedsTips` | `TsLabel` | 合成                                      ×                      ==&gt; | — | `0x524887` |
| `NCShopForm/ShopPages/SeedsMix/MixSeedsSays` | `TsLabel` | 操作技巧：点击上面列表种子，就可指定下方合成种子 | — | `0x524912` |
| `NCShopForm/ShopPages/SeedsMix/MixSeedsViews` | `TsListView` | — | `Columns=[{"Caption":"杂交种子","Width":80},{"Caption":"等级"},{"Caption":"当前数量","Width":80},{"Caption":"图鉴","Width":200}]` · `ReadOnly=true` · `OnClick="MixSeedsViewsClick"` · `OnColumnClick="ListView_ViewColumnClick"` · `OnCompare="ListView_ViewCompare"` | `0x5249EF` |
| `NCShopForm/ShopPages/SeedsMix/ComboBox_SeedsMix` | `TsComboBox` | — | `ItemIndex=-1` | `0x524C65` |
| `NCShopForm/ShopPages/SeedsMix/SeedsMixEdt` | `TsSpinEdit` | — | `MaxLength=5` · `Text="1"` · `MaxValue=10000` · `MinValue=1` · `Value=1` | `0x524E2E` |
| `NCShopForm/ShopPages/SeedsMix/MixSeedsBtn` | `TsButton` | 开始合成 | `OnClick="MixSeedsBtnClick"` | `0x524FCF` |
| `NCShopForm/ShopPages/SeedsMix/UseHas` | `TsCheckBox` | 使用现有种子 | — | `0x52505D` |
| `NCShopForm/ShopPages/SeedsMix/ReFreshBag` | `TsButton` | 刷新 | `OnClick="ReFreshBagClick"` | `0x5250F0` |
| `NCShopForm/NumberTips` | `TsPanel` | — | `Visible=false` | `0x525179` |
| `NCShopForm/NumberTips/BuyText` | `TsLabel` | 购买数量 | — | `0x5251DE` |
| `NCShopForm/NumberTips/BuyEdt` | `TsSpinEdit` | — | `MaxLength=5` · `Text="1"` · `MaxValue=10000` · `MinValue=1` · `Value=1` | `0x525223` |
| `NCShopForm/NumberTips/OKBtn` | `TsButton` | 确定 | `OnClick="OKBtnClick"` | `0x5253BD` |
| `NCShopForm/NumberTips/CancelBtn` | `TsButton` | 取消 | `OnClick="CancelBtnClick"` | `0x525439` |

### TPathDialogForm

资源 `10/TPATHDIALOGFORM/0`，VA `0x960EC0`。

| 组件路径 | 类 | 标题或提示 | 交互属性及事件 | 重建 PE 偏移 |
|---|---|---|---|---:|
| `PathDialogForm` | `TPathDialogForm` | Select directory | `Position="poScreenCenter"` | `0x5254C4` |
| `PathDialogForm/sLabel1` | `TsLabel` | — | — | `0x5255BC` |
| `PathDialogForm/sBitBtn1` | `TsBitBtn` | OK | `Default=true` · `ModalResult=1` · `OnClick="sBitBtn1Click"` | `0x5255EC` |
| `PathDialogForm/sBitBtn2` | `TsBitBtn` | Cancel | `Cancel=true` · `ModalResult=2` · `OnClick="sBitBtn2Click"` | `0x52568D` |
| `PathDialogForm/sBitBtn3` | `TsBitBtn` | Create | `Enabled=false` · `OnClick="sBitBtn3Click"` | `0x525731` |
| `PathDialogForm/sShellTreeView1` | `TsShellTreeView` | — | `OnChange="sShellTreeView1Change"` | `0x5257C7` |
| `PathDialogForm/sScrollBox1` | `TsScrollBox` | — | `Visible=false` | `0x5259C6` |
| `PathDialogForm/sSkinProvider1` | `TsSkinProvider` | — | — | `0x525A45` |
| `PathDialogForm/ImageList1` | `TsAlphaImageList` | — | — | `0x525AC5` |

### TRzFrmCustomizeToolbar

资源 `10/TRZFRMCUSTOMIZETOOLBAR/0`，VA `0x961500`。

| 组件路径 | 类 | 标题或提示 | 交互属性及事件 | 重建 PE 偏移 |
|---|---|---|---|---:|
| `RzFrmCustomizeToolbar` | `TRzFrmCustomizeToolbar` | Customize Toolbar | `OnCreate="FormCreate"` | `0x525B04` |
| `RzFrmCustomizeToolbar/BtnSpacer` | `TSpeedButton` | Add a Spacer | `Visible=false` | `0x525C6D` |
| `RzFrmCustomizeToolbar/BtnGrooveSpacer` | `TSpeedButton` | Add a Grooved Spacer | `Visible=false` | `0x52632B` |
| `RzFrmCustomizeToolbar/LblHint` | `TRzLabel` | LblHint | — | `0x5269F7` |
| `RzFrmCustomizeToolbar/LblTextOptions` | `TRzLabel` | LblTextOptions | — | `0x526A39` |
| `RzFrmCustomizeToolbar/BtnClose` | `TRzButton` | Close | `ModalResult=1` | `0x526A8A` |
| `RzFrmCustomizeToolbar/LstControls` | `TRzCheckList` | — | `OnChange="LstControlsChange"` · `OnClick="LstControlsClick"` · `OnDragDrop="LstControlsDragDrop"` · `OnDragOver="LstControlsDragOver"` · `OnDrawItem="ListBoxDrawItem"` · `OnEndDrag="LstControlsEndDrag"` · `OnMouseDown="LstControlsMouseDown"` | `0x526AF2` |
| `RzFrmCustomizeToolbar/CbxTextOptions` | `TRzComboBox` | — | `OnClick="CbxTextOptionsClick"` | `0x526C2D` |
| `RzFrmCustomizeToolbar/BtnMoveUp` | `TRzButton` | MoveUp | `OnClick="BtnMoveUpClick"` | `0x526CB5` |
| `RzFrmCustomizeToolbar/BtnMoveDown` | `TRzButton` | MoveDown | `OnClick="BtnMoveDownClick"` | `0x526D29` |
| `RzFrmCustomizeToolbar/Timer1` | `TTimer` | — | `Enabled=false` · `Interval=100` · `OnTimer="Timer1Timer"` | `0x526DA3` |

### TsCalcForm

资源 `10/TSCALCFORM/0`，VA `0x9627EC`。

| 组件路径 | 类 | 标题或提示 | 交互属性及事件 | 重建 PE 偏移 |
|---|---|---|---|---:|
| `sCalcForm` | `TsCalcForm` | Calculator | `Tag=-98` · `KeyPreview=true` · `Position="poMainFormCenter"` · `OnCreate="FormCreate"` · `OnDeactivate="FormDeactivate"` · `OnKeyPress="FormKeyPress"` · `OnShow="FormShow"` | `0x526DF0` |
| `sCalcForm/FMainPanel` | `TsPanel` | — | `PopupMenu="PopupMenu1"` | `0x526F08` |
| `sCalcForm/FMainPanel/FCalculatorPanel` | `TsPanel` |   | — | `0x526FC1` |
| `sCalcForm/FMainPanel/FCalculatorPanel/sSpeedButton1` | `TsSpeedButton` | &lt;- | `OnClick="sSpeedButton1Click"` | `0x52705E` |
| `sCalcForm/FMainPanel/FCalculatorPanel/sSpeedButton2` | `TsSpeedButton` | C | `OnClick="sSpeedButton2Click"` | `0x52711C` |
| `sCalcForm/FMainPanel/FCalculatorPanel/sSpeedButton3` | `TsSpeedButton` | MC | `OnClick="sSpeedButton3Click"` | `0x5271DA` |
| `sCalcForm/FMainPanel/FCalculatorPanel/sSpeedButton4` | `TsSpeedButton` | 7 | `Tag=7` · `OnClick="sSpeedButton22Click"` | `0x527298` |
| `sCalcForm/FMainPanel/FCalculatorPanel/sSpeedButton5` | `TsSpeedButton` | 8 | `Tag=8` · `OnClick="sSpeedButton22Click"` | `0x52735C` |
| `sCalcForm/FMainPanel/FCalculatorPanel/sSpeedButton6` | `TsSpeedButton` | 9 | `Tag=9` · `OnClick="sSpeedButton22Click"` | `0x527420` |
| `sCalcForm/FMainPanel/FCalculatorPanel/sSpeedButton7` | `TsSpeedButton` | / | `OnClick="sSpeedButton7Click"` | `0x5274E4` |
| `sCalcForm/FMainPanel/FCalculatorPanel/sSpeedButton8` | `TsSpeedButton` | sqrt | `OnClick="sSpeedButton8Click"` | `0x5275A2` |
| `sCalcForm/FMainPanel/FCalculatorPanel/sSpeedButton9` | `TsSpeedButton` | MR | `OnClick="sSpeedButton9Click"` | `0x527663` |
| `sCalcForm/FMainPanel/FCalculatorPanel/sSpeedButton10` | `TsSpeedButton` | 4 | `Tag=4` · `OnClick="sSpeedButton22Click"` | `0x527721` |
| `sCalcForm/FMainPanel/FCalculatorPanel/sSpeedButton11` | `TsSpeedButton` | 5 | `Tag=5` · `OnClick="sSpeedButton22Click"` | `0x5277E6` |
| `sCalcForm/FMainPanel/FCalculatorPanel/sSpeedButton12` | `TsSpeedButton` | 6 | `Tag=6` · `OnClick="sSpeedButton22Click"` | `0x5278AB` |
| `sCalcForm/FMainPanel/FCalculatorPanel/sSpeedButton13` | `TsSpeedButton` | * | `OnClick="sSpeedButton13Click"` | `0x527970` |
| `sCalcForm/FMainPanel/FCalculatorPanel/sSpeedButton14` | `TsSpeedButton` | % | `OnClick="sSpeedButton14Click"` | `0x527A30` |
| `sCalcForm/FMainPanel/FCalculatorPanel/sSpeedButton15` | `TsSpeedButton` | MS | `OnClick="sSpeedButton15Click"` | `0x527AF0` |
| `sCalcForm/FMainPanel/FCalculatorPanel/sSpeedButton16` | `TsSpeedButton` | 1 | `Tag=1` · `OnClick="sSpeedButton22Click"` | `0x527BB0` |
| `sCalcForm/FMainPanel/FCalculatorPanel/sSpeedButton17` | `TsSpeedButton` | 2 | `Tag=2` · `OnClick="sSpeedButton22Click"` | `0x527C75` |
| `sCalcForm/FMainPanel/FCalculatorPanel/sSpeedButton18` | `TsSpeedButton` | 3 | `Tag=3` · `OnClick="sSpeedButton22Click"` | `0x527D3A` |
| `sCalcForm/FMainPanel/FCalculatorPanel/sSpeedButton19` | `TsSpeedButton` | - | `OnClick="sSpeedButton19Click"` | `0x527DFF` |
| `sCalcForm/FMainPanel/FCalculatorPanel/sSpeedButton20` | `TsSpeedButton` | 1/% | `Visible=false` · `OnClick="sSpeedButton20Click"` | `0x527EBF` |
| `sCalcForm/FMainPanel/FCalculatorPanel/sSpeedButton21` | `TsSpeedButton` | MP | `OnClick="sSpeedButton21Click"` | `0x527F8A` |
| `sCalcForm/FMainPanel/FCalculatorPanel/sSpeedButton22` | `TsSpeedButton` | 0 | `OnClick="sSpeedButton22Click"` | `0x52804A` |
| `sCalcForm/FMainPanel/FCalculatorPanel/sSpeedButton23` | `TsSpeedButton` | ± | `OnClick="sSpeedButton23Click"` | `0x528109` |
| `sCalcForm/FMainPanel/FCalculatorPanel/sSpeedButton24` | `TsSpeedButton` | . | `OnClick="sSpeedButton24Click"` | `0x5281CC` |
| `sCalcForm/FMainPanel/FCalculatorPanel/sSpeedButton25` | `TsSpeedButton` | + | `OnClick="sSpeedButton25Click"` | `0x52828B` |
| `sCalcForm/FMainPanel/FCalculatorPanel/sSpeedButton26` | `TsSpeedButton` | = | `OnClick="sSpeedButton26Click"` | `0x52834B` |
| `sCalcForm/FMainPanel/FCalculatorPanel/FCalcPanel` | `TsPanel` |   | — | `0x52840B` |
| `sCalcForm/FMainPanel/FCalculatorPanel/FDisplayPanel` | `TsPanel` | 0  | `PopupMenu="PopupMenu1"` | `0x528486` |
| `sCalcForm/FMainPanel/sDragBar1` | `TsDragBar` | Calculator | — | `0x528587` |
| `sCalcForm/FMainPanel/sDragBar1/sToolButton3` | `TsSpeedButton` | _ | `OnClick="sToolButton3Click"` | `0x528622` |
| `sCalcForm/FMainPanel/sDragBar1/sToolButton1` | `TsSpeedButton` | X | `OnClick="sToolButton1Click"` | `0x5286E6` |
| `sCalcForm/PopupMenu1` | `TPopupMenu` | — | `OnPopup="PopupMenu1Popup"` | `0x5287AC` |
| `sCalcForm/PopupMenu1/N1` | `TMenuItem` | &amp;Copy | `ShortCut=16429` · `OnClick="N1Click"` | `0x5287EA` |
| `sCalcForm/PopupMenu1/N2` | `TMenuItem` | &amp;Paste | `ShortCut=8237` · `OnClick="N2Click"` | `0x528825` |
| `sCalcForm/PopupMenu1/OK1` | `TMenuItem` | OK | `ShortCut=13` · `Visible=false` · `OnClick="OK1Click"` | `0x528861` |
| `sCalcForm/PopupMenu1/Cancel1` | `TMenuItem` | Cancel | `ShortCut=27` · `Visible=false` · `OnClick="Cancel1Click"` | `0x5288A3` |

### TsColorDialogForm

资源 `10/TSCOLORDIALOGFORM/0`，VA `0x9642F4`。

| 组件路径 | 类 | 标题或提示 | 交互属性及事件 | 重建 PE 偏移 |
|---|---|---|---|---:|
| `sColorDialogForm` | `TsColorDialogForm` | Color | `Position="poScreenCenter"` · `OnCreate="FormCreate"` · `OnDestroy="FormDestroy"` · `OnMouseDown="FormMouseDown"` · `OnMouseMove="FormMouseMove"` · `OnMouseUp="FormMouseUp"` · `OnPaint="FormPaint"` · `OnShow="FormShow"` | `0x5288F8` |
| `sColorDialogForm/sLabel1` | `TsLabel` | Main palette : | — | `0x528AFF` |
| `sColorDialogForm/sLabel2` | `TsLabel` | Additional colors : | — | `0x528B47` |
| `sColorDialogForm/sLabel4` | `TsLabel` | o | — | `0x528B95` |
| `sColorDialogForm/sLabel5` | `TsLabel` | % | — | `0x528BD2` |
| `sColorDialogForm/sLabel6` | `TsLabel` | % | — | `0x528C0F` |
| `sColorDialogForm/sSpeedButton1` | `TsSpeedButton` | — | `OnClick="sSpeedButton1Click"` | `0x528C4C` |
| `sColorDialogForm/SelectedPanel` | `TShape` | — | — | `0x528FE7` |
| `sColorDialogForm/sBitBtn1` | `TsBitBtn` | OK | `Default=true` · `OnClick="sBitBtn1Click"` | `0x52904D` |
| `sColorDialogForm/sBitBtn2` | `TsBitBtn` | Cancel | `Cancel=true` · `ModalResult=2` · `OnClick="sBitBtn2Click"` | `0x5290DF` |
| `sColorDialogForm/ColorPanel` | `TsPanel` |   | `OnMouseDown="ColorPanelMouseDown"` · `OnMouseMove="ColorPanelMouseMove"` · `OnMouseUp="ColorPanelMouseUp"` · `OnPaint="ColorPanelPaint"` | `0x529182` |
| `sColorDialogForm/GradPanel` | `TsPanel` |   | `OnMouseDown="GradPanelMouseDown"` · `OnMouseMove="GradPanelMouseMove"` · `OnMouseUp="GradPanelMouseUp"` · `OnPaint="GradPanelPaint"` | `0x529295` |
| `sColorDialogForm/sREdit` | `TsCurrencyEdit` | — | `OnChange="sREditChange"` | `0x5293A2` |
| `sColorDialogForm/sGEdit` | `TsCurrencyEdit` | — | `OnChange="sREditChange"` | `0x529584` |
| `sColorDialogForm/sBEdit` | `TsCurrencyEdit` | — | `OnChange="sREditChange"` | `0x529768` |
| `sColorDialogForm/sBitBtn3` | `TsBitBtn` | Add to custom colors set | `OnClick="sBitBtn3Click"` | `0x52994B` |
| `sColorDialogForm/sBitBtn4` | `TsBitBtn` | Define colors | `Enabled=false` · `OnClick="sBitBtn4Click"` | `0x5299EC` |
| `sColorDialogForm/sHEdit` | `TsCurrencyEdit` | — | `OnChange="sHEditChange"` | `0x529A8A` |
| `sColorDialogForm/sSEdit` | `TsCurrencyEdit` | — | `OnChange="sHEditChange"` | `0x529C6A` |
| `sColorDialogForm/sVEdit` | `TsCurrencyEdit` | — | `OnChange="sHEditChange"` | `0x529E4A` |
| `sColorDialogForm/MainPal` | `TsColorsPanel` |   | `OnDblClick="MainPalDblClick"` · `OnChange="MainPalChange"` | `0x52A02A` |
| `sColorDialogForm/AddPal` | `TsColorsPanel` |   | `OnDblClick="AddPalDblClick"` · `OnChange="MainPalChange"` | `0x52A28E` |
| `sColorDialogForm/sEditDecimal` | `TsCurrencyEdit` | — | `OnChange="sEditDecimalChange"` | `0x52A3E5` |
| `sColorDialogForm/sEditHex` | `TsMaskEdit` | — | `EditMask="AAAAAA;1; "` · `MaxLength=6` · `Text="      "` · `OnChange="sEditHexChange"` · `OnKeyPress="sEditHexKeyPress"` | `0x52A5D8` |
| `sColorDialogForm/sBitBtn5` | `TsBitBtn` | Help | `OnClick="sBitBtn5Click"` | `0x52A7B4` |
| `sColorDialogForm/sSkinProvider1` | `TsSkinProvider` | — | — | `0x52A840` |

### TsPopupCalendar

资源 `10/TSPOPUPCALENDAR/0`，VA `0x9662D0`。

| 组件路径 | 类 | 标题或提示 | 交互属性及事件 | 重建 PE 偏移 |
|---|---|---|---|---:|
| `sPopupCalendar` | `TsPopupCalendar` | Mgn | `Tag=-98` · `KeyPreview=true` · `OnClose="FormClose"` · `OnDeactivate="FormDeactivate"` · `OnShow="FormShow"` | `0x52A8D4` |
| `sPopupCalendar/sMonthCalendar1` | `TsMonthCalendar` |   | — | `0x52AA40` |
| `sPopupCalendar/PopupMenu1` | `TPopupMenu` | — | — | `0x52AADF` |
| `sPopupCalendar/PopupMenu1/N1` | `TMenuItem` | &amp;Copy | `ShortCut=16429` | `0x52AB04` |
| `sPopupCalendar/PopupMenu1/N2` | `TMenuItem` | &amp;Paste | `ShortCut=8237` | `0x52AB2E` |
| `sPopupCalendar/PopupMenu1/OK1` | `TMenuItem` | OK | `ShortCut=13` · `Visible=false` | `0x52AB59` |
| `sPopupCalendar/PopupMenu1/Cancel1` | `TMenuItem` | Cancel | `ShortCut=27` · `Visible=false` | `0x52AB89` |

### TTipsForm

资源 `10/TTIPSFORM/0`，VA `0x9665C4`。

| 组件路径 | 类 | 标题或提示 | 交互属性及事件 | 重建 PE 偏移 |
|---|---|---|---|---:|
| `TipsForm` | `TTipsForm` | — | `Position="poScreenCenter"` · `OnCloseQuery="FormCloseQuery"` · `OnCreate="FormCreate"` · `OnShow="FormShow"` | `0x52ABC8` |
| `TipsForm/TipsWB` | `TWebBrowser` | — | `OnBeforeNavigate2="TipsWBBeforeNavigate2"` · `OnNewWindow2="TipsWBNewWindow2"` · `OnDocumentComplete="TipsWBDocumentComplete"` | `0x52AD50` |
| `TipsForm/ApplicationEvents` | `TApplicationEvents` | — | `OnMessage="ApplicationEventsMessage"` | `0x52AEC0` |
| `TipsForm/Timer_login` | `TTimer` | — | `Enabled=false` · `Interval=500` · `OnTimer="Timer_loginTimer"` | `0x52AF18` |

### TWebForm

资源 `10/TWEBFORM/0`，VA `0x96696C`。

| 组件路径 | 类 | 标题或提示 | 交互属性及事件 | 重建 PE 偏移 |
|---|---|---|---|---:|
| `WebForm` | `TWebForm` | 网页版 | `Position="poScreenCenter"` · `OnCloseQuery="FormCloseQuery"` | `0x52AF70` |
| `WebForm/OpenBtn` | `TButton` | 确定 | `Default=true` · `OnClick="OpenBtnClick"` | `0x52B0EE` |
| `WebForm/CloseBtn` | `TButton` | 取消 | `Cancel=true` · `OnClick="CloseBtnClick"` | `0x52B159` |
| `WebForm/VCodePanel` | `TsPanel` | — | — | `0x52B1C6` |
| `WebForm/VCodePanel/VCodeL` | `TsLabel` | 验证码： | — | `0x52B232` |
| `WebForm/VCodePanel/NOV` | `TsLabel` | 验证码读取中 | — | `0x52B276` |
| `WebForm/VCodePanel/ChangeV` | `TsLabel` | 重试 | `Enabled=false` · `OnClick="ChangeVClick"` | `0x52B2BB` |
| `WebForm/VCodePanel/VCodeImg` | `TImage` | — | `Enabled=false` | `0x52B3AE` |
| `WebForm/VCodePanel/VCodeEdt` | `TsEdit` | — | `Enabled=false` | `0x52B424` |

