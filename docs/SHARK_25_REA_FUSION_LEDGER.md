# 25 个鲨鱼插件全量 REA 逆向与原生板块融合总台账

> 原则：
> 1. 全部 25 个 `.spz` 插件均通过 REA (`inspect_artifact`) + QuickJS-ng (`BC_VERSION 0x13`, `^ 0x7B`) 字节级源码还原（439/439 字节精确，6,550 个函数源码完整提取）+ `shark.json5` / `rule.vue` / `panel.vue` 完整对照。
> 2. **严格忠实原插件逻辑，不编造额外逻辑、不偷工减料**；仅安全剥离非官方第三方外连域名（如授权/遥测域名），所有网络请求严格走官方 `*.qq.com` HTTPS CGI。
> 3. **彻底去插件化**：全部功能直接融入 `web/` 对应原生板块与原生设置页签，不保留插件壳。
> 4. **完成一项、标记一项 `[x]`、验证编译通过、单独 `git commit` 一次**。

## 25 个插件的融合复核状态

| # | 状态 | 原插件 | 归属原生板块 | 后端原生模块 | Commit |
|---:|:---:|---|---|---|---|
| 01 | `[x]` | 神兽材料供奉[佚名]@1.3.0 | 2.0系统 · 农场 2.0 → 家族 | `modules/familyBeast.ts` | `bdae650` |
| 02 | `[x]` | 矿工装备组套[佚名]@1.0.0 | 2.0系统 · 农场 2.0 → 矿山 | `modules/minerEquipSuit.ts` | `13c8d27` |
| 03 | `[x]` | 家族科技升级[佚名]@1.0.0 | 2.0系统 · 农场 2.0 → 家族 | `modules/familyTech.ts` | `ed6f44e` |
| 04 | `[x]` | 守卫装备管理[佚名]@1.0.0 | 2.0系统 · 农场 2.0 → 魔法池 | `modules/guardEquip.ts` | `e915426` |
| 05 | `[x]` | 言灵升星升级[佚名]@1.0.1 | 2.0系统 · 农场 2.0 → 魔法池 | `modules/yanling.ts` | `f9bd242` |
| 06 | `[x]` | 宝石合成[佚名]@1.1.0 | 2.0系统 · 农场 2.0 → 魔法池 | `modules/gemSynth.ts` | `ea54bc5` |
| 07 | `[x]` | 牧野争霸[柠檬]@1.0.1 | 2.0系统 · 农场 2.0 → 魔法池 | `modules/pastureBattle.ts` | `85c7b4e` |
| 08 | `[x]` | 魔法池种植[柠檬]@1.0.3 | 2.0系统 · 农场 2.0 → 魔法池 | `modules/magicPoolPlant.ts` | `793cd9c` |
| 09 | `[x]` | 潜艇自动化[柠檬]@1.0.8 | 2.0系统 · 农场 2.0 → 深海探险 | `modules/submarineAuto.ts` | `bdc4be0` |
| 10 | `[x]` | 农场仓库作物果实锁定、解锁[朝暮夕阳]@5.0 | 农场仓库 | `modules/storageLock.ts` | `59a505c` |
| 11 | `[x]` | 灵宝自动处理[王叔]@1.6.1 | 2.0系统 · 农场 2.0 → 灵宝 | `modules/lingbao.ts` | `5c73052` |
| 12 | `[x]` | 梦幻竞技场[戒]@1.3.2 | 2.0系统 · 农场 2.0 → 魔法池 | `modules/dreamArena.ts` | `62a6ef0` |
| 13 | `[x]` | 老农梦境[婷婷]@9.8.0 | 2.0系统 · 牧场 2.0 → 老农梦境 | `modules/dreamland.ts` | `4dae7f9` |
| 14 | `[x]` | 牧场家族任务与商店[朝暮夕阳]@6.5 | 2.0系统 · 牧场 2.0 → 牧场家族 | `modules/ranchFamily.ts` | `f919628` |
| 15 | `[x]` | 精灵功能合集[我不会玩的]@0.0.28 | 2.0系统 · 牧场 2.0 → 精灵花园 | `modules/spriteSuite.ts` | `7e0f4e6` |
| 16 | `[x]` | 牧•功能[番茄]@0.0.1 | 牧场 1.0 & 2.0（养殖/大厅/大树/表演场/偷产物） | `modules/ranchEnhanced.ts` | `e3b77f5` |
| 17 | `[x]` | 农场土地种植[戒]@1.6.3 | 农场 1.0（菜地/播种/施肥/收获/秒熟） | `modules/farmLandPlant.ts` | `fe847a3` |
| 18 | `[~]` | 农•时光[番茄]@0.0.1 | 农场 1.0（时光/庭院/节气控分/偷种） | `modules/timeFarmSuite.ts`、`modules/timeYard.ts` | `d07bd17` |
| 19 | `[x]` | 农场助手[毛巴马]@0.7.5 | 农场 1.0（日常/VIP花园/小仙/好友/收获前施肥） | `modules/farmHelperSuite.ts` | `881719a` |
| 20 | `[~]` | 农•功能[番茄]@0.0.1 | 农场 1.0 & 2.0（运输机/精华/蜂巢/小摊/加工坊/许愿树/鱼塘/兑换） | `modules/farmFuncSuite.ts`、`shark/transport.ts`、`shark/seedEssence.ts`、`shark/hive.ts`、`shark/fish.ts` | `7b5fe96` |
| 21 | `[x]` | 矿山[养鲨鱼的高哥]@0.27.1 | 2.0系统 · 农场 2.0 → 矿山 | `modules/mineSuite.ts` | `9e62700` |
| 22 | `[x]` | 魔法池L[王叔]@1.7.6 | 2.0系统 · 农场 2.0 → 魔法池 | `modules/magicPoolL.ts` | `d0b5a03` |
| 23 | `[x]` | 魔法池[婷婷]@2.2.0 | 2.0系统 · 农场 2.0 → 魔法池 | `modules/magicPoolFull.ts` | `13e4d43` |
| 24 | `[x]` | 农•活动[番茄]@0.0.1 | 2.0系统 · 农场 2.0 → 限时活动 | `modules/activitiesSuite.ts` | `4652f20` |
| 25 | `[x]` | 活动[戒]@2.7.1 | 2.0系统 · 农场 2.0 → 限时活动 | `modules/activitiesExt.ts` | `c57363a` |

---

## 逐项逆向与融合明细

