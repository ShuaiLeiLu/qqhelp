# Shark 十五款插件交接给 agy

交接日期为 2026-12-11（北京时间）。原目标已暂停。交接范围是 [REA 清单](../_shark/rea-inventory.json) 中的十五份 SPZ。继续按原包核对功能、配置和执行结果，补齐有证据的差异。当前工作树已有十五包的本地执行入口、功能清单和离线证据，完整 1:1 验收仍未关闭。

## 从当前工作树接手

- 工作区为 `C:\workspace\qqhelper`。交接前分支为 `main`，HEAD 为 `6bcab6f`，相对本机记录的 `origin/main` 领先 39、落后 14。交接前 `git status --porcelain=v1` 有 65 条已跟踪变更和 249 条未跟踪记录，其中目录可能折叠为一条。主审计、逐包文档和部分代码、用例仍在工作树，接手时应打开这个目录并先检查 `git status --short --branch`。仅检出 HEAD 或只带 Git diff 会漏掉未跟踪文件。
- 主入口是 [十五包功能审计](SHARK_15_FUNCTION_AUDIT.md)，可按编号查配置键、原函数和本地执行器。[原包函数索引](SHARK_15_EXECUTION_FUNCTIONS.md)覆盖 313 份 JSC。[双版活动默认值](SHARK_ACTIVITY_ENTRY_DEFAULTS.md)和[活动分派顺序](SHARK_ACTIVITY_FUNCTIONS.md)列出两版各 110 个函数。番茄自动注册 110 个，戒版自动注册 108 个，与各自原包注册表一致。
- [跨包重叠与离线账本](SHARK_15_FEATURE_OVERLAP.md)记录去重后的 112 种活动，其中 108 种共有，双方各有 2 种独有。继续按玩家动作去重统计。回放保留各包自己的开关、默认值、时段、重试和独立动作，逐笔核对请求、确认结果、到账与资源消耗。静态请求匹配只用于找入口。

## 已完成并有证据的工作

