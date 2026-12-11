# REA 清单中的十五个 Shark 插件

接手当前工作树请从 [agy 交接文档](SHARK_15_HANDOFF.md) 开始。

**近期按原包调整的行为**

- 01 的包裹与商店统计按各自的原包开关判断，手动模块启动先显示回执。02 的庭院任务区分提交房号、入住和售稻，小摊按原列表扫描和跨轮交付，奇珍兑换按原包用量字段处理。[01 号](shark-plugins/01.md) · [02 号](shark-plugins/02.md)
- 05 已更新分周订单、施肥方式和种子搜索。06 恢复订单小屋等级的原类型及背包种子的节气回读。12 保留旧回包中的文本船号、技能号和槽位。[05 号](shark-plugins/05.md) · [06 号](shark-plugins/06.md) · [12 号](shark-plugins/12.md)
- 07 同步报告补齐分组、装备明细和部位文本。08 分别计时展示并发操作提示，并区分无回包、系统繁忙和业务拒绝日志。09 补齐保留点数的键盘操作及手动执行后的状态回读。[07 号](shark-plugins/07.md) · [08 号](shark-plugins/08.md) · [09 号](shark-plugins/09.md)
- 14 的状态、概览和图鉴按页刷新。15 修正旧规则保存、奇遇商品换店和下架、月度商品重复选项及启动时间类型。以上改动待代码重构阶段结束后统一测试和编译。[14 号](shark-plugins/14.md) · [15 号](shark-plugins/15.md)
- 03 和 11 的牧场 VIP 幸运礼在收到确认成功且余券字段缺失时正常结束。04 的操作计数依据实际锁态变化，05 的花园仅在两个展示物品都能回查仓库时才比较魅力。10 的查阵容和矿山导出不触发草稿保存，13 按守卫等级与门槛的原类型筛选，并补齐两池回执日志。[03 号](shark-plugins/03.md) · [04 号](shark-plugins/04.md) · [05 号](shark-plugins/05.md) · [10 号](shark-plugins/10.md) · [11 号](shark-plugins/11.md) · [13 号](shark-plugins/13.md)
- 01 商店统计按单店处理不能解析的回包和补查。02 保留退房原始房号，入住按回包中的房号匹配，寻宝按原包转换旧配置和司南余额。07 补齐同步重试与穿戴拒绝回执。12 对齐旧等级、经验与零件库存对升级和自动选艇的影响。[01 号](shark-plugins/01.md) · [02 号](shark-plugins/02.md) · [07 号](shark-plugins/07.md) · [12 号](shark-plugins/12.md)
- 04 补写混合编号、果实与成鱼各自的确认码、单笔拒绝后续跑的逐请求对照。05 普通地继续处理种肥仓库业务拒绝后的独立动作，按轮末时钟记下一次唤醒。08 恢复装备部位和孔内宝石的原始键匹配。14 科研及飞鸟候选读取异常时返回空表。15 保留多选的文本类型及精灵商店的重复商品顺序。[04 号](shark-plugins/04.md) · [05 号](shark-plugins/05.md) · [08 号](shark-plugins/08.md) · [14 号](shark-plugins/14.md#p32科研预约和指定飞鸟的候选回包) · [15 号](shark-plugins/15.md)
- 01 免费刷新卡只认数字零回执。03 工具转换器按宿主本地钟点开始兑换，11 对齐旧选项的查询与异常分支。06 保留背包种子编号，购种确认后进入当前地块播种。09 按科技接口自己的确认码处理业务结果及停轮回读。[01 号](shark-plugins/01.md) · [两版工具转换器](SHARK_15_FEATURE_OVERLAP.md) · [06 号](shark-plugins/06.md) · [09 号](shark-plugins/09.md)
- 02 控分在仓库明确拒绝或成功回包缺果实列表时按原包用零库存判断周规则。10 区分空阵容和阵容列表缺失，补齐队伍回执和查榜拒绝后的定时续跑。12 逐艇记录返航奖励并从最后回包取得派遣库存。13 一键整理记录穿戴或卸下被拒的具体原因。[02 号](shark-plugins/02.md) · [10 号](shark-plugins/10.md) · [12 号](shark-plugins/12.md) · [13 号](shark-plugins/13.md)
- 03、11 的活动计数按各原包判断数字成功码、已领回执和暮光奖励包。04 重新展开规则时读取最新配置并保留草稿。05 按好友地块原标记维护缺作物编号的地块。14 点亮与兑换图鉴共用本次装载时的账号版本，重载后更新。[两版活动](SHARK_15_FEATURE_OVERLAP.md#两套活动插件) · [04 号](shark-plugins/04.md) · [05 号](shark-plugins/05.md) · [14 号](shark-plugins/14.md)
- 03、11 的礼包特卖和星空祈愿按唯一档位确认显式文本零价，已领次轮只查询。07 批量卸下逐件判断回执并回读剩余库存。08 保留合成产物原始编号。15 补写开场贡献与次轮余额、已兑次数类型的原函数账本。[两版免费档](SHARK_15_FEATURE_OVERLAP.md#两套活动插件) · [07 号](shark-plugins/07.md) · [08 号](shark-plugins/08.md) · [15 号](shark-plugins/15.md)
- 01 包裹查询不可读只结束该模块，独立兑换仍可执行。04 自动进入仓库轮次即登记宿主重载，收到不明回执后 05 仍独立读取当前锁态。12 在选择油桶时检查跨轮缓存有效期。13 记录免费神铸重试耗尽并继续已达门槛的累抽领奖。[01 号](shark-plugins/01.md) · [04、05 同账号对照](SHARK_15_FEATURE_OVERLAP.md#果实锁的双插件离线回放) · [12 号](shark-plugins/12.md) · [13 号](shark-plugins/13.md)
- 02、06 时光地写入使用首页地块原值，补录两包在同一账号同时秒熟的请求与库存对照。05 花园星星商店、收获榜和手动兑换以数字零确认。09 补录升级回执与下一项首页点数的交接。14 饲养大厅恢复宿主 VIP 配置的原数组顺序。[02、06 同账号对照](SHARK_15_FEATURE_OVERLAP.md#时光土地手动铲除与秒熟) · [05 号](shark-plugins/05.md#花园面板的回执确认) · [09 号](shark-plugins/09.md) · [14 号](shark-plugins/14.md#p34饲养大厅的-vip-次数和单槽拒绝)
- 01 手动点击关闭的运输机、种子精华、蜂巢或鱼塘后，重新启用时执行一轮。02 庭院自动按本轮首页领取标记逐档处理，保留原始访客编号，明确已领回执后继续下一档。15 奇遇券数按数值判断是否减少，同一数量的格式变化会结束当前抽法。[01 号](shark-plugins/01.md) · [02 号](shark-plugins/02.md) · [15 号](shark-plugins/15.md)
- 02、06 时光秒熟按原始阶段类型决定是否先查背包。06 普通地的延迟收获和手套快照补录跨日重载及绝对到期时间，桌面管理器卸载前的快照选取仍缺证据。[时光双包回放](SHARK_15_FEATURE_OVERLAP.md#时光土地手动铲除与秒熟) · [06 号宿主核对](shark-plugins/06.md#newday-跨日重载专项复核)
- 03、11 按原包活动名称记录周年礼和矿山周分享到账的奖品。08 补录镶卸成功回包同时变更相邻孔的库存、快照和请求顺序。12 遇到首页订单列表空项时按原包在 30 秒后重读。14 自动分派沿用运行器的旧开关判断，补录三种启用值和三种关闭值的大厅请求。[03 号](shark-plugins/03.md) · [08 号](shark-plugins/08.md) · [11 号](shark-plugins/11.md) · [12 号](shark-plugins/12.md) · [14 号](shark-plugins/14.md)
- 05 好友巡检匹配带前导零的状态键并跳过本人。07 同步报告保留未穿戴守卫的原始编号，昵称取同号的最后一条记录。10 定点挑战识别旧文本排除名单，普通刷新按榜单名次的原始类型确定逼近目标。13 累抽领取保留原始门槛类型，并按原文记录常驻档位。[05 号](shark-plugins/05.md) · [07 号](shark-plugins/07.md) · [10 号](shark-plugins/10.md) · [13 号](shark-plugins/13.md)
- 02 庭院赠礼按原包品质字段选心愿礼与喜好礼。04 读取果实和成鱼仓库后才取当轮已保存规则，第一笔写入后各分类沿用当轮快照。09 补录升级在途时另存规则的当轮与次轮账本。15 普通签到保留旧文本请求编号。[02 号](shark-plugins/02.md) · [04 号](shark-plugins/04.md) · [09 号](shark-plugins/09.md) · [15 号](shark-plugins/15.md)

**本轮统一回归（2026-12-10）。** 15 个原包和 358 个解包文件校验一致，规则与执行索引通过。使用固定 6.2.7 宿主样本与 QuickJS-ng v0.7.0 WASI，后端 `test/shark-*.test.mjs` 最终 **2540/2540**，失败、取消和跳过均为零。庭院综合回放首轮出现五项失败，修正实际房号回写差异和旧夹具后，五项及同一首页初始化回放均通过。前端七份 `shark-*.mjs` 浏览器脚本均通过。01 农·功能、05 农场助手、07 守卫装备和 08 宝石合成的独立浏览器脚本也通过。前后端生产构建通过，前端主包为 660.34 kB，Vite 提示超过 500 kB。[02 庭院与赠礼](shark-plugins/02.md) · [守卫装备浏览器回放](../web/backend/scripts/shark-guard-equip.browser.mjs) · [宝石合成浏览器回放](../web/frontend/test/gem-panel-replay.mjs)

**工作区全量回归尚未通过。** 首轮完整测试在好友、蜂巢和小摊四个文件持续挂起后停止。给这四个文件设置超时后复跑，136 项中 94 项通过、38 项失败、4 项取消。复验桌面种植配置导入和农场收款分类共 76 项，64 项通过、12 项失败。原宿主的运行轨迹和保留差异见下表。

**此前版本验收结果（2026-12-10）**　十五份原包与 358 个解包成员校验一致。三包领奖、番茄两场失败重试和戒版跨 20 点预警均已离线回放。04 仓库锁态与 13 灵宝旧配置修正后，两款插件的 Chromium 面板回放通过。03、11 已补验同场零价礼包和双开次轮，相关回归 251 项通过。指定 6.2.7 宿主样本及 QuickJS-ng v0.7.0 WASI 的后端全量回归为 **4021/4021**，包含庭院双材料分配、守卫换装与宝石快照、双引擎同帧回放，失败、跳过均为零。前后端生产构建通过；前端主包 622.56 kB，Vite 提示超过 500 kB。网页沿用本地界面，执行结果以各项离线回放为准。完整 1:1 验收仍有下表所列差异。

|要查的内容|入口|
|---|---|
|某款插件有哪些开关和动作，本地在哪执行|下方十五包总表列出每包的规则、原函数和逐项验收。864 条是各包规则条目的合计，多个规则可以控制同一动作。|
|哪些动作跨包重复，同时启用后发几次请求、实际扣多少资源|[玩家动作去重与共享账号回放](SHARK_15_FEATURE_OVERLAP.md)|
|两版活动的 220 个入口，各自的默认值、时段、重试和注册顺序|[默认值与重试声明](SHARK_ACTIVITY_ENTRY_DEFAULTS.md) · [业务分支和调度顺序](SHARK_ACTIVITY_FUNCTIONS.md)|
|本地额外限制、未复现的行为和仍缺的原版证据|[十五包的已验行为与剩余差异](#十五包的已验行为与剩余差异)|

取样依据为 [REA 原包清单](../_shark/rea-inventory.json)。其 15 份 SPZ 的 SHA-256 与当前原包全部匹配，358 个文件成员与对应解包目录逐一比对一致。编号沿用该 JSON 的顺序。在仓库根目录运行 `python web/backend/scripts/shark-verify-archives.py` 可复核原包摘要、成员路径、大小与解包内容。[逐包校验脚本](../web/backend/scripts/shark-verify-archives.py)

下列规则表取自原包 shark.json5、Vue 直接规则引用和活动声明。默认值栏的「规则页」表示该键出现在界面，清单没有声明默认值。中文提示优先采用原包活动名，其次使用本地目录的释义。¹ 原包标识列检索所有原包 JSC 解码后的独立同名标识。动态拼接键、间接读取和仅在界面使用的键可能没有命中；名称命中只用于定位。执行模块列出本地入口，按钮与清单项都不能单独证明执行一致。

² 本地列逐项检索 workers 和 shark 下的 TypeScript 与 JavaScript 标识符及字符串字面量，排除类型声明文件和 catalog.ts。原生设置改名、动态取值需另行追踪。通用键可能命中其他功能。共 864 个插件内规则条目，其中 815 项在上述范围有同名标识，余 49 项的动态取值、界面用途、原包读取证据或已知执行差异见下方「后端同名检索以外的规则」。每项最多展示两处文件定位。代码变更后可在仓库根目录运行 `node web/backend/scripts/shark-audit-locations.mjs --check` 检查规则和活动注册项的行号，去掉 `--check` 即可更新。该脚本也校验下表十五行：按原包序号核对标题、两个索引锚点、逐包文档与清单默认键数量，并从正式工作器的导入路径生成主要执行模块链接。共享活动调度和具体活动分派各有一个入口。

|序号|原插件|玩家可操作的主要功能|执行模块与逐项明细|清单默认键|
|---:|---|---|---|---:|
|1|[农•功能\[番茄\]@0.0.1](#rules-01)|包裹管理、商店统计与 CSV 导出、运输机、种子精华、蜂巢、小摊、加工坊、许愿树、订单小屋、兑换、鱼塘与珍珠蚌、小仙、潜艇|[shark/farmPlugin/runtime.ts](../web/backend/src/shark/farmPlugin/runtime.ts) · [原包函数](SHARK_15_EXECUTION_FUNCTIONS.md#plugin-01) · [逐项验收](shark-plugins/01.md)|125|
|2|[农•时光\[番茄\]@0.0.1](#rules-02)|分周种植、购种、开垦升级、施肥秒熟、收铲、节气采种与技能、订单控分、阳光商店、问答领奖、庭院任务与奇珍兑换|[shark/timeFarm.ts](../web/backend/src/shark/timeFarm.ts) · [原包函数](SHARK_15_EXECUTION_FUNCTIONS.md#plugin-02) · [逐项验收](shark-plugins/02.md)|73|
|3|[农•活动\[番茄\]@0.0.1](#rules-03)|按早晚场次运行 110 个活动入口；配置开关、抽取与兑换顺序，查看执行状态、活动配置和转换器物品|[shark/activitySchedule.ts](../web/backend/src/shark/activitySchedule.ts) · [workers/modules/activitiesSuite.ts](../web/backend/src/workers/modules/activitiesSuite.ts) · [原包函数](SHARK_15_EXECUTION_FUNCTIONS.md#plugin-03) · [逐项验收](shark-plugins/03.md)|176|
|4|[农场仓库作物果实锁定、解锁\[朝暮夕阳\]@5.0](#rules-04)|按当期或往期节气、美食、运输机、小摊、加工坊、订单小屋、牧草及其他分类，锁定或解锁果实与成鱼|[shark/storageLock.ts](../web/backend/src/shark/storageLock.ts) · [原包函数](SHARK_15_EXECUTION_FUNCTIONS.md#plugin-04) · [逐项验收](shark-plugins/04.md)|0|
|5|[农场助手\[毛巴马\]@0.7.5](#rules-05)|普通地种收、仓库锁与出售、好友采集、VIP 花园、节气种子、小仙、评级领奖、金币兑换与补肥|[shark/farmHelper/host.ts](../web/backend/src/shark/farmHelper/host.ts) · [原包函数](SHARK_15_EXECUTION_FUNCTIONS.md#plugin-05) · [逐项验收](shark-plugins/05.md)|71|
|6|[农场土地种植\[戒\]@1.6.3](#rules-06)|按优先级选种、播种、购买或领取节气种子、分阶段或按间隔施肥、普通与手套收获、延迟收获和铲除|[shark/landPlant.ts](../web/backend/src/shark/landPlant.ts) · [原包函数](SHARK_15_EXECUTION_FUNCTIONS.md#plugin-06) · [逐项验收](shark-plugins/06.md)|5|
|7|[守卫装备管理\[佚名\]@1.0.0](#rules-07)|同步守卫及背包装备、穿戴、单件卸下、指定守卫全卸、全部卸下、查看品质排除设置|[workers/modules/guardEquip.ts](../web/backend/src/workers/modules/guardEquip.ts) · [原包函数](SHARK_15_EXECUTION_FUNCTIONS.md#plugin-07) · [逐项验收](shark-plugins/07.md)|3|
|8|[宝石合成\[佚名\]@1.1.0](#rules-08)|同步宝石背包、按类型和目标等级自动合成、逐格单次或批量合成、指定守卫或全部装备的逐孔镶嵌与卸载|[workers/modules/gemSynth.ts](../web/backend/src/workers/modules/gemSynth.ts) · [原包函数](SHARK_15_EXECUTION_FUNCTIONS.md#plugin-08) · [逐项验收](shark-plugins/08.md)|3|
|9|[家族科技升级\[佚名\]@1.0.0](#rules-09)|查询家族科技和剩余科技点、选择科技与升级目标、设置保留点数、执行升级并回读进度|[workers/modules/familyTech.ts](../web/backend/src/workers/modules/familyTech.ts) · [原包函数](SHARK_15_EXECUTION_FUNCTIONS.md#plugin-09) · [逐项验收](shark-plugins/09.md)|2|
|10|[梦幻竞技场\[戒\]@1.3.2](#rules-10)|定时或按间隔挑战、按排名或指定 QQ 选择对手、调整攻防阵容、查询矿工及队伍并导出 CSV；特殊次数仅做离线计数|[shark/dreamArena.ts](../web/backend/src/shark/dreamArena.ts) · [原包函数](SHARK_15_EXECUTION_FUNCTIONS.md#plugin-10) · [逐项验收](shark-plugins/10.md)|6|
|11|[活动\[戒\]@2.7.1](#rules-11)|包内 110 个活动函数，自动注册 108 个；配置领奖、抽取和兑换，查看执行状态与失败预警，区分 20 点前后场次|[shark/activitySchedule.ts](../web/backend/src/shark/activitySchedule.ts) · [workers/modules/activitiesSuite.ts](../web/backend/src/workers/modules/activitiesSuite.ts) · [原包函数](SHARK_15_EXECUTION_FUNCTIONS.md#plugin-11) · [逐项验收](shark-plugins/11.md)|174|
|12|[潜艇自动化\[柠檬\]@1.0.8](#rules-12)|领取燃油、处理订单、返航结算与派遣、选择海域和船只、升级换料、技能安装与加点|[workers/modules/submarineAuto.ts](../web/backend/src/workers/modules/submarineAuto.ts) · [原包函数](SHARK_15_EXECUTION_FUNCTIONS.md#plugin-12) · [逐项验收](shark-plugins/12.md)|23|
|13|[灵宝自动处理\[王叔\]@1.6.1](#rules-13)|常驻及特选灵宝神铸、选池、累抽领奖、查看未穿戴库存、按守卫顺序或等级整理装备及设置替换保护|[workers/modules/lingbao.ts](../web/backend/src/workers/modules/lingbao.ts) · [原包函数](SHARK_15_EXECUTION_FUNCTIONS.md#plugin-13) · [逐项验收](shark-plugins/13.md)|0|
|14|[牧•功能\[番茄\]@0.0.1](#rules-14)|养殖、预约、饲养大厅、栖息大树、表演场、好友产物采集；查看概览和图鉴、兑换与罐头秒熟|[shark/pasture/runtime.js](../web/backend/src/shark/pasture/runtime.js) · [原包函数](SHARK_15_EXECUTION_FUNCTIONS.md#plugin-14) · [逐项验收](shark-plugins/14.md)|72|
|15|[牧场家族任务与商店\[朝暮夕阳\]@6.5](#rules-15)|家族签到、任务领奖与商店兑换，金钻树、福袋、精灵培养和玩耍、奇遇、收获时光、联欢、比赛排位及月度福利|[shark/ranchFamily/host.ts](../web/backend/src/shark/ranchFamily/host.ts) · [原包函数](SHARK_15_EXECUTION_FUNCTIONS.md#plugin-15) · [逐项验收](shark-plugins/15.md)|9|

[执行功能索引](SHARK_15_EXECUTION_FUNCTIONS.md)逐文件列出 313 份 JSC 中识别的函数、操作和配置引用。可运行 `node web/backend/scripts/shark-execution-inventory.mjs --check` 逐包复核。

跨包统计按玩家动作去重，各原包的开关、默认值、时段和失败重试分别验收。两套活动共有 108 项，双方各有 2 项独有。共有项中 106 个入口的函数文本归一后一致；沐光系列和农场碎片兑换各有版本差异。另用同一模拟账号回放潜艇派遣、播种、仓库锁、小仙与领奖，分别记录提交次数、拒绝回包、实际到账和资源消耗。01 和 05 的土地评级已比对两种执行顺序、五种领取状态，包含重复提交但只到账一次的情形。[功能去重对照与回放](SHARK_15_FEATURE_OVERLAP.md)

02 农·时光的庭院已从首页读取串联验证访客排序、入住和退房、心愿与喜好赠礼、好感领奖及首尾面板。原始首页访客倒序扫描；动作回包替换列表时按新列表顺序继续。多张任务单的开场顺序、实际提交顺序和收尾面板顺序分别对照。自动好感领奖已按原函数调整陈旧首页的处理，新增次轮账本待统一验证。[庭院逐项验收](shark-plugins/02.md)

02 农·时光的奇珍兑换已核对双材料共用库存、拒绝后换配方和成功后的日志与等待。双材料库存的数字或字符串类型会改变扣料顺序。近期改动补上原包的库存加法类型与单材料用量字段，需统一复跑。[庭院兑换验收记录](shark-plugins/02.md)

两套活动插件各有 110 个活动函数，合计 112 种活动。原包自动调度分别注册 110 和 108 个。番茄已接入 110 个，戒版已接入 108 个，两个版本的调度顺序均与原包注册表相符。这里统计可分派的入口，各入口的业务分支和宿主差异另行验收。全部活动另有[执行函数对照表](SHARK_ACTIVITY_FUNCTIONS.md)，逐项列出原包入口和本地注册位置。[两版默认值与重试声明](SHARK_ACTIVITY_ENTRY_DEFAULTS.md)按包分别列出 220 个入口，保留同一活动在两版的开关默认值和时段判断。

## 2026-12-10 共享入口复验

全部 15 个插件均有独立的原包清单、实现定位和逐包验收记录，可由上表进入。后端按 `shark-*.test.mjs` 选取的 2342 项离线用例全部通过，跳过 0 项。本轮另运行后端全量回归，运行时收集到的 3769 项全部通过；随后复跑的 Shark 专项包含 02/05 节气采集、05/06 每日赠种、02/06 时光施肥及 14/15 表演场库存回放。原包归档、解包成员、规则与函数索引分别校验。前端和后端均已完成生产构建。

|正式入口|已对照的变化与证据|
|---|---|
|01、04、05|01 手动执行先回 started，进行中的兑换结算后再重载。运输机、种子精华、蜂巢和鱼塘已按各自原函数核对小数、负数和默认分钟数的轮末计时。精华收取回执缺码时跳过该槽，其他槽仍可收取，仅按已确认量出售。04 手动与自动入口共用专属锁定执行器。05 某模块被业务拒绝后仍可运行其他模块，普通地和花园面板使用该插件的工作模型。花园收获后第 100 毫秒续跑，购种后立即继续。[01](shark-plugins/01.md) · [04](shark-plugins/04.md) · [05](shark-plugins/05.md)|
|03、11|03 保留空数组与布尔关闭的执行差异，抽奖保留值在抽前比较，已开始的失败队列在一小时后续跑。11 的全选转换名单能进入执行器，星聚在 499 气韵时保留原包提交与业务拒绝。11 原仅覆盖闭场及首轮失败的 47 项中，46 项已有指定成功动作的两轮对照，矿山礼包特卖已补验同场零价领取，仍有客户端与正价处理差异。03 已用四项商城的 27 组离线账本核对正常、拒绝和次轮的资源变化。[03](shark-plugins/03.md) · [11](shark-plugins/11.md)|
|07、08、09|07 面板回读账号品质排除，启动输出三条原版记录。08 保留库存数量的文本类型，直接回调与面板输入分别验收。09 保留手动传入的字符串科技点阈值。[07](shark-plugins/07.md) · [08](shark-plugins/08.md) · [09](shark-plugins/09.md)|
|12、13|12 自动心跳与手动入口共用主开关解析。13 的当前实例沿用装载时的规则，到宿主重载时读取新设置。[12](shark-plugins/12.md) · [13](shark-plugins/13.md)|

后续使用固定的 6.2.7 宿主样本运行后端全量回归，3795 项通过，失败和跳过均为 0。随后补测宿主快照交接，活动缓存专项 7 项全部通过，后端生产构建和 864 条规则索引校验通过。03 和 11 已修复牧场红包失败后的重试时间、周四的邀请到期日，番茄转换器面板也已按原宿主的十年期限读取名称。原宿主第 10 秒与第 11 秒的快照输出边界已离线验证。[跨日和快照验收](SHARK_15_FEATURE_OVERLAP.md#03-和-11-的活动缓存与次轮请求)

03 和 11 的活动脚本缓存已按账号、UID 和原包分别写入 SQLite。红包、转换器名称、周口令、敲罐和返利签到已验证新工作器读取快照、跨日到期及写库失败重试。后端全量回归 3804 项通过，失败和跳过均为 0。随后补验 VIP 积分礼已有标记，两版各五种条件均与原函数一致；重建专项 4 项及后端构建通过。随后将其余 12 个专用活动入口接入分包日标记并验收跨实例回放。两个月签到入口已对照两包同时发起、跨午夜回包和独立恢复。后端全量 3820 项通过，失败与跳过均为 0。[工作器重建与缓存验收](SHARK_15_FEATURE_OVERLAP.md#本地工作器重建后的活动缓存)

潜艇截止时间修正后，固定 6.2.7 宿主样本下的后端全量回归为 3826/3826，跳过 0 项。前后端生产构建通过，前端保留主包大于 500 kB 的提示。番茄活动状态表与潜艇面板的 Chromium 离线回放通过。

|后续专项|原包与本地对跑结果|
|---|---|
|[01 农·功能](shark-plugins/01.md) 与 [05 农场助手](SHARK_15_FEATURE_OVERLAP.md)|6.2.7 忽略 01 兑换传入的数值到期参数。旧余额场景中，两轮共三次提交，模拟账本只扣 20000 金币、发放 3 点券。升级清理 8 个旧标记。专项及相关回归 192 项通过。|
|[06 土地种植](shark-plugins/06.md)|旧字符串 `"10"` 与数值 10 分开验收。字符串下的普通地在下个不同毫秒的心跳收获，拒绝的地块次轮重试；手套两轮合计消耗一次，批收两次。专项及相关回归 313 项通过。|
|[13 灵宝](shark-plugins/13.md)|后台调度沿用旧存档的分钟值。0 和负值在下一可用心跳运行，无法换算成数字时等待独立宿主重载。面板输入范围与已有存档分别验收。|
|[14 牧·功能](shark-plugins/14.md)|图鉴缓存按北京时间续期十个日历年，首次写入后的第 10 秒无输出，第 11 秒心跳输出快照。冷启动、收获后满星、同昵称换 UID 和 SQLite 恢复已回放。专项及相关回归 84 项通过。|

01 的运输机和鱼塘已分开核对插件与桌面入口。原包的固定单限次作用于本轮；鱼塘遇到同一阶段可重试，以重新读取的鱼食库存为准。商店统计在首次有效变更后超过十秒的心跳输出，输出前重载与输出后恢复均已回放。含相关回归共 298 项通过。[01 缓存与库存](shark-plugins/01.md)

13 的整理按钮在点击时检查锁，允许两个已获准的预读倒序返回。该样本两侧均查池八次、卸下一件、穿上一件，最终装备归属一致。插件专项 70 项通过，含相邻回归 137 项通过，Chromium 连续点击通过。[13 整理锁](shark-plugins/13.md)

15 的 `jllh`、`shopbuy`、`taskcheck` 按各自写入时刻计算下个北京时间零点。两组跨日回放均完成签到、任务领奖和兑换，次日恢复后分别还能买 1 次和 3 次玩具，双方的最终金钻与库存一致。旧快照迁移和 SQLite 重开通过，含相关回归 121 项通过。[15 跨午夜回放](shark-plugins/15.md)

03、11、15 的手农周礼包和御灵领主日礼已跑完六种包顺序，各用最新和陈旧周礼包主页对照。12 组均逐请求核对。15 号先取日礼时，两版活动会因日礼已领而提前结束，等级礼包仍可领。另验原包子项默认值：开启番茄活动版块后，只有 03 发起这两项活动，11 和 15 均无对应请求。新增默认值样本与相关回归共 291 项通过，跳过 0 项。[三包领奖结果](SHARK_15_FEATURE_OVERLAP.md#手农周礼包和御灵领主日礼)

下列项目直接影响完整等价性。前四行已有原包和本地结果，最后一行缺少原桌面现场证据。其他按包差异见下节。

|项目|原包与本地的可观察结果|验收依据|
|---|---|---|
|02 庭院单材料兑换|原包在单材料档提交 `NaN`。本地插件入口已按该字段调整，真实服务端的结算结果待核实。|[庭院兑换回放](../web/backend/test/time-yard-treasures.test.mjs)|
|03、11 矿山礼包特卖|戒版首页显示未领取时，原函数提交一次购买。模拟成功后次轮跳过。两版的本地入口已对齐同场零价礼包的领取和次轮跳过；领取沿用账号当前渠道与版本，正价、缺价或场次不符时交给游戏内确认。番茄版的商城分支和价格条件另有逐项账本。|[戒版两轮回放](../web/backend/test/shark-ring-shared.test.mjs) · [番茄商城验收](shark-plugins/03.md)|
|10 竞技场特殊次数|原包有特殊次数操作，本地只显示离线计数。普通对战另按正常次数验收。|[竞技场验收](shark-plugins/10.md)|
|15 奇遇返利礼包二|原包在开启奇遇后尝试领取，本地另外读取礼包二的授权开关并核验价格，初始关闭。|[家族任务与商店验收](shark-plugins/15.md)|
|桌面宿主重载与在途回包|同一实例内定时器、回包、面板和缓存输出的顺序已用原宿主 JS 回放。缺少桌面管理器实际复制缓存及投递回包的时点，尚不能判定重载后归属。|[同心跳回放](../web/backend/test/shark-host-tick-order.test.mjs) · [灵宝在途整理](shark-plugins/13.md) · [牧场图鉴快照](shark-plugins/14.md)|

**同一心跳内的观察顺序。** 从固定 6.2.7 样本读取 `requestShark`（偏移 40703054）、`executeCallback`（40705208）、`executeListener`（40705616）和 `onTick`（40714681），在 Node VM 中运行。模拟库存初值 3。第 11 秒的同一帧触发到期定时器、携带库存 7 的回包和面板查询。面板回调的同步部分先读到 3；定时器的 Promise 续段也读到 3，随后请求续段写入 7，面板恢复执行后读到 7。面板答复在下一心跳输出。

该次 `onTick` 返回的缓存与宿主缓存是同一对象。分别在函数返回时和回包续段完成后复制，再用原 `onInit` 装载，两份副本分别恢复 3 和 7。第 22 秒才再次输出更新后的缓存。同一组可控帧另在上游 QuickJS-ng v0.7.0 的 WASI 发行版运行。两个引擎的同步面板读、Promise 执行顺序、下一帧的面板答复、两份缓存恢复值及第 22 秒的再次输出均一致。该版本源树的字节码格式为 v19，与样本格式相符；原桌面具体引擎构建及桥接层复制时点仍待核实。相关回归 26 项通过，跳过 0 项。[可复现用例](../web/backend/test/shark-host-tick-order.test.mjs)

**桌面桥接层的静态定位。** 固定宿主 PE 内有两处调用将同一个心跳回调名传给同一函数；另有两个函数均引用输出中的请求队列、面板答复和缓存字段。验收用例从 PE 节表换算文件位置，核对这些指令实际指向的字符串及调用目标。该证据将排查范围缩小到原生宿主；它还不能确定一次运行走了哪条路径，也未证明缓存复制与微任务执行的先后关系。

**继续追入 Shark 原生桥接层。** 两处心跳调用最终都到达同一桥接函数（RVA 0x211bf10）。它调用已解析的 JS 回调，检查返回值的异常标志；成功分支把刚返回的 JS 值直接传给输出编码器，中间只有参数搬移，没有调用微任务处理函数。编码器有二进制写出与 JSON 回退两条路径。对于前述普通缓存对象，结合双引擎回放，这条路径支持帧内立即取值：回包续段更新库存前，本帧编码的是 3。之后使用编码结果的时间与磁盘提交时间是另外两个时点。这一结论限于固定样本的成功分支，尚无证据判定外层管理器在重载时将某一笔回包投递给哪个实例。[原生调用点与回放](../web/backend/test/shark-host-tick-order.test.mjs)

**REA 直接检查桌面样本。** 对同一 SHA-256 的 shark-app.exe 运行 REA 的 inspect-artifact 和 execute-rizin-command。Rizin 0.9.1 将心跳包装函数定位到两个直接调用点（VA 0x14197cdd6、0x14197ce19）和一个尾跳（0x141985e8f）。另一路在 0x14159f14a 引用 shark_responses，在 0x14159f31f 引用 call_requests；这是桌面端处理心跳帧字段的定位。两处字段名及附近的账号、插件字串均不足以识别重载代次。成功回调到编码器的直接传值可由 REA 在 0x14211c10d 起反汇编复核。对应 REA Evidence ID（调用引用、帧字段、编码分支）分别为 ev_af61468a78d37489385b1b09deacbaa7c63529290b32b7777ba62114446ba146、ev_d92e09f007caf75fdc8f94382f970bf92f4037faaa9b8060f21af4ae7f3c7c60、ev_a2609fcec7f67622cb3fee5e7584ebfa225971bba8e4fa2c6b116159b3e9ae60。

双引擎复现需设置 `SHARK_627_PLAYER_SAMPLE` 为已校验的宿主样本路径，`SHARK_QJS_070_WASM` 为上游 v0.7.0 的 `qjs-wasi.wasm` 路径。后者 SHA-256 为 `bf45be69cde07369fb24418c2a535713ecc12055f7a5f84788e2b7f0f0c647d8`。在 web/backend 运行 `node --import tsx --test test/shark-host-tick-order.test.mjs`，应有三项通过且零跳过。[QuickJS-ng v0.7.0 发行页](https://github.com/quickjs-ng/quickjs/releases/tag/v0.7.0)

## 十五包的已验行为与剩余差异

03、11 的活动执行函数抛出异常时，原调度器各输出两条错误日志。本地此前只更新面板和失败队列，现已接入账号日志。模拟农场月签抛出同一个 TypeError，首条均为该包的活动名加「运行出错!」；第二条番茄取错误消息，戒版传异常对象。网页账号日志将后者显示为带 TypeError 前缀的文本。两包面板先显示失败，番茄满一小时、戒版满五分钟后重试成功。另从正式工作器注入周口令异常核对账号、日志通道和两行文字。相关回归 78 项通过。[两版异常和重试对跑](../web/backend/test/shark-activity-schedule.test.mjs)

03 番茄矿山工具转换器的面板状态会影响积分消耗。清单默认值为布尔 `false`，运行时跳过。手动取消勾选后，原面板可能保存空数组 `[]`，原活动函数仍会进入兑换。已删除本地按数组长度改写开关的逻辑。在活动末日 21 点、余额 5 积分的离线回放中，空数组与已勾选数组均兑换一份奖励，布尔关闭时余额仍为 5。11 戒版有独立的兑换、转化选择列表。[逐包对跑](shark-plugins/03.md) · [积分流水用例](../web/backend/test/shark-activity-programs.test.mjs)

### 后端同名检索以外的规则

本次把实际执行的 JavaScript 模块纳入索引后，有 815 个规则条目可以直接定位。其余 49 条的用途如下。表中数量按包内规则计数。

|插件|数量|本地处理及证据|
|---|---:|---|
|01 农·功能|9|九个商店统计开关由 `stat_` 加商店键生成，显式 false 时跳过该店的统计时点。[商店统计](../web/backend/src/shark/farmPlugin/shopStat.ts#L58)|
|02 农·时光、06 土地种植|20|每包两季各五个施肥规则。时光以季和阶段构造 `time_toolId_` 键，土地种植按季和阶段读取 `toolId_` 键。[时光施肥](../web/backend/src/shark/timeFarmFertilizer.ts#L117) · [土地施肥](../web/backend/src/shark/landPlant.ts#L394)|
|05 农场助手|2|好友全量显示控制候选项。仓库自动出售开关控制保留数量与魅力阈值的显示，原包筹款出售仍使用已保存的限制。[好友与花园规则](../web/frontend/src/components/FarmHelperPanel.tsx) · [原调用方回放](shark-plugins/05.md)|
|07 守卫装备|1|`pluginVersion` 为清单版本 1.0.0。规则页展示该版更新日志，游戏请求另取当前账号的手农版本。[守卫装备](shark-plugins/07.md)|
|10 梦幻竞技场|1|`pk_num` 在本地网页做离线计数，实际游戏请求为零。这项与原版有执行差异。[竞技场验收](shark-plugins/10.md)|
|11 活动|15|这些开关均有原表单绑定和本地保存位置。在原包所含函数文本中没有找到对应的规则读取。逐键名称与默认值见[戒版表单绑定](shark-plugins/11.md)。|
|13 灵宝|1|`setindex` 是守卫序号的输入文本。界面把合法序号去重写入 `setindex_list` 并清空输入。[灵宝面板](../web/frontend/src/components/SharkLingbaoPanel.tsx)|

### 按插件对照

**宿主跨日重载。** 01、02、03、06、10、14、15 号原清单都声明单独的 `newday`。04 组合随机候选与跨日候选并取早，05、07、09、11、12、13 号使用 `random`，08 号使用 `manual`。在时间校准量为零的条件下，用 Shark Next 6.2.7 的定时函数机器码回放五个装载时刻，本地候选均落在装载日期次日的北京时间 00:00:01.000。23:59:59.999 装载时相距 1001 毫秒；00:00:00.999 装载时相距 86400001 毫秒。这个时刻用于重新装载插件，各自的每日额度、活动场次、种植回调仍由业务入口处理。七款均已从普通调度入口回放到期前 1 毫秒、到点与重复检查。同日业务记录按各插件原规则处理，已验证跨过截止点的售稻、活动领奖、播种、牧场图鉴兑换和家族签到。原宿主在请求在途时的卸载顺序仍缺运行轨迹。[宿主回放](../web/backend/test/shark-family-tech-host-replay.py) · [本地候选与五组固定输入](../web/backend/test/shark-family-tech-parity.test.mjs)

下表汇总各分项报告中影响玩家操作或验收结论的差异。点击编号可查原包函数、测试入口和复现命令。

| 插件 | 已核对的行为 | 本地差异或仍缺的证据 |
|---|---|---|
| [01 农·功能](shark-plugins/01.md) | 13 个子模块接入，浏览器逐字段核对 125 个规则键 | 模块初始状态部分来自快照。原生统一开袋和组合执行是独立入口 |
| [02 农·时光](shark-plugins/02.md) | A/B/C 方案分周编辑，B/C 的九个恢复字段已与原函数对照。偷种四周独立编辑，28 组日期和配额已对照原包。六组技能的选项、等级上限、升级回执及独立时钟已核对。庭院奇珍提交的 16 种品质组合已按原函数核对。三种成功回包验证了本轮提交沿用初始行、后续出售使用最新库存。已对跑配方材料出售、成功回包缺库存与返回空库存对下一次兑换的影响。另核对单块秒熟和批量收获 | 手动批铲已恢复包含空地，按回读顺序补铲。面板已对齐每秒读取缓存和按钮后三秒复查（按动作 6、8 或 10 次）。面板已从启动回执计时，保留旧接口的业务回执。三种地块按钮首次缺列表时只刷新一次，原包与本地都不会对刷新后出现的作物补发写入。已核对慢回包、失败和切账号。单块秒熟按阶段 1–5 开放，铲除按插件作物名开放。已对跑目录缺项、空名与枯萎地。地块按钮按动作与地号各自等待；工作器接受其他地号或动作，底层与桌面共用土地队列。积分领奖四种时段及缺配置回退已对跑，含周三 20 点边界、拒领续查、成功提示和等待时间。阳光商店已对跑拒绝后回读和按已保存规则筛选商品；原包与本地已对跑五组成功回包的余额及下一次兑换。规则页支持按商品名选择、移除和重排。控分和偷种的慢启动回执已与原 Vue 对跑。首个成功回执前接受第二次点击；控分重复确认只启动一轮业务，偷种的拒绝回执不会提前解锁。收获、铲除和秒熟在业务函数抛错后刷新一次；已按原回调核对部分收获、异常日志及地号顺序。授权、写入结果不明及宿主外层重启仍单列验收 |
| [03 农·活动](shark-plugins/03.md) | 110 个自动入口的顺序，宝石开开乐的抽取和兑换 | 已按调用点对跑只读查询的重试。即使路径和活动号相同，只有声明 retryCount=3 的只读调用才允许第四次尝试。余额或写入回执不明时本地停止。普通活动中，星空祈愿、礼包特卖首页读取账号手农渠道和版本，舌尖美食固定发送 13 且省略版本。两版各对跑七组合成账号。另按原调用点核对番茄 25 个、戒版 28 个专用移动入口；原宿主读取缺字段旧账号文件的结果仍待验证 |
| [04 仓库锁](shark-plugins/04.md) | 九项规则的 27 个选值逐请求对照，覆盖名单、周四和跨日。Chromium 已核对规则标题、选项、帮助提示与保存后重开 | 果实和成鱼锁定失败时，已对跑完整业务回包日志及下一笔写入的时序。已回放与 05 同时运行时的延迟读锁、解锁和拒售。6.2.7 宿主重启候选计算见 09 分项 |
| [05 农场助手](shark-plugins/05.md) | 五页面板初读和重读、作物搜索、缓存、各模块执行 | 已核对买种、买药和升级筹款。05 号开关控制保留条件的显示，关闭也可能售藤。两种开关状态合计 28 组回放一致。黑晶升级另查点券 |
| [06 土地种植](shark-plugins/06.md) | 规则、单块与整场动作、缺数分支、延时收获 | 查节气和手套失败时按原内层循环续读，保留本轮地块和已读背包。节气购种与查余额从账号取版本。已核对手套库存缺字段时停止本轮、空列表时普通收获，以及旧配置编号的请求值。普通地和时光地的有机肥选择、重复库存及业务拒绝按原函数逐笔对跑。施肥回包后登记下次间隔截止，回读跨阶段时取回包时刻计算，读到同阶段旧作物时核对防重复标记。普通地到期直接收登记时的地号。延迟 10 秒时主循环候选等待为 20 秒。宿主可从交付的快照恢复带绝对到期时间的去重标记，重载前是否强制导出、选择哪份快照仍待核实。本地从 SQLite 恢复标记，可执行回调仅存于当前工作器 |
| [07 守卫装备](shark-plugins/07.md) | 同步、穿戴、三种卸下、失败重试、批量预算与超时 | 手动穿戴已移除插件品质拦截。魔法池独立品质设置仍生效。已按 6.2.7 宿主改用当前账号手农版本，缺字段发送空串。独立重载清快照、零游戏请求；在途穿脱回读再重载已离线验证 |
| [08 宝石合成](shark-plugins/08.md) | 合成、镶嵌、排序、库存回读、忙码和传输重试。已回放手动启动的缓存取值、初始快照与按钮互斥 | 已对跑固定五秒轮询的慢回包、失败恢复和卸载。满级单格按库存启用，回调拒绝满级合成。已对跑 6.2.7 宿主表单编码。2010039 全范围查询显式传空时编码为 heroindex=null，缺字段则省略，指定 17 时为 heroindex=17 |
| [09 家族科技](shark-plugins/09.md) | 原包与本地逐请求核对表单、升级数和最终快照，并逐行比对常规升级、业务拒绝及超时的日志 | 14 款声明重载的插件在装载时读取全局时间校准（整数毫秒，−5000 至 +5000，默认 0），08 手动启动。原宿主是否即时重算待核定，本地已登记的截止点保留到下次装载。哈希输入为宿主账号目录键与完整 .spz 文件名，T 为宿主时钟加全局校准，R 为校准值。本地账号键以 QQ 或 UID 映射，目录键不能还原的账号、系统休眠后的实际唤醒仍待验证 |
| [10 梦幻竞技场](shark-plugins/10.md) | 六项调度、阵容与 CSV 导出、原包授权验证 | 原生托管独立配置。指定次数扩增只做离线计数。矿山 CSV 保留分隔符转义及公式前缀保护；三种模式的字段与顺序已回放 |
| [11 活动](shark-plugins/11.md) | 戒版 108 个注册入口、碎片兑换两张选择表、独有活动。已对跑空任务表阶段奖、字符串零与数字零、晚场失败满五分钟重跑 | 6.2.7 普通只读查询的 retryCount=3 为首发加三次重试。戒版已核对第四次成功与耗尽分支，外层五分钟重试独立计时。28 个专用移动入口已区分账号字段、固定值与省略项，见[逐项表](SHARK_ACTIVITY_FUNCTIONS.md#专用移动活动的账号字段) |
| [12 潜艇自动化](shark-plugins/12.md) | 23 项设置、21 种请求。离线回放覆盖订单门槛和异常回执、升级换料与加点、技能安装、面板排序和同船并发派遣。原包面板显示最后一个探险技能的加成，派遣时累加各槽；两条路径均已核对 | 两包读到已派遣的新船态时跳过同船，船态与油量均滞后时仍可能重复提交；已核对模拟拒绝与最终耗油。缺截止时已对跑原包轮末 NaN 休眠与 6.2.7 宿主定时器，自动巡检等待独立重载期限。潜艇专项 131 项通过，包含订单、返航和派遣三种缺值或非数字回执 |
| [13 灵宝](shark-plugins/13.md) | 定时神铸、账号规则与手动穿脱。库存行「操作」菜单取消时无整理请求，选中「一键整理」只提交一次，返回后读一次库存 | 固定五秒轮询与整理锁已按原函数回放。三轮内查池业务失败会保留手动锁，后续自动整理成功后恢复。离页后已启动的检查若返回待刷新，仍为原账号补读。同实例整理完成与迟到的待刷新回执各触发一次读取，75 秒 Chromium 对跑通过。业务轮次与宿主重载同时到期只启动一轮，已提交的穿戴先结算 |
| [14 牧·功能](shark-plugins/14.md) | 五路调度、概览、按项执行、图鉴兑换和秒熟 | 手动执行已对齐即时启动和状态回读。图鉴兑换与秒熟提交后通过养殖日志报告结果。预约到点后继续检查固定间隔。已对跑图鉴冷启动、已有缓存和科研收获异常。表演场开盒已对跑五组库存及拒绝回包。PK 已对跑战力差 100、101 及参数错误，补位已对跑三组舞台。窝升级连续五次明确拒绝后已对齐第 60 秒记失败、第 61 秒继续升棚。五轮跨日回放分别发出 15、7、4、6、7 笔请求，逐轮核对补位、PK 次数及开盒摘要。已修正台主与玩家编号类型不同时的成果收取及概览。表演补位按原包在开场判断一次可用体力，后续按舞台容量和回执推进 |
| [15 牧场家族](shark-plugins/15.md) | 44 个规则控件、任务与商店、免费机会跨包回放 | 返利礼包二需单独授权。券数、对手或树状态无变化时本地结束循环 |

## 本次验证覆盖

03 号番茄活动状态表用八个模拟活动对照 6.2.7 宿主，已核对状态优先级、同状态降序、取消排序和筛选后的统计与空表提示。[番茄状态表回放](shark-plugins/03.md#复现)

11 号戒版活动状态表已修正三列排序。按列连续点击三次分别升序、降序和恢复注册顺序，五行数据的九次 Chromium 排序已与 6.2.7 宿主逐格比对。[戒版状态表](shark-plugins/11.md#状态表排序)

01 和 05 的金币换点券与 VIP 普通化肥已补 22 组双包回放。按两种执行顺序分别比对同日重试、陈旧余额、化肥批量、拒绝后的余数和最终资源。此次助手测试文件 44 项全部通过。[兑换与补肥的逐包差异](SHARK_15_FEATURE_OVERLAP.md#01-和-05-的金币换点券与-vip-普通化肥)

10 号竞技场的两种排名查询新增四组原函数与工作器对跑，专项 33 项通过。已修正自身排名返回数字零时的缓存判断、字符串与数值排名比较、指定 QQ 带空格或前导零时的匹配，以及两项查询的日志。原包请求 60 秒缓存，原宿主恰好在截止时刻读缓存的结果仍待实测。[10 号排名验收](shark-plugins/10.md#复现)

**先前后端全量回归。** 指定 6.2.7 宿主样本后，3336 项全部通过，失败、跳过和取消均为 0。前一次共享工作区全量运行有一项牧场鸟派遣用例失败，该用例单独重跑与最终全量均通过。10 号排名专项 33 项、05 号助手文件 42 项均通过。该文件包含土地评级的十组双包场景。

**此前后端回归。** 指定 6.2.7 宿主样本后，3316 项通过，失败、跳过和取消均为 0。首轮发现三项时光工作轮用例因加工坊提前查询配方而中断。加工坊升级需要已知点券余额，现将该条件提前到配方读取之前。先重跑时光种植与加工坊的 65 项专项，再重新构建后端并跑完全量。该结果覆盖本地模拟的请求与宿主样本，实际宿主休眠及授权回调仍按分项记录验收。

**十五包面板复跑。** 01–15 各自的 Chromium 离线面板脚本均已运行通过。01 和 10 包含 CSV 导出，02 包含切账号后丢弃旧回执，03 和 11 分别核对各自活动面板，07 验证手动装备操作后回读，12 使用 6.2.7 宿主样本核对排序。完整场景和命令见表内各包验收记录。另逐包复核 15 个归档、358 个解包成员、313 份 JSC 和 864 条规则定位。

12 月 9 日后续全量后端回归运行 3243 项，通过 3242 项，跳过 1 项，失败 0 项。指定 6.2.7 宿主样本后，活动渠道与版本文件单独重跑 16 项全部通过。小仙功德簿提示调整后，另跑 05 号与 01/05 跨包用例 52 项，均通过。同步复查原包摘要、358 个成员、864 个规则定位和 313 份 JSC 的函数索引。

**十五包设置保存与恢复。** 通过本地 HTTP 服务读取两个无凭据测试账号的规则，逐键比对 15 份原清单声明的默认值。在首个账号逐包启用，另存灵宝的 7.5 分钟间隔和番茄活动的嵌套规则。后端进程退出后从同一临时 SQLite 库重启，完整配置与重启前相等，第二个账号保持初始配置。这个用例验证设置接口和持久化，游戏操作另见各分项回放。[跨账号和重启用例](../web/backend/test/shark-tomato-settings.test.mjs)

前后端构建通过。2026-12-09 单独运行 Shark 后端用例 1903 项，全部通过，跳过 0 项。共享工作区本次后端全量运行 3171 项，通过 3170 项，失败 0 项，跳过 1 项。随后指定 6.2.7 宿主文件，重跑活动账号渠道与版本文件，16 项全部通过，覆盖先前跳过的宿主初始化映射。时光农地补充字符串阶段样本后，又重跑面板及桌面地块菜单两个文件，17 项全部通过。可在 web/backend 执行 `node --import tsx --test --test-concurrency=6 "test/*.test.mjs"` 复查。调度核对覆盖两版各 110 个关闭分支、已接入活动的排列顺序，以及戒版碎片兑换两张选择列表各自触发和全部清空的情况。测试使用模拟回包和时钟。其中仓库测试固定原 main.jsc 摘要，从包内取出 fruitLock 的函数文本，用同一模拟数据回放并与本地请求轨迹对照。其他回归覆盖空类型跳过合成、孔位回读、科技保留点数相等、面板缓存满 60 秒失效，以及插件入口的配置传递。详见 [离线回归用例](../web/backend/test/shark-plugin-rules.test.mjs)。

项目同时保留 [插件调度入口](../web/backend/src/shark/engine.ts) 与 [原生功能入口](../web/backend/src/workers/nativeSubsystems.ts)。以下各节分别记录已接入的执行器和仍待逐分支验收的部分。宿主重载候选已用固定版本机器码离线验证。完整原宿主进程在系统休眠、请求在途、授权回调与面板事件交错时的行为仍缺少实测轨迹。

<a id="rules-01"></a>

## 1　农•功能[番茄]@0.0.1

**原包说明**　农•功能（单版块插件）：其它功能模块——运输机/种子精华/蜂巢/路边小摊/加工坊/许愿树/订单小屋/兑换/鱼塘/小仙/潜艇/包裹管理/商店统计，各模块独立开关

**本地执行差异与待验项**　已移除插件入口无条件读取农场主页和种子背包的两次请求。原包由各子模块自行判断开关和间隔。运输机、种子精华、蜂巢、鱼塘各有执行流程。另有九个模块经 [农场插件运行时](../web/backend/src/shark/farmPlugin/runtime.ts) 分派，包括潜艇、包裹、商店统计、路边小摊、加工坊、许愿树、订单小屋、兑换和小仙。

SHA-256 `d63e4a25e389091791341ffec494a3b40f0f47c5bc0771ad70b24afde2319855`。[原包main.jsc](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/main.jsc) · [原包panel.vue](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/panel.vue) · [原包rule.vue](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/rule.vue)

**原版可直接辨识的按钮**　刷新、导出当前模块CSV、导出全部CSV、清空统计、执行中/立即执行、立即同步勾选模块、刷新状态、新增配置位、删除末位

**界面调用的宿主方法（静态名称）**　`@createDownload`、`getShopStat`、`shopStatAct`、`getOtherData`、`runOtherModule`、`getOtherCropOptions`、`getFormulaOptions`

**原包执行文件（21）**　`main.jsc`、`src/cropRepo.jsc`、`src/handle.jsc`、`src/model.jsc`、`src/ncApi.jsc`、`src/pkgMgr.jsc`、`src/shopApi.jsc`、`src/shopStat.jsc`、`src/utils.jsc`、`src/farm/bee.jsc`、`src/farm/common.jsc`、`src/farm/exchange.jsc`、`src/farm/fish.jsc`、`src/farm/qt.jsc`、`src/farm/seedFuse.jsc`、`src/farm/square.jsc`、`src/farm/transport.jsc`、`src/farm/wish.jsc`、`src/farm/xiaotan.jsc`、`src/farm/xiaowu.jsc`、`src/farm/xiaoxian.jsc`

|规则项|原始默认值|功能或活动|原包执行文件中的同名标识¹|本地后端同名标识²|
|---|---|---|---|---|
|`enable`|`false`|插件总开关，关闭则主循环退出|未命中|[activityPrograms.js:5](../web/backend/src/shark/activityPrograms.js#L5)、[activitySchedule.ts:125](../web/backend/src/shark/activitySchedule.ts#L125)|
|`enable_stat`|`false`|商店统计子项总开关（其它版块下，与插件总开关同时打开才工作）|`src/shopStat.jsc`|[engine.ts:400](../web/backend/src/shark/engine.ts#L400)、[runtime.ts:63](../web/backend/src/shark/farmPlugin/runtime.ts#L63)|
|`stat_error_alert`|`false`|执行错误爆红预警: true=logger.error爆红 false=只warn安静记录|`src/shopStat.jsc`|[shopStat.ts:40](../web/backend/src/shark/farmPlugin/shopStat.ts#L40)|
|`stat_charm`|`false`|魅力之星: 开关 + 时间点(0~23点)|未命中|未命中|
|`stat_charm_hour`|`1`|魅力之星统计的执行小时|`src/shopStat.jsc`|[shopStat.ts:70](../web/backend/src/shark/farmPlugin/shopStat.ts#L70)|
|`stat_surprise`|`false`|惊喜商城: 开关 + 时间点|未命中|未命中|
|`stat_surprise_hour`|`2`|惊喜商城统计的执行小时|`src/shopStat.jsc`|[shopStat.ts:71](../web/backend/src/shark/farmPlugin/shopStat.ts#L71)|
|`stat_family`|`false`|家族贡献: 开关 + 两个时间点(免费刷新前后都有价值)|未命中|未命中|
|`stat_family_hour_1`|`3`|家族贡献统计的第 1 个执行小时|`src/shopStat.jsc`|[shopStat.ts:72](../web/backend/src/shark/farmPlugin/shopStat.ts#L72)|
|`stat_family_hour_2`|`13`|家族贡献统计的第 2 个执行小时|`src/shopStat.jsc`|[shopStat.ts:72](../web/backend/src/shark/farmPlugin/shopStat.ts#L72)|
|`stat_fish`|`false`|捕鱼补偿: 开关 + 时间点|未命中|未命中|
|`stat_fish_hour`|`4`|捕鱼补偿统计的执行小时|`src/shopStat.jsc`|[shopStat.ts:73](../web/backend/src/shark/farmPlugin/shopStat.ts#L73)|
|`stat_mbfamily`|`false`|手农家族: 开关 + 时间点(货架与电脑端独立)|未命中|未命中|
|`stat_mbfamily_hour`|`5`|手农家族统计的执行小时|`src/shopStat.jsc`|[shopStat.ts:74](../web/backend/src/shark/farmPlugin/shopStat.ts#L74)|
|`stat_seed`|`false`|种子精华: 开关 + 时间点|未命中|未命中|
|`stat_seed_hour`|`6`|种子精华统计的执行小时|`src/shopStat.jsc`|[shopStat.ts:75](../web/backend/src/shark/farmPlugin/shopStat.ts#L75)|
|`stat_pasture`|`false`|牧场九宫格: 开关 + 时间点(只查询不签到翻格)|未命中|未命中|
|`stat_pasture_hour`|`7`|牧场九宫格统计的执行小时|`src/shopStat.jsc`|[shopStat.ts:76](../web/backend/src/shark/farmPlugin/shopStat.ts#L76)|
|`stat_pfamtask`|`false`|牧场家族任务: 开关 + 时间点(只查询任务进度, 不领取奖励)|未命中|未命中|
|`stat_pfamtask_hour`|`8`|牧场家族任务统计的执行小时|`src/shopStat.jsc`|[shopStat.ts:77](../web/backend/src/shark/farmPlugin/shopStat.ts#L77)|
|`stat_wishstar`|`false`|许愿星: 开关 + 时间点(只查询礼物池, 不许愿/不摘星)|未命中|未命中|
|`stat_wishstar_hour`|`9`|========== 其它 - 包裹管理 ==========|`src/shopStat.jsc`|[shopStat.ts:78](../web/backend/src/shark/farmPlugin/shopStat.ts#L78)|
|`pkg_auto_open`|`false`|自动开启勾选包裹（按间隔查询，数量>0全部打开）|`src/pkgMgr.jsc`|[engine.ts:400](../web/backend/src/shark/engine.ts#L400)、[pkgMgr.ts:95](../web/backend/src/shark/farmPlugin/pkgMgr.ts#L95)|
|`pkg_interval_hour`|`24`|自动开启间隔（小时，默认24小时；旧字段pkg_interval分钟自动换算）|`main.jsc`、`src/pkgMgr.jsc`|[engine.ts:136](../web/backend/src/shark/engine.ts#L136)、[pkgMgr.ts:87](../web/backend/src/shark/farmPlugin/pkgMgr.ts#L87)|
|`pkg_ids`|`[171,31,105]`|勾选要自动打开的包裹ID（105=神兽材料随机包 171=应龙包裹 31=铂金红包） [原文](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/shark.json5#L45)|`src/pkgMgr.jsc`|[engine.ts:141](../web/backend/src/shark/engine.ts#L141)、[pkgMgr.ts:41](../web/backend/src/shark/farmPlugin/pkgMgr.ts#L41)|
|`enable_transport`|`false`|运输机子项总开关|`src/farm/transport.jsc`|[engine.ts:356](../web/backend/src/shark/engine.ts#L356)、[transport.ts:77](../web/backend/src/shark/transport.ts#L77)|
|`om_interval`|`10`|扫描间隔（分钟）|`src/farm/transport.jsc`|[transport.ts:79](../web/backend/src/shark/transport.ts#L79)|
|`om_type`|`[-1]`|提交订单级别（-1全部 102固定-栗子 104固定-金桔 1村级..7世界级）|`src/farm/transport.jsc`|[transport.ts:133](../web/backend/src/shark/transport.ts#L133)|
|`om_currency`|`[-1]`|提交订单奖励类型（-1全部 30经验 6金币 39点券）|`src/farm/transport.jsc`|[transport.ts:134](../web/backend/src/shark/transport.ts#L134)|
|`om_fixedlimit`|`false`|固定订单每日仅提交一次|`src/farm/transport.jsc`|[transport.ts:158](../web/backend/src/shark/transport.ts#L158)|
|`om_refresh_enough`|`false`|不满足提交条件时免费刷新订单|`src/farm/transport.jsc`|[transport.ts:170](../web/backend/src/shark/transport.ts#L170)|
|`om_refresh_material`|`false`|材料不足时也免费刷新订单|`src/farm/transport.jsc`|[transport.ts:170](../web/backend/src/shark/transport.ts#L170)、[farmFuncSuite.ts:60](../web/backend/src/workers/modules/farmFuncSuite.ts#L60)|
|`om_freecd`|`false`|使用免费刷新卡（抵扣订单等待时间）|`src/farm/transport.jsc`|[transport.ts:176](../web/backend/src/shark/transport.ts#L176)、[farmFuncSuite.ts:61](../web/backend/src/workers/modules/farmFuncSuite.ts#L61)|
|`om_freecd_last`|`true`|免费刷新卡仅对最后一个订单使用|`src/farm/transport.jsc`|[transport.ts:177](../web/backend/src/shark/transport.ts#L177)、[farmFuncSuite.ts:61](../web/backend/src/workers/modules/farmFuncSuite.ts#L61)|
|`enable_sfm`|`false`|种子精华子项总开关|`src/farm/seedFuse.jsc`|[engine.ts:367](../web/backend/src/shark/engine.ts#L367)、[seedEssence.ts:54](../web/backend/src/shark/seedEssence.ts#L54)|
|`sfm_interval`|`30`|扫描间隔（分钟）|`src/farm/seedFuse.jsc`|[seedEssence.ts:56](../web/backend/src/shark/seedEssence.ts#L56)|
|`sfm_essence_sale`|`1000000`|保留多少精华，其余自动售出|`src/farm/seedFuse.jsc`|[seedEssence.ts:140](../web/backend/src/shark/seedEssence.ts#L140)、[farmFuncSuite.ts:71](../web/backend/src/workers/modules/farmFuncSuite.ts#L71)|
|`sfm_seed_exceeded`|`10`|未指定种子时：只提取数量超过该值的种子|`src/farm/seedFuse.jsc`|[seedEssence.ts:132](../web/backend/src/shark/seedEssence.ts#L132)、[farmFuncSuite.ts:71](../web/backend/src/workers/modules/farmFuncSuite.ts#L71)|
|`sfm_seed_select`|`""`|指定要提取的种子（名称或ID，任意符号分隔）|`src/farm/seedFuse.jsc`|[seedEssence.ts:128](../web/backend/src/shark/seedEssence.ts#L128)、[farmFuncSuite.ts:70](../web/backend/src/workers/modules/farmFuncSuite.ts#L70)|
|`enable_bee`|`false`|蜂巢子项总开关|`src/farm/bee.jsc`|[engine.ts:378](../web/backend/src/shark/engine.ts#L378)、[hive.ts:42](../web/backend/src/shark/hive.ts#L42)|
|`hive_interval`|`10`|扫描间隔（分钟）|`src/farm/bee.jsc`|[hive.ts:44](../web/backend/src/shark/hive.ts#L44)|
|`hive_auto`|`true`|自动派出和收取蜜蜂|`src/farm/bee.jsc`|[hive.ts:99](../web/backend/src/shark/hive.ts#L99)、[farmFuncSuite.ts:81](../web/backend/src/workers/modules/farmFuncSuite.ts#L81)|
|`hive_pollen_use`|`false`|自动喂食花粉加速休息|`src/farm/bee.jsc`|[hive.ts:108](../web/backend/src/shark/hive.ts#L108)、[farmFuncSuite.ts:82](../web/backend/src/workers/modules/farmFuncSuite.ts#L82)|
|`hive_money_use`|`false`|花粉不足时用金币加速休息|`src/farm/bee.jsc`|[hive.ts:112](../web/backend/src/shark/hive.ts#L112)、[farmFuncSuite.ts:81](../web/backend/src/workers/modules/farmFuncSuite.ts#L81)|
|`hive_honey_sell`|`0`|蜂蜜处理 0保留 1出售(40点券/蜂蜜) 2升级蜜蜂(优先最低级)|`src/farm/bee.jsc`|[hive.ts:119](../web/backend/src/shark/hive.ts#L119)、[farmFuncSuite.ts:82](../web/backend/src/workers/modules/farmFuncSuite.ts#L82)|
|`hive_upgrade`|`0`|自动升级蜂巢目标等级（0=不升级）|`src/farm/bee.jsc`|[hive.ts:158](../web/backend/src/shark/hive.ts#L158)、[farmFuncSuite.ts:83](../web/backend/src/workers/modules/farmFuncSuite.ts#L83)|
|`enable_xiaotan`|`false`|路边小摊子项总开关|`src/farm/xiaotan.jsc`|[engine.ts:400](../web/backend/src/shark/engine.ts#L400)、[xiaotan.ts:54](../web/backend/src/shark/farmPlugin/xiaotan.ts#L54)|
|`tsm_interval`|`10`|扫描间隔（分钟）|`src/farm/xiaotan.jsc`|[xiaotan.ts:59](../web/backend/src/shark/farmPlugin/xiaotan.ts#L59)|
|`tsm_upgrade`|`true`|自动升级小摊|`src/farm/xiaotan.jsc`|[xiaotan.ts:159](../web/backend/src/shark/farmPlugin/xiaotan.ts#L159)|
|`tsm_shelf_unlock`|`true`|自动解锁货架|`src/farm/xiaotan.jsc`|[xiaotan.ts:182](../web/backend/src/shark/farmPlugin/xiaotan.ts#L182)|
|`tsm_shelf_level`|`true`|自动升级货架|`src/farm/xiaotan.jsc`|[xiaotan.ts:201](../web/backend/src/shark/farmPlugin/xiaotan.ts#L201)|
|`tsm_shelf_stage`|`true`|货架满级后自动提升品质|`src/farm/xiaotan.jsc`|[xiaotan.ts:229](../web/backend/src/shark/farmPlugin/xiaotan.ts#L229)|
|`tsm_advertise`|`true`|自动打广告|`src/farm/xiaotan.jsc`|[xiaotan.ts:266](../web/backend/src/shark/farmPlugin/xiaotan.ts#L266)|
|`tsm_up_crop`|`[]`|自动上架的果实ID（999990=加工坊材料 999991=运输机材料）|`src/farm/xiaotan.jsc`|[xiaotan.ts:138](../web/backend/src/shark/farmPlugin/xiaotan.ts#L138)|
|`tsm_up_price`|`2`|出售单价 1最小 2最大|`src/farm/xiaotan.jsc`|[xiaotan.ts:142](../web/backend/src/shark/farmPlugin/xiaotan.ts#L142)|
|`tsm_up_type`|`2`|出售币种 1金币 2点券|`src/farm/xiaotan.jsc`|[xiaotan.ts:143](../web/backend/src/shark/farmPlugin/xiaotan.ts#L143)|
|`tsm_npc`|`2`|提交NPC需求 0不提交 1换金币 2换点券|`src/farm/xiaotan.jsc`|[xiaotan.ts:325](../web/backend/src/shark/farmPlugin/xiaotan.ts#L325)|
|`tsm_npc_way`|`0`|果实不足时 0不提交 1提交一颗|`src/farm/xiaotan.jsc`|[xiaotan.ts:343](../web/backend/src/shark/farmPlugin/xiaotan.ts#L343)|
|`tsm_buy`|`[]`|自动购买 1好友摊 2陌生人摊|`src/farm/xiaotan.jsc`|[xiaotan.ts:377](../web/backend/src/shark/farmPlugin/xiaotan.ts#L377)|
|`tsm_buy_friend`|`""`|仅从指定QQ号好友购买（逗号分隔，空=全部）|`src/farm/xiaotan.jsc`|[xiaotan.ts:420](../web/backend/src/shark/farmPlugin/xiaotan.ts#L420)|
|`tsm_buy_crop`|`[]`|购买的果实ID（空=默认运输机+加工坊材料）|`src/farm/xiaotan.jsc`|[xiaotan.ts:139](../web/backend/src/shark/farmPlugin/xiaotan.ts#L139)|
|`tsm_buy_num`|`60`|在售数量少于该值不购买（10-60）|`src/farm/xiaotan.jsc`|[xiaotan.ts:380](../web/backend/src/shark/farmPlugin/xiaotan.ts#L380)|
|`tsm_buy_type`|`[]`|购买支付币种 1金币 2点券（空=不限）|`src/farm/xiaotan.jsc`|[xiaotan.ts:381](../web/backend/src/shark/farmPlugin/xiaotan.ts#L381)|
|`enable_sm`|`false`|加工坊子项总开关|`src/farm/square.jsc`|[engine.ts:400](../web/backend/src/shark/engine.ts#L400)、[runtime.ts:167](../web/backend/src/shark/farmPlugin/runtime.ts#L167)|
|`sm_interval`|`10`|扫描间隔（分钟）|`src/farm/square.jsc`|[square.ts:16](../web/backend/src/shark/farmPlugin/square.ts#L16)|
|`sm_upgrade`|`true`|自动升级加工坊（消耗点券）|`src/farm/square.jsc`|[square.ts:130](../web/backend/src/shark/farmPlugin/square.ts#L130)|
|`sm_unlock`|`true`|自动解锁配方（等级达到、点券充足时）|`src/farm/square.jsc`|[square.ts:165](../web/backend/src/shark/farmPlugin/square.ts#L165)|
|`sm_present`|`false`|自动赠送好友工作次数（每日10次）|`src/farm/square.jsc`|[square.ts:191](../web/backend/src/shark/farmPlugin/square.ts#L191)|
|`sm_friend`|`""`|指定赠送好友QQ号（逗号分隔，空=随机好友）|`src/farm/square.jsc`|[square.ts:345](../web/backend/src/shark/farmPlugin/square.ts#L345)|
|`sm_sale`|`-1`|每种产品保留数量（超出自动售出换点券；-1=不出售）|`src/farm/square.jsc`|[square.ts:214](../web/backend/src/shark/farmPlugin/square.ts#L214)|
|`sm_formula`|`[]`|指定加工产品（999993库存<N 999990库存<3 999991运输机缺料 999992最赚点券 999994库存|`src/farm/square.jsc`|[square.ts:261](../web/backend/src/shark/farmPlugin/square.ts#L261)|
|`sm_formula_quantity`|`0`|999993 模式下的库存阈值N|`src/farm/square.jsc`|[square.ts:268](../web/backend/src/shark/farmPlugin/square.ts#L268)|
|`sm_freecd`|`false`|使用免费加速卡|`src/farm/square.jsc`|[square.ts:99](../web/backend/src/shark/farmPlugin/square.ts#L99)|
|`enable_wish`|`false`|许愿树子项总开关|`src/farm/wish.jsc`|[engine.ts:400](../web/backend/src/shark/engine.ts#L400)、[wish.ts:10](../web/backend/src/shark/farmPlugin/wish.ts#L10)|
|`wish_interval`|`30`|扫描间隔（分钟）|`src/farm/wish.jsc`|[wish.ts:15](../web/backend/src/shark/farmPlugin/wish.ts#L15)|
|`wish_helpfriend`|`false`|帮好友祝福（每日12次）|`src/farm/wish.jsc`|[wish.ts:39](../web/backend/src/shark/farmPlugin/wish.ts#L39)|
|`wish_list`|`[]`|许愿物品（"type,itemId"串数组，如"39,1"点券"37,2173"三色精华；空=不自动许愿）|`src/farm/wish.jsc`|[wish.ts:100](../web/backend/src/shark/farmPlugin/wish.ts#L100)|
|`wish_magicwand`|`false`|使用魔法棒一键摘星（星星未满10颗且有魔法棒时）|`src/farm/wish.jsc`|[wish.ts:160](../web/backend/src/shark/farmPlugin/wish.ts#L160)|
|`wish_vstar`|`0`|使用许愿星（0=不使用 1=自动升阶(星阶<15) 2=许愿池抽奖(每日3次)）|`src/farm/wish.jsc`|[wish.ts:194](../web/backend/src/shark/farmPlugin/wish.ts#L194)|
|`enable_xiaowu`|`false`|订单小屋子项总开关|`src/farm/xiaowu.jsc`|[engine.ts:400](../web/backend/src/shark/engine.ts#L400)、[xiaowu.ts:10](../web/backend/src/shark/farmPlugin/xiaowu.ts#L10)|
|`xiaowu_interval`|`30`|扫描间隔（分钟）|`src/farm/xiaowu.jsc`|[xiaowu.ts:15](../web/backend/src/shark/farmPlugin/xiaowu.ts#L15)|
|`xiaowu_orders`|`[]`|勾选提交的订单奖励类型（空=全部，1=钻石订单）|`src/farm/xiaowu.jsc`|[xiaowu.ts:40](../web/backend/src/shark/farmPlugin/xiaowu.ts#L40)|
|`xiaowu_refresh`|`false`|订单超过3天且无钻石订单时自动刷新|`src/farm/xiaowu.jsc`|[xiaowu.ts:70](../web/backend/src/shark/farmPlugin/xiaowu.ts#L70)|
|`enable_exchange`|`false`|兑换子项总开关|`src/farm/exchange.jsc`|[engine.ts:400](../web/backend/src/shark/engine.ts#L400)、[exchange.ts:12](../web/backend/src/shark/farmPlugin/exchange.ts#L12)|
|`exchange_interval`|`60`|扫描间隔（分钟）|`src/farm/exchange.jsc`|[exchange.ts:17](../web/backend/src/shark/farmPlugin/exchange.ts#L17)|
|`exchangeCoupon`|`0`|金币换点券档位chgid（0=不兑换）|`src/farm/exchange.jsc`|[exchange.ts:38](../web/backend/src/shark/farmPlugin/exchange.ts#L38)|
|`exchangeFertilizer`|`false`|VIP兑换普通化肥（背包补到99999，需农场VIP）|`src/farm/exchange.jsc`|[exchange.ts:54](../web/backend/src/shark/farmPlugin/exchange.ts#L54)|
|`coupon_exchange_fertilizer_20`|`false`|每日点券商城化肥包x20|`src/farm/exchange.jsc`|[exchange.ts:221](../web/backend/src/shark/farmPlugin/exchange.ts#L221)|
|`coupon_exchange_yushi_20`|`false`|每日点券商城鱼食包x20|未命中|[exchange.ts:227](../web/backend/src/shark/farmPlugin/exchange.ts#L227)|
|`copperLuckyBags`|`false`|自动开铜福袋|`src/farm/exchange.jsc`|[exchange.ts:105](../web/backend/src/shark/farmPlugin/exchange.ts#L105)|
|`silverLuckyBag`|`false`|自动开银福袋|`src/farm/exchange.jsc`|[exchange.ts:105](../web/backend/src/shark/farmPlugin/exchange.ts#L105)|
|`goldenLuckyBag`|`false`|自动开金福袋|`src/farm/exchange.jsc`|[exchange.ts:105](../web/backend/src/shark/farmPlugin/exchange.ts#L105)|
|`landRating`|`false`|每日领取土地评级奖励|`src/farm/exchange.jsc`|[exchange.ts:132](../web/backend/src/shark/farmPlugin/exchange.ts#L132)|
|`buyu_buy`|`[]`|捕鱼商店自动兑换（"itemtype,itemId"串数组，用贝壳）|`src/farm/exchange.jsc`|[exchange.ts:146](../web/backend/src/shark/farmPlugin/exchange.ts#L146)|
|`enable_fish`|`false`|鱼塘子项总开关|`src/farm/fish.jsc`|[engine.ts:389](../web/backend/src/shark/engine.ts#L389)、[fish.ts:80](../web/backend/src/shark/fish.ts#L80)|
|`fish_interval`|`60`|扫描间隔（分钟）|`src/farm/fish.jsc`|[fish.ts:82](../web/backend/src/shark/fish.ts#L82)|
|`fish_feed`|`0`|放养鱼苗（0=不放养 99999=订单小屋缺鱼优先 其它=指定鱼id 2/4/5...225）|`src/farm/fish.jsc`|[fish.ts:147](../web/backend/src/shark/fish.ts#L147)|
|`bagfish_first`|`[]`|1=优先放养背包鱼苗 2=不放养稀有鱼苗|`src/farm/fish.jsc`|[fish.ts:133](../web/backend/src/shark/fish.ts#L133)|
|`fishFood`|`0`|每阶段自动使用的鱼食fId（1普通/2高级/3超级/5-7点券鱼食，0=不使用）|`src/farm/fish.jsc`|[fish.ts:134](../web/backend/src/shark/fish.ts#L134)、[farmFuncSuite.ts:371](../web/backend/src/workers/modules/farmFuncSuite.ts#L371)|
|`xyfish_pair`|`[]`|参与配对的阶段（3=成熟期 4=收获期）|`src/farm/fish.jsc`|[fish.ts:181](../web/backend/src/shark/fish.ts#L181)|
|`fish_sell`|`false`|自动出售仓库成鱼|`src/farm/fish.jsc`|[fish.ts:165](../web/backend/src/shark/fish.ts#L165)|
|`mussel_hungry`|`[]`|1=珍珠蚌自动喂食/治疗 285=蚌食不足自动购买普通蚌食|`src/farm/fish.jsc`|[fish.ts:339](../web/backend/src/shark/fish.ts#L339)|
|`shop_exchange`|`[]`|珍珠商店兑换（1星座鱼全部 2升级鱼塘鱼苗 3白/4红/5黄营养液 或指定星座碎片id 192-203）|`src/farm/fish.jsc`|[fish.ts:302](../web/backend/src/shark/fish.ts#L302)|
|`piece_compose`|`false`|鱼苗碎片自动合成|`src/farm/fish.jsc`|[fish.ts:355](../web/backend/src/shark/fish.ts#L355)、[farmFuncSuite.ts:372](../web/backend/src/workers/modules/farmFuncSuite.ts#L372)|
|`enable_xiaoxian`|`false`|小仙子项总开关|`src/farm/xiaoxian.jsc`|[engine.ts:400](../web/backend/src/shark/engine.ts#L400)、[xiaoxian.ts:11](../web/backend/src/shark/farmPlugin/xiaoxian.ts#L11)|
|`xiaoxian_interval`|`30`|扫描间隔（分钟）|`src/farm/xiaoxian.jsc`|[farmHelperImmortals.ts:51](../web/backend/src/shark/farmHelperImmortals.ts#L51)、[xiaoxian.ts:16](../web/backend/src/shark/farmPlugin/xiaoxian.ts#L16)|
|`getMoney`|`false`|收取供奉金币|`src/farm/xiaoxian.jsc`|[xiaoxian.ts:37](../web/backend/src/shark/farmPlugin/xiaoxian.ts#L37)|
|`gongFdelect`|`[]`|供奉小仙类型（1小仙女 2土地公 3财神爷 4仙皇，每日供奉一轮好友的对应小仙）|`src/farm/xiaoxian.jsc`|[xiaoxian.ts:48](../web/backend/src/shark/farmPlugin/xiaoxian.ts#L48)|
|`xiaoxian_addfris`|`[]`|自动添加好友（按对方守护小仙类型：1小仙女 2土地公 3财神爷 4仙皇 5无条件）|`src/farm/xiaoxian.jsc`|[xiaoxian.ts:58](../web/backend/src/shark/farmPlugin/xiaoxian.ts#L58)|
|`enable_qt`|`false`|潜艇子项总开关|`src/farm/qt.jsc`|[engine.ts:400](../web/backend/src/shark/engine.ts#L400)、[qt.ts:11](../web/backend/src/shark/farmPlugin/qt.ts#L11)|
|`qt_interval`|`30`|扫描间隔（分钟）|`src/farm/qt.jsc`|[qt.ts:16](../web/backend/src/shark/farmPlugin/qt.ts#L16)|
|`freeWrench`|`true`|使用免费扳手开油桶|`src/farm/qt.jsc`|[qt.ts:172](../web/backend/src/shark/farmPlugin/qt.ts#L172)、[submarineAuto.ts:279](../web/backend/src/workers/modules/submarineAuto.ts#L279)|
|`wrench`|`false`|使用付费扳手开油桶|`src/farm/qt.jsc`|[qt.ts:172](../web/backend/src/shark/farmPlugin/qt.ts#L172)、[submarineAuto.ts:970](../web/backend/src/workers/modules/submarineAuto.ts#L970)|
|`wrenchLimit`|`9999`|付费扳手保留数量|`src/farm/qt.jsc`|[qt.ts:173](../web/backend/src/shark/farmPlugin/qt.ts#L173)|
|`orderEnable`|`false`|探险订单开关|`src/farm/qt.jsc`|[qt.ts:56](../web/backend/src/shark/farmPlugin/qt.ts#L56)|
|`orderMoneyLimit`|`0`|金币至少N才交单|`src/farm/qt.jsc`|[qt.ts:74](../web/backend/src/shark/farmPlugin/qt.ts#L74)|
|`orderExpLimit`|`0`|经验至少N才交单|`src/farm/qt.jsc`|[qt.ts:75](../web/backend/src/shark/farmPlugin/qt.ts#L75)|
|`orderItemLimit`|`0`|矿物至少N种才交单|`src/farm/qt.jsc`|[qt.ts:76](../web/backend/src/shark/farmPlugin/qt.ts#L76)|
|`orderOreTopN`|`0`|库存前N种矿物的单矿订单才交单（0=不限）|`src/farm/qt.jsc`|[qt.ts:66](../web/backend/src/shark/farmPlugin/qt.ts#L66)|
|`sendEnable`|`false`|潜艇派遣开关|`src/farm/qt.jsc`|[qt.ts:211](../web/backend/src/shark/farmPlugin/qt.ts#L211)|
|`submarines`|`[{"index":0,"areaid":0}]`|派遣配置位（index 0=自动选最深潜艇 areaid 0=自动选海域） [原文](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/shark.json5#L163)|`src/farm/qt.jsc`|[qt.ts:51](../web/backend/src/shark/farmPlugin/qt.ts#L51)、[submarineAuto.ts:549](../web/backend/src/workers/modules/submarineAuto.ts#L549)|
|`upgradeEnable`|`false`|潜艇升级开关|`src/farm/qt.jsc`|[qt.ts:133](../web/backend/src/shark/farmPlugin/qt.ts#L133)|
|`upgradeSubmarine`|`{"index":0,"targetLevel":0,"type":0}`|index=潜艇序号 type=加点1坚固2武装3闪避4幸运5深度 [原文](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/shark.json5#L165)|`src/farm/qt.jsc`|[engine.ts:147](../web/backend/src/shark/engine.ts#L147)、[qt.ts:132](../web/backend/src/shark/farmPlugin/qt.ts#L132)|
|`shopEnable`|`false`|潜艇商店开关（每12小时一轮）|`src/farm/qt.jsc`|[qt.ts:93](../web/backend/src/shark/farmPlugin/qt.ts#L93)|
|`shopItemIds`|`[]`|商店购买道具itemId清单（1571-1574零件/1551-1555碎片/274-276营养液/1575-1578晶|`src/farm/qt.jsc`|[qt.ts:93](../web/backend/src/shark/farmPlugin/qt.ts#L93)|

<a id="rules-02"></a>

## 2　农•时光[番茄]@0.0.1

**原包说明**　时光农场：时光土地自动化（种植/收获/秒熟/铲除）/阶段·间隔施肥/时光庭院/节气控分/偷节气种子，各动作独立开关

**本地执行差异与待验项**　插件入口委托 runTimeFarm。节气控分、技能与偷种另有调度入口，单次手动运行无法覆盖整天的时序。

SHA-256 `cff010185c25a137dcf136d6b748abe4d8f1dd08f462817f51d66f859ce29a2b`。[原包main.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/main.jsc) · [原包panel.vue](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/panel.vue) · [原包rule.vue](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/rule.vue)

**原版可直接辨识的按钮**　刷新数据、一键秒熟、一键收获、一键铲除、秒熟、铲除、立即执行、查询、恢复方案默认

**界面调用的宿主方法（静态名称）**　`findCropId`

**原包执行文件（7）**　`main.jsc`、`src/handle.jsc`、`src/model.jsc`、`src/ncApi.jsc`、`src/plantEngine.jsc`、`src/stealSeeds.jsc`、`src/utils.jsc`

|规则项|原始默认值|功能或活动|原包执行文件中的同名标识¹|本地后端同名标识²|
|---|---|---|---|---|
|`enable`|`false`|插件总开关，关闭则主循环退出 [原文](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/shark.json5#L18)|未命中|[activityPrograms.js:5](../web/backend/src/shark/activityPrograms.js#L5)、[activitySchedule.ts:125](../web/backend/src/shark/activitySchedule.ts#L125)|
|`enable_time`|`false`|时光农场大版块总开关（时光引擎及全部扩展功能） [原文](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/shark.json5#L21)|`main.jsc`、`src/plantEngine.jsc`|[engine.ts:122](../web/backend/src/shark/engine.ts#L122)、[jieqiSkills.ts:57](../web/backend/src/shark/jieqiSkills.ts#L57)|
|`time_interval`|`5`|兜底扫描间隔（分钟）：无生长期作物（或开启秒熟）时按此间隔扫描；有作物时按成熟/阶段边界唤醒 [原文](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/shark.json5#L22)|`main.jsc`、`src/plantEngine.jsc`|[engine.ts:322](../web/backend/src/shark/engine.ts#L322)、[timeFarm.ts:402](../web/backend/src/shark/timeFarm.ts#L402)|
|`enable_time_plant`|`true`|已固化：总开关开启后空地即自动播种时光种子 [原文](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/shark.json5#L23)|`src/plantEngine.jsc`|[timeFarm.ts:676](../web/backend/src/shark/timeFarm.ts#L676)|
|`time_planting_rules`|`""`|指定种植：1-6=#1&#124;7-10=6085（#1=背包内时光种子） [原文](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/shark.json5#L24)|`src/plantEngine.jsc`|[timeFarm.ts:709](../web/backend/src/shark/timeFarm.ts#L709)|
|`time_scheme`|`"3"`|时光种植方案：#1时光种子 #2节气 #3时光种子&节气 #4起沿用经典农场方案 [原文](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/shark.json5#L25)|`src/plantEngine.jsc`|[engine.ts:150](../web/backend/src/shark/engine.ts#L150)、[timeFarm.ts:721](../web/backend/src/shark/timeFarm.ts#L721)|
|`time_scheme_v2`|`true`|方案编号标记v2（旧规则缺此字段时自动迁移一次） [原文](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/shark.json5#L26)|`src/plantEngine.jsc`|[timeFarmSeeds.ts:25](../web/backend/src/shark/timeFarmSeeds.ts#L25)|
|`time_scheme_v3`|`true`|方案编号标记v3 [原文](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/shark.json5#L27)|`src/plantEngine.jsc`|[timeFarmSeeds.ts:29](../web/backend/src/shark/timeFarmSeeds.ts#L29)|
|`time_scheme_v4`|`true`|方案编号标记v4（新增#3时光种子&节气，原#3起顺延一位） [原文](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/shark.json5#L28)|`src/plantEngine.jsc`|[timeFarmSeeds.ts:30](../web/backend/src/shark/timeFarmSeeds.ts#L30)|
|`time_default_seed`|`0`|兜底种子ID（0=不使用）：指定种植/方案都没匹配到时自动购入并种植 [原文](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/shark.json5#L29)|`src/plantEngine.jsc`|[timeFarm.ts:663](../web/backend/src/shark/timeFarm.ts#L663)|
|`auto_buy_time_seed`|`true`|播种前按空地缺口自动从时光商店银币购买（缺多少买多少） [原文](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/shark.json5#L30)|`src/plantEngine.jsc`|[timeFarm.ts:508](../web/backend/src/shark/timeFarm.ts#L508)|
|`time_auto_ripen`|`false`|秒熟时光作物（开启且下项选了有机肥才会执行） [原文](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/shark.json5#L31)|`src/plantEngine.jsc`|[timeFarmFertilizer.ts:54](../web/backend/src/shark/timeFarmFertilizer.ts#L54)|
|`time_ripen_tool`|`null`|秒熟化肥类型（须选择有机肥，未选则不秒熟） [原文](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/shark.json5#L32)|`src/plantEngine.jsc`|[timeFarm.ts:429](../web/backend/src/shark/timeFarm.ts#L429)、[timeFarmFertilizer.ts:54](../web/backend/src/shark/timeFarmFertilizer.ts#L54)|
|`time_auto_dig`|`false`|自动铲除已过期的节气时光作物（枯萎作物始终自动铲除以腾地补种） [原文](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/shark.json5#L33)|`src/plantEngine.jsc`|[timeFarm.ts:567](../web/backend/src/shark/timeFarm.ts#L567)|
|`autoBuySeeds`|`false`|经典方案（#4~#15）种子不足时自动购买（消耗金币/点券） [原文](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/shark.json5#L34)|`src/plantEngine.jsc`|[landPlant.ts:372](../web/backend/src/shark/landPlant.ts#L372)、[timeFarm.ts:706](../web/backend/src/shark/timeFarm.ts#L706)|
|`time_fertilizeMode`|`"stage"`|时光施肥模式 stage=按阶段 time=按时间间隔 seed=按种子ID（cgi_farm_time_space act=fertilize） [原文](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/shark.json5#L37)|`src/plantEngine.jsc`|[timeFarmFertilizer.ts:72](../web/backend/src/shark/timeFarmFertilizer.ts#L72)|
|`time_fertilize_seed_ids`|`""`|时光按种子ID施肥：种子ID逗号分隔，时光土地上有这些种子就按阶段规则施肥 [原文](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/shark.json5#L38)|`src/plantEngine.jsc`|[timeFarmFertilizer.ts:88](../web/backend/src/shark/timeFarmFertilizer.ts#L88)|
|`time_fertilizeInterval`|`30`|时光间隔模式：两次施肥最小间隔（分钟） [原文](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/shark.json5#L39)|`src/plantEngine.jsc`|[timeFarmFertilizer.ts:73](../web/backend/src/shark/timeFarmFertilizer.ts#L73)|
|`time_fertilizeToolId`|`null`|时光间隔模式所用化肥ID [原文](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/shark.json5#L40)|`src/plantEngine.jsc`|[timeFarmFertilizer.ts:72](../web/backend/src/shark/timeFarmFertilizer.ts#L72)|
|`time_toolId`|`null`|时光阶段模式默认化肥（未配置对应阶段时使用） [原文](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/shark.json5#L41)|`src/plantEngine.jsc`|[timeFarmFertilizer.ts:90](../web/backend/src/shark/timeFarmFertilizer.ts#L90)|
|`time_toolId_0_0`|`null`|时光施肥矩阵，季索引 0、阶段索引 0 对应的肥料 ID（均从 0 开始）|未命中|未命中|
|`time_toolId_0_1`|`null`|时光施肥矩阵，季索引 0、阶段索引 1 对应的肥料 ID（均从 0 开始）|未命中|未命中|
|`time_toolId_0_2`|`null`|时光施肥矩阵，季索引 0、阶段索引 2 对应的肥料 ID（均从 0 开始）|未命中|未命中|
|`time_toolId_0_3`|`null`|时光施肥矩阵，季索引 0、阶段索引 3 对应的肥料 ID（均从 0 开始）|未命中|未命中|
|`time_toolId_0_4`|`null`|时光施肥矩阵，季索引 0、阶段索引 4 对应的肥料 ID（均从 0 开始）|未命中|未命中|
|`time_toolId_1_0`|`null`|时光施肥矩阵，季索引 1、阶段索引 0 对应的肥料 ID（均从 0 开始）|未命中|未命中|
|`time_toolId_1_1`|`null`|时光施肥矩阵，季索引 1、阶段索引 1 对应的肥料 ID（均从 0 开始）|未命中|未命中|
|`time_toolId_1_2`|`null`|时光施肥矩阵，季索引 1、阶段索引 2 对应的肥料 ID（均从 0 开始）|未命中|未命中|
|`time_toolId_1_3`|`null`|时光施肥矩阵，季索引 1、阶段索引 3 对应的肥料 ID（均从 0 开始）|未命中|未命中|
|`time_toolId_1_4`|`null`|时光施肥矩阵，季索引 1、阶段索引 4 对应的肥料 ID（均从 0 开始）|未命中|未命中|
|`getJieQiSeed`|`true`|自动领取当期节气种子（act=10） [原文](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/shark.json5#L47)|`src/plantEngine.jsc`|[landPlant.ts:318](../web/backend/src/shark/landPlant.ts#L318)、[timeFarm.ts:531](../web/backend/src/shark/timeFarm.ts#L531)|
|`purchaseJieQi`|`false`|星钻购买节气种子总开关（手动开启+设置数量才会买） [原文](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/shark.json5#L48)|`src/plantEngine.jsc`|[landPlant.ts:329](../web/backend/src/shark/landPlant.ts#L329)、[timeFarm.ts:541](../web/backend/src/shark/timeFarm.ts#L541)|
|`purchaseJieQiNums`|`[0,0,0,0]`|本轮4种节气种子各自购买数量（每种上限30，0=不买；保存规则后按已购数补差买齐） [原文](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/shark.json5#L49)|`src/plantEngine.jsc`|[timeFarm.ts:782](../web/backend/src/shark/timeFarm.ts#L782)|
|`auto_sell_rice`|`true`|自动出售水稻（ID6085，每天0点后卖一次仓库未锁定部分，银币结算） [原文](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/shark.json5#L52)|`src/plantEngine.jsc`|[timeFarm.ts:543](../web/backend/src/shark/timeFarm.ts#L543)|
|`auto_answer_npc`|`true`|自动应答NPC问答（每天12点后一答，答错次日换选项，周题历史跨天累计） [原文](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/shark.json5#L53)|`src/plantEngine.jsc`|[timeFarm.ts:547](../web/backend/src/shark/timeFarm.ts#L547)|
|`auto_claim_task`|`true`|自动领取时光农场任务奖励（每轮引擎动作结束后机会式查询，status==2 逐个领取，10分钟节流） [原文](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/shark.json5#L54)|`src/plantEngine.jsc`|[timeFarm.ts:590](../web/backend/src/shark/timeFarm.ts#L590)|
|`auto_reclaim_land`|`true`|时光土地自动开垦（等级/银币/能量满足条件时自动 newland） [原文](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/shark.json5#L55)|`src/plantEngine.jsc`|[timeFarm.ts:190](../web/backend/src/shark/timeFarm.ts#L190)|
|`auto_upgrade_land`|`true`|时光土地自动升级（银币/能量充足时按位图等级逐级 landup） [原文](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/shark.json5#L56)|`src/plantEngine.jsc`|[timeFarm.ts:193](../web/backend/src/shark/timeFarm.ts#L193)|
|`yard_auto_gongfeng`|`true`|自动供奉（背包神作物自动换珍品，excrop） [原文](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/shark.json5#L59)|`src/plantEngine.jsc`|[timeYard.ts:351](../web/backend/src/workers/modules/timeYard.ts#L351)|
|`yard_auto_gongfeng_lj`|`false`|供奉包含蕙肴兰藉（额外耗6263作物12个） [原文](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/shark.json5#L60)|`src/plantEngine.jsc`|[timeYard.ts:351](../web/backend/src/workers/modules/timeYard.ts#L351)|
|`yard_auto_visitor_tasks`|`true`|自动做访客任务（住店/珍品/完成/稻米/闲聊/小摊/供奉等全类型） [原文](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/shark.json5#L61)|`src/plantEngine.jsc`|[timeYard.ts:305](../web/backend/src/workers/modules/timeYard.ts#L305)|
|`yard_abandon_tasks`|`""`|放弃指定任务关键词（逗号分隔，含"住店3日"的任务不放弃） [原文](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/shark.json5#L62)|`src/plantEngine.jsc`|[timeYard.ts:305](../web/backend/src/workers/modules/timeYard.ts#L305)|
|`yard_gift_giving_rule`|`1`|自动送礼规则 0关/1仅住店NPC/2含闲逛NPC（9点后执行，13点前只送住店） [原文](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/shark.json5#L63)|`src/plantEngine.jsc`|[timeYard.ts:309](../web/backend/src/workers/modules/timeYard.ts#L309)|
|`yard_forbidden_npcs`|`""`|禁止住店和送礼的NPC ID（逗号分隔） [原文](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/shark.json5#L64)|`src/plantEngine.jsc`|[timeYard.ts:306](../web/backend/src/workers/modules/timeYard.ts#L306)|
|`yard_fixed_room_check_in`|`true`|住店任务固定房间入住（NPC无固定房或被占则不安排） [原文](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/shark.json5#L65)|`src/plantEngine.jsc`|[timeYard.ts:306](../web/backend/src/workers/modules/timeYard.ts#L306)|
|`yard_auto_claim_favor`|`true`|自动领取好感度达标奖励（drawfavor） [原文](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/shark.json5#L66)|`src/plantEngine.jsc`|[timeYard.ts:310](../web/backend/src/workers/modules/timeYard.ts#L310)|
|`yard_auto_claim_badge`|`true`|自动领取繁荣度徽章奖励（drawsilver type=2） [原文](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/shark.json5#L67)|`src/plantEngine.jsc`|[timeYard.ts:354](../web/backend/src/workers/modules/timeYard.ts#L354)|
|`yard_treasure_single`|`false`|秘宝寻珍单次探宝（消耗司南） [原文](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/shark.json5#L68)|`src/plantEngine.jsc`|[timeYard.ts:353](../web/backend/src/workers/modules/timeYard.ts#L353)|
|`yard_treasure_ten`|`false`|秘宝寻珍十连探宝（消耗司南x10） [原文](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/shark.json5#L69)|`src/plantEngine.jsc`|[timeYard.ts:353](../web/backend/src/workers/modules/timeYard.ts#L353)|
|`yard_treasure_max`|`0`|探宝累计次数上限（0=不限，仅单次/十连开启时生效） [原文](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/shark.json5#L70)|`src/plantEngine.jsc`|[timeYard.ts:353](../web/backend/src/workers/modules/timeYard.ts#L353)|
|`yard_auto_claim_treasure_reward`|`true`|自动领取探宝累计奖励（100/300/600/1000档） [原文](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/shark.json5#L71)|`src/plantEngine.jsc`|[timeYard.ts:354](../web/backend/src/workers/modules/timeYard.ts#L354)|
|`yard_submit_treasures`|`[]`|物华天宝自动提交的奇珍质量（3蓝/4紫/5金/6暗金，凑满15个提交未启用部分） [原文](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/shark.json5#L72)|`src/plantEngine.jsc`|[timeYard.ts:355](../web/backend/src/workers/modules/timeYard.ts#L355)|
|`yard_auto_sell_treasure`|`true`|自动出售富余奇珍（同ID>=15个且有余量部分转银子） [原文](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/shark.json5#L73)|`src/plantEngine.jsc`|[timeYard.ts:352](../web/backend/src/workers/modules/timeYard.ts#L352)|
|`yard_auto_exchange_treasure`|`true`|自动奇珍兑换（5星奇珍富余凑配方换秘宝道具，每日每奇珍限10次） [原文](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/shark.json5#L74)|`src/plantEngine.jsc`|[timeYard.ts:352](../web/backend/src/workers/modules/timeYard.ts#L352)|
|`yard_keep_treasures`|`""`|保留珍品（名称逗号分隔，送礼时命中名称的珍品不赠送、保留库存） [原文](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/shark.json5#L75)|`src/plantEngine.jsc`|[timeYard.ts:308](../web/backend/src/workers/modules/timeYard.ts#L308)|
|`jq_score_enable`|`true`|节气控分总开关 [原文](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/shark.json5#L78)|`src/plantEngine.jsc`|[timeFarm.ts:398](../web/backend/src/shark/timeFarm.ts#L398)|
|`jq_plan`|`"a"`|提交方案 a=方案A(自定义手动配置) b=方案B(每日20种子,分周配置) c=方案C(每日领14+偷10,分周配置) [原文](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/shark.json5#L79)|`src/plantEngine.jsc`|[jieqiScore.ts:215](../web/backend/src/shark/jieqiScore.ts#L215)|
|`jq_plan_b`|`{"jq_task_limit":100,"jq_special":6,"jq_exceed":3,"jq_threshold":100,"jq_week_scores":[600,600,600,8000],"jq_special_set":["1-7=2,3","1-7=2,3","1-7=2,3","1-7=2,3"],"jq_normal_set":["1-7=光:12,分:2","1-7=光:12,分:2","1-7=光:12,分:2","1-2=光:12,分:2&#124;3=分:6&#124;4-7=光:12,分:2"],"jq_order_limit":["1-2=12&#124;3=50&#124;4-7=12","1-2=32&#124;3=60&#124;4-7=32","1-2=32&#124;3=60&#124;4-7=32","1-2=80&#124;3=100&#124;4-7=40"],"jq_giveup_time":["4-7=17&#124;1-3=14","1-7=12","1-7=12","1-7=12"]}`|方案B独立配置 [原文](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/shark.json5#L80)|`src/plantEngine.jsc`|[jieqiScore.ts:216](../web/backend/src/shark/jieqiScore.ts#L216)|
|`jq_plan_c`|`{"jq_task_limit":100,"jq_special":6,"jq_exceed":3,"jq_threshold":100,"jq_week_scores":[600,600,600,8000],"jq_special_set":["1-7=2,3","1-7=2,3","1-7=2,3","1-7=2,3"],"jq_normal_set":["1-7=光:12,分:2","1-7=光:12,分:2","1-2=光:12,分:4&#124;3=分:6&#124;4-7=光:12,分:4","1-2=光:10,分:6&#124;3=分:9&#124;4-7=光:12,分:4"],"jq_order_limit":["1-2=12&#124;3=50&#124;4-7=12","1-2=12&#124;3=60&#124;4-7=12","1-2=50&#124;3=100&#124;4-7=50","1-2=70&#124;3=100&#124;4-7=50"],"jq_giveup_time":["4-7=17&#124;1-3=14","4-7=17&#124;1-3=14","1-7=12","1-7=12"]}`|方案C独立配置（每日领取14+偷10，后两周冲量） [原文](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/shark.json5#L88)|`src/plantEngine.jsc`|[jieqiScore.ts:216](../web/backend/src/shark/jieqiScore.ts#L216)|
|`jq_task_limit`|`30`|每天提交总订单上限（0=不处理节气订单） [原文](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/shark.json5#L96)|`src/plantEngine.jsc`|[jieqiScore.ts:96](../web/backend/src/shark/jieqiScore.ts#L96)|
|`jq_special`|`6`|特殊订单处理 0不处理/1金币/2点券/3节气点/4金币+点券/5金币+节气点/6点券+节气点/7全部 [原文](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/shark.json5#L97)|`src/plantEngine.jsc`|[jieqiScore.ts:89](../web/backend/src/shark/jieqiScore.ts#L89)|
|`jq_exceed`|`5`|普通订单溢值最大值(0-9)：需求数-积分*10 超过该值就放弃 [原文](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/shark.json5#L98)|`src/plantEngine.jsc`|[jieqiScore.ts:108](../web/backend/src/shark/jieqiScore.ts#L108)|
|`jq_week_scores`|`[600,600,600,8000]`|第一~四周提交分数目标（0=该周不提交） [原文](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/shark.json5#L99)|`src/plantEngine.jsc`|[jieqiScore.ts:228](../web/backend/src/shark/jieqiScore.ts#L228)|
|`jq_threshold`|`120`|分界值：订单需求数大于该值且库存不足时放弃，避免卡单 [原文](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/shark.json5#L100)|`src/plantEngine.jsc`|[jieqiScore.ts:109](../web/backend/src/shark/jieqiScore.ts#L109)|
|`jq_reward_time`|`"10/10"`|积分奖励领取 [原文](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/rule.vue#L462)|`src/plantEngine.jsc`|[jieqiScore.ts:162](../web/backend/src/shark/jieqiScore.ts#L162)|
|`jq_exchange`|`[13]`|阳光商店兑换优先级（1-16，前面的换到上限才换下一项，每项每日9次） [原文](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/shark.json5#L102)|`src/plantEngine.jsc`|[jieqiScore.ts:190](../web/backend/src/shark/jieqiScore.ts#L190)|
|`jq_exchange_time`|`"10/0"`|兑换奖励 [原文](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/rule.vue#L477)|`src/plantEngine.jsc`|[jieqiScore.ts:189](../web/backend/src/shark/jieqiScore.ts#L189)|
|`jq_steal_enable`|`false`|偷节气种子总开关（自动偷取好友农场成熟的节气种子） [原文](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/shark.json5#L106)|`src/stealSeeds.jsc`|[jieqiSteal.ts:192](../web/backend/src/shark/jieqiSteal.ts#L192)、[scheduler.ts:3242](../web/backend/src/workers/scheduler.ts#L3242)|
|`jq_steal_plans`|`["4-2=4,2,2,2&#124;3=0,5,3,2","4-2=0,5,3,2&#124;3=0,0,8,2","4-2=0,0,8,2&#124;3=0,0,0,10","4-3=0,0,0,10"]`|第1~4周每日偷取计划：周几=数量1,数量2,数量3,数量4（&#124;分段，按周四→周三循环；留空=默认逻辑计数最多的种子偷4其余2，未配置的天不偷） [原文](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/shark.json5#L107)|`src/stealSeeds.jsc`|[jieqiSteal.ts:300](../web/backend/src/shark/jieqiSteal.ts#L300)、[scheduler.ts:3243](../web/backend/src/workers/scheduler.ts#L3243)|
|`jq_steal_friends`|`""`|指定好友uin（英文逗号分隔，随时偷；留空=不指定） [原文](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/shark.json5#L108)|`src/stealSeeds.jsc`|[jieqiSteal.ts:255](../web/backend/src/shark/jieqiSteal.ts#L255)、[scheduler.ts:3244](../web/backend/src/workers/scheduler.ts#L3244)|
|`jq_steal_other_hour`|`12`|非指定好友每天几点后开始偷（0=任意时间，清空=不偷其他好友） [原文](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/shark.json5#L109)|`src/stealSeeds.jsc`|[jieqiSteal.ts:263](../web/backend/src/shark/jieqiSteal.ts#L263)、[scheduler.ts:3245](../web/backend/src/workers/scheduler.ts#L3245)|
|`keji_ids`|`[]`|节气技能升级的id组（多选，每项为该类型的技能id逗号串） [原文](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/shark.json5#L112)|`main.jsc`、`src/plantEngine.jsc`|[jieqiSkills.ts:27](../web/backend/src/shark/jieqiSkills.ts#L27)|
|`keji_lv`|`"30"`|技能等级上限，类型间用;分隔（3;5;10=第一类升到3级第二类5级…），缺省30 [原文](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/shark.json5#L113)|`src/plantEngine.jsc`|[jieqiSkills.ts:30](../web/backend/src/shark/jieqiSkills.ts#L30)|

<a id="rules-03"></a>

## 3　农•活动[番茄]@0.0.1

**原包说明**　农•活动（单版块插件）：农场/牧场/应用（矿山）限时活动共111个模块，每天一轮、失败每小时重试，各活动独立开关

**本地执行差异与待验项**　番茄插件已按每天 6 点、16 点的场次和各自开关分派活动，已接入项见上方逐活动对照表。失败项一小时后重试一次。逐项分派顺序已用全开和单开场景核对。兑换优先级和运行中规则变化见分项回放。

SHA-256 `44b5a8b6d12ed29b68527a728a0a5c08322054c5d7c853a6e8cce9a04858f82a`。[原包main.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/main.jsc) · [原包panel.vue](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/panel.vue) · [原包rule.vue](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/rule.vue)

**原版可直接辨识的按钮**　刷新、详情、一键全选、一键取消、确定、清空

**界面调用的宿主方法（静态名称）**　`ptcInfo`

**原包执行文件（116）**　`main.jsc`、`src/activity.jsc`、`src/activityConfig.jsc`、`src/handle.jsc`、`src/activities/ActivityFuShengRuoMeng.jsc`、`src/activities/ActivitySheJianMeiShi.jsc`、`src/activities/ActivityYuYueLongMen.jsc`、`src/activities/AppFarm14QianDao.jsc`、`src/activities/AppFarm30FanLiGou.jsc`、`src/activities/AppFarm30JingJiChangGift.jsc`、`src/activities/AppFarm30KuangGongHeCheng.jsc`、`src/activities/AppFarm30LiBaoTeMai.jsc`、`src/activities/AppFarm30Passport.jsc`、`src/activities/AppFarm30QiRiQiYuanLi.jsc`、`src/activities/AppFarm30UpdateGift.jsc`、`src/activities/AppFarm30XingJue.jsc`、`src/activities/AppFarm30XingKongQiYuan.jsc`、`src/activities/AppFarm30XinNianKuangGong.jsc`、`src/activities/AppFarm30ZhouLiBao.jsc`、`src/activities/AppFarmBoJinMine.jsc`、`src/activities/AppFarmDaFuWeng.jsc`、`src/activities/AppFarmGoldVeinRank.jsc`、`src/activities/AppFarmJingDing.jsc`、`src/activities/AppFarmNewYear.jsc`、`src/activities/AppFarmXiaoFeiXIngZuanLi.jsc`、`src/activities/AppFarmYueDuChongZhiFanLi.jsc`、`src/activities/Farm30BuChangGift.jsc`、`src/activities/Farm30BuChangGift2.jsc`、`src/activities/Farm30BuyuBuLing.jsc`、`src/activities/Farm30DengJiLiBao.jsc`、`src/activities/Farm30FangTianDeng.jsc`、`src/activities/Farm30FangYanHua.jsc`、`src/activities/Farm30FengShouHaoLi.jsc`、`src/activities/Farm30HuanLeFuDai.jsc`、`src/activities/Farm30HuoYueLiBao.jsc`、`src/activities/Farm30JiangLiBuLing.jsc`、`src/activities/Farm30JingZuanYueKa.jsc`、`src/activities/Farm30LaMeiXiang.jsc`、`src/activities/Farm30MonthSignin.jsc`、`src/activities/Farm30MoTianLun.jsc`、`src/activities/Farm30Passport.jsc`、`src/activities/Farm30ShenBingXianShi.jsc`、`src/activities/Farm30ShenHaiZhuanZhuanLe.jsc`、`src/activities/Farm30ShouWeiJinJie.jsc`、`src/activities/Farm30ShouWeiJinJie2.jsc`、`src/activities/Farm30ShouWeiJinJie3.jsc`、`src/activities/Farm30ShouWeiPeiYang.jsc`、`src/activities/Farm30TanSuoTaoHuaYuan.jsc`、`src/activities/Farm30TongNianJiYi.jsc`、`src/activities/Farm30VipDayGift.jsc`、`src/activities/Farm30VipGift.jsc`、`src/activities/Farm30WeiDuanGift.jsc`、`src/activities/Farm30XianHuangDianJiang.jsc`、`src/activities/Farm30XinCunHongBao.jsc`、`src/activities/Farm30XinXiangShiCheng.jsc`、`src/activities/Farm30YellowGift.jsc`、`src/activities/Farm30YueDuLiBao.jsc`、`src/activities/Farm30ZhaoCaiMao.jsc`、`src/activities/Farm30ZhouKouLing.jsc`、`src/activities/Farm30ZhouYiFanPai.jsc`、`src/activities/Farm7QianDao.jsc`、`src/activities/FarmBackGift.jsc`、`src/activities/FarmFriend.jsc`、`src/activities/FarmJingZuanMiJing.jsc`、`src/activities/FarmLingShi.jsc`、`src/activities/FarmMuGuang.jsc`、`src/activities/FarmPartConversion.jsc`、`src/activities/FarmSpring.jsc`、`src/activities/FarmWuHuaMiXin.jsc`、`src/activities/FarmYanLingChouKa.jsc`、`src/activities/FarmYanLingSign.jsc`、`src/activities/index.jsc`、`src/activities/MineActivitymineunearth.jsc`、`src/activities/MineBaoShiChouJiang.jsc`、`src/activities/MineCaiBi.jsc`、`src/activities/MineKaoGuShiDai.jsc`、`src/activities/MineTangGuo.jsc`、`src/activities/PastureBaoHuHuanJing.jsc`、`src/activities/PastureBingXueDiaoYu.jsc`、`src/activities/PastureBuChangGift.jsc`、`src/activities/PastureChristmasLuckGift.jsc`、`src/activities/PastureHuaLingMiJing.jsc`、`src/activities/PastureHuanLeBiaoYanJi.jsc`、`src/activities/PastureHuoYueLiBao.jsc`、`src/activities/PastureJingLingBaoKu.jsc`、`src/activities/PastureJingLingMiBao.jsc`、`src/activities/PastureJingLingQiYu.jsc`、`src/activities/PastureJiuGongGe.jsc`、`src/activities/PastureJuBaoPeng.jsc`、`src/activities/PastureKouQinDeMoLi.jsc`、`src/activities/PastureKuangHuanLi.jsc`、`src/activities/PastureLiangPiaoYueKa.jsc`、`src/activities/PastureLianHuan.jsc`、`src/activities/PastureMonthSignin.jsc`、`src/activities/PastureQiaoGuanZi.jsc`、`src/activities/PastureQinLaoMuChangZhu.jsc`、`src/activities/PastureQuanEFanLi.jsc`、`src/activities/PastureShenMiDeTaoGuan.jsc`、`src/activities/PastureShouHuoShiGuang.jsc`、`src/activities/PastureSpringFestival.jsc`、`src/activities/PastureSSJingLing.jsc`、`src/activities/PastureSuperRaceWeek.jsc`、`src/activities/PastureTianZiWeiLie.jsc`、`src/activities/PastureVipDayGift.jsc`、`src/activities/PastureVipGift.jsc`、`src/activities/PastureVIPXingYunLi.jsc`、`src/activities/PastureWeiDuanGift.jsc`、`src/activities/PastureXinCunHongBao.jsc`、`src/activities/PastureXingYunXiaoHaiXing.jsc`、`src/activities/PastureXingZuoXingYunZhu.jsc`、`src/activities/PastureYellowGift.jsc`、`src/activities/PastureYouYuanXunBao.jsc`、`src/activities/PastureYueKa.jsc`、`src/activities/PastureYuLinLingZhu.jsc`、`src/activities/PastureZhouNianQingDian.jsc`、`src/activities/_runtime.jsc`

|规则项|原始默认值|功能或活动|原包执行文件中的同名标识¹|本地后端同名标识²|
|---|---|---|---|---|
|`enable`|`false`|插件总开关，关闭则主循环退出|`src/activities/ActivityFuShengRuoMeng.jsc`、`src/activities/ActivitySheJianMeiShi.jsc`、`src/activities/ActivityYuYueLongMen.jsc`|[activityPrograms.js:5](../web/backend/src/shark/activityPrograms.js#L5)、[activitySchedule.ts:125](../web/backend/src/shark/activitySchedule.ts#L125)|
|`enable_activity`|`false`|活动大版块总开关（111个活动模块，与插件总开关同时打开才工作）|`main.jsc`|[activitySchedule.ts:82](../web/backend/src/shark/activitySchedule.ts#L82)、[engine.ts:123](../web/backend/src/shark/engine.ts#L123)|
|`app_farm_fourteenqiandao`|`true`|矿山十四日签到|`src/activities/AppFarm14QianDao.jsc`|[ringRoster.ts:96](../web/backend/src/shark/ringRoster.ts#L96)、[tomatoRoster.ts:8](../web/backend/src/shark/tomatoRoster.ts#L8)|
|`app_farm_fanligou`|`true`|矿山全额返利购|`src/activities/AppFarm30FanLiGou.jsc`|[ringRoster.ts:42](../web/backend/src/shark/ringRoster.ts#L42)、[tomatoRoster.ts:9](../web/backend/src/shark/tomatoRoster.ts#L9)|
|`app_farm_jingjichang_gift`|`true`|矿山竞技场礼包|`src/activities/AppFarm30JingJiChangGift.jsc`|[ringRoster.ts:43](../web/backend/src/shark/ringRoster.ts#L43)、[tomatoRoster.ts:10](../web/backend/src/shark/tomatoRoster.ts#L10)|
|`app_farm_kuanggonghecheng`|`true`|矿山矿工合成|`src/activities/AppFarm30KuangGongHeCheng.jsc`|[ringRoster.ts:44](../web/backend/src/shark/ringRoster.ts#L44)、[tomatoRoster.ts:11](../web/backend/src/shark/tomatoRoster.ts#L11)|
|`app_farm_libaotemai`|`true`|矿山礼包特卖|`src/activities/AppFarm30LiBaoTeMai.jsc`|[activityHost.ts:142](../web/backend/src/shark/activityHost.ts#L142)、[ringRoster.ts:45](../web/backend/src/shark/ringRoster.ts#L45)|
|`app_farm_passport_master`|`true`|矿山通行证|`src/activities/AppFarm30Passport.jsc`|[activitySchedule.ts:10](../web/backend/src/shark/activitySchedule.ts#L10)、[activitiesSuite.ts:1388](../web/backend/src/workers/modules/activitiesSuite.ts#L1388)|
|`app_farm_passport_master_final`|`true`|矿山通行证|`src/activities/AppFarm30Passport.jsc`|[activitySchedule.ts:10](../web/backend/src/shark/activitySchedule.ts#L10)、[activitiesSuite.ts:1389](../web/backend/src/workers/modules/activitiesSuite.ts#L1389)|
|`app_farm_passport_normal`|`true`|矿山通行证|`src/activities/AppFarm30Passport.jsc`|[activitySchedule.ts:10](../web/backend/src/shark/activitySchedule.ts#L10)、[ringRoster.ts:46](../web/backend/src/shark/ringRoster.ts#L46)|
|`app_farm_passport_normal_final`|`true`|矿山通行证|`src/activities/AppFarm30Passport.jsc`|[activitySchedule.ts:10](../web/backend/src/shark/activitySchedule.ts#L10)、[activitiesSuite.ts:1389](../web/backend/src/workers/modules/activitiesSuite.ts#L1389)|
|`app_farm_qiriqiyuanli`|`true`|矿山七日祈愿礼|`src/activities/AppFarm30QiRiQiYuanLi.jsc`|[ringRoster.ts:47](../web/backend/src/shark/ringRoster.ts#L47)、[tomatoRoster.ts:14](../web/backend/src/shark/tomatoRoster.ts#L14)|
|`app_farm_update_gift`|`true`|矿山更新礼包|`src/activities/AppFarm30UpdateGift.jsc`|[ringRoster.ts:48](../web/backend/src/shark/ringRoster.ts#L48)、[tomatoRoster.ts:15](../web/backend/src/shark/tomatoRoster.ts#L15)|
|`app_farm_xinniankuanggong`|`true`|矿山新年矿工|`src/activities/AppFarm30XinNianKuangGong.jsc`|[ringRoster.ts:51](../web/backend/src/shark/ringRoster.ts#L51)、[tomatoRoster.ts:16](../web/backend/src/shark/tomatoRoster.ts#L16)|
|`app_farm_xinniankuanggong_get`|`true`|矿山新年矿工|`src/activities/AppFarm30XinNianKuangGong.jsc`|[activitiesSuite.ts:139](../web/backend/src/workers/modules/activitiesSuite.ts#L139)|
|`app_farm_xinniankuanggong_time_get`|`true`|矿山新年矿工|`src/activities/AppFarm30XinNianKuangGong.jsc`|[activitiesSuite.ts:139](../web/backend/src/workers/modules/activitiesSuite.ts#L139)|
|`app_farm_xingjue`|`true`|矿山星爵福利|`src/activities/AppFarm30XingJue.jsc`|[ringRoster.ts:49](../web/backend/src/shark/ringRoster.ts#L49)、[tomatoRoster.ts:17](../web/backend/src/shark/tomatoRoster.ts#L17)|
|`app_farm_xingkongqiyuan`|`true`|矿山星空祈愿|`src/activities/AppFarm30XingKongQiYuan.jsc`|[activityPrograms.js:905](../web/backend/src/shark/activityPrograms.js#L905)、[ringRoster.ts:50](../web/backend/src/shark/ringRoster.ts#L50)|
|`app_farm_xingkongqiyuan_exchange`|`true`|矿山星空祈愿|`src/activities/AppFarm30XingKongQiYuan.jsc`|[activityPrograms.js:991](../web/backend/src/shark/activityPrograms.js#L991)|
|`app_farm_zhoulibao`|`true`|矿山周礼包|`src/activities/AppFarm30ZhouLiBao.jsc`|[ringRoster.ts:52](../web/backend/src/shark/ringRoster.ts#L52)、[tomatoRoster.ts:19](../web/backend/src/shark/tomatoRoster.ts#L19)|
|`app_farm_bojinmine`|`true`|矿山隐秘的铂金矿洞|`src/activities/AppFarmBoJinMine.jsc`|[ringRoster.ts:114](../web/backend/src/shark/ringRoster.ts#L114)、[tomatoRoster.ts:20](../web/backend/src/shark/tomatoRoster.ts#L20)|
|`farm_jingzuanmijing_exchange`|`true`|牧场花灵秘境|`src/activities/AppFarmBoJinMine.jsc`、`src/activities/FarmJingZuanMiJing.jsc`、`src/activities/PastureHuaLingMiJing.jsc`|[activitiesSuite.ts:132](../web/backend/src/workers/modules/activitiesSuite.ts#L132)|
|`app_farm_dafuweng`|`true`|矿山大富翁|`src/activities/AppFarmDaFuWeng.jsc`|[ringRoster.ts:93](../web/backend/src/shark/ringRoster.ts#L93)、[tomatoRoster.ts:21](../web/backend/src/shark/tomatoRoster.ts#L21)|
|`app_farm_dafuweng_exchange`|`true`|矿山大富翁|`src/activities/AppFarmDaFuWeng.jsc`|[activitiesSuite.ts:132](../web/backend/src/workers/modules/activitiesSuite.ts#L132)|
|`app_farm_goldvein`|`true`|矿山全服积分礼|`src/activities/AppFarmGoldVeinRank.jsc`|[ringRoster.ts:112](../web/backend/src/shark/ringRoster.ts#L112)、[tomatoRoster.ts:22](../web/backend/src/shark/tomatoRoster.ts#L22)|
|`app_farm_jingding`|`true`|矿山金鼎精气大爆发|`src/activities/AppFarmJingDing.jsc`|[ringRoster.ts:106](../web/backend/src/shark/ringRoster.ts#L106)、[tomatoRoster.ts:23](../web/backend/src/shark/tomatoRoster.ts#L23)|
|`app_farm_newyear`|`true`|矿山新年的一封信|`src/activities/AppFarmNewYear.jsc`|[ringRoster.ts:97](../web/backend/src/shark/ringRoster.ts#L97)、[tomatoRoster.ts:24](../web/backend/src/shark/tomatoRoster.ts#L24)|
|`app_farm_xfshl`|`true`|矿山消费星钻礼|`src/activities/AppFarmXiaoFeiXIngZuanLi.jsc`|[activityPrograms.js:1049](../web/backend/src/shark/activityPrograms.js#L1049)、[ringRoster.ts:107](../web/backend/src/shark/ringRoster.ts#L107)|
|`app_farm_ydczfl`|`true`|矿山星钻月度充值返利|`src/activities/AppFarmYueDuChongZhiFanLi.jsc`|[activityPrograms.js:1140](../web/backend/src/shark/activityPrograms.js#L1140)、[ringRoster.ts:108](../web/backend/src/shark/ringRoster.ts#L108)|
|`app_farm_ydczfl_7000`|`true`|矿山星钻月度充值返利|`src/activities/AppFarmYueDuChongZhiFanLi.jsc`|[activityPrograms.js:1199](../web/backend/src/shark/activityPrograms.js#L1199)|
|`farm_buchanggift`|`true`|农场全民礼包一|`src/activities/Farm30BuChangGift.jsc`|[ringRoster.ts:8](../web/backend/src/shark/ringRoster.ts#L8)、[tomatoRoster.ts:27](../web/backend/src/shark/tomatoRoster.ts#L27)|
|`farm_buchanggift2`|`true`|农场全民礼包二|`src/activities/Farm30BuChangGift2.jsc`|[ringRoster.ts:9](../web/backend/src/shark/ringRoster.ts#L9)、[tomatoRoster.ts:28](../web/backend/src/shark/tomatoRoster.ts#L28)|
|`farm_buyubuling`|`true`|农场捕鱼补领|`src/activities/Farm30BuyuBuLing.jsc`|[ringRoster.ts:10](../web/backend/src/shark/ringRoster.ts#L10)、[tomatoRoster.ts:29](../web/backend/src/shark/tomatoRoster.ts#L29)|
|`farm_dengjilibao`|`true`|农场等级礼包|`src/activities/Farm30DengJiLiBao.jsc`|[ringRoster.ts:11](../web/backend/src/shark/ringRoster.ts#L11)、[tomatoRoster.ts:30](../web/backend/src/shark/tomatoRoster.ts#L30)|
|`farm_fangtiandeng`|`true`|农场放天灯|`src/activities/Farm30FangTianDeng.jsc`|[ringRoster.ts:12](../web/backend/src/shark/ringRoster.ts#L12)、[tomatoRoster.ts:31](../web/backend/src/shark/tomatoRoster.ts#L31)|
|`farm_fangtiandeng_exchange`|`true`|农场放天灯|`src/activities/Farm30FangTianDeng.jsc`|[activitiesSuite.ts:147](../web/backend/src/workers/modules/activitiesSuite.ts#L147)|
|`farm_fangyanhua`|`true`|农场放烟花|`src/activities/Farm30FangYanHua.jsc`|[ringRoster.ts:13](../web/backend/src/shark/ringRoster.ts#L13)、[tomatoRoster.ts:32](../web/backend/src/shark/tomatoRoster.ts#L32)|
|`farm_fangyanhua_exchange`|`true`|农场放烟花|`src/activities/Farm30FangYanHua.jsc`|[activitiesSuite.ts:149](../web/backend/src/workers/modules/activitiesSuite.ts#L149)|
|`farm_fengshouhaoli`|`true`|农场丰收好礼|`src/activities/Farm30FengShouHaoLi.jsc`|[ringRoster.ts:14](../web/backend/src/shark/ringRoster.ts#L14)、[tomatoRoster.ts:33](../web/backend/src/shark/tomatoRoster.ts#L33)|
|`farm_fengshouhaoli_exchange`|`true`|农场丰收好礼|`src/activities/Farm30FengShouHaoLi.jsc`|[activitiesSuite.ts:148](../web/backend/src/workers/modules/activitiesSuite.ts#L148)|
|`farm_huanlefudai`|`true`|农场欢乐福袋|`src/activities/Farm30HuanLeFuDai.jsc`|[activityPrograms.js:1244](../web/backend/src/shark/activityPrograms.js#L1244)、[ringRoster.ts:15](../web/backend/src/shark/ringRoster.ts#L15)|
|`farm_huanlefudai_exchange`|`true`|农场欢乐福袋|`src/activities/Farm30HuanLeFuDai.jsc`|[activityPrograms.js:1368](../web/backend/src/shark/activityPrograms.js#L1368)|
|`farm_huoyuelibao`|`true`|农场活跃大礼包|`src/activities/Farm30HuoYueLiBao.jsc`|[activityPrograms.js:1425](../web/backend/src/shark/activityPrograms.js#L1425)、[ringRoster.ts:16](../web/backend/src/shark/ringRoster.ts#L16)|
|`farm_jianglibuling`|`true`|农场奖励补领|`src/activities/Farm30JiangLiBuLing.jsc`|[ringRoster.ts:17](../web/backend/src/shark/ringRoster.ts#L17)、[tomatoRoster.ts:36](../web/backend/src/shark/tomatoRoster.ts#L36)|
|`farm_jingzuanyueka`|`true`|农场晶钻月卡|`src/activities/Farm30JingZuanYueKa.jsc`|[ringRoster.ts:18](../web/backend/src/shark/ringRoster.ts#L18)、[tomatoRoster.ts:37](../web/backend/src/shark/tomatoRoster.ts#L37)|
|`farm_lameixiang`|`true`|农场元旦腊梅香|`src/activities/Farm30LaMeiXiang.jsc`|[ringRoster.ts:19](../web/backend/src/shark/ringRoster.ts#L19)、[tomatoRoster.ts:38](../web/backend/src/shark/tomatoRoster.ts#L38)|
|`farm_lameixiang_exchange`|`true`|农场元旦腊梅香|`src/activities/Farm30LaMeiXiang.jsc`|[activitiesSuite.ts:146](../web/backend/src/workers/modules/activitiesSuite.ts#L146)|
|`farm_motianlun`|`true`|农场摩天轮|`src/activities/Farm30MoTianLun.jsc`|[ringRoster.ts:40](../web/backend/src/shark/ringRoster.ts#L40)、[tomatoRoster.ts:39](../web/backend/src/shark/tomatoRoster.ts#L39)|
|`farm_month_signin`|`true`|农场月度签到|`src/activities/Farm30MonthSignin.jsc`|[ringRoster.ts:20](../web/backend/src/shark/ringRoster.ts#L20)、[tomatoRoster.ts:40](../web/backend/src/shark/tomatoRoster.ts#L40)|
|`farm_passport_master`|`true`|农场通行证|`src/activities/Farm30Passport.jsc`|[activitySchedule.ts:11](../web/backend/src/shark/activitySchedule.ts#L11)、[activitiesSuite.ts:1391](../web/backend/src/workers/modules/activitiesSuite.ts#L1391)|
|`farm_passport_master_final`|`true`|农场通行证|`src/activities/Farm30Passport.jsc`|[activitySchedule.ts:11](../web/backend/src/shark/activitySchedule.ts#L11)、[activitiesSuite.ts:1392](../web/backend/src/workers/modules/activitiesSuite.ts#L1392)|
|`farm_passport_normal`|`true`|农场通行证|`src/activities/Farm30Passport.jsc`|[activitySchedule.ts:11](../web/backend/src/shark/activitySchedule.ts#L11)、[ringRoster.ts:21](../web/backend/src/shark/ringRoster.ts#L21)|
|`farm_passport_normal_final`|`true`|农场通行证|`src/activities/Farm30Passport.jsc`|[activitySchedule.ts:11](../web/backend/src/shark/activitySchedule.ts#L11)、[activitiesSuite.ts:1392](../web/backend/src/workers/modules/activitiesSuite.ts#L1392)|
|`farm_shenbingxianshi`|`true`|农场神兵现世|`src/activities/Farm30ShenBingXianShi.jsc`|[ringRoster.ts:22](../web/backend/src/shark/ringRoster.ts#L22)、[tomatoRoster.ts:42](../web/backend/src/shark/tomatoRoster.ts#L42)|
|`farm_zhuanzhuanle`|`true`|农场深海转转乐|`src/activities/Farm30ShenHaiZhuanZhuanLe.jsc`|[activityPrograms.js:1538](../web/backend/src/shark/activityPrograms.js#L1538)、[ringRoster.ts:23](../web/backend/src/shark/ringRoster.ts#L23)|
|`farm_zhuanzhuanle_exchange`|`true`|农场深海转转乐|`src/activities/Farm30ShenHaiZhuanZhuanLe.jsc`|[activityPrograms.js:1586](../web/backend/src/shark/activityPrograms.js#L1586)|
|`farm_zhuanzhuanle_exchangeon20`|`true`|农场深海转转乐|`src/activities/Farm30ShenHaiZhuanZhuanLe.jsc`|[activityPrograms.js:1595](../web/backend/src/shark/activityPrograms.js#L1595)|
|`farm_showweijinjie`|`true`|农场守卫进阶一|`src/activities/Farm30ShouWeiJinJie.jsc`|[ringRoster.ts:24](../web/backend/src/shark/ringRoster.ts#L24)、[tomatoRoster.ts:44](../web/backend/src/shark/tomatoRoster.ts#L44)|
|`farm_showweijinjie2`|`true`|农场守卫进阶二|`src/activities/Farm30ShouWeiJinJie2.jsc`|[ringRoster.ts:25](../web/backend/src/shark/ringRoster.ts#L25)、[tomatoRoster.ts:45](../web/backend/src/shark/tomatoRoster.ts#L45)|
|`farm_showweijinjie2_exchange`|`true`|农场守卫进阶二|`src/activities/Farm30ShouWeiJinJie2.jsc`|[activitiesSuite.ts:142](../web/backend/src/workers/modules/activitiesSuite.ts#L142)|
|`farm_showweijinjie3`|`true`|农场山海洪荒|`src/activities/Farm30ShouWeiJinJie3.jsc`|[ringRoster.ts:26](../web/backend/src/shark/ringRoster.ts#L26)、[tomatoRoster.ts:46](../web/backend/src/shark/tomatoRoster.ts#L46)|
|`farm_showweijinjie3_exchange`|`true`|农场山海洪荒|`src/activities/Farm30ShouWeiJinJie3.jsc`|[activitiesSuite.ts:143](../web/backend/src/workers/modules/activitiesSuite.ts#L143)|
|`farm_shouweipeiyang`|`true`|农场守卫培养|`src/activities/Farm30ShouWeiPeiYang.jsc`|[ringRoster.ts:27](../web/backend/src/shark/ringRoster.ts#L27)、[tomatoRoster.ts:47](../web/backend/src/shark/tomatoRoster.ts#L47)|
|`farm_tansuotaohuayuan`|`true`|农场探索桃花源|`src/activities/Farm30TanSuoTaoHuaYuan.jsc`|[activityPrograms.js:1664](../web/backend/src/shark/activityPrograms.js#L1664)、[ringRoster.ts:28](../web/backend/src/shark/ringRoster.ts#L28)|
|`farm_tansuotaohuayuan_exchange`|`true`|农场探索桃花源|`src/activities/Farm30TanSuoTaoHuaYuan.jsc`|[activityPrograms.js:1702](../web/backend/src/shark/activityPrograms.js#L1702)|
|`farm_tongnianjiyi`|`true`|农场童年记忆|`src/activities/Farm30TongNianJiYi.jsc`|[activityPrograms.js:1802](../web/backend/src/shark/activityPrograms.js#L1802)、[ringRoster.ts:29](../web/backend/src/shark/ringRoster.ts#L29)|
|`farm_tongnianjiyi_exchange`|`true`|农场童年记忆|`src/activities/Farm30TongNianJiYi.jsc`|[activityPrograms.js:1880](../web/backend/src/shark/activityPrograms.js#L1880)|
|`farm_vipdaygift`|`true`|农场VIP每日礼包|`src/activities/Farm30VipDayGift.jsc`|[ringRoster.ts:30](../web/backend/src/shark/ringRoster.ts#L30)、[tomatoRoster.ts:50](../web/backend/src/shark/tomatoRoster.ts#L50)|
|`farm_vipgift`|`true`|农场VIP礼包|`src/activities/Farm30VipGift.jsc`|[ringRoster.ts:31](../web/backend/src/shark/ringRoster.ts#L31)、[tomatoRoster.ts:51](../web/backend/src/shark/tomatoRoster.ts#L51)|
|`farm_weiduan_week_gift`|`true`|农场新微端礼包|`src/activities/Farm30WeiDuanGift.jsc`|[ringRoster.ts:37](../web/backend/src/shark/ringRoster.ts#L37)、[tomatoRoster.ts:52](../web/backend/src/shark/tomatoRoster.ts#L52)|
|`farm_xianhuangdianjiang`|`true`|农场仙皇点将|`src/activities/Farm30XianHuangDianJiang.jsc`|[activityPrograms.js:2015](../web/backend/src/shark/activityPrograms.js#L2015)、[ringRoster.ts:32](../web/backend/src/shark/ringRoster.ts#L32)|
|`farm_xianhuangdianjiang_bet`|`true`|农场仙皇点将|`src/activities/Farm30XianHuangDianJiang.jsc`|[activityPrograms.js:2032](../web/backend/src/shark/activityPrograms.js#L2032)|
|`farm_xianhuangdianjiang_exchange`|`true`|农场仙皇点将|`src/activities/Farm30XianHuangDianJiang.jsc`|[activityPrograms.js:2074](../web/backend/src/shark/activityPrograms.js#L2074)|
|`farm_xincunhongbao`|`true`|农场新春红包|`src/activities/Farm30XinCunHongBao.jsc`|[activityPrograms.js:2156](../web/backend/src/shark/activityPrograms.js#L2156)、[ringRoster.ts:33](../web/backend/src/shark/ringRoster.ts#L33)|
|`farm_xincunhongbao_exchange`|`true`|农场新春红包|`src/activities/Farm30XinCunHongBao.jsc`|[activityPrograms.js:2202](../web/backend/src/shark/activityPrograms.js#L2202)|
|`farm_xinxiangshicheng`|`true`|农场新想饰成|`src/activities/Farm30XinXiangShiCheng.jsc`|[activityPrograms.js:2267](../web/backend/src/shark/activityPrograms.js#L2267)、[ringRoster.ts:38](../web/backend/src/shark/ringRoster.ts#L38)|
|`farm_xinxiangshicheng_exchange`|`true`|农场新想饰成|`src/activities/Farm30XinXiangShiCheng.jsc`|[activityPrograms.js:2329](../web/backend/src/shark/activityPrograms.js#L2329)|
|`farm_yellow_gift`|`true`|农场黄钻礼包|`src/activities/Farm30YellowGift.jsc`|[ringRoster.ts:34](../web/backend/src/shark/ringRoster.ts#L34)、[tomatoRoster.ts:56](../web/backend/src/shark/tomatoRoster.ts#L56)|
|`farm_yuedulibao`|`true`|农场月度礼包|`src/activities/Farm30YueDuLiBao.jsc`|[ringRoster.ts:35](../web/backend/src/shark/ringRoster.ts#L35)、[tomatoRoster.ts:57](../web/backend/src/shark/tomatoRoster.ts#L57)|
|`farm_zhaocaimao`|`true`|农场招财猫|`src/activities/Farm30ZhaoCaiMao.jsc`|[activityPrograms.js:2380](../web/backend/src/shark/activityPrograms.js#L2380)、[ringRoster.ts:36](../web/backend/src/shark/ringRoster.ts#L36)|
|`farm_zhoukouling`|`true`|农场周口令|`src/activities/Farm30ZhouKouLing.jsc`|[ringRoster.ts:7](../web/backend/src/shark/ringRoster.ts#L7)、[tomatoRoster.ts:59](../web/backend/src/shark/tomatoRoster.ts#L59)|
|`farm_zhouyifanpai`|`true`|农场周一翻牌|`src/activities/Farm30ZhouYiFanPai.jsc`|[ringRoster.ts:41](../web/backend/src/shark/ringRoster.ts#L41)、[tomatoRoster.ts:60](../web/backend/src/shark/tomatoRoster.ts#L60)|
|`farm_sevenqiandao`|`true`|农场七日签到|`src/activities/Farm7QianDao.jsc`|[ringRoster.ts:94](../web/backend/src/shark/ringRoster.ts#L94)、[tomatoRoster.ts:61](../web/backend/src/shark/tomatoRoster.ts#L61)|
|`farm_friend`|`true`|农场唤友重聚|`src/activities/FarmFriend.jsc`|[activityPrograms.js:2454](../web/backend/src/shark/activityPrograms.js#L2454)、[ringRoster.ts:98](../web/backend/src/shark/ringRoster.ts#L98)|
|`farm_friend_no`|`true`|农场唤友重聚|`src/activities/FarmFriend.jsc`|[activityPrograms.js:2531](../web/backend/src/shark/activityPrograms.js#L2531)|
|`farm_jingzuanmijing`|`true`|农场晶池聚韵|`src/activities/FarmJingZuanMiJing.jsc`|[ringRoster.ts:103](../web/backend/src/shark/ringRoster.ts#L103)、[tomatoRoster.ts:63](../web/backend/src/shark/tomatoRoster.ts#L63)|
|`farm_lingshi`|`true`|农场喜迎周年|`src/activities/FarmLingShi.jsc`|[ringRoster.ts:104](../web/backend/src/shark/ringRoster.ts#L104)、[tomatoRoster.ts:64](../web/backend/src/shark/tomatoRoster.ts#L64)|
|`farm_muguang`|`true`|农场暮光传记|`src/activities/FarmMuGuang.jsc`|[activityPrograms.js:2561](../web/backend/src/shark/activityPrograms.js#L2561)、[ringActivities.ts:154](../web/backend/src/shark/ringActivities.ts#L154)|
|`farm_muguang_exchange`|`true`|农场暮光传记|`src/activities/FarmMuGuang.jsc`|[activityPrograms.js:2695](../web/backend/src/shark/activityPrograms.js#L2695)、[ringActivities.ts:182](../web/backend/src/shark/ringActivities.ts#L182)|
|`app_farm_partConversion`|`false`|矿山工具转换器|`src/activities/FarmPartConversion.jsc`|[activityPrograms.js:2775](../web/backend/src/shark/activityPrograms.js#L2775)、[activitySchedule.ts:124](../web/backend/src/shark/activitySchedule.ts#L124)|
|`app_farm_partConversion_exTime`|`"21:30"`|矿山工具转换器|`src/activities/FarmPartConversion.jsc`|[activityPrograms.js:2811](../web/backend/src/shark/activityPrograms.js#L2811)|
|`app_farm_partConversion_order_xsmpy`|`"3,2,6,1,4,5"`|矿山工具转换器|未命中|[activityPrograms.js:2740](../web/backend/src/shark/activityPrograms.js#L2740)|
|`app_farm_partConversion_order_gjsp`|`"1,4,2,3,5,6"`|矿山工具转换器|未命中|[activityPrograms.js:2740](../web/backend/src/shark/activityPrograms.js#L2740)|
|`app_farm_partConversion_order_cjjj`|`"1,4,2,3,5,6"`|矿山工具转换器|未命中|[activityPrograms.js:2740](../web/backend/src/shark/activityPrograms.js#L2740)|
|`app_farm_partConversion_tools_xsmpy`|`["红色招聘券","绿色招聘券","小勇气瓶","小生命瓶"]`|矿山工具转换器|未命中|[activityPrograms.js:2740](../web/backend/src/shark/activityPrograms.js#L2740)|
|`app_farm_partConversion_tools_gjsp`|`["工具碎片","钉子","木板","钉锤"]`|矿山工具转换器|未命中|[activityPrograms.js:2740](../web/backend/src/shark/activityPrograms.js#L2740)|
|`app_farm_partConversion_tools_cjjj`|`["炼金石","钛矿山碎片1级","财宝山碎片","赤晶结晶"]`|矿山工具转换器|未命中|[activityPrograms.js:2740](../web/backend/src/shark/activityPrograms.js#L2740)|
|`farm_spring`|`true`|农场春节礼包|`src/activities/FarmSpring.jsc`|[activityPrograms.js:2972](../web/backend/src/shark/activityPrograms.js#L2972)、[ringRoster.ts:101](../web/backend/src/shark/ringRoster.ts#L101)|
|`farm_wuhuamixin`|`true`|农场物华弥新|`src/activities/FarmWuHuaMiXin.jsc`|[activityPrograms.js:3055](../web/backend/src/shark/activityPrograms.js#L3055)、[ringRoster.ts:95](../web/backend/src/shark/ringRoster.ts#L95)|
|`farm_wuhuamixin_exchange`|`true`|农场物华弥新|`src/activities/FarmWuHuaMiXin.jsc`|[activityPrograms.js:3156](../web/backend/src/shark/activityPrograms.js#L3156)|
|`farm_yanlingchouka`|`true`|农场言灵抽卡|`src/activities/FarmYanLingChouKa.jsc`|[activityPrograms.js:3332](../web/backend/src/shark/activityPrograms.js#L3332)、[ringRoster.ts:99](../web/backend/src/shark/ringRoster.ts#L99)|
|`farm_yanlingchouka_exchange`|`true`|农场言灵抽卡|`src/activities/FarmYanLingChouKa.jsc`|[activityPrograms.js:3439](../web/backend/src/shark/activityPrograms.js#L3439)|
|`farm_yanlingchouka_free`|`true`|农场言灵抽卡|`src/activities/FarmYanLingChouKa.jsc`|[activityPrograms.js:3379](../web/backend/src/shark/activityPrograms.js#L3379)|
|`farm_yanling`|`true`|农场言灵签到|`src/activities/FarmYanLingSign.jsc`|[activityPrograms.js:3572](../web/backend/src/shark/activityPrograms.js#L3572)、[ringRoster.ts:109](../web/backend/src/shark/ringRoster.ts#L109)|
|`app_farm_activitymineunearth`|`true`|矿山限时分享礼|`src/activities/MineActivitymineunearth.jsc`|[activityPrograms.js:3660](../web/backend/src/shark/activityPrograms.js#L3660)、[ringRoster.ts:56](../web/backend/src/shark/ringRoster.ts#L56)|
|`app_farm_activitymineunearthChange`|`true`|矿山限时分享礼|`src/activities/MineActivitymineunearth.jsc`|[activityPrograms.js:3697](../web/backend/src/shark/activityPrograms.js#L3697)|
|`app_farm_caibi`|`true`|矿山幸运彩币|`src/activities/MineCaiBi.jsc`|[activityPrograms.js:3748](../web/backend/src/shark/activityPrograms.js#L3748)、[ringRoster.ts:92](../web/backend/src/shark/ringRoster.ts#L92)|
|`app_farm_kaogushidai`|`true`|矿山考古时代|`src/activities/MineKaoGuShiDai.jsc`|[activityPrograms.js:3813](../web/backend/src/shark/activityPrograms.js#L3813)、[ringRoster.ts:90](../web/backend/src/shark/ringRoster.ts#L90)|
|`app_farm_tangguo`|`true`|矿山矿工糖果|`src/activities/MineTangGuo.jsc`|[activityPrograms.js:3877](../web/backend/src/shark/activityPrograms.js#L3877)、[ringRoster.ts:91](../web/backend/src/shark/ringRoster.ts#L91)|
|`kaikaile_enable`|`false`|矿山宝石抽奖|`src/activities/MineBaoShiChouJiang.jsc`|[gemLottery.ts:16](../web/backend/src/shark/gemLottery.ts#L16)、[tomatoRoster.ts:72](../web/backend/src/shark/tomatoRoster.ts#L72)|
|`kaikaile_method`|`"1,1"`|矿山宝石抽奖|`src/activities/MineBaoShiChouJiang.jsc`|[gemLottery.ts:13](../web/backend/src/shark/gemLottery.ts#L13)、[activitiesSuite.ts:1484](../web/backend/src/workers/modules/activitiesSuite.ts#L1484)|
|`kaikaile_open_count`|`""`|矿山宝石抽奖|`src/activities/MineBaoShiChouJiang.jsc`|[gemLottery.ts:14](../web/backend/src/shark/gemLottery.ts#L14)、[activitiesSuite.ts:1485](../web/backend/src/workers/modules/activitiesSuite.ts#L1485)|
|`kaikaile_exchange_list`|`""`|矿山宝石抽奖|`src/activities/MineBaoShiChouJiang.jsc`|[gemLottery.ts:64](../web/backend/src/shark/gemLottery.ts#L64)、[activitiesSuite.ts:1486](../web/backend/src/workers/modules/activitiesSuite.ts#L1486)|
|`kaikaile_ticket_target`|`""`|矿山宝石抽奖|`src/activities/MineBaoShiChouJiang.jsc`|[gemLottery.ts:45](../web/backend/src/shark/gemLottery.ts#L45)、[activitiesSuite.ts:1486](../web/backend/src/workers/modules/activitiesSuite.ts#L1486)|
|`kaikaile_reserve_baoshi`|`""`|矿山宝石抽奖|`src/activities/MineBaoShiChouJiang.jsc`|[gemLottery.ts:44](../web/backend/src/shark/gemLottery.ts#L44)、[activitiesSuite.ts:1485](../web/backend/src/workers/modules/activitiesSuite.ts#L1485)|
|`kaikaile_the_last_day`|`false`|矿山宝石抽奖|`src/activities/MineBaoShiChouJiang.jsc`|[gemLottery.ts:67](../web/backend/src/shark/gemLottery.ts#L67)、[activitiesSuite.ts:1487](../web/backend/src/workers/modules/activitiesSuite.ts#L1487)|
|`pasture_baohuhuanjing`|`true`|牧场保护环境|`src/activities/PastureBaoHuHuanJing.jsc`|[activityPrograms.js:3942](../web/backend/src/shark/activityPrograms.js#L3942)、[ringRoster.ts:62](../web/backend/src/shark/ringRoster.ts#L62)|
|`pasture_baohuhuanjing_exchange`|`true`|牧场保护环境|`src/activities/PastureBaoHuHuanJing.jsc`|[activityPrograms.js:4028](../web/backend/src/shark/activityPrograms.js#L4028)|
|`pasture_bingxuediaoyu`|`true`|牧场冰雪钓鱼|`src/activities/PastureBingXueDiaoYu.jsc`|[tomatoRoster.ts:77](../web/backend/src/shark/tomatoRoster.ts#L77)|
|`pasture_bingxuediaoyu_exchange`|`true`|牧场冰雪钓鱼|`src/activities/PastureBingXueDiaoYu.jsc`|[activitiesSuite.ts:145](../web/backend/src/workers/modules/activitiesSuite.ts#L145)|
|`pasture_buchanggift`|`true`|牧场全民礼包|`src/activities/PastureBuChangGift.jsc`|[ringRoster.ts:58](../web/backend/src/shark/ringRoster.ts#L58)、[tomatoRoster.ts:78](../web/backend/src/shark/tomatoRoster.ts#L78)|
|`pasture_christmas_luck_gift`|`true`|牧场冰雪好运礼|`src/activities/PastureChristmasLuckGift.jsc`|[activityPrograms.js:4086](../web/backend/src/shark/activityPrograms.js#L4086)、[ringRoster.ts:63](../web/backend/src/shark/ringRoster.ts#L63)|
|`pasture_christmas_luck_gift_exchange`|`true`|牧场冰雪好运礼|`src/activities/PastureChristmasLuckGift.jsc`|[activityPrograms.js:4262](../web/backend/src/shark/activityPrograms.js#L4262)|
|`farm_hualingmijing`|`true`|牧场花灵秘境|`src/activities/PastureHuaLingMiJing.jsc`|[ringRoster.ts:110](../web/backend/src/shark/ringRoster.ts#L110)、[tomatoRoster.ts:80](../web/backend/src/shark/tomatoRoster.ts#L80)|
|`pasture_biaoyanentrance`|`true`|牧场欢乐表演季|`src/activities/PastureHuanLeBiaoYanJi.jsc`|[activityPrograms.js:4306](../web/backend/src/shark/activityPrograms.js#L4306)、[ringRoster.ts:86](../web/backend/src/shark/ringRoster.ts#L86)|
|`pasture_huoyuelibao`|`true`|牧场活跃大礼包|`src/activities/PastureHuoYueLiBao.jsc`|[activityPrograms.js:4378](../web/backend/src/shark/activityPrograms.js#L4378)、[ringRoster.ts:74](../web/backend/src/shark/ringRoster.ts#L74)|
|`pasture_jinglingbaoku`|`true`|牧场精灵宝库|`src/activities/PastureJingLingBaoKu.jsc`|[ringRoster.ts:84](../web/backend/src/shark/ringRoster.ts#L84)、[tomatoRoster.ts:83](../web/backend/src/shark/tomatoRoster.ts#L83)|
|`pasture_jinglingmibao`|`true`|牧场精灵秘宝|`src/activities/PastureJingLingMiBao.jsc`|[activityPrograms.js:4458](../web/backend/src/shark/activityPrograms.js#L4458)、[ringRoster.ts:77](../web/backend/src/shark/ringRoster.ts#L77)|
|`pasture_jinglingmibao_exchange`|`true`|牧场精灵秘宝|`src/activities/PastureJingLingMiBao.jsc`|[activityPrograms.js:4503](../web/backend/src/shark/activityPrograms.js#L4503)|
|`jing_ling_qi_yu_raffle`|`true`|牧场精灵奇遇|`src/activities/PastureJingLingQiYu.jsc`|[activityPrograms.js:4672](../web/backend/src/shark/activityPrograms.js#L4672)|
|`pasture_jing_ling_qi_yu`|`true`|牧场精灵奇遇|`src/activities/PastureJingLingQiYu.jsc`|[activityPrograms.js:4605](../web/backend/src/shark/activityPrograms.js#L4605)、[ringRoster.ts:69](../web/backend/src/shark/ringRoster.ts#L69)|
|`pasture_jing_ling_qi_yu_exchange`|`true`|牧场精灵奇遇|`src/activities/PastureJingLingQiYu.jsc`|[activityPrograms.js:4720](../web/backend/src/shark/activityPrograms.js#L4720)|
|`pasture_jiugongge_signin`|`true`|牧场幸运九宫格|`src/activities/PastureJiuGongGe.jsc`|[ringRoster.ts:57](../web/backend/src/shark/ringRoster.ts#L57)、[tomatoRoster.ts:86](../web/backend/src/shark/tomatoRoster.ts#L86)|
|`pasture_jubaopeng`|`true`|牧场聚宝盆|`src/activities/PastureJuBaoPeng.jsc`|[activityPrograms.js:4782](../web/backend/src/shark/activityPrograms.js#L4782)、[ringRoster.ts:87](../web/backend/src/shark/ringRoster.ts#L87)|
|`pasture_kuoqindemoli`|`true`|牧场口琴的魔力|`src/activities/PastureKouQinDeMoLi.jsc`|[activityPrograms.js:4841](../web/backend/src/shark/activityPrograms.js#L4841)、[ringRoster.ts:75](../web/backend/src/shark/ringRoster.ts#L75)|
|`pasture_kuoqindemoli_exchange`|`true`|牧场口琴的魔力|`src/activities/PastureKouQinDeMoLi.jsc`|[activityPrograms.js:4926](../web/backend/src/shark/activityPrograms.js#L4926)|
|`pasture_kuanghuanli`|`true`|牧场狂欢礼|`src/activities/PastureKuangHuanLi.jsc`|[activityPrograms.js:5005](../web/backend/src/shark/activityPrograms.js#L5005)、[ringRoster.ts:79](../web/backend/src/shark/ringRoster.ts#L79)|
|`pasture_lian_huan`|`true`|牧场精灵联欢|`src/activities/PastureLianHuan.jsc`|[activityPrograms.js:5141](../web/backend/src/shark/activityPrograms.js#L5141)、[ringRoster.ts:67](../web/backend/src/shark/ringRoster.ts#L67)|
|`pasture_liangpiaoyueka`|`true`|牧场粮票月卡|`src/activities/PastureLiangPiaoYueKa.jsc`|[activityPrograms.js:5077](../web/backend/src/shark/activityPrograms.js#L5077)、[ringRoster.ts:72](../web/backend/src/shark/ringRoster.ts#L72)|
|`pasture_month_signin`|`true`|牧场月度签到|`src/activities/PastureMonthSignin.jsc`|[ringRoster.ts:66](../web/backend/src/shark/ringRoster.ts#L66)、[tomatoRoster.ts:92](../web/backend/src/shark/tomatoRoster.ts#L92)|
|`pasture_qiaoguanzi`|`true`|牧场敲罐子|`src/activities/PastureQiaoGuanZi.jsc`|[ringRoster.ts:65](../web/backend/src/shark/ringRoster.ts#L65)、[tomatoRoster.ts:93](../web/backend/src/shark/tomatoRoster.ts#L93)|
|`pasture_qinlaomuchangzhu`|`true`|牧场风云录|`src/activities/PastureQinLaoMuChangZhu.jsc`|[ringRoster.ts:68](../web/backend/src/shark/ringRoster.ts#L68)、[tomatoRoster.ts:94](../web/backend/src/shark/tomatoRoster.ts#L94)|
|`pasture_quanefanli`|`true`|牧场全额返利购|`src/activities/PastureQuanEFanLi.jsc`|[ringRoster.ts:81](../web/backend/src/shark/ringRoster.ts#L81)、[tomatoRoster.ts:95](../web/backend/src/shark/tomatoRoster.ts#L95)|
|`pasture_yuedu`|`true`|牧场SS精灵|`src/activities/PastureSSJingLing.jsc`|[activityPrograms.js:5669](../web/backend/src/shark/activityPrograms.js#L5669)、[ringRoster.ts:89](../web/backend/src/shark/ringRoster.ts#L89)|
|`pasture_shenmitaoguan`|`true`|牧场神秘的陶罐|`src/activities/PastureShenMiDeTaoGuan.jsc`|[activityPrograms.js:5250](../web/backend/src/shark/activityPrograms.js#L5250)、[ringRoster.ts:70](../web/backend/src/shark/ringRoster.ts#L70)|
|`pasture_shenmitaoguan_exchange`|`true`|牧场神秘的陶罐|`src/activities/PastureShenMiDeTaoGuan.jsc`|[activityPrograms.js:5350](../web/backend/src/shark/activityPrograms.js#L5350)|
|`pasture_shouhuo_shiguang`|`true`|牧场收获时光|`src/activities/PastureShouHuoShiGuang.jsc`|[activityPrograms.js:5431](../web/backend/src/shark/activityPrograms.js#L5431)、[ringRoster.ts:64](../web/backend/src/shark/ringRoster.ts#L64)|
|`pasture_shouhuo_shiguang_exchange`|`false`|牧场收获时光|`src/activities/PastureShouHuoShiGuang.jsc`|[activityPrograms.js:5517](../web/backend/src/shark/activityPrograms.js#L5517)|
|`pasture_shouhuo_shiguang_list`|`""`|牧场收获时光|`src/activities/PastureShouHuoShiGuang.jsc`|[activityPrograms.js:5520](../web/backend/src/shark/activityPrograms.js#L5520)|
|`pasture_shouhuo_shiguang_lp`|`false`|牧场收获时光|`src/activities/PastureShouHuoShiGuang.jsc`|[activityPrograms.js:5527](../web/backend/src/shark/activityPrograms.js#L5527)|
|`pasture_springfestival`|`true`|牧场新春活动|`src/activities/PastureSpringFestival.jsc`|[activityPrograms.js:5588](../web/backend/src/shark/activityPrograms.js#L5588)、[ringRoster.ts:100](../web/backend/src/shark/ringRoster.ts#L100)|
|`pasture_springfestival_exchange`|`true`|牧场新春活动|`src/activities/PastureSpringFestival.jsc`|[activityPrograms.js:5622](../web/backend/src/shark/activityPrograms.js#L5622)|
|`pasture_superraceweek`|`true`|牧场超级比赛周|`src/activities/PastureSuperRaceWeek.jsc`|[activityPrograms.js:5742](../web/backend/src/shark/activityPrograms.js#L5742)、[ringRoster.ts:113](../web/backend/src/shark/ringRoster.ts#L113)|
|`pasture_tianziweilie`|`true`|牧场天子围猎|`src/activities/PastureTianZiWeiLie.jsc`|[activityPrograms.js:5810](../web/backend/src/shark/activityPrograms.js#L5810)、[ringRoster.ts:80](../web/backend/src/shark/ringRoster.ts#L80)|
|`pasture_vipxingyunli`|`true`|牧场VIP幸运礼|`src/activities/PastureVIPXingYunLi.jsc`|[ringRoster.ts:60](../web/backend/src/shark/ringRoster.ts#L60)、[tomatoRoster.ts:102](../web/backend/src/shark/tomatoRoster.ts#L102)|
|`pasture_vipdaygift`|`true`|牧场每日VIP礼包|`src/activities/PastureVipDayGift.jsc`|[ringRoster.ts:59](../web/backend/src/shark/ringRoster.ts#L59)、[tomatoRoster.ts:103](../web/backend/src/shark/tomatoRoster.ts#L103)|
|`pasture_vipgift`|`true`|牧场VIP礼包|`src/activities/PastureVipGift.jsc`|[activityPrograms.js:5867](../web/backend/src/shark/activityPrograms.js#L5867)、[ringRoster.ts:78](../web/backend/src/shark/ringRoster.ts#L78)|
|`pasture_weiduan_gift`|`true`|牧场微端礼包|`src/activities/PastureWeiDuanGift.jsc`|[ringRoster.ts:85](../web/backend/src/shark/ringRoster.ts#L85)、[tomatoRoster.ts:105](../web/backend/src/shark/tomatoRoster.ts#L105)|
|`pasture_xincunhongbao`|`true`|牧场集福送好礼|`src/activities/PastureXinCunHongBao.jsc`|[activityPrograms.js:5955](../web/backend/src/shark/activityPrograms.js#L5955)、[ringRoster.ts:61](../web/backend/src/shark/ringRoster.ts#L61)|
|`pasture_xincunhongbao_exchange`|`true`|牧场集福送好礼|`src/activities/PastureXinCunHongBao.jsc`|[activityPrograms.js:5996](../web/backend/src/shark/activityPrograms.js#L5996)|
|`pasture_xingyunxiaohaixing`|`true`|牧场幸运小海星|`src/activities/PastureXingYunXiaoHaiXing.jsc`|[activityPrograms.js:6069](../web/backend/src/shark/activityPrograms.js#L6069)、[ringRoster.ts:82](../web/backend/src/shark/ringRoster.ts#L82)|
|`pasture_xingyunxiaohaixing_exchange`|`true`|牧场幸运小海星|`src/activities/PastureXingYunXiaoHaiXing.jsc`|[activityPrograms.js:6173](../web/backend/src/shark/activityPrograms.js#L6173)|
|`pasture_xingzuoxingyunzhu`|`true`|牧场星座幸运珠|`src/activities/PastureXingZuoXingYunZhu.jsc`|[activityPrograms.js:6243](../web/backend/src/shark/activityPrograms.js#L6243)、[ringRoster.ts:73](../web/backend/src/shark/ringRoster.ts#L73)|
|`pasture_xingzuoxingyunzhu_exchange`|`true`|牧场星座幸运珠|`src/activities/PastureXingZuoXingYunZhu.jsc`|[activityPrograms.js:6354](../web/backend/src/shark/activityPrograms.js#L6354)|
|`pasture_yellow_gift`|`true`|牧场黄钻礼包|`src/activities/PastureYellowGift.jsc`|[tomatoRoster.ts:109](../web/backend/src/shark/tomatoRoster.ts#L109)、[activitiesSuite.ts:722](../web/backend/src/workers/modules/activitiesSuite.ts#L722)|
|`pasture_youyuanxunbao`|`true`|牧场游园寻宝|`src/activities/PastureYouYuanXunBao.jsc`|[activityPrograms.js:6430](../web/backend/src/shark/activityPrograms.js#L6430)、[ringRoster.ts:71](../web/backend/src/shark/ringRoster.ts#L71)|
|`pasture_youyuanxunbao_exchange`|`true`|牧场游园寻宝|`src/activities/PastureYouYuanXunBao.jsc`|[activityPrograms.js:6469](../web/backend/src/shark/activityPrograms.js#L6469)|
|`pasture_yulinglingzhu`|`true`|牧场御灵领主|`src/activities/PastureYuLinLingZhu.jsc`|[ringRoster.ts:88](../web/backend/src/shark/ringRoster.ts#L88)、[tomatoRoster.ts:111](../web/backend/src/shark/tomatoRoster.ts#L111)|
|`pasture_biaoyanyueka`|`true`|牧场表演体力月卡|`src/activities/PastureYueKa.jsc`|[ringRoster.ts:83](../web/backend/src/shark/ringRoster.ts#L83)、[tomatoRoster.ts:112](../web/backend/src/shark/tomatoRoster.ts#L112)|
|`pasture_zhounianqingdian`|`true`|牧场周年庆典|`src/activities/PastureZhouNianQingDian.jsc`|[ringRoster.ts:76](../web/backend/src/shark/ringRoster.ts#L76)、[tomatoRoster.ts:113](../web/backend/src/shark/tomatoRoster.ts#L113)|
|`fsrm`|`{"enable":false,"auto_search":false,"agree_model":0,"invite_qq_list":""}`|浮生若梦（每天早上10点后开始自动处理）|`src/activities/ActivityFuShengRuoMeng.jsc`|[activityPrograms.js:5](../web/backend/src/shark/activityPrograms.js#L5)、[activitySchedule.ts:125](../web/backend/src/shark/activitySchedule.ts#L125)|
|`yylm`|`{"enable":false,"auto_jump":false,"auto_get":false,"auto_get_rank_gift":false,"agree_model":0,"invite_qq_list":""}`|鱼跃龙门（每天早上10点后开始自动处理）|`src/activities/ActivityYuYueLongMen.jsc`|[activityPrograms.js:625](../web/backend/src/shark/activityPrograms.js#L625)、[activitySchedule.ts:125](../web/backend/src/shark/activitySchedule.ts#L125)|
|`sjms`|`{"enable":false,"free":false,"cook":false,"cook_area":[],"map":false,"meishi":false,"xunzhang":false}`|舌尖美食（活动最后一天20点后随缘提交刷新，有更高要求请提前手动）|`src/activities/ActivitySheJianMeiShi.jsc`|[activityPrograms.js:170](../web/backend/src/shark/activityPrograms.js#L170)、[activitySchedule.ts:125](../web/backend/src/shark/activitySchedule.ts#L125)|
|`farm_backgift`|`true`|农场感恩回馈|`src/activities/FarmBackGift.jsc`|[tomatoRoster.ts:114](../web/backend/src/shark/tomatoRoster.ts#L114)|
|`farm_muguang_gongde`|`true`|农场暮光传记|`src/activities/FarmMuGuang.jsc`|[activityPrograms.js:2610](../web/backend/src/shark/activityPrograms.js#L2610)|
|`farm_muguang_dianji`|`true`|农场暮光传记|`src/activities/FarmMuGuang.jsc`|[activityPrograms.js:2658](../web/backend/src/shark/activityPrograms.js#L2658)|

<a id="rules-04"></a>

## 4　农场仓库作物果实锁定、解锁[朝暮夕阳]@5.0

**原包说明**　农场仓库作物果实锁定、解锁。此插件正处于测试中，介意者请勿使用

**本地执行差异与待验项**　原插件读取节气种子、果实及成鱼，依九类配置选择操作。旧插件入口仅读取两份仓库数据。本次已接入分类执行器，并隔离原生面板的自定义 ID 和默认锁定本期节气选项。原版 fruitLock 在周四 14 点之前直接返回，插件手动执行也走这条判断。插件路径现保留写入后的两秒间隔、数字 ID 顺序及同一仓库快照的跨分类判断。原包用订单鱼名表查其他鱼的名称，查不到就跳过，故“其他成鱼解锁”在这类输入上没有写入。离线回放已将原版 fruitLock 与本地逐请求比对，覆盖类别重叠、乱序库存与名单外成鱼。

SHA-256 `e7756b17ff703e203ea18b31960f2209e71ec30df19f008b70c4f69668534665`。[原包main.jsc](../_shark/%E5%86%9C%E5%9C%BA%E4%BB%93%E5%BA%93%E4%BD%9C%E7%89%A9%E6%9E%9C%E5%AE%9E%E9%94%81%E5%AE%9A%E3%80%81%E8%A7%A3%E9%94%81%5B%E6%9C%9D%E6%9A%AE%E5%A4%95%E9%98%B3%5D%405.0/main.jsc) · [原包panel.vue](../_shark/%E5%86%9C%E5%9C%BA%E4%BB%93%E5%BA%93%E4%BD%9C%E7%89%A9%E6%9E%9C%E5%AE%9E%E9%94%81%E5%AE%9A%E3%80%81%E8%A7%A3%E9%94%81%5B%E6%9C%9D%E6%9A%AE%E5%A4%95%E9%98%B3%5D%405.0/panel.vue) · [原包rule.vue](../_shark/%E5%86%9C%E5%9C%BA%E4%BB%93%E5%BA%93%E4%BD%9C%E7%89%A9%E6%9E%9C%E5%AE%9E%E9%94%81%E5%AE%9A%E3%80%81%E8%A7%A3%E9%94%81%5B%E6%9C%9D%E6%9A%AE%E5%A4%95%E9%98%B3%5D%405.0/rule.vue)

**规则页按钮**　九项选择框旁有一处问号，解释“特殊情况以外”排除哪些类别。鼠标悬停或键盘聚焦可查看提示。[仓库界面验收](shark-plugins/04.md)

**原包执行文件（1）**　`main.jsc`

|规则项|原始默认值|功能或活动|原包执行文件中的同名标识¹|本地后端同名标识²|
|---|---|---|---|---|
|`isLock2`|规则页|本期节气作物果实锁定、解锁操作 选项|`main.jsc`|[storageLock.ts:105](../web/backend/src/workers/modules/storageLock.ts#L105)|
|`isLock3`|规则页|往期节气作物果实解锁操作 选项|`main.jsc`|[storageLock.ts:106](../web/backend/src/workers/modules/storageLock.ts#L106)|
|`isLock1`|规则页|舌尖上的美食活动作物果实锁定、解锁操作 选项|`main.jsc`|[storageLock.ts:105](../web/backend/src/workers/modules/storageLock.ts#L105)|
|`isLock4`|规则页|农场运输机订单作物果实锁定、解锁操作 选项|`main.jsc`|[storageLock.ts:106](../web/backend/src/workers/modules/storageLock.ts#L106)|
|`isLock5`|规则页|农场小摊作物果实锁定、解锁操作|`main.jsc`|[storageLock.ts:107](../web/backend/src/workers/modules/storageLock.ts#L107)|
|`isLock6`|规则页|农场加工坊作物果实锁定、解锁操作|`main.jsc`|[storageLock.ts:107](../web/backend/src/workers/modules/storageLock.ts#L107)|
|`isLock8`|规则页|农场订单小屋作物果实和成鱼锁定、解锁操作|`main.jsc`|[storageLock.ts:108](../web/backend/src/workers/modules/storageLock.ts#L108)|
|`isLock9`|规则页|农场牧草锁定、解锁操作|`main.jsc`|[storageLock.ts:109](../web/backend/src/workers/modules/storageLock.ts#L109)|
|`isLock7`|规则页|特殊情况以外的作物果实和成鱼解锁操作|`main.jsc`|[storageLock.ts:108](../web/backend/src/workers/modules/storageLock.ts#L108)|

<a id="rules-05"></a>

## 5　农场助手[毛巴马]@0.7.5

**原包说明**　作者未填写。

**本地执行差异与待验项**　本地入口分别分派普通地、节气、偷种、VIP 土地、花园、小仙和好友工作轮。普通地的仓库锁已用 04 与 05 两种执行顺序核对。地块操作优先级和面板验收见[农场助手分项记录](shark-plugins/05.md)。

SHA-256 `22bf02516a282f0f9f0fddaf694744b6146beaf19009d9d64a4980bb32379be9`。[原包main.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/main.jsc) · [原包panel.vue](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/panel.vue) · [原包rule.vue](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/rule.vue)

**原版可直接辨识的按钮**　查询种子、免费刷新、操作、🔄 刷新、刷小仙、删除、+ 添加施肥规则、+ 添加种植规则、→全部、+ 添加新规则、取消、确定、展开全部、收缩全部、确认

**界面调用的宿主方法（静态名称）**　`getShowData`、`getGardenShowData`、`getVipShowData`、`getJieqiShowData`、`getXiaoxianShowData`、`refreshXiaoxian`、`searchCrop`、`refreshShop`、`shopExchange`、`@getXmlConfigElement`、`@getCropConfigs`

**原包执行文件（23）**　`main.jsc`、`src/config.jsc`、`src/handle.jsc`、`src/logic.jsc`、`src/model.jsc`、`src/request.jsc`、`src/slim-state.jsc`、`src/utils.jsc`、`src/friend-farm/handle.jsc`、`src/friend-farm/logic.jsc`、`src/friend-farm/scanner.jsc`、`src/garden/config.jsc`、`src/garden/handle.jsc`、`src/garden/logic.jsc`、`src/garden/model.jsc`、`src/garden/utils.jsc`、`src/jieqi/config.jsc`、`src/jieqi/handle.jsc`、`src/jieqi/logic.jsc`、`src/jieqi/model.jsc`、`src/xiaoxian/config.jsc`、`src/xiaoxian/handle.jsc`、`src/xiaoxian/logic.jsc`

|规则项|原始默认值|功能或活动|原包执行文件中的同名标识¹|本地后端同名标识²|
|---|---|---|---|---|
|`version`|`"0.7.5"`|规则存档中的插件版本号|`src/logic.jsc`|[activityPlayerClient.ts:4](../web/backend/src/shark/activityPlayerClient.ts#L4)、[activityPrograms.js:919](../web/backend/src/shark/activityPrograms.js#L919)|
|`money_coupon_change`|`""`|每日金币兑换点券 · 关 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/rule.vue#L1140)|`src/logic.jsc`|[ordinary.js:103](../web/backend/src/shark/farmHelper/ordinary.js#L103)、[scheduler.ts:2334](../web/backend/src/workers/scheduler.ts#L2334)|
|`keep_health`|`false`|自动除虫、除草和浇水 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/rule.vue#L1188)|`src/logic.jsc`|[ordinary.js:343](../web/backend/src/shark/farmHelper/ordinary.js#L343)|
|`seed_lock`|`""`|锁定种子 · 种子id(多个用,分隔) [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/rule.vue#L1160)|`src/logic.jsc`|[ordinary.js:28](../web/backend/src/shark/farmHelper/ordinary.js#L28)|
|`fruit_lock`|`""`|锁定果实 · 种子id(多个用,分隔) [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/rule.vue#L1164)|`src/logic.jsc`|[ordinary.js:31](../web/backend/src/shark/farmHelper/ordinary.js#L31)|
|`fruit_sale`|`""`|售出果实 · 种子id(多个用,分隔) [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/rule.vue#L1168)|`src/logic.jsc`|[ordinary.js:31](../web/backend/src/shark/farmHelper/ordinary.js#L31)|
|`reclaim_upgrade_land`|`[]`|土地扩建和升级 · 无 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/rule.vue#L1172)|`src/logic.jsc`|[ordinary.js:630](../web/backend/src/shark/farmHelper/ordinary.js#L630)、[scheduler.ts:2336](../web/backend/src/workers/scheduler.ts#L2336)|
|`harvest_delay`|`0`|延迟收获 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/rule.vue#L1261)|`src/logic.jsc`|[ordinary.js:367](../web/backend/src/shark/farmHelper/ordinary.js#L367)、[farmHelperVipLand.ts:88](../web/backend/src/workers/modules/farmHelperVipLand.ts#L88)|
|`harvest_refuse`|`false`|禁止收获 开启后手套收获和延迟收获将停用 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/rule.vue#L1215)|`src/logic.jsc`|[ordinary.js:271](../web/backend/src/shark/farmHelper/ordinary.js#L271)、[farmHelperVipLand.ts:87](../web/backend/src/workers/modules/farmHelperVipLand.ts#L87)|
|`scarify_refuse`|`false`|禁止铲地 铲地后会清除土地上的作物 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/rule.vue#L1208)|`src/logic.jsc`|[ordinary.js:416](../web/backend/src/shark/farmHelper/ordinary.js#L416)、[farmHelperVipLand.ts:87](../web/backend/src/workers/modules/farmHelperVipLand.ts#L87)|
|`glove_use_plan`|`[]`|手套使用日程安排 选择使用手套收获的日期，不选则每天都用 · 无 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/rule.vue#L1252)|`src/logic.jsc`|[ordinary.js:271](../web/backend/src/shark/farmHelper/ordinary.js#L271)|
|`farm_use_bronzeglove`|`false`|青铜手套 使用青铜手套收割节气种子 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/rule.vue#L1237)|`src/logic.jsc`|[ordinary.js:271](../web/backend/src/shark/farmHelper/ordinary.js#L271)、[farmHelperVipLand.ts:88](../web/backend/src/workers/modules/farmHelperVipLand.ts#L88)|
|`farm_use_goldglove`|`false`|黄金手套 使用黄金手套收割节气种子 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/rule.vue#L1244)|`src/logic.jsc`|[ordinary.js:271](../web/backend/src/shark/farmHelper/ordinary.js#L271)、[farmHelperVipLand.ts:88](../web/backend/src/workers/modules/farmHelperVipLand.ts#L88)|
|`farm_fertilize`|`[]`|普通地块的阶段施肥规则列表|`src/logic.jsc`|[ordinary.js:79](../web/backend/src/shark/farmHelper/ordinary.js#L79)|
|`farm_preharvest_fertilize`|`[]`|普通地块收获前施肥规则列表|`src/logic.jsc`|[ordinary.js:85](../web/backend/src/shark/farmHelper/ordinary.js#L85)|
|`farm_plant`|`[]`|普通地块种植方案列表|`src/logic.jsc`|[ordinary.js:55](../web/backend/src/shark/farmHelper/ordinary.js#L55)|
|`farm_buy_seed`|`false`|自动购买种子 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/rule.vue#L1192)|`src/logic.jsc`|[ordinary.js:463](../web/backend/src/shark/farmHelper/ordinary.js#L463)、[farmHelperVipLand.ts:87](../web/backend/src/workers/modules/farmHelperVipLand.ts#L87)|
|`farm_judge_score`|`false`|领取每日农场评价奖励 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/rule.vue#L1128)|`src/logic.jsc`|[ordinary.js:125](../web/backend/src/shark/farmHelper/ordinary.js#L125)、[scheduler.ts:2334](../web/backend/src/workers/scheduler.ts#L2334)|
|`farm_yingyangye_task`|`false`|领取营养液任务完成奖励 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/rule.vue#L1132)|`src/logic.jsc`|[ordinary.js:133](../web/backend/src/shark/farmHelper/ordinary.js#L133)、[scheduler.ts:3398](../web/backend/src/workers/scheduler.ts#L3398)|
|`farm_yingyangye_freebuy`|`false`|免费购买一次营养液 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/rule.vue#L1136)|`src/logic.jsc`|[ordinary.js:133](../web/backend/src/shark/farmHelper/ordinary.js#L133)、[scheduler.ts:3399](../web/backend/src/workers/scheduler.ts#L3399)|
|`vip_buy_fertilizer`|`false`|[年黄钻&#124;VIP] 领满普通肥料 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/rule.vue#L1146)|`src/logic.jsc`|[ordinary.js:155](../web/backend/src/shark/farmHelper/ordinary.js#L155)、[scheduler.ts:2335](../web/backend/src/workers/scheduler.ts#L2335)|
|`coupon_buy_fertilizer`|`0`|高速化肥库存低于此值时查点券商店，点券足够时买高速化肥礼包；0 关闭|`src/logic.jsc`|[ordinary.js:104](../web/backend/src/shark/farmHelper/ordinary.js#L104)、[scheduler.ts:2335](../web/backend/src/workers/scheduler.ts#L2335)|
|`farm_exp_mode`|`"off"`|牧草刷经验 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/rule.vue#L1197)|`src/logic.jsc`|[ordinary.js:314](../web/backend/src/shark/farmHelper/ordinary.js#L314)、[scheduler.ts:2333](../web/backend/src/workers/scheduler.ts#L2333)|
|`farm_enable`|`true`|农场种植 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/rule.vue#L2084)|`src/logic.jsc`|[engine.ts:433](../web/backend/src/shark/engine.ts#L433)、[host.ts:62](../web/backend/src/shark/farmHelper/host.ts#L62)|
|`friend_farm_enable`|`false`|自动为好友除虫、除草和浇水 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/rule.vue#L1658)|`src/friend-farm/logic.jsc`|[engine.ts:466](../web/backend/src/shark/engine.ts#L466)、[farmHelperFriends.ts:27](../web/backend/src/shark/farmHelperFriends.ts#L27)|
|`friend_farm_scan_modes`|`[]`|扫描范围 · 无 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/rule.vue#L1662)|`src/friend-farm/logic.jsc`|[engine.ts:108](../web/backend/src/shark/engine.ts#L108)、[farmHelperFriends.ts:26](../web/backend/src/shark/farmHelperFriends.ts#L26)|
|`friend_farm_friends`|`""`|好友QQ · QQ号（多个用非数字分隔） [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/rule.vue#L1678)|`src/friend-farm/logic.jsc`|[engine.ts:109](../web/backend/src/shark/engine.ts#L109)、[farmHelperFriends.ts:89](../web/backend/src/shark/farmHelperFriends.ts#L89)|
|`friend_farm_interval`|`1800`|好友农场扫描间隔 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/rule.vue#L2096)|`src/friend-farm/logic.jsc`|[engine.ts:110](../web/backend/src/shark/engine.ts#L110)、[scheduler.ts:2343](../web/backend/src/workers/scheduler.ts#L2343)|
|`friend_farm_show_all`|`false`|好友农场显示全量好友 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/rule.vue#L2107)|未命中|未命中|
|`garden_enable`|`true`|启用:|`src/garden/logic.jsc`|[engine.ts:452](../web/backend/src/shark/engine.ts#L452)、[farmHelperGarden.ts:240](../web/backend/src/shark/farmHelperGarden.ts#L240)|
|`garden_lands`|`[1,2,3,4,5,6,7,8,9,10]`|VIP 土地种植（迷人藤）:|`src/garden/logic.jsc`|[farmHelperGarden.ts:45](../web/backend/src/shark/farmHelperGarden.ts#L45)|
|`garden_old_lands`|`[]`|注意注意!这个功能是冲榜用的,新手玩家不要开!!!|`src/garden/logic.jsc`、`src/garden/model.jsc`|[farmHelperGarden.ts:46](../web/backend/src/shark/farmHelperGarden.ts#L46)、[panelRows.js:22](../web/backend/src/shark/farmHelper/panelRows.js#L22)|
|`garden_left_day_use_time_tool`|`1`|还剩几天就要用延时药水 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/rule.vue#L1564)|`src/garden/logic.jsc`|[farmHelperGarden.ts:161](../web/backend/src/shark/farmHelperGarden.ts#L161)|
|`garden_use_time_tool_until_ml`|`500`|魅力值多少才不用延时药水 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/rule.vue#L1567)|`src/garden/logic.jsc`|[farmHelperGarden.ts:160](../web/backend/src/shark/farmHelperGarden.ts#L160)|
|`garden_auto_calculate`|`true`|精养模式 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/rule.vue#L1541)|`src/garden/logic.jsc`|[farmHelperGarden.ts:98](../web/backend/src/shark/farmHelperGarden.ts#L98)、[scheduler.ts:2350](../web/backend/src/workers/scheduler.ts#L2350)|
|`garden_max_count`|`50`|药水使用次数 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/rule.vue#L1574)|`src/garden/logic.jsc`|[farmHelperGarden.ts:139](../web/backend/src/shark/farmHelperGarden.ts#L139)、[scheduler.ts:2354](../web/backend/src/workers/scheduler.ts#L2354)|
|`garden_use_land_tool`|`true`|药水使用 · 使用土地药水 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/rule.vue#L1581)|`src/garden/logic.jsc`|[farmHelperGarden.ts:123](../web/backend/src/shark/farmHelperGarden.ts#L123)|
|`garden_land_tool_id`|`-1`|药水使用 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/rule.vue#L1582)|`src/garden/logic.jsc`|[farmHelperGarden.ts:125](../web/backend/src/shark/farmHelperGarden.ts#L125)|
|`garden_use_speed_tool`|`false`|药水使用 · 使用加速药水 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/rule.vue#L1596)|`src/garden/logic.jsc`|[farmHelperGarden.ts:140](../web/backend/src/shark/farmHelperGarden.ts#L140)|
|`garden_use_leaf_tool`|`true`|药水使用 · 使用花叶药水 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/rule.vue#L1589)|`src/garden/logic.jsc`|[farmHelperGarden.ts:149](../web/backend/src/shark/farmHelperGarden.ts#L149)|
|`garden_use_cd_tool`|`false`|药水使用 · 使用冷却药水 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/rule.vue#L1597)|`src/garden/logic.jsc`|[farmHelperGarden.ts:145](../web/backend/src/shark/farmHelperGarden.ts#L145)|
|`garden_leaf_tool_id`|`24`|药水使用 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/rule.vue#L1590)|`src/garden/logic.jsc`|[farmHelperGarden.ts:152](../web/backend/src/shark/farmHelperGarden.ts#L152)、[scheduler.ts:2354](../web/backend/src/workers/scheduler.ts#L2354)|
|`garden_auto_show`|`false`|花园 · 自动展示魅力值最高的迷人藤(新手别开) [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/rule.vue#L1625)|`src/garden/logic.jsc`|[farmHelperGarden.ts:65](../web/backend/src/shark/farmHelperGarden.ts#L65)、[scheduler.ts:2351](../web/backend/src/workers/scheduler.ts#L2351)|
|`garden_auto_sale`|`true`|仓库 · 自动出售花藤 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/rule.vue#L1633)|未命中|未命中|
|`garden_save_amount`|`0`|保留数量:|`src/garden/logic.jsc`、`src/garden/model.jsc`|[farmHelperGarden.ts:49](../web/backend/src/shark/farmHelperGarden.ts#L49)、[panelRows.js:11](../web/backend/src/shark/farmHelper/panelRows.js#L11)|
|`garden_sale_max_ml`|`500`|魅力值高于多少不出售:|`src/garden/logic.jsc`、`src/garden/model.jsc`|[farmHelperGarden.ts:48](../web/backend/src/shark/farmHelperGarden.ts#L48)、[panelRows.js:9](../web/backend/src/shark/farmHelper/panelRows.js#L9)|
|`garden_auto_upgrade`|`true`|花园 · 自动升级花园 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/rule.vue#L1611)|`src/garden/logic.jsc`|[farmHelperGarden.ts:168](../web/backend/src/shark/farmHelperGarden.ts#L168)、[scheduler.ts:2350](../web/backend/src/workers/scheduler.ts#L2350)|
|`garden_upgrade_level_max`|`100`|至:|`src/garden/logic.jsc`|[farmHelperGarden.ts:168](../web/backend/src/shark/farmHelperGarden.ts#L168)、[scheduler.ts:2352](../web/backend/src/workers/scheduler.ts#L2352)|
|`garden_save_vcoin_amount`|`140000`|升级后有效V币至少保留:|`src/garden/logic.jsc`|[farmHelperGarden.ts:171](../web/backend/src/shark/farmHelperGarden.ts#L171)、[scheduler.ts:2352](../web/backend/src/workers/scheduler.ts#L2352)|
|`garden_debug`|`false`|调试 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/rule.vue#L1649)|`src/garden/logic.jsc`|[farmHelperGarden.ts:277](../web/backend/src/shark/farmHelperGarden.ts#L277)|
|`vip_plant`|`[]`|VIP 花园地块种植方案列表|`src/logic.jsc`|[farmHelperVipLand.ts:86](../web/backend/src/workers/modules/farmHelperVipLand.ts#L86)|
|`vip_fertilize`|`[]`|VIP 花园阶段施肥规则列表|`src/logic.jsc`|[ordinary.js:90](../web/backend/src/shark/farmHelper/ordinary.js#L90)、[farmHelperVipLand.ts:86](../web/backend/src/workers/modules/farmHelperVipLand.ts#L86)|
|`vip_preharvest_fertilize`|`[]`|VIP 花园收获前施肥规则列表|`src/logic.jsc`|[ordinary.js:96](../web/backend/src/shark/farmHelper/ordinary.js#L96)、[farmHelperVipLand.ts:86](../web/backend/src/workers/modules/farmHelperVipLand.ts#L86)|
|`jieqi_enable`|`false`|节气系统 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/rule.vue#L2090)|`src/jieqi/handle.jsc`、`src/jieqi/logic.jsc`|[engine.ts:434](../web/backend/src/shark/engine.ts#L434)、[host.ts:62](../web/backend/src/shark/farmHelper/host.ts#L62)|
|`seed_daily`|`false`|领取每日节气种子 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/rule.vue#L1703)|`src/jieqi/logic.jsc`|[seasonal.js:100](../web/backend/src/shark/farmHelper/seasonal.js#L100)|
|`score_reward`|`false`|领取积分奖励 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/rule.vue#L1707)|`src/jieqi/logic.jsc`|[seasonal.js:241](../web/backend/src/shark/farmHelper/seasonal.js#L241)、[timeFarmSuite.ts:289](../web/backend/src/workers/modules/timeFarmSuite.ts#L289)|
|`steal_seed`|`false`|偷节气种子 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/rule.vue#L1899)|`src/jieqi/logic.jsc`|[engine.ts:435](../web/backend/src/shark/engine.ts#L435)、[host.ts:62](../web/backend/src/shark/farmHelper/host.ts#L62)|
|`steal_way`|`1`|节气种子偷取模式；旧全局值供周配置兼容读取|`src/jieqi/logic.jsc`|[engine.ts:99](../web/backend/src/shark/engine.ts#L99)、[seasonal.js:379](../web/backend/src/shark/farmHelper/seasonal.js#L379)|
|`steal_fallback_hour`|`22`|兜底时间（时） [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/rule.vue#L1908)|`src/jieqi/logic.jsc`|[seasonal.js:791](../web/backend/src/shark/farmHelper/seasonal.js#L791)|
|`steal_list`|`{"seed1":0,"seed2":0,"seed3":0,"seed4":0}`|节气种子自定义数量表；周配置分别设置四类种子|`src/jieqi/logic.jsc`|[engine.ts:100](../web/backend/src/shark/engine.ts#L100)、[seasonal.js:380](../web/backend/src/shark/farmHelper/seasonal.js#L380)|
|`steal_friend`|`""`|优先好友QQ · QQ号（多个用非数字分隔） [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/rule.vue#L1903)|`src/jieqi/logic.jsc`|[seasonal.js:668](../web/backend/src/shark/farmHelper/seasonal.js#L668)|
|`tool_exchange`|`[]`|商店道具兑换 · 无 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/rule.vue#L1924)|`src/jieqi/logic.jsc`|[seasonal.js:254](../web/backend/src/shark/farmHelper/seasonal.js#L254)|
|`tool_exchange_when`|`"1"`|兑换时机 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/rule.vue#L1930)|`src/jieqi/logic.jsc`|[seasonal.js:258](../web/backend/src/shark/farmHelper/seasonal.js#L258)|
|`skill_upgrade`|`[]`|升级技能组 · 选择要升级的技能组 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/rule.vue#L1946)|`src/jieqi/logic.jsc`|[seasonal.js:286](../web/backend/src/shark/farmHelper/seasonal.js#L286)|
|`weekset`|`{"week1":{"score_limit":0,"special_order":"","normal_order":"","order_submit_limit":"","order_abandon_when":"","steal_way":1,"steal_list":{"seed1":0,"seed2":0,"seed3":0,"seed4":0}},"week2":{"score_limit":0,"special_order":"","normal_order":"","order_submit_limit":"","order_abandon_when":"","steal_way":1,"steal_list":{"seed1":0,"seed2":0,"seed3":0,"seed4":0}},"week3":{"score_limit":0,"special_order":"","normal_order":"","order_submit_limit":"","order_abandon_when":"","steal_way":1,"steal_list":{"seed1":0,"seed2":0,"seed3":0,"seed4":0}},"week4":{"score_limit":0,"special_order":"","normal_order":"","order_submit_limit":"","order_abandon_when":"","steal_way":1,"steal_list":{"seed1":0,"seed2":0,"seed3":0,"seed4":0}}}`|分周保存特殊订单、普通订单、放弃时机与四类节气种子偷取策略|`src/jieqi/logic.jsc`|[engine.ts:95](../web/backend/src/shark/engine.ts#L95)、[seasonal.js:39](../web/backend/src/shark/farmHelper/seasonal.js#L39)|
|`xiaoxian_enable`|`false`|启用:|`src/xiaoxian/handle.jsc`|[engine.ts:459](../web/backend/src/shark/engine.ts#L459)、[farmHelperImmortals.ts:42](../web/backend/src/shark/farmHelperImmortals.ts#L42)|
|`xiaoxian_modules`|`[]`|功能选择 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/rule.vue#L2047)|`src/xiaoxian/logic.jsc`|[farmHelperImmortals.ts:72](../web/backend/src/shark/farmHelperImmortals.ts#L72)、[scheduler.ts:2323](../web/backend/src/workers/scheduler.ts#L2323)|
|`xiaoxian_dedicate`|`[]`|供奉哪些小仙 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/rule.vue#L2053)|`src/xiaoxian/logic.jsc`|[farmHelperImmortals.ts:81](../web/backend/src/shark/farmHelperImmortals.ts#L81)、[scheduler.ts:2324](../web/backend/src/workers/scheduler.ts#L2324)|
|`xiaoxian_add_friends`|`[]`|添加好友策略 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/rule.vue#L2061)|`src/xiaoxian/logic.jsc`|[farmHelperImmortals.ts:127](../web/backend/src/shark/farmHelperImmortals.ts#L127)、[scheduler.ts:2324](../web/backend/src/workers/scheduler.ts#L2324)|
|`xiaoxian_delete_friend`|`false`|异常好友处理 · 供奉提示非互为好友时自动删除该好友 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/rule.vue#L2073)|`src/xiaoxian/logic.jsc`|[farmHelperImmortals.ts:114](../web/backend/src/shark/farmHelperImmortals.ts#L114)、[scheduler.ts:2325](../web/backend/src/workers/scheduler.ts#L2325)|
|`xiaoxian_interval`|`1800`|添加间隔时间(秒) [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/rule.vue#L2070)|`src/xiaoxian/logic.jsc`|[farmHelperImmortals.ts:51](../web/backend/src/shark/farmHelperImmortals.ts#L51)、[xiaoxian.ts:16](../web/backend/src/shark/farmPlugin/xiaoxian.ts#L16)|

<a id="rules-06"></a>

## 6　农场土地种植[戒]@1.6.3

**原包说明**　全新版本

**本地执行差异与待验项**　原包提供 checkAuth 回调，规则页挂载调用已注释。当前插件关闭种植时零请求，启用后由独立到期检查执行。原生土地入口已改用同一执行器。工作轮、四个面板处理器、旧规则兼容与日期边界见[土地种植验收](shark-plugins/06.md)。

SHA-256 `22d17e06c975e4b7f22bed1e4494b2656f63ddc6482792779d81738147208c55`。[原包main.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%9C%9F%E5%9C%B0%E7%A7%8D%E6%A4%8D%5B%E6%88%92%5D%401.6.3/main.jsc) · [原包panel.vue](../_shark/%E5%86%9C%E5%9C%BA%E5%9C%9F%E5%9C%B0%E7%A7%8D%E6%A4%8D%5B%E6%88%92%5D%401.6.3/panel.vue) · [原包rule.vue](../_shark/%E5%86%9C%E5%9C%BA%E5%9C%9F%E5%9C%B0%E7%A7%8D%E6%A4%8D%5B%E6%88%92%5D%401.6.3/rule.vue)

**原版可直接辨识的按钮**　秒熟、铲除、一键秒熟农场作物、一键铲除农场作物、铲除时光作物、秒熟时光作物、查询

**界面调用的宿主方法（静态名称）**　`getShowData`、`update`、`eradicate`、`cookedInSeconds`、`checkAuth`、`@getCropConfigs`

**原包执行文件（5）**　`handle.jsc`、`main.jsc`、`src/logic.jsc`、`src/simpleCrypto.jsc`、`src/utils.jsc`

|规则项|原始默认值|功能或活动|原包执行文件中的同名标识¹|本地后端同名标识²|
|---|---|---|---|---|
|`enable`|`false`|清单声明的启用标志，默认关闭；具体启停路径需与宿主一起核验|未命中|[activityPrograms.js:5](../web/backend/src/shark/activityPrograms.js#L5)、[activitySchedule.ts:125](../web/backend/src/shark/activitySchedule.ts#L125)|
|`delayHarvest`|`0`|延迟收获(s) · 请输入延迟收获时间（秒） [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%9C%9F%E5%9C%B0%E7%A7%8D%E6%A4%8D%5B%E6%88%92%5D%401.6.3/rule.vue#L734)|`src/logic.jsc`|[landPlant.ts:374](../web/backend/src/shark/landPlant.ts#L374)|
|`purchaseJieQiLimit`|`1`|购买数量上限 · 请输入购买数量上限 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%9C%9F%E5%9C%B0%E7%A7%8D%E6%A4%8D%5B%E6%88%92%5D%401.6.3/rule.vue#L418)|`src/logic.jsc`|[landPlant.ts:335](../web/backend/src/shark/landPlant.ts#L335)、[farmLandPlant.ts:56](../web/backend/src/workers/modules/farmLandPlant.ts#L56)|
|`visible`|`true`|显示不重要功能 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%9C%9F%E5%9C%B0%E7%A7%8D%E6%A4%8D%5B%E6%88%92%5D%401.6.3/rule.vue#L804)|未命中|[farmFriendChat.ts:89](../web/backend/src/workers/modules/farmFriendChat.ts#L89)、[guardFeeding.ts:43](../web/backend/src/workers/modules/guardFeeding.ts#L43)|
|`autoBuySeeds`|`true`|自动购买种子 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%9C%9F%E5%9C%B0%E7%A7%8D%E6%A4%8D%5B%E6%88%92%5D%401.6.3/rule.vue#L505)|`src/logic.jsc`|[landPlant.ts:372](../web/backend/src/shark/landPlant.ts#L372)、[timeFarm.ts:706](../web/backend/src/shark/timeFarm.ts#L706)|
|`priorityPlanting`|规则页|种植方案 · 请选择种植方案 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%9C%9F%E5%9C%B0%E7%A7%8D%E6%A4%8D%5B%E6%88%92%5D%401.6.3/rule.vue#L379)|`src/logic.jsc`|[landPlant.ts:429](../web/backend/src/shark/landPlant.ts#L429)、[farmLandPlant.ts:54](../web/backend/src/workers/modules/farmLandPlant.ts#L54)|
|`encrypted`|规则页|规则页保存的激活信息，用于查询授权状态|`src/simpleCrypto.jsc`、`src/utils.jsc`|[dreamArena.ts:141](../web/backend/src/shark/dreamArena.ts#L141)、[dreamArenaPackage.ts:98](../web/backend/src/shark/dreamArenaPackage.ts#L98)|
|`fertilizeMode`|规则页|施肥模式 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%9C%9F%E5%9C%B0%E7%A7%8D%E6%A4%8D%5B%E6%88%92%5D%401.6.3/rule.vue#L520)|`src/logic.jsc`|[engine.ts:113](../web/backend/src/shark/engine.ts#L113)、[landPlant.ts:468](../web/backend/src/shark/landPlant.ts#L468)|
|`fertilizeInterval`|规则页|施肥间隔(分钟) · 请输入施肥间隔(分钟) [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%9C%9F%E5%9C%B0%E7%A7%8D%E6%A4%8D%5B%E6%88%92%5D%401.6.3/rule.vue#L529)|`src/logic.jsc`|[engine.ts:114](../web/backend/src/shark/engine.ts#L114)、[landPlant.ts:493](../web/backend/src/shark/landPlant.ts#L493)|
|`planting`|规则页|自动种植 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%9C%9F%E5%9C%B0%E7%A7%8D%E6%A4%8D%5B%E6%88%92%5D%401.6.3/rule.vue#L371)|`handle.jsc`、`main.jsc`、`src/logic.jsc`|[engine.ts:420](../web/backend/src/shark/engine.ts#L420)、[ordinary.js:1286](../web/backend/src/shark/farmHelper/ordinary.js#L1286)|
|`getJieQiSeed`|规则页|节气种子 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%9C%9F%E5%9C%B0%E7%A7%8D%E6%A4%8D%5B%E6%88%92%5D%401.6.3/rule.vue#L394)|`src/logic.jsc`|[landPlant.ts:318](../web/backend/src/shark/landPlant.ts#L318)、[timeFarm.ts:531](../web/backend/src/shark/timeFarm.ts#L531)|
|`purchaseJieQi`|规则页|购买节气种子 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%9C%9F%E5%9C%B0%E7%A7%8D%E6%A4%8D%5B%E6%88%92%5D%401.6.3/rule.vue#L409)|`src/logic.jsc`|[landPlant.ts:329](../web/backend/src/shark/landPlant.ts#L329)、[timeFarm.ts:541](../web/backend/src/shark/timeFarm.ts#L541)|
|`eradicate`|规则页|铲除上期节气 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%9C%9F%E5%9C%B0%E7%A7%8D%E6%A4%8D%5B%E6%88%92%5D%401.6.3/rule.vue#L427)|`handle.jsc`、`src/logic.jsc`|[landPlant.ts:456](../web/backend/src/shark/landPlant.ts#L456)|
|`instantCooked`|规则页|当期第一天节气秒熟 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%9C%9F%E5%9C%B0%E7%A7%8D%E6%A4%8D%5B%E6%88%92%5D%401.6.3/rule.vue#L435)|`src/logic.jsc`|[landPlant.ts:459](../web/backend/src/shark/landPlant.ts#L459)、[farmLandPlant.ts:60](../web/backend/src/workers/modules/farmLandPlant.ts#L60)|
|`priorityMissingFruit`|规则页|优先运输机订单 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%9C%9F%E5%9C%B0%E7%A7%8D%E6%A4%8D%5B%E6%88%92%5D%401.6.3/rule.vue#L447)|`src/logic.jsc`|[landPlant.ts:359](../web/backend/src/shark/landPlant.ts#L359)、[farmLandPlant.ts:54](../web/backend/src/workers/modules/farmLandPlant.ts#L54)|
|`planting_rules`|规则页|指定种植 · 示例: 1-6=8&#124;7-10=9&#124;11-20=#2 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%9C%9F%E5%9C%B0%E7%A7%8D%E6%A4%8D%5B%E6%88%92%5D%401.6.3/rule.vue#L494)|`src/logic.jsc`|[landPlant.ts:421](../web/backend/src/shark/landPlant.ts#L421)、[farmLandPlant.ts:53](../web/backend/src/workers/modules/farmLandPlant.ts#L53)|
|`fertilizeToolId`|规则页|施肥化肥 · 请选择化肥类型 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%9C%9F%E5%9C%B0%E7%A7%8D%E6%A4%8D%5B%E6%88%92%5D%401.6.3/rule.vue#L539)|`src/logic.jsc`|[landPlant.ts:469](../web/backend/src/shark/landPlant.ts#L469)、[farmLandPlant.ts:58](../web/backend/src/workers/modules/farmLandPlant.ts#L58)|
|`toolId`|规则页|每阶段施肥 · 请选择化肥类型 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%9C%9F%E5%9C%B0%E7%A7%8D%E6%A4%8D%5B%E6%88%92%5D%401.6.3/rule.vue#L555)|`src/logic.jsc`|[seasonal.js:266](../web/backend/src/shark/farmHelper/seasonal.js#L266)、[landPlant.ts:469](../web/backend/src/shark/landPlant.ts#L469)|
|`toolId_0_0`|规则页|一季度一阶段施肥 · 请选择化肥类型 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%9C%9F%E5%9C%B0%E7%A7%8D%E6%A4%8D%5B%E6%88%92%5D%401.6.3/rule.vue#L569)|未命中|未命中|
|`toolId_0_1`|规则页|一季度二阶段施肥 · 请选择化肥类型 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%9C%9F%E5%9C%B0%E7%A7%8D%E6%A4%8D%5B%E6%88%92%5D%401.6.3/rule.vue#L583)|未命中|未命中|
|`toolId_0_2`|规则页|一季度三阶段施肥 · 请选择化肥类型 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%9C%9F%E5%9C%B0%E7%A7%8D%E6%A4%8D%5B%E6%88%92%5D%401.6.3/rule.vue#L597)|未命中|未命中|
|`toolId_0_3`|规则页|一季度四阶段施肥 · 请选择化肥类型 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%9C%9F%E5%9C%B0%E7%A7%8D%E6%A4%8D%5B%E6%88%92%5D%401.6.3/rule.vue#L611)|未命中|未命中|
|`toolId_0_4`|规则页|一季度五阶段施肥 · 请选择化肥类型 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%9C%9F%E5%9C%B0%E7%A7%8D%E6%A4%8D%5B%E6%88%92%5D%401.6.3/rule.vue#L625)|未命中|未命中|
|`toolId_1_0`|规则页|二季度一阶段施肥 · 请选择化肥类型 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%9C%9F%E5%9C%B0%E7%A7%8D%E6%A4%8D%5B%E6%88%92%5D%401.6.3/rule.vue#L639)|未命中|未命中|
|`toolId_1_1`|规则页|二季度二阶段施肥 · 请选择化肥类型 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%9C%9F%E5%9C%B0%E7%A7%8D%E6%A4%8D%5B%E6%88%92%5D%401.6.3/rule.vue#L653)|未命中|未命中|
|`toolId_1_2`|规则页|二季度三阶段施肥 · 请选择化肥类型 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%9C%9F%E5%9C%B0%E7%A7%8D%E6%A4%8D%5B%E6%88%92%5D%401.6.3/rule.vue#L667)|未命中|未命中|
|`toolId_1_3`|规则页|二季度四阶段施肥 · 请选择化肥类型 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%9C%9F%E5%9C%B0%E7%A7%8D%E6%A4%8D%5B%E6%88%92%5D%401.6.3/rule.vue#L681)|未命中|未命中|
|`toolId_1_4`|规则页|二季度五阶段施肥 · 请选择化肥类型 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%9C%9F%E5%9C%B0%E7%A7%8D%E6%A4%8D%5B%E6%88%92%5D%401.6.3/rule.vue#L695)|未命中|未命中|
|`operateLand`|规则页|除草、浇水、除虫 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%9C%9F%E5%9C%B0%E7%A7%8D%E6%A4%8D%5B%E6%88%92%5D%401.6.3/rule.vue#L710)|`src/logic.jsc`|[landPlant.ts:377](../web/backend/src/shark/landPlant.ts#L377)、[farmLandPlant.ts:57](../web/backend/src/workers/modules/farmLandPlant.ts#L57)|
|`upgradeTheLand`|规则页|自动升级土地 · 请选择升级土地类型 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%9C%9F%E5%9C%B0%E7%A7%8D%E6%A4%8D%5B%E6%88%92%5D%401.6.3/rule.vue#L718)|`src/logic.jsc`|[landPlant.ts:521](../web/backend/src/shark/landPlant.ts#L521)、[farmLandPlant.ts:61](../web/backend/src/workers/modules/farmLandPlant.ts#L61)|
|`gloveHarvest`|规则页|使用手套收获 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%9C%9F%E5%9C%B0%E7%A7%8D%E6%A4%8D%5B%E6%88%92%5D%401.6.3/rule.vue#L750)|`src/logic.jsc`|[landPlant.ts:280](../web/backend/src/shark/landPlant.ts#L280)、[farmLandPlant.ts:59](../web/backend/src/workers/modules/farmLandPlant.ts#L59)|
|`gloveHarvestDate`|规则页|手套使用日期 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%9C%9F%E5%9C%B0%E7%A7%8D%E6%A4%8D%5B%E6%88%92%5D%401.6.3/rule.vue#L758)|`src/logic.jsc`|[landPlant.ts:283](../web/backend/src/shark/landPlant.ts#L283)、[farmLandPlant.ts:59](../web/backend/src/workers/modules/farmLandPlant.ts#L59)|
|`gloveHarvestJie`|规则页|节气全熟就使用手套 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%9C%9F%E5%9C%B0%E7%A7%8D%E6%A4%8D%5B%E6%88%92%5D%401.6.3/rule.vue#L773)|`src/logic.jsc`|[landPlant.ts:503](../web/backend/src/shark/landPlant.ts#L503)、[farmLandPlant.ts:59](../web/backend/src/workers/modules/farmLandPlant.ts#L59)|
|`instantCookedTwo`|规则页|秒熟第二季 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%9C%9F%E5%9C%B0%E7%A7%8D%E6%A4%8D%5B%E6%88%92%5D%401.6.3/rule.vue#L781)|`src/logic.jsc`|[landPlant.ts:460](../web/backend/src/shark/landPlant.ts#L460)、[farmLandPlant.ts:60](../web/backend/src/workers/modules/farmLandPlant.ts#L60)|
|`instantCookedTwoDate`|规则页|秒熟日期 [原文](../_shark/%E5%86%9C%E5%9C%BA%E5%9C%9F%E5%9C%B0%E7%A7%8D%E6%A4%8D%5B%E6%88%92%5D%401.6.3/rule.vue#L789)|`src/logic.jsc`|[landPlant.ts:461](../web/backend/src/shark/landPlant.ts#L461)、[farmLandPlant.ts:60](../web/backend/src/workers/modules/farmLandPlant.ts#L60)|

<a id="rules-07"></a>

## 7　守卫装备管理[佚名]@1.0.0

**原包说明**　自动获取守卫与装备数据（magicquery?act=2010058），按装备heroIndex归属分组显示每个守卫穿戴的装备 面板支持品质/部位筛选、品质星级等级排序、按守卫名称搜索 支持单件卸下与一键卸下全部装备 规则页支持按品质排除装备参与穿戴

**本地执行差异与待验项**　原包 runMain 启动时待命，点击同步后并行读取守卫及装备；遇双空结果时，原包可在一分钟内保留上次数据。已移除本地插件启动时额外发出的查询，并接入双空回包的一分钟快照复用。原包卸下后等待 0.5 秒，再同步判断装备是否已移出原守卫。仍在原守卫会直接报告未生效，其他异常最多尝试三次，重试间隔两秒。原包与本地的单件卸下均先同步归属。手动穿戴也与原包一致，插件品质规则只用于显示；本地魔法池独立设置的品质保护仍有效。批量卸下现按 110 秒操作预算留出最终同步时间，回读遇登录失效会中止。原版面板可按守卫、部位、品质筛选，并操作单件或全部装备。

SHA-256 `cce8cec524f5cfe8d247dfb9a3be0694462365b3483b2562051f88e3441dd274`。[原包main.jsc](../_shark/%E5%AE%88%E5%8D%AB%E8%A3%85%E5%A4%87%E7%AE%A1%E7%90%86%5B%E4%BD%9A%E5%90%8D%5D%401.0.0/main.jsc) · [原包panel.vue](../_shark/%E5%AE%88%E5%8D%AB%E8%A3%85%E5%A4%87%E7%AE%A1%E7%90%86%5B%E4%BD%9A%E5%90%8D%5D%401.0.0/panel.vue) · [原包rule.vue](../_shark/%E5%AE%88%E5%8D%AB%E8%A3%85%E5%A4%87%E7%AE%A1%E7%90%86%5B%E4%BD%9A%E5%90%8D%5D%401.0.0/rule.vue)

**原版可直接辨识的按钮**　同步数据、一键卸下所有装备、一键卸下、卸下、穿戴

**界面调用的宿主方法（静态名称）**　`getHeroEquipShowData`、`onManualSync`、`onUnequipOne`、`onUnequipHero`、`onUnequipAll`、`onEquipOne`

**原包执行文件（1）**　`main.jsc`

|规则项|原始默认值|功能或活动|原包执行文件中的同名标识¹|本地后端同名标识²|
|---|---|---|---|---|
|`enable`|`false`|清单声明的启用标志，默认关闭；具体启停路径需与宿主一起核验|未命中|[activityPrograms.js:5](../web/backend/src/shark/activityPrograms.js#L5)、[activitySchedule.ts:125](../web/backend/src/shark/activitySchedule.ts#L125)|
|`pluginVersion`|`"1.0.0"`|清单登记的插件版本号|未命中|未命中|
|`excludeQualities`|`[]`|穿戴装备时排除所选品质，可选普通、精良、史诗|`main.jsc`|[engine.ts:231](../web/backend/src/shark/engine.ts#L231)、[guardEquip.ts:23](../web/backend/src/workers/modules/guardEquip.ts#L23)|

<a id="rules-08"></a>

## 8　宝石合成[佚名]@1.1.0

**原包说明**　自动合成宝石, 规则页选择类型和目标等级, 面板页手动合成/一键合成/自动合成

**本地执行差异与待验项**　旧插件入口只查背包。本次接入合成与镶嵌执行器，读取该插件自己的类型、等级、镶嵌下限与守卫顺序，和原生装备操作共用同账号队列。原包 parseRules 只采用已选择的有效类型，清单初始间隔 6 小时，规则页遇无效间隔回退到 12 小时。本次已校正原生模块的默认类型、初始间隔及一等级目标的处理。服务端返回装备孔位时，本次修正会在下一孔前采用新快照；已移除本地单类型每轮 300 次上限，测试覆盖 301 次合成及服务端回传旧库存后继续合成。

原包后台镶嵌使用英文逗号拆分守卫和装备关键词，保留守卫编号 0、负数和重复项。原生设置曾将空格、中文逗号也当作分隔符，并过滤非正编号。插件入口现按原包解析；单轮合成后为整个守卫名单刷新一次库存，各守卫共享该轮的增减和服务端局部更新。原生入口继续支持旧配置的分隔符。已回放原包 parseRules、runMain 的首轮名单与快照顺序。原包 runMain 在进入循环前同步一次库存，空名单也会同步，普通后续轮沿用库存。插件执行器现保留跨轮库存与上轮决定的唤醒时间，逐项合并手动单次及批量操作回包，切换插件开关和重置账号会话时丢弃缓存。模拟时钟回归覆盖休眠期间缩短间隔、部分库存合并及重置。实际宿主重载和面板同步时机尚未实测。

原生面板以前把库存行的「合成」连到整轮自动合成。现在库存达到 3 颗时可对该行 ID 执行一次合成，或单独请求服务器批量合成。原包仅将数字 1 视为成功，单次操作遇数字 -10000 最多重试三次，批量操作收到同码即结束。最高级和同类型自动合成运行期间均拒绝手动操作。面板按红玛瑙、绿翡翠、蓝水晶、虎眼石分别保存目标等级。空值和无效输入回退到 8，超过 9 时取 9，1 级只保存目标。启动时只处理选中类型，重复启动被拒绝。停止在单次合成之间生效，已排队的旧任务无法覆盖同类型重启后的任务。运行期间启动按钮禁用并显示停止按钮。此时可修改下一次启动的目标等级，正在执行的任务沿用启动时的选择。不同类型的写入沿用本地装备队列，原宿主多类型同时运行的实际交错顺序未验收。已回放请求层空回包重试、面板首次快照和分按钮互斥。服务器有三颗而面板尚未同步时，原回调与本地启动自动合成都发出零次游戏请求。手动同步后再次启动才合成。[原包函数与本地手动入口回放](../web/backend/test/shark-gem-panel.test.mjs)

SHA-256 `654ba5b9b3b6110f9e870b78a8459c8c3b094eaba5cb45c480526178d1040b5a`。[原包main.jsc](../_shark/%E5%AE%9D%E7%9F%B3%E5%90%88%E6%88%90%5B%E4%BD%9A%E5%90%8D%5D%401.1.0/main.jsc) · [原包panel.vue](../_shark/%E5%AE%9D%E7%9F%B3%E5%90%88%E6%88%90%5B%E4%BD%9A%E5%90%8D%5D%401.1.0/panel.vue) · [原包rule.vue](../_shark/%E5%AE%9D%E7%9F%B3%E5%90%88%E6%88%90%5B%E4%BD%9A%E5%90%8D%5D%401.1.0/rule.vue)

**原版可直接辨识的按钮**　同步数据、逐孔卸载、逐孔装载、停止、合成、一键

**界面调用的宿主方法（静态名称）**　`getGemData`、`onManualSync`、`onManualSynth`、`onBatchSynth`、`onAutoSynth`、`onStopSynth`、`onUngemHero`、`onEmbedHero`

**原包执行文件（1）**　`main.jsc`

|规则项|原始默认值|功能或活动|原包执行文件中的同名标识¹|本地后端同名标识²|
|---|---|---|---|---|
|`gemTypes`|`[]`|① 要合成的宝石类型(可多选, 不选=不启用后台自动合成)|`main.jsc`|[gemSynth.ts:618](../web/backend/src/workers/modules/gemSynth.ts#L618)、[nativeSubsystems.ts:283](../web/backend/src/workers/nativeSubsystems.ts#L283)|
|`gemTargetLv`|`""`|② 合成目标等级(达到后停止, 仅对后台轮询生效)|`main.jsc`|[gemSynth.ts:627](../web/backend/src/workers/modules/gemSynth.ts#L627)、[scheduler.ts:2203](../web/backend/src/workers/scheduler.ts#L2203)|
|`roundGap`|`"6"`|③ 两轮间隔(小时, 默认12, 最大24)|`main.jsc`|[gemSynth.ts:611](../web/backend/src/workers/modules/gemSynth.ts#L611)、[scheduler.ts:2203](../web/backend/src/workers/scheduler.ts#L2203)|
|`embedOn`|规则页|④ 合成后自动镶嵌(默认开启)|`main.jsc`|[gemSynth.ts:234](../web/backend/src/workers/modules/gemSynth.ts#L234)、[scheduler.ts:2204](../web/backend/src/workers/scheduler.ts#L2204)|
|`embedLv`|规则页|⑤ 镶嵌宝石等级下限(只镶 ≥ 该等级的宝石, 默认7)|`main.jsc`|[gemSynth.ts:234](../web/backend/src/workers/modules/gemSynth.ts#L234)、[scheduler.ts:2204](../web/backend/src/workers/scheduler.ts#L2204)|
|`ungemThreshold`|规则页|⑥ 卸载保护阈值(自动流程只卸 &lt; 该等级的宝石, 默认7)|`main.jsc`|[gemSynth.ts:234](../web/backend/src/workers/modules/gemSynth.ts#L234)、[scheduler.ts:2204](../web/backend/src/workers/scheduler.ts#L2204)|
|`fallbackToLowLv`|规则页|⑨ 高等级宝石耗尽时降级镶低级(默认关)|`main.jsc`|[gemSynth.ts:236](../web/backend/src/workers/modules/gemSynth.ts#L236)、[scheduler.ts:2205](../web/backend/src/workers/scheduler.ts#L2205)|
|`priorityHeroes`|规则页|⑦ 指定守卫优先镶嵌(编号, 逗号分隔, 按顺序执行, 如: 17,88)|`main.jsc`|[gemSynth.ts:235](../web/backend/src/workers/modules/gemSynth.ts#L235)、[scheduler.ts:2206](../web/backend/src/workers/scheduler.ts#L2206)|
|`ignoreNames`|规则页|⑧ 忽略装备(装备名称包含关键词即跳过镶嵌, 逗号分隔, 如: 史诗狂战,游侠)|`main.jsc`|[gemSynth.ts:235](../web/backend/src/workers/modules/gemSynth.ts#L235)、[scheduler.ts:2205](../web/backend/src/workers/scheduler.ts#L2205)|

<a id="rules-09"></a>

## 9　家族科技升级[佚名]@1.0.0

**原包说明**　输入科技中文名自动升级，满级跳过，保留科技点

**本地执行差异与待验项**　旧插件入口查询家族主页和任务。本次已将插件入口接入同一升级执行器，使用原规则的科技顺序与保留点数，并在同账号升级未完成时拒绝重复启动。原包 manualUpgrade 通过 runTask 调用 doUpgrade，单项手动升级也要求现有科技点严格大于保留值加本次消耗。本次修正了原生单项升级在相等时仍提交的差异。插件查科技、查券、升级和回读现使用账号版本。原规则页挂载时把 0 显示为 30000，后台执行已保存的 0 时仍按零保留处理。

SHA-256 `d58ad99c4074c447b5b08c085623b79526231c55a66a25edc7e1b86d119c3a57`。[原包main.jsc](../_shark/%E5%AE%B6%E6%97%8F%E7%A7%91%E6%8A%80%E5%8D%87%E7%BA%A7%5B%E4%BD%9A%E5%90%8D%5D%401.0.0/main.jsc) · [原包panel.vue](../_shark/%E5%AE%B6%E6%97%8F%E7%A7%91%E6%8A%80%E5%8D%87%E7%BA%A7%5B%E4%BD%9A%E5%90%8D%5D%401.0.0/panel.vue) · [原包rule.vue](../_shark/%E5%AE%B6%E6%97%8F%E7%A7%91%E6%8A%80%E5%8D%87%E7%BA%A7%5B%E4%BD%9A%E5%90%8D%5D%401.0.0/rule.vue)

**规则页实际控件**　科技名称（可清空）、保留科技点及 22 项科技等级上限说明。“开始升级”位于模板注释内。本地另提供宿主级保存和执行按钮。

**界面调用的宿主方法（静态名称）**　`getShowData`、`manualUpgrade`

**原包执行文件（2）**　`main.jsc`、`src/utils.jsc`

|规则项|原始默认值|功能或活动|原包执行文件中的同名标识¹|本地后端同名标识²|
|---|---|---|---|---|
|`techName`|`""`|科技名|`main.jsc`|[familyTech.ts:343](../web/backend/src/workers/modules/familyTech.ts#L343)、[scheduler.ts:1891](../web/backend/src/workers/scheduler.ts#L1891)|
|`reservePoint`|`30000`|保留科技点|`main.jsc`|[scheduler.ts:1891](../web/backend/src/workers/scheduler.ts#L1891)|

<a id="rules-10"></a>

## 10　梦幻竞技场[戒]@1.3.2

**原包说明**　挖矿时间计算+竞技场指定PK

**本地执行差异与待验项**　原包 main.jsc 顶层按顺序独立检查六项规则：is_time 注册每日定时挑战，specify_qq 查指定对手，is_rank 监视排名，is_one 执行争第一，auto_team 和 up_team 分别调用 automaticTeam(1) 和 automaticTeam(0)。这些开关全部关闭时不会查询主页。各入口先检查插件授权；排名监视默认间隔 3600 秒，定时挑战从 time 读取时分秒。本地已移除无条件主页请求。六项调度、授权判断、矿山计算和 CSV 导出已有离线回放。指定次数扩增仅作离线计数，详见[竞技场分项验收](shark-plugins/10.md)。[原包授权分支回放](../web/backend/test/shark-dream-arena-gates.test.mjs)

**挖矿计算核对**　已移除本地对有效速度和矿石数额外设置的下限。用原包单队结果表达式逐项对照四级矿山耗时和产量，覆盖两种队型、低速、零速、空载及女巫加成。零速时原式可返回无穷大或 NaN，低载重时矿石数可为负。普通结晶与 605 号结晶还按 108 组等级和阶段组合回放。面板传入字符串队型：限时为 `'0'`，常驻为 `'1'`。已修正本地常驻字符串曾误用限时系数的问题。同一插件实例依次选限时、常驻、限时，样本一级矿山耗时为 57、82、82 分钟，第三次沿用常驻系数。另已回放队员属性、换装、支援位和技能，并在 Chromium 面板验证三种模式共 24 组导出条件，其中 9 组产生文件，15 组跳过下载。CSV 特殊字符与公式前缀的本地处理差异见[分包验收](shark-plugins/10.md)。[系数与换装回放](../web/backend/test/shark-dream-arena-replay.test.mjs) · [导出回放](../web/frontend/test/shark-dream-arena-panel.mjs)

**原版挖矿导出**　用模拟宿主覆盖三种队型、空队伍和导出开关。非空且启用时，文件名为「矿工数据_账号_限时.csv」「矿工数据_账号_常驻.csv」或「矿工数据_账号_基础信息.csv」。表头含 13 列，每行数据另有尾逗号，空值留白，数值零保留。总计行中，四级耗时按每队向上取整后乘三并累加，矿石数按每队向下取整后乘三并累加；职级与四项属性仅累加各队取整结果。见[原面板回放](../web/backend/test/shark-dream-arena-gates.test.mjs)。

SHA-256 `7bbbb5e7e026ae20471c2b51aacd24ec8912f5b4ece76f757f1ddb87ba9a9d36`。[原包main.jsc](../_shark/%E6%A2%A6%E5%B9%BB%E7%AB%9E%E6%8A%80%E5%9C%BA%5B%E6%88%92%5D%401.3.2/main.jsc) · [原包panel.vue](../_shark/%E6%A2%A6%E5%B9%BB%E7%AB%9E%E6%8A%80%E5%9C%BA%5B%E6%88%92%5D%401.3.2/panel.vue) · [原包rule.vue](../_shark/%E6%A2%A6%E5%B9%BB%E7%AB%9E%E6%8A%80%E5%9C%BA%5B%E6%88%92%5D%401.3.2/rule.vue)

**原版可直接辨识的按钮**　无限PK次数、一键下阵、一键上阵、导出矿工以及装备信息、导出限时队伍信息、导出常驻队伍信息、加载游戏中配置、激活

**界面调用的宿主方法（静态名称）**　`pkNum`、`clearTeam`、`calculationTime`、`@createDownload`、`isShow`、`checkAuth`、`loadingTeam`

**原包执行文件（6）**　`handle.jsc`、`main.jsc`、`simpleCrypto.jsc`、`utils.jsc`、`src/logic.jsc`、`src/miningTime.jsc`

|规则项|原始默认值|功能或活动|原包执行文件中的同名标识¹|本地后端同名标识²|
|---|---|---|---|---|
|`enable`|`false`|清单声明的启用标志，默认关闭；具体启停路径需与宿主一起核验|未命中|[activityPrograms.js:5](../web/backend/src/shark/activityPrograms.js#L5)、[activitySchedule.ts:125](../web/backend/src/shark/activitySchedule.ts#L125)|
|`pkPower`|`0`|自动攻击—排名战力设置 · 小于等于该战力攻击 [原文](../_shark/%E6%A2%A6%E5%B9%BB%E7%AB%9E%E6%8A%80%E5%9C%BA%5B%E6%88%92%5D%401.3.2/rule.vue#L312)|`src/logic.jsc`|[dreamArena.ts:388](../web/backend/src/shark/dreamArena.ts#L388)、[dreamArena.ts:245](../web/backend/src/workers/modules/dreamArena.ts#L245)|
|`pkQQPower`|`0`|自动攻击—QQ战力设置 · 小于等于该战力攻击 [原文](../_shark/%E6%A2%A6%E5%B9%BB%E7%AB%9E%E6%8A%80%E5%9C%BA%5B%E6%88%92%5D%401.3.2/rule.vue#L328)|`src/logic.jsc`|[dreamArena.ts:388](../web/backend/src/shark/dreamArena.ts#L388)、[dreamArena.ts:246](../web/backend/src/workers/modules/dreamArena.ts#L246)|
|`startTime`|`"12:00:00"`|自动攻击—启动时间|`src/logic.jsc`|[dreamArena.ts:240](../web/backend/src/shark/dreamArena.ts#L240)、[panelRows.js:345](../web/backend/src/shark/farmHelper/panelRows.js#L345)|
|`endTime`|`"22:00:00"`|自动攻击—结束时间|`src/logic.jsc`|[dreamArena.ts:242](../web/backend/src/shark/dreamArena.ts#L242)、[panelRows.js:349](../web/backend/src/shark/farmHelper/panelRows.js#L349)|
|`monthReward`|`true`|月排名已第一不运行 [原文](../_shark/%E6%A2%A6%E5%B9%BB%E7%AB%9E%E6%8A%80%E5%9C%BA%5B%E6%88%92%5D%401.3.2/rule.vue#L317)|`src/logic.jsc`|[dreamArena.ts:381](../web/backend/src/shark/dreamArena.ts#L381)、[desktopSignin.ts:29](../web/backend/src/workers/modules/desktopSignin.ts#L29)|
|`encrypted`|规则页|请输入激活码 [原文](../_shark/%E6%A2%A6%E5%B9%BB%E7%AB%9E%E6%8A%80%E5%9C%BA%5B%E6%88%92%5D%401.3.2/rule.vue#L499)|`handle.jsc`、`simpleCrypto.jsc`、`utils.jsc`、`src/logic.jsc`、`src/miningTime.jsc`|[dreamArena.ts:141](../web/backend/src/shark/dreamArena.ts#L141)、[dreamArenaPackage.ts:98](../web/backend/src/shark/dreamArenaPackage.ts#L98)|
|`group1`|规则页|竞技场第 1 支上阵队伍的位置与成员配置|`handle.jsc`、`src/logic.jsc`|[dreamArena.ts:109](../web/backend/src/shark/dreamArena.ts#L109)、[dreamArena.ts:171](../web/backend/src/workers/modules/dreamArena.ts#L171)|
|`group2`|规则页|竞技场第 2 支上阵队伍的位置与成员配置|`handle.jsc`、`src/logic.jsc`|[dreamArena.ts:109](../web/backend/src/shark/dreamArena.ts#L109)、[dreamArena.ts:172](../web/backend/src/workers/modules/dreamArena.ts#L172)|
|`group3`|规则页|竞技场第 3 支上阵队伍的位置与成员配置|`handle.jsc`、`src/logic.jsc`|[dreamArena.ts:109](../web/backend/src/shark/dreamArena.ts#L109)、[dreamArena.ts:173](../web/backend/src/workers/modules/dreamArena.ts#L173)|
|`excludeQQs`|规则页|竞技场排除的对手 QQ 名单|`handle.jsc`、`src/logic.jsc`|[dreamArena.ts:148](../web/backend/src/shark/dreamArena.ts#L148)、[dreamArena.ts:248](../web/backend/src/workers/modules/dreamArena.ts#L248)|
|`upTime`|规则页|自动下阵防守队伍|`src/logic.jsc`|[dreamArena.ts:214](../web/backend/src/shark/dreamArena.ts#L214)|
|`autoTime`|规则页|自动根据配置上阵防守队伍|`src/logic.jsc`|[dreamArena.ts:214](../web/backend/src/shark/dreamArena.ts#L214)|
|`pkIndex`|规则页|自动攻击—排名设置 · 排名设置 [原文](../_shark/%E6%A2%A6%E5%B9%BB%E7%AB%9E%E6%8A%80%E5%9C%BA%5B%E6%88%92%5D%401.3.2/rule.vue#L300)|`src/logic.jsc`|[dreamArena.ts:375](../web/backend/src/shark/dreamArena.ts#L375)、[dreamArena.ts:243](../web/backend/src/workers/modules/dreamArena.ts#L243)|
|`is_time`|规则页|定点PK剩余次数 [原文](../_shark/%E6%A2%A6%E5%B9%BB%E7%AB%9E%E6%8A%80%E5%9C%BA%5B%E6%88%92%5D%401.3.2/rule.vue#L208)|`main.jsc`|[dreamArena.ts:36](../web/backend/src/shark/dreamArena.ts#L36)、[engine.ts:264](../web/backend/src/shark/engine.ts#L264)|
|`time`|规则页|定点PK剩余次数 · 时间点例如:23:01:21 [原文](../_shark/%E6%A2%A6%E5%B9%BB%E7%AB%9E%E6%8A%80%E5%9C%BA%5B%E6%88%92%5D%401.3.2/rule.vue#L209)|`utils.jsc`、`src/logic.jsc`|[activityHost.ts:166](../web/backend/src/shark/activityHost.ts#L166)、[activityPrograms.js:623](../web/backend/src/shark/activityPrograms.js#L623)|
|`power`|规则页|定点PK战力超过多少不打 · 请输入战力,例如:14000 [原文](../_shark/%E6%A2%A6%E5%B9%BB%E7%AB%9E%E6%8A%80%E5%9C%BA%5B%E6%88%92%5D%401.3.2/rule.vue#L214)|`src/logic.jsc`、`src/miningTime.jsc`|[dreamArena.ts:27](../web/backend/src/shark/dreamArena.ts#L27)、[dreamArenaPackage.ts:111](../web/backend/src/shark/dreamArenaPackage.ts#L111)|
|`pk_num`|规则页|次数 · 请输入执行繁忙次数 [原文](../_shark/%E6%A2%A6%E5%B9%BB%E7%AB%9E%E6%8A%80%E5%9C%BA%5B%E6%88%92%5D%401.3.2/rule.vue#L240)|`handle.jsc`|未命中|
|`specify_qq`|规则页|前200中查找指定QQ · 例如:12345,23456 [原文](../_shark/%E6%A2%A6%E5%B9%BB%E7%AB%9E%E6%8A%80%E5%9C%BA%5B%E6%88%92%5D%401.3.2/rule.vue#L245)|`main.jsc`、`src/logic.jsc`|[dreamArena.ts:36](../web/backend/src/shark/dreamArena.ts#L36)、[engine.ts:264](../web/backend/src/shark/engine.ts#L264)|
|`refreshTime`|规则页|刷新间隔 · 请输入刷新间隔,单位秒,例如:60 [原文](../_shark/%E6%A2%A6%E5%B9%BB%E7%AB%9E%E6%8A%80%E5%9C%BA%5B%E6%88%92%5D%401.3.2/rule.vue#L248)|`src/logic.jsc`|[dreamArena.ts:298](../web/backend/src/shark/dreamArena.ts#L298)、[shopApi.ts:48](../web/backend/src/shark/farmPlugin/shopApi.ts#L48)|
|`is_rank`|规则页|查看自己排名是否变化 [原文](../_shark/%E6%A2%A6%E5%B9%BB%E7%AB%9E%E6%8A%80%E5%9C%BA%5B%E6%88%92%5D%401.3.2/rule.vue#L255)|`main.jsc`|[dreamArena.ts:36](../web/backend/src/shark/dreamArena.ts#L36)、[engine.ts:264](../web/backend/src/shark/engine.ts#L264)|
|`rank_refreshTime`|规则页|刷新间隔 · 请输入刷新间隔,单位秒,例如:60 [原文](../_shark/%E6%A2%A6%E5%B9%BB%E7%AB%9E%E6%8A%80%E5%9C%BA%5B%E6%88%92%5D%401.3.2/rule.vue#L258)|`src/logic.jsc`|[dreamArena.ts:298](../web/backend/src/shark/dreamArena.ts#L298)|
|`is_one`|规则页|非定时自动PK [原文](../_shark/%E6%A2%A6%E5%B9%BB%E7%AB%9E%E6%8A%80%E5%9C%BA%5B%E6%88%92%5D%401.3.2/rule.vue#L274)|`main.jsc`|[dreamArena.ts:36](../web/backend/src/shark/dreamArena.ts#L36)、[engine.ts:264](../web/backend/src/shark/engine.ts#L264)|
|`pkQQNumber`|规则页|自动攻击—指定QQ设置 · 可输入多个QQ号用,分隔 [原文](../_shark/%E6%A2%A6%E5%B9%BB%E7%AB%9E%E6%8A%80%E5%9C%BA%5B%E6%88%92%5D%401.3.2/rule.vue#L321)|`src/logic.jsc`|[dreamArena.ts:375](../web/backend/src/shark/dreamArena.ts#L375)|
|`is_pk_qq`|规则页|指定QQ设置是否进入前200才开始刷新 [原文](../_shark/%E6%A2%A6%E5%B9%BB%E7%AB%9E%E6%8A%80%E5%9C%BA%5B%E6%88%92%5D%401.3.2/rule.vue#L325)|`src/logic.jsc`|[dreamArena.ts:404](../web/backend/src/shark/dreamArena.ts#L404)|
|`pkTime`|规则页|自动攻击完成后多少分钟后在继续任务 · 默认第二天重载后继续任务 [原文](../_shark/%E6%A2%A6%E5%B9%BB%E7%AB%9E%E6%8A%80%E5%9C%BA%5B%E6%88%92%5D%401.3.2/rule.vue#L332)|`src/logic.jsc`|[dreamArena.ts:398](../web/backend/src/shark/dreamArena.ts#L398)、[round.js:1401](../web/backend/src/shark/ranchFamily/round.js#L1401)|
|`scope`|规则页|先攻击到目标附近内在刷新(消耗次数慎开) · 不填直接刷新,例如：目前为199名,填写500,则可先攻击到199-699名在刷新目标 [原文](../_shark/%E6%A2%A6%E5%B9%BB%E7%AB%9E%E6%8A%80%E5%9C%BA%5B%E6%88%92%5D%401.3.2/rule.vue#L336)|`src/logic.jsc`|[activityCache.ts:21](../web/backend/src/shark/activityCache.ts#L21)、[dreamArena.ts:458](../web/backend/src/shark/dreamArena.ts#L458)|
|`scopePower`|规则页|目标附近战力 · 不填不攻击,附近排名战力小于此设置攻击 [原文](../_shark/%E6%A2%A6%E5%B9%BB%E7%AB%9E%E6%8A%80%E5%9C%BA%5B%E6%88%92%5D%401.3.2/rule.vue#L341)|`src/logic.jsc`|[dreamArena.ts:462](../web/backend/src/shark/dreamArena.ts#L462)|
|`approaching`|规则页|逐渐逼近对方 [原文](../_shark/%E6%A2%A6%E5%B9%BB%E7%AB%9E%E6%8A%80%E5%9C%BA%5B%E6%88%92%5D%401.3.2/rule.vue#L345)|`src/logic.jsc`|[dreamArena.ts:463](../web/backend/src/shark/dreamArena.ts#L463)|
|`attack`|规则页|自身排名在多少之后在攻击 · 不填刷到后立即攻击 [原文](../_shark/%E6%A2%A6%E5%B9%BB%E7%AB%9E%E6%8A%80%E5%9C%BA%5B%E6%88%92%5D%401.3.2/rule.vue#L352)|`src/logic.jsc`|[dreamArena.ts:387](../web/backend/src/shark/dreamArena.ts#L387)、[guardWash.ts:12](../web/backend/src/workers/modules/guardWash.ts#L12)|
|`auto_team`|规则页|自动根据配置上阵防守队伍 [原文](../_shark/%E6%A2%A6%E5%B9%BB%E7%AB%9E%E6%8A%80%E5%9C%BA%5B%E6%88%92%5D%401.3.2/rule.vue#L394)|`main.jsc`、`src/logic.jsc`|[dreamArena.ts:36](../web/backend/src/shark/dreamArena.ts#L36)、[engine.ts:264](../web/backend/src/shark/engine.ts#L264)|
|`up_team`|规则页|自动下阵防守队伍 [原文](../_shark/%E6%A2%A6%E5%B9%BB%E7%AB%9E%E6%8A%80%E5%9C%BA%5B%E6%88%92%5D%401.3.2/rule.vue#L414)|`main.jsc`、`src/logic.jsc`|[dreamArena.ts:36](../web/backend/src/shark/dreamArena.ts#L36)、[engine.ts:264](../web/backend/src/shark/engine.ts#L264)|

<a id="rules-11"></a>

## 11　活动[戒]@2.7.1

**原包说明**　各种花里胡哨的活动 持续增加中...

**本地执行差异与待验项**　戒版插件按原包注册顺序分派已接入的活动，按 20 点区分兑换时段，每五分钟重试失败项。原包随机重载、面板事件和其余活动的执行仍待宿主验证。

SHA-256 `2acfef8eefd120d303c83ea9ed32426f5eca174bcc024c025da9de2c8d16c750`。[原包main.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/main.jsc) · [原包panel.vue](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/panel.vue) · [原包rule.vue](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue)

**原版可直接辨识的按钮**　一键全选、一键取消

**界面调用的宿主方法（静态名称）**　`getShowData`

**原包执行文件（112）**　`main.jsc`、`src/ActivityFuShengRuoMeng.jsc`、`src/ActivitySheJianMeiShi.jsc`、`src/ActivityYuYueLongMen.jsc`、`src/AppFarm14QianDao.jsc`、`src/AppFarm30FanLiGou.jsc`、`src/AppFarm30JingJiChangGift.jsc`、`src/AppFarm30KuangGongHeCheng.jsc`、`src/AppFarm30LiBaoTeMai.jsc`、`src/AppFarm30Passport.jsc`、`src/AppFarm30QiRiQiYuanLi.jsc`、`src/AppFarm30UpdateGift.jsc`、`src/AppFarm30XingJue.jsc`、`src/AppFarm30XingKongQiYuan.jsc`、`src/AppFarm30XinNianKuangGong.jsc`、`src/AppFarm30ZhouLiBao.jsc`、`src/AppFarmBoJinMine.jsc`、`src/AppFarmDaFuWeng.jsc`、`src/AppFarmGoldVeinRank.jsc`、`src/AppFarmJingDing.jsc`、`src/AppFarmNewYear.jsc`、`src/AppFarmXiaoFeiXIngZuanLi.jsc`、`src/AppFarmYueDuChongZhiFanLi.jsc`、`src/Farm30BuChangGift.jsc`、`src/Farm30BuChangGift2.jsc`、`src/Farm30BuyuBuLing.jsc`、`src/Farm30DengJiLiBao.jsc`、`src/Farm30FangTianDeng.jsc`、`src/Farm30FangYanHua.jsc`、`src/Farm30FengShouHaoLi.jsc`、`src/Farm30HuanLeFuDai.jsc`、`src/Farm30HuoYueLiBao.jsc`、`src/Farm30JiangLiBuLing.jsc`、`src/Farm30JingZuanYueKa.jsc`、`src/Farm30LaMeiXiang.jsc`、`src/Farm30MonthSignin.jsc`、`src/Farm30MoTianLun.jsc`、`src/Farm30Passport.jsc`、`src/Farm30ShenBingXianShi.jsc`、`src/Farm30ShenHaiZhuanZhuanLe.jsc`、`src/Farm30ShouWeiJinJie.jsc`、`src/Farm30ShouWeiJinJie2.jsc`、`src/Farm30ShouWeiJinJie3.jsc`、`src/Farm30ShouWeiPeiYang.jsc`、`src/Farm30TanSuoTaoHuaYuan.jsc`、`src/Farm30TongNianJiYi.jsc`、`src/Farm30VipDayGift.jsc`、`src/Farm30VipGift.jsc`、`src/Farm30WeiDuanGift.jsc`、`src/Farm30XianHuangDianJiang.jsc`、`src/Farm30XinCunHongBao.jsc`、`src/Farm30XingJuBianLiang.jsc`、`src/Farm30XinXiangShiCheng.jsc`、`src/Farm30YellowGift.jsc`、`src/Farm30YueDuLiBao.jsc`、`src/Farm30ZhaoCaiMao.jsc`、`src/Farm30ZhouKouLing.jsc`、`src/Farm30ZhouYiFanPai.jsc`、`src/Farm7QianDao.jsc`、`src/FarmFriend.jsc`、`src/FarmJingZuanMiJing.jsc`、`src/FarmLingShi.jsc`、`src/FarmMoFaChi.jsc`、`src/FarmMuGuang.jsc`、`src/FarmPartConversion.jsc`、`src/FarmSpring.jsc`、`src/FarmWuHuaMiXin.jsc`、`src/FarmYanLingChouKa.jsc`、`src/FarmYanLingSign.jsc`、`src/MineActivitymineunearth.jsc`、`src/MineCaiBi.jsc`、`src/MineKaoGuShiDai.jsc`、`src/MineTangGuo.jsc`、`src/PastureBaoHuHuanJing.jsc`、`src/PastureBingXueDiaoYu.jsc`、`src/PastureBuChangGift.jsc`、`src/PastureChristmasLuckGift.jsc`、`src/PastureHuaLingMiJing.jsc`、`src/PastureHuanLeBiaoYanJi.jsc`、`src/PastureHuoYueLiBao.jsc`、`src/PastureJingLingBaoKu.jsc`、`src/PastureJingLingMiBao.jsc`、`src/PastureJingLingQiYu.jsc`、`src/PastureJiuGongGe.jsc`、`src/PastureJuBaoPeng.jsc`、`src/PastureKouQinDeMoLi.jsc`、`src/PastureKuangHuanLi.jsc`、`src/PastureLiangPiaoYueKa.jsc`、`src/PastureLianHuan.jsc`、`src/PastureMonthSignin.jsc`、`src/PastureQiaoGuanZi.jsc`、`src/PastureQinLaoMuChangZhu.jsc`、`src/PastureQuanEFanLi.jsc`、`src/PastureShenMiDeTaoGuan.jsc`、`src/PastureShouHuoShiGuang.jsc`、`src/PastureSpringFestival.jsc`、`src/PastureSSJingLing.jsc`、`src/PastureSuperRaceWeek.jsc`、`src/PastureTianZiWeiLie.jsc`、`src/PastureVipDayGift.jsc`、`src/PastureVipGift.jsc`、`src/PastureVIPXingYunLi.jsc`、`src/PastureWeiDuanGift.jsc`、`src/PastureXinCunHongBao.jsc`、`src/PastureXingYunXiaoHaiXing.jsc`、`src/PastureXingZuoXingYunZhu.jsc`、`src/PastureYellowGift.jsc`、`src/PastureYouYuanXunBao.jsc`、`src/PastureYueKa.jsc`、`src/PastureYuLinLingZhu.jsc`、`src/PastureZhouNianQingDian.jsc`、`src/utils.jsc`

|规则项|原始默认值|功能或活动|原包执行文件中的同名标识¹|本地后端同名标识²|
|---|---|---|---|---|
|`farm_sevenqiandao`|`false`|七日签到 · 自动领取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L730)|`src/Farm7QianDao.jsc`|[ringRoster.ts:94](../web/backend/src/shark/ringRoster.ts#L94)、[tomatoRoster.ts:61](../web/backend/src/shark/tomatoRoster.ts#L61)|
|`app_farm_dafuweng`|`false`|大富翁 · 自动查看 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L433)|`src/AppFarmDaFuWeng.jsc`|[ringRoster.ts:93](../web/backend/src/shark/ringRoster.ts#L93)、[tomatoRoster.ts:21](../web/backend/src/shark/tomatoRoster.ts#L21)|
|`app_farm_dafuweng_exchange`|`false`|大富翁 · 自动投掷+领取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L434)|`src/AppFarmDaFuWeng.jsc`|[activitiesSuite.ts:132](../web/backend/src/workers/modules/activitiesSuite.ts#L132)|
|`farm_weiduan_week_gift`|`false`|微端礼包 · 自动领取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L534)|`src/Farm30WeiDuanGift.jsc`|[ringRoster.ts:37](../web/backend/src/shark/ringRoster.ts#L37)、[tomatoRoster.ts:52](../web/backend/src/shark/tomatoRoster.ts#L52)|
|`farm_passport_normal`|`false`|通行证 · 自动领取普通礼包 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L525)|`src/Farm30Passport.jsc`|[activitySchedule.ts:11](../web/backend/src/shark/activitySchedule.ts#L11)、[ringRoster.ts:21](../web/backend/src/shark/ringRoster.ts#L21)|
|`farm_passport_master`|`false`|通行证 · 自动领取大师礼包 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L527)|`src/Farm30Passport.jsc`|[activitySchedule.ts:11](../web/backend/src/shark/activitySchedule.ts#L11)、[activitiesSuite.ts:1391](../web/backend/src/workers/modules/activitiesSuite.ts#L1391)|
|`farm_passport_normal_final`|`false`|通行证 · 自动领取勤劳礼包 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L526)|`src/Farm30Passport.jsc`|[activitySchedule.ts:11](../web/backend/src/shark/activitySchedule.ts#L11)、[activitiesSuite.ts:1392](../web/backend/src/workers/modules/activitiesSuite.ts#L1392)|
|`farm_passport_master_final`|`false`|通行证 · 自动领取豪华礼包 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L528)|`src/Farm30Passport.jsc`|[activitySchedule.ts:11](../web/backend/src/shark/activitySchedule.ts#L11)、[activitiesSuite.ts:1392](../web/backend/src/workers/modules/activitiesSuite.ts#L1392)|
|`farm_month_signin`|`false`|每日签到 · 自动签到+领取累计签到奖励 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L549)|`src/Farm30MonthSignin.jsc`|[ringRoster.ts:20](../web/backend/src/shark/ringRoster.ts#L20)、[tomatoRoster.ts:40](../web/backend/src/shark/tomatoRoster.ts#L40)|
|`farm_zhoukouling`|`false`|每周口令 · 自动使用 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L531)|`src/Farm30ZhouKouLing.jsc`|[ringRoster.ts:7](../web/backend/src/shark/ringRoster.ts#L7)、[tomatoRoster.ts:59](../web/backend/src/shark/tomatoRoster.ts#L59)|
|`farm_jingzuanyueka`|`false`|晶钻月卡 · 自动领取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L558)|`src/Farm30JingZuanYueKa.jsc`|[ringRoster.ts:18](../web/backend/src/shark/ringRoster.ts#L18)、[tomatoRoster.ts:37](../web/backend/src/shark/tomatoRoster.ts#L37)|
|`farm_jianglibuling`|`false`|奖励补领 · 自动领取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L546)|`src/Farm30JiangLiBuLing.jsc`|[ringRoster.ts:17](../web/backend/src/shark/ringRoster.ts#L17)、[tomatoRoster.ts:36](../web/backend/src/shark/tomatoRoster.ts#L36)|
|`farm_huoyuelibao`|`false`|活跃礼包 · 自动领取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L555)|`src/Farm30HuoYueLiBao.jsc`|[activityPrograms.js:1425](../web/backend/src/shark/activityPrograms.js#L1425)、[ringRoster.ts:16](../web/backend/src/shark/ringRoster.ts#L16)|
|`farm_buchanggift`|`false`|全民礼包一 · 自动领取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L561)|`src/Farm30BuChangGift.jsc`|[ringRoster.ts:8](../web/backend/src/shark/ringRoster.ts#L8)、[tomatoRoster.ts:27](../web/backend/src/shark/tomatoRoster.ts#L27)|
|`farm_buchanggift2`|`false`|全民礼包二 · 自动领取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L564)|`src/Farm30BuChangGift2.jsc`|[ringRoster.ts:9](../web/backend/src/shark/ringRoster.ts#L9)、[tomatoRoster.ts:28](../web/backend/src/shark/tomatoRoster.ts#L28)|
|`farm_buyubuling`|`false`|捕鱼补领 · 自动领取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L543)|`src/Farm30BuyuBuLing.jsc`|[ringRoster.ts:10](../web/backend/src/shark/ringRoster.ts#L10)、[tomatoRoster.ts:29](../web/backend/src/shark/tomatoRoster.ts#L29)|
|`farm_dengjilibao`|`false`|等级礼包 · 自动领取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L552)|`src/Farm30DengJiLiBao.jsc`|[ringRoster.ts:11](../web/backend/src/shark/ringRoster.ts#L11)、[tomatoRoster.ts:30](../web/backend/src/shark/tomatoRoster.ts#L30)|
|`farm_yellow_gift`|`false`|黄钻礼包 · 自动领取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L579)|`src/Farm30YellowGift.jsc`|[ringRoster.ts:34](../web/backend/src/shark/ringRoster.ts#L34)、[tomatoRoster.ts:56](../web/backend/src/shark/tomatoRoster.ts#L56)|
|`farm_yuedulibao`|`false`|月度礼包 · 自动领取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L582)|`src/Farm30YueDuLiBao.jsc`|[ringRoster.ts:35](../web/backend/src/shark/ringRoster.ts#L35)、[tomatoRoster.ts:57](../web/backend/src/shark/tomatoRoster.ts#L57)|
|`farm_zhaocaimao`|`false`|晶钻招财猫 · 自动招财 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L585)|`src/Farm30ZhaoCaiMao.jsc`|[activityPrograms.js:2380](../web/backend/src/shark/activityPrograms.js#L2380)、[ringRoster.ts:36](../web/backend/src/shark/ringRoster.ts#L36)|
|`farm_fangtiandeng`|`false`|放天灯 · 自动领取+放飞 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L597)|`src/Farm30FangTianDeng.jsc`|[ringRoster.ts:12](../web/backend/src/shark/ringRoster.ts#L12)、[tomatoRoster.ts:31](../web/backend/src/shark/tomatoRoster.ts#L31)|
|`farm_fangtiandeng_exchange`|`false`|放天灯 · 自动兑换 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L598)|`src/Farm30FangTianDeng.jsc`|[activitiesSuite.ts:147](../web/backend/src/workers/modules/activitiesSuite.ts#L147)|
|`farm_fangyanhua`|`false`|放烟花 · 自动领取+点燃 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L589)|`src/Farm30FangYanHua.jsc`|[ringRoster.ts:13](../web/backend/src/shark/ringRoster.ts#L13)、[tomatoRoster.ts:32](../web/backend/src/shark/tomatoRoster.ts#L32)|
|`farm_fangyanhua_exchange`|`false`|放烟花 · 自动兑换 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L590)|`src/Farm30FangYanHua.jsc`|[activitiesSuite.ts:149](../web/backend/src/workers/modules/activitiesSuite.ts#L149)|
|`farm_fengshouhaoli`|`false`|丰收好礼 · 自动领取+提交 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L605)|`src/Farm30FengShouHaoLi.jsc`|[ringRoster.ts:14](../web/backend/src/shark/ringRoster.ts#L14)、[tomatoRoster.ts:33](../web/backend/src/shark/tomatoRoster.ts#L33)|
|`farm_fengshouhaoli_exchange`|`false`|丰收好礼 · 自动兑换 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L606)|`src/Farm30FengShouHaoLi.jsc`|[activitiesSuite.ts:148](../web/backend/src/workers/modules/activitiesSuite.ts#L148)|
|`farm_huanlefudai`|`false`|欢乐福袋 · 自动打开 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L613)|`src/Farm30HuanLeFuDai.jsc`|[activityPrograms.js:1244](../web/backend/src/shark/activityPrograms.js#L1244)、[ringRoster.ts:15](../web/backend/src/shark/ringRoster.ts#L15)|
|`farm_huanlefudai_exchange`|`false`|欢乐福袋 · 自动兑换 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L614)|`src/Farm30HuanLeFuDai.jsc`|[activityPrograms.js:1368](../web/backend/src/shark/activityPrograms.js#L1368)|
|`farm_lameixiang`|`false`|元旦腊梅香 · 自动领取+赏梅 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L621)|`src/Farm30LaMeiXiang.jsc`|[ringRoster.ts:19](../web/backend/src/shark/ringRoster.ts#L19)、[tomatoRoster.ts:38](../web/backend/src/shark/tomatoRoster.ts#L38)|
|`farm_lameixiang_exchange`|`false`|元旦腊梅香 · 自动兑换 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L622)|`src/Farm30LaMeiXiang.jsc`|[activitiesSuite.ts:146](../web/backend/src/workers/modules/activitiesSuite.ts#L146)|
|`farm_shenbingxianshi`|`false`|神兵现世 · 自动锻造+领取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L567)|`src/Farm30ShenBingXianShi.jsc`|[ringRoster.ts:22](../web/backend/src/shark/ringRoster.ts#L22)、[tomatoRoster.ts:42](../web/backend/src/shark/tomatoRoster.ts#L42)|
|`farm_zhuanzhuanle`|`false`|深海转转乐 · 自动领取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L629)|`src/Farm30ShenHaiZhuanZhuanLe.jsc`|[activityPrograms.js:1538](../web/backend/src/shark/activityPrograms.js#L1538)、[ringRoster.ts:23](../web/backend/src/shark/ringRoster.ts#L23)|
|`farm_zhuanzhuanle_exchange`|`false`|深海转转乐 · 自动抽奖 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L630)|`src/Farm30ShenHaiZhuanZhuanLe.jsc`|[activityPrograms.js:1586](../web/backend/src/shark/activityPrograms.js#L1586)|
|`farm_zhuanzhuanle_exchangeon20`|`false`|深海转转乐 · 满20就抽 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L635)|`src/Farm30ShenHaiZhuanZhuanLe.jsc`|[activityPrograms.js:1595](../web/backend/src/shark/activityPrograms.js#L1595)|
|`farm_showweijinjie`|`false`|守卫进阶一 · 自动领取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L643)|`src/Farm30ShouWeiJinJie.jsc`|[ringRoster.ts:24](../web/backend/src/shark/ringRoster.ts#L24)、[tomatoRoster.ts:44](../web/backend/src/shark/tomatoRoster.ts#L44)|
|`farm_showweijinjie2`|`false`|守卫进阶二 · 自动领取+使用 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L647)|`src/Farm30ShouWeiJinJie2.jsc`|[ringRoster.ts:25](../web/backend/src/shark/ringRoster.ts#L25)、[tomatoRoster.ts:45](../web/backend/src/shark/tomatoRoster.ts#L45)|
|`farm_showweijinjie2_exchange`|`false`|守卫进阶二 · 自动兑换 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L649)|`src/Farm30ShouWeiJinJie2.jsc`|[activitiesSuite.ts:142](../web/backend/src/workers/modules/activitiesSuite.ts#L142)|
|`farm_showweijinjie3`|`false`|山海洪荒 · 自动领取+使用 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L661)|`src/Farm30ShouWeiJinJie3.jsc`|[ringRoster.ts:26](../web/backend/src/shark/ringRoster.ts#L26)、[tomatoRoster.ts:46](../web/backend/src/shark/tomatoRoster.ts#L46)|
|`farm_showweijinjie3_exchange`|`false`|山海洪荒 · 自动兑换 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L663)|`src/Farm30ShouWeiJinJie3.jsc`|[activitiesSuite.ts:143](../web/backend/src/workers/modules/activitiesSuite.ts#L143)|
|`farm_shouweipeiyang`|`false`|守卫培养 · 自动领取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L570)|`src/Farm30ShouWeiPeiYang.jsc`|[ringRoster.ts:27](../web/backend/src/shark/ringRoster.ts#L27)、[tomatoRoster.ts:47](../web/backend/src/shark/tomatoRoster.ts#L47)|
|`farm_tansuotaohuayuan`|`false`|探索桃花源 · 自动领取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L674)|`src/Farm30TanSuoTaoHuaYuan.jsc`|[activityPrograms.js:1664](../web/backend/src/shark/activityPrograms.js#L1664)、[ringRoster.ts:28](../web/backend/src/shark/ringRoster.ts#L28)|
|`farm_tansuotaohuayuan_exchange`|`false`|探索桃花源 · 自动探索+兑换 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L675)|`src/Farm30TanSuoTaoHuaYuan.jsc`|[activityPrograms.js:1702](../web/backend/src/shark/activityPrograms.js#L1702)|
|`farm_tongnianjiyi`|`false`|童年记忆 · 自动领取+开启 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L682)|`src/Farm30TongNianJiYi.jsc`|[activityPrograms.js:1802](../web/backend/src/shark/activityPrograms.js#L1802)、[ringRoster.ts:29](../web/backend/src/shark/ringRoster.ts#L29)|
|`farm_tongnianjiyi_exchange`|`false`|童年记忆 · 自动集卡+兑换 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L683)|`src/Farm30TongNianJiYi.jsc`|[activityPrograms.js:1880](../web/backend/src/shark/activityPrograms.js#L1880)|
|`farm_vipdaygift`|`false`|VIP每日礼包 · 自动领取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L573)|`src/Farm30VipDayGift.jsc`|[ringRoster.ts:30](../web/backend/src/shark/ringRoster.ts#L30)、[tomatoRoster.ts:50](../web/backend/src/shark/tomatoRoster.ts#L50)|
|`farm_vipgift`|`false`|VIP礼包 · 自动领取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L576)|`src/Farm30VipGift.jsc`|[ringRoster.ts:31](../web/backend/src/shark/ringRoster.ts#L31)、[tomatoRoster.ts:51](../web/backend/src/shark/tomatoRoster.ts#L51)|
|`farm_xianhuangdianjiang`|`false`|仙皇点将 · 自动领取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L690)|`src/Farm30XianHuangDianJiang.jsc`|[activityPrograms.js:2015](../web/backend/src/shark/activityPrograms.js#L2015)、[ringRoster.ts:32](../web/backend/src/shark/ringRoster.ts#L32)|
|`farm_xianhuangdianjiang_bet`|`false`|仙皇点将 · 自动抽奖 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L691)|`src/Farm30XianHuangDianJiang.jsc`|[activityPrograms.js:2032](../web/backend/src/shark/activityPrograms.js#L2032)|
|`farm_xianhuangdianjiang_exchange`|`false`|仙皇点将 · 自动兑换 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L696)|`src/Farm30XianHuangDianJiang.jsc`|[activityPrograms.js:2074](../web/backend/src/shark/activityPrograms.js#L2074)|
|`farm_xincunhongbao`|`false`|新春红包 · 自动领取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L703)|`src/Farm30XinCunHongBao.jsc`|[activityPrograms.js:2156](../web/backend/src/shark/activityPrograms.js#L2156)、[ringRoster.ts:33](../web/backend/src/shark/ringRoster.ts#L33)|
|`farm_xincunhongbao_exchange`|`false`|新春红包 · 自动兑换 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L704)|`src/Farm30XinCunHongBao.jsc`|[activityPrograms.js:2202](../web/backend/src/shark/activityPrograms.js#L2202)|
|`farm_xinxiangshicheng`|`false`|新想饰成 · 自动抽取+领取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L711)|`src/Farm30XinXiangShiCheng.jsc`|[activityPrograms.js:2267](../web/backend/src/shark/activityPrograms.js#L2267)、[ringRoster.ts:38](../web/backend/src/shark/ringRoster.ts#L38)|
|`farm_xinxiangshicheng_exchange`|`false`|新想饰成 · 自动兑换 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L712)|`src/Farm30XinXiangShiCheng.jsc`|[activityPrograms.js:2329](../web/backend/src/shark/activityPrograms.js#L2329)|
|`app_farm_fanligou`|`false`|全额返利购 · 自动签到 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L404)|`src/AppFarm30FanLiGou.jsc`|[ringRoster.ts:42](../web/backend/src/shark/ringRoster.ts#L42)、[tomatoRoster.ts:9](../web/backend/src/shark/tomatoRoster.ts#L9)|
|`app_farm_jingjichang_gift`|`false`|竞技场礼包 · 自动领取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L407)|`src/AppFarm30JingJiChangGift.jsc`|[ringRoster.ts:43](../web/backend/src/shark/ringRoster.ts#L43)、[tomatoRoster.ts:10](../web/backend/src/shark/tomatoRoster.ts#L10)|
|`app_farm_kuanggonghecheng`|`false`|矿工合成 · 自动签到+领取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L410)|`src/AppFarm30KuangGongHeCheng.jsc`|[ringRoster.ts:44](../web/backend/src/shark/ringRoster.ts#L44)、[tomatoRoster.ts:11](../web/backend/src/shark/tomatoRoster.ts#L11)|
|`app_farm_libaotemai`|`false`|礼包特卖 · 自动领取免费礼包 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L413)|`src/AppFarm30LiBaoTeMai.jsc`|[activityHost.ts:142](../web/backend/src/shark/activityHost.ts#L142)、[ringRoster.ts:45](../web/backend/src/shark/ringRoster.ts#L45)|
|`app_farm_passport_normal`|`false`|通行证 · 自动领取普通礼包 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L395)|`src/AppFarm30Passport.jsc`|[activitySchedule.ts:10](../web/backend/src/shark/activitySchedule.ts#L10)、[ringRoster.ts:46](../web/backend/src/shark/ringRoster.ts#L46)|
|`app_farm_passport_master`|`false`|通行证 · 自动领取大师礼包 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L397)|`src/AppFarm30Passport.jsc`|[activitySchedule.ts:10](../web/backend/src/shark/activitySchedule.ts#L10)、[activitiesSuite.ts:1388](../web/backend/src/workers/modules/activitiesSuite.ts#L1388)|
|`app_farm_passport_normal_final`|`false`|通行证 · 自动领取勤劳礼包 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L396)|`src/AppFarm30Passport.jsc`|[activitySchedule.ts:10](../web/backend/src/shark/activitySchedule.ts#L10)、[activitiesSuite.ts:1389](../web/backend/src/workers/modules/activitiesSuite.ts#L1389)|
|`app_farm_passport_master_final`|`false`|通行证 · 自动领取豪华礼包 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L398)|`src/AppFarm30Passport.jsc`|[activitySchedule.ts:10](../web/backend/src/shark/activitySchedule.ts#L10)、[activitiesSuite.ts:1389](../web/backend/src/workers/modules/activitiesSuite.ts#L1389)|
|`app_farm_qiriqiyuanli`|`false`|七日祈愿礼 · 自动领取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L416)|`src/AppFarm30QiRiQiYuanLi.jsc`|[ringRoster.ts:47](../web/backend/src/shark/ringRoster.ts#L47)、[tomatoRoster.ts:14](../web/backend/src/shark/tomatoRoster.ts#L14)|
|`app_farm_update_gift`|`false`|更新礼包 · 自动领取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L419)|`src/AppFarm30UpdateGift.jsc`|[ringRoster.ts:48](../web/backend/src/shark/ringRoster.ts#L48)、[tomatoRoster.ts:15](../web/backend/src/shark/tomatoRoster.ts#L15)|
|`app_farm_xingjue`|`false`|星爵福利 · 自动领取每日礼包 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L422)|`src/AppFarm30XingJue.jsc`|[ringRoster.ts:49](../web/backend/src/shark/ringRoster.ts#L49)、[tomatoRoster.ts:17](../web/backend/src/shark/tomatoRoster.ts#L17)|
|`app_farm_xingkongqiyuan`|`false`|星空祈愿 · 自动查看+领取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L425)|`src/AppFarm30XingKongQiYuan.jsc`|[activityPrograms.js:905](../web/backend/src/shark/activityPrograms.js#L905)、[ringRoster.ts:50](../web/backend/src/shark/ringRoster.ts#L50)|
|`app_farm_xingkongqiyuan_exchange`|`false`|星空祈愿 · 自动兑换 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L426)|`src/AppFarm30XingKongQiYuan.jsc`|[activityPrograms.js:991](../web/backend/src/shark/activityPrograms.js#L991)|
|`app_farm_xinniankuanggong`|`false`|新年矿工 · 自动点亮 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L441)|`src/AppFarm30XinNianKuangGong.jsc`|[ringRoster.ts:51](../web/backend/src/shark/ringRoster.ts#L51)、[tomatoRoster.ts:16](../web/backend/src/shark/tomatoRoster.ts#L16)|
|`app_farm_xinniankuanggong_get`|`false`|新年矿工 · 自动领取点亮礼包 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L447)|`src/AppFarm30XinNianKuangGong.jsc`|[activitiesSuite.ts:139](../web/backend/src/workers/modules/activitiesSuite.ts#L139)|
|`app_farm_xinniankuanggong_time_get`|`false`|新年矿工 · 自动领取春节礼包 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L442)|`src/AppFarm30XinNianKuangGong.jsc`|[activitiesSuite.ts:139](../web/backend/src/workers/modules/activitiesSuite.ts#L139)|
|`app_farm_zhoulibao`|`false`|周礼包 · 自动领取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L401)|`src/AppFarm30ZhouLiBao.jsc`|[ringRoster.ts:52](../web/backend/src/shark/ringRoster.ts#L52)、[tomatoRoster.ts:19](../web/backend/src/shark/tomatoRoster.ts#L19)|
|`app_farm_activitymineunearth`|`false`|限时分享礼 · 自动分享 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L454)|`src/MineActivitymineunearth.jsc`|[activityPrograms.js:3660](../web/backend/src/shark/activityPrograms.js#L3660)、[ringRoster.ts:56](../web/backend/src/shark/ringRoster.ts#L56)|
|`pasture_vipdaygift`|`false`|VIP每日礼包 · 自动领取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L796)|`src/PastureVipDayGift.jsc`|[ringRoster.ts:59](../web/backend/src/shark/ringRoster.ts#L59)、[tomatoRoster.ts:103](../web/backend/src/shark/tomatoRoster.ts#L103)|
|`pasture_qiaoguanzi`|`false`|敲罐子 · 自动敲开 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L803)|`src/PastureQiaoGuanZi.jsc`|[ringRoster.ts:65](../web/backend/src/shark/ringRoster.ts#L65)、[tomatoRoster.ts:93](../web/backend/src/shark/tomatoRoster.ts#L93)|
|`pasture_yellow_gift`|`false`|黄钻礼包 · 自动领取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L810)|`src/PastureYellowGift.jsc`|[tomatoRoster.ts:109](../web/backend/src/shark/tomatoRoster.ts#L109)、[activitiesSuite.ts:722](../web/backend/src/workers/modules/activitiesSuite.ts#L722)|
|`pasture_month_signin`|`false`|月度签到 · 自动签到 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L817)|`src/PastureMonthSignin.jsc`|[ringRoster.ts:66](../web/backend/src/shark/ringRoster.ts#L66)、[tomatoRoster.ts:92](../web/backend/src/shark/tomatoRoster.ts#L92)|
|`pasture_jiugongge_signin`|`false`|幸运九宫格 · 自动翻牌 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L824)|`src/PastureJiuGongGe.jsc`|[ringRoster.ts:57](../web/backend/src/shark/ringRoster.ts#L57)、[tomatoRoster.ts:86](../web/backend/src/shark/tomatoRoster.ts#L86)|
|`pasture_liangpiaoyueka`|`false`|粮票月卡 · 自动领取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L842)|`src/PastureLiangPiaoYueKa.jsc`|[activityPrograms.js:5077](../web/backend/src/shark/activityPrograms.js#L5077)、[ringRoster.ts:72](../web/backend/src/shark/ringRoster.ts#L72)|
|`pasture_yueduhuodong`|`false`|月度活动 · 自动兑换 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L858)|未命中|未命中|
|`pasture_buchanggift`|`false`|全民礼包 · 自动领取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L872)|`src/PastureBuChangGift.jsc`|[ringRoster.ts:58](../web/backend/src/shark/ringRoster.ts#L58)、[tomatoRoster.ts:78](../web/backend/src/shark/tomatoRoster.ts#L78)|
|`pasture_bingxuediaoyu`|`false`|冰雪钓鱼 · 自动钓鱼+领取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L880)|`src/PastureBingXueDiaoYu.jsc`|[tomatoRoster.ts:77](../web/backend/src/shark/tomatoRoster.ts#L77)|
|`pasture_bingxuediaoyu_exchange`|`false`|冰雪钓鱼 · 自动兑换 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L885)|`src/PastureBingXueDiaoYu.jsc`|[activitiesSuite.ts:145](../web/backend/src/workers/modules/activitiesSuite.ts#L145)|
|`pasture_xingzuoxingyunzhu`|`false`|星座幸运珠 · 自动探险+领取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L893)|`src/PastureXingZuoXingYunZhu.jsc`|[activityPrograms.js:6243](../web/backend/src/shark/activityPrograms.js#L6243)、[ringRoster.ts:73](../web/backend/src/shark/ringRoster.ts#L73)|
|`pasture_xingzuoxingyunzhu_exchange`|`false`|星座幸运珠 · 自动兑换 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L898)|`src/PastureXingZuoXingYunZhu.jsc`|[activityPrograms.js:6354](../web/backend/src/shark/activityPrograms.js#L6354)|
|`pasture_sanridenglu`|`false`|三日登录礼 · 自动领取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L906)|未命中|未命中|
|`pasture_huoyuelibao`|`false`|活跃大礼包 · 自动领取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L913)|`src/PastureHuoYueLiBao.jsc`|[activityPrograms.js:4378](../web/backend/src/shark/activityPrograms.js#L4378)、[ringRoster.ts:74](../web/backend/src/shark/ringRoster.ts#L74)|
|`pasture_richman`|`false`|大富翁 · 自动投掷+领取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L920)|未命中|未命中|
|`pasture_richman_exchange`|`false`|大富翁 · 自动兑换 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L925)|未命中|未命中|
|`pasture_qinlaomuchangzhu`|`false`|风云录 · 自动领取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L933)|`src/PastureQinLaoMuChangZhu.jsc`|[ringRoster.ts:68](../web/backend/src/shark/ringRoster.ts#L68)、[tomatoRoster.ts:94](../web/backend/src/shark/tomatoRoster.ts#L94)|
|`pasture_kuoqindemoli`|`false`|口琴的魔力 · 自动吹奏+领取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L941)|`src/PastureKouQinDeMoLi.jsc`|[activityPrograms.js:4841](../web/backend/src/shark/activityPrograms.js#L4841)、[ringRoster.ts:75](../web/backend/src/shark/ringRoster.ts#L75)|
|`pasture_kuoqindemoli_exchange`|`false`|口琴的魔力 · 自动兑换 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L946)|`src/PastureKouQinDeMoLi.jsc`|[activityPrograms.js:4926](../web/backend/src/shark/activityPrograms.js#L4926)|
|`pasture_youyuanxunbao`|`false`|游园寻宝 · 自动领取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L954)|`src/PastureYouYuanXunBao.jsc`|[activityPrograms.js:6430](../web/backend/src/shark/activityPrograms.js#L6430)、[ringRoster.ts:71](../web/backend/src/shark/ringRoster.ts#L71)|
|`pasture_youyuanxunbao_exchange`|`false`|游园寻宝 · 自动兑换 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L959)|`src/PastureYouYuanXunBao.jsc`|[activityPrograms.js:6469](../web/backend/src/shark/activityPrograms.js#L6469)|
|`pasture_baohuhuanjing`|`false`|保护环境 · 自动领取+收拾 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L967)|`src/PastureBaoHuHuanJing.jsc`|[activityPrograms.js:3942](../web/backend/src/shark/activityPrograms.js#L3942)、[ringRoster.ts:62](../web/backend/src/shark/ringRoster.ts#L62)|
|`pasture_baohuhuanjing_exchange`|`false`|保护环境 · 自动兑换 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L972)|`src/PastureBaoHuHuanJing.jsc`|[activityPrograms.js:4028](../web/backend/src/shark/activityPrograms.js#L4028)|
|`pasture_mofaxuetang`|`false`|魔法学堂 · 自动领取+施法 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L987)|未命中|未命中|
|`pasture_mofaxuetang_exchange`|`false`|魔法学堂 · 自动兑换 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L992)|未命中|未命中|
|`pasture_shenmitaoguan`|`false`|神秘的陶罐 · 自动敲开+领取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L1001)|`src/PastureShenMiDeTaoGuan.jsc`|[activityPrograms.js:5250](../web/backend/src/shark/activityPrograms.js#L5250)、[ringRoster.ts:70](../web/backend/src/shark/ringRoster.ts#L70)|
|`pasture_shenmitaoguan_exchange`|`false`|神秘的陶罐 · 自动兑换 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L1006)|`src/PastureShenMiDeTaoGuan.jsc`|[activityPrograms.js:5350](../web/backend/src/shark/activityPrograms.js#L5350)|
|`pasture_vipxingyunli`|`false`|VIP幸运礼 · 自动领取+抽奖 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L1014)|`src/PastureVIPXingYunLi.jsc`|[ringRoster.ts:60](../web/backend/src/shark/ringRoster.ts#L60)、[tomatoRoster.ts:102](../web/backend/src/shark/tomatoRoster.ts#L102)|
|`pasture_labazhou`|`false`|腊月八日粥 · 自动领取+煮粥 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L1022)|未命中|未命中|
|`pasture_labazhou_exchange`|`false`|腊月八日粥 · 自动兑换 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L1027)|未命中|未命中|
|`pasture_jinglingchoujiang`|`false`|精灵抽奖 · 自动抽奖 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L1035)|未命中|未命中|
|`pasture_zhounianqingdian`|`false`|周年庆典 · 自动领取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L1042)|`src/PastureZhouNianQingDian.jsc`|[ringRoster.ts:76](../web/backend/src/shark/ringRoster.ts#L76)、[tomatoRoster.ts:113](../web/backend/src/shark/tomatoRoster.ts#L113)|
|`pasture_xincunhongbao`|`false`|集福送好礼 · 自动领取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L1049)|`src/PastureXinCunHongBao.jsc`|[activityPrograms.js:5955](../web/backend/src/shark/activityPrograms.js#L5955)、[ringRoster.ts:61](../web/backend/src/shark/ringRoster.ts#L61)|
|`pasture_xincunhongbao_exchange`|`false`|集福送好礼 · 自动兑换 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L1054)|`src/PastureXinCunHongBao.jsc`|[activityPrograms.js:5996](../web/backend/src/shark/activityPrograms.js#L5996)|
|`pasture_jiyoupiao`|`false`|集邮票 · 自动领取+制作 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L1062)|未命中|未命中|
|`pasture_jiyoupiao_exchange`|`false`|集邮票 · 自动兑换 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L1067)|未命中|未命中|
|`pasture_kanchainahaoli`|`false`|砍柴拿豪礼 · 自动砍柴+抽奖 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L1075)|未命中|未命中|
|`pasture_kanchainahaoli_exchange`|`false`|砍柴拿豪礼 · 自动兑换 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L1080)|未命中|未命中|
|`pasture_xingyunxiaohaixing`|`false`|幸运小海星 · 自动收集+领奖 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L1088)|`src/PastureXingYunXiaoHaiXing.jsc`|[activityPrograms.js:6069](../web/backend/src/shark/activityPrograms.js#L6069)、[ringRoster.ts:82](../web/backend/src/shark/ringRoster.ts#L82)|
|`pasture_xingyunxiaohaixing_exchange`|`false`|幸运小海星 · 自动兑换 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L1093)|`src/PastureXingYunXiaoHaiXing.jsc`|[activityPrograms.js:6173](../web/backend/src/shark/activityPrograms.js#L6173)|
|`pasture_jinglingmibao`|`false`|精灵秘宝 · 自动使用 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L1101)|`src/PastureJingLingMiBao.jsc`|[activityPrograms.js:4458](../web/backend/src/shark/activityPrograms.js#L4458)、[ringRoster.ts:77](../web/backend/src/shark/ringRoster.ts#L77)|
|`pasture_jinglingmibao_exchange`|`false`|精灵秘宝 · 自动兑换 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L1106)|`src/PastureJingLingMiBao.jsc`|[activityPrograms.js:4503](../web/backend/src/shark/activityPrograms.js#L4503)|
|`pasture_vipgift`|`false`|VIP礼包 · 自动领取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L1114)|`src/PastureVipGift.jsc`|[activityPrograms.js:5867](../web/backend/src/shark/activityPrograms.js#L5867)、[ringRoster.ts:78](../web/backend/src/shark/ringRoster.ts#L78)|
|`pasture_huanlefudai`|`false`|欢乐福袋 · 自动打开 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L1121)|未命中|未命中|
|`pasture_huanlefudai_exchange`|`false`|欢乐福袋 · 自动兑换 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L1126)|未命中|未命中|
|`pasture_kuanghuanli`|`false`|狂欢礼 · 自动领取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L1134)|`src/PastureKuangHuanLi.jsc`|[activityPrograms.js:5005](../web/backend/src/shark/activityPrograms.js#L5005)、[ringRoster.ts:79](../web/backend/src/shark/ringRoster.ts#L79)|
|`pasture_christmas_luck_gift`|`false`|冰雪好运礼 · 自动游戏+领取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L1141)|`src/PastureChristmasLuckGift.jsc`|[activityPrograms.js:4086](../web/backend/src/shark/activityPrograms.js#L4086)、[ringRoster.ts:63](../web/backend/src/shark/ringRoster.ts#L63)|
|`pasture_christmas_luck_gift_exchange`|`false`|冰雪好运礼 · 自动兑换 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L1146)|`src/PastureChristmasLuckGift.jsc`|[activityPrograms.js:4262](../web/backend/src/shark/activityPrograms.js#L4262)|
|`pasture_shouhuo_shiguang`|`false`|收获时光 · 自动领取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L1154)|`src/PastureShouHuoShiGuang.jsc`|[activityPrograms.js:5431](../web/backend/src/shark/activityPrograms.js#L5431)、[ringRoster.ts:64](../web/backend/src/shark/ringRoster.ts#L64)|
|`pasture_shouhuo_shiguang_exchange`|`false`|收获时光 · 自动兑换 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L1159)|`src/PastureShouHuoShiGuang.jsc`|[activityPrograms.js:5517](../web/backend/src/shark/activityPrograms.js#L5517)|
|`pasture_lian_huan`|`false`|精灵联欢 · 自动领取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L1181)|`src/PastureLianHuan.jsc`|[activityPrograms.js:5141](../web/backend/src/shark/activityPrograms.js#L5141)、[ringRoster.ts:67](../web/backend/src/shark/ringRoster.ts#L67)|
|`pasture_jing_ling_qi_yu`|`false`|精灵奇遇 · 自动领取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L1188)|`src/PastureJingLingQiYu.jsc`|[activityPrograms.js:4605](../web/backend/src/shark/activityPrograms.js#L4605)、[ringRoster.ts:69](../web/backend/src/shark/ringRoster.ts#L69)|
|`pasture_jing_ling_qi_yu_exchange`|`false`|精灵奇遇 · 自动兑换 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L1198)|`src/PastureJingLingQiYu.jsc`|[activityPrograms.js:4720](../web/backend/src/shark/activityPrograms.js#L4720)|
|`pasture_biaoyanyueka`|`false`|表演体力月卡 · 自动领取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L850)|`src/PastureYueKa.jsc`|[ringRoster.ts:83](../web/backend/src/shark/ringRoster.ts#L83)、[tomatoRoster.ts:112](../web/backend/src/shark/tomatoRoster.ts#L112)|
|`pasture_tianziweilie`|`false`|天子围猎 · 自动投掷+领取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L1206)|`src/PastureTianZiWeiLie.jsc`|[activityPrograms.js:5810](../web/backend/src/shark/activityPrograms.js#L5810)、[ringRoster.ts:80](../web/backend/src/shark/ringRoster.ts#L80)|
|`pasture_quanefanli`|`false`|全额返利购 · 自动签到 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L1213)|`src/PastureQuanEFanLi.jsc`|[ringRoster.ts:81](../web/backend/src/shark/ringRoster.ts#L81)、[tomatoRoster.ts:95](../web/backend/src/shark/tomatoRoster.ts#L95)|
|`pasture_yulinglingzhu`|`false`|御灵领主 · 自动领取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L1220)|`src/PastureYuLinLingZhu.jsc`|[ringRoster.ts:88](../web/backend/src/shark/ringRoster.ts#L88)、[tomatoRoster.ts:111](../web/backend/src/shark/tomatoRoster.ts#L111)|
|`app_farm_kaogushidai`|`false`|考古时代 · 自动兑换 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L466)|`src/MineKaoGuShiDai.jsc`|[activityPrograms.js:3813](../web/backend/src/shark/activityPrograms.js#L3813)、[ringRoster.ts:90](../web/backend/src/shark/ringRoster.ts#L90)|
|`pasture_jinglingbaoku`|`false`|精灵宝库 · 自动抽奖 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L1227)|`src/PastureJingLingBaoKu.jsc`|[ringRoster.ts:84](../web/backend/src/shark/ringRoster.ts#L84)、[tomatoRoster.ts:83](../web/backend/src/shark/tomatoRoster.ts#L83)|
|`farm_xingjubianliang`|`false`|星聚汴梁 · 自动抽取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L719)|`src/Farm30XingJuBianLiang.jsc`|[ringActivities.ts:144](../web/backend/src/shark/ringActivities.ts#L144)、[ringRoster.ts:39](../web/backend/src/shark/ringRoster.ts#L39)|
|`farm_xingjubianliang_exchange`|`false`|星聚汴梁 · 自动兑换 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L720)|`src/Farm30XingJuBianLiang.jsc`|[ringActivities.ts:147](../web/backend/src/shark/ringActivities.ts#L147)|
|`pasture_weiduan_gift`|`false`|微端礼包 · 自动领取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L782)|`src/PastureWeiDuanGift.jsc`|[ringRoster.ts:85](../web/backend/src/shark/ringRoster.ts#L85)、[tomatoRoster.ts:105](../web/backend/src/shark/tomatoRoster.ts#L105)|
|`pasture_biaoyanentrance`|`false`|欢乐表演季 · 自动兑换 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L1234)|`src/PastureHuanLeBiaoYanJi.jsc`|[activityPrograms.js:4306](../web/backend/src/shark/activityPrograms.js#L4306)、[ringRoster.ts:86](../web/backend/src/shark/ringRoster.ts#L86)|
|`app_farm_tangguo`|`false`|矿工糖果 · 自动兑换 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L469)|`src/MineTangGuo.jsc`|[activityPrograms.js:3877](../web/backend/src/shark/activityPrograms.js#L3877)、[ringRoster.ts:91](../web/backend/src/shark/ringRoster.ts#L91)|
|`pasture_shouhuo_shiguang_lp`|`false`|收获时光 · 不兑换粮票礼包 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L1165)|`src/PastureShouHuoShiGuang.jsc`|[activityPrograms.js:5527](../web/backend/src/shark/activityPrograms.js#L5527)|
|`farm_motianlun`|`false`|摩天轮 · 自动领取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L537)|`src/Farm30MoTianLun.jsc`|[ringRoster.ts:40](../web/backend/src/shark/ringRoster.ts#L40)、[tomatoRoster.ts:39](../web/backend/src/shark/tomatoRoster.ts#L39)|
|`farm_zhouyifanpai`|`false`|周一翻牌 · 自动领取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L540)|`src/Farm30ZhouYiFanPai.jsc`|[ringRoster.ts:41](../web/backend/src/shark/ringRoster.ts#L41)、[tomatoRoster.ts:60](../web/backend/src/shark/tomatoRoster.ts#L60)|
|`app_farm_caibi`|`false`|幸运彩币 · 自动兑换 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L472)|`src/MineCaiBi.jsc`|[activityPrograms.js:3748](../web/backend/src/shark/activityPrograms.js#L3748)、[ringRoster.ts:92](../web/backend/src/shark/ringRoster.ts#L92)|
|`pasture_jubaopeng`|`false`|聚宝盆 · 自动开启 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L789)|`src/PastureJuBaoPeng.jsc`|[activityPrograms.js:4782](../web/backend/src/shark/activityPrograms.js#L4782)、[ringRoster.ts:87](../web/backend/src/shark/ringRoster.ts#L87)|
|`pasture_yuedu`|`false`|SS精灵 · 自动兑换 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L1241)|`src/PastureSSJingLing.jsc`|[activityPrograms.js:5669](../web/backend/src/shark/activityPrograms.js#L5669)、[ringRoster.ts:89](../web/backend/src/shark/ringRoster.ts#L89)|
|`earlyWarningTips`|`false`|活动执行错误鲨鱼爆红预警 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L385)|`main.jsc`|[activitySchedule.ts:172](../web/backend/src/shark/activitySchedule.ts#L172)|
|`app_farm_newyear`|`false`|新年的一封信 · 自动领取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L478)|`src/AppFarmNewYear.jsc`|[ringRoster.ts:97](../web/backend/src/shark/ringRoster.ts#L97)、[tomatoRoster.ts:24](../web/backend/src/shark/tomatoRoster.ts#L24)|
|`app_farm_fourteenqiandao`|`false`|十四日签到 · 自动领取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L475)|`src/AppFarm14QianDao.jsc`|[ringRoster.ts:96](../web/backend/src/shark/ringRoster.ts#L96)、[tomatoRoster.ts:8](../web/backend/src/shark/tomatoRoster.ts#L8)|
|`farm_wuhuamixin`|`false`|物华弥新 · 自动领取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L733)|`src/FarmWuHuaMiXin.jsc`|[activityPrograms.js:3055](../web/backend/src/shark/activityPrograms.js#L3055)、[ringRoster.ts:95](../web/backend/src/shark/ringRoster.ts#L95)|
|`farm_wuhuamixin_exchange`|`false`|物华弥新 · 自动翻牌 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L734)|`src/FarmWuHuaMiXin.jsc`|[activityPrograms.js:3156](../web/backend/src/shark/activityPrograms.js#L3156)|
|`pasture_springfestival`|`false`|牧场新春活动 · 自动领取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L1248)|`src/PastureSpringFestival.jsc`|[activityPrograms.js:5588](../web/backend/src/shark/activityPrograms.js#L5588)、[ringRoster.ts:100](../web/backend/src/shark/ringRoster.ts#L100)|
|`farm_yanlingchouka`|`false`|言灵抽卡 · 自动抽取+领取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L743)|`src/FarmYanLingChouKa.jsc`|[activityPrograms.js:3332](../web/backend/src/shark/activityPrograms.js#L3332)、[ringRoster.ts:99](../web/backend/src/shark/ringRoster.ts#L99)|
|`farm_friend`|`false`|唤友重聚 · 自动领取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L737)|`src/FarmFriend.jsc`|[activityPrograms.js:2454](../web/backend/src/shark/activityPrograms.js#L2454)、[ringRoster.ts:98](../web/backend/src/shark/ringRoster.ts#L98)|
|`pasture_springfestival_exchange`|`false`|牧场新春活动 · 自动兑换 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L1253)|`src/PastureSpringFestival.jsc`|[activityPrograms.js:5622](../web/backend/src/shark/activityPrograms.js#L5622)|
|`farm_friend_no`|`false`|唤友重聚 · 不自动领取260积分奖励 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L738)|`src/FarmFriend.jsc`|[activityPrograms.js:2531](../web/backend/src/shark/activityPrograms.js#L2531)|
|`farm_yanlingchouka_free`|`false`|言灵抽卡 · 只抽取免费 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L744)|`src/FarmYanLingChouKa.jsc`|[activityPrograms.js:3379](../web/backend/src/shark/activityPrograms.js#L3379)|
|`farm_yanlingchouka_exchange`|`false`|言灵抽卡 · 500气韵兑换唤灵符·源x5 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L747)|`src/FarmYanLingChouKa.jsc`|[activityPrograms.js:3439](../web/backend/src/shark/activityPrograms.js#L3439)|
|`farm_spring`|`false`|春节礼包 · 自动领取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L752)|`src/FarmSpring.jsc`|[activityPrograms.js:2972](../web/backend/src/shark/activityPrograms.js#L2972)、[ringRoster.ts:101](../web/backend/src/shark/ringRoster.ts#L101)|
|`app_farm_activitymineunearthChange`|`false`|限时分享礼 · 自动开启随机箱 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L459)|`src/MineActivitymineunearth.jsc`|[activityPrograms.js:3697](../web/backend/src/shark/activityPrograms.js#L3697)|
|`farm_jingzuanmijing`|`false`|晶池聚韵 · 自动领取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L755)|`src/FarmJingZuanMiJing.jsc`|[ringRoster.ts:103](../web/backend/src/shark/ringRoster.ts#L103)、[tomatoRoster.ts:63](../web/backend/src/shark/tomatoRoster.ts#L63)|
|`farm_jingzuanmijing_exchange`|`false`|晶池聚韵 · 自动采集 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L756)|`src/AppFarmBoJinMine.jsc`、`src/FarmJingZuanMiJing.jsc`、`src/PastureHuaLingMiJing.jsc`|[activitiesSuite.ts:132](../web/backend/src/workers/modules/activitiesSuite.ts#L132)|
|`farm_lingshi`|`false`|喜迎周年 · 自动领取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L759)|`src/FarmLingShi.jsc`|[ringRoster.ts:104](../web/backend/src/shark/ringRoster.ts#L104)、[tomatoRoster.ts:64](../web/backend/src/shark/tomatoRoster.ts#L64)|
|`farm_muguang`|`false`|暮光传记 · 自动领取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L762)|`src/FarmMuGuang.jsc`|[activityPrograms.js:2561](../web/backend/src/shark/activityPrograms.js#L2561)、[ringActivities.ts:154](../web/backend/src/shark/ringActivities.ts#L154)|
|`farm_muguang_exchange`|`false`|暮光传记 · 零元购 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L763)|`src/FarmMuGuang.jsc`|[activityPrograms.js:2695](../web/backend/src/shark/activityPrograms.js#L2695)、[ringActivities.ts:182](../web/backend/src/shark/ringActivities.ts#L182)|
|`farm_xingjubianliang_exchange_500`|`false`|星聚汴梁 · 500气韵抵扣购买 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L725)|`src/Farm30XingJuBianLiang.jsc`|[ringActivities.ts:146](../web/backend/src/shark/ringActivities.ts#L146)|
|`app_farm_jingding`|`false`|金鼎精气大爆发 · 自动抽取到3000 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L499)|`src/AppFarmJingDing.jsc`|[ringRoster.ts:106](../web/backend/src/shark/ringRoster.ts#L106)、[tomatoRoster.ts:23](../web/backend/src/shark/tomatoRoster.ts#L23)|
|`app_farm_xfshl`|`false`|消费星钻礼 · 自动领取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L502)|`src/AppFarmXiaoFeiXIngZuanLi.jsc`|[activityPrograms.js:1049](../web/backend/src/shark/activityPrograms.js#L1049)、[ringRoster.ts:107](../web/backend/src/shark/ringRoster.ts#L107)|
|`app_farm_ydczfl`|`false`|星钻月度充值返利 · 自动领取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L505)|`src/AppFarmYueDuChongZhiFanLi.jsc`|[activityPrograms.js:1140](../web/backend/src/shark/activityPrograms.js#L1140)、[ringRoster.ts:108](../web/backend/src/shark/ringRoster.ts#L108)|
|`app_farm_ydczfl_7000`|`false`|星钻月度充值返利 · 自动领取7000积分奖励 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L506)|`src/AppFarmYueDuChongZhiFanLi.jsc`|[activityPrograms.js:1199](../web/backend/src/shark/activityPrograms.js#L1199)|
|`jing_ling_qi_yu_raffle`|`false`|精灵奇遇 · 自动抽奖 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L1193)|`src/PastureJingLingQiYu.jsc`|[activityPrograms.js:4672](../web/backend/src/shark/activityPrograms.js#L4672)|
|`farm_yanling`|`false`|言灵签到 · 自动领取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L766)|`src/FarmYanLingSign.jsc`|[activityPrograms.js:3572](../web/backend/src/shark/activityPrograms.js#L3572)、[ringRoster.ts:109](../web/backend/src/shark/ringRoster.ts#L109)|
|`app_farm_goldvein`|`false`|全服积分礼 · 自动每周分享 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L514)|`src/AppFarmGoldVeinRank.jsc`|[ringRoster.ts:112](../web/backend/src/shark/ringRoster.ts#L112)、[tomatoRoster.ts:22](../web/backend/src/shark/tomatoRoster.ts#L22)|
|`farm_mofachi`|`false`|魔法池每日任务 · 自动领取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L769)|`src/FarmMoFaChi.jsc`|[ringActivities.ts:154](../web/backend/src/shark/ringActivities.ts#L154)、[ringRoster.ts:111](../web/backend/src/shark/ringRoster.ts#L111)|
|`farm_hualingmijing`|`false`|花灵秘境 · 自动采集 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L1260)|`src/PastureHuaLingMiJing.jsc`|[ringRoster.ts:110](../web/backend/src/shark/ringRoster.ts#L110)、[tomatoRoster.ts:80](../web/backend/src/shark/tomatoRoster.ts#L80)|
|`pasture_superraceweek`|`false`|超级比赛周 · 自动领取 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L1267)|`src/PastureSuperRaceWeek.jsc`|[activityPrograms.js:5742](../web/backend/src/shark/activityPrograms.js#L5742)、[ringRoster.ts:113](../web/backend/src/shark/ringRoster.ts#L113)|
|`fsrm`|`{"enable":false,"auto_search":false,"invite_qq_list":"","agree_model":0}`|浮生若梦的启用、自动搜寻、邀请名单和接受模式|`src/ActivityFuShengRuoMeng.jsc`|[activityPrograms.js:5](../web/backend/src/shark/activityPrograms.js#L5)、[activitySchedule.ts:125](../web/backend/src/shark/activitySchedule.ts#L125)|
|`sjms`|`{"enable":false,"free":false,"cook":false,"xunzhang":false,"meishi":false,"map":false,"cook_area":[1,2]}`|舌尖美食的启用、免费操作、烹饪、勋章、美食、地图和烹饪区域|`src/ActivitySheJianMeiShi.jsc`|[activityPrograms.js:170](../web/backend/src/shark/activityPrograms.js#L170)、[activitySchedule.ts:125](../web/backend/src/shark/activitySchedule.ts#L125)|
|`yylm`|`{"enable":false,"auto_get":false,"auto_get_rank_gift":false,"auto_jump":false,"invite_qq_list":"","agree_model":0}`|鱼跃龙门的启用、领取、排行奖励、跳跃、邀请名单和接受模式|`src/ActivityYuYueLongMen.jsc`|[activityPrograms.js:625](../web/backend/src/shark/activityPrograms.js#L625)、[activitySchedule.ts:125](../web/backend/src/shark/activitySchedule.ts#L125)|
|`app_farm_partConversion`|规则页|道具转换器 · 请选择兑换道具 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L481)|`src/FarmPartConversion.jsc`|[activityPrograms.js:2775](../web/backend/src/shark/activityPrograms.js#L2775)、[activitySchedule.ts:124](../web/backend/src/shark/activitySchedule.ts#L124)|
|`app_farm_partConversionExchange`|规则页|道具转换器 · 请选择转换物品 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L490)|`src/FarmPartConversion.jsc`|[activitySchedule.ts:124](../web/backend/src/shark/activitySchedule.ts#L124)、[ringActivities.ts:141](../web/backend/src/shark/ringActivities.ts#L141)|
|`app_farm_bojinmine`|规则页|隐秘的铂金矿洞 · 自动采集 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L517)|`src/AppFarmBoJinMine.jsc`|[ringRoster.ts:114](../web/backend/src/shark/ringRoster.ts#L114)、[tomatoRoster.ts:20](../web/backend/src/shark/tomatoRoster.ts#L20)|
|`pasture_shouhuo_shiguang_list`|规则页|收获时光 · 自动兑换 · 1-6为粮票礼包,例如:1,3,4 [原文](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/rule.vue#L1171)|`src/PastureShouHuoShiGuang.jsc`|[activityPrograms.js:5520](../web/backend/src/shark/activityPrograms.js#L5520)|

<a id="rules-12"></a>

## 12　潜艇自动化[柠檬]@1.0.8

**原包说明**　推荐自动派遣模式!

**本地执行差异与待验项**　插件入口已映射 23 个原始设置，使用同账号深海队列。主开关关闭时无请求，默认配置跳过订单，订单查询或提交失败即停止。领油上限计入农场 VIP 等级。领油按半日门控、零基缓存索引和扳手数运行，已回归跨正午与 31 次领油。派遣写入失败立即退出；同船和不同船均已做顺序与并发回放。原包与本地 getSkillDepth 都只累计 id=3 的技能，每级加 2。原包 nextTimestamp 以农场时间选择当天正午或次日零点。本地 runMode=1 筛选基础深度至少 7 的船，其他模式以基础深度加技能深度比较配置下限。手动和自动模式的选艇、选区及半日领油条件见[潜艇分项验收](shark-plugins/12.md)。

SHA-256 `4fc08f8763ce00ae326b0d13c8cda86432ba4caf0a0034f8691db4499491fe06`。[原包main.jsc](../_shark/%E6%BD%9C%E8%89%87%E8%87%AA%E5%8A%A8%E5%8C%96%5B%E6%9F%A0%E6%AA%AC%5D%401.0.8/main.jsc) · [原包panel.vue](../_shark/%E6%BD%9C%E8%89%87%E8%87%AA%E5%8A%A8%E5%8C%96%5B%E6%9F%A0%E6%AA%AC%5D%401.0.8/panel.vue) · [原包rule.vue](../_shark/%E6%BD%9C%E8%89%87%E8%87%AA%E5%8A%A8%E5%8C%96%5B%E6%9F%A0%E6%AA%AC%5D%401.0.8/rule.vue)

**原版可直接辨识的按钮**　🔄 刷新、升级、安装、合成、取消、确定安装

**界面调用的宿主方法（静态名称）**　`getShowData`、`qtSkillOp`

**原包执行文件（3）**　`adpter.jsc`、`main.jsc`、`plugin.jsc`

|规则项|原始默认值|功能或活动|原包执行文件中的同名标识¹|本地后端同名标识²|
|---|---|---|---|---|
|`mainSwitch`|`1`|主开关|`plugin.jsc`|[submarineAuto.ts:211](../web/backend/src/workers/modules/submarineAuto.ts#L211)、[scheduler.ts:6405](../web/backend/src/workers/scheduler.ts#L6405)|
|`runMode`|`2`|运行模式|`plugin.jsc`|[submarineAuto.ts:431](../web/backend/src/workers/modules/submarineAuto.ts#L431)|
|`oilSwitch`|`[]`|扳手开关|`plugin.jsc`|[submarineAuto.ts:434](../web/backend/src/workers/modules/submarineAuto.ts#L434)|
|`keepPaidWrench`|`""`|保留收费扳手数量|`plugin.jsc`|[submarineAuto.ts:437](../web/backend/src/workers/modules/submarineAuto.ts#L437)|
|`oresLength`|`0`|订单提交|`plugin.jsc`|[submarineAuto.ts:438](../web/backend/src/workers/modules/submarineAuto.ts#L438)|
|`orderMinCoin`|`""`|订单金币至少|`plugin.jsc`|[submarineAuto.ts:439](../web/backend/src/workers/modules/submarineAuto.ts#L439)|
|`orderMinExp`|`""`|订单经验至少|`plugin.jsc`|[submarineAuto.ts:440](../web/backend/src/workers/modules/submarineAuto.ts#L440)|
|`orderMinOre`|`""`|订单矿石至少|`plugin.jsc`|[submarineAuto.ts:441](../web/backend/src/workers/modules/submarineAuto.ts#L441)|
|`autoUnlockShip`|`0`|自动解锁潜艇|`plugin.jsc`|[submarineAuto.ts:442](../web/backend/src/workers/modules/submarineAuto.ts#L442)|
|`autoUnlockOrder`|`0`|自动解锁订单|`plugin.jsc`|[submarineAuto.ts:443](../web/backend/src/workers/modules/submarineAuto.ts#L443)|
|`keepCoin`|`""`|保留金币数量|`plugin.jsc`|[submarineAuto.ts:444](../web/backend/src/workers/modules/submarineAuto.ts#L444)|
|`autoResetShip`|`0`|自动重置潜艇|`plugin.jsc`|[submarineAuto.ts:445](../web/backend/src/workers/modules/submarineAuto.ts#L445)|
|`autoSkill`|`0`|自动合成升级技能|`plugin.jsc`|[submarineAuto.ts:446](../web/backend/src/workers/modules/submarineAuto.ts#L446)|
|`autoInstallSkill`|`0`|自动装卸技能|`plugin.jsc`|[submarineAuto.ts:447](../web/backend/src/workers/modules/submarineAuto.ts#L447)|
|`autoUnlockArea`|`0`|自动解锁海域|`plugin.jsc`|[submarineAuto.ts:448](../web/backend/src/workers/modules/submarineAuto.ts#L448)|
|`goodsIdArr`|`[]`|购买商品|`plugin.jsc`|[submarineAuto.ts:449](../web/backend/src/workers/modules/submarineAuto.ts#L449)|
|`minShipDepth`|`""`|最低深度要求|`plugin.jsc`|[submarineAuto.ts:451](../web/backend/src/workers/modules/submarineAuto.ts#L451)|
|`autoSelectShip`|`0`|自动选择潜艇|`plugin.jsc`|[submarineAuto.ts:452](../web/backend/src/workers/modules/submarineAuto.ts#L452)|
|`shipIdArr`|`[]`|指定派出潜艇|`plugin.jsc`|[submarineAuto.ts:454](../web/backend/src/workers/modules/submarineAuto.ts#L454)|
|`autoSelectArea`|`0`|自动选择海域|`plugin.jsc`|[submarineAuto.ts:453](../web/backend/src/workers/modules/submarineAuto.ts#L453)|
|`areaIdArr`|`[]`|指定探险海域|`plugin.jsc`|[submarineAuto.ts:455](../web/backend/src/workers/modules/submarineAuto.ts#L455)|
|`upgradeShipId`|`0`|选择升级潜艇|`plugin.jsc`|[submarineAuto.ts:456](../web/backend/src/workers/modules/submarineAuto.ts#L456)|
|`depth`|`""`|潜艇探险深度|`plugin.jsc`|[deepSea.ts:333](../web/backend/src/workers/modules/deepSea.ts#L333)、[desktopSignin.ts:123](../web/backend/src/workers/modules/desktopSignin.ts#L123)|

<a id="rules-13"></a>

## 13　灵宝自动处理[王叔]@1.6.1

**原包说明**　作者未填写。

**本地执行差异与待验项**　插件入口独立读取常驻与特选池选择、替换限制、守卫名单和运行间隔，先处理抽奖，再读取魔法池并按规则整理三轮。特选窗口、免费抽取、累计奖励及空守卫的请求顺序已同原包回放。特选付费抽取按原包使用查询时的余额快照，十连失败后仍可尝试单抽，已回放这条分支。原生页面继续使用自身余额策略。原包与本地请求函数已按虚拟时钟核对异常退避：四次连续遇忙依次等待 2、6、10、14 秒。原包与网页面板共用 70 秒模拟时钟，已复验刷新检查、手动整理、失败恢复、卸载和重新挂载。尚待核定的是原桌面宿主在重载截止时怎样处理仍在途的请求；本地工作器会先等已发请求结算。[业务与重载回放](../web/backend/test/shark-lingbao-parity.test.mjs) · [面板时钟对照](../web/frontend/test/lingbao-panel-clock.mjs) · [13 号验收记录](shark-plugins/13.md)

SHA-256 `349a19c5133c782188d807f25d77f20d33fb86b9da9b249baec76a3631d54ae5`。[原包main.jsc](../_shark/%E7%81%B5%E5%AE%9D%E8%87%AA%E5%8A%A8%E5%A4%84%E7%90%86%5B%E7%8E%8B%E5%8F%94%5D%401.6.1/main.jsc) · [原包panel.vue](../_shark/%E7%81%B5%E5%AE%9D%E8%87%AA%E5%8A%A8%E5%A4%84%E7%90%86%5B%E7%8E%8B%E5%8F%94%5D%401.6.1/panel.vue) · [原包rule.vue](../_shark/%E7%81%B5%E5%AE%9D%E8%87%AA%E5%8A%A8%E5%A4%84%E7%90%86%5B%E7%8E%8B%E5%8F%94%5D%401.6.1/rule.vue)

**原版可直接辨识的按钮**　操作、清空全部

**界面调用的宿主方法（静态名称）**　`needRefresh`、`getShowData`、`doOp`、`@createDownload`

**原包执行文件（3）**　`adpter.jsc`、`main.jsc`、`plugin.jsc`

|规则项|原始默认值|功能或活动|原包执行文件中的同名标识¹|本地后端同名标识²|
|---|---|---|---|---|
|`setindex`|规则页|守卫序号 · 输入序号，多个用逗号分隔，按回车确认 [原文](../_shark/%E7%81%B5%E5%AE%9D%E8%87%AA%E5%8A%A8%E5%A4%84%E7%90%86%5B%E7%8E%8B%E5%8F%94%5D%401.6.1/rule.vue#L292)|未命中|未命中|
|`setindex_list`|规则页|规则页将输入解析为守卫序号列表，删除或清空序号时同步更新|`plugin.jsc`|[lingbao.ts:662](../web/backend/src/workers/modules/lingbao.ts#L662)|
|`time_interval`|规则页|灵宝运行间隔，界面将 1、6、12、24 小时换算为分钟保存|`plugin.jsc`|[engine.ts:322](../web/backend/src/shark/engine.ts#L322)、[timeFarm.ts:402](../web/backend/src/shark/timeFarm.ts#L402)|
|`setorder`|规则页|替换逻辑 · 请选择替换逻辑 [原文](../_shark/%E7%81%B5%E5%AE%9D%E8%87%AA%E5%8A%A8%E5%A4%84%E7%90%86%5B%E7%8E%8B%E5%8F%94%5D%401.6.1/rule.vue#L283)|`plugin.jsc`|[lingbao.ts:640](../web/backend/src/workers/modules/lingbao.ts#L640)|
|`xzlb_cj`|规则页|常驻灵宝抽奖 · 请选择抽奖方式 [原文](../_shark/%E7%81%B5%E5%AE%9D%E8%87%AA%E5%8A%A8%E5%A4%84%E7%90%86%5B%E7%8E%8B%E5%8F%94%5D%401.6.1/rule.vue#L238)|`plugin.jsc`|[lingbao.ts:167](../web/backend/src/workers/modules/lingbao.ts#L167)|
|`txlb_cj`|规则页|特选灵宝抽奖 · 请选择抽奖方式 [原文](../_shark/%E7%81%B5%E5%AE%9D%E8%87%AA%E5%8A%A8%E5%A4%84%E7%90%86%5B%E7%8E%8B%E5%8F%94%5D%401.6.1/rule.vue#L243)|`plugin.jsc`|[lingbao.ts:167](../web/backend/src/workers/modules/lingbao.ts#L167)|
|`forbid_1star`|规则页|非1星灵宝 [原文](../_shark/%E7%81%B5%E5%AE%9D%E8%87%AA%E5%8A%A8%E5%A4%84%E7%90%86%5B%E7%8E%8B%E5%8F%94%5D%401.6.1/rule.vue#L328)|`plugin.jsc`|[lingbao.ts:168](../web/backend/src/workers/modules/lingbao.ts#L168)|
|`forbid_1level`|规则页|非1级灵宝 [原文](../_shark/%E7%81%B5%E5%AE%9D%E8%87%AA%E5%8A%A8%E5%A4%84%E7%90%86%5B%E7%8E%8B%E5%8F%94%5D%401.6.1/rule.vue#L329)|`plugin.jsc`|[lingbao.ts:168](../web/backend/src/workers/modules/lingbao.ts#L168)|
|`forbid_same_quality`|规则页|非同品质灵宝 [原文](../_shark/%E7%81%B5%E5%AE%9D%E8%87%AA%E5%8A%A8%E5%A4%84%E7%90%86%5B%E7%8E%8B%E5%8F%94%5D%401.6.1/rule.vue#L330)|`plugin.jsc`|[lingbao.ts:169](../web/backend/src/workers/modules/lingbao.ts#L169)|
|`forbid_locked`|规则页|锁定灵宝 [原文](../_shark/%E7%81%B5%E5%AE%9D%E8%87%AA%E5%8A%A8%E5%A4%84%E7%90%86%5B%E7%8E%8B%E5%8F%94%5D%401.6.1/rule.vue#L331)|`plugin.jsc`|[lingbao.ts:169](../web/backend/src/workers/modules/lingbao.ts#L169)|
|`xzlb_lingcui_choice`|规则页|灵粹用于 [原文](../_shark/%E7%81%B5%E5%AE%9D%E8%87%AA%E5%8A%A8%E5%A4%84%E7%90%86%5B%E7%8E%8B%E5%8F%94%5D%401.6.1/rule.vue#L254)|`plugin.jsc`|[lingbao.ts:495](../web/backend/src/workers/modules/lingbao.ts#L495)|
|`tx_szlb_pool`|规则页|特选位置 [原文](../_shark/%E7%81%B5%E5%AE%9D%E8%87%AA%E5%8A%A8%E5%A4%84%E7%90%86%5B%E7%8E%8B%E5%8F%94%5D%401.6.1/rule.vue#L260)|`plugin.jsc`|[lingbao.ts:496](../web/backend/src/workers/modules/lingbao.ts#L496)|

<a id="rules-14"></a>

## 14　牧•功能[番茄]@0.0.1

**原包说明**　牧•功能（单版块插件）：养殖/饲养大厅/栖息大树/表演场/偷好友产物，各模块独立开关（含图鉴兑换、窝棚科研与建筑升级、黄金卡秒熟、表演场外派等）

**本地执行差异与待验项**　养殖、大厅和大树查询现分别检查子项开关，默认全关时无请求。本地入口已包含表演场、牧场养殖、窝棚及好友策略。五组配置、定时触发和原生页差异见[牧场功能验收](shark-plugins/14.md)。

SHA-256 `5288ede90d3492a4092ebab2614ec6c744ab177bf36ebfe48eb50acb26c58713`。[原包main.jsc](../_shark/%E7%89%A7%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/main.jsc) · [原包panel.vue](../_shark/%E7%89%A7%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/panel.vue) · [原包rule.vue](../_shark/%E7%89%A7%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/rule.vue)

**原版可直接辨识的按钮**　刷新、执行中/立即执行、兑换选中 ×、秒熟全部、兑1只、查询

**界面调用的宿主方法（静态名称）**　`getAScientificAnimal`、`@getXmlConfigElement`、`getOwnedBirdList`

**原包执行文件（10）**　`main.jsc`、`src/handle.jsc`、`src/model.jsc`、`src/utils.jsc`、`src/pasture/aquaculture.jsc`、`src/pasture/common.jsc`、`src/pasture/elfShow.jsc`、`src/pasture/hallFeeding.jsc`、`src/pasture/perchingTree.jsc`、`src/pasture/stealAnimal.jsc`

|规则项|原始默认值|功能或活动|原包执行文件中的同名标识¹|本地后端同名标识²|
|---|---|---|---|---|
|`enable`|`false`|插件总开关|未命中|[activityPrograms.js:5](../web/backend/src/shark/activityPrograms.js#L5)、[activitySchedule.ts:125](../web/backend/src/shark/activitySchedule.ts#L125)|
|`enable_aqua`|`false`|养殖子项总开关|`src/pasture/aquaculture.jsc`|[aquaculture.js:16](../web/backend/src/shark/pasture/aquaculture.js#L16)|
|`aq_interval`|`10`|扫描间隔（分钟；成熟/科研到期会自动提前执行）|`src/pasture/aquaculture.jsc`|[aquaculture.js:19](../web/backend/src/shark/pasture/aquaculture.js#L19)|
|`aq_food_min`|`500`|牧草低于该值自动补（0=不补牧草）|`src/pasture/aquaculture.jsc`|[aquaculture.js:56](../web/backend/src/shark/pasture/aquaculture.js#L56)|
|`aq_food_buy`|`false`|牧草不足时自动购买（消耗金币）|`src/pasture/aquaculture.jsc`|[aquaculture.js:59](../web/backend/src/shark/pasture/aquaculture.js#L59)|
|`aq_clean`|`true`|自动拍蚊子/扫便便（无消耗）|`src/pasture/aquaculture.jsc`|[aquaculture.js:64](../web/backend/src/shark/pasture/aquaculture.js#L64)|
|`aq_upgrade_house`|`false`|自动升级窝建筑（每轮最多1级，需牧场等级+金币）|`src/pasture/aquaculture.jsc`|[aquaculture.js:49](../web/backend/src/shark/pasture/aquaculture.js#L49)|
|`aq_upgrade_shed`|`false`|自动升级棚建筑（每轮最多1级，需牧场等级+金币）|`src/pasture/aquaculture.jsc`|[aquaculture.js:49](../web/backend/src/shark/pasture/aquaculture.js#L49)|
|`aq_house_research`|`[]`|窝科研动物cId列表（按位置循环开科研，消耗金币）|`src/pasture/aquaculture.jsc`|[aquaculture.js:76](../web/backend/src/shark/pasture/aquaculture.js#L76)|
|`aq_shed_research`|`[]`|棚科研动物cId列表（按位置循环开科研，消耗金币）|`src/pasture/aquaculture.jsc`|[aquaculture.js:76](../web/backend/src/shark/pasture/aquaculture.js#L76)|
|`aq_canned`|`false`|罐头自动加速（每阶段一次，对成长中的动物使用背包罐头）|`src/pasture/aquaculture.jsc`|[aquaculture.js:114](../web/backend/src/shark/pasture/aquaculture.js#L114)|
|`aq_canned_id`|`0`|指定罐头tId（0=自动挑浪费最小的罐头）|`src/pasture/aquaculture.jsc`|[aquaculture.js:342](../web/backend/src/shark/pasture/aquaculture.js#L342)|
|`aq_canned_threshold`|`0`|只对剩余≤该秒数的动物喂（0=不限制）|`src/pasture/aquaculture.jsc`|[aquaculture.js:116](../web/backend/src/shark/pasture/aquaculture.js#L116)|
|`aq_canned_book_only`|`false`|只对金钻图鉴动物使用罐头|`src/pasture/aquaculture.jsc`|[aquaculture.js:326](../web/backend/src/shark/pasture/aquaculture.js#L326)|
|`aq_canned_ids`|`""`|只对指定动物使用罐头（动物cId逗号分隔，空=不限）|`src/pasture/aquaculture.jsc`|[aquaculture.js:330](../web/backend/src/shark/pasture/aquaculture.js#L330)|
|`aq_release`|`false`|自动放养补空位（从背包投放动物）|`src/pasture/aquaculture.jsc`|[aquaculture.js:442](../web/backend/src/shark/pasture/aquaculture.js#L442)|
|`aq_animals`|`0`|放养模式 0=背包顺序 1=库存多优先 2=指定购买 3=库存少优先 4=等级高优先 5=等级低优先|`src/pasture/aquaculture.jsc`|[aquaculture.js:443](../web/backend/src/shark/pasture/aquaculture.js#L443)|
|`aq_house_id`|`""`|模式2：指定窝动物tId（不足自动购买，消耗金币）|`src/pasture/aquaculture.jsc`|[aquaculture.js:453](../web/backend/src/shark/pasture/aquaculture.js#L453)|
|`aq_shed_id`|`""`|模式2：指定棚动物tId（不足自动购买，消耗金币）|`src/pasture/aquaculture.jsc`|[aquaculture.js:447](../web/backend/src/shark/pasture/aquaculture.js#L447)|
|`aq_release_ids`|`""`|背包顺序模式下的优先放养tId（逗号分隔，空=按背包顺序）|`src/pasture/aquaculture.jsc`|[aquaculture.js:464](../web/backend/src/shark/pasture/aquaculture.js#L464)|
|`aq_happy_penguin`|`false`|优先放养欢心企鹅（tId 2439）|`src/pasture/aquaculture.jsc`|[aquaculture.js:428](../web/backend/src/shark/pasture/aquaculture.js#L428)|
|`aq_animal_priority`|`[]`|放养优先级（1=欢心企鹅 2=图鉴兑换 3=普通动物；空=默认1,2,3）|`src/pasture/aquaculture.jsc`|[aquaculture.js:183](../web/backend/src/shark/pasture/aquaculture.js#L183)|
|`aq_book_house`|`""`|窝图鉴放养：1点亮 2全三星 3-6指定章节三星 7背包图鉴动物直接放（空=关）|`src/pasture/aquaculture.jsc`|[aquaculture.js:502](../web/backend/src/shark/pasture/aquaculture.js#L502)|
|`aq_book_shed`|`""`|棚图鉴放养：同上七种模式（空=关）|`src/pasture/aquaculture.jsc`|[aquaculture.js:503](../web/backend/src/shark/pasture/aquaculture.js#L503)|
|`aq_green_mn`|`false`|图鉴兑换时绿色玛瑙不足自动兑换（消耗金钻）|`src/pasture/aquaculture.jsc`|[aquaculture.js:589](../web/backend/src/shark/pasture/aquaculture.js#L589)|
|`aq_claim_book`|`false`|自动领取图鉴点亮/星级奖励|`src/pasture/aquaculture.jsc`|[aquaculture.js:242](../web/backend/src/shark/pasture/aquaculture.js#L242)|
|`aq_gold_animal`|`false`|金钻窝/棚自动补金动物（2001=棚 2002=窝，消耗金钻购买）|`src/pasture/aquaculture.jsc`|[aquaculture.js:191](../web/backend/src/shark/pasture/aquaculture.js#L191)|
|`aq_jingzuan`|`[]`|金钻兑换列表（type：1招财猫/2蝴蝶/3金蟾/4富贵竹/5蘑菇/6招财树/7金钱龟/8貔貅）|`src/pasture/aquaculture.jsc`|[aquaculture.js:197](../web/backend/src/shark/pasture/aquaculture.js#L197)|
|`aq_lucky_bag`|`""`|自动开启的福袋道具id（350简单/351一般/352挑战/353随机，逗号分隔）|`src/pasture/aquaculture.jsc`|[aquaculture.js:214](../web/backend/src/shark/pasture/aquaculture.js#L214)|
|`aq_props`|`[]`|自动使用的道具id（248双倍经验/250中级幼崽/251高级幼崽卡等）|`src/pasture/aquaculture.jsc`|[aquaculture.js:818](../web/backend/src/shark/pasture/aquaculture.js#L818)|
|`aq_gold_card`|`false`|自动使用黄金动物卡（249，数量超过阈值才用）|`src/pasture/aquaculture.jsc`|[aquaculture.js:819](../web/backend/src/shark/pasture/aquaculture.js#L819)|
|`aq_gold_card_min`|`0`|黄金卡数量超过该值才使用|`src/pasture/aquaculture.jsc`|[aquaculture.js:843](../web/backend/src/shark/pasture/aquaculture.js#L843)|
|`aq_gold_card_mature`|`false`|黄金卡生效期间罐头贪心秒熟全部动物|`src/pasture/aquaculture.jsc`|[aquaculture.js:820](../web/backend/src/shark/pasture/aquaculture.js#L820)|
|`aq_gold_card_book_only`|`false`|秒熟只处理金钻图鉴动物|`src/pasture/aquaculture.jsc`|[aquaculture.js:858](../web/backend/src/shark/pasture/aquaculture.js#L858)|
|`enable_hall`|`false`|饲养大厅子项总开关|`src/pasture/hallFeeding.jsc`|[hallFeeding.js:11](../web/backend/src/shark/pasture/hallFeeding.js#L11)|
|`hf_interval`|`15`|扫描间隔（分钟）|`src/pasture/hallFeeding.jsc`|[hallFeeding.js:14](../web/backend/src/shark/pasture/hallFeeding.js#L14)|
|`hf_feed`|`true`|自动投喂（空位喂养，食物不足时按 hf_food_buy 购买）|`src/pasture/hallFeeding.jsc`|[hallFeeding.js:81](../web/backend/src/shark/pasture/hallFeeding.js#L81)|
|`hf_feed_ids`|`""`|只投喂指定动物（aid逗号分隔，空=全部）|`src/pasture/hallFeeding.jsc`|[hallFeeding.js:71](../web/backend/src/shark/pasture/hallFeeding.js#L71)|
|`hf_food_buy`|`0`|食物不足时购买 0=不买 1=金币 2=点券|`src/pasture/hallFeeding.jsc`|[hallFeeding.js:84](../web/backend/src/shark/pasture/hallFeeding.js#L84)、[runtime.js:257](../web/backend/src/shark/pasture/runtime.js#L257)|
|`hf_harvest`|`true`|自动收获产品|`src/pasture/hallFeeding.jsc`|[hallFeeding.js:110](../web/backend/src/shark/pasture/hallFeeding.js#L110)|
|`hf_magic`|`false`|魔力棒自动加速（消耗魔力棒，缩短生产剩余时间）|`src/pasture/hallFeeding.jsc`|[hallFeeding.js:120](../web/backend/src/shark/pasture/hallFeeding.js#L120)|
|`hf_magic_ids`|`""`|只对指定动物用魔力棒（aid逗号分隔，空=全部）|`src/pasture/hallFeeding.jsc`|[hallFeeding.js:72](../web/backend/src/shark/pasture/hallFeeding.js#L72)|
|`hf_sale`|`false`|自动售出产品（换金钻）|`src/pasture/hallFeeding.jsc`|[hallFeeding.js:55](../web/backend/src/shark/pasture/hallFeeding.js#L55)|
|`hf_help`|`false`|自动抚摸好友动物（上限按牧场VIP表，无VIP每日5次）|`src/pasture/hallFeeding.jsc`|[hallFeeding.js:139](../web/backend/src/shark/pasture/hallFeeding.js#L139)|
|`enable_bird`|`false`|栖息大树子项总开关|`src/pasture/perchingTree.jsc`|[perchingTree.js:54](../web/backend/src/shark/pasture/perchingTree.js#L54)|
|`bd_interval`|`20`|扫描间隔（分钟）|`src/pasture/perchingTree.jsc`|[perchingTree.js:57](../web/backend/src/shark/pasture/perchingTree.js#L57)|
|`bd_work_time`|`14400`|飞鸟单次工作时长（秒，如与游戏不符在此校准）|`src/pasture/perchingTree.jsc`|[perchingTree.js:76](../web/backend/src/shark/pasture/perchingTree.js#L76)|
|`bd_dispatch`|`[]`|派遣的飞鸟类型（sale_type 数组；空=不派遣）|`src/pasture/perchingTree.jsc`|[perchingTree.js:152](../web/backend/src/shark/pasture/perchingTree.js#L152)|
|`bd_dispatch_ids`|`[]`|指定派遣的飞鸟id（优先于按类型派遣；来自「已拥有飞鸟」下拉）|`src/pasture/perchingTree.jsc`|[perchingTree.js:151](../web/backend/src/shark/pasture/perchingTree.js#L151)|
|`bd_uplv`|`false`|自动升级飞鸟（按品种表校准神羽+羽毛碎片，足够才升）|`src/pasture/perchingTree.jsc`|[perchingTree.js:182](../web/backend/src/shark/pasture/perchingTree.js#L182)|
|`bd_uplv_max`|`410`|rank+lv 复合上限（410=4阶10级封顶）|`src/pasture/perchingTree.jsc`|[perchingTree.js:183](../web/backend/src/shark/pasture/perchingTree.js#L183)|
|`bd_tree_uplv`|`false`|自动升级大树（精力点足够时，按 flybirdtree 表校准）|`src/pasture/perchingTree.jsc`|[perchingTree.js:216](../web/backend/src/shark/pasture/perchingTree.js#L216)|
|`bd_sale_fruit`|`false`|自动出售仓库果实|`src/pasture/perchingTree.jsc`|[perchingTree.js:292](../web/backend/src/shark/pasture/perchingTree.js#L292)|
|`bd_help`|`false`|自动请求好友飞鸟帮助（消耗金钻10/次；上限按VIP表）|`src/pasture/perchingTree.jsc`|[perchingTree.js:245](../web/backend/src/shark/pasture/perchingTree.js#L245)|
|`bd_help_types`|`[]`|帮助飞鸟的品种过滤（sale_type 数组；空=选最高级的）|`src/pasture/perchingTree.jsc`|[perchingTree.js:244](../web/backend/src/shark/pasture/perchingTree.js#L244)|
|`enable_show`|`false`|表演场子项总开关|`src/pasture/elfShow.jsc`|[elfShow.js:11](../web/backend/src/shark/pasture/elfShow.js#L11)|
|`pf_interval`|`15`|扫描间隔（分钟）|`src/pasture/elfShow.jsc`|[elfShow.js:14](../web/backend/src/shark/pasture/elfShow.js#L14)|
|`pf_tili_free_only`|`true`|true=只消耗免费体力 false=免费用完后可消耗道具体力|`src/pasture/elfShow.jsc`|[elfShow.js:110](../web/backend/src/shark/pasture/elfShow.js#L110)|
|`pf_sprite_home`|`""`|留家精灵opt_id列表（逗号分隔，按顺序上舞台0；空=按战力自动补位）|`src/pasture/elfShow.jsc`|[elfShow.js:59](../web/backend/src/shark/pasture/elfShow.js#L59)|
|`pf_sprite_away`|`""`|外派精灵opt_id列表（逗号分隔，自动找好友家空闲舞台）|`src/pasture/elfShow.jsc`|[elfShow.js:60](../web/backend/src/shark/pasture/elfShow.js#L60)|
|`pf_kick_id`|`""`|踢台精灵opt_id（上阵后立即下阵，空=不踢）|`src/pasture/elfShow.jsc`|[elfShow.js:61](../web/backend/src/shark/pasture/elfShow.js#L61)|
|`pf_keep_last`|`false`|留家精灵演满3次保留最后一次收获（保证连续派遣）|`src/pasture/elfShow.jsc`|[elfShow.js:62](../web/backend/src/shark/pasture/elfShow.js#L62)|
|`pf_pk`|`false`|自动PK（选表演值差>100且舞台等级最低的目标）|`src/pasture/elfShow.jsc`|[elfShow.js:142](../web/backend/src/shark/pasture/elfShow.js#L142)|
|`pf_pk_max`|`2`|每日PK次数上限|`src/pasture/elfShow.jsc`|[elfShow.js:144](../web/backend/src/shark/pasture/elfShow.js#L144)|
|`pf_warehouse_uplv`|`0`|仓库扩容目标等级（0=不扩容，按配置表校准资源）|`src/pasture/elfShow.jsc`|[elfShow.js:39](../web/backend/src/shark/pasture/elfShow.js#L39)|
|`pf_secret_box`|`false`|自动开仓库神秘礼盒|`src/pasture/elfShow.jsc`|[elfShow.js:160](../web/backend/src/shark/pasture/elfShow.js#L160)|
|`pf_secret_six`|`false`|仅6连开（不足6盒+5券不开）|`src/pasture/elfShow.jsc`|[elfShow.js:164](../web/backend/src/shark/pasture/elfShow.js#L164)|
|`pf_sell`|`""`|自动出售的仓库道具tcId（逗号分隔，空=不出售）|`src/pasture/elfShow.jsc`|[elfShow.js:177](../web/backend/src/shark/pasture/elfShow.js#L177)|
|`pf_sell_keep`|`0`|每种道具保留数量（超出部分售出）|`src/pasture/elfShow.jsc`|[elfShow.js:179](../web/backend/src/shark/pasture/elfShow.js#L179)|
|`enable_steal`|`false`|偷好友产物子项总开关|`src/pasture/stealAnimal.jsc`|[stealAnimal.js:21](../web/backend/src/shark/pasture/stealAnimal.js#L21)|
|`st_interval`|`30`|扫描间隔（分钟）|`src/pasture/stealAnimal.jsc`|[stealAnimal.js:25](../web/backend/src/shark/pasture/stealAnimal.js#L25)|
|`st_help_produce`|`true`|帮好友抓动物去生产（帮抓后产物落地时间可预知，到点精准回偷）|`src/pasture/stealAnimal.jsc`|[stealAnimal.js:153](../web/backend/src/shark/pasture/stealAnimal.js#L153)|

<a id="rules-15"></a>

## 15　牧场家族任务与商店[朝暮夕阳]@6.5

**原包说明**　需加入牧场家族才能使用该插件。仅当牧场家族出现对应任务时才会自动做任务。需关闭其他辅助或插件的相关功能设置，以免影响任务完成。

**本地执行差异与待验项**　插件入口用牧场服务器时间调度家族任务、商店、临时操作和福袋，44 个控件的默认值、时段和失败重试见[牧场家族验收](shark-plugins/15.md)。原包 mainLoop 遇异常等待 600 秒。work_hour 支持 1 至 22 点及周四覆盖，前缀 ! 或 ！ 可停用自定义项。shop_exc 按标点拆分并去重，编队 bt_jl1 至 bt_jl3 检查跨队重复。本地原生商店按名称包含关系选货，每件兑换后等 250 毫秒。该动作不经过上述插件入口。

SHA-256 `b166e6677d66c9d8f44f04c3d8eb854c342245a019bb2a143ed29e9032052e8c`。[原包main.jsc](../_shark/%E7%89%A7%E5%9C%BA%E5%AE%B6%E6%97%8F%E4%BB%BB%E5%8A%A1%E4%B8%8E%E5%95%86%E5%BA%97%5B%E6%9C%9D%E6%9A%AE%E5%A4%95%E9%98%B3%5D%406.5/main.jsc) · [原包panel.vue](../_shark/%E7%89%A7%E5%9C%BA%E5%AE%B6%E6%97%8F%E4%BB%BB%E5%8A%A1%E4%B8%8E%E5%95%86%E5%BA%97%5B%E6%9C%9D%E6%9A%AE%E5%A4%95%E9%98%B3%5D%406.5/panel.vue) · [原包rule.vue](../_shark/%E7%89%A7%E5%9C%BA%E5%AE%B6%E6%97%8F%E4%BB%BB%E5%8A%A1%E4%B8%8E%E5%95%86%E5%BA%97%5B%E6%9C%9D%E6%9A%AE%E5%A4%95%E9%98%B3%5D%406.5/rule.vue)

**规则页按钮**　九处问号分别解释放生、投喂、花园选人、表演场选人、排位编队、点赞、月度兑换及奇遇两间商店。[44 项规则与帮助说明](shark-plugins/15.md)

**界面调用的宿主方法（静态名称）**　`@getJsonConfigElement`

**原包执行文件（2）**　`config_mc_ini_info.jsc`、`main.jsc`

|规则项|原始默认值|功能或活动|原包执行文件中的同名标识¹|本地后端同名标识²|
|---|---|---|---|---|
|`goldtree`|`[]`|自动处理精灵花园金钻树|`main.jsc`|[round.js:580](../web/backend/src/shark/ranchFamily/round.js#L580)、[spriteSuite.ts:55](../web/backend/src/workers/modules/spriteSuite.ts#L55)|
|`baokuchou`|`[]`|精灵宝库自动抽奖|`main.jsc`|[round.js:1336](../web/backend/src/shark/ranchFamily/round.js#L1336)|
|`qihuanchou`|`[]`|奇幻商店自动抽奖|`main.jsc`|[round.js:1336](../web/backend/src/shark/ranchFamily/round.js#L1336)|
|`jingling_release`|`[]`|放生精灵仓库低品质精灵|`main.jsc`|[round.js:443](../web/backend/src/shark/ranchFamily/round.js#L443)|
|`jingling_shop`|`[]`|精灵商店购买|`main.jsc`|[round.js:90](../web/backend/src/shark/ranchFamily/round.js#L90)、[rules.ts:3](../web/backend/src/shark/ranchFamily/rules.ts#L3)|
|`month_taskexc`|`[]`|自动兑换月度福利积分奖励|`main.jsc`|[round.js:1245](../web/backend/src/shark/ranchFamily/round.js#L1245)、[rules.ts:3](../web/backend/src/shark/ranchFamily/rules.ts#L3)|
|`jlqy_chou`|`[]`|精灵奇遇抽奖和领取累计奖励|`main.jsc`|[round.js:1143](../web/backend/src/shark/ranchFamily/round.js#L1143)|
|`jlqy_qyexc`|`[]`|精灵奇遇奇遇商店兑换|`main.jsc`|[activities.ts:88](../web/backend/src/shark/ranchFamily/activities.ts#L88)、[round.js:1211](../web/backend/src/shark/ranchFamily/round.js#L1211)|
|`jlqy_hyexc`|`[]`|精灵奇遇活跃商店兑换|`main.jsc`|[activities.ts:88](../web/backend/src/shark/ranchFamily/activities.ts#L88)、[round.js:1226](../web/backend/src/shark/ranchFamily/round.js#L1226)|
|`work_hour`|规则页|几点以后开始执行(默认12点)|`main.jsc`|[round.js:53](../web/backend/src/shark/ranchFamily/round.js#L53)|
|`linshi`|规则页|[临时]自动处理农场摇钱树/手农周礼包/老农罐头工坊|`main.jsc`|[round.js:344](../web/backend/src/shark/ranchFamily/round.js#L344)|
|`openfudai`|规则页|自动打开牧场福袋|`main.jsc`|[round.js:354](../web/backend/src/shark/ranchFamily/round.js#L354)|
|`family_sign`|规则页|牧场家族自动签到|`main.jsc`|[round.js:410](../web/backend/src/shark/ranchFamily/round.js#L410)、[rules.ts:27](../web/backend/src/shark/ranchFamily/rules.ts#L27)|
|`task_get`|规则页|自动领取牧场家族任务奖励|`main.jsc`|[round.js:794](../web/backend/src/shark/ranchFamily/round.js#L794)|
|`shop_exc`|规则页|牧场家族商店兑换|`main.jsc`|[round.js:129](../web/backend/src/shark/ranchFamily/round.js#L129)|
|`lingzhugift_get`|规则页|自动领取精灵花园0级领主每日礼包|`main.jsc`|[round.js:564](../web/backend/src/shark/ranchFamily/round.js#L564)|
|`sponsorbox_get`|规则页|自动收取精灵表演场赞助箱|`main.jsc`|[round.js:429](../web/backend/src/shark/ranchFamily/round.js#L429)|
|`dailygift_get`|规则页|自动领取精灵表演场每日任务和累计活跃点奖励|`main.jsc`|[round.js:438](../web/backend/src/shark/ranchFamily/round.js#L438)|
|`all_play_do`|规则页|自动全部精灵玩耍|`main.jsc`|[round.js:1529](../web/backend/src/shark/ranchFamily/round.js#L1529)|
|`feed_do`|规则页|自动完成投喂罐头任务|`main.jsc`|[round.js:774](../web/backend/src/shark/ranchFamily/round.js#L774)|
|`uplv_do`|规则页|自动完成精灵升级任务|`main.jsc`|[round.js:765](../web/backend/src/shark/ranchFamily/round.js#L765)|
|`train_do`|规则页|自动完成精灵训练任务|`main.jsc`|[round.js:768](../web/backend/src/shark/ranchFamily/round.js#L768)|
|`play_do`|规则页|自动完成精灵玩耍任务|`main.jsc`|[round.js:771](../web/backend/src/shark/ranchFamily/round.js#L771)|
|`culture_do`|规则页|自动完成精灵培训任务|`main.jsc`|[round.js:1287](../web/backend/src/shark/ranchFamily/round.js#L1287)|
|`hysprite_list`|规则页|指定花园场上的精灵|`main.jsc`|[round.js:95](../web/backend/src/shark/ranchFamily/round.js#L95)|
|`upbility_do`|规则页|自动完成精灵能力提升任务|`main.jsc`|[round.js:906](../web/backend/src/shark/ranchFamily/round.js#L906)|
|`bycsprite_list`|规则页|指定表演场里的精灵|`main.jsc`|[round.js:112](../web/backend/src/shark/ranchFamily/round.js#L112)|
|`qytask_do`|规则页|兼做精灵奇遇以上任务|`main.jsc`|[round.js:1177](../web/backend/src/shark/ranchFamily/round.js#L1177)|
|`shiguang_do`|规则页|兼做收获时光以上任务及领取奖励|`main.jsc`|[round.js:866](../web/backend/src/shark/ranchFamily/round.js#L866)|
|`shiguang_exc`|规则页|收获时光商店兑换|`main.jsc`|[round.js:141](../web/backend/src/shark/ranchFamily/round.js#L141)|
|`lianhuan_do`|规则页|兼做精灵联欢以上任务及领取奖励|`main.jsc`|[round.js:981](../web/backend/src/shark/ranchFamily/round.js#L981)|
|`pk_do`|规则页|自动完成精灵每日比赛|`main.jsc`|[round.js:2247](../web/backend/src/shark/ranchFamily/round.js#L2247)|
|`pk_jl1`|规则页|指定表演赛场比赛精灵|`main.jsc`|[round.js:163](../web/backend/src/shark/ranchFamily/round.js#L163)|
|`pk_jl2`|规则页|指定运动赛场比赛精灵|`main.jsc`|[round.js:180](../web/backend/src/shark/ranchFamily/round.js#L180)|
|`pk_jl3`|规则页|指定外形赛场比赛精灵|`main.jsc`|[round.js:197](../web/backend/src/shark/ranchFamily/round.js#L197)|
|`battle_do`|规则页|自动完成精灵竞技排位赛|`main.jsc`|[round.js:2073](../web/backend/src/shark/ranchFamily/round.js#L2073)|
|`bt_jl1`|规则页|指定排位赛编队1精灵|`main.jsc`|[round.js:217](../web/backend/src/shark/ranchFamily/round.js#L217)|
|`bt_jl2`|规则页|指定排位赛编队2精灵|`main.jsc`|[round.js:238](../web/backend/src/shark/ranchFamily/round.js#L238)|
|`bt_jl3`|规则页|指定排位赛编队3精灵|`main.jsc`|[round.js:259](../web/backend/src/shark/ranchFamily/round.js#L259)|
|`battle_reward`|规则页|自动领取排位赛奖励|`main.jsc`|[round.js:2204](../web/backend/src/shark/ranchFamily/round.js#L2204)|
|`battle_like`|规则页|精灵竞技排位赛荣耀殿堂自动点赞|`main.jsc`|[round.js:2232](../web/backend/src/shark/ranchFamily/round.js#L2232)|
|`month_taskdraw`|规则页|自动领取月度福利任务奖励|`main.jsc`|[round.js:1245](../web/backend/src/shark/ranchFamily/round.js#L1245)|
|`jlqy_do`|规则页|精灵奇遇|`main.jsc`|[round.js:1131](../web/backend/src/shark/ranchFamily/round.js#L1131)|
|`jlqy_gift`|规则页|精灵奇遇领取活跃任务奖励|`main.jsc`|[round.js:1202](../web/backend/src/shark/ranchFamily/round.js#L1202)|

02 农·时光已逐轮对照原包节气偷种。第一轮未取满，第二轮切换周计划，监视地块到期时的请求、两轮等待及确认数量均已对齐。桌面入口仍使用当日配额，两个入口共用账号的地块提交记录及服务端日上限。插件面板单独记录本实例的成功数、计划、扫描和日志；查询失败保留上次配额并显示原因。已验证单条节气奖励数组的入账，02/05 两种顺序均继续处理其他地块。[02 逐项验收](shark-plugins/02.md#共享文件待办与验收边界)