### 01/25 `[x]` 神兽材料供奉[佚名]@1.3.0（SHA256 `cf868481...`）
- **归属板块**：2.0系统 · 农场 2.0 → 家族（[familyBeast.ts](file:///c:/workspace/qqhelper/web/backend/src/workers/modules/familyBeast.ts)）
- **精确协议**：
  - `{!nc}query` `{ act: '2010047' }`：`VT_BASE = { 1(朱雀): 2292, 2(青龙): 2288, 3(白虎): 2296, 4(玄武): 2300 }`，部位 1..4 = `魂/牙/羽/血`
  - `{!nc}cgi_farm_family` `{ act: 'spritedonate', sprite, body, version: '1' }`：`code===1` 成功并累计 `pkg` 中 `经验/仙币/真灵`
- **完整规则落地**：`donateLimit`（-1 无限自动限 100 / 0 停 / 1-999）、`keepTotal`（全部神兽取十位总保留预算）、`startThreshold`（启动门槛默认 100）、`zhenlingStop`（获真灵即停）、四神兽逐部位次数与单材料保留（`魂-牙-羽-血`）、3 秒供奉间隔 / 5 秒失败重试最多 3 次、`roundGap` 小时间隔节流。

### 02/25 `[x]` 矿工装备组套[佚名]@1.0.0（SHA256 `f7f34523...`）
- **归属板块**：2.0系统 · 农场 2.0 → 矿山（[minerEquipSuit.ts](file:///c:/workspace/qqhelper/web/backend/src/workers/modules/minerEquipSuit.ts)）
- **精确协议**：`{!nc}cgi_ios_mine` `{ act: 'index', version: '1' }`，读取 `res.code === 1` 下的 `equipList` 与 `miner`。
- **完整规则落地**：8 部位（矿工帽/服/包/靴/搞/披风/水壶/手套）按 `jiejinglv > star > lv > quality` 降序组套、`setCount`（0 不限 / 1-999 固定套数）、`excludeQualities`（品质 2..6 排除）、`ignoreIdx`（指定实例号忽略）、每套 8 位 idx 编号串输出（空位 -1）。

### 03/25 `[x]` 家族科技升级[佚名]@1.0.0（SHA256 `d58ad99c...`）
- **归属板块**：2.0系统 · 农场 2.0 → 家族（[familyTech.ts](file:///c:/workspace/qqhelper/web/backend/src/workers/modules/familyTech.ts)）
- **精确协议**：
  - `{!nc}cgi_farm_family` `{ act: 'index' }` 读取 `techpoint` 与 22 项科技 `l_<code>` / `c_<code>` / `d_<code>`
  - `{!nc}cgi_farm_xiaotan_index` 本地校验点券 `res.coupon >= needVp`
  - `{!nc}cgi_farm_family` `{ act: 'techup', id }` 执行升级
- **完整规则落地**：22 项完整 `TECH_MAP`（远征 7 项 + 家族 8 项 + 诛仙 7 项，含精确 `code` 52700..52714 / 53790..53796 与 `max`）、支持 `科技名=目标等级` 模糊匹配与顺序升级、`reservePoint` 默认 30000 科技点保留校验、`MAX_ROUND=60`、2 秒间隔。

### 04/25 `[x]` 守卫装备管理[佚名]@1.0.0（SHA256 `cce8cec5...`）
- **归属板块**：2.0系统 · 农场 2.0 → 魔法池（[guardEquip.ts](file:///c:/workspace/qqhelper/web/backend/src/workers/modules/guardEquip.ts)）
- **精确协议**：
  - `{!nc}magicquery` `{ act: '2010058', from: 1, appid: 353, version: '1' }`（守卫）与 `{ act: '2010039', version: '1' }`（装备），`-9982` 限频自动 `attempt*5s` 退避重试
  - `{!nc}magicexchange` `{ act: '2010040', heroindex, op: 1(卸下)|2(穿戴), equipindex, type, version: '1' }`
- **完整规则落地**：按 `heroIndex` 分组统计已穿戴与空闲装备、单件卸下与二次同步校验、单件穿戴与品质排除（普通/精良/史诗）、批量一键卸下（含 `sameCount>=2` 防死循环保护与 2 秒间隔）。

### 05/25 `[x]` 言灵升星升级[佚名]@1.0.1（SHA256 `cc6db775...`）
- **归属板块**：2.0系统 · 农场 2.0 → 魔法池（[yanling.ts](file:///c:/workspace/qqhelper/web/backend/src/workers/modules/yanling.ts)）
- **精确协议**：
  - `{!nc}magicquery?act=2010118` 读取 `yanlingList`、`rep`、`yanlingPieceList` 与 `vt*`（资质丹 `PILL_ID=11001`，碎片 `11100+id`）
  - `{!nc}magicexchange?act=2010121` `{ index, num:'1', appid:'353' }`（资质培养）
  - `{!nc}magicexchange?act=2010122` `{ index, appid:'353' }`（言灵升星）
- **完整规则落地**：精确 `LEVEL_COST[1..49]`（50→525）与 `STAR_COST[0..15]`（20→200，7→8 与 11→12 突破节点）、`MAX_STAR=16` / `MAX_LEVEL=50`、指定规则双线分离（升星线各言灵独立，资质线严格串行并阻塞后续与全局资质）、忽略言灵 ID 列表与重试机制。

### 06/25 `[x]` 宝石合成[佚名]@1.1.0（SHA256 `654ba5b9...`）
- **归属板块**：2.0系统 · 农场 2.0 → 魔法池（[gemSynth.ts](file:///c:/workspace/qqhelper/web/backend/src/workers/modules/gemSynth.ts)）
- **精确协议**：
  - `{!nc}magicquery?act=2010058` 读取 `vt<gemId>`（失败降级 `magicexchange?act=2010072` `op=1, id=2807`）
  - `{!nc}magicexchange?act=2010072` `{ op: 1(单次)|2(一键), id }`，`ecode===-10000` 自动重试 3 次
  - `{!nc}magicexchange?act=2010074` `{ eid, place: slot+1, gemid }`（逐孔镶嵌/卸载）与 `act=2010076`（一键镶嵌）
- **完整规则落地**：精确四色 1~9 级宝石 ID 表（红玛瑙 `2786..2792/2821/2822`、绿翡翠 `2793..2799/2825/2826`、蓝水晶 `2800..2806/2823/2824`、虎眼石 `2807..2813/2827/2828`）、四部位专属对应（1武器红/2护甲蓝/3戒指绿/4饰品虎眼）、装备优先级排序（史诗>精良>普通、狂战>战士>刺客>游侠、星级、等级）、逐孔填空镶嵌与降级镶低级开关、按阈值卸载与忽视关键词、轮询间隔节流。

### 07/25 `[x]` 牧野争霸[柠檬]@1.0.1（SHA256 `195fe837...`）
- **归属板块**：2.0系统 · 农场 2.0 → 魔法池（[pastureBattle.ts](file:///c:/workspace/qqhelper/web/backend/src/workers/modules/pastureBattle.ts)）
- **精确协议**：
  - `{!nc}magicquery` `{ act: 2010058, from: 1 }`（魔法池守卫与 `zzshow`）与 `{!nc}query` `{ act: 2300001, from: 1 }`（`day/step/vt14001/userInfo`）
  - `{!nc}exchange` `{ act: 2300002, op: 'up'|'down', teamid, pos, heroindex, showtype: 8, from: 1 }`（上下阵）与 `{ act: 2300003 }`（12点后报名）
  - `{!nc}query` `{ act: 2300004 / 2300006 / 2300009 / 2300011 / 2301001 }`（积分/家族排名/成就/玉虚宝阁/分享助威）
  - `{!nc}exchange` `{ act: 2300007 / 2300022 / 2300005 / 2300010 / 2300012 / 2301002 / 2301003 }`（结算排名/战斗与积分结算奖/领成就/玉虚宝阁兑换/分享助威礼）
  - `{!nc}magicquery` `{ act: 2010118 }` & `{!nc}magicexchange` `{ act: 2010120, content: yanlingId|0, showid: 81|82|83 }`（三队言灵上下阵）
- **完整规则落地**：3 队×13 人战力公式 `(attack+defend)*4+physical`、4 种组队模式（无/自动按战力含言灵/全下阵含言灵/手动三队与言灵 ID）、两阶段上下阵同步、12 点后自动报名、8 点后领战斗/个人/家族/结算奖励、5 类成就阈值自动领取、day≥8 且 8 点后玉虚宝阁三页签（紫霄天藏 13 项/玄光秘阁 11 项/青冥宝斋 22 项）精确价格与限购兑换。

### 08/25 `[x]` 魔法池种植[柠檬]@1.0.3
- **归属板块**：2.0系统 · 农场 2.0 → 魔法池（[magicPoolPlant.ts](file:///c:/workspace/qqhelper/web/backend/src/workers/modules/magicPoolPlant.ts)）
- **精确协议**：
  - `{!nc}magicquery` `{ act: '2010058' }`（土地与种子库存）、`{ act: '2010118', uinY, uIdx, farmTime, appid: 353, version: '0.1.430.0' }`（绿液 `vt2537`）、`magicquery?act=2309001`（玄元积分/领奖位）、`query?act=2250001`（周信息 `week`）
  - `{!nc}magicexchange` `{ act: '2010003' }`（收获）、`{ act: '2010002', type: 1, crop_id, landid, appid: 353 }`（播种）、`{ act: '2010012', num: 36, id }`（自动购买普通三件套×36）、`act=2010009` `{ landtype: 1|2, type: 2, landid }`（绿液秒熟）、`act=2309004`（日常 5/10/15 档）与 `act=2309002`（周积分 500/800/1200/1400/1600 档）
- **完整规则落地**：15 种作物精确 `crop_id`（含天命=14、玄元=15、高级玄元=16）与 0~5 级土地加速/玄元加分表（`HIGH_LAND_THRESHOLD=4` 对应 5 级玄土）、日分阶梯衰减公式（≤21 满额 / 22~41 60% / 42~61 20%）、玄元自动模式（周目标与余量系数）与手动 4 周×7 天排期（隔期/当期当周种子门槛/满21补高级玄元）、优先级播种、普通三件套土地分配与自动购买、禁用列表、指定作物与剩余比例绿液秒熟。

### 09/25 `[x]` 潜艇自动化[柠檬]@1.0.8
- **归属板块**：2.0系统 · 农场 2.0 → 深海探险（[submarineAuto.ts](file:///c:/workspace/qqhelper/web/backend/src/workers/modules/submarineAuto.ts)）
- **精确协议**：
  - `{!nc}query` `{ act: 2110001, uin }`（全量深海状态）与 `{ act: 2110010 }`（商店位掩码 `exShop/exShop2`）
  - `{!nc}exchange` `{ act: 2110008, cmd: 'index'|'draw'|'ref'|'unlock' }`（订单提交/刷新/解锁）、`{ act: 2110015, index }`（改装晶块重置）、`{ act: 2110005, cmd: 'down'|'up' }`（技能装卸）、`{ act: 2110012, id }`（购买商店 58 商品）、`{ act: 2110003 }` & `{ act: 2110014, type: 5 }`（零件升艇与加深度）、`{ act: 2110002 }`（解锁潜艇 1..15）、`{ act: 2110006, cmd: 'compose'|'levelup' }`（技能合升）、`{ act: 2110013 }`（解锁 2..10 海域）、`{ act: 2110007, cmd: 'ref'|'draw' }`（五油桶领油）、`{ act: 2110009, cmd: 'end'|'draw'|'go' }`（返航/结算/派遣）
- **完整规则落地**：15 艘潜艇表、10 海域深度/油耗/矿石表、58 种商店商品位掩码解码、5 技能属性公式、全自动与手动双模式、订单门槛过滤、自动重置/装卸/合升技能、零件最优分配升级与深度加点、智能五油桶轮换算法（`avgOil = floor((150+lv*10)/3.5)`）、3 种自动选海域策略（最高可派/全矿石最高/缺矿排序）。

### 10/25 `[x]` 农场仓库作物果实锁定、解锁[朝暮夕阳]@5.0
- **归属板块**：农场仓库（[storageLock.ts](file:///c:/workspace/qqhelper/web/backend/src/workers/modules/storageLock.ts)）
- **精确协议**：
  - `{!nc}cgi_farm_seedhb` `{ act: '9' }`（拉取本期节气 `seedList[].id`）、`{!nc}cgi_farm_getusercrop` `{ f: 1 }`（仓库作物）、`{!ncf}cgi_fish_user_rep` `{}`（仓库成鱼）
  - `{!ncf}cgi_farm_set_lock` `{ crop: `${fruitId}:${1|2}`, uin }`（1=锁定 / 2=解锁，`ecode===0`）与 `{!ncf}cgi_fish_rep_lock` `{ flag: 'lock'|'unlock', fId }`（`code===1`）
- **完整规则落地**：周四 14 点后自动执行校验，完整 9 大分类表（舌尖美食 31 项 / 本期节气动态 / 往期节气 `含"-"且0级1000价` / 运输机 71 项 / 小摊 6 项 / 加工坊 74 项 / 订单小屋 73 作物+20 成鱼 / 牧草 40 / 特殊以外解锁 3 种范围）+ 自定义作物/成鱼 ID 锁定。

### 11/25 `[x]` 灵宝自动处理[王叔]@1.6.1
- **归属板块**：2.0系统 · 农场 2.0 → 灵宝（[lingbao.ts](file:///c:/workspace/qqhelper/web/backend/src/workers/modules/lingbao.ts)）
- **精确协议**：
  - `{!nc}query` `{ act: 2291001 }`（常驻神铸：`dailyTool/vt2991/vt12001/total`）& `{ act: 2288001 }`（特选神铸：`l_dailyTool/vt2991/vt12001/total`）
  - `{!nc}exchange` `{ act: 2291002 / 2291003 / 2291004 }`（常驻免费/单十连/累抽奖）与 `{ act: 2288007 / 2288002 / 2288003 / 2288004 }`（特选选池 1玉扇剑·2琴氅瓶/免费/单十连/累抽奖）
  - `{!nc}magicquery` `{ act: 2010058 }`（守卫与灵宝）、`{!nc}magicexchange` `{ act: 2010092, heroindex, index }`（穿戴）与 `{ act: 2010093, index }`（卸下）
- **完整规则落地**：21 项完整 `LB_DATA` 映射（青云 1..7 蓝 / 紫电 13..19 紫 / 星耀 25..31 橙，7 部位）、战力评分公式（品质基数 4/19/48 + 攻防×4 + 速度×1）、常驻/特选灵粹归属控制、3 轮级联自动穿戴替换（指定守卫序号或 30/35/40/45/50 级以上）与 4 项禁止替换保护（非1星/非1级/非同品质/已锁定）。

### 12/25 `[x]` 梦幻竞技场[戒]@1.3.2
- **归属板块**：2.0系统 · 农场 2.0 → 魔法池（[dreamArena.ts](file:///c:/workspace/qqhelper/web/backend/src/workers/modules/dreamArena.ts)）
- **精确协议**：
  - `{!nc}cgi_dreamy_arena` `{ act: 'index' }`（`rank/month_rank/challenge/rank_list`）、`{ act: 'rank' }`（前 200 榜）、`{ act: 'history' }`（历史对战）、`{ act: 'pk', team: 1, idx, destuin, uinY, uIdx, revenge: 0|1, fetterId? }`（三局两胜挑战与复仇刷新）、`{ act: 'set', group1, group2, group3, type: 1..4, teamInfo: 7 }`（防守/出战队伍上下阵）
- **完整规则落地**：0~6 点休战校验、定点消耗剩余次数（战力上限与排除 QQ 过滤）、指定排名/指定 QQ 狙击 PK（含月榜第一已完成跳过与复仇记录刷新列表）、前 200 指定 QQ 查榜与自身排名变化监控、防守队伍上下阵与结晶/挖矿时长计算公式；已剥离第三方授权与异常脚本。

### 13/25 `[x]` 老农梦境[婷婷]@9.8.0
- **归属板块**：2.0系统 · 牧场 2.0 → 老农梦境（[dreamland.ts](file:///c:/workspace/qqhelper/web/backend/src/workers/modules/dreamland.ts)）
- **精确协议**：
  - `{!mc}cgi_pasture_kingdoms` 全子模块：`modfield/modfeed/modmultifunc (opt=6收/2升)`、`modvip (opt=1/3)`、`dreamland (opt=1/2)`、`gift`、`randevent (opt=1,id=2)`、`modtask (opt=1/2,taskid=0..8)`、`modshop (shopid=1/2,opt=2)`、`modhall/modschool (opt=1/2)`、`modcourse (opt=2,type=1/2/3)`、`modart (opt=1/2/3/4)`、`modcamp (opt=2/5/6/9)`、`weekboss (opt=1/2/3/4)`、`play/fight`
  - `{!mc}cgi_pasture_kingdoms_arena`：`index/match/opt (1布阵·2补兵·3领奖·4刷新)/pk/reward`
  - `{!mc}cgi_pasture_kingdoms_activity`：召唤台 `draw`、`a2`、`a4` 丰收好礼、`a5`、`a6` 奇遇、`a10` 装备锻造、`a13` 双倍首领/冲榜、`a14` 森林奇遇、`a15` 联军挑战，及 `{!mc}cgi_pasture_family?act=fbindex`
- **完整规则落地**：六大子系统完整接入（日常收取领奖/6类建筑升级/学府三类课程与兵法/军营练兵锻造首领山寨/演武场低战匹配挑战领奖/9项梦境活动巡检）。

### 14/25 `[x]` 牧场家族任务与商店[朝暮夕阳]@6.5
- **归属板块**：2.0系统 · 牧场 2.0 → 牧场家族（[ranchFamily.ts](file:///c:/workspace/qqhelper/web/backend/src/workers/modules/ranchFamily.ts)）
- **精确协议**：
  - `{!mc}cgi_pasture_family` `{ act: 'index' }`、`{ act: 'sign', id: 1(普通)|2(粮票) }`、`{ act: 'task', task_type: 'query'|'exchange', draw_id }`、`{ act: 'shop', shop_type: 'query'|'exchange', draw_id }`
  - `{!nc}cgi_farm_get_virtualtools` `{ appid: 358 }` + `{!mc}cgi_pasture_altas_fudai` `{ type, num }`（开牧场福袋）
  - `{!mc}cgi_pasture_multiperforme` `{ act: 'sponorShip', Id: 1|3 }`（赞助箱）& `{ act: 'dailyMission', missionId? }` + `{!nc}exchange` `{ act: 2179002, id }`（表演场每日活跃礼）
  - `{!mc}cgi_pasture_kingdoms_activity` `a17draw`（精灵宝库）、`a22draw`（奇幻商店）、`a16*`（收获时光）；`cgi_pasture_kingdoms` `modshop shopid=5`（精灵商店 523..536）；`cgi_pasture_sprite_garden` `taskindex/taskdraw/taskex`（月度福利）；`cgi_pasture_sprite_battle`（竞技排位赛）
- **完整规则落地**：完整接入牧场家族签到/任务领奖/商店按名兑换 + 牧场福袋/赞助箱/表演场每日活跃/宝库奇幻免费抽/精灵商店/月度福利/收获时光/排位赛联动。

### 15/25 `[x]` 精灵功能合集[我不会玩的]@0.0.28
- **归属板块**：2.0系统 · 牧场 2.0 → 精灵花园（[spriteSuite.ts](file:///c:/workspace/qqhelper/web/backend/src/workers/modules/spriteSuite.ts)）
- **精确协议**：
  - 精灵花园：`{!mc}cgi_pasture_sprite_garden` (`index`/`mod_vip opt=1·2·3`/`schoolindex`/`schoolupgrade`) + `cgi_pasture_sprite` (`goldfield opt=5收/2升`/`newpk`/`pkgift`)
  - 表演场：`{!mc}cgi_pasture_performe` (`index`/`upLevel`/`wareHouse Id=1·2·3`/`performingFinishForTools`/`spriteHook Id=1留家/2外派`/`pk`) + `cgi_pasture_multiperforme` (`performanceSchedule`/`sponorShip Id=1·2·3`/`visitOther`/`dailyMission`) + `{!nc}exchange` (`2181002 id=1单开/2六连开`、`2179002` 活跃礼)
  - 精灵家族战：`{!mc}cgi_pasture_sprite` (`fbindex`/`fbsign type=2`/`fbteam`/`fbrank id=5`)
- **完整规则落地**：金钻树收取与升级、精灵学堂进修、御灵领主每日与等级礼、每日三赛场与领奖、表演队列收取与留家/外派派遣、留家最后一次保留、表演场/赞助箱/仓库升级扩容、表演场自动低阶 PK 与每日活跃、幸运礼盒单开/6连开与保留数、精灵家族战报名领奖。

### 16/25 `[x]` 牧•功能[番茄]@0.0.1
- **归属板块**：牧场 1.0 & 2.0（[ranchEnhanced.ts](file:///c:/workspace/qqhelper/web/backend/src/workers/modules/ranchEnhanced.ts)）
- **精确协议**：
  - 养殖增强：`{!mc}cgi_new_handbox` (`index`/`exchange type=1..8`/`gold_buy`/`dian`/`dui`/`pai_open`/`get_tj_pack`)、`{!nc}cgi_farm_virtualtool_exchange` (`248/249/250/251`, `appid=358`)、`{!mc}cgi_pasture_altas_fudai` (`type=id-350`)、`{!mc}cgi_feedcan`
  - 好友大厅/大树/偷产物：`{!mc}cgi_get_Exp` (`optflag=4` 筛可抚摸大厅 / `optflag=1` 筛可偷产物)、`{!mc}cgi_pasture_high_animal_help`、`{!mc}cgi_farm_getstatus_filter` (`op=5`) + `cgi_bird_index` (`fput`/`fget`)、`{!mc}cgi_steal_product` (`type=-1`) + `cgi_post_product`
- **完整规则落地**：图鉴翻牌与金钻 8 项兑换、牧场福袋 350~353 自动开启、黄金动物卡(249)阈值使用与罐头秒熟、好友饲养大厅快速筛选抚摸、好友飞鸟筛选求助与收取、好友产物快速筛选偷取与帮抓生产。

### 17/25 `[x]` 农场土地种植[戒]@1.6.3
- **归属板块**：农场 1.0（[farmLandPlant.ts](file:///c:/workspace/qqhelper/web/backend/src/workers/modules/farmLandPlant.ts)）
- **精确协议**：
  - `{!nc}cgi_farm_index` (`act=run,mod=user,v_client=1`)、`{!nc}cgi_farm_plant` (`harvest`/`scarify`/`planting`/`fertilize`)、`{!nc}cgi_farm_opt` (`clearWeed`/`spraying`/`water`)
  - `{!ncf}cgi_farm_getuserseed` / `cgi_farm_buyseed` / `cgi_farm_reclaimpay`、`{!nc}cgi_farm_seedhb` (`act=9/11/12`)、`{!nc}cgi_farm_virtualtool_exchange`（手套道具）、`{!nc}cgi_farm_order_index` + `cgi_farm_getusercrop`（缺果优先补种）
- **完整规则落地**：逐地自定义种植规则（支持范围与 `#1/#2/#3` 本期节气占位）、缺种自动补购、订单缺果优先补种、除草除虫浇水、阶段/时间间隔双施肥模式、节气与二季秒熟、手套按节气条件激活与收获、开垦土地；彻底剥离第三方激活验证。

<a id="shark-time-yard"></a>

### 18/25 `[~]` 农•时光[番茄]@0.0.1

- 农场融合入口按账号配置运行桌面庭院流程或鲨鱼庭院访客规则。时光种植、控分、技能和偷种已通过插件规则执行。网页主程序的订单、领取、阳光商店及祝福升级入口采用桌面规则。 [时光庭院实现](../web/backend/src/workers/modules/timeYard.ts) [桌面节气验收](QQHelper_1547_Function_Parity.md#desktop-jieqi)
- 静态证据来源为 `src/plantEngine.jsc`（SHA-256 `68675e4df0b7df0105f63a1aef5d3e28209078ba1c14fcef2110ec813ffc11e8`）和 `src/ncApi.jsc`（SHA-256 `fa079a4ff80aac00d59fe363838683f5574f8fc74627a9d044d31275cfdebb21`）。逐字节异或 `0x7b` 后读取内嵌函数，并用 `rule.vue` 与 `shark.json5` 核对设置。庭院用 `cgi_farm_time_yard` 的字符串 `act`，例如首页 `index`、提交 `accept`、放弃 `giveup`、供奉 `excrop` 和徽章 `drawsilver`。 [插件配置](../_shark/农•时光%5B番茄%5D@0.0.1/shark.json5)
- 独立供奉在 `plantEngine.jsc` 解码字节 88584–89060。按目录的原料配对和庭院回包的 `crop_ID` 计算可兑换数量，逐件发 `act=excrop&itemid=珍品编号`。蕙肴兰藉由单独选项加入，珍品 `20016` 消耗作物 `6263` ×12。富余奇珍出售位于 124115–124591，要求 `booklist[].itemnum>=15` 且 `unusenum>0`，发 `act=convertitem&itemid=珍品编号`。载荷的出售谓词只检查这两个数量字段，界面另外提到了秘宝用料排除。
- 秘宝兑换位于 125685–127423，先发 `query act=2275001`，再用 `exchange act=2275003` 的 `id`、`exidx` 和 `nums`。配方来自 `UCConfig.json` 的 `ActivityMiBaoXunZhenModule.Hero`，将每个目标的前五项材料按 2、5、20 份组成三档。需要五星且有富余的材料，每个目标 `exlimitN<10` 才进入，每轮在该目标首次成功后结束其配方遍历。双材料按目录位置发送逗号数量，载荷的计算优先用库存较少的一种补满，其余用另一种。一材料的配方在原载荷引用不存在的第二项，会生成 `NaN`。主流程 134380–136880 确认先查秘宝、再供奉、最后先出售后兑换。 [官方目录样本](../xml/UCConfig.json)
- 三条独立路径已接入「时光小院」配置与农•时光插件执行接口。两入口共用账号级庭院写入队列。插件入口保留单材料的 `nums=NaN`，网页庭院入口确认库存充足后提交 `nums=2`。原包 `yardTogongfeng`、`yardSellTreasure` 和 `yardExchangeTreasure` 均按 `ecode == 0` 判断。插件回包现采用这一判断，明确拒绝结束当前配方的供奉并继续下一配方。兑换额度按原包用 `Number` 解释，缺少可确认结果或触发频控时停止本轮。新结果码、供奉续派和兑换用例待统一运行，真实账号回包仍待联验。 [执行实现](../web/backend/src/workers/modules/timeYard.ts) [回归用例](../web/backend/test/time-yard-treasures.test.mjs)
- 秘宝抽取及累计奖励已接入。`plantEngine.jsc` 解码字节 120090–123400 的 `yardTreasureHunt` 重新查询 `vt22001/drawcount/rewardst`，从右至左读取后四个字符，检查累计 100、300、600、1000 次的奖励状态，再比较抽取前的累计次数与 `yard_treasure_max`。同时开启时先十连、再单抽。`ncApi.jsc` 解码字节 11876–12549 确认探宝 `exchange act=2275002&num=10` 或 `num=1`，累计奖励 `exchange act=2275004&id=1…4`。本阶段在出售和兑换之前。网页保留轮前一次上限比较与成功后的两秒间隔。确认成功但司南余额缺失或未下降时停止继续抽取，出售或兑换前先回读新增的奇珍。网页首页显示实际司南余额及累计次数。 [执行实现](../web/backend/src/workers/modules/timeYard.ts)
- 物华天宝提交已接入。`plantEngine.jsc` 解码字节 123038 起按蓝、紫、金、暗金对应的 `quality=3/4/5/6` 筛选 `booklist`，仅对已有 `itemnum<15` 且 `unusenum>0` 的奇珍提交 `min(15-itemnum,unusenum)` 件。库存不足够补到 15 件时，载荷会提交已有的未使用库存。`ncApi.jsc` 解码字节 10970 确认 `cgi_farm_time_yard` 表单为 `act=usebookitem&itemid=珍品编号&itemnum=数量`。顺序在探宝之后、出售之前。网页成功回包缺少图鉴列表时重读庭院，按提交后的 `itemnum` 和 `unusenum` 处理出售及兑换。 [执行实现](../web/backend/src/workers/modules/timeYard.ts)
- `yardSnapshot` 位于 `plantEngine.jsc` 解码字节 130418。网页「时光小院」现显示目录珍品与提交进度，以及 `fanrong/curfrmax`、`uplimit/exlimit`、`xiaotanlist` 和 NPC 住店、待结账、闲逛及送礼额度。`syncYardStatus`（132772 起）通过 `drawsilver type=1` 取得 `curfrmax`。`yardProsperityBadge`（118103 起）在 `Number(fsilver)==0` 时以 `type=2` 领取并读取 `add_silver`。这两条表单位于 `ncApi.jsc` 解码字节 10489。网页刷新只执行查询，手动领取前重读 `fsilver`。鲨鱼入口要求回包明确为 0，桌面入口在缺少该字段时保留原版按游戏日的一次领取逻辑。手动与后台共享同一账号的队列和当日记录。
- 访客关键词和小摊收取已接入。`yardVisitorTasks` 解码字节 101456 起按 `yard_abandon_tasks` 匹配任务说明，命中时放弃，含「住店3日」的任务保留。插件阶段在关键词处理后按 `roomstatus=2` 收取房租，再筛选 `xiaotanlist` 的 `exstatus>0 && itemid>0`，用 `yardHarvXiaotan` 的 `act=xiaotan&type=4&xtid=摊位编号` 收取。网页在桌面任务原有轮转中优先检查关键词，保留原有先退房再回读任务的次序。手动收取前重读摊位并确认当前商品编号。插件使用原 `giveup/roommoney/xiaotan` 表单和成功后的等待间隔，结果不明时停止当前批次。 [执行实现](../web/backend/src/workers/modules/timeYard.ts)
- 插件固定房间入住和好友小摊兑换已接入。`yardCheckInTask`（92310 起）先处理待退房，成功收取一间后结束本次入住尝试。固定房间开启时，已知 NPC 只入 `UpStarEffect` 对应房间，空房不可用就保留任务。关闭时取首个空房。网页把禁用名单应用于自动入住和赠礼，桌面普通住客继续沿用原轮转分支。
- `yardPerformExchange`（106979 起）先用 `act=searchxt&upid=0&needid=持有珍品` 查 `friends[].uin`，再用 `act=xiaotan&type=5&fuin=好友号` 查该好友摊位。兑换候选要求 `exstatus=0`、`needid` 匹配、`itemnum=1`。`yardExchangeXiaotan` 用 `type=3&xtid=摊位编号&fuin=好友号` 提交，按成功回包的 `itemid/itemnum/needid/neednum/exlimit` 更新数据。网页保留整单额度判定 `exlimit<=20-totalnum`，补料成功后更新当轮可用库存。原版交换函数未把完成量写回外层 `n`，网页用 `taskindex` 回读同一任务，确认完成才交付。 [执行实现](../web/backend/src/workers/modules/timeYard.ts)
- 插件访客任务分派已接入。`yardProcessTask`（100341 起）将类型 2、3、4、10 按 `taskcurnum>=totalnum` 处理。珍品任务（93877 起）读逗号分隔的编号和份数并检查 `vt_ID`。供奉（94850 起）先检查作物能否补足缺额，再逐件执行。售稻（95860 起）从仓库查找 `cId=6085`，只卖未锁库存中的任务差额。闲聊（96815 起）只向首位住客发 `act=talk&npcid=住客编号`。配置鲨鱼规则后，融合定时轮使用插件分派，桌面入口保留原任务分支。 [执行实现](../web/backend/src/workers/modules/timeYard.ts)
- 小摊上架（98023、108689 起）先收已成交摊，额度足够时撤下原待换商品并按需求类别重挂，或按各类珍品在目录中的同序号配对。网页保留名称过滤，使用回包中的实际空摊编号，确认操作后更新库存与上架额度。原版新上架分支未把数量写回外层进度，网页重读同一项任务后交付。
- 插件独立赠礼和好感礼已接入。`yardGiftGiving`（110140 起）以本地时区从 9 点开始，13 点前只送住店 NPC，规则 1 仅住店，规则 2 含闲逛。按首页列表扫描，有额度时先按兴趣送心愿礼，再使用角色偏好的珍品。候选按品质降序，跳过禁用 NPC、保留珍品和命中放弃关键词的名称。首个成功的 NPC 在额度内处理完才结束当轮。原版零库存供奉成功后仍用旧库存判断是否继续，网页使用确认回包更新后的库存，并以实际赠礼次数更新额度。`yardFavorRewards`（117006 起）逐位读 `favor_flag`，按目录门槛领未领取档位。网页手动领取与后台共用同一队列及已确认档位记录，避免旧快照重发。 [执行实现](../web/backend/src/workers/modules/timeYard.ts)
- `runTimeEngine`（173835 起）的第一段已接入插件直接及后台入口。`enable_time=false` 在读写前返回，其余先读背包、时光地块，再跑日常阶段和庭院。商店 `stockUpTimeSeeds`（59490 起）查 `2280001&shopid=1`，按 `shop[].id`、限额和剩余银币用 `2280002` 买入。网页按 `pkg` 确认成交量，额度未买满时保留当日补差，并将已扣的银币计入开垦升级预算。限购全部确认后，按账号保存完成日。
- 原版 `getJieQiInfo`（19986 起）以 `seedhb act=9` 读取 `l_seed_ex`，可领时发 `act=10`，之后重新查询。星钻购买阶段（23389 起）用 `act=11` 查 `seedList[]`，以 `cgi_farm_qzuan_query` 读余额，按配置数量与已购差额用 `act=12` 提交 `itemId/num/platform=14`。网页在插件规则提供 `version` 时随请求传递，核心默认版本字段来自原插件宿主。 [独立引擎](../web/backend/src/shark/timeFarm.ts)
- 日售稻（70305 起）先查仓库，再按游戏日保存本次机会，出售未锁水稻的全部数量。NPC 问答（74149 起）从本地 12 点后开始，每日一次，按账号保留七天的已试选项，确认答错时次日尝试下一项。开垦（76544 起）与按现有 `bitmap` 推算升级目标（78036 起）沿用插件报价表单，写入后回读农地。插件入口在收获铲除阶段后按十分钟节流读取 `querytask` 的 `res.tasks`，对 `status=2` 的实际 `id` 领取奖励。 [独立引擎](../web/backend/src/shark/timeFarm.ts)
- 收获、残茬与批量铲除已接进同一插件工作轮。`plantEngine.jsc` 的 `timeHarvest`（47437 起）、`timeDigBatch`（49852 起）和 `runTimeEngine`（178051 起）显示，先逐块收获 `b=6` 且 `a>0` 的地，再回读 `res.farmlandstatus`，处理 `b=7` 和启用 `time_auto_dig` 后证实过期的节气作物。`ncApi.jsc` 的 5174、5745 附近分别使用 `{!nc}cgi_farm_time_space` 的 `harvest` 和 `dig`，单块传土地编号，多块 `dig` 传逗号分隔的 `landid`。多块提交后回读，逐块补铲仍符合条件的目标，再回读并更新时光面板。 [独立引擎](../web/backend/src/shark/timeFarm.ts)
- `getJieQiInfo`（19986 起）在节气结束前最后 24 小时记住种子编号，并在过后一个该节气时长到期。网页在 SQLite 按账号保存这份记录，过期铲除还要求有效的当期列表。原版收获后回读缺少列表时回用旧地块，网页在该步结束当轮。批量回包不明时，网页回读已清空的目标，其余留到下一轮确认。隔离浏览器验证表单、批量仅清除部分地块后的补铲、两块空地显示，以及 SQLite 中的节气和答题记录。 [回归用例](../web/backend/test/shark-time-farm.test.mjs)
- 同轮补种（180143 起）已接入手动与后台插件入口。回读铲除后的地块，按 `a` 识别空地。启用自动补货时先检查兜底种子，再按空地数和背包中的可用时光种子补差。原版两次补货以同一首页银币余额开始试算，网页在第二次补货前扣去确认成交的金额。领购确认的种子当轮进入背包，按 `ncApi.jsc` 4881 起的 `cgi_farm_time_space {act:plant,landid,cropid}` 单地播种。网页播种成功后回读首页，写入不明时结束当轮。原版播种后使用播种前快照及本轮记录继续施肥与计算唤醒。 [独立引擎](../web/backend/src/shark/timeFarm.ts)
- 25 份解包清单与 `.spz` 内的 `shark.json5` 已逐一核对 SHA-256，全部一致。「农•时光」清单哈希为 `a02f7290fb3b529d4e2eb090e5b6d8216d59b5e12eb8c56ca19eb696d6f10c44`。目录同步脚本使用 JSON5 解析，节气规则字符串 `1-7=光:12,分:2` 保持原值。原版 73 项默认配置已恢复，其中 22 项补入功能目录。重载标记 `newday` 和排序 51 与清单一致。重载标记属于目录元数据，原版宿主重载时序仍待核验。 [原版清单](../_shark/农•时光[番茄]@0.0.1/shark.json5) [清单同步脚本](../web/backend/scripts/gen-shark-catalog.mjs)
- 新账号按清单采用 `enable_time=false`、`time_auto_dig=false`。`runTimeEngine`（173835 起）允许旧规则在没有 `enable_time` 字段时继续执行。网页以已启用、已有规则或已有运行记录判定旧配置，显式开关始终优先，关闭后桌面庭院入口采用桌面设置。已通过隔离后端验证账号配置读取、手动覆盖、默认关闭时零插件请求，以及庭院配置随开关切换。 [规则合并](../web/backend/src/shark/engine.ts) [调度入口](../web/backend/src/workers/scheduler.ts)
- 播种选种证据来自 `backpack`（17795）、`timePlant`（48085）、`timeSeedID`（51889）和 `resolveTimeSchemeSeed`（67478）。背包用 `cId/id` 和 `amount/num` 识别种子。按实际地号先查指定区间，命中 `#方案` 时即使选不到种也结束该地选种，缺显式种子库存才继续检查全局方案及兜底。`#1` 用时光种子，`#2` 处理当期节气，`#3` 先时光后节气，前三种都按原版同时计算本轮预留和播种成功后的库存扣减。`#4` 按原执行分支只排除当期和上期节气种子。`#5–#8` 直接使用字节码中的四份种子表，`#9` 读自家小摊 `npc[].id`，`#10–#15` 按等级筛出订单 `condition[].type=5`。原版 `#10` 只读当前等级并复用订单槽缓存，首次无缓存时由其他固定等级方案先填入。明确拒绝会清零该种当轮库存，经典 `autoBuySeeds` 分支仍按原执行码尝试首选播种表单。旧全局编号按 `rule.vue` 的 `time_scheme_v2/v3/v4` 映射读入。 [原版规则页](../_shark/农•时光[番茄]@0.0.1/rule.vue) [种子目录与迁移](../web/backend/src/shark/timeFarmSeeds.ts)
- 播种后施肥和秒熟已接到插件工作轮。`computeTimeStage`（36406 起）使用 `cropGrow` 的完整阶段序列，按 `s` 折算，在选定阶段后对最后两段应用 600 秒对齐。`timeFertilizeGrow`（39628 起）按 `j` 和阶段读 `time_toolId_<季>_<阶段>`，用 `time_toolId` 作备选。间隔模式按地块节流，缺肥也进入间隔。种子模式先根据配置筛作物，再用阶段逻辑。两类常规施肥在需要时重读背包，阶段缓存扣去确认施肥的减时。 [插件施肥实现](../web/backend/src/shark/timeFarmFertilizer.ts) [作物成长目录](../web/backend/src/qq/gamedata.ts)
- `secondsRipeTime`（44738 起）使用未对齐的阶段时长，按地级倍率和指定肥料的减时计算每段所需数量。减时表的 11 个道具在 `plantEngine.jsc` 185487 字节后的常量中核对。`ncApi.jsc` 5449 附近的 `cgi_farm_time_space {act:fertilize,landid,toolid}` 逐次提交。和原版一样，本轮只处理播种前快照里的生长地块，新播地块下一轮处理。网页只扣减确认成功的化肥，写入不明时结束当轮。隔离浏览器验证旧地先用普通肥并连用四份指定有机肥，两块新播地留到下轮施肥，完成后时光面板回读。 [插件施肥用例](../web/backend/test/shark-time-farm.test.mjs)
- 动态唤醒已接入独立的 20 秒账号心跳。按 `computeTimeNextWakeAt`（167840 起）比较本轮新播、现有地块、失败残留及施肥间隔，按本轮确认的常规施肥减时调整生长地块。存在候选时最多等待 3600 秒，无候选按设置的兜底间隔；秒熟最多等五分钟，每轮完成后至少等 60 秒，异常后按五分钟重扫。后台工作轮按 `handle.jsc` 4485 起的 `runTimeSync(true)` 在计算唤醒点后再回读首页。手动运行可立即执行，返回 `nextWakeAt`（服务器 Unix 秒）。 [唤醒算法](../web/backend/src/shark/timeFarmFertilizer.ts) [账号心跳](../web/backend/src/workers/scheduler.ts)
- 网页在保存规则时重新计算唤醒，并用现有农场工作许可停止旧轮的后续请求。暂停和停工都受账号工作状态约束，停工后下一次启动会重新扫描。手动、后台共用单账号的执行轮；隔离服务验证了到期前跳过、到期后重扫、关闭和重新开启规则，以及停工。 [回归用例](../web/backend/test/shark-time-farm.test.mjs)
- 庭院后的节气控分已接入独立入口，开关沿用 `jq_score_enable`。`runJieqiScore`（158070 起）按方案 A/B/C 和种子计数选周目标，`jqTodayConf`（141158）用本地星期按段覆盖特殊订单类型、普通奖励、日限量和定时放弃规则。未配置时沿用溢值和库存分界，普通账号与农场会员使用 12 和 15 的特殊单上限。循环先弃后交，`act=2/3` 的 `task` 是 `tasks[]` 下标加一，范围 1–9；成功回包替换订单和当日次数。 [节气控分实现](../web/backend/src/shark/jieqiScore.ts)
- 积分档位来自字节码 188222 起的七个常量，结合 `score_gift_ex` 的十进制领取标志用 `act=18` 按档领取。阳光商店用 `act=4,type=2` 读取 `itemList`，按配置优先级用 `act=5,type=2` 兑换，每档每日 9 次、每轮最多 10 次。领取和兑换各自遵守星期与小时配置。隔离服务已核对提交第 2 槽、领取 600 分、兑换及复跑防重的真实表单。 [节气控分用例](../web/backend/test/shark-jieqi-score.test.mjs)
- 原版成功交单后先替换订单，再用替换后的同位需求量扣库存。网页按已提交订单的原数量扣减。兑换回包省略阳光余额时，网页从确认余额扣除已成交价格。订单回包缺少新列表时结束当轮订单处理，写入结果不明时结束插件工作轮。旧融合的简化筛选、积分误报和固定兑换已移除。 [原版取证与实现](../web/backend/src/shark/jieqiScore.ts) [桌面节气验收](QQHelper_1547_Function_Parity.md#desktop-jieqi)
- 节气技能已接入独立巡检。`main.jsc`（3091 起）在 20 秒心跳上检查 1800 秒技能间隔，先记扫描时刻再运行技能处理，未选技能时无发包。农地唤醒和技能巡检各自判断到期，停工结束本次巡检的后续发包，重启账号工作或重新启用插件时重建技能时钟。只修改规则时保留原半小时间隔。 [账号调度](../web/backend/src/workers/scheduler.ts)
- `runKeji`（165282 起）先按逗号把 `keji_ids` 分组展开，再按展开位置取 `keji_lv` 的分号上限，缺省 30。例如 `keji_ids=['3,13,16,22','2,7,12,17']` 与 `keji_lv='3;5'` 会给技能 3、13 分别使用 3、5 级上限。界面提示使用“每类”措辞。原版按 `skillList[id-1].lv` 轮转，每个未达上限的技能一轮升一次。当升级回包提供 `yinyangDian` 时采用回包余额，省略时扣 100 点。`ncApi.jsc` 12624、12752 分别用 `seedhb {act:6,pays:0}` 和 `{act:7,pays:0,skillid}`，两表单使用账号 `uinY/uIdx`。每次确认升级后间隔两秒，明确拒绝或写入不明停止本轮。 [技能实现](../web/backend/src/shark/jieqiSkills.ts) [技能用例](../web/backend/test/shark-jieqi-skills.test.mjs)
- 桌面入口使用独立的 `NCHBSkillHome{}` 与 `NCHBSkillLevelUp{skillid}` 表单，按桌面的 `needExp/yinyangDian` 和 30 级门槛选择。另核实「农场助手[毛巴马]」使用 `skill_upgrade` 分组选项，`src/jieqi/logic.jsc`（15846、58707）按技能 ID 查等级和 `needExp`，有自己的列表兼容分支。旧网页融合的无目标批量升级已移除，已启用的旧开关使用桌面所选组别。 [桌面节气验收](QQHelper_1547_Function_Parity.md#desktop-jieqi)
- 插件节气偷种已接入后台和「节气系统」手动入口。以 `0x7b` 解码 `stealSeeds.jsc`（SHA-256 `40093fbc9b53345f43f409f9e4adbb62cfb555753a002c96ccb5dbde13ecfabc`）。`parseStealPlan`（4980 起）用 `seedhb act=9` 返回的四种种子计数选择周方案，本地星期按 1–7 计算，跨周有效，重叠用首条。方案为空时，计数最多的种子额度为 4，并列取首项，其他三种各为 2。 [原版字节码](../_shark/农•时光%5B番茄%5D@0.0.1/src/stealSeeds.jsc) [执行实现](../web/backend/src/shark/jieqiSteal.ts)
- `scanFriends`（10503 起）先按 QQ 号查询指定好友，普通好友按配置小时开放，并按回包中的 `uId` 去重。读取 `cgi_farm_index {act:run,ownerId}` 后，以 `q + ceil(68400 × 倍率)` 计算可偷时间。地级 `s=2/4`、`8`、`16/32` 的倍率分别为 `0.8`、`0.75`、`0.72`，其余为 `1`。扫描后每 2 秒检查到期目标，最多监视 900 秒。原版 `ncApi.jsc` 13557 的写入为 `cgi_farm_steal_v2?mod=farmlandstatus&act=scrounge`，提交好友 `ownerId`、从零起算的实际地块下标 `place` 及 `v_client=1`。`handle.jsc` 8018 起的手动操作绕过偷种自动开关，两条入口共用同一轮。 [执行实现](../web/backend/src/shark/jieqiSteal.ts) [账号调度](../web/backend/src/workers/scheduler.ts)
- 原版每轮重算额度，到期对缓存地块直接执行，缺明确错误的回包也可能计入成功。网页按账号和日期保存各品种已用额度与地块记录。到期回读同一好友地块核对作物编号和 `q`。结果不明时占用额度并停止当轮，确认数保持原值。服务端回复当日偷种达到上限时结束当天巡检。隔离浏览器验证手动巡检过程中启动农场不会重复扫描、两块地按时提交、页面显示确认数和当日完成后的再次点击。 [偷种用例](../web/backend/test/shark-jieqi-steal.test.mjs)
- 旧网页融合分支直接以好友 QQ 代替农场 UID，只查前十个 QQ，将所有 `b=6` 地块作为候选，提交时省略 `mod`、`act` 和 `v_client`。它与节气订单共用一次调用。现删除这条路径，旧网页的开关、优先好友和普通好友开放小时沿用原保存值，四周额度取插件原版默认设置。启用时光插件规则时采用对应账号的插件配置。隔离浏览器验证旧设置可启动同一巡检，订单按钮不发偷种请求，同一地块跨入口去重。 [网页入口](../web/backend/src/workers/scheduler.ts) [账号调度用例](../web/backend/test/scheduler-domain-rest.test.mjs)

### 19/25 `[x]` 农场助手[毛巴马]@0.7.5（SHA256 `22bf0251...`）
- **归属板块**：农场 1.0（[farmHelperSuite.ts](file:///c:/workspace/qqhelper/web/backend/src/workers/modules/farmHelperSuite.ts)）
- **精确协议**：
  - 农场日常：`{!nc}cgi_farm_judge_score_index` / `cgi_farm_judge_score_draw`、`{!nc}query?act=1067001` & `exchange?act=1067002/1067003`（红/黄营养液 30-bit 位掩码任务与免费买）、`{!nc}cgi_farm_money_coupon_change`、`{!ncf}cgi_farm_tool_vip`（VIP 领普肥）、`{!ncf}cgi_farm_gettools` / `cgi_farm_buy_tools`
  - 升级/刷经验/VIP地：`{!ncf}cgi_farm_reclaimpay/reclaim/upgrade/upgrade_black/upgrade_gold_land/upgrade_zi/upgrade_lan/upgrade_newblack`、牧草(`cId=40`)循环种铲刷经验、`{!nc}query?act=2033006` + `exchange?act=2033002/2033004/2033005/2033008`
  - VIP 花园迷人藤：`{!nc}cgi_vip_land`（`index/lvup/show/harvest/sale/buy/plant/buytool/rs`）与精确 `getLvUpNeed` 公式
  - 好友三模式扫描：`{!nc}cgi_farm_getFriendList` + `cgi_farm_getstatus_filter (cmd=3)` + `cgi_farm_index` + `cgi_farm_opt (spraying/clearWeed/water)`
  - 小仙与节气补全：`{!nc}cgi_farm_sx_get_money` / `cgi_farm_sx_dedicate_list` / `cgi_farm_sx_dedicate` / `cgi_farm_friend (act=s/invit/del)`、`{!nc}cgi_farm_seedhb (act=18/5/7)`
- **完整规则落地**：农场评级/营养液/金币换券/VIP领肥/点券买高速肥、六阶土地升级、牧草刷经验、VIP普通地与迷人藤花园全自动、好友三模式扫描除虫草浇水、四小仙供奉/功德簿/推荐加友、节气积分/技能/阳光兑换。
- 营养液复查使用 `src/logic.jsc`（SHA-256 `7299f7cc034167724b23232b16c4175873964c7824a32c53443c632f7cd1b066`），解码偏移 `97830–99845` 覆盖首页、任务和免费领取，`35530–39300` 含请求包装。`src/config.jsc`（SHA-256 `350eddb75a7d1530157579b245c996f0582bad49e86d22c716e257c299d992ba`）偏移 `5347–5834` 定义红色 1–9 的进度门槛 1、黄色 1–8 的门槛 `10/5/5/5/1/30/15/15`。红色位为 `id−1`，黄色位为 `15+id−1`。先处理红黄任务，最后在 `ex_times=0` 时免费领取。桌面黄色位为 `16−id`，免费领取在桌面有独立五分钟间隔。 [营养液执行](../web/backend/src/workers/modules/nutrientTasks.ts)
- 「立即执行」及已启用插件的执行轮已接入 `farm_enable`、`farm_yingyangye_task`、`farm_yingyangye_freebuy`。两套入口共用同账号请求队列及已确认领取记录。替身回包验证位图、顺序、开关、授权失效及跨入口去重。 [插件分派](../web/backend/src/shark/engine.ts) [营养液用例](../web/backend/test/nutrient-tasks.test.mjs)
- <a id="shark-farm-helper-exp-protocol"></a>`src/logic.jsc` 的 `106907` 从普通土地末项开始训练。`107784` 遍历普通土地，`111144` 读取收获次数和阶段，`111737` 在最后一季收完或土地枯萎后铲地，`112140` 在该地确认翻地后训练，`112498` 处理同一地块的常规播种。`54133` 循环至多 75 对种铲。`42904` 通过 `ncf/cgi_farm_buyseed{mod:repertory,act:buySeed,cId:40,number:99}` 补种。`50764` 和 `52266` 通过 `nc/cgi_farm_plant{mod:farmlandstatus,act:scarify/planting,place,ownerId,v_client:1}` 铲地与播种，播种另传 `cId:40`。正常种铲的铲地重试依次等待 0、1、2 秒。零经验标记 `crop_exp_cap` 当日上限并尝试立即清理。下一块地读取同一个当日标记，普通播种分支只更新地块状态。规则、库存回读与普通菜地融合入口见[功能对照](QQHelper_1547_Function_Parity.md#shark-farm-helper-experience)。
- VIP 菜地静态核对覆盖 `src/logic.jsc` 的 `0x1f009–0x2143b`、`0x23aa4–0x23afa` 和 `src/config.jsc` 的 `0x10cb`、`0x114b–0x14ac`。其中 `#1` 优先从仓库 `timeCropIds` 读出，`#2` 按当期种子计数排序，`#3/#4/#5` 保留插件常量顺序，`#6` 取 `cgi_farm_seedhb{act:17}`，`#8` 过滤已点亮、时光、当期节气及高级种子。阶段施肥和收获前施肥按原始键去重。隔离 HTTP 回放确认手动和后台两种入口、延迟收获截止时间及停用插件后的桌面处理。 [原版插件配置](../_shark/农场助手[毛巴马]@0.7.5/src/config.jsc) [网页 VIP 实现](../web/backend/src/workers/modules/farmHelperVipLand.ts)

### 20/25 `[~]` 农•功能[番茄]@0.0.1（SHA256 `d63e4a25...`）
- **归属板块**：农场 1.0 & 2.0（[farmFuncSuite.ts](file:///c:/workspace/qqhelper/web/backend/src/workers/modules/farmFuncSuite.ts)）
- **精确协议**：
  - 运输机：`{!nc}cgi_farm_order_index/commit/freecd/refresh`
  - 种子精华：`{!nc}cgi_farm_essence (index/harvest/plant/sale)` + `{!ncf}cgi_farm_seed_list`
  - 蜂巢：`{!nc}cgi_farm_hive_index/harvest/work/sale/upgrade/restend`
  - 路边小摊：`{!nc}cgi_farm_xiaotan_index/upgrade/openshelf/upshelf/onadvs/harvest/draw`
  - 加工坊：`{!nc}cgi_farm_work_index/productList/do/freecd/harvest/upgrade/recieve/sale`
  - 许愿树：`{!nc}cgi_farm_wish_index/harvest/star (type=0|1, act=upgrade|random)/help`
  - 订单小屋：`{!nc}act_ios_dingdan (act=index/ex/ref, platform=14, market=16, appid=353)`
  - 鱼塘与珍珠蚌：`{!nc}cgi_fish_index/harvest/fertilize/pearl_gift/piece`、`{!nc}cgi_pearl_mussles (index/harvest/sick/feed/buy/levelup)`
  - 捕鱼商店/福袋/多选包裹：`{!nc}cgi_farm_buling (shopIndex/shopEx)`、`{!nc}cgi_farm_virtualtool_usage`、`{!nc}cgi_multipkg (index/use)`
- 运输机载荷 `src/farm/transport.jsc` 的 SHA-256 是 `fa651c7daa9a2d8b1bb3368bc75c32a97661e920acd3a08e0002ddedd03b1ce3`。逐字节异或 `0x7b` 后直接读取内嵌函数，未执行载荷。 `runTransportAuto` 位于解码后字节 2254–2856，`passTransport` 位于 6949–13952，`doRefresh` 位于 14171–14552。 `src/ncApi.jsc` 的 `getUserCrop` 使用普通分区，`src/handle.jsc` 的手动入口重置扫描时间。
- 运输机从 `NCOrderHome.info` 按原列表顺序处理。订单位 2、4 对应固定筛选项 102、104，普通等级使用 `ratingsLevel`。显式等级和奖励数组同时非空时，原脚本最后一层判断覆盖普通订单先前得到的通配结果。网页保留这一行为，例如两个数组分别为 `[-1]` 时已启用的固定单仍可进入条件检查。
- 融合设置与插件配置共同使用账号自己的扫描状态及 SQLite 日计数。两边均开启时采用插件的详细规则。自动扫描每分钟检查一次自身间隔，手动运行可跳过间隔。写请求结果未知时停止本轮，防止继续使用未确认的库存。融合页原有的全订单免费卡开关继续作用于所有等待订单。
- 其余子项已有 CGI 入口，覆盖钻石订单分支、贝壳兑换、福袋和多选包裹。仍需逐个解码并核对插件规则、边界及运行结果。 [运输机实现](../web/backend/src/shark/transport.ts)
- 种子精华载荷 `src/farm/seedFuse.jsc` 的 SHA-256 为 `ba3df489cafc839889dcf5e41dce19fb8366e87d390e2db54fa90a7fe912831d`。异或解码后，`runSeedFuseAuto` 在字节 1827–2416，`passSeedFuse` 在 5742–11099。 `src/cropRepo.jsc` 的美食名单有 157 个编号，`src/farm/common.jsc` 的运输与加工名单有 84 个编号。原始数组合并后 159 个编号已逐项校验，并与时光商店、节气首页返回的动态名单共同过滤。
- 种子精华每轮先查询工作台、种子库存及图鉴的 `harvestNumber`，收取到期槽位并依据回包 `add` 更新数量，再按库存倒序给每个空槽分配一项候选，出售超过保留量的部分。融合开关、插件手动运行和定时扫描使用同一执行器。网页对同一账号的桌面和插件工作台写入做串行处理，以免同时收取同一槽位。 [种子精华实现](../web/backend/src/shark/seedEssence.ts)
- 蜂巢载荷 `src/farm/bee.jsc` 的 SHA-256 为 `ba21926a07a7abdf6131f7c8649d33fa501e5e4e1b72a4b2e8617d4ab06d2417`。解码后的 `runBeeAuto` 位于字节 2434–3014，`passBee` 位于 7387–15381，`toFeed` 位于 15604–15968，`upBeeBox` 位于 16479–17329。蜂巢工作和休息时限、升级成本与蜂箱等级从原始 `other.xml` 读取。
- 插件阶段为采蜜、到期收蜜、休息和可派蜂。休息达到 30 分钟可按规则用花粉或金币加速。蜂蜜可保留、出售或用于蜂箱升级。六个箱位均参与原脚本的排序，最低项为未开启的零级箱位时本轮停止蜂箱升级。10 级和 25 级发起进化，成功才增加进度，明确未进化同样扣除已确认的蜂王浆消耗。蜂巢升级需处于采蜜期且保留 10000 点券。旧融合入口的模拟字段和固定升级逻辑已接到插件执行器。 [蜂巢实现](../web/backend/src/shark/hive.ts)
- <a id="shark-hive-rewards"></a>插件 `bee.jsc` 的 9892–10521 字节在收蜜 `ecode=0` 后组装奖励日志。蜂蜜为 `addHoney + add`，蜂王浆、金币取 `addTool` 与 `addMoney`，`pkg` 提供礼物的 `itemid/num`。`upBeeBox` 在 16794–17102 区分 `isJinhua=1` 的成功与已消耗蜂王浆但进化未成。网页现输出这两类日志。隔离 HTTP 验证蜂蜜 14、蜂王浆 2、金币 500 及两种礼物，替身回归另覆盖拒绝和进化序列。 [网页插件](../web/backend/src/shark/hive.ts) [蜂巢回归](../web/backend/test/hive.test.mjs)
- 鱼塘载荷 `src/farm/fish.jsc` 的 SHA-256 为 `3fc89736b9cf30ff429a62f7b79285c44678b2c7f211a9d489bb3288fa45aa58`。异或解码后 `runFishAuto` 在字节 3968–4552，`passFish` 在 16154–35440。插件每 60 分钟默认扫描一次，读取 `g=4` 及 `o` 或 `l` 的可收条件。配对按用户选定阶段保留公母鱼，公鱼选择所需礼物最少的候选，母鱼按会员等级使用一至三个槽位。鱼食依据库存和鱼种阶段时间限制同阶段重复使用。 [鱼塘实现](../web/backend/src/shark/fish.ts)
- <a id="shark-fish-replies"></a>`fish.jsc` 解码后 17450–19604用可选的农场余额和值为 0 的缺省值，随后按鱼塘、碎片商店、背包、蚌状态和道具库存的顺序读取。22880–24525 从逐槽收鱼和背包投苗回包判断 `fid`，24970–26325 用 `plantfish` 及余额增量确认购苗投放。网页对明确的三类失败字段保留后续独立操作，未知回包暂停续写。隔离 HTTP 覆盖农场余额缺失、首槽明确拒绝、第二槽成功、背包投苗、收珠及超时停写。 [鱼塘执行器](../web/backend/src/shark/fish.ts)
- 插件珍珠蚌有珠即收，升级用 `other.xml` 的 `needExp` 和 `upCostZZ`，养护从高编号到低编号选择工具。仅在 `mussel_hungry` 同时含 1 和 285 时允许缺粮补买。原脚本按本轮最初的珍珠蚌状态决定是否喂食。免费抽奖、营养液兑换和碎片合成已接入。星座碎片 192–203 由模块字节 35863 开始的 12 个连续整数验证。自动和手动执行共用账号扫描防重状态。 [专项回归](../web/backend/test/fish-mussel.test.mjs)
- 鱼苗购买的两组白名单分别起于模块字节 35797 和 35838，含 20 种金币鱼与 9 种点券鱼。`fish_feed=99999` 先检查钻石订单再检查普通订单，缺鱼时取第一项，无缺鱼项时按原金币鱼列表和仓库数量回退。先出售锁标志为 0 的两种货币成鱼库存，再收鱼、按容量从背包放养，最后算余额和可放养数量，使用 `{!ncf}cgi_fish_buy{fid,num}` 或 `{!ncf}cgi_farm_buy_tools{tId,number,type:23}` 直接购苗并投放。点券回包增量应用于随后珍珠蚌补食的预算。购买星座鱼 225 保留农场会员 2 级门槛。真实余额、库存和购买后 `plantfish` 回包仍待实号对照。 [鱼塘实现](../web/backend/src/shark/fish.ts)

### 21/25 `[x]` 矿山[养鲨鱼的高哥]@0.27.1（SHA256 `814fc79a...`）
- **归属板块**：2.0系统 · 农场 2.0 → 矿山（[mineSuite.ts](file:///c:/workspace/qqhelper/web/backend/src/workers/modules/mineSuite.ts)）
- **精确协议**：
  - 经典矿山与外矿：`{!nc}cgi_ios_mine`（`index/harvest/work/flist/rgift/collect/buychui/lvup/repup/rllv/rlget/freeMaxMiner`）
  - 梦幻矿山/加血/赤晶：`{!nc}cgi_distant_mine`（`index/reward/getrewardCommon/blood/upCommon/search appid=353/cj_rank/cj_award/cj_score`）
  - 合作社：`{!nc}cgi_mine_cooperation`（`index/selfTeam/mine_index/reward/work/warehouse/selfSale`）
  - 装备熔炉：`{!nc}cgi_equip_mine`（`qing_tong/miyin/jin_ding id=1 appid=353`）
  - 矿山任务与月卡：`{!nc}cgi_common_activity`（`monthcard_draw/minedaytask_index/minedaytask_draw/minedaytask_score`）、`{!nc}act_ios_mine`（`progress/get/ex`）、`{!nc}cgi_mine_activity`（`index/daily/ex/miner`）
- **完整规则落地**：经典矿山/外矿探索、梦幻矿山收矿免费搜与赤晶领奖、矿工低于 50% 血量自动加血、矿山合作社收收益发车与售矿、青铜/秘银/金鼎熔炉、月卡/每日任务/勤劳与免费矿工活动全原生落地。

### 22/25 `[x]` 魔法池L[王叔]@1.7.6（SHA256 `f30df255...`）
- **归属板块**：2.0系统 · 农场 2.0 → 魔法池（[magicPoolL.ts](file:///c:/workspace/qqhelper/web/backend/src/workers/modules/magicPoolL.ts)）
- **精确协议**：
  - 通天塔：`{!nc}magicquery/magicexchange`（`2010030/2010034扫荡/2010035重置/2010032领奖`）
  - 竞技场：`{!nc}magicquery/magicexchange`（`2010026/2010025 id=1|2/2010020 PK`）
  - 试炼塔：`{!nc}query/exchange`（`2249001/2249006/2249005/2249007`）
  - <a id="shark-magic-l-daily"></a>寻宝阁 `xbgHandle.jsc` 的 SHA-256 为 `2f2a6f04e8be0f1c18977432d80101c38a99f4d7f15b8e11a436936944d6900e`。载荷异或 `0x7b` 后，字节 `2944` 是首页 `query?act=2259001`，`4078` 是抽奖函数 `exchange?act=2259003`，`5644` 是重置函数 `exchange?act=2259002`。操作依据 `curLotteryCount`、`curResetCount` 及 `ActivityTreasureModule`。`commonHandle.jsc` `52310` 的 `getNC` 用 `cgi_farm_index{mod:'user',act:'run',v_client:1}` 核对 `user.uinLogin`，余额来自顶层 `jingzuan`。
  - 寻宝阁独立计时由 `plugin.jsc` `17530` 注册，首次即执行，正数回传给 `scheduleTaskAfter`。同模块 `TaskScheduler.jsc` 的 SHA-256 为 `1342ddffd999fee015d61b5fe28119e33b92cdff7151b07208bb9d45669ce0ab`，`3833` 将下次执行设为当前 QQ 时间加指定秒数，`7514` 使用原配置间隔作为后备。`xbgHandle.jsc` `1798` 的主循环返回 2 秒续查，首页失败返回 60 秒，余额不足或重置额度用尽时依据 `commonHandle.jsc` `73496` 等待北京时间次日 00:00:01。活动期外沿用 `xbg_sleep`，原界面默认 120 分钟。 [本地独立计时与验收](QQHelper_1547_Function_Parity.md#magic-pool-l-treasure-clock)
  - 仙皇点将 `xhdjHandle.jsc` 的 SHA-256 为 `437d2232bee744e51a33b08db3f5744052b2b97b2302736c10af92896885c631`。`2694` 从目录的 `gift_info_exchange` 取名称，`exchange_limit` 的 `l1–l6` 为价格、`l7/l8` 为第 1/2 档上限。`9014` 的 `2054001` 首页，从后缀大于 2000 的 `vt<数字>` 字段中选后缀最大且库存为正的道具。`4491` 先执行已选的五连抽再执行已选的单抽，`7840` 通过 `2054002{ci:5 或 1}` 发起，成功后扣抽奖道具、更新已存在的兑换道具余额。`4961` 逐个处理用户选好的 `g1–g6`，`7739` 写入 `2054003{id}`。`rule.vue` 3066–3076 行说明两种时机。原脚本 `5131` 之后把日期字符串当成可直接取小时的对象，农场助手 `src/utils.jsc` `2351` 的 `fmtdt` 把同一日期助手结果当字符串格式化。网页按原界面文案分别计算日期和小时。 [两套兑换流程](QQHelper_1547_Function_Parity.md#magic-xianhuang-exchange)
  - `otherHandle.jsc` 的 SHA-256 为 `94e8e3b43a945faa2a974d5b49ec1624756f7cb49acb922a835334ddcd096f27`。`5501` 根据贵族首页 `2302001` 的 `drawday` 和 `lv` 分派。`26886` 的贵族日礼为 `2302002{id:1}`。`32768` 在北京时间 16 点以后且贵族等级至少 3 级时查 `magicquery{act:2010022}`，确认 `free>0` 才发 `magicexchange{act:2010023}`。`25629` 用 `__gact=1014001` 读取充晶钻好礼，按 `package_status[].tid/get_time/package_condition.costqb` 与 `cost_qb` 决定向 `__gact=1014002` 提交哪个 `pack_id`。`27337` 的言灵七日礼和完整版共用已确认的请求规则。
  - `otherHandle.jsc` `7207` 按 `zuan=1000`、`canBuy>0` 和 `buy=0` 筛选守卫，`9393` 核对 `total<10` 和至少 1000 气韵。`13952` 读取 `query?act=2242001`，`13313` 发送 `exchange?act=2242002{id:heroId,coin:useCoinLimit,type:1}`。`7535` 核对购买成功后立即用 `2010058` 查一级守卫，`13678` 用该守卫实例的 `heroIndex` 提交 `magicexchange?act=2010057{idxs}`。`14172` 只在没有候选且原版判断可免费刷新时提交 `exchange?act=2242003`。源码的刷新和放生等待为 5 秒，放生批次结束另等 5 秒。网页以独立设置启用该流程，并在购买前先读一份账号名单，以唯一新增的同款一级实例确认放生目标。 [封神商店及活动限购](QQHelper_1547_Function_Parity.md#magic-pool-l-guard-shop)
  - 同一载荷 `14393` 读取 `DongJiDaCuModule` 的活动期限和 `items`，选择第一个第五段为 `10` 的目录项。`2106001.l_limit_ts` 早于北京时间当日零点和账号 `jingzuan≥10` 时发送 `2106003{vid:0,id:目录位置,num:1}`。网页按该项真实位置提交。 [活动限购](QQHelper_1547_Function_Parity.md#magic-pool-l-guard-shop)
  - 精金活动 `src/jingjinHandle.jsc` 的 SHA-256 为 `e189a4096ee1dcfdc20bd3a6c687634216a6aabdbf948129406684ed262d772b`。`9113` 读活动首页 `2101001`，`3551` 提交每日气韵 `2101010`，确认到账或提示已领后将 `jjget` 保留至次日。`4824` 以 `vt10009/qiyunlibao` 和 `ShowWeiModule.items2` 兑换气韵商品，通过 `2101008{id}` 提交。`6948` 在最后一天 20 点起以 `vt2881/gaojilibao` 和 `items3` 兑换精金，提交 `2101009{id}`。两店的限额取 `limitVip/limitNoVip`，精金店从气韵商品数之后读取。`plugin.jsc` `17142` 注册独立循环，到最后一天 20 点前使用与该时点较近的间隔。 [精金活动对照](QQHelper_1547_Function_Parity.md#magic-pool-l-gold)
  - 仙府密藏 `src/xfmzHandle.jsc` 的 SHA-256 为 `97e4083881657d8d5bd2969964b4f1cede5ebd408ea410b64c2f8e6682a3a581`。`15639` 读取 `2255001`，`16466` 先按 `total/award_N` 发 `2255006{id}`。`5750` 用 `data[5..10]` 和末项的六个领取位，按 `ActivityGemModule.taskTimes` 决定是否发 `2255004{id}`。`13826` 才是付费买宝石 `2255002{id,num:1}`，先核对 `cost` 对应档位和农场晶钻。`9736` 在第一件有已镶宝石的穿戴装备上用 `2010074{gemid,place,eid}` 执行暂卸和原孔复装，`11344` 用 `2010072{id,op:1}` 合成首种库存足够的宝石。`12157` 拆闲置装备，排除 `zxzEquipList[].e`。网页已连通诛仙阵的本账号记录和手填编号。 [仙府密藏对照](QQHelper_1547_Function_Parity.md#magic-pool-l-gem-vault)
  - 诛仙阵 `src/zxzHandle.jsc` 的 SHA-256 为 `5757148f6dbe877d859c64a978999af112875ac2a5f19b7bf577639777456889`。`rule.vue` 第 900、4897 行和 `plugin.jsc` 偏移 `38135` 连接手动记录入口。`zxzHandle.jsc` 偏移 `35356` 调 `getMagicPoolInfo/getEquipInfo` 并在 `36758` 保存 `{i,e,l}`。公共脚本偏移 `13412` 带灵宝槽位表，`23065` 读取守卫和灵宝，`52867` 读取装备。战事主流程在 `17031`，领奖窗口在 `27757`，报名在 `29170`，组队和锁队在 `29494`，装备恢复在 `49791`，按阵法和体力攻打在 `58188`。 [装备快照与战事差异](QQHelper_1547_Function_Parity.md#magic-pool-l-zxz-equipment)
  - 诛仙阵战事读取家族科技字段 `l_53790/l_53791`，按 `commonHandle.jsc` 的 `getFamilyInfo` 分别加 1 和 7。`zxzHandle.jsc` 偏移 `37404` 将开战日期加 7 天后取当日 04:00，`27757` 按 `endTime/userData.giftTs` 决定是否领，确认和 `-105` 同属已处理。`31703` 以指定顺序发 `setteam`，`commonHandle.jsc` 偏移 `40669` 累计真言组战力发 `2010097`。休战公告日期在 `70327` 解析。`plugin.jsc` 偏移 `18415` 登记独立任务，`21270` 实现每日 06:01 唤醒，负返回会移除诛仙阵的两个任务。 [报名、锁队和领奖对照](QQHelper_1547_Function_Parity.md#magic-pool-l-zxz-round)
  - 诛仙阵锁队后的协议证据位于 `zxzHandle.jsc`。偏移 `39890` 的补血流程用贵族等级和体力果库存计算用量，`43226` 提交 `revive{teamindex,cropid,num}`。`54363` 检查中阵资格，`55735` 检查外围次数和最低血量，`56545` 查队伍和阵法等级规则，`58188` 编排默认和超时顺序。`39124` 提交 `battle{lv,zhenfaindex,teamindex}`，用回包的 `xianzhenData` 和 `teamData_N` 更新战事。`commonHandle.jsc` 的 `42539` 读取最高星级言灵并映射到出战队伍，`45160` 读取贵族等级。 [补血与战斗对照](QQHelper_1547_Function_Parity.md#magic-pool-l-zxz-combat)
  - 诛仙阵换装位于 `zxzHandle.jsc` 偏移 `20493`，依次准备初始装扮和各队换装配置。`22916` 通过 `2010105` 保存方案 1、2、3。`43736` 脱装补血用 `2010040{type,op:1,equipindex,heroindex}` 及灵宝方案 3，`45850` 在挑战前穿战斗装备并应用方案 2。`49791` 用 `op:2` 穿回并应用初始灵宝方案，随后比较各槽。`2010106` 切换预设的查询串包含 `presetid/cmd/heroIndex`。本地已接入换装和恢复。 [临时换装与恢复对照](QQHelper_1547_Function_Parity.md#magic-pool-l-zxz-outfits)
  - 诛仙阵面板读取 `zxzHandle.jsc` 偏移 `61832`、`63522` 的个人和全员战报，按 `10700` 起的 `jfdata` 将伤害换算为分数。`65121`、`66577`、`67862` 为族内、个人和家族榜，排序口径分别是 `score`、`physical`、`score`。`69048` 读队伍生命和次数。`rule.vue` 第 840、860 行，以及 `plugin.jsc` 偏移 `34585` 和 `38008` 对应队伍配置加载。原版昵称由 `commonHandle.jsc` 偏移 `20586`、`21165` 查询家族成员并分批解析。 [队伍加载与战报排行](QQHelper_1547_Function_Parity.md#magic-pool-l-zxz-panel)
  - 农场大富翁 `src/dfwHandle.jsc` 的 SHA-256 为 `33d1017b61f69b1f14b16bb9a2c9f6760d90623b51ccf4685cf0147cf03fbe57`。`1937` 依据 `NCDaFuWengModule` 和 `dfwnc_index` 的 `qybuy/qy/round/drawid/dice` 决定动作。`4957` 以 `dfwnc_buy{id:2}` 用气韵购买十枚骰子，`5767` 以 `dfwnc_ex{id}` 兑换已选四圈奖，`5351` 以 `dfwnc_buy{type:1,num:1}` 用晶钻补购一枚骰子。`6283` 中 `dfwnc_play{type:1}` 投五次、`type:0` 投一次。`plugin.jsc` `16715` 注册账号任务，回传 2 秒续查或按 `getSecondTowardTomorrow` 等待次日。 [农场大富翁对照](QQHelper_1547_Function_Parity.md#magic-pool-l-farm-board)
  - 汴梁星聚 `src/blxjHandle.jsc` 的 SHA-256 为 `f723be69942648f29794eb0bf11f9b68598df9524f7810466c1b578a0af33144`。`9432` 读 `ncslqy_index`。`3869` 优先十连，`4237` 按 `reward`、`total`、`totallimit` 从高档到低档发 `ncslqy_cal{id}`。`4950` 检查 `b1/b2` 和 `tool1≥500` 决定两类礼包。`5347` 用活动结束当天 12 点作为 `ncslqy_ex{id}` 的开始时间，按设置内保存的完整目录行顺序选商品，价格与限购由 `shopitems` 读取。`plugin.jsc` `19554` 注册 `blxj_sleep` 的独立任务。 [汴梁星聚对照](QQHelper_1547_Function_Parity.md#magic-pool-l-xingju)
  - 鱼跃龙门 `src/yylmHandle.jsc` 的 SHA-256 为 `9adb9a65052810100db66f00c8465a600b4128e2c7f1274c2b08107d901be152`。`15403` 先读 `2231001`、`2231010`、`2231011` 和 `2231003`，`17551` 按 `2231009.missionCompleteFlag` 的十进制位检查体力果、小摊和施肥任务。`21476` 按历史 `height` 与新增 `jumpHeight` 统计五次达到目标，余力从 `phy` 取得。`10979` 按活动目录 `gift_height` 和 `getDoorGiftFlag` 领取 `2231005{id}`。`plugin.jsc` `15497` 将 `yyld_begin` 的每日时点和 `yyld_sleep` 的巡检间隔挂入账号工作。 [鱼跃龙门对照](QQHelper_1547_Function_Parity.md#magic-pool-l-dragon-gate)
  - 鱼跃龙门互助面板在 `yylmHandle.jsc` 中分别由偏移 `12810`、`13597` 保存两张服务器名单。`5812` 记接受和拒绝，`6944` 保存邀请结果，均使用 `accdata/next_thursday`。`22550` 在读取名单后查昵称，再读跳跃记录。`plugin.jsc` 偏移 `24359` 通过 `getyylmInfo` 读缓存表，队列顺序来自配置。 [互助信息面板](QQHelper_1547_Function_Parity.md#magic-pool-l-dragon-gate-help)
  - 碧落仙境/大富翁/家族战事：`{!nc}cgi_common_activity`（`ncslqy_*`/`dfwnc_*`）、`cgi_farm_family`（`sign/shaketree/task`）、`cgi_farm_family_battle (getgift)`、`cgi_farm_family_xianzhen (getgift)`
- **安全剥离**：彻底移除第三方加密授权模块 `CryptoUtil.js` 与 `yp86wz14487.vicp.fun` 外连，全部请求严格走官方 `*.qq.com`。

### 23/25 `[x]` 魔法池[婷婷]@2.2.0（SHA256 `8e43b83c...`）
- **归属板块**：2.0系统 · 农场 2.0 → 魔法池（[magicPoolFull.ts](file:///c:/workspace/qqhelper/web/backend/src/workers/modules/magicPoolFull.ts)）
- **精确协议**：
  - 探索秘境（`tsmjHandle.js` 反混淆还原）：`{!nc}query { act: 2418001 }`（`flist` `headSum/tail` 编码解码）、`{!nc}exchange { act: 2418005, cmd: 'up', teamid: 101..103, heroindex, pos }`、`{ act: 2418009 }` 锁队、`{ act: 2418003, id: 1|2 }` 地图日奖、`{ act: 2418002, id: 1|2 }` 地图抽奖、`{ act: 2418006/2418007 }` 解锁挑战
  - <a id="shark-magic-expansion-rewards"></a>扩展领奖来自 `src/otherHandle.jsc`，SHA-256 为 `9cc8fe4084d1ad633d188a2803b3fe2d109d97a588d14195738ab5c0cb5f2784`。将其异或 `0x7b` 后以 `autoGetWeek1Gift` 对照字符串表恢复索引。字节 19615/20709 是周礼包 `2141001/2141002`，只在北京时间周一按对应周次设置、第四档元宝门槛、`l_draw` 第 4 位和奖励名称核对后提交 `id=4`。33846–35318 是言灵七日礼 `2313001/2/3`，按 `day`、配置任务和 `status=2` 领取单项，有确认成功才刷新首页并查整日奖励。
  - 37923 的星宫 `2010098` 以魔法首页 `totalStar` 每五颗一档和 `xgaward` 判定。38677/38881 的 `2299001/2299002` 是气韵福袋，检查 `status=0` 和 `expiretime>0`。36314/37005/37424 的玄元写入顺序是日档、周档、上月排名。玄元首页 `2309001` 的时间段及档位取 `UCConfig.json` 的 `ManaPoolXuanYuanRank`，已领状态按 `dayaward/weekaward` 的各十进制位。桌面玄元采用独立入口。
  - 网页现按上述规则执行五项扩展奖励，言灵七日礼的任务存在性取同一配置中的 `ActiveModule.tasks`。确认回包的 `pkg` 记入账号日志，明确拒绝后的其他奖励仍可检查，结果不明时结束本轮。真实账号奖励到账与元宝扣减待联验。 [网页扩展入口](../web/backend/src/workers/modules/magicPoolFull.ts) [奖励配置](../xml/UCConfig.json) [隔离回归](../web/backend/test/magic-pool-daily.test.mjs)
  - 家族战药剂：`{!nc}cgi_farm_family_battle { act: 'applysbottle' }`
- **安全剥离**：彻底移除第三方验证域名 `shark5.cn`，全部请求严格走官方 `*.qq.com`。

### 24/25 `[x]` 农•活动[番茄]@0.0.1（SHA256 `44b5a8b6...`）
- **归属板块**：2.0系统 · 农场 2.0 → 限时活动（[activitiesSuite.ts](file:///c:/workspace/qqhelper/web/backend/src/workers/modules/activitiesSuite.ts)）
- **精确协议**：
  - 完整注册并落地 **110 项**官方活动处理器，涵盖四大分组：
    1. `vip_weekly`：手农星爵 VIP(`cgi_farm_mobile_vip`)、周礼包(`act_ios_weekshop`)、周一翻牌(`act_ios_monday`)、奖励/捕鱼补领(`cgi_farm_buling`)、农牧黄钻日礼、牧场 VIP 日礼与积分(`cgi_pasture_vip`/`cgi_pasture_vip_score`)、月卡等 15 项
    2. `mine_app`：十四日签到(`2319001/2`)、铂金矿洞(`2423001..3`)、黄金矿脉(`2410001/2`)、通行证(`act_ios_passport`)、七日祈愿/星空祈愿/大富翁/新年信(`cgi_common_activity`)、幸运彩币(`act_ios_xyb`)、考古时代(`act_ios_kgsd`)、矿工糖果(`act_ios_kgtg`)、宝石抽奖(`act_ios_bs`) 等 20 项
    3. `farm`：农场月签到/摩天轮/舌尖美食/浮生若梦/鱼跃龙门/全民礼包/放天灯/放烟花/丰收好礼/欢乐福袋/通行证/神兵/深海转转乐/守卫进阶1-3与培养/桃花源/童年/仙皇点将/新春红包/招财猫/7日签到/晶钻秘境/沐光/物华秘辛/言灵抽卡与签到等 39 项
    4. `pasture`：牧场九宫格/月签到/全额返利/精灵宝库与奇幻(`a17/a22`)/精灵奇遇(`a20`)/联欢(`a15`)/收获时光(`a16`)/牧场新春(`a25`)/超级竞速周(`a28`)/天子围猎(`dfwmc`)/御灵领主/花灵秘境/游园寻宝/聚宝盆/周年庆典等 32 项
- `src/activities/Farm30XianHuangDianJiang.jsc` 的 SHA-256 为 `01c410ed0084b7098abb7982fdfb9b3cef806c1f93e92046ceea641d701f9f52`。`2477` 是活动主体，`5790` 写入兑换 `2054003{id}`。`src/activities/_runtime.jsc` `584` 的 `isExchangeTime` 要求游戏时间至少 20 点。源码的独立抽奖和兑换设置、单抽表单、两种道具及 100 次上限已接入互动活动专属流程，现行目录缺少顶层排序键时保留档位顺序。 [两套兑换流程](QQHelper_1547_Function_Parity.md#magic-xianhuang-exchange)
- 「守卫进阶一」`src/activities/Farm30ShouWeiJinJie.jsc` 的 SHA-256 为 `26fbe68724892649257cad73896a5f1aad59940e5687157524f5136fffe1f7e4`。`1223` 确认活动开放后查询 `2101001`，再提交 `2101010`。`2061` 将明确的已领码 `-10` 写入当天的领取缓存。网页与魔法池 L 共用每日记录，活动入口执行每日任务。 [精金活动对照](QQHelper_1547_Function_Parity.md#magic-pool-l-gold)
- 「鱼跃龙门」`src/activities/ActivityYuYueLongMen.jsc` 的 SHA-256 为 `e95cf2e8c3207b40a0979c1d9e21186557567ab05e83a16b3b4ec26d35543682`。`4632` 从北京时间 10 点起派发，先读取 `2231001`、`2231011`、`2231010`，按确认的 `phy` 跳跃，最多 100 次。`2231002` 返回 `-102` 后跳过互助并检查领奖。助力使用 `2231013{frienduin,apply:1 或 2}`，已领取的高度档位及排行标记不再提交。 [鱼跃龙门对照](QQHelper_1547_Function_Parity.md#magic-pool-l-dragon-gate)
- **完整规则落地**：按域分组巡检（`claim_nc`/`claim_mc`/`claim_vip`/`claim_weekly`/`claim_mine_act`/`run`），严格尊重自动抽奖 (`activityAutoLottery`) 与自动兑换 (`activityAutoExchange`) 开关。

### 25/25 `[x]` 活动[戒]@2.7.1（SHA256 `2acfef8e...`）
- **归属板块**：2.0系统 · 农场 2.0 → 限时活动（[activitiesExt.ts](file:///c:/workspace/qqhelper/web/backend/src/workers/modules/activitiesExt.ts)）
- **精确协议**：
  - 星聚汴梁 `src/Farm30XingJuBianLiang.jsc` 的 SHA-256 为 `9b24e4ad517decc5c0f99dfd6351d1b5670eab737e9ee2e92cae531169592c8e`。`3058` 先查首页及礼包，再用 `ncslqy_draw{type:1}` 最多抽 100 次。`5622` 的累抽分支误用剩余券 `tool` 检查目录阈值，网页按魔法池 L 证实的 `total/totallimit` 校正，保留从低档到高档的顺序。`6259` 判断最后一天，`utils.jsc` `571` 要求北京时间 20 点后，`7392` 才提交 `ncslqy_ex{id}`。该入口按目录找第一项符合积分与限购的商品。 [两套入口对照](QQHelper_1547_Function_Parity.md#magic-pool-l-xingju)
  - 魔法池周期任务活动（`FarmMoFaChi.js`）：`{!nc}query { act: 2245001, appid: 353 }` + 精确 `gift_limit (l1..l52)` 任务领奖 `{!nc}exchange { act: 2245002, id: completeTimes + i * 10 }` + `[4, 8, 12]` 位掩码阶段领奖 `{!nc}exchange { act: 2245003, id: i + 1 }`
- **完整规则落地**：补齐相对 `农•活动` 的全部增量活动处理器并挂载至原生限时活动中心，无任何第三方外部依赖。