| 编号 | 目前可沿用的实现和回放 | 仍需留意 |
|---|---|---|
| [01 农·功能](shark-plugins/01.md) | 13 个子模块已接入。近轮对齐手动清零间隔、包裹与商店开关及业务拒绝分支。后端 75 项和 Chromium 2 项通过。 | 全量中的蜂巢和小摊失败涉及桌面与插件的共用路径，接手应先核对。原包部分初始状态来自快照。 |
| [02 农·时光](shark-plugins/02.md) | 时光地种植、收获、施肥、控分、活动和庭院已接入。近轮修正访客任务房号、赠礼品质、房间原值、好感重读和奇珍用量。庭院首轮五个失败用例已修正复跑通过。 | 授权、写入未知和宿主外层重载还有证据边界。时光地与 06 共用队列，有并发用肥账本。 |
| [03 农·活动](shark-plugins/03.md) | 110 个活动按原包注册，已核对场次、重试、免费档、兑换和部分移动 Form。周年礼、黄金矿脉周分享日志已对齐。 | 和 11 一起追踪缺字段账号反序列化、活动写入回执与实际到账。 |
| [04 仓库锁](shark-plugins/04.md) | 九项规则由专属执行器处理，验收覆盖 27 个选值、果实和成鱼确认码以及 04/05 同账号锁态。原包读取两份库存后取规则，本地已对齐。 | 原宿主传递新规则到在途实例的确切时间尚缺轨迹。 |
| [05 农场助手](shark-plugins/05.md) | 普通地、好友、节气、小仙和花园已接入。好友编号、花园数字零回执及库存回读已核对。后端 109 项和 Chromium 1 项通过。 | 保留与 04 果实锁、06 播种及 02 节气的同账号账本。 |
| [06 土地种植](shark-plugins/06.md) | 普通地和时光地手动入口、方案购种、施肥、延迟收获均已接入。独立后端 115 项、02/06 并发 26 项及面板回放通过。 | 原桌面管理器跨日卸载前是否强制导出、重载选用哪份快照尚未证实。 |
| [07 守卫装备](shark-plugins/07.md) | 同步、穿戴、单件和批量卸下已接入。重复装备按回读首条决定，未穿戴报告保留原编号。后端 51 项及面板通过。 | 与 08 来回换装时继续检查装备归属、孔位和快照。 |
| [08 宝石合成](shark-plugins/08.md) | 同步、单次与批量合成、逐孔镶卸已接入。回包改写相邻孔有资源对照。后端 41 项及固定五秒面板回放通过。 | 继续保留包裹局部回包和未知写入后的库存判定。 |
| [09 家族科技](shark-plugins/09.md) | 查询、保留点数、手动覆盖、自动升级及回读已接入。手动计划在途与次轮规则变更已对跑，后端 52 项通过。 | 原宿主即时重算时间校准、少数账号目录键映射和系统休眠后唤醒仍待核实。 |
| [10 梦幻竞技场](shark-plugins/10.md) | 六项常规调度、阵容和矿山 CSV 已接入。旧文本排除名单、名次类型和普通挑战请求已有回放。 | 特殊次数保留离线展示和计数。CSV 转义、公式前缀处理及写入中止见分项。 |
| [11 活动·戒](shark-plugins/11.md) | 108 个自动入口按原包注册。碎片兑换、独有活动、20 点场次和五分钟外层重试均有离线证据。 | 两个包内函数未自动注册与原包一致。缺字段账号、价格确认和写入结果不明仍有本地边界。 |
| [12 潜艇自动化](shark-plugins/12.md) | 订单、燃油、返航与派遣、艇和技能配置已接入。新增订单空项后的 30 秒重查，三轮账本核对两艇与最终库存。 | 船态和油量同时滞后时仍可能重复提交。已有拒绝和最终扣油的离线账本，真实返回时序仍待核实。 |
| [13 灵宝](shark-plugins/13.md) | 双池领取、抽取、整理、手动穿脱已接入。累抽门槛保留原始类型，Chromium 已对跑 75 秒和结果恢复。 | 重载时重新取已保存规则，继续看原宿主在途轨迹。 |
| [14 牧·功能](shark-plugins/14.md) | 养殖、大厅、大树、表演和好友产物五路已接入。修正 VIP 原数组位置和旧格式开关分派。 | 原宿主在途重载与缓存交接仍缺真实轨迹，详见 P27 和 P31。 |
| [15 牧场家族](shark-plugins/15.md) | 44 个控件、签到、任务、商店与精灵活动已接入。普通签到旧文本 ID、券数判断与跨日余额已有账本，面板回放通过。 | 支付确认和余额无变化时的停止条件见分项。后续着重核对共享场次下的实际到账。 |

## 接手后依次处理

1. **复现工作区全量回归的剩余失败。** 上轮整套运行在四个文件持续挂起后停止。先按文件带超时重跑，核对每个失败是夹具缺字段、断言落后于原版证据，还是生产逻辑退化。全量尚没有一份当前工作树的合格结果。

   | 上次复跑 | 结果 | 入口 |
   |---|---|---|
   | 旧配置导入和农场收款 | 76 项，64 通过、12 失败。涉及导入默认值、重复名单和节气／运输／小摊收款字段。 | [导入](../web/backend/test/desktop-planting-import.test.mjs) · [收款](../web/backend/test/farm-daily.test.mjs) |
   | 好友、蜂巢和小摊 | 136 项，94 通过、38 失败、4 取消。已观察到好友预期请求未发、小摊夹具缺 `ctx.currentOwnStall`、蜂巢主页顺序差异，以及 25 秒有界运行超时。 | [好友](../web/backend/test/farm-friends.test.mjs) · [蜂巢](../web/backend/test/hive.test.mjs) · [小摊购买](../web/backend/test/xiaotan-purchase.test.mjs) · [小摊售卖](../web/backend/test/xiaotan-sale.test.mjs) |

