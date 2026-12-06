# 25 个鲨鱼插件全量 REA 逆向与原生板块融合总台账

> 原则：
> 1. 全部 25 个 `.spz` 插件均通过 REA (`inspect_artifact`) + QuickJS-ng (`BC_VERSION 0x13`, `^ 0x7B`) 字节级源码还原（439/439 字节精确，6,550 个函数源码完整提取）+ `shark.json5` / `rule.vue` / `panel.vue` 完整对照。
> 2. **严格忠实原插件逻辑，不编造额外逻辑、不偷工减料**；仅安全剥离非官方第三方外连域名（如授权/遥测域名），所有网络请求严格走官方 `*.qq.com` HTTPS CGI。
> 3. **彻底去插件化**：全部功能直接融入 `web/` 对应原生板块与原生设置页签，不保留插件壳。
> 4. **完成一项、标记一项 `[x]`、验证编译通过、单独 `git commit` 一次**。

## 总体进度（25 / 25）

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
| 18 | `[x]` | 农•时光[番茄]@0.0.1 | 农场 1.0（时光/庭院/节气控分/偷种） | `modules/timeFarmSuite.ts` | `d07bd17` |
| 19 | `[x]` | 农场助手[毛巴马]@0.7.5 | 农场 1.0（日常/VIP花园/小仙/好友/收获前施肥） | `modules/farmHelperSuite.ts` | `881719a` |
| 20 | `[x]` | 农•功能[番茄]@0.0.1 | 农场 1.0 & 2.0（运输机/精华/蜂巢/小摊/加工坊/许愿树/鱼塘/兑换） | `modules/farmFuncSuite.ts` | `7b5fe96` |
| 21 | `[x]` | 矿山[养鲨鱼的高哥]@0.27.1 | 2.0系统 · 农场 2.0 → 矿山 | `modules/mineSuite.ts` | `9e62700` |
| 22 | `[x]` | 魔法池L[王叔]@1.7.6 | 2.0系统 · 农场 2.0 → 魔法池 | `modules/magicPoolL.ts` | `d0b5a03` |
| 23 | `[x]` | 魔法池[婷婷]@2.2.0 | 2.0系统 · 农场 2.0 → 魔法池 | `modules/magicPoolFull.ts` | `13e4d43` |
| 24 | `[x]` | 农•活动[番茄]@0.0.1 | 2.0系统 · 农场 2.0 → 限时活动 | `modules/activitiesSuite.ts` | `4652f20` |
| 25 | `[x]` | 活动[戒]@2.7.1 | 2.0系统 · 农场 2.0 → 限时活动 | `modules/activitiesExt.ts` | `rea-25/25` |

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

