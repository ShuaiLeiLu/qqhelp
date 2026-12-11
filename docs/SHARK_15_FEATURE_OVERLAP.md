# Shark 十五个插件的功能去重对照

编号沿用 [十五插件功能总表](SHARK_15_FUNCTION_AUDIT.md)。功能按玩家实际执行的动作归组。每个来源保留自己的开关、时段、筛选条件和失败处理。下表按玩家动作统计。执行时，各插件分别判断自己的规则。已接入的账号队列和库存回读覆盖哪些组合，见文末的跨插件回放。

## 两套活动插件

**矿山礼包特卖的两包领取顺序。** 仓库 UCConfig 的该场窗口为北京时间 2026-11-26 09:30 至 2026-12-02 23:59，第 1 档「每日免费礼包」标价 0、免费标记 1，每日限一份。回放将时钟置于该场。两版分别读取同一模拟账号的未领主页，延迟其中一个回包。先完成的一包取得一份；另一包仍按旧主页提交，模拟服务端以已领拒绝。下一轮两个入口均只查主页。对调两包顺序后，首包归属互换。两版均使用当前账号参数，两次提交分别计成功一次、拒绝一次。活动配置期限不同、免费档有歧义或资格未核实时不会自动领取。[双包账本](../web/backend/test/shark-tomato-shops.test.mjs)

**礼包特卖与星空祈愿的免费档确认（静态核对）。** REA 已复核两包的 `AppFarm30LiBaoTeMai` 与 `AppFarm30XingKongQiYuan`，两版均用第 1 档。对可核对的零价配置，本地接受数字 `0` 与原样文本 `"0"`，礼包特卖的免费标记同样接受数字 `1` 与文本 `"1"`。同一档位有多条记录时，星空祈愿也会跳过礼包领取，独立的活跃任务仍按规则处理。新增双轮夹具覆盖文本零价、混合类型冲突、空值及已领后只查询，待统一回放。[两版领取与次轮账本](../web/backend/test/shark-tomato-shops.test.mjs)

番茄和戒各有 110 个活动入口。按模块名归并为 112 项，其中 108 项两包都有，番茄、戒各有 2 项独有。108 项中，106 项入口函数文本归一后一致，2 项有实质差异。辅助函数、默认值、缓存有效期和调度仍需独立比较。

|需要保留的差异|原包表现|
|---|---|
|沐光系列|番茄版还有功德商店及末日 20 点后的兑换分支。|
|农场碎片兑换|番茄按开关和兑换时点处理；戒按兑换、转化两份选择列表处理。同一个规则名在两版的取值方式也不同。|
|仅番茄|感恩回馈、宝石抽奖。|
|仅戒|星聚汴梁、魔法池周期任务（2245）。|
|场次与重试|番茄按 6 点和 16 点开场，失败后一小时重试一次。戒区分 20 点前后，失败项每五分钟重试。|

**共有入口的成功计数（静态核对）。** 春节礼包、唤友重聚、言灵签到及牧场的冰雪好运礼、精灵奇遇、精灵联欢、收获时光在两版均用数字 `0` 判断普通业务成功。物华弥新与言灵抽卡只有部分请求用这种严格比较。本地通用统计此前把文本 `"0"` 也计成已完成，现在按各调用点的原包条件记数。言灵签到返回「已经领取过了」时也不增加已完成次数。新增两版回放用春节礼包、言灵签到和收获时光比较写入顺序、日志、确认次数和状态。[状态适配](../web/backend/src/shark/activityHost.ts) · [逐包回放](../web/backend/test/shark-activity-programs.test.mjs)

**番茄暮光功德和图鉴的奖励包（静态核对）。** 原包 `FarmMuGuang`（3373）在功德兑换和图鉴解锁中看 `pkg`，普通任务领奖仍比较 `ecode`。兑换返回奖励包但没有 `ecode` 时按原包确认。仅返回数字零但没有奖励包时，兑换和解锁仍走各自的失败分支。番茄工具转换器另外保留数字零判断，戒版转换器已有独立判断。新增混合回包对照等待统一运行。[原包位置](SHARK_ACTIVITY_FUNCTIONS.md) · [奖励包回放](../web/backend/test/shark-activity-programs.test.mjs)

**戒版独有的魔法池每日任务。** 每笔任务奖励成功后，原包先更新任务进度再记录次数，因此日志次数可能已经是下一档。重复领取提示及失败回包不产生成功日志。达到 4、8、12 次时分别检查阶段奖，已领标记跳过对应档位。回放逐笔对照两类成功日志、奖励顺序、请求参数及动作数；奖励文本使用与沐光用例相同的模拟转换器。[原包与本地对跑](../web/backend/test/shark-ring-replay.test.mjs)

