# QQHelper 1.5.4.603 牧场交接给 agy

交接日期为 2026-12-11。接手范围是 **QQHelper 1.5.4.603 全部牧场功能**。继续用 REA 核实桌面原版，将功能、网页附加行为及差异落到台账，补齐本地 Web 项目并完成验收。原牧场对话中的持续目标已暂停。当前工作区是 `C:\workspace\qqhelper`，分支为 `main`，交接时的 Git HEAD 为 `6bcab6f`。交付内容在当前工作树，包含未提交修改和未跟踪的牧场模块、测试、台账和证据。若从另一份检出接手，需要一并携带这些文件。另一对话在同一目录负责农场，保留其改动，共享文件只编辑牧场段落。

**验证顺序**沿用用户要求。全部代码重构完成后，再统一运行测试和编译。下文的“已落地”表示当前工作树已有实现，历史结果与当前版本的验证状态见文末。

## 接手入口

| 入口 | 用途 |
| --- | --- |
| [牧场总台账](QQHelper_1547_Ranch_Parity.md) | 功能清单、原版地址、网页附加行为、已落地差异修正、回归入口及现场验收要求。最新精灵续轮在「网页附加行为及旧编号」下的「经典玩耍和比赛」。 |
| [农牧功能总表](QQHelper_1547_Function_Parity.md)、[牧场设置审计](QQHelper_1547_Option_Audit.md#tmcoptionform)、[牧场动作审计](QQHelper_1547_Action_Audit.md#mc) | 本版已登记 108 个牧场设置控件和 95 个牧场动作编号。动作 59、61 在该版本会提前返回。12、13、14、41、58、88、89、90 的旧端点仍缺可靠证据。 |
| [后端 CGI](../web/backend/src/qq/cgi.ts)、[账号调度](../web/backend/src/workers/scheduler.ts)、[牧场工作器](../web/backend/src/workers/ranchEngine.ts) | 正常入口、账号授权隔离、请求重试、Worker 循环及各模块调度。单次业务确认按具体动作的整数、文本或布尔字段判断。 |
| [REA 证据](evidence/)、[原版反编译](../_decomp/functions/)、[原版回放脚本](../tools/) | 原件 `QQHelper_1547.exe` 的文件版本为 1.5.4.603。文档中地址对应 `QQHelper_unpacked.exe`，其 SHA-256 为 `6d528355e775659a3398dbc5deb34e9c9cee9cf42c3bab523ccc0c58d169833f`。比对 `_unpacked2/code.bin` 时用代码基址 `0x401000`。 |

## 已落地的牧场改动

| 功能 | 交接状态与实现入口 |
| --- | --- |
| 自家动物、喂罐及今日统计 | 普通到期检查、补草清理、赶产、成熟动物与副产品批量收获、仓库补价、补栏后的首页与背包回读。智能喂罐头有独立巡检，关闭普通赶产时仍可喂食。背包回执与当时目录绑定，巡视、窗口和训练使用对应库存。今日统计支持原版当日数据导入、精确 64 位累加及同事务并发写回。[智能喂罐](../web/backend/src/workers/modules/ranchCanClock.ts) · [收获](../web/backend/src/workers/modules/ranchProducts.ts) · [统计](../web/backend/src/workers/modules/ranchDaily.ts) |
| 好友、回访与旧库 | 好友 Enter、翻阅、小手、定时白名单、到期回访、清理、抚摸、补草、偷取及授权切换已接入。旧 Animals CLI 可导入 Jet 日期、长 UID 和动物行并去重；已用临时 Jet MDB 验证路径。`TMCUser +0xa0` 的非零写入与真实历史库另列待办。[好友实现](../web/backend/src/workers/modules/ranchFriends.ts) · [回放](../tools/qqhelper-ranch-friend-enter-activity-replay.py) · [旧库用例](../web/backend/test/desktop-animals-import.test.mjs) |
| 窝棚、科研、训练、图鉴与商店 | 普通及金钻窝棚容量、报价与升级、科研目标与定时收取、购崽资金恢复、训练队列及智能喂罐交错均有实现。普通图鉴用各次历史回执自己的星形记录统计系列，同一回执只更新一次公共历史；金钻图鉴用独立的累计星数。商店、三星幼崽名单、选种及每小时收益的目录规则已对照。[图鉴](../web/backend/src/workers/modules/ranchAtlas.ts) · [训练](../web/backend/src/workers/modules/ranchTraining.ts) · [商店](../web/backend/src/workers/modules/ranchShop.ts) |
| 仓库、背包与出售 | 副产品与幼崽的出售名单、保留量、逐项和全部出售、窗口选中总价、出售锁及放养锁已接入。已处理同号行、空槽、缺目录、第四次可读回包及换授权期间的缓存。实际扣量、实收金币和金钻仍属服务端验收。[仓库](../web/backend/src/workers/modules/ranchStorage.ts) · [幼崽背包](../web/backend/src/workers/modules/ranchCubBag.ts) |
| 饲养大厅、栖息大树 | 高级动物槽位、喂食和币种后备、加速、出售、好友抚摸；飞鸟登记、时钟、派遣、回收、求助、出售果实、购碎片与升级。原版倒计时、同号槽位以及失败后回读的具体证据在台账对应章节。[饲养大厅](../web/backend/src/workers/modules/ranchHighHall.ts) · [栖息大树](../web/backend/src/workers/modules/ranchBirdTree.ts) |
| 日常、活动和旧设置 | 新旧及每月签到、手机版礼、QQ 闹钟、黄钻与 VIP、敲罐、牧场福袋、寻宝、新手任务和凌晨分时已经处理。新版网页扩展的开关与经典牧场入口分别维护，保留已保存的扩展配置。旧设置文件可导入原版布尔值、阈值、名单、工作休息及定时选项。[牧场签到](../web/backend/src/workers/modules/desktopSignin.ts) · [手机版奖励](../web/backend/src/workers/modules/desktopLoginRewards.ts) · [福袋](../web/backend/src/workers/modules/desktopLuckyBags.ts) · [设置迁移](../web/backend/src/desktopPlantingImport.ts) |
| 经典精灵花园及最近一批 | 已接入先排行后首页、当前名次、昨日名次及奖励记录、两步开通、免费精灵、玩具购买和背包、手动药水、星奖及自动玩耍比赛。`-103` 回读后从下一栏继续，`-102` 回读场次并续场，`-10000` 只设置下一轮五分钟限额。玩耍成功立即扣除本地玩具缓存，轮末首页拒绝时沿用减量。网页另在重复读回同一个落后计数时结束该类比赛，避免循环提交同一队伍。[REA 续轮证据](evidence/QQHelper_1547_Ranch_Sprite_Continuation.json) · [花园实现](../web/backend/src/workers/modules/ranchSpriteGarden.ts) · [待运行用例](../web/backend/test/ranch-sprite-garden.test.mjs#L154) |

## 剩余任务与验收条件

| 优先级 | 剩余事项 | 怎样确认完成 |
| --- | --- | --- |
| 1 | **追踪 `TMCUser +0xa0` 的非零写入。** 已确认构造置零，活动判断从 `0x69f108` 读取该日期，前后绝对整日差小于 31 天时可判活跃。已回放的名册、好友 Enter、窗口消息及 Animals 写缓存链都没有观察到非零赋值。 | 在原版有效会话中确定首个非零写入、赋值数据来源及哪些调度会用到它。保存相关指令或现场记录，再据此决定网页输入与应用时机。`+0x98` 是上次读取日期，保留两个字段各自的语义。[好友活动时点](QQHelper_1547_Function_Parity.md#desktop-ranch-activity-time) |
| 1 | **核对图鉴和目录跨账号生命周期。** 同进程退登及随后登录入口的离线回放支持复用目录。网页现按授权隔离。完整切号、窗体消息及真实历史的交错仍未测定。 | 对同账号重新登录、同进程切另一个账号、退出进程并重开分别保留目录装载、首份历史、星形、累计星数、系列计数和已领取位。按证据落地对应生命周期。[目录生命周期](QQHelper_1547_Ranch_Parity.md#图鉴目录生命周期的核对边界) |
| 1 | **核对图鉴领奖和分享的发送规则。** `MCGetBooksGift` 和 `MCBooksShare` 原版都进入 `0x69a0c4`，网页当前两个入口还在调用 `callMCOnce`。这是可在本地优先处理的差异。 | 用 REA 核对末次回包和调用方后续行为，确认领取标志、经验、金币何时更新，补上重试与重复确认用例。图鉴跨账号现场核验可以独立推进。[原版系列领奖](../_decomp/functions/0x6ac644.c#L114) · [原版分享](../_decomp/functions/0x6adda0.c#L48) |
| 1 | **核对已知 Web 差异的最终处置。** 重复读回落后比赛计数会终止该组。普通棚超容时，静态核对已确认原版指定采购分支可传出 `2147483647`，网页归零并重读。 | 用台账和原版现场记录决定每处差异是否继续改动。普通棚超容需补服务器如何拒绝、截断或扣减的记录。[普通窝棚与补栏](QQHelper_1547_Ranch_Parity.md#普通窝棚的容量上限) · [精灵续轮](QQHelper_1547_Ranch_Parity.md#L55) |
| 2 | **取得用户历史 Animals MDB 及配套好友 Enter。** 当前证据来自合成行、原版空模板或临时 Jet MDB。 | 使用可脱敏的历史库样本行，以及同一好友紧接着一次 Enter 的时间与动物字段，核对导入后的 SQLite 记录、首行读取门槛、下一次回访时点和重复导入结果。[Animals 核对边界](QQHelper_1547_Ranch_Parity.md#旧-animals-的首行门槛与未来读取时间) |
| 2 | **实号扣减、到账和任务时序。** 高优先级场景为喂罐、幼崽采购或出售、超时重试、收获补价、飞鸟费用、饲养大厅购料以及签到、精灵与新手奖励。补取跨设备库存、凌晨任务实际交错、换日归档及保存设置后的校时记录。 | 每笔保存可关联的操作前后首页、背包或仓库、服务器时间、目标、请求顺序、业务码和余额或库存差。仅有客户端日志或模拟 `ecode` 的场景继续保留待验。使用合法授权的测试账号，记录中去除凭据。[现场验收矩阵](QQHelper_1547_Ranch_Parity.md#待验收的现场行为) |
| 2 | **确认桌面宿主是否纳入交付。** `CloseIsMin`、定时结束和动作索引可迁移。原版关闭时最小化依赖 Windows 托盘，退出程序和关机也依赖宿主；网页目前执行账号级停止。此前提出过宿主范围问题，交接时仍缺项目自有宿主及范围确认。 | 若范围含桌面宿主，补齐 Windows 窗口、托盘和相应定时动作后验收。若交付限制为 Web，将宿主差异记录为明确的交付边界。设置保存和原版分派指令回放分别是两项已有证据。[控件审计](QQHelper_1547_Option_Audit.md#tmcoptionform) · [原版托盘分派回放](../tools/qqhelper-tray-close-replay.py) |
| 3 | **统一回归、编译并更新验收记录。** 代码重构收齐后，执行下面的离线验证。 | 将当前工作树的实际命令、通过、失败及跳过统计写回台账。对未拿到证据的现场事项保留待验状态。 |

低频输入的未验项也保留在总台账。原版整数解析回放中，116 组输入有 107 组成功对照，另有 9 组含符号超过 31 字符的输入尚待定界。旧端点缺证据的编号继续以动作审计为准。[牧场整数读取](QQHelper_1547_Ranch_Parity.md#牧场原始回包的整数读取) · [动作审计](QQHelper_1547_Action_Audit.md#mc)

## 验证状态与可复跑入口

- **历史基线**为后端 598 项、原版牧场指令回放 19 份、离线 Chrome 脚本 9 份，均为后续重构前的合跑结果。当前工作树已做源码和空白检查，以及本轮 REA 关键指令与解包代码段比对。后续新增的后端、浏览器回归与当前前后端编译均待统一执行。[基线与当前待验](QQHelper_1547_Ranch_Parity.md#待验收的现场行为)
- **后端离线回归**使用项目的 Node 24 和已安装的 `tsx`。在 `web/backend` 枚举 `test/ranch-*.test.mjs` 的实际路径，连同 `desktop-animals-import`、`desktop-planting-import`、`desktop-option-defaults`、`desktop-signin`、`desktop-login-rewards`、`desktop-lucky-bags`、`cgi-frequency` 和 `scheduler-domain-rest` 对应的 `test/*.test.mjs` 传给 `node --import tsx --test`。Jet MDB 分支需要 Windows 对应位数的 Jet 环境。包含共享 CGI 和调度改动时，一并关注相关共享入口的副作用。
- **原版回放和审计**从仓库根目录运行 `tools/qqhelper-ranch-*.py` 实际存在的脚本，例如 `python tools/qqhelper-ranch-can-clock-replay.py`。按牧场台账的复查命令执行 `node web/backend/scripts/audit-native-options.mjs --ranch --check` 和 `node web/backend/scripts/audit-native-actions.mjs --ranch --check`。生成文件需要修订时，核对 diff 只含牧场段落。[复查命令](QQHelper_1547_Ranch_Parity.md#复查命令)
- **前端离线与编译**在 `web/frontend` 逐个运行 `node test/<牧场用例>.mjs`。这些脚本使用本地 Chromium 和 Playwright，按环境设置 `CHROMIUM_PATH` 与 `PLAYWRIGHT_MODULE`。在 `web/backend` 和 `web/frontend` 各执行一次 `npm run build`。核对动物表、幼崽背包、仓库、好友、商店、大厅及飞鸟表和授权隔离。新加的精灵榜位目前有后端替身用例，前端回显另行补验。[浏览器脚本示例](../web/frontend/test/ranch-animal-table.mjs) · [Web 环境](../web/README.md)

## 可直接转给 agy 的接手说明

> 在 `C:\workspace\qqhelper` 当前工作树接手 QQHelper 1.5.4.603 的全部牧场对齐。先读 `docs/QQHelper_1547_Ranch_Handoff.md` 和 `docs/QQHelper_1547_Ranch_Parity.md`，从交接表的未完项继续。保留已落地和并行的农场改动，共享文件只改牧场部分。近期精灵续轮已落代码和回归用例，当前版本尚未整组验证。全部代码重构完成后再统一运行测试和编译，并将真实账号、历史数据库和 Windows 宿主的验收结果如实写回台账。
