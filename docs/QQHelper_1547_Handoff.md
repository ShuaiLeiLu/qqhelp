# QQHelper 1547 网页端交接给 agy

交接范围为农场和农牧共用功能。目标是以 QQHelper 1.5.4.603 原版为依据，保留完整的中文功能清单，逐项核对网页实现，多出的本地业务行为按证据修正，缺失的网页功能按原版补齐。用户确认只做网页端。Windows 系统托盘、系统级老板键及退出原进程等行为在功能清单中作为 Windows 行为记录。牧场专属工作另见 [牧场对照和待验收](QQHelper_1547_Ranch_Parity.md#待验收的现场行为)。

交接时源目标已暂停。工作区为 `C:\workspace\qqhelper`，分支 `main`，基准提交 `6bcab6f`。源码、测试和对照文档含未提交、未跟踪的文件，接手时以当前工作树为准，并保留其他聊天的改动。如果使用另一份检出，先核对并同步本次相关的已修改与未跟踪文件。原版证据目录 `_decomp/functions/` 属于 Git 忽略项，需要从现有工作区另外取得。解包段 `_unpacked2/code.bin` 由 Git 跟踪。

**统计口径**。农场和共用功能仍有 **32 组待验收**，含已实现、待统一回归或待服务端回读的功能。原版农场动作另有 **9 个端点待确认**，与前者重叠。功能组、端点和历史测试数各有独立口径。

## 已落地的工作

原版功能总表、窗体与控件清单、动作表和设置映射已落在仓库。查功能从总表进入，查原版编号或设置键使用专项表。农场专项包含每次改动的原版地址、请求顺序和回归证据。历史通过记录对应当时工作树，最近的重构批次只做了静态检查。

- [原版功能总表](QQHelper_1547_Function_Parity.md) · [总表剩余差异](QQHelper_1547_Function_Parity.md#已核实的剩余差异)
- [农场专项及 32 组明细](QQHelper_1547_Farm_Parity.md#32-组待核验明细)
- [动作编号](QQHelper_1547_Action_Audit.md#nc) · [设置映射](QQHelper_1547_Option_Audit.md#tncoptionform) · [窗体和菜单入口](QQHelper_1547_UI_Inventory.md)
- [REA 总账](REA_1to1_Master_Ledger.md) · [鲨鱼插件对照](SHARK_25_REA_FUSION_LEDGER.md)

| 近期已经改到代码的部分 | 接手定位 |
|---|---|
| 种子精华 | 手动合成与付费刷新成功后，依原版先记日志，再回读并补投、出售。整页刷新共用同账号队列，经验非零且允许工作时才写入。到期收取仍由计时器负责。重复报价按所选价格复核。付费刷新保留现有点券直到农场钱包回读。旧档两种锁按完整有符号整数读取，接受十六进制和十进制文本。 [原版与实现对照](QQHelper_1547_Farm_Parity.md#施肥鱼食与原版设置导入) · [执行器](../web/backend/src/workers/modules/seedEssence.ts) · [旧档导入](../web/backend/src/desktopPlantingImport.ts) |
| 登录、跨日和好友祝福 | 登录及跨日读取当前账号已载入名册并按配置顺序处理祝福，移除了额外查名册和自家许愿树。补齐祝福成功日志及状态 4 后的好友领取。跨日延迟路径补入家族任务、营养液和分批赠送加工次数。 [农场专项](QQHelper_1547_Farm_Parity.md) · [工作器](../web/backend/src/workers/scheduler.ts) · [祝福模块](../web/backend/src/workers/modules/friendWishes.ts) |
| 加工、运输和小摊 | 已重构加工首页、升级、秘方购买、生产、收获、冷却剂和次数赠送。运输按槽位区分同档订单，核对仓库、奖励、刷新卡与失败回读。小摊采购、收款与库存快照已补齐相应分支。 [加工坊](../web/backend/src/workers/modules/workshop.ts) · [运输](../web/backend/src/workers/modules/transportOrders.ts) · [农场专项](QQHelper_1547_Farm_Parity.md#32-组待核验明细) |
| 土地、时光和庭院 | 已重构土地升级、一批播种备料及旧档迁移边界。桌面庭院赠礼和兑换按原版文本零确认，兑换应用回包中实际库存。供奉明确拒绝后重选，探宝领取和抽取按插件成功判断。 [庭院](../web/backend/src/workers/modules/timeYard.ts) · [农场专项](QQHelper_1547_Farm_Parity.md#32-组待核验明细) |
| 深海、蜂巢、鱼塘和商店 | 已调整深海回包整数位宽及单艇、单槽重试，蜂巢明确拒绝后的回读续派及售蜜余额同步，鱼种目录显示、解锁原文判断及相关购买、放养分支。 [深海](../web/backend/src/workers/modules/deepSea.ts) · [蜂巢](../web/backend/src/workers/modules/hive.ts) · [商店](../web/backend/src/workers/modules/farmShop.ts) |

最后一批改动从 `refreshFarmData()` 追到 `refreshDesktopSeedEssence()`。原版 `0x6fd4d7` 投递 `0x72c010`，其中 `0x72c069` 调用 `0x715b10`，随后按设置先补投再出售。网页同账号串行，并核对当前授权、工作状态和经验。整页刷新不调用收取。先看 [农场调度](../web/backend/src/workers/scheduler.ts)、[精华回归](../web/backend/test/seed-essence.test.mjs)和[锁名单导入回归](../web/backend/test/seed-bag-locks.test.mjs)。

## 32 组待验收

| 范围 | 待核验的组 | 优先收集的证据 |
|---|---|---|
| 菜地、时光与庭院 · 7 组 | 普通地扩建及地色升级、时光庭院、时光 NPC 答案、时光地扩建升级、时光选种和迁移、VIP 自动管理、普通地施肥 | 补完蓝晶和黑晶顺序、剩余选种排序与 NPC 选站证据。比对报价、银子与能量、扣肥、回读地块和庭院奖励。 |
| 调度、安全与登录 · 4 组 | 农牧刷经验、休息与小手、安全档及全局开关、登录节拍及授权恢复 | 核对暂停和限额边界、线程交错、授权恢复和未确认写入。登录核对限定在网页交付范围内，桌面 QQ 账号发现等作为原版依赖记录。 |
| 好友与许愿树 · 4 组 | 许愿树随机编号及回包、不活跃好友、好友巡检时序、好友节气与上贡 | 查原版随机编号用途、真实历史缓存和访问顺序，核对扣星、成长和上贡奖品。 |
| 商店、加工、仓库与小摊 · 8 组 | 商店库存、加工坊、成品库存、运输、自动售出、种子精华、小摊买入、小摊出售 | 核对订单重连和奖励、解锁报价、成品部分成交、跨设备库存、种子精华付费刷新和合成到账。补真实种植锁及卖出锁旧档。 |
| 深海、蜂巢与鱼塘 · 3 组 | 深海异常、蜂巢进化、鱼塘状态 | 对照单艇、单槽异常后的状态、蜂蜜与钱包、进化资源、鱼苗目录锁置位、扣费和放养入库。 |
| 任务、图鉴与口令 · 3 组 | 批量任务、图鉴活动包、每周口令 | 确认动作 51 的自然触发和映射，核对活动 1006 的首次与重复资格、每周口令选站和入账。 |
| 守卫、魔法池与竞技场 · 3 组 | 守卫洗练、魔法池及扩展奖励、魔法竞技场 | 对照洗练扣果和增量、魔法池原版缓存和奖励、竞技场扣次、战果及兑换库存。 |

[逐项验收条件与已有证据](QQHelper_1547_Farm_Parity.md#32-组待核验明细)。时光地扩地升级、加工成品库存、农场图鉴活动包、魔法竞技场均已有离线实现和历史测试记录。它们仍需要对应的服务端回读才能验收。

### 9 个端点待确认

| 原版编号 | 动作 | 已有证据及下一步 |
|---|---|---|
| 23 | `GetDQSeed` | 常规种子背包使用动作 22。追动作 23 本身的运行时映射。 |
| 51 | `NCTaskCommit` | 原版表单已确认 `params` 是 1 至 20 的逗号串。普通任务推进用 35。寻找触发 51 的分派或对应启动映射。 |
| 105 | `NCQTUnlockArea` | 已知潜艇解锁链发 106，查 105 的实际调用方和地址。 |
| 211 | `NCGetGift` | 已查到表单可写单个 `id`，仍缺独立请求证据。 |
| 212 | `NCBooksGift` | 已确认的系列图鉴领奖走 `NCGetBooksGift`，仍缺 212 本身的地址。 |
| 246 | `GetFishList` | 自家及好友鱼池首页使用 249，仍缺 246 的实际调用。 |
| 263–265 | `NCGetBound`、`NCSendBound`、`NCOpenBound` | 已核对红包表单，原先配的三个地址属于节气订单。寻找红包的运行映射和自然触发。 |

枚举、直接调用、表单分派及本地候选配置记录已查过。优先找 QQHelper 1547 同版本启动映射 `p` 或自然触发的脱敏记录。端点在 `actionRegistry.ts` 继续使用未确认状态，等待相应证据。另有动作 45 的好友送礼已核实停用，好友巡检保持停用状态。 [九项取证记录](QQHelper_1547_Farm_Parity.md#9-个未确认端点分别影响什么) · [动作注册表](../web/backend/src/qq/actionRegistry.ts)

## 接手顺序

1. **核对工作树。** 在仓库根查看 `git status --short`。对照本文件与农场专项，确认精华、旧档导入、调度、回归和专项文档都在。原版静态证据位于 `_decomp/functions/`。缺函数文件时，从 `_unpacked2/code.bin` 的基址 `0x401000` 按地址取指令。
2. **先完成代码重构。** 用户要求所有代码重构结束后统一测试和编译。优先处理已有明确原版依据的行为差异。每项落下原版地址、入口、请求顺序、本地实现和验收状态。等待线上样本的项目可以继续保留证据空缺。
3. **统一跑回归和构建。** 首先检查种子精华手动菜单、整页刷新、到期计时和旧档锁，再跑受影响的农场、共用及全量后端用例、前端构建和相关浏览器回放。记录本次工作树上的通过、失败、跳过及样本要求。最近这几批没有执行测试或编译。
4. **做服务端对照并更新清单。** 对同一次操作记录脱敏请求、回包和前后快照，核对库存、余额、次数、状态位和奖励。超时等未决结果先回读。有权使用测试账号时再安排实号动作。得到证据后更新功能总表和农场专项；保留仍缺样本或运行映射的条目。

以下命令留到整体重构完成后，在 Windows PowerShell 从仓库根运行。项目使用 Node 24，测试通过 `tsx` 载入 TypeScript。浏览器回放入口包括 [账号切换](../web/frontend/test/farm-account-selection.mjs)、[商店数量](../web/frontend/test/farm-shop-quantity.mjs) 和 [农场休息设置](../web/backend/scripts/farm-rest-settings.browser.mjs)。

```powershell
Push-Location web/backend
try {
  node --import tsx --test test/seed-essence.test.mjs test/seed-bag-locks.test.mjs test/desktop-planting-import.test.mjs
  $backendTests = (Get-ChildItem -LiteralPath test -Filter '*.test.mjs' -File).FullName
  node --import tsx --test @backendTests
  npm run build
} finally {
  Pop-Location
}
npm --prefix web/frontend run build
```