**沐光系列的两遍任务检查。** 戒版每遍重新读取主页。单项领取被拒后仍检查后续任务，第二遍主页失败则结束本项。主页返回成功且任务数组为空时，两遍检查照常结束，再按开关查询商城。若成功回包缺少任务列表、列表为 null 或普通对象，或列表含 null 任务，原入口抛出 TypeError，调度进入异常处理。本地此前把缺列表当作普通失败。四组异常回包逐一对照，两边均只查一次主页。另核对玩家日志：领取成功时显示任务编号末两位，商城礼包成功时单列一条；拒绝的任务不写成功日志。已逐条比对日志、已确认动作数和请求顺序。回放为原函数注入奖励文本转换器，本地复用活动宿主的转换逻辑，未独立验证原桌面对未知物品的命名。兑换开关开启时还检查免费礼。番茄版另有功德商店和末日时段判断，两版须分别回放。原包入口及默认开关见下方 FarmMuGuang 行。[番茄实现](../web/backend/src/shark/activityPrograms.js#L2559) · [番茄双轮商城回放](../web/backend/test/shark-tomato-shops.test.mjs) · [戒版实现](../web/backend/src/shark/ringActivities.ts#L48) · [戒版逐请求回放](../web/backend/test/shark-ring-replay.test.mjs)

**碎片兑换的时间精度。** 番茄版只读取配置时间的小时部分。以「21:30」和活动末日为例，20:59:59 尚未开始，21:00:00 即可进入。在同一模拟账本连续跑两轮，分别核对剩余材料、积分和已兑数量。戒版按奖励与转换材料两份选择列表执行，其回放另覆盖只选转换项、可兑次数受限及材料不足。戒版日志已补齐未选择、开始兑换、无效奖励跳过、转换成功或拒绝、积分不足及兑换结果。拒绝时优先显示回包原因，成功兑换时使用回包的奖励字符串。戒版回放已逐条对照请求和日志。随后补充了精简活动目录的道具名称传递，该路径待整体验收。原包入口及配置键见下方 FarmPartConversion 行。[番茄实现](../web/backend/src/shark/activityPrograms.js#L2739) · [番茄双轮账本](../web/backend/test/shark-tomato-converter.test.mjs) · [戒版实现](../web/backend/src/shark/ringActivities.ts#L65) · [戒版逐请求回放](../web/backend/test/shark-ring-replay.test.mjs)

**碎片兑换的两种时钟和旧规则（静态核对）。** 03 的 `activityLogic`（5760）由活动时钟判断是否末日，另用宿主进程所在时区的本地钟点判断能否开始。宿主是 21:00:00、农场时钟仍是 20:59:59 时进入兑换；交换两组时刻则等待。生成执行器已保留该逻辑。11 的 `activityLogic`（2329）仅在奖励选项有长度时进入兑换。旧奖励对象没有长度时读首页后结束；材料规则为布尔真或含 `null` 时，一旦进入缺分转换并读到该项，就走原调度的异常分支。新增样本同时检查带正常材料的后一项不会先行扣减。两个版本的新增对照均待统一回放。[番茄双钟回放](../web/backend/test/shark-tomato-converter.test.mjs) · [戒版旧规则回放](../web/backend/test/shark-ring-replay.test.mjs)

自动调度另按注册指令计数。番茄实际注册 110 项，戒版实际注册 108 项，冰雪钓鱼、牧场黄钻日礼在戒版包内有函数但未注册。两者均由番茄注册。[逐项注册序号](SHARK_ACTIVITY_FUNCTIONS.md)

## 其他跨插件重叠

|玩家动作|插件编号|归组时要保留的差异|
|---|---|---|
|领取燃油、返航、结算、派遣潜艇|1、12|两包都发出深海写入请求。1 号以农场子模块开关和间隔驱动，12 号另有独立的运行模式、最低深度、船与海域名单。逐项比对订单、油桶和派遣条件。|
|普通土地播种、买种、施肥、收获、铲除|5、6|相同土地写入动作；5 号有收获前施肥、拒收/拒铲规则，6 号有优先种植、缺果优先和手套日期。普通田、VIP 花园和时光土地分开计。|
|时光土地铲除、施肥|2、6|手动铲除已确认使用同一时光农场的 landid。02 支持批量后回读，06 按地块逐笔提交。施肥已对照两个顺序各七种场景。同地剩两阶段时，两包可依次用肥；仅剩一份时最多消耗一份；8 号地明确拒绝后仍可在 25 号地使用。[施肥与铲除回放](../web/backend/test/shark-time-land-overlap.test.mjs)|
|节气种子与好友偷取|2、5、6|2、5 均有节气与好友偷取策略；6 号有节气种子获取、购买优先级。02/05 两种顺序均继续采未领地块，已采提示不增加计数；05/06 只领一份每日种子，仍分别执行播种、评级或积分领奖。[同账号回放](shark-plugins/05.md#0205-好友节气采集与-0506-每日节气种子共用账号回放)|
|库存锁定及解锁|4、5|两包均调用 cgi_farm_set_lock。4 号按种子、果实、成鱼等九类和周四时段执行；5 号另有种子锁、果实锁和出售配置。锁定对象、方向及名单要逐项比对。|
|小仙供奉、俸禄、邀请与删除|1、5|同一目标仍可重复提交；01 的日戳和邀请名单传入数值到期，宿主忽略写入。05 仅在显式勾选且供奉返回 -10002 时删除该好友。见下方双包回放。|
|金币换点券、VIP 化肥、农场评级领奖|1、5|两种执行顺序均已对跑。兑券按各包的真实宿主缓存判断，化肥保留各包批量与失败后的余数处理，评级奖励按各包的日期判断领取。|
|牧场连环任务、收获时光、精灵奇遇|3、11、15|两套活动与牧场家族包均能进入其中的领奖或兑换分支。家族包有自己的任务和兑换设置，同一礼包可能来自三个入口。见下方 a15、a16、a20 明细。|
|手农周礼包、御灵领主日礼|3、11、15|已逐请求对跑六种三开顺序，并分别使用最新和陈旧的周礼包主页。15 直接领取，03、11 先读活动信息。15 先领领主日礼时，后两包的重复领取回执还会影响等级礼包。[三包账本](#手农周礼包和御灵领主日礼)|
|牧场表演场、精灵操作|14、15|14 号按表演场规则执行，15 号可为家族任务安排精灵。两包均能出售表演场道具。14 卖出超出保留量的现存道具，15 只卖本次赞助箱中的道具；演出成果、每日任务奖和活跃奖仍分别结算。两种顺序及下一轮库存见[表演场双包回放](shark-plugins/14.md#shared-show-stock)。|
|牧场家族统计与家族任务|1、15|1 号商店统计与 15 号家族任务都查询家族首页和任务。读取同一份信息可单列，统计、做任务、商店兑换各有用途。|
|守卫装备、宝石与灵宝|7、8、13|同一守卫可用于多个模块。卸下装备、合成或镶嵌宝石、整理灵宝分别改变不同对象，独立保留。|
|农场家族科技、牧场家族任务|9、15|农场科技点升级与牧场任务、贡献兑换分属不同系统。|
|竞技场与矿山礼包/金鼎|10、3、11|可共用矿山主页数据。10 号的挖矿时间计算和指定对手 PK 与活动领奖分别计。|
|元旦腊梅香与放天灯|3、11 各自包内|活动模块及规则独立，但都有 2026001 等请求。核对活动控制器后应保留两个活动入口。|

## 守卫换装与宝石计数（07、08）

三件装备共四颗已镶宝石。用两份独立模拟库存分别运行原包回调和本地入口。07 将 2 号守卫的装备 11 卸下，移给 3 号，再把背包装备 13 穿给 2 号。08 在指定守卫的已有孔位均已镶满时只查询装备。两种操作顺序的最终归属相同：装备 11 的两颗、装备 12 的一颗归 3 号；装备 13 的一颗归 2 号。三次穿脱均保留孔位内容，没有消耗背包宝石。

|08 首次查询时点|2 号守卫没有装备时|两位守卫各自重新查到装备后|
|---|---|---|
|07 卸下前已查询 2 号|仍显示原计数 2。07 穿脱本身不刷新 08，08 查询到空列表也保留旧值。|2 号显示 1，3 号显示 3。|
|07 卸下后才查询 2 号|快照里没有 2 号这一项。|2 号显示 1，3 号显示 3。|

原包与本地逐步核对了 07 请求轨迹、08 查询的守卫编号、各步面板计数和最终孔位。这个样本验证按顺序提交并完成的操作，未测真实宿主同时提交时的回包交错。[共享库存回放](../web/backend/test/shark-guard-equip.test.mjs)

## 插件编号

|编号|原包|
|---:|---|
|1|农•功能[番茄]@0.0.1|
|2|农•时光[番茄]@0.0.1|
|3|农•活动[番茄]@0.0.1|
|4|农场仓库作物果实锁定、解锁[朝暮夕阳]@5.0|
|5|农场助手[毛巴马]@0.7.5|
|6|农场土地种植[戒]@1.6.3|
|7|守卫装备管理[佚名]@1.0.0|
|8|宝石合成[佚名]@1.1.0|
|9|家族科技升级[佚名]@1.0.0|
|10|梦幻竞技场[戒]@1.3.2|
|11|活动[戒]@2.7.1|
|12|潜艇自动化[柠檬]@1.0.8|
|13|灵宝自动处理[王叔]@1.6.1|
|14|牧•功能[番茄]@0.0.1|
|15|牧场家族任务与商店[朝暮夕阳]@6.5|

## 112 项活动的来源和默认规则

每行一个活动。下表只展示入口直接引用的规则；默认值来自各自的 shark.json5。未声明的值可能来自规则页或宿主。原包列给出各版入口偏移，点击可定位文件。

|活动|两版入口比较|番茄 / 戒原包位置|直接引用规则的默认值（番茄 / 戒）|
|---|---|---|---|
|浮生若梦（`ActivityFuShengRuoMeng`）|入口一致|[2955](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/ActivityFuShengRuoMeng.jsc) / [2941](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/ActivityFuShengRuoMeng.jsc)|`fsrm` `{"enable":false,"auto_search":false,"agree_model":0,"invite_qq_list":""}` / `{"enable":false,"auto_search":false,"invite_qq_list":"","agree_model":0}`|
|舌尖美食（`ActivitySheJianMeiShi`）|入口一致|[2117](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/ActivitySheJianMeiShi.jsc) / [2118](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/ActivitySheJianMeiShi.jsc)|`sjms` `{"enable":false,"free":false,"cook":false,"cook_area":[],"map":false,"meishi":false,"xunzhang":false}` / `{"enable":false,"free":false,"cook":false,"xunzhang":false,"meishi":false,"map":false,"cook_area":[1,2]}`|
|鱼跃龙门（`ActivityYuYueLongMen`）|入口一致|[4632](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/ActivityYuYueLongMen.jsc) / [4618](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/ActivityYuYueLongMen.jsc)|`yylm` `{"enable":false,"auto_jump":false,"auto_get":false,"auto_get_rank_gift":false,"agree_model":0,"invite_qq_list":""}` / `{"enable":false,"auto_get":false,"auto_get_rank_gift":false,"auto_jump":false,"invite_qq_list":"","agree_model":0}`|
|十四日签到（`AppFarm14QianDao`）|入口一致|[1349](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/AppFarm14QianDao.jsc) / [1383](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/AppFarm14QianDao.jsc)|`app_farm_fourteenqiandao` `true` / `false`|
|矿山返利购（`AppFarm30FanLiGou`）|入口一致|[1227](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/AppFarm30FanLiGou.jsc) / [1209](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/AppFarm30FanLiGou.jsc)|`app_farm_fanligou` `true` / `false`|
|竞技场礼包（`AppFarm30JingJiChangGift`）|入口一致|[1415](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/AppFarm30JingJiChangGift.jsc) / [1416](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/AppFarm30JingJiChangGift.jsc)|`app_farm_jingjichang_gift` `true` / `false`|
|矿工合成签到（`AppFarm30KuangGongHeCheng`）|入口一致|[1463](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/AppFarm30KuangGongHeCheng.jsc) / [1464](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/AppFarm30KuangGongHeCheng.jsc)|`app_farm_kuanggonghecheng` `true` / `false`|
|礼包特卖（`AppFarm30LiBaoTeMai`）|入口一致|[1108](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/AppFarm30LiBaoTeMai.jsc) / [1123](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/AppFarm30LiBaoTeMai.jsc)|`app_farm_libaotemai` `true` / `false`|
|矿山通行证（`AppFarm30Passport`）|入口一致|[2052](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/AppFarm30Passport.jsc) / [2067](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/AppFarm30Passport.jsc)|`app_farm_passport_normal` `true` / `false`<br>`app_farm_passport_master` `true` / `false`<br>`app_farm_passport_normal_final` `true` / `false`<br>`app_farm_passport_master_final` `true` / `false`|
|七日祈愿礼（`AppFarm30QiRiQiYuanLi`）|入口一致|[1159](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/AppFarm30QiRiQiYuanLi.jsc) / [1174](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/AppFarm30QiRiQiYuanLi.jsc)|`app_farm_qiriqiyuanli` `true` / `false`|
|更新礼包（`AppFarm30UpdateGift`）|入口一致|[1376](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/AppFarm30UpdateGift.jsc) / [1391](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/AppFarm30UpdateGift.jsc)|`app_farm_update_gift` `true` / `false`|
|新年矿工（`AppFarm30XinNianKuangGong`）|入口一致|[2422](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/AppFarm30XinNianKuangGong.jsc) / [2422](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/AppFarm30XinNianKuangGong.jsc)|`app_farm_xinniankuanggong` `true` / `false`<br>`app_farm_xinniankuanggong_get` `true` / `false`<br>`app_farm_xinniankuanggong_time_get` `true` / `false`|
|手农星爵VIP（`AppFarm30XingJue`）|入口一致|[1100](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/AppFarm30XingJue.jsc) / [1097](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/AppFarm30XingJue.jsc)|`app_farm_xingjue` `true` / `false`|
|星空祈愿（`AppFarm30XingKongQiYuan`）|入口一致|[2686](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/AppFarm30XingKongQiYuan.jsc) / [2706](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/AppFarm30XingKongQiYuan.jsc)|`app_farm_xingkongqiyuan` `true` / `false`<br>`app_farm_xingkongqiyuan_exchange` `true` / `false`|
|矿山周礼包（`AppFarm30ZhouLiBao`）|入口一致|[1181](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/AppFarm30ZhouLiBao.jsc) / [1215](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/AppFarm30ZhouLiBao.jsc)|`app_farm_zhoulibao` `true` / `false`|
|隐秘铂金矿洞（`AppFarmBoJinMine`）|入口一致|[1482](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/AppFarmBoJinMine.jsc) / [1501](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/AppFarmBoJinMine.jsc)|`app_farm_bojinmine` `true` / 未声明<br>`farm_jingzuanmijing_exchange` `true` / `false`|
|矿山大富翁（`AppFarmDaFuWeng`）|入口一致|[1280](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/AppFarmDaFuWeng.jsc) / [1295](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/AppFarmDaFuWeng.jsc)|`app_farm_dafuweng` `true` / `false`<br>`app_farm_dafuweng_exchange` `true` / `false`|
|黄金矿脉排行礼（`AppFarmGoldVeinRank`）|入口一致|[1148](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/AppFarmGoldVeinRank.jsc) / [1159](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/AppFarmGoldVeinRank.jsc)|`app_farm_goldvein` `true` / `false`|
|矿山金鼎精气大爆发（`AppFarmJingDing`）|入口一致|[2304](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/AppFarmJingDing.jsc) / [2319](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/AppFarmJingDing.jsc)|`app_farm_jingding` `true` / `false`|
|新年的一封信（`AppFarmNewYear`）|入口一致|[1121](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/AppFarmNewYear.jsc) / [1155](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/AppFarmNewYear.jsc)|`app_farm_newyear` `true` / `false`|
|消费星钻礼（`AppFarmXiaoFeiXIngZuanLi`）|入口一致|[1729](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/AppFarmXiaoFeiXIngZuanLi.jsc) / [1730](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/AppFarmXiaoFeiXIngZuanLi.jsc)|`app_farm_xfshl` `true` / `false`|
|星钻月度返利（`AppFarmYueDuChongZhiFanLi`）|入口一致|[2165](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/AppFarmYueDuChongZhiFanLi.jsc) / [2166](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/AppFarmYueDuChongZhiFanLi.jsc)|`app_farm_ydczfl` `true` / `false`<br>`app_farm_ydczfl_7000` `true` / `false`|
|全民礼包一（`Farm30BuChangGift`）|入口一致|[1318](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm30BuChangGift.jsc) / [1304](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30BuChangGift.jsc)|`farm_buchanggift` `true` / `false`|
|全民礼包二（`Farm30BuChangGift2`）|入口一致|[1460](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm30BuChangGift2.jsc) / [1446](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30BuChangGift2.jsc)|`farm_buchanggift2` `true` / `false`|
|捕鱼补领（`Farm30BuyuBuLing`）|入口一致|[976](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm30BuyuBuLing.jsc) / [962](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30BuyuBuLing.jsc)|`farm_buyubuling` `true` / `false`|
|等级礼包（`Farm30DengJiLiBao`）|入口一致|[1178](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm30DengJiLiBao.jsc) / [1164](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30DengJiLiBao.jsc)|`farm_dengjilibao` `true` / `false`|
|放天灯/腊梅香（`Farm30FangTianDeng`）|入口一致|[2715](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm30FangTianDeng.jsc) / [2701](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30FangTianDeng.jsc)|`farm_fangtiandeng` `true` / `false`<br>`farm_fangtiandeng_exchange` `true` / `false`|
|放烟花（`Farm30FangYanHua`）|入口一致|[3255](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm30FangYanHua.jsc) / [3241](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30FangYanHua.jsc)|`farm_fangyanhua` `true` / `false`<br>`farm_fangyanhua_exchange` `true` / `false`|
|丰收好礼（`Farm30FengShouHaoLi`）|入口一致|[2726](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm30FengShouHaoLi.jsc) / [2710](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30FengShouHaoLi.jsc)|`farm_fengshouhaoli` `true` / `false`<br>`farm_fengshouhaoli_exchange` `true` / `false`|
|欢乐福袋（`Farm30HuanLeFuDai`）|入口一致|[3063](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm30HuanLeFuDai.jsc) / [3049](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30HuanLeFuDai.jsc)|`farm_huanlefudai` `true` / `false`<br>`farm_huanlefudai_exchange` `true` / `false`|
|农场活跃礼包（`Farm30HuoYueLiBao`）|入口一致|[5967](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm30HuoYueLiBao.jsc) / [3970](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30HuoYueLiBao.jsc)|`farm_huoyuelibao` `true` / `false`|
|奖励补领（`Farm30JiangLiBuLing`）|入口一致|[1366](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm30JiangLiBuLing.jsc) / [1352](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30JiangLiBuLing.jsc)|`farm_jianglibuling` `true` / `false`|
|晶钻月卡（`Farm30JingZuanYueKa`）|入口一致|[1288](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm30JingZuanYueKa.jsc) / [1274](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30JingZuanYueKa.jsc)|`farm_jingzuanyueka` `true` / `false`|
|元旦腊梅香（`Farm30LaMeiXiang`）|入口一致|[2859](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm30LaMeiXiang.jsc) / [2845](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30LaMeiXiang.jsc)|`farm_lameixiang` `true` / `false`<br>`farm_lameixiang_exchange` `true` / `false`|
|摩天轮转盘（`Farm30MoTianLun`）|入口一致|[993](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm30MoTianLun.jsc) / [979](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30MoTianLun.jsc)|`farm_motianlun` `true` / `false`|
|农场月签到（`Farm30MonthSignin`）|入口一致|[1625](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm30MonthSignin.jsc) / [1611](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30MonthSignin.jsc)|`farm_month_signin` `true` / `false`|
|农场通行证（`Farm30Passport`）|入口一致|[2056](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm30Passport.jsc) / [2042](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30Passport.jsc)|`farm_passport_normal` `true` / `false`<br>`farm_passport_master` `true` / `false`<br>`farm_passport_normal_final` `true` / `false`<br>`farm_passport_master_final` `true` / `false`|
|神兵现世（`Farm30ShenBingXianShi`）|入口一致|[1951](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm30ShenBingXianShi.jsc) / [1937](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30ShenBingXianShi.jsc)|`farm_shenbingxianshi` `true` / `false`|
|深海转转乐（`Farm30ShenHaiZhuanZhuanLe`）|入口一致|[2286](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm30ShenHaiZhuanZhuanLe.jsc) / [2272](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30ShenHaiZhuanZhuanLe.jsc)|`farm_zhuanzhuanle` `true` / `false`<br>`farm_zhuanzhuanle_exchange` `true` / `false`<br>`farm_zhuanzhuanle_exchangeon20` `true` / `false`|
|守卫进阶1（`Farm30ShouWeiJinJie`）|入口一致|[1223](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm30ShouWeiJinJie.jsc) / [1209](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30ShouWeiJinJie.jsc)|`farm_showweijinjie` `true` / `false`|
|守卫进阶2（`Farm30ShouWeiJinJie2`）|入口一致|[3204](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm30ShouWeiJinJie2.jsc) / [3199](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30ShouWeiJinJie2.jsc)|`farm_showweijinjie2` `true` / `false`<br>`farm_showweijinjie2_exchange` `true` / `false`|
|守卫进阶3（`Farm30ShouWeiJinJie3`）|入口一致|[2826](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm30ShouWeiJinJie3.jsc) / [2814](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30ShouWeiJinJie3.jsc)|`farm_showweijinjie3` `true` / `false`<br>`farm_showweijinjie3_exchange` `true` / `false`|
|守卫培养（`Farm30ShouWeiPeiYang`）|入口一致|[1880](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm30ShouWeiPeiYang.jsc) / [1866](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30ShouWeiPeiYang.jsc)|`farm_shouweipeiyang` `true` / `false`|
|探索桃花源（`Farm30TanSuoTaoHuaYuan`）|入口一致|[2843](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm30TanSuoTaoHuaYuan.jsc) / [2829](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30TanSuoTaoHuaYuan.jsc)|`farm_tansuotaohuayuan` `true` / `false`<br>`farm_tansuotaohuayuan_exchange` `true` / `false`|
|童年记忆（`Farm30TongNianJiYi`）|入口一致|[3537](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm30TongNianJiYi.jsc) / [3523](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30TongNianJiYi.jsc)|`farm_tongnianjiyi` `true` / `false`<br>`farm_tongnianjiyi_exchange` `true` / `false`|
|农场VIP日礼（`Farm30VipDayGift`）|入口一致|[1023](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm30VipDayGift.jsc) / [1009](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30VipDayGift.jsc)|`farm_vipdaygift` `true` / `false`|
|农场VIP积分礼（`Farm30VipGift`）|入口一致|[1584](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm30VipGift.jsc) / [1570](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30VipGift.jsc)|`farm_vipgift` `true` / `false`|
|农场微端礼（`Farm30WeiDuanGift`）|入口一致|[1009](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm30WeiDuanGift.jsc) / [995](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30WeiDuanGift.jsc)|`farm_weiduan_week_gift` `true` / `false`|
|仙皇点将（`Farm30XianHuangDianJiang`）|入口一致|[2477](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm30XianHuangDianJiang.jsc) / [2463](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30XianHuangDianJiang.jsc)|`farm_xianhuangdianjiang` `true` / `false`<br>`farm_xianhuangdianjiang_bet` `true` / `false`<br>`farm_xianhuangdianjiang_exchange` `true` / `false`|
|农场新春红包（`Farm30XinCunHongBao`）|入口一致|[2048](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm30XinCunHongBao.jsc) / [2034](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30XinCunHongBao.jsc)|`farm_xincunhongbao` `true` / `false`<br>`farm_xincunhongbao_exchange` `true` / `false`|
|心想事成（`Farm30XinXiangShiCheng`）|入口一致|[2352](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm30XinXiangShiCheng.jsc) / [2371](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30XinXiangShiCheng.jsc)|`farm_xinxiangshicheng` `true` / `false`<br>`farm_xinxiangshicheng_exchange` `true` / `false`|
|星聚汴梁/农神灵韵（`Farm30XingJuBianLiang`）|仅戒|— / [3058](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30XingJuBianLiang.jsc)|`farm_xingjubianliang` 无此活动 / `false`<br>`farm_xingjubianliang_exchange_500` 无此活动 / `false`<br>`farm_xingjubianliang_exchange` 无此活动 / `false`|
|农场黄钻日礼（`Farm30YellowGift`）|入口一致|[832](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm30YellowGift.jsc) / [833](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30YellowGift.jsc)|`farm_yellow_gift` `true` / `false`|
|农场月度礼包（`Farm30YueDuLiBao`）|入口一致|[1007](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm30YueDuLiBao.jsc) / [993](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30YueDuLiBao.jsc)|`farm_yuedulibao` `true` / `false`|
|招财猫（`Farm30ZhaoCaiMao`）|入口一致|[1591](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm30ZhaoCaiMao.jsc) / [1577](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30ZhaoCaiMao.jsc)|`farm_zhaocaimao` `true` / `false`|
|农牧场周口令（`Farm30ZhouKouLing`）|入口一致|[2470](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm30ZhouKouLing.jsc) / [2393](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30ZhouKouLing.jsc)|`farm_zhoukouling` `true` / `false`|
|周一翻牌（`Farm30ZhouYiFanPai`）|入口一致|[1051](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm30ZhouYiFanPai.jsc) / [1052](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30ZhouYiFanPai.jsc)|`farm_zhouyifanpai` `true` / `false`|
|7日签到（`Farm7QianDao`）|入口一致|[1216](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm7QianDao.jsc) / [1235](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm7QianDao.jsc)|`farm_sevenqiandao` `true` / `false`|
|感恩回馈（`FarmBackGift`）|仅番茄|[1043](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/FarmBackGift.jsc) / —|`farm_backgift` `true` / 无此活动|
|农场好友日礼（`FarmFriend`）|入口一致|[2333](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/FarmFriend.jsc) / [2352](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/FarmFriend.jsc)|`farm_friend` `true` / `false`<br>`farm_friend_no` `true` / `false`|
|晶钻秘境（`FarmJingZuanMiJing`）|入口一致|[1162](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/FarmJingZuanMiJing.jsc) / [1181](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/FarmJingZuanMiJing.jsc)|`farm_jingzuanmijing` `true` / `false`<br>`farm_jingzuanmijing_exchange` `true` / `false`|
|灵石福利（`FarmLingShi`）|入口一致|[1067](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/FarmLingShi.jsc) / [1086](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/FarmLingShi.jsc)|`farm_lingshi` `true` / `false`|
|魔法池周期任务(2245)（`FarmMoFaChi`）|仅戒|— / [2229](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/FarmMoFaChi.jsc)|`farm_mofachi` 无此活动 / `false`|
|沐光系列（`FarmMuGuang`）|入口有差异|[3373](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/FarmMuGuang.jsc) / [1793](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/FarmMuGuang.jsc)|`farm_muguang` `true` / `false`<br>`farm_muguang_gongde` `true` / 未声明<br>`farm_muguang_dianji` `true` / 未声明<br>`farm_muguang_exchange` `true` / `false`|
|农场碎片兑换（`FarmPartConversion`）|入口有差异|[5760](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/FarmPartConversion.jsc) / [2329](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/FarmPartConversion.jsc)|`app_farm_partConversion` `false` / 未声明<br>`app_farm_partConversion_exTime` `"21:30"` / 未声明<br>`app_farm_partConversionExchange` 未声明 / 未声明|
|农场春节礼（`FarmSpring`）|入口一致|[2817](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/FarmSpring.jsc) / [1938](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/FarmSpring.jsc)|`farm_spring` `true` / `false`|
|物华秘辛（`FarmWuHuaMiXin`）|入口一致|[3791](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/FarmWuHuaMiXin.jsc) / [3810](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/FarmWuHuaMiXin.jsc)|`farm_wuhuamixin` `true` / `false`<br>`farm_wuhuamixin_exchange` `true` / `false`|
|言灵抽卡礼（`FarmYanLingChouKa`）|入口一致|[4586](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/FarmYanLingChouKa.jsc) / [4620](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/FarmYanLingChouKa.jsc)|`farm_yanlingchouka` `true` / `false`<br>`farm_yanlingchouka_free` `true` / `false`<br>`farm_yanlingchouka_exchange` `true` / `false`|
|言灵签到（`FarmYanLingSign`）|入口一致|[1894](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/FarmYanLingSign.jsc) / [1943](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/FarmYanLingSign.jsc)|`farm_yanling` `true` / `false`|
|矿山挖掘分享（`MineActivitymineunearth`）|入口一致|[1834](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/MineActivitymineunearth.jsc) / [1820](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/MineActivitymineunearth.jsc)|`app_farm_activitymineunearth` `true` / `false`<br>`app_farm_activitymineunearthChange` `true` / `false`|
|宝石抽奖（`MineBaoShiChouJiang`）|仅番茄|[5604](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/MineBaoShiChouJiang.jsc) / —|`kaikaile_enable` `false` / 无此活动<br>`kaikaile_method` `"1,1"` / 无此活动<br>`kaikaile_open_count` `""` / 无此活动<br>`kaikaile_reserve_baoshi` `""` / 无此活动<br>`kaikaile_ticket_target` `""` / 无此活动<br>`kaikaile_exchange_list` `""` / 无此活动<br>`kaikaile_the_last_day` `false` / 无此活动|
|幸运彩币（`MineCaiBi`）|入口一致|[1408](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/MineCaiBi.jsc) / [1450](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/MineCaiBi.jsc)|`app_farm_caibi` `true` / `false`|
|考古时代（`MineKaoGuShiDai`）|入口一致|[1361](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/MineKaoGuShiDai.jsc) / [1405](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/MineKaoGuShiDai.jsc)|`app_farm_kaogushidai` `true` / `false`|
|矿工糖果（`MineTangGuo`）|入口一致|[1413](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/MineTangGuo.jsc) / [1451](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/MineTangGuo.jsc)|`app_farm_tangguo` `true` / `false`|
|保护环境（`PastureBaoHuHuanJing`）|入口一致|[2240](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureBaoHuHuanJing.jsc) / [2226](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureBaoHuHuanJing.jsc)|`pasture_baohuhuanjing` `true` / `false`<br>`pasture_baohuhuanjing_exchange` `true` / `false`|
|冰雪钓鱼（`PastureBingXueDiaoYu`）|入口一致|[3257](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureBingXueDiaoYu.jsc) / [3275](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureBingXueDiaoYu.jsc)|`pasture_bingxuediaoyu` `true` / `false`<br>`pasture_bingxuediaoyu_exchange` `true` / `false`|
|牧场全民礼（`PastureBuChangGift`）|入口一致|[1006](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureBuChangGift.jsc) / [1049](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureBuChangGift.jsc)|`pasture_buchanggift` `true` / `false`|
|圣诞幸运礼（`PastureChristmasLuckGift`）|入口一致|[3373](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureChristmasLuckGift.jsc) / [3369](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureChristmasLuckGift.jsc)|`pasture_christmas_luck_gift` `true` / `false`<br>`pasture_christmas_luck_gift_exchange` `true` / `false`|
|花灵秘境（`PastureHuaLingMiJing`）|入口一致|[1140](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureHuaLingMiJing.jsc) / [1159](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureHuaLingMiJing.jsc)|`farm_hualingmijing` `true` / `false`<br>`farm_jingzuanmijing_exchange` `true` / `false`|
|欢乐表演季（`PastureHuanLeBiaoYanJi`）|入口一致|[1618](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureHuanLeBiaoYanJi.jsc) / [1637](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureHuanLeBiaoYanJi.jsc)|`pasture_biaoyanentrance` `true` / `false`|
|牧场活跃礼（`PastureHuoYueLiBao`）|入口一致|[1834](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureHuoYueLiBao.jsc) / [1881](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureHuoYueLiBao.jsc)|`pasture_huoyuelibao` `true` / `false`|
|精灵宝库/奇幻（`PastureJingLingBaoKu`）|入口一致|[1225](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureJingLingBaoKu.jsc) / [1299](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureJingLingBaoKu.jsc)|`pasture_jinglingbaoku` `true` / `false`|
|精灵秘宝（`PastureJingLingMiBao`）|入口一致|[2816](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureJingLingMiBao.jsc) / [2839](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureJingLingMiBao.jsc)|`pasture_jinglingmibao` `true` / `false`<br>`pasture_jinglingmibao_exchange` `true` / `false`|
|精灵奇遇（`PastureJingLingQiYu`）|入口一致|[4351](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureJingLingQiYu.jsc) / [4373](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureJingLingQiYu.jsc)|`pasture_jing_ling_qi_yu` `true` / `false`<br>`jing_ling_qi_yu_raffle` `true` / `false`<br>`pasture_jing_ling_qi_yu_exchange` `true` / `false`|
|牧场九宫格（`PastureJiuGongGe`）|入口一致|[1284](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureJiuGongGe.jsc) / [1342](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureJiuGongGe.jsc)|`pasture_jiugongge_signin` `true` / `false`|
|聚宝盆（`PastureJuBaoPeng`）|入口一致|[1341](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureJuBaoPeng.jsc) / [1327](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureJuBaoPeng.jsc)|`pasture_jubaopeng` `true` / `false`|
|口琴的魔力（`PastureKouQinDeMoLi`）|入口一致|[3398](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureKouQinDeMoLi.jsc) / [3420](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureKouQinDeMoLi.jsc)|`pasture_kuoqindemoli` `true` / `false`<br>`pasture_kuoqindemoli_exchange` `true` / `false`|
|牧场狂欢礼（`PastureKuangHuanLi`）|入口一致|[1960](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureKuangHuanLi.jsc) / [1989](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureKuangHuanLi.jsc)|`pasture_kuanghuanli` `true` / `false`|
|牧场联欢（`PastureLianHuan`）|入口一致|[3384](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureLianHuan.jsc) / [3407](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureLianHuan.jsc)|`pasture_lian_huan` `true` / `false`|
|粮票月卡（`PastureLiangPiaoYueKa`）|入口一致|[1293](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureLiangPiaoYueKa.jsc) / [1303](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureLiangPiaoYueKa.jsc)|`pasture_liangpiaoyueka` `true` / `false`|
|牧场月签到（`PastureMonthSignin`）|入口一致|[1568](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureMonthSignin.jsc) / [1607](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureMonthSignin.jsc)|`pasture_month_signin` `true` / `false`|
|敲罐子（`PastureQiaoGuanZi`）|入口一致|[1230](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureQiaoGuanZi.jsc) / [1273](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureQiaoGuanZi.jsc)|`pasture_qiaoguanzi` `true` / `false`|
|勤劳牧场主（`PastureQinLaoMuChangZhu`）|入口一致|[1079](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureQinLaoMuChangZhu.jsc) / [1122](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureQinLaoMuChangZhu.jsc)|`pasture_qinlaomuchangzhu` `true` / `false`|
|牧场全额返利签到（`PastureQuanEFanLi`）|入口一致|[1008](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureQuanEFanLi.jsc) / [1051](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureQuanEFanLi.jsc)|`pasture_quanefanli` `true` / `false`|
|牧场 SS 精灵兑换（`PastureSSJingLing`）|入口一致|[1811](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureSSJingLing.jsc) / [1816](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureSSJingLing.jsc)|`pasture_yuedu` `true` / `false`|
|神秘的陶罐（`PastureShenMiDeTaoGuan`）|入口一致|[3385](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureShenMiDeTaoGuan.jsc) / [3375](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureShenMiDeTaoGuan.jsc)|`pasture_shenmitaoguan` `true` / `false`<br>`pasture_shenmitaoguan_exchange` `true` / `false`|
|收获时光（`PastureShouHuoShiGuang`）|入口一致|[4555](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureShouHuoShiGuang.jsc) / [3954](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureShouHuoShiGuang.jsc)|`pasture_shouhuo_shiguang` `true` / `false`<br>`pasture_shouhuo_shiguang_exchange` `false` / `false`<br>`pasture_shouhuo_shiguang_list` `""` / 未声明<br>`pasture_shouhuo_shiguang_lp` `false` / `false`|
|牧场新春（`PastureSpringFestival`）|入口一致|[2141](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureSpringFestival.jsc) / [2160](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureSpringFestival.jsc)|`pasture_springfestival` `true` / `false`<br>`pasture_springfestival_exchange` `true` / `false`|
|超级竞速周（`PastureSuperRaceWeek`）|入口一致|[1535](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureSuperRaceWeek.jsc) / [1578](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureSuperRaceWeek.jsc)|`pasture_superraceweek` `true` / `false`|
|天子围猎（`PastureTianZiWeiLie`）|入口一致|[1787](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureTianZiWeiLie.jsc) / [1812](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureTianZiWeiLie.jsc)|`pasture_tianziweilie` `true` / `false`|
|牧场VIP幸运礼（`PastureVIPXingYunLi`）|入口一致|[1031](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureVIPXingYunLi.jsc) / [1074](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureVIPXingYunLi.jsc)|`pasture_vipxingyunli` `true` / `false`|
|牧场VIP日礼（`PastureVipDayGift`）|入口一致|[1219](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureVipDayGift.jsc) / [1281](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureVipDayGift.jsc)|`pasture_vipdaygift` `true` / `false`|
|牧场VIP积分礼（`PastureVipGift`）|入口一致|[1660](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureVipGift.jsc) / [1703](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureVipGift.jsc)|`pasture_vipgift` `true` / `false`|
|牧场微端礼（`PastureWeiDuanGift`）|入口一致|[1172](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureWeiDuanGift.jsc) / [1107](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureWeiDuanGift.jsc)|`pasture_weiduan_gift` `true` / `false`|
|牧场新春红包（`PastureXinCunHongBao`）|入口一致|[1992](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureXinCunHongBao.jsc) / [1992](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureXinCunHongBao.jsc)|`pasture_xincunhongbao` `true` / `false`<br>`pasture_xincunhongbao_exchange` `true` / `false`|
|幸运小海星（`PastureXingYunXiaoHaiXing`）|入口一致|[3283](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureXingYunXiaoHaiXing.jsc) / [3302](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureXingYunXiaoHaiXing.jsc)|`pasture_xingyunxiaohaixing` `true` / `false`<br>`pasture_xingyunxiaohaixing_exchange` `true` / `false`|
|星座幸运珠（`PastureXingZuoXingYunZhu`）|入口一致|[3936](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureXingZuoXingYunZhu.jsc) / [3926](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureXingZuoXingYunZhu.jsc)|`pasture_xingzuoxingyunzhu` `true` / `false`<br>`pasture_xingzuoxingyunzhu_exchange` `true` / `false`|
|牧场黄钻日礼（`PastureYellowGift`）|入口一致|[893](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureYellowGift.jsc) / [951](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureYellowGift.jsc)|`pasture_yellow_gift` `true` / `false`|
|游园寻宝（`PastureYouYuanXunBao`）|入口一致|[2237](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureYouYuanXunBao.jsc) / [2296](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureYouYuanXunBao.jsc)|`pasture_youyuanxunbao` `true` / `false`<br>`pasture_youyuanxunbao_exchange` `true` / `false`|
|御灵领主日礼（`PastureYuLinLingZhu`）|入口一致|[1295](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureYuLinLingZhu.jsc) / [1353](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureYuLinLingZhu.jsc)|`pasture_yulinglingzhu` `true` / `false`|
|牧场月卡（`PastureYueKa`）|入口一致|[1225](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureYueKa.jsc) / [1268](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureYueKa.jsc)|`pasture_biaoyanyueka` `true` / `false`|
|周年庆典（`PastureZhouNianQingDian`）|入口一致|[1070](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureZhouNianQingDian.jsc) / [1113](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureZhouNianQingDian.jsc)|`pasture_zhounianqingdian` `true` / `false`|

## 跨包请求证据

从 313 份 JSC 的函数文本中提取请求对象及调用参数里的字面量，按通道、路径及静态 act、cmd、mod、op、opt、type、task_type、action 比较。以下 72 个匹配至少涉及一款活动包以外的插件。相同请求可能是读操作，或参数仍由运行时生成。动态 URL、封装函数、计算字段可能漏检，id、目标对象、次数及缓存规则仍需比较。

|共同的请求特征|涉及的原包和文件|
|---|---|
|`{!mc}cgi_enter`|14 [src/handle.jsc](../_shark/%E7%89%A7%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/handle.jsc)<br>15 [main.jsc](../_shark/%E7%89%A7%E5%9C%BA%E5%AE%B6%E6%97%8F%E4%BB%BB%E5%8A%A1%E4%B8%8E%E5%95%86%E5%BA%97%5B%E6%9C%9D%E6%9A%AE%E5%A4%95%E9%98%B3%5D%406.5/main.jsc)|
|`{!mc}cgi_pasture_family act=index`|1 [src/shopApi.jsc](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/shopApi.jsc)<br>15 [main.jsc](../_shark/%E7%89%A7%E5%9C%BA%E5%AE%B6%E6%97%8F%E4%BB%BB%E5%8A%A1%E4%B8%8E%E5%95%86%E5%BA%97%5B%E6%9C%9D%E6%9A%AE%E5%A4%95%E9%98%B3%5D%406.5/main.jsc)|
|`{!mc}cgi_pasture_family act=task task_type=query`|1 [src/shopApi.jsc](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/shopApi.jsc)<br>15 [main.jsc](../_shark/%E7%89%A7%E5%9C%BA%E5%AE%B6%E6%97%8F%E4%BB%BB%E5%8A%A1%E4%B8%8E%E5%95%86%E5%BA%97%5B%E6%9C%9D%E6%9A%AE%E5%A4%95%E9%98%B3%5D%406.5/main.jsc)|
|`{!mc}cgi_pasture_kingdoms_activity act=a15drawcum`|3 [src/activities/PastureLianHuan.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureLianHuan.jsc)<br>11 [src/PastureLianHuan.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureLianHuan.jsc)<br>15 [main.jsc](../_shark/%E7%89%A7%E5%9C%BA%E5%AE%B6%E6%97%8F%E4%BB%BB%E5%8A%A1%E4%B8%8E%E5%95%86%E5%BA%97%5B%E6%9C%9D%E6%9A%AE%E5%A4%95%E9%98%B3%5D%406.5/main.jsc)|
|`{!mc}cgi_pasture_kingdoms_activity act=a15drawtask`|3 [src/activities/PastureLianHuan.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureLianHuan.jsc)<br>11 [src/PastureLianHuan.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureLianHuan.jsc)<br>15 [main.jsc](../_shark/%E7%89%A7%E5%9C%BA%E5%AE%B6%E6%97%8F%E4%BB%BB%E5%8A%A1%E4%B8%8E%E5%95%86%E5%BA%97%5B%E6%9C%9D%E6%9A%AE%E5%A4%95%E9%98%B3%5D%406.5/main.jsc)|
|`{!mc}cgi_pasture_kingdoms_activity act=a15index`|3 [src/activities/PastureLianHuan.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureLianHuan.jsc)<br>11 [src/PastureLianHuan.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureLianHuan.jsc)<br>15 [main.jsc](../_shark/%E7%89%A7%E5%9C%BA%E5%AE%B6%E6%97%8F%E4%BB%BB%E5%8A%A1%E4%B8%8E%E5%95%86%E5%BA%97%5B%E6%9C%9D%E6%9A%AE%E5%A4%95%E9%98%B3%5D%406.5/main.jsc)|
|`{!mc}cgi_pasture_kingdoms_activity act=a15rank`|3 [src/activities/PastureLianHuan.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureLianHuan.jsc)<br>11 [src/PastureLianHuan.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureLianHuan.jsc)<br>15 [main.jsc](../_shark/%E7%89%A7%E5%9C%BA%E5%AE%B6%E6%97%8F%E4%BB%BB%E5%8A%A1%E4%B8%8E%E5%95%86%E5%BA%97%5B%E6%9C%9D%E6%9A%AE%E5%A4%95%E9%98%B3%5D%406.5/main.jsc)|
|`{!mc}cgi_pasture_kingdoms_activity act=a16buy`|3 [src/activities/PastureShouHuoShiGuang.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureShouHuoShiGuang.jsc)<br>11 [src/PastureShouHuoShiGuang.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureShouHuoShiGuang.jsc)<br>15 [main.jsc](../_shark/%E7%89%A7%E5%9C%BA%E5%AE%B6%E6%97%8F%E4%BB%BB%E5%8A%A1%E4%B8%8E%E5%95%86%E5%BA%97%5B%E6%9C%9D%E6%9A%AE%E5%A4%95%E9%98%B3%5D%406.5/main.jsc)|
|`{!mc}cgi_pasture_kingdoms_activity act=a16draw`|3 [src/activities/PastureShouHuoShiGuang.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureShouHuoShiGuang.jsc)<br>11 [src/PastureShouHuoShiGuang.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureShouHuoShiGuang.jsc)<br>15 [main.jsc](../_shark/%E7%89%A7%E5%9C%BA%E5%AE%B6%E6%97%8F%E4%BB%BB%E5%8A%A1%E4%B8%8E%E5%95%86%E5%BA%97%5B%E6%9C%9D%E6%9A%AE%E5%A4%95%E9%98%B3%5D%406.5/main.jsc)|
|`{!mc}cgi_pasture_kingdoms_activity act=a16index`|3 [src/activities/PastureShouHuoShiGuang.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureShouHuoShiGuang.jsc)<br>11 [src/PastureShouHuoShiGuang.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureShouHuoShiGuang.jsc)<br>15 [main.jsc](../_shark/%E7%89%A7%E5%9C%BA%E5%AE%B6%E6%97%8F%E4%BB%BB%E5%8A%A1%E4%B8%8E%E5%95%86%E5%BA%97%5B%E6%9C%9D%E6%9A%AE%E5%A4%95%E9%98%B3%5D%406.5/main.jsc)|
|`{!mc}cgi_pasture_kingdoms_activity act=a16task`|3 [src/activities/PastureShouHuoShiGuang.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureShouHuoShiGuang.jsc)<br>11 [src/PastureShouHuoShiGuang.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureShouHuoShiGuang.jsc)<br>15 [main.jsc](../_shark/%E7%89%A7%E5%9C%BA%E5%AE%B6%E6%97%8F%E4%BB%BB%E5%8A%A1%E4%B8%8E%E5%95%86%E5%BA%97%5B%E6%9C%9D%E6%9A%AE%E5%A4%95%E9%98%B3%5D%406.5/main.jsc)|
|`{!mc}cgi_pasture_kingdoms_activity act=a17index`|3 [src/activities/PastureJingLingBaoKu.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureJingLingBaoKu.jsc)<br>11 [src/PastureJingLingBaoKu.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureJingLingBaoKu.jsc)<br>15 [main.jsc](../_shark/%E7%89%A7%E5%9C%BA%E5%AE%B6%E6%97%8F%E4%BB%BB%E5%8A%A1%E4%B8%8E%E5%95%86%E5%BA%97%5B%E6%9C%9D%E6%9A%AE%E5%A4%95%E9%98%B3%5D%406.5/main.jsc)|
|`{!mc}cgi_pasture_kingdoms_activity act=a20cal`|3 [src/activities/PastureJingLingQiYu.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureJingLingQiYu.jsc)<br>11 [src/PastureJingLingQiYu.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureJingLingQiYu.jsc)<br>15 [main.jsc](../_shark/%E7%89%A7%E5%9C%BA%E5%AE%B6%E6%97%8F%E4%BB%BB%E5%8A%A1%E4%B8%8E%E5%95%86%E5%BA%97%5B%E6%9C%9D%E6%9A%AE%E5%A4%95%E9%98%B3%5D%406.5/main.jsc)|
|`{!mc}cgi_pasture_kingdoms_activity act=a20drawtask`|3 [src/activities/PastureJingLingQiYu.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureJingLingQiYu.jsc)<br>11 [src/PastureJingLingQiYu.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureJingLingQiYu.jsc)<br>15 [main.jsc](../_shark/%E7%89%A7%E5%9C%BA%E5%AE%B6%E6%97%8F%E4%BB%BB%E5%8A%A1%E4%B8%8E%E5%95%86%E5%BA%97%5B%E6%9C%9D%E6%9A%AE%E5%A4%95%E9%98%B3%5D%406.5/main.jsc)|
|`{!mc}cgi_pasture_kingdoms_activity act=a20ex`|3 [src/activities/PastureJingLingQiYu.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureJingLingQiYu.jsc)<br>11 [src/PastureJingLingQiYu.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureJingLingQiYu.jsc)<br>15 [main.jsc](../_shark/%E7%89%A7%E5%9C%BA%E5%AE%B6%E6%97%8F%E4%BB%BB%E5%8A%A1%E4%B8%8E%E5%95%86%E5%BA%97%5B%E6%9C%9D%E6%9A%AE%E5%A4%95%E9%98%B3%5D%406.5/main.jsc)|
|`{!mc}cgi_pasture_kingdoms_activity act=a20index`|3 [src/activities/PastureJingLingQiYu.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureJingLingQiYu.jsc)<br>11 [src/PastureJingLingQiYu.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureJingLingQiYu.jsc)<br>15 [main.jsc](../_shark/%E7%89%A7%E5%9C%BA%E5%AE%B6%E6%97%8F%E4%BB%BB%E5%8A%A1%E4%B8%8E%E5%95%86%E5%BA%97%5B%E6%9C%9D%E6%9A%AE%E5%A4%95%E9%98%B3%5D%406.5/main.jsc)|
|`{!mc}cgi_pasture_kingdoms_activity act=a22index`|3 [src/activities/PastureJingLingBaoKu.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureJingLingBaoKu.jsc)<br>11 [src/PastureJingLingBaoKu.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureJingLingBaoKu.jsc)<br>15 [main.jsc](../_shark/%E7%89%A7%E5%9C%BA%E5%AE%B6%E6%97%8F%E4%BB%BB%E5%8A%A1%E4%B8%8E%E5%95%86%E5%BA%97%5B%E6%9C%9D%E6%9A%AE%E5%A4%95%E9%98%B3%5D%406.5/main.jsc)|
|`{!mc}cgi_pasture_login_click`|1 [src/shopApi.jsc](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/shopApi.jsc)<br>3 [src/activities/PastureJiuGongGe.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureJiuGongGe.jsc)<br>11 [src/PastureJiuGongGe.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureJiuGongGe.jsc)|
|`{!mc}cgi_pasture_sprite_garden act=mod_vip opt=3`|3 [src/activities/PastureYuLinLingZhu.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureYuLinLingZhu.jsc)<br>11 [src/PastureYuLinLingZhu.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureYuLinLingZhu.jsc)<br>15 [main.jsc](../_shark/%E7%89%A7%E5%9C%BA%E5%AE%B6%E6%97%8F%E4%BB%BB%E5%8A%A1%E4%B8%8E%E5%95%86%E5%BA%97%5B%E6%9C%9D%E6%9A%AE%E5%A4%95%E9%98%B3%5D%406.5/main.jsc)|
|`{!nc}act_ios_dingdan act=index`|1 [src/farm/fish.jsc](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/farm/fish.jsc)、[src/farm/xiaowu.jsc](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/farm/xiaowu.jsc)<br>2 [src/ncApi.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/ncApi.jsc)<br>6 [src/logic.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%9C%9F%E5%9C%B0%E7%A7%8D%E6%A4%8D%5B%E6%88%92%5D%401.6.3/src/logic.jsc)|
|`{!nc}act_ios_weekshop act=weekgift_get`|3 [src/activities/AppFarm30ZhouLiBao.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/AppFarm30ZhouLiBao.jsc)<br>11 [src/AppFarm30ZhouLiBao.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/AppFarm30ZhouLiBao.jsc)<br>15 [main.jsc](../_shark/%E7%89%A7%E5%9C%BA%E5%AE%B6%E6%97%8F%E4%BB%BB%E5%8A%A1%E4%B8%8E%E5%95%86%E5%BA%97%5B%E6%9C%9D%E6%9A%AE%E5%A4%95%E9%98%B3%5D%406.5/main.jsc)|
|`{!nc}act_vipland_shop act=index`|1 [src/shopApi.jsc](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/shopApi.jsc)<br>5 [src/garden/handle.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/src/garden/handle.jsc)|
|`{!nc}cgi_farm_friend act=invit`|1 [src/farm/xiaoxian.jsc](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/farm/xiaoxian.jsc)<br>5 [src/xiaoxian/logic.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/src/xiaoxian/logic.jsc)|
|`{!nc}cgi_farm_friend act=s`|1 [src/farm/xiaoxian.jsc](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/farm/xiaoxian.jsc)<br>5 [src/xiaoxian/logic.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/src/xiaoxian/logic.jsc)|
|`{!nc}cgi_farm_get_virtualtools`|1 [src/farm/exchange.jsc](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/farm/exchange.jsc)、[src/farm/fish.jsc](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/farm/fish.jsc)<br>5 [src/logic.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/src/logic.jsc)<br>6 [src/logic.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%9C%9F%E5%9C%B0%E7%A7%8D%E6%A4%8D%5B%E6%88%92%5D%401.6.3/src/logic.jsc)<br>14 [src/pasture/aquaculture.jsc](../_shark/%E7%89%A7%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/pasture/aquaculture.jsc)<br>15 [main.jsc](../_shark/%E7%89%A7%E5%9C%BA%E5%AE%B6%E6%97%8F%E4%BB%BB%E5%8A%A1%E4%B8%8E%E5%95%86%E5%BA%97%5B%E6%9C%9D%E6%9A%AE%E5%A4%95%E9%98%B3%5D%406.5/main.jsc)|
|`{!nc}cgi_farm_getFriendList`|1 [src/farm/xiaoxian.jsc](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/farm/xiaoxian.jsc)、[src/ncApi.jsc](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/ncApi.jsc)<br>2 [src/ncApi.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/ncApi.jsc)<br>5 [src/xiaoxian/logic.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/src/xiaoxian/logic.jsc)|
|`{!nc}cgi_farm_getFriendList mod=friend`|1 [src/farm/square.jsc](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/farm/square.jsc)、[src/farm/wish.jsc](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/farm/wish.jsc)、[src/farm/xiaoxian.jsc](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/farm/xiaoxian.jsc)<br>2 [src/ncApi.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/ncApi.jsc)<br>5 [src/friend-farm/scanner.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/src/friend-farm/scanner.jsc)、[src/xiaoxian/logic.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/src/xiaoxian/logic.jsc)|
|`{!nc}cgi_farm_getstatus_filter cmd=3`|1 [src/farm/wish.jsc](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/farm/wish.jsc)<br>5 [src/friend-farm/scanner.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/src/friend-farm/scanner.jsc)|
|`{!nc}cgi_farm_getusercrop`|1 [src/ncApi.jsc](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/ncApi.jsc)<br>2 [src/ncApi.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/ncApi.jsc)<br>4 [main.jsc](../_shark/%E5%86%9C%E5%9C%BA%E4%BB%93%E5%BA%93%E4%BD%9C%E7%89%A9%E6%9E%9C%E5%AE%9E%E9%94%81%E5%AE%9A%E3%80%81%E8%A7%A3%E9%94%81%5B%E6%9C%9D%E6%9A%AE%E5%A4%95%E9%98%B3%5D%405.0/main.jsc)<br>5 [src/jieqi/logic.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/src/jieqi/logic.jsc)、[src/logic.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/src/logic.jsc)<br>6 [src/logic.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%9C%9F%E5%9C%B0%E7%A7%8D%E6%A4%8D%5B%E6%88%92%5D%401.6.3/src/logic.jsc)|
|`{!nc}cgi_farm_index act=run`|2 [src/ncApi.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/ncApi.jsc)<br>3 [src/activities/_runtime.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/_runtime.jsc)<br>11 [src/utils.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/utils.jsc)|
|`{!nc}cgi_farm_index act=run mod=user`|1 [src/farm/fish.jsc](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/farm/fish.jsc)、[src/farm/square.jsc](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/farm/square.jsc)、[src/ncApi.jsc](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/ncApi.jsc)<br>5 [src/friend-farm/scanner.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/src/friend-farm/scanner.jsc)、[src/logic.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/src/logic.jsc)<br>6 [src/logic.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%9C%9F%E5%9C%B0%E7%A7%8D%E6%A4%8D%5B%E6%88%92%5D%401.6.3/src/logic.jsc)|
|`{!nc}cgi_farm_judge_score_draw`|1 [src/farm/exchange.jsc](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/farm/exchange.jsc)<br>5 [src/logic.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/src/logic.jsc)|
|`{!nc}cgi_farm_judge_score_index`|1 [src/farm/exchange.jsc](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/farm/exchange.jsc)<br>5 [src/logic.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/src/logic.jsc)|
|`{!nc}cgi_farm_money_coupon_change`|1 [src/farm/exchange.jsc](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/farm/exchange.jsc)<br>5 [src/logic.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/src/logic.jsc)|
|`{!nc}cgi_farm_opt mod=farmlandstatus`|5 [src/friend-farm/logic.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/src/friend-farm/logic.jsc)<br>6 [src/logic.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%9C%9F%E5%9C%B0%E7%A7%8D%E6%A4%8D%5B%E6%88%92%5D%401.6.3/src/logic.jsc)|
|`{!nc}cgi_farm_order_index`|1 [src/farm/square.jsc](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/farm/square.jsc)、[src/farm/transport.jsc](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/farm/transport.jsc)<br>2 [src/ncApi.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/ncApi.jsc)<br>6 [src/logic.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%9C%9F%E5%9C%B0%E7%A7%8D%E6%A4%8D%5B%E6%88%92%5D%401.6.3/src/logic.jsc)|
|`{!nc}cgi_farm_plant act=fertilize mod=farmlandstatus`|5 [src/logic.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/src/logic.jsc)<br>6 [src/logic.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%9C%9F%E5%9C%B0%E7%A7%8D%E6%A4%8D%5B%E6%88%92%5D%401.6.3/src/logic.jsc)|
|`{!nc}cgi_farm_plant act=harvest mod=farmlandstatus`|5 [src/logic.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/src/logic.jsc)<br>6 [src/logic.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%9C%9F%E5%9C%B0%E7%A7%8D%E6%A4%8D%5B%E6%88%92%5D%401.6.3/src/logic.jsc)|
|`{!nc}cgi_farm_plant act=planting mod=farmlandstatus`|5 [src/logic.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/src/logic.jsc)<br>6 [src/logic.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%9C%9F%E5%9C%B0%E7%A7%8D%E6%A4%8D%5B%E6%88%92%5D%401.6.3/src/logic.jsc)|
|`{!nc}cgi_farm_plant act=scarify mod=farmlandstatus`|5 [src/logic.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/src/logic.jsc)<br>6 [src/logic.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%9C%9F%E5%9C%B0%E7%A7%8D%E6%A4%8D%5B%E6%88%92%5D%401.6.3/src/logic.jsc)|
|`{!nc}cgi_farm_qzuan_query`|2 [src/ncApi.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/ncApi.jsc)<br>6 [src/logic.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%9C%9F%E5%9C%B0%E7%A7%8D%E6%A4%8D%5B%E6%88%92%5D%401.6.3/src/logic.jsc)|
|`{!nc}cgi_farm_seedhb`|1 [src/ncApi.jsc](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/ncApi.jsc)<br>2 [src/ncApi.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/ncApi.jsc)<br>6 [src/logic.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%9C%9F%E5%9C%B0%E7%A7%8D%E6%A4%8D%5B%E6%88%92%5D%401.6.3/src/logic.jsc)|
|`{!nc}cgi_farm_seedhb act=9`|4 [main.jsc](../_shark/%E5%86%9C%E5%9C%BA%E4%BB%93%E5%BA%93%E4%BD%9C%E7%89%A9%E6%9E%9C%E5%AE%9E%E9%94%81%E5%AE%9A%E3%80%81%E8%A7%A3%E9%94%81%5B%E6%9C%9D%E6%9A%AE%E5%A4%95%E9%98%B3%5D%405.0/main.jsc)<br>5 [src/jieqi/logic.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/src/jieqi/logic.jsc)、[src/logic.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/src/logic.jsc)|
|`{!nc}cgi_farm_steal_v2 act=scrounge mod=farmlandstatus`|2 [src/ncApi.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/ncApi.jsc)<br>5 [src/jieqi/logic.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/src/jieqi/logic.jsc)|
|`{!nc}cgi_farm_sx_dedicate`|1 [src/farm/xiaoxian.jsc](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/farm/xiaoxian.jsc)<br>5 [src/xiaoxian/logic.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/src/xiaoxian/logic.jsc)|
|`{!nc}cgi_farm_sx_dedicate_list`|1 [src/farm/xiaoxian.jsc](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/farm/xiaoxian.jsc)<br>5 [src/xiaoxian/logic.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/src/xiaoxian/logic.jsc)|
|`{!nc}cgi_farm_sx_get_money`|1 [src/farm/xiaoxian.jsc](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/farm/xiaoxian.jsc)<br>5 [src/xiaoxian/logic.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/src/xiaoxian/logic.jsc)|
|`{!nc}cgi_farm_time_space act=dig`|2 [src/ncApi.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/ncApi.jsc)<br>6 [handle.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%9C%9F%E5%9C%B0%E7%A7%8D%E6%A4%8D%5B%E6%88%92%5D%401.6.3/handle.jsc)|
|`{!nc}cgi_farm_time_space act=fertilize`|2 [src/ncApi.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/ncApi.jsc)<br>6 [src/logic.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%9C%9F%E5%9C%B0%E7%A7%8D%E6%A4%8D%5B%E6%88%92%5D%401.6.3/src/logic.jsc)|
|`{!nc}cgi_farm_time_space act=index`|2 [src/ncApi.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/ncApi.jsc)<br>6 [handle.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%9C%9F%E5%9C%B0%E7%A7%8D%E6%A4%8D%5B%E6%88%92%5D%401.6.3/handle.jsc)|
|`{!nc}cgi_farm_time_space act=sell type=1`|2 [src/ncApi.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/ncApi.jsc)<br>5 [src/logic.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/src/logic.jsc)|
|`{!nc}cgi_farm_virtualtool_exchange`|5 [src/logic.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/src/logic.jsc)<br>6 [src/logic.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%9C%9F%E5%9C%B0%E7%A7%8D%E6%A4%8D%5B%E6%88%92%5D%401.6.3/src/logic.jsc)<br>14 [src/pasture/aquaculture.jsc](../_shark/%E7%89%A7%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/pasture/aquaculture.jsc)|
|`{!nc}cgi_farm_xiaotan_index`|1 [src/farm/xiaotan.jsc](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/farm/xiaotan.jsc)<br>2 [src/ncApi.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/ncApi.jsc)<br>9 [main.jsc](../_shark/%E5%AE%B6%E6%97%8F%E7%A7%91%E6%8A%80%E5%8D%87%E7%BA%A7%5B%E4%BD%9A%E5%90%8D%5D%401.0.0/main.jsc)|
|`{!nc}cgi_ios_mine act=index`|3 [src/activities/AppFarmJingDing.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/AppFarmJingDing.jsc)、[src/activities/MineBaoShiChouJiang.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/MineBaoShiChouJiang.jsc)<br>10 [src/miningTime.jsc](../_shark/%E6%A2%A6%E5%B9%BB%E7%AB%9E%E6%8A%80%E5%9C%BA%5B%E6%88%92%5D%401.3.2/src/miningTime.jsc)<br>11 [src/AppFarmJingDing.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/AppFarmJingDing.jsc)|
|`{!nc}cgi_multipkg act=index`|1 [src/ncApi.jsc](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/ncApi.jsc)<br>3 [src/activities/MineActivitymineunearth.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/MineActivitymineunearth.jsc)<br>11 [src/MineActivitymineunearth.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/MineActivitymineunearth.jsc)|
|`{!nc}cgi_multipkg act=use`|1 [src/ncApi.jsc](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/ncApi.jsc)<br>3 [src/activities/MineActivitymineunearth.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/MineActivitymineunearth.jsc)<br>11 [src/MineActivitymineunearth.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/MineActivitymineunearth.jsc)|
|`{!nc}exchange act=2110007 cmd=draw`|1 [src/farm/qt.jsc](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/farm/qt.jsc)<br>12 [plugin.jsc](../_shark/%E6%BD%9C%E8%89%87%E8%87%AA%E5%8A%A8%E5%8C%96%5B%E6%9F%A0%E6%AA%AC%5D%401.0.8/plugin.jsc)|
|`{!nc}exchange act=2110007 cmd=ref`|1 [src/farm/qt.jsc](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/farm/qt.jsc)<br>12 [plugin.jsc](../_shark/%E6%BD%9C%E8%89%87%E8%87%AA%E5%8A%A8%E5%8C%96%5B%E6%9F%A0%E6%AA%AC%5D%401.0.8/plugin.jsc)|
|`{!nc}exchange act=2110009 cmd=draw`|1 [src/farm/qt.jsc](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/farm/qt.jsc)<br>12 [plugin.jsc](../_shark/%E6%BD%9C%E8%89%87%E8%87%AA%E5%8A%A8%E5%8C%96%5B%E6%9F%A0%E6%AA%AC%5D%401.0.8/plugin.jsc)|
|`{!nc}exchange act=2110009 cmd=end`|1 [src/farm/qt.jsc](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/farm/qt.jsc)<br>12 [plugin.jsc](../_shark/%E6%BD%9C%E8%89%87%E8%87%AA%E5%8A%A8%E5%8C%96%5B%E6%9F%A0%E6%AA%AC%5D%401.0.8/plugin.jsc)|
|`{!nc}exchange act=2110009 cmd=go`|1 [src/farm/qt.jsc](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/farm/qt.jsc)<br>12 [plugin.jsc](../_shark/%E6%BD%9C%E8%89%87%E8%87%AA%E5%8A%A8%E5%8C%96%5B%E6%9F%A0%E6%AA%AC%5D%401.0.8/plugin.jsc)|
|`{!nc}exchange act=2110012`|1 [src/farm/qt.jsc](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/farm/qt.jsc)<br>12 [plugin.jsc](../_shark/%E6%BD%9C%E8%89%87%E8%87%AA%E5%8A%A8%E5%8C%96%5B%E6%9F%A0%E6%AA%AC%5D%401.0.8/plugin.jsc)|
|`{!nc}magicquery act=2010058`|3 [src/activities/Farm30HuoYueLiBao.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm30HuoYueLiBao.jsc)<br>8 [main.jsc](../_shark/%E5%AE%9D%E7%9F%B3%E5%90%88%E6%88%90%5B%E4%BD%9A%E5%90%8D%5D%401.1.0/main.jsc)<br>11 [src/Farm30HuoYueLiBao.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30HuoYueLiBao.jsc)<br>13 [plugin.jsc](../_shark/%E7%81%B5%E5%AE%9D%E8%87%AA%E5%8A%A8%E5%A4%84%E7%90%86%5B%E7%8E%8B%E5%8F%94%5D%401.6.1/plugin.jsc)|
|`{!nc}query act=2110001`|1 [src/farm/qt.jsc](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/farm/qt.jsc)<br>12 [plugin.jsc](../_shark/%E6%BD%9C%E8%89%87%E8%87%AA%E5%8A%A8%E5%8C%96%5B%E6%9F%A0%E6%AA%AC%5D%401.0.8/plugin.jsc)|
|`{!nc}query act=2110010`|1 [src/farm/qt.jsc](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/farm/qt.jsc)<br>12 [plugin.jsc](../_shark/%E6%BD%9C%E8%89%87%E8%87%AA%E5%8A%A8%E5%8C%96%5B%E6%9F%A0%E6%AA%AC%5D%401.0.8/plugin.jsc)|
|`{!nc}query act=2280001`|1 [src/ncApi.jsc](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/ncApi.jsc)<br>2 [src/ncApi.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/ncApi.jsc)|
|`{!ncf}cgi_farm_buy_tools`|1 [src/farm/exchange.jsc](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/farm/exchange.jsc)<br>5 [src/logic.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/src/logic.jsc)|
|`{!ncf}cgi_farm_buyseed act=buySeed`|5 [src/logic.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/src/logic.jsc)<br>6 [src/logic.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%9C%9F%E5%9C%B0%E7%A7%8D%E6%A4%8D%5B%E6%88%92%5D%401.6.3/src/logic.jsc)|
|`{!ncf}cgi_farm_getuserseed act=getUserSeed mod=repertory`|1 [src/farm/fish.jsc](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/farm/fish.jsc)、[src/ncApi.jsc](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/ncApi.jsc)<br>2 [src/ncApi.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/ncApi.jsc)<br>5 [src/logic.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/src/logic.jsc)<br>6 [src/logic.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%9C%9F%E5%9C%B0%E7%A7%8D%E6%A4%8D%5B%E6%88%92%5D%401.6.3/src/logic.jsc)|
|`{!ncf}cgi_farm_set_lock`|4 [main.jsc](../_shark/%E5%86%9C%E5%9C%BA%E4%BB%93%E5%BA%93%E4%BD%9C%E7%89%A9%E6%9E%9C%E5%AE%9E%E9%94%81%E5%AE%9A%E3%80%81%E8%A7%A3%E9%94%81%5B%E6%9C%9D%E6%9A%AE%E5%A4%95%E9%98%B3%5D%405.0/main.jsc)<br>5 [src/logic.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/src/logic.jsc)|
|`{!ncf}cgi_farm_tool_vip`|1 [src/farm/exchange.jsc](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/farm/exchange.jsc)<br>5 [src/logic.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/src/logic.jsc)|
|`{!ncf}cgi_fish_user_rep`|1 [src/farm/fish.jsc](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/farm/fish.jsc)<br>4 [main.jsc](../_shark/%E5%86%9C%E5%9C%BA%E4%BB%93%E5%BA%93%E4%BD%9C%E7%89%A9%E6%9E%9C%E5%AE%9E%E9%94%81%E5%AE%9A%E3%80%81%E8%A7%A3%E9%94%81%5B%E6%9C%9D%E6%9A%AE%E5%A4%95%E9%98%B3%5D%405.0/main.jsc)|

## 活动领奖与金鼎钥匙的双插件离线回放

两版的农场晶钻秘境和牧场花灵秘境各有入口开关，但同一版的两项都读取 `farm_jingzuanmijing_exchange` 决定是否采集。原包分别查询 2403001、3002001，领取时分别使用 2403002、3002002。四组本地调度回放交换插件先后顺序，并让先执行的一版开启或关闭采集。在两个奖池各有一份奖励的模拟账号上，两版各查询两个奖池，最终每池领取一次。先执行的一版仅查询时，后一版仍可领取两份。[双包回放](../web/backend/test/shark-activity-overlap.test.mjs)

番茄和戒分别先运行一次，两版均开启十四日签到和金鼎。模拟账号只有一把钥匙。正常情况下签到奖励到账一次，钥匙消耗一次。若第一次使用钥匙被拒，第二个插件查询到签到已完成、钥匙仍在，便独立消耗该钥匙。首个插件按自身间隔重试（番茄一小时、戒五分钟），仅重查金鼎，不再尝试消耗钥匙。四组回放通过本地插件及调度入口执行，模拟服务端即时更新状态。[回放用例](../web/backend/test/shark-activity-overlap.test.mjs)

另有四组并发回放让两版在首笔写入前都读到同一份可领状态，交换两包的先后顺序，并分别运行原包函数与本地分派入口。十四日签到会提交两次，第二次收到已领码 4 后正常结束；金鼎也会提交两次，第二次收到模拟库存不足码 -3 后结束本轮并报告失败。模拟账本最终只发一份签到奖励、只耗一把钥匙。用例核对每笔请求的来源、路径、表单和两版返回状态。[旧读并发回放](../web/backend/test/shark-activity-overlap.test.mjs)

03 与 11 号另用同账号、同一时刻的两份模拟账本，对跑六个共有活动。两种启动顺序下，矿山消费礼、月度返利、农场春节礼包和牧场敲罐子都会根据回读的领取标记跳过已领档位。牧场风云录和全额返利签到仍会提交，模拟服务端分别返回已领码 -10 和 -112。最终八份独立奖励各到账一次。验收分别核对了请求次数和实际到账次数。[两版原函数与本地分派回放](../web/backend/test/shark-cross-edition-claims.test.mjs)

## 家族与两版活动的三插件离线回放

精灵宝库和奇幻各有一次免费机会。将 3、11、15 号插件按全部六种顺序在同一模拟账号运行，每种顺序都从三个插件的分派入口进入。番茄和戒版均先处理奇幻（a22）再处理宝库（a17），家族包的先后相反。首个插件各抽一次，后两个插件分别重读两处免费标记，六种顺序都保留两份独立奖励。模拟回包在写入后立即更新。[三插件回放](../web/backend/test/shark-ranch-family.test.mjs)

在同一账号开启收获时光时，03、11、15 各读一次首页。四种双包顺序、六种三包顺序、末日 19:59 和首页迟到共 12 组，分别比对原函数与本地入口。15 在精灵商店购物后才完成任务 7，下一包能领取这份独立奖励；15 排最后时奖励保持待领。一次 03 首页回包迟到的回放中，两笔已领奖励和一笔满额兑换遭拒，但商品 8 尚有余额和配额，第二份兑换仍成交，实际多扣 25,000 金钻。[逐场库存与余额](shark-plugins/15.md#031115-同账号收获时光回放) · [三包回放](../web/backend/test/shark-ranch-family.test.mjs)

## 手农周礼包和御灵领主日礼

**保留各自的子项默认值。** 番茄的活动版块总开关默认关闭。显式开启该版块、保持 03、11、15 的领奖子项为原包默认值时，只有 03 发送这两项活动的请求。在两种礼包均可领、领主等级为 2 的样本中，先查周礼包、领一份，再查领主、领日礼和等级礼包，共五笔。11 两项默认关闭，15 的临时操作和领主日礼均未勾选。回放读取两版原清单并执行原函数，另从本地插件总入口和活动调度器核对请求顺序、通道及字段；其余活动的回调在此场景中使用替身。[默认值与三包回放](../web/backend/test/shark-ranch-family.test.mjs)

同一模拟账号启用 03、11 的两项活动及 15 的临时操作和领主日礼，设领主等级为 2，日礼和等级礼包均可领。六种包顺序分别使用最新和陈旧的周礼包主页，共 12 组。每组分别从空账本运行三份原包和本地入口，比对请求通道、参数、普通业务拒绝、两版活动返回状态以及每份奖励的归属。[三包离线回放](../web/backend/test/shark-ranch-family.test.mjs)

|回放条件|请求及到账|
|---|---|
|周礼包主页反映最新状态|15 先运行时只提交一次。03 或 11 先运行时首包领取、15 仍直接提交，共两次。每组只到账一份。|
|周礼包主页始终显示可领|三包各提交一次，第一份到账，后两次收到模拟已领拒绝。15 的摇钱树和罐头工坊仍各自执行。|
|御灵领主日礼|三包各提交一次日礼，只有首包到账。03 或 11 先领时该包随后取得一份等级礼包。15 先领时两版活动先后收到日礼已领的 -111，均按原函数提前返回，等级礼包保留。|

## 潜艇派遣的双插件离线回放

番茄使用原包 passQt 函数，柠檬使用本地 runSharkSubmarine。两种先后顺序各回放同船和不同船。初始两艘船空闲、共有 80 升燃油，派遣一次消耗 40 升。第二个入口重新读到剩余 40 升和第一艘已派出船的到达时间。同船只写入一次，指定不同船时各写入一次。模拟回包即时生效。另用两个本地执行器和账号深海队列同时发起派遣，轮换入队顺序，并扣住首次写入的回包。首个回包到达前只有一次主页读取，随后第二个插件读取剩余油量。同一艘船只派一次，指定不同船时各派一次，共消耗 80 升。模拟服务端在回包时更新库存，另用旧读模拟两种执行顺序。同船仍显示空闲且旧油量足够时，后一个插件再次请求派遣；不同船初始仅 40 升时，后一个插件按旧库存也会尝试。模拟写端拒绝无效派遣，两侧请求轨迹一致。14 组回放区分了尝试、拒绝和实际耗油。[旧库存回放](../web/backend/test/shark-submarine-stale-stock.test.mjs) · [同船并发](../web/backend/test/shark-submarine-parity.test.mjs) · [原函数与不同船并发回放](../web/backend/test/shark-submarine-overlap.test.mjs)

另测 1 号艇恰好到期、2 号艇空闲的同一账号。番茄先入队时先返航、领奖并派出 1 号艇，再派 2 号艇。柠檬先入队时先返航并派出 2 号艇，番茄随后领 1 号艇的奖励并派出该艇。对两份原函数和两个本地工作器入口的回放均得到一次结算、两次派遣、消耗 80 升燃油。第二个插件入队时扣住首个写入回包，验证它会等前者结束再读库存。[返航与空闲艇交叉回放](../web/backend/test/shark-submarine-return-overlap.test.mjs)

## 普通土地播种

05 和 06 的普通地播种采用 22 组双包回放。两个执行顺序分别覆盖同地、异地和背包只剩最后一粒的情况。同地已种且第二包读到新状态时会跳过；旧地块仍显示空地、旧背包仍有种时会再发请求。模拟写端根据实际地块拒绝重复播种。同样，异地且共有两粒时两块都能种，只有一粒时第二块是否发包取决于读到的库存。原包与本地入口的请求次数、地号及成功扣种数一致。[普通地播种回放](../web/backend/test/shark-farm-helper-05-06-overlap.test.mjs)

## 时光土地手动铲除与秒熟

02 和 06 的原包回调与本地入口都从同一份模拟时光地块读取编号。分别按两种顺序执行时，两边用户都点地块 8，会各提交一次铲除，只有第一次改变作物状态；分别点 8 和 25，两次提交都改变对应地块。全场操作时，02 提交一次 `8,25` 并回读，06 依次提交 8 和 25。即使先执行的插件已清空两块地，后一个插件收到的独立手动指令仍执行。六组用例比对了游戏查询与写入顺序、地号和最终作物状态，原包的面板同步回调使用模拟读取。[双包回放](../web/backend/test/shark-time-land-overlap.test.mjs)

两包回调以数字 8 匹配首页的文本编号 `"008"`，写入沿用返回值。全场时 02 的批量参数为 `"008,025"`，06 依次提交 `"008"`、`"025"`。02 批量回读后逐块补铲时取新回包中的编号。已修正本地的提前数字转换并补写原包对照，待统一执行。[双包回放](../web/backend/test/shark-time-land-overlap.test.mjs)

工作器新增四组同时发起秒熟的回放，覆盖两种提交顺序，以及后发动作选同一地块或不同地块。首笔施肥回执暂挂时，后发入口等候。第一笔确认后，后发入口读到 8 号地已成熟时跳过，选择仍在生长的 25 号地则回读库存为零。账本预期只提交一笔施肥，初始的一份肥料只扣一次，最终地块阶段分别为 6、5。待统一运行。[工作器回放](../web/backend/test/shark-time-land-overlap.test.mjs)

两个原包的手动秒熟均直接比较阶段的原始类型。阶段为数字 6 或 7 时跳过，文本 `"6"`、`"7"` 会先查背包，再按作物时间决定是否施肥。02 已改用原始值。新增的阶段对照在作物已经超过最后一个生长阶段时，预期四组都不施肥，只有文本阶段查背包。[阶段对照](../web/backend/test/shark-time-land-overlap.test.mjs)

## 果实锁的双插件离线回放

**收到不明回执时的两个入口（静态核对）。** 04 原包装载后调用一次 `fruitLock`，失败与否不改变宿主的独立重载候选。本地已把自动重载登记提前到取得仓库队列时。新增账本让 04 的锁写入已生效但回包丢失，随后 05 读取同一果实的新锁态并跳过重复锁定。04 可以手动复查，手动读取不改变自动重载时间。回放同时核对三份果实均保留、只有一次锁写入以及两包各自的结果，待统一运行。[跨包回放](../web/backend/test/shark-storage-lock-overlap.test.mjs)

仓库和农场助手的果实锁存在方向差异。对初始未锁的同一份订单果实，04 号仓库和 05 号助手均要求锁定时，后执行的入口读到已锁状态，两种顺序都只写一次。若仓库要求解锁，助手先执行会产生先锁后解两次有效写入；仓库先执行会跳过本已解锁的果实，随后由助手锁定。四组模拟回放各跑两遍，分别使用 05 原包的果实锁分支和 05 本地插件入口。后者从普通农场工作轮读取普通仓、点券仓，均与 04 的本地执行器共用即时更新的库存。两份轨迹的写入来源、顺序和最终锁值逐项相符。后续 12 组旧库存回放覆盖了同向锁定重复提交、反向解锁因旧读跳过，以及售前解锁。旧快照显示未锁而实际已锁时，05 会尝试出售，模拟写端拒售，三个果实均保留。[延迟回读回放](../web/backend/test/shark-storage-lock-overlap.test.mjs) · [果实锁交叉回放](../web/backend/test/shark-fruit-lock-overlap.test.mjs)

## 小仙供奉、俸禄、邀请与删除

01→05 和 05→01 共用一份模拟账号的好友列表、当日供奉记录、功德簿余额及待处理邀请。两包同选一位有效守护好友时，各发一次供奉，模拟端成功一次、重复返回 -11；两包选不同有效好友时，两笔均成功。功德簿初始 60 金币，两次收取的回包依次为 60、0。两包各自的动作顺序保留，01 先收钱，05 在此配置下先供奉后收钱。

推荐名单及时移除已申请的人时，同一目标只收到一次邀请；名单一直返回同一人时，首轮 01 发一次、05 发十次，01 到下一执行间隔仍会申请，账本仍只有一份待处理申请。供奉单向好友返回 -10002 时，只有开启删除的 05 会按对方 QQ 删除；05 先删会改变 01 随后读取的好友列表。原函数与本地入口的读写轨迹、回包及最终账号状态在 9 项离线回放中一致。05 原包日志按已发送的邀请数汇总，本地动作数按成功回包累计，两种数字不能作为新增好友数。[场景与计数](shark-plugins/05.md#01-与-05-小仙共用账号回放) · [独立回放](../web/backend/test/shark-immortal-overlap.test.mjs)

## 01 和 05 的土地评级奖励

同一账号、每轮只有一份奖励。分别让 01 和 05 先执行，各跑五种回包。01 使用原包 `passExchange` 与本地兑换模块，05 使用原 `mainLoop` 的评级分支、查询及领取函数与本地普通农地工作轮。十组回放逐笔比对读取到的领取日期、哪个插件提交、成功或拒绝以及实际到账次数。

|模拟状态|两包合计提交|到账|影响第二个入口的条件|
|---|---:|---:|---|
|首次成功后即时读到今日日期|1|1|第二包读到已领后跳过。|
|首页持续返回昨天|2|1|第二包也提交，模拟服务拒绝重复领取。|
|首次明确拒绝|2|1|下一包读到昨天的日期，独立领取成功。|
|开始时今天已领|0|0|两包都跳过。|
|首页给出明天的时间戳|1|0|01 判断日期是否为今天，会提交；05 只在未领或日期早于今天时提交。模拟服务拒绝该次请求。|

这些到账数来自离线账本。未来日期场景保留了两个插件的日期判断差异。[双包评级回放](../web/backend/test/shark-farm-helper-05.test.mjs)

## 如何统计复刻进度

同一玩家动作在功能清单中计一次，另记每个原包入口的配置和回放结果。一个来源比对通过，其他来源仍单独验收。需要验证重复发放或资源消耗时，用同一账号的模拟状态连续运行两个入口，比较第二次是否仍应写入，以及失败、跨日和任务切换后是否应重试。

## 01 和 05 的金币换点券与 VIP 普通化肥

**金币换点券。** 两包使用同一模拟账号，分别让 01 和 05 先运行，第二轮在同日 3601 秒后执行。十组回放覆盖余额即时更新、首页返回旧余额、首轮两包均被临时拒绝、首轮均返回「今日已兑换」和金币不足。测试档位的成本为 20000 金币，成功发放 3 点券。

|条件|01 农·功能|05 农场助手|
|---|---|---|
|当前金币少于档位成本|仍提交所选档位，由模拟写端拒绝|读到金币不足就跳过|
|首轮返回「请稍后」|第二轮仍提交|第二轮按当时可见余额决定是否提交|
|首轮返回「今日已兑换」|第二轮仍提交，由业务端再次拒绝|失败文字命中「已、兑、过」中的任一字时登记当日完成|
|旧余额仍显示可兑换|按档位提交，由服务端判重|检查本包日戳及所见余额|

01 通过 shark.cache 传数值到期，宿主忽略写入。05 将 farm_cache 用字符串 now 加秒偏移保存。两份原包缓存实例相互独立；原包侧和本地侧分别从同一初态建立账号账本。旧余额场景首轮两包都可提交，第二轮仅 01 再交。两轮共三笔请求，业务端只扣一次 20000 金币并发放 3 点券。十组场景逐笔核对档位、来源、回包及最终余额。[宿主证据与迁移](shark-plugins/01.md#627-缓存复核)

**VIP 普通化肥。** 两包读取同一背包，以 99999 为目标。十二组回放覆盖库存已满、差 1000、差 1999、旧库存及首次写入拒绝。差 1000 时，01 先执行会一次提交 1000；05 先执行会分两次提交 999 和 1。差 1999 且第一批被拒时，01 结束本包本轮兑换，05 的原循环仍尝试余数 1。回放逐笔核对数量以及 01 的 `moneytype`、05 的 `buytype` 字段。旧库存下第二包可能再次提交，模拟端按实际库存决定是否接受。上述结果覆盖已具备 VIP 资格的账号。[两包原函数与本地回放](../web/backend/test/shark-farm-helper-05.test.mjs)

### 03 和 11 的活动缓存与次轮请求

用同一份 6.2.7 宿主样本的 `getFormatDate`、`setCache`、`getCache`，分别承接番茄版和戒版的原包活动函数。每一侧的两个版本共用模拟账号奖励账本，各自保留插件缓存。对跑逐轮比较请求、回包、返回状态和到账日期。下表的「下轮」指对应入口再次被调度，实际场次仍由各版调度器决定。[离线回放](../web/backend/test/shark-activity-cache-expiry.test.mjs)

|入口及条件|原包与 6.2.7 宿主的组合行为|本地复验|
|---|---|---|
|农场新春红包、牧场集福送好礼，成功或明确已领|每包独立查询和尝试，同日重复请求由业务端判重。写入明日缓存后，同日再运行只查，次日零点两包重新尝试|双包逐笔一致，模拟账号每天只到账一份|
|农场红包，回包为 -3 且文字为「已领取」|后写的五小时缓存覆盖先写的明日缓存。跨零点时仍跳过，满五小时重新尝试。-3 没有该文字时结束本轮，下轮再试|核对零点、五小时截止前一秒和到点|
|牧场红包，回包为 -3|活动传入绝对毫秒数，宿主只接受字符串到期类型，忽略本次写入。下轮仍尝试领取|修复本地误等五小时|
|浮生若梦，周四 07:59:59 成功邀请|向后寻找下一个周四，再加八小时。当天 08:00 仍跳过，下周四 08:00 恢复邀请|修复本地提前一周放行|
|番茄矿山工具转换器名称|宿主将 forever 换算为北京时间十个日历年后的同一时刻|面板读缓存按账号时钟判断，在到期秒返回空|

固定样本 SHA-256 为 `3da34062e7509f5d3889ee3c6c6f81f9c08fa5ee5943a4fb5f01b916f57ce632`。缓存方法位于文件偏移 40694365、40699376、40700967。另取原宿主 `onInit` 和 `onTick` 离线执行，首次修改后第 10 秒仍未输出快照，第 11 秒的心跳输出累计改动，把该快照交给新实例后，有效项可以读回。实际桌面进程是否在重载前完成落盘、如何处置在途回包，仍缺少现场轨迹。

#### 本地工作器重建后的活动缓存

本地按账号、QQ、UID 和原包目录分别保存活动脚本缓存。首次修改后，账号时钟严格超过十秒的第一个登录心跳把该包当前快照写入 SQLite。期间追加修改沿用首次写入的截止时间。新工作器首次访问该包时读取快照，面板也能直接读取已保存的矿山转换器名称。[缓存实现](../web/backend/src/shark/activityCache.ts)

|模拟时刻|正式执行器和临时数据库的回放结果|
|---|---|
|第 0 秒番茄领红包，第 4 秒写转换器名称，戒版也尝试领取|两个包都发出正常领取请求，模拟账本只入账一份。|
|第 10 秒心跳后新建工作器|尚未保存。新工作器仍尝试领取，收到已领回包。|
|第 11 秒心跳后新建工作器|番茄只查红包，面板直接显示转换器名称。戒版距离自己的首写只有 7 秒，仍尝试领取。|
|第 15 秒心跳，关闭并重新打开 SQLite|两个版本均读回自己的缓存，同日只查。换账号或 UID 后独立领取；到次日零点，两包重新尝试，账本只多一份。|
|周一晚周口令成功或返回已领|番茄和戒版分别保存“今日已查”和“上次口令”。本包成功后的旧口令在周二零点到期，返回“已经领取”时在周二 13:00 到期。若周二上午已检查同一旧口令并登记今日标记，则当天下午跳过。|

验证采用临时 SQLite、真实工作器心跳回调及模拟活动服务。周口令的公告和兑换回包均由本地测试提供。牧场敲罐子收到 -102 会记当天已试并返回失败，牧场全额返利签到收到 -112 会记当天已签并返回成功。两项都已接入分包快照。临时数据库拒绝写入时保留待保存状态，下次心跳可重新提交。已过活动窗口但仍在同一天时，敲罐先读日标记，签到先查是否开场；这两个入口的返回状态分别为已处理和未开放。[数据库重开与周口令回放](../web/backend/test/shark-activity-cache-restart.test.mjs)

逐份检索两版共用活动脚本宿主以外的 JSC，每版各有 16 个入口直接读写缓存，两边的模块名单相同。周口令、敲罐子、全额返利签到已按本节的持久化条件回放。农场 VIP 积分礼已核对已有标记。其余 12 项都已接入分包日标记。下表记录已验证的缓存作用范围，普通业务回放见逐包表。

|入口|原包保存或读取的内容|跨实例回放结果|
|---|---|---|
|返利购、新年矿工、农场通行证、守卫进阶、牧场九宫格|当日签到、季节奖励或已处理标记|同日重建恢复本包已处理标记。守卫进阶和新年矿工仍查主页，新年矿工跳过已标记的季节礼包。换 UID 及次日到点后可独立执行。|
|农场补偿礼包 2、农牧场月签到、农牧场黄钻礼包、七日签到、牧场 VIP 日礼|礼包或签到日标记；七日签到的键含档位，VIP 日礼只缓存特权部分|两版日标记均分包、分 UID。牧场 VIP 日礼仍可查主页和领普通日礼。七日签到先查档位，牧场黄钻先查资格。月签到的并发行为见下文。|
|农场 VIP 积分礼|本活动读取 farm_vip_gift_today，函数中未见写入|两个原包中，仅此 JSC 出现该键字面量。本地已补读已有标记。分别给两版原函数和本地入口注入有效、到期或空标记，并比较 VIP 到期和活动闭场的优先顺序；开放且无有效标记时，连续两轮均查主页。|

**月签到同时启动。** 两版分别执行同一份过时的未签到主页，模拟账本接受第一笔日签，给第二笔返回 -102。每个模拟业务日两包各提交一次，共新增一天签到。农场版只有收到 -102 的实例登记日标记；首笔成功的实例同日重建后仍会查主页。牧场版两个实例都在处理完本轮后登记。另把两轮启动时间放在零点前一秒，日签回包落在零点后，验证写入时按新业务日计算有效期。原包与本地逐笔对照请求，第二天两包均重新提交。[月签到双包回放](../web/backend/test/shark-monthly-signin.test.mjs)

**其余十项。** 每项用两个原包标识从正式活动执行入口写缓存，在临时 SQLite 保存后更换 CGI 实例，对照首轮、已缓存、另一包、另一 UID 和零点到期的请求序列，同时断言键值类型。牧场黄钻等存在注册差异的入口按直接分派验收，自动注册仍按各原包清单执行。[十项日标记回放](../web/backend/test/shark-activity-cache-restart.test.mjs)