### 18/25 `[x]` 农•时光[番茄]@0.0.1
- **归属板块**：农场 1.0（[timeFarmSuite.ts](file:///c:/workspace/qqhelper/web/backend/src/workers/modules/timeFarmSuite.ts)）
- **精确协议**：
  - 时光农地：`{!nc}cgi_farm_time_space`（`opt=0` 主页 / `opt=2` 收获 / `opt=3` 铲除 / `opt=1` 播种 / `opt=14` 买种 / `opt=6` 每日任务领奖 / `opt=5` 商店买糯米 / `opt=7` 卖糯米）、`{!nc}cgi_farm_opt`（时光浇水/除草/除虫）
  - 时光庭院：`{!nc}cgi_farm_time_yard`（`opt=0` 主页 / `opt=6` 访客订单任务 / `opt=1` 供奉 / `opt=4` 领取体力/礼盒）
  - 节气控分与偷种：`{!nc}cgi_farm_seedhb`（`act=9` 查本期节气与积分 / `act=1` 领日常任务 / `act=2` 控分 A/B/C 档提交订单）、`{!nc}cgi_farm_steal_v2`（偷取好友节气种子）
- **完整规则落地**：时光农地自动收获/翻地/买种/播种/任务/卖糯米、时光庭院自动供奉与访客订单处理、节气活动 A/B/C 三档自动控分交单、好友节气种子偷取。

### 19/25 `[x]` 农场助手[毛巴马]@0.7.5（SHA256 `22bf0251...`）
- **归属板块**：农场 1.0（[farmHelperSuite.ts](file:///c:/workspace/qqhelper/web/backend/src/workers/modules/farmHelperSuite.ts)）
- **精确协议**：
  - 农场日常：`{!nc}cgi_farm_judge_score_index` / `cgi_farm_judge_score_draw`、`{!nc}query?act=1067001` & `exchange?act=1067002/1067003`（红/黄营养液 30-bit 位掩码任务与免费买）、`{!nc}cgi_farm_money_coupon_change`、`{!ncf}cgi_farm_tool_vip`（VIP 领普肥）、`{!ncf}cgi_farm_gettools` / `cgi_farm_buy_tools`
  - 升级/刷经验/VIP地：`{!ncf}cgi_farm_reclaimpay/reclaim/upgrade/upgrade_black/upgrade_gold_land/upgrade_zi/upgrade_lan/upgrade_newblack`、牧草(`cId=40`)循环种铲刷经验、`{!nc}query?act=2033006` + `exchange?act=2033002/2033004/2033005/2033008`
  - VIP 花园迷人藤：`{!nc}cgi_vip_land`（`index/lvup/show/harvest/sale/buy/plant/buytool/rs`）与精确 `getLvUpNeed` 公式
  - 好友三模式扫描：`{!nc}cgi_farm_getFriendList` + `cgi_farm_getstatus_filter (cmd=3)` + `cgi_farm_index` + `cgi_farm_opt (spraying/clearWeed/water)`
  - 小仙与节气补全：`{!nc}cgi_farm_sx_get_money` / `cgi_farm_sx_dedicate_list` / `cgi_farm_sx_dedicate` / `cgi_farm_friend (act=s/invit/del)`、`{!nc}cgi_farm_seedhb (act=18/5/7)`
- **完整规则落地**：农场评级/营养液/金币换券/VIP领肥/点券买高速肥、六阶土地升级、牧草刷经验、VIP普通地与迷人藤花园全自动、好友三模式扫描除虫草浇水、四小仙供奉/功德簿/推荐加友、节气积分/技能/阳光兑换。

### 20/25 `[x]` 农•功能[番茄]@0.0.1（SHA256 `d63e4a25...`）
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
- **完整规则落地**：十大农场扩展功能全原生接入，含钻石订单优先与 3 天自动刷新、珍珠蚌喂食治病升级、鱼苗碎片合成、贝壳兑换、铜银金福袋及多选包裹自动开启。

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
  - 寻宝阁/精进/星海对决/仙府魔阵/云游灵脉/至臻之路/杂项：`{!nc}query/exchange`（`2259001..3`、`2242001..3`、`2313001..3`、`2302001..2`、`2101001/8`、`2054001/2`、`2255001/2`、`2231001/2`、`__gact 1014001/2`、`magicexchange 2010023`）
  - 碧落仙境/大富翁/家族战事：`{!nc}cgi_common_activity`（`ncslqy_*`/`dfwnc_*`）、`cgi_farm_family`（`sign/shaketree/task`）、`cgi_farm_family_battle (getgift)`、`cgi_farm_family_xianzhen (getgift)`
- **安全剥离**：彻底移除第三方加密授权模块 `CryptoUtil.js` 与 `yp86wz14487.vicp.fun` 外连，全部请求严格走官方 `*.qq.com`。

### 23/25 `[x]` 魔法池[婷婷]@2.2.0（SHA256 `8e43b83c...`）
- **归属板块**：2.0系统 · 农场 2.0 → 魔法池（[magicPoolFull.ts](file:///c:/workspace/qqhelper/web/backend/src/workers/modules/magicPoolFull.ts)）
- **精确协议**：
  - 探索秘境（`tsmjHandle.js` 反混淆还原）：`{!nc}query { act: 2418001 }`（`flist` `headSum/tail` 编码解码）、`{!nc}exchange { act: 2418005, cmd: 'up', teamid: 101..103, heroindex, pos }`、`{ act: 2418009 }` 锁队、`{ act: 2418003, id: 1|2 }` 地图日奖、`{ act: 2418002, id: 1|2 }` 地图抽奖、`{ act: 2418006/2418007 }` 解锁挑战
  - 周礼包/言灵七日礼/星宫玄元排行：`{!nc}query/exchange`（`2141001/2141002`、`2299001/2299002`、`2309002/2309003/2309004`）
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
- **完整规则落地**：按域分组巡检（`claim_nc`/`claim_mc`/`claim_vip`/`claim_weekly`/`claim_mine_act`/`run`），严格尊重自动抽奖 (`activityAutoLottery`) 与自动兑换 (`activityAutoExchange`) 开关。

### 25/25 `[x]` 活动[戒]@2.7.1（SHA256 `2acfef8e...`）
- **归属板块**：2.0系统 · 农场 2.0 → 限时活动（[activitiesExt.ts](file:///c:/workspace/qqhelper/web/backend/src/workers/modules/activitiesExt.ts)）
- **精确协议**：
  - 星聚汴梁 / 农神灵韵（`Farm30XingJuBianLiang.js`）：`{!nc}cgi_common_activity`（`ncslqy_index` / `ncslqy_buy id=1` / `ncslqy_draw` / `ncslqy_cal id=1..6` / `ncslqy_ex`, `platform: 14`）
  - 魔法池周期任务活动（`FarmMoFaChi.js`）：`{!nc}query { act: 2245001, appid: 353 }` + 精确 `gift_limit (l1..l52)` 任务领奖 `{!nc}exchange { act: 2245002, id: completeTimes + i * 10 }` + `[4, 8, 12]` 位掩码阶段领奖 `{!nc}exchange { act: 2245003, id: i + 1 }`
- **完整规则落地**：补齐相对 `农•活动` 的全部增量活动处理器并挂载至原生限时活动中心，无任何第三方外部依赖。