2. **补证影响 1:1 的宿主行为。** 优先找 03/11 的旧 `account.json` 缺渠道、缺版本时的实际加载链，及 06、14 的跨日卸载、在途回包与快照交接。03/11 已找到通用 `AccountData` 字段访问器，但证据还没有接到磁盘反序列化路径。09 的全局时钟校准即时重算与唤醒也列为待证。以保留的 6.2.7 样本、原包偏移或可重复的离线宿主轨迹为依据。
3. **关跨包和全量验收。** 改动共享工作器或库存逻辑时，复跑同账号同时启用的潜艇、植地、果实锁、活动领奖和守卫镶卸。写入轨迹要区分确认成功、明确拒绝和回执丢失。未知结果需要通过读取确认，涉及真实支付的动作仍保留交互确认。更新逐包证据和主审计，待新增问题收敛后重跑前后端构建和整套工作区回归。

## 已验证基线和复现

- 2026-12-10 验证 15 份 SPZ、358 个解包文件一致，规则索引 864 项。固定 6.2.7 宿主和 QuickJS-ng v0.7.0 WASI 的后端 `test/shark-*.test.mjs` 最终 **2540/2540**，失败、取消、跳过均为零。庭院综合批次首跑 407/412，五个失败已修复，并与首页初始化用例一起复跑通过。七份前端 Shark 浏览器脚本通过，另有 01、05、07、08 的独立浏览器回放通过。前后端生产构建通过，前端主包 660.34 kB，Vite 有 500 kB 提示。主审计中 **4021/4021** 属于更早工作树的历史记录。本次交接复查了文件和日志，承接上轮测试结果。
- 本机日志还在 `web/backend/node_modules/.cache` 下。`shark-final-fa513cda7b39449cb4d5a854d8b542b1/shark-15.tap` 是 2540 项终跑，`shark-baseline-ae2390d05ec04d48a424231494828b08/baseline.tap` 和 `shark-hanging-b9792c7381954a588f288046c80eee36/native.tap` 是两组失败复跑。用 `rg '^not ok' <日志路径>` 定位，日志在依赖缓存中，清理缓存或换机后可按命令重出。
- 宿主样本 SHA-256 为 `3da34062e7509f5d3889ee3c6c6f81f9c08fa5ee5943a4fb5f01b916f57ce632`。WASI 样本 SHA-256 为 `bf45be69cde07369fb24418c2a535713ecc12055f7a5f84788e2b7f0f0c647d8`。下面两条环境变量为交接时本机现有样本路径。临时路径失效时需用同摘要样本，缺样本的宿主用例会跳过。

从仓库根目录运行静态索引检查。

```powershell
node web/backend/scripts/shark-audit-locations.mjs --check
node web/backend/scripts/shark-execution-inventory.mjs --check
```

从 `web/backend` 运行当前基线和失败分组。

```powershell
$env:SHARK_627_PLAYER_SAMPLE = 'C:\Users\Admin\AppData\Local\Temp\arena-rea-594604ba431d4b5aaa3ec6082a105b96\shark-app.exe'
$env:SHARK_QJS_070_WASM = 'C:\Users\Admin\AppData\Local\Temp\qqhelper-qjs-v0.7.0-wasi.wasm'
node --import tsx --test --test-force-exit --test-concurrency=6 --test-reporter=tap 'test/shark-*.test.mjs'
node --import tsx --test --test-reporter=tap test/time-yard-treasures.test.mjs
node --import tsx --test --test-reporter=tap test/desktop-planting-import.test.mjs test/farm-daily.test.mjs
node --import tsx --test --test-force-exit --test-timeout=25000 --test-reporter=tap test/farm-friends.test.mjs test/hive.test.mjs test/xiaotan-purchase.test.mjs test/xiaotan-sale.test.mjs
```

前后端分别在各自目录运行 `npm.cmd run build`。Windows 若提示 esbuild 无法删除临时文件，可在前端的 `node_modules/.cache` 下新建本次构建专用目录，并仅在该构建进程设置 `TEMP` 与 `TMP`，上轮以此通过。浏览器脚本、已测试控件及样本依赖见逐包文档。
