# QQ农牧助手（QQHelper_1547.exe）+ 25 鲨鱼插件 1:1 完整 REA 逆向总台账

> 历史记录。当前 QQHelper 功能与验收状态见[功能核对](QQHelper_1547_Function_Parity.md)，逐控件原版数据见 [DFM 清单](QQHelper_1547_UI_Inventory.md)，逐动作本地调用见[动作调用核对](QQHelper_1547_Action_Audit.md)。

> 生成时间：2026-12-06 | 逆向引擎：REA 7.0.0（Ghidra 12.2）+ Delphi VMT/RTTI/TPF0 全量解析 + QuickJS (`^ 0x7B`) 字节码源码还原
> 目标：在 `web/`（Web + Docker）上实现 **QQHelper_1547.exe 主程序 1:1 复刻 + 25 个鲨鱼插件全功能 1:1 复刻**。

---

## 一、核心 REA 发现与关键 1:1 缺陷清单（必改 P0）

| # | 模块 | 原软件真实逻辑（代码级证据） | 当前 `web/` 现状与 Bug | 严重度 |
|---|---|---|---|---|
| P0-1 | 签名算法 `farmKey` / `farmKey2` | `0x6cdcd0` / `0x6d8f54`：`Delete(salt, 1, farmTime mod 10)` 后 `MD5(IntToStr(farmTime) + salt)`；`NCKey`/`NCKey2` 动态切片 | `web/backend/src/qq/session.ts` 遗漏 `salt.slice(farmTime % 10)`，导致 90% 非 0 时间戳请求签名校验失败 | 🔴 致命 |
| P0-2 | NC URL `g_tk` 追加与协议升级 | `0x6ceeb8`：所有 NC 请求自动替换 `http://`→`https://`，并自动追加 `?g_tk=` / `&g_tk=` | `web/backend/src/qq/cgi.ts` 未自动附加 `g_tk`，且大量接口仍混用错误 host 或缺参 | 🔴 致命 |
| P0-3 | CGI 字段名错误 | `0x6cffe8` & `0x6e0d04`：如 `BuySeed` 为 `cId`/`number`、`LockCrop` 为 `place`/`crop`/`locktype=1`、`HarvestA` 为 `serial=-1&serialIndex=1&harvesttype=2&version=1`、`HarvestP` 为 `type=-1&harvesttype=1&version=1` | `cgi.ts` 中 `buySeed` 误发 `seedId`/`num`、`setLock` 误发 `kind`/`ids` 等多处字段名与原软件不一致 | 🔴 致命 |
| P0-4 | HTTP 调度器重试/防封/限速/重登 | `0x6ebda4`（NC）& `0x69a0c4`（MC）：超时/`-10000` 最多重试 4 次（间隔 1000ms）；同动作间隔 1000ms、不同动作随机 1000~2000ms；3 次警告暂停 180s；解析 `direction` 中 `yyyy-mm-dd HH:MM:SS` 自动休眠至解封；5 次 `NoLogin` 触发全局重登重放；`ErrNotFriend` 标记好友跳过；`serverTime.time` 校时 | `cgi.ts` 无重试、无随机防封节拍、无解封时间解析、无 3 次 180s 熔断、无 5 次容错 | 🔴 高 |
| P0-5 | 扫码登录参数 | `0x6c9584`：`ptqrshow`/`ptqrlogin` 使用 `appid=716027609&daid=383&pt_3rd_aid=101880988`，`js_ver=23111510`；密码登录走 `appid=549000912` + `cap_union_prehandle`/`new_show`/`new_verify` | `session.ts` 使用 `daid=381` 且无完整密码+验证码链路 | 🟠 中高 |
| P0-6 | 362 个主程序接口覆盖率仅 31% | `TNCActionType` **267 项** + `TMCActionType` **95 项** = **362 动作**（370 独立 URL） | 现有 `web/backend` 仅覆盖 **113 / 370（31%）**，257 个接口缺失 | 🔴 高 |
| P0-7 | 463 项 DFM 设置项大量缺失/改名 | `TNCOptionForm` **26 页签 355 控件** + `TMCOptionForm` **9 页签 108 控件** = **463 控件** | `config.ts` / `settingsSchema.ts` 仅覆写了一小部分基础开关，大量 2.0/家族/深海/时光/魔法池/小摊/节气/加工坊/大厅/大树/精灵/科研/出售规则选项缺失 | 🔴 高 |
| P0-8 | 25 个鲨鱼插件完全未落地 | 25 个 `.spz` 插件全部破解（QuickJS `^ 0x7B` + 原始 JS 源码 + `rule.vue`/`panel.vue`），含矿山/宝石/守卫装备/梦幻竞技场/老农梦境/灵宝/牧野争霸/神兽/言灵/精灵合集/111 活动等 | `web/backend/src/shark/catalog.ts` 目前是空的 `SHARK_PLUGINS = []`，且无插件规则持久化与执行引擎 | 🔴 高 |
| P0-9 | 外部风险接口安全隔离 | `魔法池L[王叔]@1.7.6` 含第三方外连 `yp86wz14487.vicp.fun/api/{check,encrypt}`，`魔法池[婷婷]@2.2.0` 含 `shark5.cn` 授权检测 | 复刻时必须去除第三方授权/遥测外连，仅保留纯本地逻辑 + 官方 `*.qq.com` 接口 | 🟠 安全 |

---

## 二、QQHelper_1547.exe 端点覆盖率总览（按 24 个子系统）

| 子系统 | 现有实现 | 原程序总数 | 覆盖率 | 复查状态 |
|---|---:|---:|---:|---|
| `ranch_core` | 20 | 44 | 45% | ⬜ 待 1:1 复查 |
| `farm_core` | 34 | 42 | 81% | ⬜ 待 1:1 复查 |
| `magic_pool_arena_tower` | 3 | 32 | 9% | ⬜ 待 1:1 复查 |
| `fish_pond` | 16 | 29 | 55% | ⬜ 待 1:1 复查 |
| `farm_activities_exchange` | 0 | 27 | 0% | ⬜ 待 1:1 复查 |
| `time_farm` | 5 | 24 | 21% | ⬜ 待 1:1 复查 |
| `farm_daily_events` | 1 | 22 | 5% | ⬜ 待 1:1 复查 |
| `family` | 4 | 19 | 21% | ⬜ 待 1:1 复查 |
| `deep_sea` | 5 | 15 | 33% | ⬜ 待 1:1 复查 |
| `auth_login` | 0 | 14 | 0% | ⬜ 待 1:1 复查 |
| `ranch_birds` | 4 | 11 | 36% | ⬜ 待 1:1 复查 |
| `xiaotan` | 1 | 11 | 9% | ⬜ 待 1:1 复查 |
| `vip_gift_ams` | 0 | 11 | 0% | ⬜ 待 1:1 复查 |
| `seedhb_redpacket_vip` | 0 | 10 | 0% | ⬜ 待 1:1 复查 |
| `workshop` | 2 | 10 | 20% | ⬜ 待 1:1 复查 |
| `ranch_high_animals` | 3 | 7 | 43% | ⬜ 待 1:1 复查 |
| `ranch_sprites` | 4 | 7 | 57% | ⬜ 待 1:1 复查 |
| `wish_tree` | 2 | 7 | 29% | ⬜ 待 1:1 复查 |
| `hive` | 3 | 7 | 43% | ⬜ 待 1:1 复查 |
| `gamedata_xml` | 0 | 6 | 0% | ⬜ 待 1:1 复查 |
| `essence` | 4 | 5 | 80% | ⬜ 待 1:1 复查 |
| `friends` | 0 | 5 | 0% | ⬜ 待 1:1 复查 |
| `orders` | 2 | 4 | 50% | ⬜ 待 1:1 复查 |
| `ranch_research` | 0 | 1 | 0% | ⬜ 待 1:1 复查 |
| **合计** | **113** | **370** | **31%** | ⬜ |

---

## 三、QQHelper_1547.exe 完整 362 动作枚举总表（Delphi RTTI 原名）

### 3.1 农场 `TNCActionType`（267 项，`0x6cb358`）

| ID | 枚举名 | URL | 关键 POST 参数（`0x6cffe8`） |
|---:|---|---|---|
| 0 | `GetMyFarm` | `http://nc.%s.qq.com/cgi-bin/cgi_farm_index?mod=user&act=run` | `0, uIdx, uinY, uIdx=, uinY=, flag, 1, ownerId` |
| 1 | `BuySeed` | `http://farm.%s.qq.com/cgi-bin/cgi_farm_buyseed?mod=repertory&act=buySeed` | `cId, number` |
| 2 | `Planting` | `http://nc.%s.qq.com/cgi-bin/cgi_farm_plant?mod=farmlandstatus&act=planting` | `cId, ownerId, fName, tName, __gact, 1007002` |
| 3 | `Scarify` | `http://nc.%s.qq.com/cgi-bin/cgi_farm_plant?mod=farmlandstatus&act=scarify` | `cropStatus, ownerId, fName, tName` |
| 4 | `Harvest` | `http://nc.%s.qq.com/cgi-bin/cgi_farm_plant?mod=farmlandstatus&act=harvest` | `ownerId, fName, tName` |
| 5 | `GetFriend` | `http://nc.%s.qq.com/cgi-bin/cgi_farm_getFriendList?mod=friend` | — |
| 6 | `SetOutPut` | `http://nc.%s.qq.com/cgi-bin/cgi_farm_plant?mod=farmlandstatus&act=getOutput` | — |
| 7 | `PlantingVIP` | `http://nc.qzone.qq.com/cgi-bin/exchange?act=2033002` | `crop_id, place, landid` |
| 8 | `OpenVIPLand` | `http://nc.qzone.qq.com/cgi-bin/exchange?act=2033003` | `id` |
| 9 | `HarvestVIP` | `http://nc.qzone.qq.com/cgi-bin/exchange?act=2033004` | — |
| 10 | `ScarifyVIP` | `http://nc.qzone.qq.com/cgi-bin/exchange?act=2033005` | `place, id` |
| 11 | `SetVIPOutPut` | `http://nc.qzone.qq.com/cgi-bin/query?act=2033006` | — |
| 12 | `GetHelp` | *(动态/子函数注册)* | `friend_uids, friend_uins, cmd, 1, op` |
| 13 | `GetStorage` | `http://nc.%s.qq.com/cgi-bin/cgi_farm_getusercrop?f=1` | `1, buyway` |
| 14 | `GetYTool` | `https://farm.qzone.qq.com/cgi-bin/cgi_farm_tool_vip` | `buytype, itemId, 1, pays, 3, itemNum` |
| 15 | `NCCheckSG` | `http://nc.%s.qq.com/cgi-bin/cgi_farm_sx_dedicate_list` | `f, 2` |
| 16 | `NCDoSG` | `http://nc.%s.qq.com/cgi-bin/cgi_farm_sx_dedicate` | — |
| 17 | `NCGetSXMoney` | `http://nc.qzone.qq.com/cgi-bin/cgi_farm_sx_get_money` | — |
| 18 | `LockCrop` | *(动态/子函数注册)* | `place, crop, locktype, 1` |
| 19 | `NCMussleTool` | `http://nc.qzone.qq.com/cgi-bin/cgi_farm_get_virtualtools` | — |
| 20 | `NCMussleGift` | `http://nc.qzone.qq.com/cgi-bin/cgi_fish_piece?act=exchange` | `id` |
| 21 | `NCMussleRef` | `http://nc.qzone.qq.com/cgi-bin/cgi_fish_piece?act=ref` | — |
| 22 | `GetBag` | `http://farm.%s.qq.com/cgi-bin/cgi_farm_seed_list` | — |
| 23 | `GetDQSeed` | *(动态/子函数注册)* | — |
| 24 | `Scrounge` | *(动态/子函数注册)* | — |
| 25 | `ClearWeed` | `http://nc.%s.qq.com/cgi-bin/cgi_farm_opt?mod=farmlandstatus&act=clearWeed` | — |
| 26 | `Spraying` | *(动态/子函数注册)* | — |
| 27 | `Water` | *(动态/子函数注册)* | — |
| 28 | `VIP` | `http://farm.qzone.qq.com/cgi-bin/cgi_farm_getpackage` | `uinX=` |
| 29 | `NewVIP` | `http://nc.qzone.qq.com/cgi-bin/cgi_farm_vip?act=get` | `uinX=, id` |
| 30 | `SaleSeed` | `http://farm.%s.qq.com/cgi-bin/cgi_farm_seed_sell` | `number, cId, onlineTime, 0, place, cIds` |
| 31 | `SaleCrop` | `http://nc.%s.qq.com/cgi-bin/cgi_farm_sale?mod=repertory&act=sale` | `number, cId, onlineTime, 0, buyway, 1` |
| 32 | `NCFishHistory` | `http://nc.qzone.qq.com/cgi-bin/cgi_fish_history_list?type=2` | — |
| 33 | `NCFishGetBookGift` | `http://nc.qzone.qq.com/cgi-bin/cgi_fish_piece` | `series, type, id` |
| 34 | `NCAcceptTask` | `http://farm.qzone.qq.com/cgi-bin/cgi_farm_task_accept?mod=task&act=accept` | — |
| 35 | `NCUpdateTask` | `http://farm.qzone.qq.com/cgi-bin/cgi_farm_task_update?mod=task&act=update` | — |
| 36 | `SaleAll` | `http://nc.%s.qq.com/cgi-bin/cgi_farm_saleall?mod=repertory&act=saleAll` | `place, cIds, onelineTime, 0` |
| 37 | `OpenLand` | `http://farm.%s.qq.com/cgi-bin/cgi_farm_reclaim?mod=user&act=reclaim` | — |
| 38 | `CheckNewLand` | `http://farm.%s.qq.com/cgi-bin/cgi_farm_reclaimpay?mod=user&act=reclaimPay` | — |
| 39 | `CheckNewRedLand` | `http://farm.%s.qq.com/cgi-bin/cgi_farm_upgrade` | — |
| 40 | `OpenRedLand` | `http://farm.%s.qq.com/cgi-bin/cgi_farm_upgrade` | `confirm, 1` |
| 41 | `NCItems` | *(动态/子函数注册)* | — |
| 42 | `MyItems` | `http://farm.qzone.qq.com/cgi-bin/cgi_farm_show_useritems?mod=item&act=getUserItems` | — |
| 43 | `NCBuyItem` | *(动态/子函数注册)* | `itemId` |
| 44 | `LockFish` | *(动态/子函数注册)* | `place, flag, fId` |
| 45 | `NCSendGifts` | *(动态/子函数注册)* | `appid, 353, freegift_id, uinX, friends, uin, cb, 1` |
| 46 | `NCScore` | `http://nc.qzone.qq.com/cgi-bin/cgi_farm_judge_score_index` | — |
| 47 | `NCScoreDraw` | `http://nc.qzone.qq.com/cgi-bin/cgi_farm_judge_score_draw` | — |
| 48 | `NCGetBooksGift` | `http://nc.qzone.qq.com/cgi-bin/cgi_farm_bookgift_accept` | `platform, 1, id, L莑, g_tk` |
| 49 | `NCCheckBooksList` | `http://nc.qzone.qq.com/cgi-bin/cgi_farm_bookgift_list` | — |
| 50 | `NCComeBack` | `http://nc.qzone.qq.com/cgi-bin/cgi_farm_comeback_gift` | — |
| 51 | `NCTaskCommit` | 启动映射按名称查询，条目未证实 | `params, 1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20` |
| 52 | `NCNewAndroid` | `http://nc.qzone.qq.com/cgi-bin/cgi_farm_ios_zhuanpan_gift` | `market, 1, appid, 353, version, 3.0.0, platform, 14` |
| 53 | `NCNewAndroidHome` | `http://nc.qzone.qq.com/cgi-bin/cgi_farm_ios_zhuanpan_index` | `market, 1, appid, 353, version, 3.0.0, platform, 14` |
| 54 | `BeforeSign` | `http://nc.qzone.qq.com/cgi-bin/cgi_farm_login_home` | `v, 1` |
| 55 | `NCMyHistory` | `http://farm.qzone.qq.com/cgi-bin/cgi_farm_getallinfo?mod=chat&act=getAllInfo` | `platform, 1, flag, 8, L莑, g_tk, uId` |
| 56 | `NCBag` | `http://farm.%s.qq.com/cgi-bin/cgi_farm_getuserseed?mod=repertory&act=getUserSeed` | — |
| 57 | `NCFullBag` | *(动态/子函数注册)* | `id` |
| 58 | `NCRecvNewGifts` | `https://hydra.qzone.qq.com/cgi-bin/freegift/freegift_take` | `uin, appid, 353, action, id_list, cb, 1` |
| 59 | `NCBuLing` | *(动态/子函数注册)* | `id` |
| 60 | `NCBuLingExchangeHome` | `https://nc.qzone.qq.com/cgi-bin/cgi_farm_buling?act=shopIndex` | — |
| 61 | `NCBuLingExchange` | `https://nc.qzone.qq.com/cgi-bin/cgi_farm_buling?act=shopEx` | `id` |
| 62 | `NCTimeTaskCancel` | `https://nc.qzone.qq.com/cgi-bin/cgi_farm_time_yard?act=giveup` | `npcid, roomid` |
| 63 | `NCTimeTaskCommit` | `https://nc.qzone.qq.com/cgi-bin/cgi_farm_time_yard?act=accept` | `npcid, roomid` |
| 64 | `NCTimeYardHome` | `https://nc.qzone.qq.com/cgi-bin/cgi_farm_time_yard?act=index` | — |
| 65 | `NCTimeYardTaskHome` | `https://nc.qzone.qq.com/cgi-bin/cgi_farm_time_yard?act=taskindex` | — |
| 66 | `NCTimeRoomMoney` | `https://nc.qzone.qq.com/cgi-bin/cgi_farm_time_yard?act=roommoney` | `roomid` |
| 67 | `NCTimeExCrop` | `https://nc.qzone.qq.com/cgi-bin/cgi_farm_time_yard?act=excrop` | `itemid` |
| 68 | `NCTimeTalk` | `https://nc.qzone.qq.com/cgi-bin/cgi_farm_time_yard?act=talk` | `npcid, roomid` |
| 69 | `NCTimeXTUp` | `https://nc.qzone.qq.com/cgi-bin/cgi_farm_time_yard?act=xiaotan` | `xtid, itemid, itemnum, needtype, type, 1` |
| 70 | `NCTimeXTDown` | `https://nc.qzone.qq.com/cgi-bin/cgi_farm_time_yard?act=xiaotan` | `xtid, type, 2` |
| 71 | `NCTimeNPCGift` | `https://nc.qzone.qq.com/cgi-bin/cgi_farm_time_yard?act=gift` | `npcid, itemid` |
| 72 | `NCTimeNPCFavorGift` | `https://nc.qzone.qq.com/cgi-bin/cgi_farm_time_yard?act=drawfavor` | `npcid, giftid` |
| 73 | `NCTimeFreeSilver` | `https://nc.qzone.qq.com/cgi-bin/cgi_farm_time_yard?act=drawsilver` | `type, 2` |
| 74 | `NCTimeOnceDraw` | `https://nc.qzone.qq.com/cgi-bin/cgi_farm_time_yard?act=drawonce` | — |
| 75 | `NCWeeklyGift` | `https://nc.qzone.qq.com/cgi-bin/cgi_multipkg?act=ex` | `place, key` |
| 76 | `NCFreeZhuZao` | `https://nc.qzone.qq.com/cgi-bin/exchange?act=2291003` | `num` |
| 77 | `NCGetTimeFarm` | `https://nc.%s.qq.com/cgi-bin/cgi_farm_time_space?act=index` | — |
| 78 | `NCCheckTimeSeed` | `https://nc.%s.qq.com/cgi-bin/query?act=2280001` | `shopid` |
| 79 | `NCTimeHarvest` | `https://nc.%s.qq.com/cgi-bin/cgi_farm_time_space?act=batchharvest` | — |
| 80 | `NCTimeDig` | `https://nc.%s.qq.com/cgi-bin/cgi_farm_time_space?act=dig` | `landid` |
| 81 | `NCTimeDigAll` | `https://nc.%s.qq.com/cgi-bin/cgi_farm_time_space?act=batchdig` | — |
| 82 | `NCTimePlant` | `https://nc.%s.qq.com/cgi-bin/cgi_farm_time_space?act=plant` | `landid, cropid` |
| 83 | `NCTimeOpenLand` | `https://nc.%s.qq.com/cgi-bin/cgi_farm_time_space?act=newland` | `appid, 353` |
| 84 | `NCTimeSellCrop` | `https://nc.%s.qq.com/cgi-bin/cgi_farm_time_space?act=sell` | `appid, 353, cropid, type, num` |
| 85 | `NCTimeBuySeed` | `https://nc.%s.qq.com/cgi-bin/exchange?act=2280002` | `appid, 353, shopid, buyid, buycount` |
| 86 | `NCTimeGetTaskGift` | `https://nc.%s.qq.com/cgi-bin/cgi_farm_time_space?act=gettaskaward` | `appid, 353, taskid` |
| 87 | `NCTimeUseTool` | `https://nc.%s.qq.com/cgi-bin/cgi_farm_time_space?act=fertilize` | `appid, 353, toolid, landid` |
| 88 | `NCTimeAnswerNPC` | `https://nc.%s.qq.com/cgi-bin/exchange?act=2268002` | `appid=353`, `opt` |
| 89 | `NCTimeAskNPC` | `https://nc.%s.qq.com/cgi-bin/query?act=2268001` | `appid, 353` |
| 90 | `NCTimeUpgradeCheck` | `https://nc.qzone.qq.com/cgi-bin/cgi_farm_time_space?act=landupcond` | — |
| 91 | `NCTimeUpgrade` | `https://nc.qzone.qq.com/cgi-bin/cgi_farm_time_space?act=landup` | `target` |
| 92 | `NCInvitList` | `http://nc.qzone.qq.com/cgi-bin/cgi_farm_friend?act=invitlist` | — |
| 93 | `NCAcceptFri` | `http://nc.qzone.qq.com/cgi-bin/cgi_farm_friend?act=accept&id=2` | `fuin, t` |
| 94 | `NCDelFri` | *(动态/子函数注册)* | `fuin` |
| 95 | `NCAddFri` | `http://nc.qzone.qq.com/cgi-bin/cgi_farm_friend?act=invit` | `fuin` |
| 96 | `NCQTHome` | `http://nc.qzone.qq.com/cgi-bin/query?act=2110001` | `id, uin` |
| 97 | `NCQTGetOil` | `http://nc.qzone.qq.com/cgi-bin/exchange?act=2110007&cmd=draw` | `id` |
| 98 | `NCQTCallBack` | *(动态/子函数注册)* | `index` |
| 99 | `NCQTHarvest` | *(动态/子函数注册)* | `index` |
| 100 | `NCQTGo` | *(动态/子函数注册)* | `index, areaid` |
| 101 | `NCQTOilRef` | `http://nc.qzone.qq.com/cgi-bin/exchange?act=2110007&cmd=ref` | — |
| 102 | `NCQTOrderHome` | `http://nc.qzone.qq.com/cgi-bin/exchange?act=2110008&cmd=index` | — |
| 103 | `NCQTOrderCommit` | *(动态/子函数注册)* | `id` |
| 104 | `NCQTOrderRefresh` | *(动态/子函数注册)* | `id` |
| 105 | `NCQTUnlockArea` | *(动态/子函数注册)* | — |
| 106 | `NCQTUnlockQT` | `http://nc.qzone.qq.com/cgi-bin/exchange?act=2110002` | — |
| 107 | `NCQTUnlockOrder` | `http://nc.qzone.qq.com/cgi-bin/exchange?act=2110008&cmd=unlock` | — |
| 108 | `NCQTShopHome` | `http://nc.qzone.qq.com/cgi-bin/query?act=2110010` | — |
| 109 | `NCQTShopBuy` | `http://nc.qzone.qq.com/cgi-bin/exchange?act=2110012` | `id` |
| 110 | `NCQTLevelUpQT` | *(动态/子函数注册)* | `num, 1, index, id` |
| 111 | `NCQTPlusDeep` | *(动态/子函数注册)* | `type, 5, index` |
| 112 | `NCMPHome` | `http://nc.qzone.qq.com/cgi-bin/magicexchange?act=2010013` | `id` |
| 113 | `NCMPHarvest` | `http://nc.qzone.qq.com/cgi-bin/magicexchange?act=2010003` | — |
| 114 | `NCMPPickUp` | `http://nc.qzone.qq.com/cgi-bin/magicexchange?act=2010010` | `key, ty` |
| 115 | `NCMPPlant` | `http://nc.qzone.qq.com/cgi-bin/magicexchange?act=2010002` | `type, 1, 2, landid, crop_id` |
| 116 | `NCMPAddFood` | `http://nc.qzone.qq.com/cgi-bin/magicexchange?act=2010007` | `index, id, num` |
| 117 | `NCMPOpenLand` | `http://nc.qzone.qq.com/cgi-bin/magicexchange?act=2010004` | `id, type, 1` |
| 118 | `NCMPBuySeed` | `http://nc.qzone.qq.com/cgi-bin/magicexchange?act=2010012` | `id, num` |
| 119 | `NCMPPKHome` | `http://nc.qzone.qq.com/cgi-bin/magicquery?act=2010026` | — |
| 120 | `NCMPPKDayGift` | `http://nc.qzone.qq.com/cgi-bin/magicexchange?act=2010025&id=1` | — |
| 121 | `NCMPPKMonthGift` | `http://nc.qzone.qq.com/cgi-bin/magicexchange?act=2010025&id=2` | — |
| 122 | `NCMPPKPutOnHeros` | `http://nc.qzone.qq.com/cgi-bin/magicexchange?act=2010027` | `index, cmd, up` |
| 123 | `NCMPPKMatchPK` | `http://nc.qzone.qq.com/cgi-bin/magicexchange?act=2010019` | `id` |
| 124 | `NCMPPKDoPK` | `http://nc.qzone.qq.com/cgi-bin/magicexchange?act=2010020` | — |
| 125 | `NCMPPKExchange` | `http://nc.qzone.qq.com/cgi-bin/magicexchange?act=2010024` | `id` |
| 126 | `NCMPPKExchangeHome` | `http://nc.qzone.qq.com/cgi-bin/magicquery?act=2010022` | — |
| 127 | `NCMPHistory` | `http://nc.qzone.qq.com/cgi-bin/magicquery?act=2010045` | — |
| 128 | `NCMPCrop` | `http://nc.qzone.qq.com/cgi-bin/magicquery?act=2010044` | — |
| 129 | `NCMPHero` | `http://nc.qzone.qq.com/cgi-bin/magicquery?act=2010047` | — |
| 130 | `NCPMUpgradeLand` | `http://nc.qzone.qq.com/cgi-bin/magicexchange?act=2010052` | `type` |
| 131 | `NCMPUseTool` | `http://nc.qzone.qq.com/cgi-bin/magicexchange?act=2010009` | `landid, type, 2, landtype, 1` |
| 132 | `NCMPMissionHome` | `http://nc.%s.qq.com/cgi-bin/query?act=2245001` | — |
| 133 | `NCMPMissionGift` | `http://nc.%s.qq.com/cgi-bin/exchange?act=2245002` | `id` |
| 134 | `NCMPMissionBox` | `http://nc.%s.qq.com/cgi-bin/exchange?act=2245003` | `id` |
| 135 | `NCMPVIPHome` | `http://nc.qzone.qq.com/cgi-bin/query?act=2302001` | — |
| 136 | `NCMPVIPDayGift` | `http://nc.qzone.qq.com/cgi-bin/exchange?act=2302002` | — |
| 137 | `NCMPXYHome` | `https://nc.qzone.qq.com/cgi-bin/magicquery?act=2309001` | — |
| 138 | `NCMPXYGetDailyGift` | `https://nc.qzone.qq.com/cgi-bin/magicexchange?act=2309003` | `id` |
| 139 | `NCMPXYGetWeeklyGift` | `https://nc.qzone.qq.com/cgi-bin/magicexchange?act=2309002` | `id` |
| 140 | `NCMPXYGetDailyLastGift` | *(动态/子函数注册)* | — |
| 141 | `NCHBHome` | `http://nc.%s.qq.com/cgi-bin/cgi_farm_seedhb?act=9` | — |
| 142 | `NCHBGetSeeds` | `http://nc.%s.qq.com/cgi-bin/cgi_farm_seedhb?act=10` | — |
| 143 | `NCHBOrderHome` | `http://nc.%s.qq.com/cgi-bin/cgi_farm_seedhb?act=1` | `type` |
| 144 | `NCHBOrderCommit` | `http://nc.%s.qq.com/cgi-bin/cgi_farm_seedhb?act=2` | `task` |
| 145 | `NCHBOrderRefresh` | `http://nc.%s.qq.com/cgi-bin/cgi_farm_seedhb?act=3` | `task` |
| 146 | `NCHBShopHome` | `http://nc.%s.qq.com/cgi-bin/cgi_farm_seedhb?act=4` | `type` |
| 147 | `NCHBShopBuy` | `http://nc.%s.qq.com/cgi-bin/cgi_farm_seedhb?act=5` | `type, id` |
| 148 | `NCHBSunGift` | `http://nc.%s.qq.com/cgi-bin/cgi_farm_seedhb?act=18` | `id` |
| 149 | `NCHBSkillHome` | `http://nc.%s.qq.com/cgi-bin/cgi_farm_seedhb?act=6` | — |
| 150 | `NCHBSkillLevelUp` | `http://nc.%s.qq.com/cgi-bin/cgi_farm_seedhb?act=7` | `skillid` |
| 151 | `NCJZHome` | `http://nc.qzone.qq.com/cgi-bin/cgi_farm_family?act=index` | — |
| 152 | `NCJZSign` | `http://nc.qzone.qq.com/cgi-bin/cgi_farm_family?act=sign&id=1` | — |
| 153 | `NCJZTaskList` | `http://nc.qzone.qq.com/cgi-bin/cgi_farm_family?act=task&task_type=query` | — |
| 154 | `NCJZTaskGift` | `http://nc.qzone.qq.com/cgi-bin/cgi_farm_family?act=task&task_type=exchange` | `draw_id` |
| 155 | `NCJZShopList` | `http://nc.qzone.qq.com/cgi-bin/cgi_farm_family?act=shop&shop_type=query` | — |
| 156 | `NCJZShopGift` | `http://nc.qzone.qq.com/cgi-bin/cgi_farm_family?act=shop&shop_type=exchange` | `draw_id` |
| 157 | `NCJZJoin` | `http://nc.qzone.qq.com/cgi-bin/cgi_farm_family?act=apply` | `id` |
| 158 | `NCJZCancelJoin` | `http://nc.qzone.qq.com/cgi-bin/cgi_farm_family?act=applycancel` | `id` |
| 159 | `NCJZNOJoin` | `http://nc.qzone.qq.com/cgi-bin/cgi_farm_family?act=applyconfirm` | `id` |
| 160 | `NCJZMyJoin` | `http://nc.qzone.qq.com/cgi-bin/cgi_farm_family?act=myapply` | — |
| 161 | `NCJZAccept` | `http://nc.qzone.qq.com/cgi-bin/cgi_farm_family?act=check` | `user, id, 1` |
| 162 | `NCJZAcceptList` | `http://nc.qzone.qq.com/cgi-bin/cgi_farm_family?act=familyapply` | — |
| 163 | `NCJZMemberList` | `http://nc.qzone.qq.com/cgi-bin/cgi_farm_family?act=manager&manager_type=look` | — |
| 164 | `NCJZMemberOut` | `http://nc.qzone.qq.com/cgi-bin/cgi_farm_family?act=manager&manager_type=modify` | `member, id, 6` |
| 165 | `NCJZTreeHome` | `http://nc.qzone.qq.com/cgi-bin/cgi_farm_family?act=shaketree&shake_type=query` | — |
| 166 | `NCJZTreeGift` | `http://nc.qzone.qq.com/cgi-bin/cgi_farm_family?act=shaketree&shake_type=exchange` | — |
| 167 | `NCJZXBHome` | `http://nc.qzone.qq.com/cgi-bin/cgi_farm_family_battle?act=shopindex` | — |
| 168 | `NCJZXBExchange` | `http://nc.qzone.qq.com/cgi-bin/cgi_farm_family_battle?act=shopbuy` | `id` |
| 169 | `NCMPTowerHome` | `http://nc.qzone.qq.com/cgi-bin/magicquery?act=2010030` | — |
| 170 | `NCMPTowerDig` | `http://nc.qzone.qq.com/cgi-bin/magicexchange?act=2010033` | `from, 1, index` |
| 171 | `NCMPTowerUD` | `http://nc.qzone.qq.com/cgi-bin/magicexchange?act=2010031` | `index, place, cmd` |
| 172 | `NCMPUD` | `http://nc.qzone.qq.com/cgi-bin/magicexchange?act=2010008` | `index, place, cmd` |
| 173 | `NCMPTowerUP` | `http://nc.qzone.qq.com/cgi-bin/magicexchange?act=2010034` | — |
| 174 | `NCMPTowerDown` | `http://nc.qzone.qq.com/cgi-bin/magicexchange?act=2010035` | — |
| 175 | `NCMPTowerUnlock` | `http://nc.qzone.qq.com/cgi-bin/magicexchange?act=2010032` | — |
| 176 | `NCXTHome` | `http://nc.qzone.qq.com/cgi-bin/cgi_farm_xiaotan_index` | `from, 0, 1, uin` |
| 177 | `NCXTSaleNPC` | `http://nc.qzone.qq.com/cgi-bin/cgi_farm_xiaotan_salenpc` | `itemid, num, A, type, 1, 0, index` |
| 178 | `NCXTNPCGift` | `http://nc.qzone.qq.com/cgi-bin/cgi_farm_xiaotan_draw` | — |
| 179 | `NCXTShowGoods` | *(动态/子函数注册)* | `num, itemid, shelf, price, type` |
| 180 | `NCXTOffGoods` | *(动态/子函数注册)* | `shelf` |
| 181 | `NCXTADGoods` | *(动态/子函数注册)* | `shelf` |
| 182 | `NCXTHarvest` | *(动态/子函数注册)* | `shelf` |
| 183 | `NCXTLevelUpShelf` | `http://nc.qzone.qq.com/cgi-bin/cgi_farm_xiaotan_upshelf` | `shelf, uppin` |
| 184 | `NCXTLevelUp` | `http://nc.qzone.qq.com/cgi-bin/cgi_farm_xiaotan_upgrade` | — |
| 185 | `NCXTBuyGoods` | *(动态/子函数注册)* | `shelf, uinX, uin` |
| 186 | `NCXTGetADs` | *(动态/子函数注册)* | — |
| 187 | `NCNewLandHome` | `http://nc.qzone.qq.com/cgi-bin/query?act=1067001` | — |
| 188 | `NCNewLandTask` | `http://nc.qzone.qq.com/cgi-bin/exchange?act=1067002` | `type, id` |
| 189 | `NCNewLandBuy` | *(动态/子函数注册)* | — |
| 190 | `NCOpenPool` | `http://nc.qzone.qq.com/cgi-bin/cgi_fish_pearl_gift?act=xs` | — |
| 191 | `NCLevelUpPool` | `http://nc.qzone.qq.com/cgi-bin/cgi_fish_lvup` | — |
| 192 | `NCFishPutIn` | `http://nc.qzone.qq.com/cgi-bin/cgi_fish_pair?act=putin` | `type, index, box` |
| 193 | `NCFishGet` | `http://nc.qzone.qq.com/cgi-bin/cgi_fish_pair?act=get` | `id, type, box` |
| 194 | `NCFishMaker` | `http://nc.qzone.qq.com/cgi-bin/cgi_fish_piece?act=compose` | `id` |
| 195 | `NCFishUsePearl` | `http://nc.qzone.qq.com/cgi-bin/cgi_fish_pearl_gift?type=1` | `free, 1` |
| 196 | `NCFishPDHome` | `http://nc.qzone.qq.com/cgi-bin/cgi_fish_pair?act=index` | — |
| 197 | `NCFishPiece` | `http://nc.qzone.qq.com/cgi-bin/cgi_fish_piece?act=index` | — |
| 198 | `NCMussleHome` | `http://nc.qzone.qq.com/cgi-bin/cgi_pearl_mussles?act=index` | — |
| 199 | `NCMussleHarvest` | `http://nc.qzone.qq.com/cgi-bin/cgi_pearl_mussles?act=harvest` | — |
| 200 | `NCMussleBuy` | `http://nc.qzone.qq.com/cgi-bin/cgi_pearl_mussles?act=buy` | `id, 285, num, 1` |
| 201 | `NCMussleFeed` | `http://nc.qzone.qq.com/cgi-bin/cgi_pearl_mussles?act=feed` | `id` |
| 202 | `NCMussleSick` | `http://nc.qzone.qq.com/cgi-bin/cgi_pearl_mussles?act=sick` | `id` |
| 203 | `NCFuseHome` | `http://nc.qzone.qq.com/cgi-bin/cgi_farm_essence?act=index` | — |
| 204 | `NCFusePlant` | `http://nc.qzone.qq.com/cgi-bin/cgi_farm_essence` | `act=plant, box, cid` |
| 205 | `NCFuseHarvest` | *(动态/子函数注册)* | `box` |
| 206 | `NCFuseExchange` | `http://nc.qzone.qq.com/cgi-bin/cgi_farm_essence` | `act=exchange, cid` |
| 207 | `NCFuseReFresh` | *(动态/子函数注册)* | — |
| 208 | `NCFuseSale` | `http://nc.qzone.qq.com/cgi-bin/cgi_farm_essence?act=sale` | `num` |
| 209 | `UseFishTool` | *(动态/子函数注册)* | `tid, place, index` |
| 210 | `NCTool` | `http://farm.%s.qq.com/cgi-bin/cgi_farm_gettools?mod=usertool&act=getTools` | — |
| 211 | `NCGetGift` | *(动态/子函数注册)* | `id` |
| 212 | `NCBooksGift` | *(动态/子函数注册)* | — |
| 213 | `NCSeedsMix` | `http://nc.qzone.qq.com/cgi-bin/cgi_farm_judge_score_mix` | `cropid, num` |
| 214 | `NCBuyDQ` | `http://farm.qzone.qq.com/cgi-bin/cgi_farm_buy_tools` | `number, tId, type` |
| 215 | `NCPlantWish` | `http://nc.qzone.qq.com/cgi-bin/cgi_farm_wish_plant` | `id, idlist` |
| 216 | `NCHelpWish` | `http://nc.%s.qq.com/cgi-bin/cgi_farm_wish_help` | — |
| 217 | `NCTreeStar` | *(动态/子函数注册)* | `type, id` |
| 218 | `NCGetWish` | `http://nc.%s.qq.com/cgi-bin/cgi_farm_wish_index` | `1, reg` |
| 219 | `NCHarvWish` | `http://nc.qzone.qq.com/cgi-bin/cgi_farm_wish_harvest` | — |
| 220 | `NCWishPool` | `http://nc.qzone.qq.com/cgi-bin/cgi_farm_wish_star?act=random` | `id` |
| 221 | `NCOpenWishPool` | `http://nc.qzone.qq.com/cgi-bin/cgi_farm_wish_star?act=upgrade` | `num` |
| 222 | `NCExchangeDQ` | `http://farm.qzone.qq.com/cgi-bin/cgi_farm_money_coupon_change` | `chgid` |
| 223 | `NCHiveHome` | `http://nc.qzone.qq.com/cgi-bin/cgi_farm_hive_index` | `step, 1` |
| 224 | `NCHiveWork` | *(动态/子函数注册)* | — |
| 225 | `NCHiveUpgrade` | `http://nc.qzone.qq.com/cgi-bin/cgi_farm_hive_upgrade` | `step, 1` |
| 226 | `NCBeeUpgrade` | `http://nc.qzone.qq.com/cgi-bin/cgi_farm_hive_upgrade?act=bee` | `id` |
| 227 | `NCHiveFeed` | *(动态/子函数注册)* | `free` |
| 228 | `NCHiveSale` | `http://nc.qzone.qq.com/cgi-bin/cgi_farm_hive_sale` | `num, step, 1` |
| 229 | `NCHiveHarvest` | *(动态/子函数注册)* | — |
| 230 | `NCWorkHome` | `http://nc.qzone.qq.com/cgi-bin/cgi_farm_work_index` | `uid` |
| 231 | `NCWorkPlant` | `http://nc.qzone.qq.com/cgi-bin/cgi_farm_work_do` | `recipe, num` |
| 232 | `NCWorkHarvest` | `http://nc.qzone.qq.com/cgi-bin/cgi_farm_work_harvest` | — |
| 233 | `NCWorkUpgrade` | `http://nc.qzone.qq.com/cgi-bin/cgi_farm_work_upgrade` | — |
| 234 | `NCWorkBuy` | `http://nc.qzone.qq.com/cgi-bin/cgi_farm_work_buy` | `recipeid` |
| 235 | `NCWorkSendTimes` | `http://nc.%s.qq.com/cgi-bin/cgi_farm_work_present` | `appid, 353, place, uins` |
| 236 | `NCWorkGetTimes` | `http://nc.qzone.qq.com/cgi-bin/cgi_farm_work_recieve` | `index, cmd, uinX, uin` |
| 237 | `NCMyWorkList` | `http://nc.qzone.qq.com/cgi-bin/cgi_farm_work_productList` | — |
| 238 | `NCWorkSale` | `http://nc.qzone.qq.com/cgi-bin/cgi_farm_work_sale` | `id, num` |
| 239 | `NCWorkFreeCD` | `http://nc.qzone.qq.com/cgi-bin/cgi_farm_work_freecd` | `num` |
| 240 | `NCOrderHome` | `http://nc.qzone.qq.com/cgi-bin/cgi_farm_order_index` | — |
| 241 | `NCOrderCancel` | *(动态/子函数注册)* | `level` |
| 242 | `NCOrderCommit` | `http://nc.qzone.qq.com/cgi-bin/cgi_farm_order_commit` | `level` |
| 243 | `NCOrderFreeCD` | *(动态/子函数注册)* | `level, num` |
| 244 | `NCUseTool` | *(动态/子函数注册)* | `tId, __gact, 1007002` |
| 245 | `FishHarvest` | `http://nc.qzone.qq.com/cgi-bin/cgi_fish_harvest` | `place, index, flag` |
| 246 | `GetFishList` | 端点及执行入口未确认 | — |
| 247 | `BuyFish` | `http://farm.qzone.qq.com/cgi-bin/cgi_fish_buy` | `fid, num` |
| 248 | `Unlock` | `http://farm.qzone.qq.com/cgi-bin/cgi_fish_unlock` | `fid` |
| 249 | `MyFish` | `http://nc.%s.qq.com/cgi-bin/cgi_fish_index` | `ownerId`，好友路径另含访问账号与目标编号 |
| 250 | `FishSteal` | `http://nc.%s.qq.com/cgi-bin/cgi_fish_steal` | `place, index, flag, 2` |
| 251 | `NCDoBad` | *(动态/子函数注册)* | — |
| 252 | `SignHome` | `http://nc.qzone.qq.com/cgi-bin/cgi_farm_month_signin_home` | — |
| 253 | `SignDay` | `http://nc.qzone.qq.com/cgi-bin/cgi_farm_month_signin_day` | — |
| 254 | `SignDraw` | `http://nc.qzone.qq.com/cgi-bin/cgi_farm_month_signin_draw` | `id` |
| 255 | `FishRaise` | `http://nc.qzone.qq.com/cgi-bin/cgi_fish_plant` | `fid` |
| 256 | `FishOpen` | `http://farm.qzone.qq.com/cgi-bin/cgi_fish_register` | — |
| 257 | `FishStore` | `http://farm.qzone.qq.com/cgi-bin/cgi_fish_user_rep` | `1, buyway` |
| 258 | `OpenBlackLand` | `http://farm.%s.qq.com/cgi-bin/cgi_farm_upgrade_black` | `op` |
| 259 | `OpenGoldLand` | `http://farm.%s.qq.com/cgi-bin/cgi_farm_upgrade_gold_land` | `op` |
| 260 | `OpenPurpleLand` | `http://farm.qzone.qq.com/cgi-bin/cgi_farm_upgrade_zi` | `op` |
| 261 | `OpenBlueLand` | `http://farm.qzone.qq.com/cgi-bin/cgi_farm_upgrade_lan` | `op` |
| 262 | `OpenBlackGoldLand` | `http://farm.qzone.qq.com/cgi-bin/cgi_farm_upgrade_newblack` | `op` |
| 263 | `NCGetBound` | 端点及执行入口未确认 | — |
| 264 | `NCSendBound` | 端点及执行入口未确认 | `ids, op=1`，表单构造删除 `place` |
| 265 | `NCOpenBound` | 端点及执行入口未确认 | `ids, op=3`，表单构造删除 `place` |
| 266 | `FishSale` | `http://farm.%s.qq.com/cgi-bin/cgi_fish_sale` | `place, fIds, num, flag, single, buyway, 1, 淠l` |

### 3.2 牧场 `TMCActionType`（95 项，`0x6cc06c`）

| ID | 枚举名 | URL | 关键 POST 参数（`0x6e0d04`） |
|---:|---|---|---|
| 0 | `GetMyPasture` | *(动态/子函数注册)* | `flag, 1, newitem, 2` |
| 1 | `BuyAnimal` | `http://mc.%s.qq.com/cgi-bin/cgi_buy_animal` | `cId, number, cType` |
| 2 | `HarvestA` | `http://mc.%s.qq.com/cgi-bin/cgi_harvest_product` | `serial, -1, serialIndex, 1, harvesttype, 2, version` |
| 3 | `HarvestP` | `http://mc.%s.qq.com/cgi-bin/cgi_harvest_product` | `type, -1, harvesttype, 1, version` |
| 4 | `MCVIPGift` | `https://mc.qzone.qq.com/cgi-bin/cgi_pasture_vip?act=daygift` | `pays, 3` |
| 5 | `MCGetSprite` | `http://mc.qzone.qq.com/cgi-bin/cgi_pasture_sprite_garden?act=index` | `0, step, id` |
| 6 | `MCSpriteRank` | `http://mc.qzone.qq.com/cgi-bin/cgi_pasture_sprite_garden?act=rank` | — |
| 7 | `MCSpritePlay` | *(动态/子函数注册)* | `id, 1, toolid, spId` |
| 8 | `MCSpriteUseTool` | `http://mc.qzone.qq.com/cgi-bin/cgi_pasture_sprite?act=upgrade` | `id, 1, tid, num, spId` |
| 9 | `MCSpritePK` | *(动态/子函数注册)* | `type, 1, team, stage` |
| 10 | `MCSpriteBag` | `http://nc.qzone.qq.com/cgi-bin/cgi_farm_get_virtualtools` | `appid, 358` |
| 11 | `MCSpriteBuyTool` | *(动态/子函数注册)* | `toolid, payid` |
| 12 | `MCGetSpritePKHome` | *(动态/子函数注册)* | — |
| 13 | `MCSpritePKRank` | *(动态/子函数注册)* | — |
| 14 | `MCDoSpritePKHome` | *(动态/子函数注册)* | `fuin` |
| 15 | `MCGetPKGift` | `https://mc.qzone.qq.com/cgi-bin/cgi_pasture_sprite?act=pkgift` | `id` |
| 16 | `MCHitCan` | `https://nc.qzone.qq.com/cgi-bin/exchange?act=2219002` | `type, 1` |
| 17 | `MCHitCanHome` | `https://nc.qzone.qq.com/cgi-bin/query?act=2219001` | — |
| 18 | `MCFreeSPHome` | `https://mc.qzone.qq.com/cgi-bin/cgi_pasture_kingdoms_activity?act=a17index` | — |
| 19 | `MCFreeSPGet` | `https://mc.qzone.qq.com/cgi-bin/cgi_pasture_kingdoms_activity?act=a17draw` | `婨鬚峂爁篜, 1` |
| 20 | `GetMCFriend` | `http://mc.%s.qq.com/cgi-bin/cgi_farm_getFriendList?mod=friend` | `user, true, mc` |
| 21 | `GetMyHigh` | `http://mc.%s.qq.com/cgi-bin/cgi_pasture_high_animal_index` | `uId, regist=1, uin` |
| 22 | `BuyHighFeed` | `http://mc.%s.qq.com/cgi-bin/cgi_pasture_high_animal_buy` | `id, num, type` |
| 23 | `HarvestHigh` | `http://mc.%s.qq.com/cgi-bin/cgi_pasture_high_animal_harvest` | `aid, index` |
| 24 | `FeedHigh` | `http://mc.%s.qq.com/cgi-bin/cgi_pasture_high_animal_feed` | `aid, index` |
| 25 | `SaleHigh` | `http://mc.%s.qq.com/cgi-bin/cgi_pasture_high_animal_sale` | `id, num` |
| 26 | `HelpHigh` | `http://mc.%s.qq.com/cgi-bin/cgi_pasture_high_animal_help` | `uId, aid, index, uin` |
| 27 | `HighUseTool` | `http://mc.%s.qq.com/cgi-bin/cgi_pasture_high_animal_use` | `aid, index, num` |
| 28 | `GetMCXunBaoHome` | `http://nc.qzone.qq.com/cgi-bin/query?act=2020001` | — |
| 29 | `MCXunBaoDig` | *(动态/子函数注册)* | `index` |
| 30 | `MCXunBaoHarvest` | *(动态/子函数注册)* | `index` |
| 31 | `SignHomeMC` | `http://nc.qzone.qq.com/cgi-bin/cgi_pasture_month_signin_home?act=2064001` | — |
| 32 | `SignDayMC` | `http://nc.qzone.qq.com/cgi-bin/cgi_pasture_month_signin_day?act=2064002` | — |
| 33 | `SignDrawMC` | `http://nc.qzone.qq.com/cgi-bin/cgi_pasture_month_signin_draw?act=2064003` | `id` |
| 34 | `GetTreeHome` | `http://mc.qzone.qq.com/cgi-bin/cgi_bird_index?act=index` | `ownerId` |
| 35 | `GetTreeGift` | `http://mc.qzone.qq.com/cgi-bin/cgi_bird_index?act=xs` | — |
| 36 | `BirdLevelUp` | `http://mc.qzone.qq.com/cgi-bin/cgi_bird_index?act=lvup` | `id` |
| 37 | `TreeLevelUp` | `http://mc.qzone.qq.com/cgi-bin/cgi_bird_index?act=treelv` | — |
| 38 | `BirdHarvest` | `http://mc.qzone.qq.com/cgi-bin/cgi_bird_index?act=harvest` | `id` |
| 39 | `BirdSale` | `http://mc.qzone.qq.com/cgi-bin/cgi_bird_index?act=sale` | `id, num` |
| 40 | `BirdWork` | `http://mc.qzone.qq.com/cgi-bin/cgi_bird_index?act=work` | `id` |
| 41 | `BirdBuy` | *(动态/子函数注册)* | — |
| 42 | `BirdBuyPiece` | `http://mc.qzone.qq.com/cgi-bin/cgi_bird_index?act=buypiece` | `num` |
| 43 | `HelpBirdHarvest` | `http://mc.qzone.qq.com/cgi-bin/cgi_bird_index?act=fget` | — |
| 44 | `HelpBirdWork` | `http://mc.qzone.qq.com/cgi-bin/cgi_bird_index?act=fput` | `fuin` |
| 45 | `BirdBag` | `http://mc.qzone.qq.com/cgi-bin/cgi_bird_index?act=rep` | — |
| 46 | `BirdHelpList` | `http://mc.%s.qq.com/cgi-bin/cgi_farm_getstatus_filter` | `friend_uids, friend_uins, op=5` |
| 47 | `GetMCHelp` | `http://mc.%s.qq.com/cgi-bin/cgi_get_Exp` | `x, uidlist, optflag, expflag, 0` |
| 48 | `Steal` | *(动态/子函数注册)* | `type, -1, version, 1` |
| 49 | `ClearDejecta` | `http://mc.%s.qq.com/cgi-bin/cgi_help_pasture` | `type, 2, pos, num` |
| 50 | `KillMosquito` | `http://mc.%s.qq.com/cgi-bin/cgi_help_pasture` | `type, 1, pos, num` |
| 51 | `MCMyHistory` | `http://mc.qzone.qq.com/cgi-bin/cgi_get_rep_history` | — |
| 52 | `GetAnimals` | `http://mc.%s.qq.com/cgi-bin/cgi_get_animals` | — |
| 53 | `Post` | `http://mc.%s.qq.com/cgi-bin/cgi_post_product` | `serial, -1, x, uId, nick` |
| 54 | `MCGetBag` | `http://mc.%s.qq.com/cgi-bin/cgi_get_package` | — |
| 55 | `MCGetStorage` | `http://mc.%s.qq.com/cgi-bin/cgi_get_repertory?target=animal` | — |
| 56 | `SaleAnimal` | *(动态/子函数注册)* | `cId, num` |
| 57 | `SaleAllAnimal` | *(动态/子函数注册)* | `saleAll, 1` |
| 58 | `MCCheckGifts` | *(动态/子函数注册)* | — |
| 59 | `MCRecvNewGifts` | *(动态/子函数注册)* | `uin, appid, 358, action, id_list, cb, 1` |
| 60 | `MCFullBag` | `http://mc.qzone.qq.com/cgi-bin/cgi_pasture_altas_fudai` | `type` |
| 61 | `MCSendGifts` | *(动态/子函数注册)* | `appid, 358, freegift_id, friends, uin, cb, 1` |
| 62 | `MCAcceptTask` | `http://mc.qzone.qq.com/cgi-bin/cgi_up_task` | — |
| 63 | `MCUpdateTask` | `http://mc.qzone.qq.com/cgi-bin/cgi_up_task` | — |
| 64 | `AddFood` | `http://mc.%s.qq.com/cgi-bin/cgi_feed_food` | `foodnum, type, 0` |
| 65 | `MCVIP` | `http://mc.qzone.qq.com/cgi-bin/cgi_accept_gift` | — |
| 66 | `LockAnimal` | *(动态/子函数注册)* | `target, cId, locktype, 1` |
| 67 | `MCGetBooksGift` | `http://mc.qzone.qq.com/cgi-bin/cgi_pasture_bookgift_accept` | `sid, L莑, g_tk, platform, 1` |
| 68 | `MCCheckBooksList` | `http://mc.qzone.qq.com/cgi-bin/cgi_pasture_bookgift_list` | — |
| 69 | `RaiseCub` | `http://mc.%s.qq.com/cgi-bin/cgi_raise_cub` | `number, type` |
| 70 | `SaleCub` | `http://mc.%s.qq.com/cgi-bin/cgi_sale_cub` | `id, num, type, 1` |
| 71 | `SaleAllCub` | `http://mc.qzone.qq.com/cgi-bin/cgi_sale_cub` | `type, 0` |
| 72 | `CheckWoPe` | `http://mc.%s.qq.com/cgi-bin/cgi_up_animalhouse` | `type, act=query, level` |
| 73 | `OpenWoPe` | `http://mc.%s.qq.com/cgi-bin/cgi_up_animalhouse` | `type` |
| 74 | `BuyFood` | `http://mc.%s.qq.com/cgi-bin/cgi_buy_food` | `tId, 1, foodnum` |
| 75 | `AddFriendFood` | *(动态/子函数注册)* | `foodnum, type, 0, nick, uId` |
| 76 | `MCItems` | `http://mc.qzone.qq.com/cgi-bin/cgi_get_items` | — |
| 77 | `MyMCItems` | `http://mc.qzone.qq.com/cgi-bin/cgi_get_useritem` | — |
| 78 | `MCBuyItem` | *(动态/子函数注册)* | `yellow, 0, skinBool, itemId, msgBool` |
| 79 | `MCBooksShare` | `http://mc.qzone.qq.com/cgi-bin/cgi_pasture_bookgift_share` | `id` |
| 80 | `MCBeforeSign` | `http://mc.%s.qq.com/cgi-bin/cgi_pasture_login_click` | `v, 1` |
| 81 | `MCSign` | `http://mc.%s.qq.com/cgi-bin/cgi_pasture_signin_new` | `flag, 2, pid, 0, yellow, 1, v, days` |
| 82 | `MCHBookHome` | `http://mc.qzone.qq.com/cgi-bin/cgi_new_handbox` | `act=index, uin` |
| 83 | `MCHBookExchange` | `http://mc.qzone.qq.com/cgi-bin/cgi_new_handbox` | `act=dui, type, zj_index, tj_index, level, id` |
| 84 | `MCHBookOpenPai` | `http://mc.qzone.qq.com/cgi-bin/cgi_new_handbox` | `act=pai_open, type=1` |
| 85 | `MCHBookOpenBox` | `http://mc.qzone.qq.com/cgi-bin/cgi_new_handbox` | `act=get_tj_pack, type, zj_index, tj_index, gift_type, id` |
| 86 | `MCHBookBuy` | `http://mc.qzone.qq.com/cgi-bin/cgi_new_handbox` | `act=gold_buy, num` |
| 87 | `MCHBookDian` | `http://mc.qzone.qq.com/cgi-bin/cgi_new_handbox` | `act=dian, zj_index, tj_index, type` |
| 88 | `MCListen` | *(动态/子函数注册)* | — |
| 89 | `MCBlogToday` | *(动态/子函数注册)* | `src, 358, op` |
| 90 | `MCGetGift` | *(动态/子函数注册)* | `id` |
| 91 | `MCReSearch` | `http://mc.qzone.qq.com/cgi-bin/cgi_pasture_research` | `aid, target, action, index` |
| 92 | `MCAnimalDonate` | `http://mc.qzone.qq.com/cgi-bin/cgi_donate_animal` | `serial` |
| 93 | `MCTool` | `http://mc.qzone.qq.com/cgi-bin/cgi_get_toollist` | — |
| 94 | `MCUseTool` | *(动态/子函数注册)* | `tid, serial` |

---

## 四、QQHelper_1547.exe 完整 UI 与设置体系（24 窗体 · 463 设置项）

### 4.1 `TMain`（21 页签 / 20 列表 / 13 弹出菜单、43 条菜单项 / 10 定时器 / 18 按钮）
- **农场侧 15 页签**：农场(`NC`) → 菜地(`FarmPage`) / 时光(`FarmTimePage`) / 鱼塘(`FishPage`) / 2.0系统(`NC20Page`) → 常规(`Normal`) / 订单(`Order`) / 精华(`Fuse`) / 小摊(`OnSale`) / 魔法池(`MagicPool`: 土地`MPLand` + 守卫`MPHero`) / 探险(`NCQTPages`: 潜艇`NCQTMarinePage` + 订单`NCQTOrderPage`)
- **牧场侧 6 页签**：牧场(`MC`) → 动物(`Animals_page`) / 科研(`Research_page`) / 大厅(`HightAnimal_Page`) / 大树(`Tree`) / 精灵(`Sprite`)
- **10 个定时器**：`Timer`(1s主循环时钟)、`MyRefresh`(15min)、`CheckTime`(2h校时)、`LinkTime`(100ms)、`MyNC`(10min防掉线)、`MyMC`(10min防掉线)、`NCRest`(2h休息)、`MCRest`(2h休息)、`ExitApp`(1s自动关机倒计时)、`TimerCheckUpdate`(2h更新检查)
- **12 个右键菜单**：`TrayMenu`, `WhiteMenu`, `FarmMenu`, `PastureMenu`, `FishMenu`, `OrderMenu`, `QTOrderMenu`, `FuseMenu`, `XTMenu`, `BirdMenu`, `SpriteMenu`, `MagicPoolMenu` + `PopupMenu_Speed`(快捷操作)

### 4.2 `TNCOptionForm`（26 页签 · 355 控件）与 `TMCOptionForm`（9 页签 · 108 控件）
- 原始名称、中文标题、序列化值、Min/Max、下拉选项和事件绑定见 [DFM 清单](QQHelper_1547_UI_Inventory.md)。`node tools/qqhelper-dfm-inventory.mjs --json` 可导出完整结构。
- 现有 `web/` 差异：需将 463 项全部按原页签结构映射到 `config.ts`（保留原 DFM 名称与默认值）及 `settingsSchema.ts`，并在前端设置面板 1:1 渲染。

---

## 五、25 个鲨鱼插件完整 REA 清单与去重映射

| # | 插件目录 | 域 | 配置键 | CGI 数 | 面板按钮 | 去重/归属 | 备注/外部依赖 |
|---:|---|---|---:|---:|---:|---|---|
| 1 | `农•功能[番茄]@0.0.1` | both | 111 | 125 | 9 | 主版（运输机/精华/蜂巢/小摊/加工坊/许愿树/订单等） | 纯官方接口 |
| 2 | `农•时光[番茄]@0.0.1` | farm | 61 | 19 | 8 | 独立专精插件 | 纯官方接口 |
| 3 | `农•活动[番茄]@0.0.1` | both | 36 | 57 | 6 | 主版（吸收 活动[戒] 农场/应用部分） | 纯官方接口 |
| 4 | `农场仓库作物果实锁定、解锁[朝暮夕阳]@5.0` | farm | 9 | 9 | 0 | 独立专精（作物/成鱼批量锁） | 纯官方接口 |
| 5 | `农场助手[毛巴马]@0.7.5` | farm | 95 | 51 | 14 | 补充版（智能策略/自选种子/VIP土地） | 纯官方接口 |
| 6 | `农场土地种植[戒]@1.6.3` | farm | 35 | 33 | 7 | 补充版（高级土地种植策略） | 纯官方接口 |
| 7 | `守卫装备管理[佚名]@1.0.0` | farm | 6 | 2 | 5 | 独立专精插件 | 纯官方接口 |
| 8 | `宝石合成[佚名]@1.1.0` | farm | 11 | 6 | 6 | 独立专精插件 | 纯官方接口 |
| 9 | `家族科技升级[佚名]@1.0.0` | farm | 4 | 2 | 1 | 独立专精插件 | 纯官方接口 |
| 10 | `梦幻竞技场[戒]@1.3.2` | farm | 36 | 4 | 6 | 独立专精插件 | 纯官方接口 |
| 11 | `活动[戒]@2.7.1` | both | 194 | 58 | 2 | 补充版（保留独有 预警/浮生若梦/扩展开关） | 纯官方接口 |
| 12 | `潜艇自动化[柠檬]@1.0.8` | farm | 6 | 2 | 6 | 独立专精（自动派遣模式） | 纯官方接口 |
| 13 | `灵宝自动处理[王叔]@1.6.1` | farm | 13 | 4 | 2 | 独立专精插件 | 纯官方接口 |
| 14 | `牧•功能[番茄]@0.0.1` | both | 73 | 72 | 6 | 独立专精插件 | 纯官方接口 |
| 15 | `牧场家族任务与商店[朝暮夕阳]@6.5` | both | 44 | 19 | 0 | 独立专精插件 | 纯官方接口 |
| 16 | `牧野争霸[柠檬]@1.0.1` | both | 9 | 4 | 6 | 独立专精插件 | 纯官方接口 |
| 17 | `矿山[养鲨鱼的高哥]@0.27.1` | farm | 240 | 15 | 20 | 独立专精插件 | 纯官方接口 |
| 18 | `矿工装备组套[佚名]@1.0.0` | farm | 3 | 2 | 2 | 独立专精插件 | 纯官方接口 |
| 19 | `神兽材料供奉[佚名]@1.3.0` | farm | 13 | 2 | 0 | 独立专精插件 | 纯官方接口 |
| 20 | `精灵功能合集[我不会玩的]@0.0.28` | both | 71 | 15 | 9 | 独立专精插件 | 纯官方接口 |
| 21 | `老农梦境[婷婷]@9.8.0` | ranch | 70 | 98 | 0 | 独立专精插件 | 纯官方接口 |
| 22 | `言灵升星升级[佚名]@1.0.1` | farm | 5 | 3 | 2 | 独立专精插件 | 纯官方接口 |
| 23 | `魔法池L[王叔]@1.7.6` | farm | 260 | 50 | 27 | 补充版（吸收独有协议，去除外连鉴权） | ⚠️ 外连 https://yp86wz14487.vicp.fun/api/check, https://yp86wz14487.vicp.fun/api/encrypt（复刻时剥离） |
| 24 | `魔法池[婷婷]@2.2.0` | farm | 286 | 8 | 26 | 主版（含 11 页签 286 键） | ⚠️ 外连 https://www.shark5.cn/（复刻时剥离） |
| 25 | `魔法池种植[柠檬]@1.0.3` | farm | 44 | 7 | 1 | 补充版（玄元自动/手动种植策略） | 纯官方接口 |

---

## 六、第二阶段：逐功能 1:1 复查与修复路线图（10 批次）

- **Batch 1 — 核心协议与安全通信层（P0）**：修复 `farmKey`/`farmKey2` 盐值切片 Bug、`g_tk` 自动拼接、HTTP→HTTPS、`daid=383`；升级 `CgiClient` 实现 1:1 重试(4次)/防封节拍(1~2s)/3次180s熔断/封禁时间解析/5次重登触发/serverTime 校时；补齐 362 项 `TNCActionType`+`TMCActionType` 全量精确参数发包方法。
- **Batch 2 — 完整 463 项设置体系（P0）**：将 `TNCOptionForm`（26 页签 355 控件）与 `TMCOptionForm`（9 页签 108 控件）+ 全局设置（老板键/自动关机/自动休息/安全模式/防降级）1:1 写入 `config.ts`、`settingsSchema.ts` 与前端设置界面，100% 对齐 DFM 默认值。
- **Batch 3 — 农场核心 + 土地升级 + 播种策略 + 鱼塘 + 珍珠蚌（P1）**：核查并补全 `farm_core`(42) + `fish_pond`(29) + `seedhb_redpacket_vip`(10) + 商店/背包/仓库/锁定真接口。
- **Batch 4 — 农场 2.0 系统全集（P1）**：核查并补全 蜂巢(`hive` 7) / 许愿树(`wish_tree` 7) / 加工坊(`workshop` 10) / 订单(`orders` 4) / 路边小摊(`xiaotan` 11) / 种子精华(`essence` 5) / 每日签到与活动(`farm_daily_events` 22 + `vip_gift_ams` 11 + `farm_activities_exchange` 27)。
- **Batch 5 — 时光农场/庭院 + 家族 + 魔法池/竞技场/通天塔 + 深海探险（P1）**：核查并补全 `time_farm`(24) + `family`(19) + `magic_pool_arena_tower`(32) + `deep_sea`(15)。
- **Batch 6 — 牧场全子系统（P1）**：核查并补全 `ranch_core`(44) + `ranch_birds`(11) + `ranch_high_animals`(7) + `ranch_sprites`(7) + `ranch_research`(1) + MC 商店/背包/仓库。
- **Batch 7 — 好友社交、小手监控、TMain 全部 20 列表 & 12 右键菜单 & 10 定时器（P1）**：补齐 `friends`(5) + `TChat` 互加好友 + 白名单/祝福/送礼名单 + 全部 12 右键菜单动作 + 10 定时器语义 + 桌面小工具（计算器/调色板/月历/老板键/自动关机）。
- **Batch 8 — 25 个鲨鱼插件完整目录 + 配置持久化 + 前端 1:1 规则/面板 UI（P1）**：重建 `web/backend/src/shark/catalog.ts`（25 插件全量：农场/牧场分类 + 去重标记 + 全部配置键/默认值/面板按钮）+ 规则存取 API + `SharkView.tsx` 完整交互。
- **Batch 9 — 25 个鲨鱼插件后端可执行引擎（P1）**：实现全部鲨鱼增量自动化插件执行器（矿山+矿工装备、宝石合成、守卫装备、家族科技、梦幻竞技场、老农梦境、灵宝处理、牧野争霸、神兽供奉、言灵升星、精灵合集、牧场家族任务商店、111 活动引擎、魔法池高级功能、潜艇/种植/仓库锁），并严格隔离外部非官方域名。
- **Batch 10 — 端到端全量验证与 1:1 验收（P0）**：全量 TypeScript 编译检查 + 扩展 `smoke.mjs` 覆盖所有新 API/选项/插件/状态机 + Docker 构建验证 + 逐项核销台账。

---

## 七、1:1 复查与修复验收记录（2026-12-06）

| 批次 | 复查与修复内容 | 对应代码文件 | 验证状态 |
|---|---|---|---|
| Batch 1 | 修复 `farmKey`/`farmKey2` 盐值切片 Bug（`Delete(salt, 1, farmTime mod 10)`）、补齐 `computeGtk`（DJB2-5381）与自动追加 `g_tk`、`http→https` 升级、`serverTime.time` 校时、`0x6ebda4`/`0x69a0c4` 1:1 调度器（4次重试/1000~2000ms节拍/3连180s冷却/封禁截止时间解析/ErrNotFriend 跳过）、补齐 362 项原生动作注册表（267 NC + 95 MC）与 `callNC`/`callMC`/`callShark` | `web/backend/src/qq/session.ts`、`actionRegistry.ts`、`cgi.ts` | ✅ 单元+编译全过 |
| Batch 2 | 补齐全局设置 `enablePacing`、`bossKey`（老板键）、`autoShutdownSeconds`（自动关机倒计时）及 `peBagFirst`，前端全局设置页 1:1 对齐 | `web/backend/src/config.ts`、`web/frontend/src/components/SettingsView.tsx` | ✅ 编译+端到端全过 |
| Batch 3~5 | 修复 `farmEngine.ts` 中 `closeLoginSign` 布尔反转 Bug，补齐 15 个农场子系统自动化（每日签到/VIP/转盘/评估/回归/福袋/家族/自动通过好友/开垦升级红黑金紫蓝黑晶VIP地/时光农场&庭院/鱼塘&珍珠蚌/蜂巢/许愿树/加工坊/订单/小摊/精华/深海探险/魔法池&竞技场&通天塔/节气系统/点券兑换/ErrNotFriend 好友跳过） | `web/backend/src/workers/farmEngine.ts` | ✅ 编译+集成全过 |
| Batch 6 | 补齐 8 个牧场子系统自动化（签到/月签/VIP/福袋/寻宝/敲罐子/免费精灵礼/智能喂罐头/延迟收获/窝棚空位策略放养幼崽/科研收获/饲养大厅收获饲养加速/栖息大树收获派遣领奖/精灵玩耍比赛领奖） | `web/backend/src/workers/ranchEngine.ts` | ✅ 编译+集成全过 |
| Batch 7 | 接线 `TMain` 全部 12 个右键菜单真实动作（翻地/收获/捞取/捐赠/提交订单/刷新订单/刷新卡/合成/打广告/下架/升级飞鸟/使用精灵药水×10/100/500/守卫洗练/给好友加满牧草）+ `/api/rea/coverage` | `web/backend/src/workers/scheduler.ts`、`server.ts` | ✅ 端到端通过 |
| Batch 8~9 | 从 25 个 `.spz` + `shark.json5` + `rule.vue` + QuickJS(`^0x7B`) 字节码全量重建 `catalog.ts`（25 插件 / 2,673 配置键 / 精确 SHA-256 / 农场牧场分域 / 去重标记，严格剥离第三方非官方外连）；新增可执行后端引擎 `engine.ts` + SQLite 规则持久化 + 大循环自动执行 + 前端 `SharkView.tsx` 启用/编辑/立即执行交互 | `web/backend/src/shark/catalog.ts`、`engine.ts`、`web/frontend/src/components/SharkView.tsx`、`api.ts`、`App.tsx` | ✅ 端到端通过 |
| Batch 10 | 全量前后端构建（`tsc` + `vite build`）+ 协议签名单元测试 + `web/smoke.mjs` 24 项实时接口断言 | `web/smoke.mjs` | ✅ 24/24 全过 |

2026-12-07 复查了 Batch 6 的普通窝棚补栏。窗口原有选种机制和工作器已接入指定物种、按原版收益和经验排名、逐只放养及剩余空位购入。原版证据、剩余差异和 416 项离线回归记录见[功能对照台账](QQHelper_1547_Function_Parity.md)。

同日补齐独立的金钻窝棚容量、有效 VIP 加栏、按背包逐只放养及目录采购。金钻栏位与普通栏位独立回读，隔离浏览器通过，累计 420 项离线回归通过。详见[金钻窝棚功能对照](QQHelper_1547_Function_Parity.md)。

同日继续补齐普通图鉴的按系列选种和三星后备。图鉴写入后回读，随后继续普通与金钻补栏。设置联动与实际放养请求通过隔离浏览器验证，累计 432 项离线回归通过。详见[普通牧场图鉴功能对照](QQHelper_1547_Function_Parity.md)。

继续核对节气和营养液两条路径后，登记了三个仅有 RTTI 编号及部分表单证据的种子红包动作，移除误接到节气订单的请求。鱼池首页已确认由 `MyFish` 调用，`GetFishList` 的端点仍待确认。桌面营养液与鲨鱼插件分别按各自位图和领取顺序执行，并补齐原版周四跨日刷新。隔离 HTTP 和累计 528 项离线回归通过。 [功能对照](QQHelper_1547_Function_Parity.md#种子红包动作的端点与农场营养液)

农牧月签已接入服务端签到状态、累计天数分档和账号凌晨分时。农场回归礼包按离线资格领取，牧场旧版连续签到、日礼和敲罐子使用原版表单。隔离浏览器验证了停工登录、凌晨派发、农场开关保存和关闭签到后的独立敲罐子。旧版签到奖励名称表的接入已在本页后续记录。 [原版签到与礼包对照](QQHelper_1547_Function_Parity.md#desktop-signin)

农牧福袋已接入登录及凌晨队列，分别按三个农场道具号和四个牧场类型开袋，依据回包进入下一类，并记录鱼苗碎片和幼崽。隔离浏览器验证了停工登录、两域开关及凌晨派发。 [福袋原版参数与执行对照](QQHelper_1547_Function_Parity.md#desktop-lucky-bags)

牧场寻宝已接入原版地块可达性、宝箱选择、回包增量和独立计时。高级宝箱依实际 601 秒到期，挖掘和收取使用返回地块 ID。隔离浏览器、回包用例和累计 542 项离线回归通过。 [牧场寻宝功能对照](QQHelper_1547_Function_Parity.md#desktop-ranch-treasure)

牧场新手任务已接入自家主页任务状态。接取和推进使用原版 `act=1/2`，推进成功写奖励日志后接取下一步。关闭签到和停工状态仍可随有效主页触发。隔离 HTTP 和累计 548 项离线回归通过。 [牧场新手任务对照](QQHelper_1547_Function_Parity.md#desktop-ranch-tasks)

农场新手任务已按原版的经验、任务标志和两种回包字段接通动作 34 和 35。动作 51 的二十项序列保留在动作表中，独立端点待定位。隔离 HTTP 和累计 551 项离线回归通过。 [农场新手任务和批量动作对照](QQHelper_1547_Function_Parity.md#desktop-farm-tasks)

后续复查确认农场派发器按 RTTI 名称读取启动配置 `p` 映射。现有样本的 300 个相对调用和跳转点未派发动作 51，动作 35 的端点有单独注册证据。网页对动作 51 继续登记原样表单，专项回归通过。 [原版派发和 URL 查找](QQHelper_1547_Function_Parity.md#desktop-farm-tasks)

农牧手机版签到、QQ 闹钟、农场手机转盘和等级评估已接入登录及凌晨分时。等级评估只在首页成功后领奖，牧场手机版次数同时限制签到和闹钟。该批网页依次等待农场福袋、评估和月签。隔离 HTTP 和累计 557 项离线回归通过。后续复核将农场福袋移至独立任务，并发现评估前的三档图鉴活动包。 [手机版活动与等级评估对照](QQHelper_1547_Function_Parity.md#desktop-mobile-rewards) [农场福袋派发](QQHelper_1547_Function_Parity.md#desktop-lucky-bag-dispatch)

农场每周口令已迁入登录及凌晨分时队列。四个原版镜像公开读取返回同一 GB18030 口令，网页可在主备站点间切换并按原版表单提交。隔离 HTTP 和累计 562 项离线回归通过。 [每周口令功能对照](QQHelper_1547_Function_Parity.md#desktop-farm-weekly-gift)

农场 VIP 日礼、扩建和升级已迁入登录及凌晨分时。农场按会员有效期和实际编号执行产量检查、批量收获和枯萎翻地。普通和 VIP 菜地可从右键菜单连续刷经验，按回包共用每日上限，必要时补买 75 粒牧草。菜地独立时钟优先唤醒常规农活，空闲时尝试急速图鉴翻地并读回空地再补种。节气等待跨轮保留。确认无法播种只停农场，修正配置后可手动恢复。农场助手插件已接入按库存选种、逐块延迟收获、阶段和收获前施肥。隔离浏览器验证了暂停时从普通菜地右键连续训练、训练中的菜单禁用及刷满后清地，真实账号写入仍待联验。 [农场 VIP 功能对照](QQHelper_1547_Function_Parity.md#desktop-farm-vip)

牧场普通动物的「捐赠刷经验」已接入原版窝、棚两条手动分支。窝使用肉鸡，棚使用羊，缺幼崽时买 30 只并重读背包，以放养回包中的序号推进下一轮。暂停时可手动执行，手动与后台共用当日上限。隔离浏览器验证了棚训练、忙态及刷满后的同序号清理。实号扣费和经验到账仍待联验。 [牧场手动训练对照](QQHelper_1547_Function_Parity.md#desktop-experience)

牧场后台经验已接入每日与收获后两条入口。自动补栏期间按窝和棚分别等待，每秒检查，超过 60 秒按原版候选顺序选择替换动物。收获后模式由普通补栏流程的最后一个窝空位启动，手动和自动训练共用当日上限及放养回包序号。网页保留结果不明时停止和末轮同序号确认。隔离 HTTP 回放与累计 611 项离线回归通过。 [牧场自动经验对照](QQHelper_1547_Function_Parity.md#desktop-experience)

农场完成每日、翻地后与物理末地牧草补种三条自动经验路径。每日模式使用逐块开关和继承倒查选地，连续训练已复用普通地及 VIP 手动训练的原版回包推进。翻地后模式按当前空地派发，到限清理并恢复原地播种。隔离 HTTP 验证了逐块选择与两轮刷经验请求，累计 614 项离线回归通过。实号扣费及经验到账仍待联验。 [农场自动经验对照](QQHelper_1547_Function_Parity.md#desktop-experience)

牧场旧版签到已接入 `singin_data` XML，按领奖回包的 `id` 查名称和数量。连续礼、首次日礼与后续黄钻奖励分别记入日志，后续明确拒绝且次数减少时按服务端次数继续。隔离 HTTP 和浏览器已验证停工登录与凌晨复用奖励表，累计 617 项离线回归通过。真实账号的奖励到账仍待联验。 [原版签到与奖励表对照](QQHelper_1547_Function_Parity.md#desktop-signin)

牧场状态栏已接入 `$7FB` 对应的经验更新。已确认的原版动作回包实时推进本级经验和等级，今日收益与钱包独立，后续有效首页用于校准。隔离浏览器关闭状态轮询后仍收到跨级通知，未完成的旧授权回包也经过离线验证，累计 620 项离线回归通过。 [原版牧场经验与状态栏对照](QQHelper_1547_Function_Parity.md#ranch-live-experience)

珍珠蚌普通蚌食购买失败后重读自家农场，确认点券低于 300 暂停定时养护，主页确认至少 300 后按原到期时点恢复。金币鱼苗商店与后台补苗共用原版回包中的「锁定」判断，鱼种记录置锁入口仍待定位。隔离 HTTP 复现了购买失败、余额回读、暂停和恢复喂食，累计 622 项离线回归通过。 [鱼塘与珍珠蚌证据及功能对照](QQHelper_1547_Function_Parity.md#desktop-fish-mussels)

指定放养列表已接入自家鱼苗背包与鱼池状态。先列有库存的鱼苗及毛收益，再列符合账号购买条件的目录鱼苗及净收益。同种鱼苗的两行共用一个保存编号。隔离浏览器验证了账号候选筛选、同号两行、排序、单选保存及页面重载。动作 246 已确认在原版表单分派走默认结束，自家和好友鱼池首页继续使用原版动作 249。累计 623 项离线回归通过。 [鱼苗列表及动作分派证据](QQHelper_1547_Function_Parity.md#desktop-fish-mussels)

自动补苗已按原版区分重走背包和直接购买两条回退路径，并按放养后的库存及容量重排未指定的鱼苗。金币购买条件不足时保留原数量并替购 2 号鱼苗。隔离 HTTP 验证了农场开始工作后先放养指定的蓝帝王灯、再放养替代鱼种的蝶鱼库存，最后买四尾蝶鱼直接入池。累计 627 项离线回归通过。购苗资金不足后的农场暂停及手动恢复证据已登记，网页状态仍待对齐。 [自动补苗功能对照](QQHelper_1547_Function_Parity.md#desktop-fish-mussels)

手动购苗和后台补苗收到原版资金或解锁失败提示时仅暂停农场，保留牧场工作。手动刷新数据，或确认售出果实、成鱼、成品并回读仓库后，农场恢复执行。隔离浏览器验证暂停提示与刷新，隔离 HTTP 验证牧场继续请求、未确认出售保留暂停、确认售鱼后先读两区再恢复购苗。累计 630 项离线回归通过。原版后台售果、售种、售鱼各自清除暂停的入口已登记，暂停期间的自动售出仍待接入。 [暂停与恢复功能对照](QQHelper_1547_Function_Parity.md#desktop-fish-mussels)

后台购苗收到「无法解锁」时，原版先进入农场资金恢复，再为当前批次提交一次相同鱼种和数量的购苗。网页已接入顺序，账号授权、农场设置或停工状态变化时取消旧批次。隔离浏览器和 HTTP 验证牧场继续工作、确认售鱼后恢复农场。前后端构建和 870 项后端回归通过。 [后台补苗续购对照](QQHelper_1547_Function_Parity.md#desktop-auto-fish-unlock-retry)

农场后台售果、售种与售鱼已接入登录日常、凌晨、保存设置和两小时派发。购苗暂停时自动售出仍可执行，完成后恢复农场。果实和种子按原版售出名单筛选，零保留数量使用原版批量表单。隔离浏览器验证暂停后从仓库设置只勾选茄子、保存并自动售出，保留未选库存后恢复购苗。累计 633 项离线回归通过。 [自动售出与恢复证据](QQHelper_1547_Function_Parity.md#desktop-fish-mussels)

手动和后台单种售果收到原版「被锁定」回包后，已按当前账号持久化移回保留名单，并继续处理后续品种。批量回包保留现有名单。隔离浏览器验证茄子移除、豌豆继续售出、旧设置面板保存其他字段时保留后台修改，以及重载回显。账户隔离和重建 worker 经过离线验证，累计 634 项离线回归通过。 [单种锁定及配置保存证据](QQHelper_1547_Function_Parity.md#desktop-fish-mussels)

深海指定潜艇加深和零件升级收到明确拒绝后，已按原版递减本轮缓存额度并继续尝试。隔离浏览器从启动农场到回读首页，验证两次加深拒绝、最高级零件拒绝、改用低一档零件和目标深度回显。超时、授权失效与结果不明仍结束本批。前后端构建及 636 项离线回归通过。 [深海升深的原版证据和本地差异](QQHelper_1547_Function_Parity.md#desktop-deep-sea-upgrade)

深海指定潜艇首次使用现有点数达到目标后，已接入原版零件检查。按首页零件库存从高档到低档试用，零件回包中的剩余点数大于零时在目标深度结束。替身验证明确拒绝和成功但剩余点数为零时均继续按本轮库存选件。隔离浏览器验证农场开始后只发一次加深和一次零件转换，随后的首页深度为设定值 6，剩余点数为 3。前后端构建及 637 项离线回归通过。正式账号核验仍待进行。 [深海升深的原版证据和本地差异](QQHelper_1547_Function_Parity.md#desktop-deep-sea-upgrade)

普通牧场图鉴已按原版区分点亮与得星。系列内每种动物收获一次后即可领奖，同一授权内后续历史缺项或零收获保留既有点亮。收获历史不可解码或超时时本轮至多读四次。隔离浏览器验证暂停登录时前三次历史不可读，第四次回包中五种动物各收获一次，按原表单领取 700 金币，牧场余额从 2,000 增至 2,700，今日金币计数保留。前后端构建、640 项离线回归和动作设置审计通过。桌面累计星数与系列计数的重置时机仍待核对。 [牧场图鉴原版证据和本地行为](QQHelper_1547_Function_Parity.md#desktop-ranch-atlas-reward)

普通图鉴的系列领奖和补栏已共用原版累计计数。每次桌面流程成功刷新历史时累加物种和点亮数，已领取标记之后继续有效。隔离服务实测自家收获点亮最后一个物种时仍保留前次累计缺口，读历史和领奖名单后不发领取请求，浏览器余额保持 2,000。替身验证会话重建后的首次计数、已领取编号缺项，以及补栏按累计缺口改选。三星幼崽名单、科研和补栏均已定位为读取星形文本。前后端构建和 642 项离线回归通过。桌面切换账号、重开程序及目录重载的计数生命周期仍待运行对照。 [图鉴计数及消费者证据](QQHelper_1547_Function_Parity.md#desktop-ranch-atlas-counters)

魔法池自动守卫喂养已改用原版 `NCMPAddFood` 表单，从首页出战列表和 `other.xml` 果实目录选取守卫、果实及用量。常规体力补充和通天塔各用各自首页名单，经验果按设置和守卫上限动态选择。隔离浏览器验证普通守卫先使用两档体力果再升级，塔内不补体力开关独立生效，关闭普通喂养后塔内守卫仍可补满并回显。两种手动洗练回归仍通过，前后端构建与 646 项离线回归通过。网页沿用现有十分钟工作轮次，首页重入及正式账号回包仍待核验。 [守卫自动喂养及原版证据](QQHelper_1547_Function_Parity.md#desktop-magic-guard-feeding)

普通守卫喂养已接入工作中的自家数据刷新。确认消耗后回读魔法池首页、守卫和库存，按新数据继续，回读快照重复时结束本次操作。隔离浏览器验证手动刷新立即使用新增经验果、等级回显，以及停工后同一入口只读取。通天塔喂养和两种手动洗练已复跑，前后端构建与 647 项离线回归通过。魔法地块的独立成熟触发条件和六档时点已登记，网页到期唤醒、塔内独立调度及正式账号回包仍待核验。 [首页喂养和重入证据](QQHelper_1547_Function_Parity.md#desktop-magic-guard-home)

魔法土地收获已接到独立计时。按原版作物生长期、种植秒数和六档土地折减算时点，严格超过后以新首页确认并提交一笔批量收获。隔离浏览器验证等号等待、超过一秒提交、回读空地、停工可收获显示和恢复后收下一茬。替身另核对结果未知时，同一批播种保留发送记录。前后端构建、651 项离线回归及动作设置审计通过。空地唤醒自动播种、塔内独立调度和正式账号回包仍待核验。 [成熟时间与收获调度证据](QQHelper_1547_Function_Parity.md#desktop-magic-land-clock)

魔法池的空地唤醒、普通播种、仅用背包及天命与速度优先已接入。普通播种使用原版地块顺序和库存配额，缺种时按类别购买 4、9、1 号种子各一粒。隔离浏览器从第 19 号地块收获走通买入 4 号并提交第二档表单，重新读取首页后显示体力种子。成熟收获和停工过滤也已复跑。前后端构建与 655 项离线回归通过。桌面玄元配额和四类绿液、塔内调度及正式账号成交仍待核验。 [空地、选种与购买证据](QQHelper_1547_Function_Parity.md#desktop-magic-empty-planting)

魔法池桌面玄元优先播种已扣除 `daycount` 与在种玄元，只在最高级空地依次用 15、16 号种子。四类绿液已按原版作物编号、首页顺序、两档土地表单及每笔回包库存执行。隔离浏览器验证玄元只占用一个最高等级空地，随后第 1 与 19 号地各使用一次绿液，库存归零停止，停工刷新只读取。前后端构建、660 项离线回归及动作设置审计通过。 [玄元配额和绿液证据](QQHelper_1547_Function_Parity.md#desktop-magic-xuanyuan-green)

桌面玄元工作循环已修正上期排行奖和每日次数奖的端点对应，按原版每日次数、十进制已领取位和每周积分门槛从高档到低档发送请求。隔离浏览器核对 `2309003` 的零号排行表单、跳过已领的每日第二档、按积分领取两档周奖，以及停工刷新无新增领取。前后端构建、663 项离线回归和动作设置审计通过。玄元首页重入的领奖触发仍待对齐。通天塔首页的出战槽阈值和钻探决策差异已登记。 [玄元领奖原版与本地差异](QQHelper_1547_Function_Parity.md#desktop-magic-xuanyuan-reward)

玄元领奖已接到魔法池首页读取前，播种复用本次已确认的当日进度。普通刷新、到期收获、空地唤醒、绿液和守卫操作后的回读共用账号级队列。隔离浏览器验证工作中手动刷新领取新达成的周奖，停工只读魔法地，并复跑成熟后补种和守卫喂养回读。前后端构建、665 项离线回归和动作设置审计通过。原版日计数的失效恢复及通天塔各动作分支仍待逐项对齐。 [首页触发和配额证据](QQHelper_1547_Function_Parity.md#desktop-magic-xuanyuan-home)

通天塔已按原版首页 `show` 长度和历史最高 10、25、40、60 层依次解锁出战槽。达到指定层时按下限为 6 的规则下降五层，确认操作后重新读取。隔离浏览器验证阵容选 1 个时仍逐次解锁四槽，从 18 层降到 13、8 层，页面显示当前 8 层及最高 60 层，停工刷新无写入。前后端构建、669 项离线回归、原版动作与设置审计通过。阵容转移、36 格探查、Boss 升层、按战斗损血下降和独立工作调度仍待对齐。 [通天塔首页及原版差异](QQHelper_1547_Function_Parity.md#desktop-magic-tower-home)

通天塔阵容已用原版守卫 `index` 和 `cmd=up/down` 替换固定编号及自动占位命令。按空槽、人数、防御和攻击上塔，过滤组队和体力为零的守卫。按钻探次数及避让时段回池，保留不回阵开关。隔离浏览器验证逐槽解锁与降层后只调 7 号进塔，次数归零后恢复魔法池的 7、9 号，塔内喂养和停工刷新已复跑。前后端构建、674 项离线回归及动作设置审计通过。36 格探查、Boss 升层、损血撤退和独立轮次仍待核对。 [阵容转移的原版与本地证据](QQHelper_1547_Function_Parity.md#desktop-magic-tower-roster)

通天塔钻探已按原版 36 格地图及三遍扫描顺序选位，按回包解锁邻格并处理同格揭出战斗。钻探前等待一秒。仅 Boss 模式击败 Boss 后升层，普通模式额外核对三怪和三箱，回阵开关独立控制回阵。隔离浏览器验证第 31 格的两段 Boss 操作、升至第 9 层并重新读取首页，另复跑次数归零回阵。前后端构建、681 项离线回归和动作设置审计通过。战斗失败与损血撤退的设置联动、独立轮次及跨层续刷仍待对齐。 [地图、升层与表单证据](QQHelper_1547_Function_Parity.md#desktop-magic-tower-exploration)

通天塔战败及损血撤退已按原版战斗回包处理。每个回合只累计我方实际 `lostBlood`，保留有符号数值和战后喂养规则。达到点数阈值或战败时，从六层起把当前层保存为撤退门槛并重读下降，五层及以下只关闭刷塔并回阵。隔离浏览器验证 150 点等号触发 8 层降至 3 层，设置持久化并回显，以及第 5 层战败后农场继续运行。前后端构建、686 项离线回归和动作设置审计通过。独立轮次与跨层续刷仍待对齐。 [战斗回包、撤退和设置证据](QQHelper_1547_Function_Parity.md#desktop-magic-tower-battle)

通天塔从工作中的魔法池首页独立排队，同账号只运行一轮，重读确认升降层后立即按新层状态续刷。首轮次数条件与后续已有守卫的分支已分开，退出后按原版时点回访魔法池，回包未确认进展时只回读。隔离浏览器在普通农场周期持续等待时验证由 8 层升至 9 层并以 49 次余量继续钻探，耗尽后返回魔法池。塔内喂养、损血撤退、低层战败和停工过滤已复跑。前后端构建、690 项离线回归及动作设置审计通过。 [独立轮次及原版调度证据](QQHelper_1547_Function_Parity.md#desktop-magic-tower-scheduler)

魔法池已修正两处网页差异。玄元日计数按账号保存，停工刷新及同日回包失败后仍能完成配额扣减。隔离浏览器验证只在第 19 号地播一粒，第 8 号地保持空闲。余额检查或购种回包明确不足时使用农场共用暂停，牧场持续运行。隔离浏览器验证本地余额不足时不购种，服务端明确拒绝后再次暂停，刷新确认余额恢复后购买一粒并播种。前后端构建、692 项离线回归及动作设置审计通过。网页跨日等当天进度，原版冷启动和跨日失效行为及正式账号回包仍待回放。 [玄元缓存](QQHelper_1547_Function_Parity.md#desktop-magic-xuanyuan-cache) [点券不足恢复](QQHelper_1547_Function_Parity.md#desktop-magic-coupon-stop)

桌面魔法竞技场已取消固定守卫和每轮重复请求奖励的路径。从工作中的魔法池首页读取竞技场状态，依原版展示名单、组队排除和攻击顺序补阵，根据已有对手或剩余刷新额度匹配挑战。隔离浏览器验证两名守卫按原顺序上阵、首次匹配被拒后刷新、已有对手直接挑战、日月奖励的不同条件、晶石与剩余次数回显及停工读地。通天塔独立轮次已复跑。前后端构建、696 项离线回归及动作设置审计通过。晶石兑换已定位两段可购及限购标志和原版价格分支，网页迁移与正式账号回包仍待核对。 [竞技场与晶石兑换](QQHelper_1547_Function_Parity.md#desktop-magic-arena)

晶石兑换已接入经典竞技场首页。读取两段可购及限购位，按固定编号和价格处理原版 26 个选项对应的 58 个可请求商品。每笔确认后以 `vt853` 更新余额，保存的中文选项、明确数字编号及原版复选框名均可解析。隔离浏览器验证 99 晶石时只读竞技场，余额达到门槛后按编号 1、17、32、33 提交、明确拒绝后续行、跳过限购和无力支付的商品、余额回显及停工刷新。原版目录、前端选项、后端价格逐项比对通过，另通过前后端构建、699 项离线回归及动作设置审计。正式账号的成交和奖励入账仍待回放。 [晶石商店证据和价格表](QQHelper_1547_Function_Parity.md#desktop-magic-crystal-shop)

魔法池已按原版任务完成次数、已领取次数及积分箱标记领取任务与积分奖励。守卫胜利及每日道具改用历史回包中的时间戳，拾取成功后当前首页延后处理土地。当日道具以北京时间 20 点为边界。会员日礼由农场登录和分时日常按 `drawday` 登记。隔离浏览器验证停工登录会员日礼、任务 2 与 21、积分箱 1 与 3、胜利奖先发、20 点当日道具、随后到期收获及停工只读。晶石商店已复跑。前后端构建、704 项离线回归及动作设置审计通过。土地开垦、升级材料与正式账号入账仍待核对。 [魔法池日常证据](QQHelper_1547_Function_Parity.md#desktop-magic-pool-daily)

魔法土地开垦接入祭坛目录容量与第 1 至 36 块的原版价格，15 级起按 36 块上限派发。升级按第二组、第一组和三档材料门槛执行，网页确认第二组成功后按新材料余额判断第一组。独立比对了各块价格、祭坛目录和每组 54 个槽位的各项材料差一边界。隔离浏览器验证材料不足暂缓第一组、按等额点券开第 35 块、补足后升第一组并开第 36 块及停工只读。前后端构建、709 项离线回归及动作设置审计通过。正式账号实际扣费、入账和高级洗练果实分支仍待核验。 [魔法土地开发证据](QQHelper_1547_Function_Parity.md#desktop-magic-land-development)

魔法池首页的高级洗练果实分支已接入。成功首页的 `newData=0` 触发 `2010013`，沿用 `NCMPHome` 签名表单，按成功回包的 `add` 记数量，然后立即重跑玄元与魔法池首页。同一零标记继续返回时，已确认或结果未知的领取等待状态更新。首页 `ecode=-1` 会清空土地缓存并合并一分钟工作重试。隔离浏览器验证了停工读取、开工领奖、旧标记持续时只读及新标记到达以后才恢复日常，另复跑土地开垦和通天塔。离线时钟验证满 60 秒恢复。前后端构建、712 项离线回归及动作设置审计通过。正式账号的首页标记变化和奖励入账仍待核验。 [洗练果实](QQHelper_1547_Function_Parity.md#desktop-magic-home-refine-fruit) [一分钟回读](QQHelper_1547_Function_Parity.md#desktop-magic-home-retry)

时光农地扩地或升级成功后立即重读首页，在地块数或土地位值增加后用新条件同轮续派。桌面工作入口在扩地未成功时查询升级条件，按原版设置位值提交；进入土地日常时使用新首页的地块、任务和余额。隔离浏览器从保存设置开始，验证 1899 银子时跳过扩地、下一轮同次开工从 27 块扩到 30 块、升四级后领取新首页出现的任务 91、地块回显及融合入口。替身补充覆盖连续升级、回读状态未推进及两入口并发。前后端构建、714 项离线回归及动作设置审计通过。网页合并原版扩地例程内和调用方发起的首页重入，正式账号扣费及原版实际请求时序仍待联验。 [时光农地证据及本地对照](QQHelper_1547_Function_Parity.md#desktop-time-land-growth)

时光 NPC 问答接入原版两组主备地址。REA 确认桌面启动先按配置或探测耗时选站，检查不到 `NewURL` 时翻转主备标志，问答复用该标志。网页在查询题目时判断站点能否返回有效选项，之后优先使用最近成功站点，确认后的有符号反馈发回提供该题选项的站点。隔离浏览器验证从保存开关到第一主站 503、第一备站选项无效、第二主站给出 3、单笔提交及回报；替身补充覆盖第四站、全部无答案及期间选站变化。前后端构建、716 项离线回归及动作设置审计通过。正式账号的答题、奖励及桌面启动选站时序仍待联验。 [站点切换证据与本地对照](QQHelper_1547_Function_Parity.md#desktop-time-npc-answer-hosts)

农场和牧场自动休息结束时分别清除本侧休息标志，原版随后把本侧小手查询投递给任务池。网页已在到期时独立查询并更新既有小手列表，常规工作同时恢复。安全模式保留后台好友查询门控，停工和授权切换撤销旧结果。隔离浏览器验证第 2 分钟农场恢复、第 3 分钟牧场恢复，各出现一笔小手状态请求，表格显示正确的好友和状态且可以关闭。替身验证等号到期、重复计时信号与等待名单时停工。前后端构建、718 项离线回归及动作设置审计通过。原版好友队列联动、列表排序和赶产字段待实号联验。 [休息恢复及小手读取证据](QQHelper_1547_Function_Parity.md#desktop-rest-small-hands)

农牧一键设置已按原版的两套 `OneKeySetChanging` 恢复。默认和安全开启偷取延时，秒偷关闭，保存时保留扫描周期、休息与延时数值。原版农场安全档按 `NCOneKeySet=2` 跳过成熟候选派发，网页现在对好友土地和鱼塘执行对应门控，定期小手状态变化仍会触发读取。隔离浏览器逐侧验证三个档位和保存重开，替身验证土地与鱼塘到期后的回访门控。前后端构建、719 项离线回归及动作设置审计通过。网页全局安全开关保留后台巡检门控，牧场独立候选队列与桌面时序仍待对齐。 [原版一键设置和运行分支](QQHelper_1547_Function_Parity.md#desktop-one-key-mode)

牧场好友的独立定时回访已接入普通动物阶段快照。替身及隔离浏览器验证初次小手读取后第 11 秒只回读到期好友、赶产确认后等满 15 秒再回读并按新产物状态提交一次。定时与周期巡检共用好友处理及互斥，安全档暂停定时派发，关闭工作许可后忽略迟到的结果。前后端构建、722 项离线回归及动作设置审计通过。原版本机缓存、候选优先级、部分饥饿及补草分支与正式账号回包仍待对照。 [牧场好友阶段时点及赶产回读](QQHelper_1547_Function_Parity.md#desktop-ranch-friend-clock)

牧场好友缓存已补齐重启恢复。REA 定位原版 `Animals` 的逐动物行读写，并确认缓存的阶段时间和读取时间会用于重新选择候选。网页按本地账号、登录 UID 和好友 UID 持久化已确认的读取时间及调度时点，当前授权取得的名单限定回访对象。回读前用条件更新认领候选，确认非好友或删号后清除对应缓存。隔离浏览器使用同一份 SQLite 两次重启实际后端，分别恢复成长时点和赶产后的 15 秒时点。替身验证同时加载同一候选时只有一个执行器派发，并覆盖账号隔离及删除。前后端构建、723 项离线回归及动作设置审计通过。桌面逐动物缓存格式、候选优先级和正式账号阶段回包仍待对照。 [缓存读写及恢复](QQHelper_1547_Function_Parity.md#desktop-ranch-friend-cache)

牧场手动补满牧草已接入原版首次回读。REA 在 `N8Click` 确认补草调用返回后直接投递好友队列，读到有效首页后按好友设置处理。网页的多选、右键和详情共用入口，业务拒绝也触发回读，详情使用该次回包。牧场工作中遵循当前好友设置和权限，停工只读取，授权变更时结束旧批次。隔离浏览器验证三个入口和工作中赶产，前后端构建及 725 项离线回归通过。桌面快速偷产物后等待一秒重入的分支和正式账号回包仍待对照。 [手动补草后的回读](QQHelper_1547_Function_Parity.md#desktop-ranch-manual-feed-refresh)

牧场偷产物已对齐原地重发和一秒重读。REA 确认非零 `ecode` 最多原地重发一次，发出偷取后独立进入一秒重读，继续与否依据同一好友的新首页。网页的定期巡检、成熟定时和手动补草共用该流程，停工或授权切换后停止续读。隔离浏览器验证补草、业务回包重发、赶产和一秒读回的请求顺序及最终牧草量，后端构建与 727 项离线回归通过。已纠正原版五个整分钟受限门槛的记录，网页最短六秒阶段回访规则和正式账号回包仍待对照。 [偷产物原地重发及一秒回读](QQHelper_1547_Function_Parity.md#desktop-ranch-steal-reentry)

牧场好友成熟计时已按原版候选选择重新计算。REA 确认阶段转换、按时间排序、每位好友取一只动物，以及相对首项不足 15 秒的未来候选合并到较晚时点。网页取消六秒下限，赶产确认后指向 15 秒产物回读。旧 SQLite 时点可继续使用，下一次读到新首页后切换为新算法。隔离浏览器验证第 2 秒和第 16 秒的候选合并至第 16 秒，两次实际后端重启分别恢复独立的 2 秒候选及赶产后 15 秒回读。后端构建、728 项离线回归与动作设置审计通过。原版临期提前补草、长期未读和受限分支及正式账号回包仍待对照。 [成熟候选与赶产回读](QQHelper_1547_Function_Parity.md#desktop-ranch-friend-clock)

牧场好友自动补草已移到定时器。REA 确认从选中动物及好友草量判断，校验自家草量和猎人状态，再按四棵每只饥饿动物或无饥饿时五棵发请求，随后投递同一好友回读。网页把补草量和守卫标记纳入 SQLite 观察记录，旧库保留到期时点，有新首页后计算待补草量。隔离浏览器验证自家库存四棵时等待，实际后端重启后以五棵库存恢复候选，为两只饥饿动物补八棵，之后回读一次。后端构建、731 项离线回归及动作设置审计通过。桌面的长期未读、阶段回访受限分支及正式账号回包仍待对照。 [好友定时补草](QQHelper_1547_Function_Parity.md#desktop-ranch-cached-feed)

牧场已接入按 UID 计算的迟到回访。REA 确认 `60 × (1 + UID % 24) + UID % 60` 的整分钟门槛由候选动物读取时刻起算。网页使用完整 UID 计算，提前一次读取失败后继续保留晚些时候的时点，确认的新首页重算下一次回访。已知偷取限制期间保留阶段候选，满 360 秒后恢复。隔离浏览器与实际 SQLite 验证第 2 秒读取失败、重启后第 3599 秒等待、第 3600 秒只读同一好友一次。后端构建、734 项离线回归和动作设置审计通过。冷启动旧库保留既有时点，收到新首页后再补算迟到回访。农场侧长期休眠唤醒、另一活动时刻字段及桌面首次门控仍待对照。 [迟到与受限回访](QQHelper_1547_Function_Parity.md#desktop-ranch-overdue-friend)

农场已能唤醒休眠牧场好友。REA 在农场成熟检查中定位到按完整 UID 匹配、按整小时判断牧场上次读取和置位的分支，随后由牧场独立派发。网页只使用已有农场快照触发，农场停工后保留已置位目标，牧场工作时在 SQLite 原子领取。旧动物快照可恢复活动期限，同一秒内的失败尝试不会被第二个执行器重复派发。隔离浏览器从旧格式 SQLite 快照验证两小时边界、农场停工后启动牧场才读回，以及同 QQ 不同 UID 的分辨。后端构建、736 项离线回归及动作和设置审计通过。原版牧场另一活动时刻 `+0xa0` 的来源与正式账号回包仍待对照。 [农场唤醒休眠牧场好友](QQHelper_1547_Function_Parity.md#desktop-farm-ranch-wake)

牧场飞鸟求助由栖息大树按助阵槽和额度独立派发，普通好友巡检移除了未使用回包的候选查询。同分时依照原版 JSON 遍历次序选择。补草、偷取和赶产表单省略空 `nick`，自家赶产也省略目标 `uId`。REA 复核了好友回读后的自动送礼调用及无条件跳转，当前样本不会提交送礼。隔离浏览器分别验证候选查询与求助只提交各一次、同分顺位，以及工作中补草、偷取重发和赶产的真实表单。后端构建、738 项离线回归及动作和设置审计通过。飞鸟回包包含「不足」后对独立到期检查的门控仍待对齐。 [飞鸟求助](QQHelper_1547_Function_Parity.md#desktop-ranch-bird-help-wire) [牧场写入字段](QQHelper_1547_Function_Parity.md#desktop-ranch-write-fields) [好友礼物停用](QQHelper_1547_Function_Parity.md#desktop-friend-gifts-disabled)

飞鸟独立到期检查已接入原版的不足标记。自家飞鸟收取、派遣、助阵收取和求助失败时检查原始回包，包含「不足」便暂停独立计时，等成功的大树首页恢复。当前批次可继续处理其他候选，排队中的计时请求也会再检查标记。隔离浏览器验证到期时无首页请求、手动刷新失败继续等待、首页成功后恢复，以及第二只飞鸟随后由独立计时器收取。后端构建、740 项离线回归及动作和设置审计通过。同轮动作回包对回读的覆盖顺序、代管期的自家飞鸟到期回读与正式账号回包仍待对齐。 [飞鸟不足标记与到期检查](QQHelper_1547_Function_Parity.md#desktop-ranch-bird-shortage)

栖息大树已对齐同轮回读标记及代管到期。助阵收取结果覆盖此前的飞鸟升级和自家收取，后续派遣成功可重新触发回读。大树单独升级确认后直接更新等级及容量。代管期间自家飞鸟到期仍可触发首页，继续代管时跳过自家收取和派遣。隔离浏览器验证助阵失败覆盖回读并显示新的大树等级、代管到期只有读取、代管结束后恢复写入和回读，并复跑不足暂停和手动升级流程。后端构建、743 项离线回归及动作和设置审计通过。另定位原版派遣金币停工分支，停工恢复、同轮占槽和正式账号回包仍待联验。 [同轮动作的首页回读](QQHelper_1547_Function_Parity.md#desktop-ranch-bird-round) [代管中的到期回读](QQHelper_1547_Function_Parity.md#desktop-ranch-bird-managed-clock)

飞鸟派遣金币回包已接入牧场停工和恢复。网页在解析业务结果前检查原始回包「金币」，撤销本轮的牧场工作许可。自家手动刷新、配置的定时刷新及幼崽或副产品出售收尾可以恢复。派遣使用同一首页的占槽数遍历候选，由服务端决定刚满时的后续请求。同一套隔离场景核实了农场继续运行、手动和定时恢复、出售回读后恢复，以及仅有一个空位时第二只候选收到槽满回包。后端构建、745 项离线回归和动作设置审计通过。收到金币回包后原版已进入批次的剩余请求及正式账号扣费仍待对照。 [派遣金币停工与恢复](QQHelper_1547_Function_Parity.md#desktop-ranch-bird-coins-stop) [派遣与容量](QQHelper_1547_Function_Parity.md#desktop-ranch-bird-dispatch-slots)

飞鸟金币停工时已开始的大树任务继续运行。REA 确认派遣的低层入口只检查代管，六段遍历在处理回包后继续推进，确认动作仍可触发首页回读。网页立即暂停牧场其他工作，当前大树任务按原顺序处理剩余候选，手动停工或工作许可变化可取消未发送的请求。隔离浏览器验证同批第一笔金币、第二笔成功后回读一次，整批金币时仍遍历候选并保持暂停。替身验证手动停工取消节拍等待中的请求和其他任务许可隔离。后端构建、747 项离线回归及动作和设置审计通过。重复首页的递归边界和正式账号扣费仍待对照。 [金币停工后的当前批次](QQHelper_1547_Function_Parity.md#desktop-ranch-bird-coins-inflight)

牧场好友回访已接入原版四次限制和繁忙暂停。详情查看、普通巡检、到期回访和补草回读共用每账号、每完整好友 UID 的读取状态。同目标在已有读取时不重复派发，第四次限制后定时和农场唤醒跳过该好友。游戏日与早间重置清除暂停标记，普通回包清除计数。隔离浏览器验证第五次不发包、相邻长 UID 独立及跨日恢复，另复跑两小时唤醒和补草后重入。后端构建、749 项离线回归及动作和设置审计通过。休眠判断中 `+0xa0` 的写入来源与正式账号回包仍待核证。 [好友限流与繁忙暂停](QQHelper_1547_Function_Parity.md#desktop-ranch-friend-enter-limit)

牧场好友普通到期回访已接入原版的首次置位。距成熟不足 20 秒时准备下一拍，首次看到已到期的普通候选也先置位。已按 UID 到点的迟到回访仍可独立派发，已置位的普通候选检查猎人和六分钟受限时间。网页每拍只判定同一好友一次，重启从原观察记录恢复时间后重新置位。隔离浏览器验证 20 秒边界、首次到期只置位、下一拍回读和赶产，并复跑第 3600 秒迟到回访及缓存补草。后端构建、751 项离线回归和动作及设置审计通过。好友对象 `+0xa0` 的来源与终态候选的组合行为仍待核证。 [牧场好友首次定时判定](QQHelper_1547_Function_Parity.md#desktop-ranch-friend-clock-arm)

牧场打蚊和收便便按原版回包字段判断帮忙上限并累计收益。`code=0` 且 `direction` 包含「好友列表」时暂停后续读取该好友，已开始的清理批次仍提交剩余槽位。牧场清理对无法读取的回包应用四次上限，英文 `ErrNotFriend` 文本不再中断牧场清理。隔离浏览器验证回包异常后发送两个打蚊槽位和两个便便槽位、相邻长 UID 继续执行并重试相同槽位、实际奖励进入今日统计，以及跨游戏日恢复读回。后端构建、754 项离线回归及动作、设置和窗体审计通过。超时后动作的服务端实际执行情况和正式账号奖励待联验。 [牧场清理异常与收益](QQHelper_1547_Function_Parity.md#desktop-ranch-cleanup-reply)

牧场计时器已接入白名单好友的直接赶产。开启不帮白名单且普通赶产设置允许时，使用已到期的缓存候选提交 `Post`，更新该动物并重新选择下一只候选。SQLite 保存选中的位置，兼容已有动物快照。隔离浏览器验证第 2 秒和第 17 秒各有一笔 `serial=-1` 的真实表单，业务拒绝也更新缓存，另复跑普通回访和缓存补草。终态动物已验证只在活动期内按 UID 计算的时点迟到回读。`TMCUser +0xa0` 已确认分配时清零，运行期是否间接写入及未读好友的启动派发仍待核对。后端构建、756 项离线回归及动作和设置审计通过。 [白名单定时赶产](QQHelper_1547_Function_Parity.md#desktop-ranch-cached-whitelist-post)

牧场计时器已接入未读好友的启动派发。农场好友名册有效返回、牧场名单与本地观察记录就绪后，计时器独立补读未读好友。手动详情会保存同一条读取记录，SQLite 约束并发执行器在同一秒只派发一次。隔离浏览器验证延迟名册、关闭小手、低等级、失败后的次秒续读和手动已读跳过，并复跑白名单赶产、繁忙暂停及农场两小时唤醒。后端构建、757 项离线回归及动作、设置和窗体审计通过。另在原版 `0x6f3184 → 0x6f3477` 定位到农场选中到期作物且判定好友不活跃时向同 UID 牧场传播 `+0xce`，网页尚未接入该抑制分支。 [未读好友派发](QQHelper_1547_Function_Parity.md#desktop-ranch-friend-first-read)

农场判定好友不活跃后，已按原版向同 UID 的牧场同步一次休眠标记。启动补读跳过已置位的好友，新的动物快照和重选缓存候选会用购买时间、饥饿及终态复核标记。隔离浏览器验证农场停工后标记仍有效，同 QQ 的相邻 UID 独立补读，手动查看可更新动物和牧草。另复跑农场两整小时唤醒和普通未读派发。后端构建、759 项离线回归及动作、设置和窗体审计通过。`+0xa0` 是否存在运行期赋值及正式账号的活动时间回包仍待核证。 [农场向牧场同步休眠](QQHelper_1547_Function_Parity.md#desktop-farm-ranch-dormancy)

普通好友赶产已按原版把回访排程和奖励确认分开。赶产返回后更新实际提交的首只动物，将下一次检查排在 15 秒后，当批清理继续。自家和好友赶产对无法读取、超时及 `ecode=-10000` 回包最多提交四次。隔离浏览器验证真实表单重试、业务拒绝后第 15 秒回读且经验不入账，并复跑白名单直接赶产及牧场清理异常。后端构建、761 项离线回归及动作、设置和窗体审计通过。另定位 `TMCUser +0xa0` 的第三个直接消费者，原版定时刷新用活跃好友数量调整操作次数警告门槛。运行期赋值、计数消息的完整映射和实号业务回包待核证。 [赶产回包与回访](QQHelper_1547_Function_Parity.md#desktop-ranch-post-follow-up) [活动字段和频率判断](QQHelper_1547_Function_Parity.md#desktop-ranch-activity-time)

已接入牧场每账号的本地操作计数和定时频率提示。后台对照原版七项不计数动作及两项当日经验门控，从已确认的好友快照计算活跃数，在定时刷新后按原版公式比较。首次刷新记录基准，触发后 60 秒显示提示。隔离浏览器验证取消后继续工作，确认后停止牧场、清零计数并保留农场工作。前后端构建、763 项离线回归及动作、设置和窗体审计通过。原版的详细发包日志、另一活动时点 `+0xa0` 的运行期赋值和正式账号样本待核验。 [牧场本地操作频率警告](QQHelper_1547_Function_Parity.md#desktop-ranch-operation-frequency)

已接入农场每账号的本地操作计数和定时频率提示。原版按二十三个动作编号排除计数，普通种植与时光播种各用自己的当日经验标志，时光播种还查限购作物目录。网页从当前好友名单的活动、作物及鱼塘快照计算活跃数，定时刷新后应用同一门槛。隔离浏览器验证首次记录基准，第 59,999 毫秒仍无警告，满 60 秒显示，取消继续工作，确认停止农场并清零，牧场继续运行。前后端构建、766 项离线回归及动作、设置和窗体审计通过。网页使用农场场景内提示和共用 QQ 会话，等待期间的原版详细日志、经验标志跨进程恢复与正式账号样本待核验。 [农场本地操作频率警告](QQHelper_1547_Function_Parity.md#desktop-farm-operation-frequency)

已确认原版把农牧三个当日经验标记随 `temp.dat` 保存，换日清零，农场今日经验栏可手动清除两项农场标记。网页的操作计数与训练门控改用同一套按账号和游戏日保存的标记。隔离浏览器通过实际 CGI 替身写入三项标记，重启后台后验证计数继续使用当天标记，再通过农场今日经验按钮清两项农场标记并保留今日经验及牧场状态。时光播种的「土地上有作物」拒绝也已按原版更新标记。前后端构建、767 项离线回归及动作、设置和窗体审计通过。完整时光训练流程、该入口的其他农场限额检测分支及正式账号回包待核验。 [农牧当日经验上限保存与手动复位](QQHelper_1547_Function_Parity.md#desktop-daily-experience-limits)

时光农场已按原版在限购播种后选第一块启用播种的剩余空地，用实际 `landid` 连续翻地播牧草。缺种买 75 粒并回读背包，刷满用同一地块收尾翻地后回读时光首页，下一工作轮恢复该地配置的种子。隔离浏览器通过真实后端设置入口和模拟 CGI 回包验证了整条流程，暂停第一轮训练回包时验证牧场仍可发包。替身测试另覆盖已知缺种回读、写入超时及跨日中止。前后端构建、769 项离线回归及动作、设置和窗体审计通过。正式账号的扣费、经验到账及拒绝回包仍待联验。 [时光农地翻地刷经验](QQHelper_1547_Function_Parity.md#desktop-time-farm-experience)

已接入农场好友帮忙、普通偷菜和偷鱼限额。帮忙累计四个不同好友的零经验成功回包，偷菜与偷鱼各按三次连续限额回复暂停。普通偷菜与节气上限的作用范围已按原版拆开。隔离浏览器验证到限后同轮停止相应的好友写请求，自家除草继续，手动复位与换日可恢复。QQ 分时复位按原版保留节气计数。前后端构建、771 项离线回归及动作、设置和窗体审计通过。原版好友礼物的两个限额字段属于停用路径，保留证据。另定位到原版农场今日收益的六个累计字段，本地农场首页仍把总经验和钱包余额当作日统计。 [好友限额](QQHelper_1547_Function_Parity.md#desktop-farm-friend-limits) [农场今日收益](QQHelper_1547_Function_Parity.md#desktop-farm-daily-revenue)

已按原版位表接入农场今日经验、金币和点券的两组累计。作物和鱼按目录售价折算。运输机交单按等级和活动计算加成，节气交单读取回包奖励，小摊货架收款按自家货架币种入账。状态栏以「+」显示两组今日收益，另显示累计经验和钱包余额。隔离浏览器经实际后端和模拟 CGI 验证了记账、重启恢复、手动复位经验上限及按游戏日清零。前后端构建、774 项离线回归及动作、设置和窗体审计通过。正式账号回包待联验。 [农场今日收益](QQHelper_1547_Function_Parity.md#desktop-farm-daily-revenue)

已核对并替换农场家族的旧工作轮。原版先读团队首页与家族首页，按实际家族编号、待审批数量、成员贡献记录和申请人等级提交。签到、任务、摇钱树、贡献及仙币分别使用已确认的资格与商品槽位。隔离浏览器验证开工和手动刷新两条入口、签名表单、超长成员编号及 11 点摇钱树边界。前后端构建、778 项离线回归及动作、设置和窗体审计通过。正式账号的申请变化、装备商品编号组合和兑换到账待联验。 [桌面农场家族](QQHelper_1547_Function_Parity.md#desktop-farm-family)

农场体力溢出、贝壳换肥、每日神铸和图鉴系列领奖已接入原版条件。体力补领和贝壳兑换使用服务端实际槽号，免费神铸独立于自动耗材开关。图鉴按目录成员和收获历史判断，核对已领清单后才提交系列编号。隔离浏览器验证签名表单、关闭自动时仍免费铸造，以及最后一季收获后回读两组仓库再领奖并更新钱包。前后端构建、781 项离线回归及动作、设置和窗体审计通过。正式账号的回包与到账待联验。 [农场其他日常奖励](QQHelper_1547_Function_Parity.md#desktop-farm-daily-rewards)

年费黄钻与 VIP 的普通肥补领已按背包数量补至 99999，自动和手动共用原版资格与分批表单。自家供奉金币按首页四类摆件判定，接入登录、分时和手动刷新。隔离浏览器验证 VIP 自动分批、关闭自动后年费黄钻手动分批、普通黄钻未发请求及仙皇供奉金额。后端构建、784 项离线回归及动作、设置和窗体审计通过。正式账号的会员配额、到账和供奉回包待联验。 [农场日常奖励](QQHelper_1547_Function_Parity.md#desktop-farm-daily-rewards)

运输机手动交单、成品显式刷新和手动出售收尾已共用原版的开工与登录门槛。自动休息和补苗暂停允许检查超额成品。隔离 x86 回放和浏览器验证自动休息期间右键交单后出售 3 件，停工后交单只回读。前后端构建及 871 项后端回归通过。 [运输机手动交单与自动休息](QQHelper_1547_Function_Parity.md#desktop-transport-sale-rest)

自动出售收到明确拒绝或部分成交后，网页已按原版更新成品缓存，成交记录使用服务端确认数量。仓库、秘方和运输订单共用缓存。隔离浏览器验证两条成品的缓存均为 3、需要 4 件的订单显示缺货，停工刷新后回到服务端返回的 5 和 12。另验证秘方显式刷新保持只读。前后端构建及 872 项后端回归通过。库存目标在回包期间变化时的规则、原版缺码与超时，以及真实账号库存仍待核对。 [自动出售后的共享成品缓存](QQHelper_1547_Function_Parity.md#desktop-workshop-stock-cache)

已复刻自动出售回包时重读库存目标。隔离 x86 回放验证目标可上调或下调，缓存最多保留回读时的库存量。已有请求保持原数量，后续成品按新目标和开关重新计算。可读对象缺少 `code` 时继续处理，成交数量只记录有确认值的回包。隔离浏览器和实际设置入口验证在途变更和订单资格，前后端构建及 874 项后端回归通过。实际超时后的服务端回包与成交仍待联验。 [自动出售的目标与结果码](QQHelper_1547_Function_Parity.md#desktop-workshop-sale-target-reply)

动作 `NCWorkSale` 已接入原版最多四次尝试的重试流程。隔离 x86 回放验证三类异常均回跳，每次重试前等待一秒并沿用成品编号及数量，最后一份原始回包返回出售例程。第四次为可解析超时对象时，自动处理更新本地库存并继续。第四次仍不可读时等待仓库回读。隔离浏览器验证运输机上的四次尝试、期间修改设置及下一成品按新目标发包，另复跑手动出售收尾。前后端构建及 877 项后端回归通过。正式账号实际成交和库存仍待核对。 [成品出售重试及验收](QQHelper_1547_Function_Parity.md#desktop-workshop-sale-retry)

栖息大树已按原版由本次求助和自动动作结果决定同轮回读。相同首页会重新评估候选，重复未登记的首页继续登记。隔离 x86 回放验证 12 次重建列表及失败后返回，隔离浏览器验证两次登记、连续十次相同派遣确认后第十一笔拒绝并结束。另复跑代管到期和金币不足后当前批次的剩余派遣。前后端构建及 880 项后端回归通过。真实账号的金币、占槽、金钻扣费及果实到账待联验。 [飞鸟首页重新进入](QQHelper_1547_Function_Parity.md#desktop-ranch-bird-reentry)

派遣确认后按牧场时钟给所选飞鸟记入四小时倒计时，失败或缺登记字段的首页保留上次飞鸟状态和占槽。购买差额确认后保留上次库存和金钻，升级确认后才扣除配方材料。右键升级按原版使用现有行和材料，移除提交前额外的首页请求，确认后同轮回读并执行到期和配置动作。隔离 x86 回放验证写入字段与回读入口，隔离浏览器验证首页失败后显示 240 分钟，刷新成功后改为回包的 239 分钟。右键升级场景复现升级后收取另一只到期飞鸟并回读，以及刷新牧场后金钻从 80 更新到 50。前后端构建及 883 项后端回归通过。实号回包待联验。 [飞鸟动作确认后的本地状态](QQHelper_1547_Function_Parity.md#desktop-ranch-bird-action-cache)

时光农地扩地成功后先完整执行扩地例程内的首页，再按原版回到各层调用方的首页。升级按报价顺序使用该批进入时的银子和能量，允许服务端判定同目标的多条报价。隔离 x86 回放复现 27 至 30 块的扩地与回读、失败后继续外层读取，以及 `8、4、2、8` 的原版升级请求顺序。隔离浏览器从保存设置开始验证四级地回显、任务 91 与外层新出现的任务 92 分别到账，以及融合入口。前后端构建及 884 项后端回归通过。真实账号的扣款与回包待联验。 [时光农地两次回读与升级报价](QQHelper_1547_Function_Parity.md#desktop-time-land-reentry)

时光农地首页新增原版任务 7 的两轮施肥，按 `3-count` 处理普通肥和有机肥候选，跟已完成任务领奖一起在收获前按首页顺序派发。原版 x86 回放覆盖原始编号、背包顺序、缺肥扣名额、业务拒绝和两轮可能选择同一地块。隔离浏览器验证开工后先后领取任务 81、施普通肥和有机肥、领取任务 82，再批量收获。前后端构建及 886 项后端回归通过。网页沿用已有领奖开关，真实账号的肥料用量、任务进度与奖励回包待联验。 [时光任务施肥证据](QQHelper_1547_Function_Parity.md#desktop-time-farm-task-fertilizer)

精灵花园右键用药改为从缓存取档，确认后仅扣一件本地计数，常规刷新再读取精灵等级和道具实际数量。花园首页拒绝保留缓存，进入背包读取则先清零，日常补玩具后也使用同一库存。登记的内层首页调用按原版保护分支跳过，由下次常规刷新载入精灵。隔离 x86 回放验证三档扣减及读取保护，隔离浏览器验证 220 瓶使用 200 瓶后显示 219、首页拒绝保留、背包拒绝清零及恢复后的 20 瓶和新等级。前后端构建及 888 项后端回归通过。实号经验、注册和库存回包待联验。 [精灵药水核对](QQHelper_1547_Function_Parity.md#desktop-ranch-sprite-potion-cache)

深海派遣使用原版四次尝试与最终回包，库存差分支保留本地更新而由后续常规首页同步服务器时间。派遣 `-11` 先即时回读，外层仍按原来的标记回读。缺油标记进入当次计时回读。隔离 x86 回放验证三类派遣的标记、艇状态和重试边界。隔离浏览器验证四次同艇同海域请求及两次首页、另从开工和手动刷新验证库存差分支的本地燃油 35 与服务器燃油 15。前后端构建及 891 项后端回归通过。真实账号派遣、返航与结算回包待联验。 [深海派遣证据](QQHelper_1547_Function_Parity.md#desktop-deepsea-dispatch-cache)

深海返航和结算按原舰队顺序逐艇取时，沿用同艇最多四次请求。成功全量更新矿石库存，`-10` 仅清本艇计时，状态以有效首页为准。移除了网页在成功与可读拒绝后附加的五秒冷却。第四次仍不可读时，网页暂停当批剩余写入并回读首页，对本艇仍保留五秒间隔。隔离 x86 回放验证原版时间与回包分支，隔离浏览器验证开工后原艇号重试、首页拒绝后继续及结算后回读待命。前后端构建及 894 项后端回归通过。真实账号返航与结算待联验。 [深海返航和结算证据](QQHelper_1547_Function_Parity.md#desktop-deepsea-arrival-cache)

深海订单首页、提交和重抽使用原版最多四次发包，提交和重抽保持同一槽号。自动写入收到明确拒绝后继续后续槽位，手动重抽明确拒绝后也调用首页。有效回包全量覆盖矿石，提交按实际金币及经验回包更新。隔离 x86 回放验证回包分支与等号到期，隔离浏览器验证手动重抽四次、自动拒绝后提交下一槽、金币由 17 增至 24 和到期回读。网页保留关闭自动提交时的手动回读，以及连续不可读后的写入等待。前后端构建及 898 项后端回归通过。正式账号的成交和冷却回包待联验。 [深海订单证据](QQHelper_1547_Function_Parity.md#desktop-deepsea-order-replies)

深海商店在订单读取后查询，商品勾选只影响兑换。两组掩码各自处理 32 号。单笔兑换最多请求四次，确认后按目录扣金币并全量更新矿石，零件库存由有效深海首页更新。隔离 x86 回放验证两组扫描、余额等号、成功扣款及拒绝后的库存。隔离浏览器验证商店设置、四次同号请求、32 号第二次拒绝后仍兑换 44 号和金币 300 至 0。网页保留连续不可读后暂停剩余兑换及回读首页。前后端构建及 900 项后端回归通过。正式账号的限购掩码、成交和奖励待联验。 [深海商店证据](QQHelper_1547_Function_Parity.md#desktop-deepsea-shop-transaction)

深海开通、潜艇解锁和订单槽解锁按原版表单最多尝试四次。开通请求返回后直接回读。解锁按潜艇和订单槽顺序检查，任一成功都先回到深海首页，订单槽位数在解锁批次结束后的订单查询中更新。隔离 x86 回放验证等级和金币门槛、缓存写入时机及原版回读分支，隔离浏览器验证开通拒绝后继续、潜艇拒绝后转订单、订单成功后重新检查潜艇，最终回显两艘艇、两个订单槽和 1,000 金币。网页保留手动读取建立缓存，以及回读无进展时结束当批。前后端构建及 905 项后端回归通过。正式账号开通与解锁待联验。 [深海开通与解锁证据](QQHelper_1547_Function_Parity.md#desktop-deepsea-unlock-reentry)

指定潜艇升深的两类请求按原版表单最多尝试四次。最终可读拒绝消耗对应的本地点数或零件缓存，成功重建矿石库存。零件未产点时可在本轮继续派遣和返航。升深例程返回正数深度时回读首页。隔离 x86 回放验证原版的缓存更新和回读标记，隔离浏览器验证两种请求各重试四次、先处理 8 号艇返航、9 号艇到达深度 7 后仍选零件并回读。网页保留最终不可读或深度无进展时的回读和短暂等待，设置改变会取消旧目标重试。前后端构建及 910 项后端回归通过。正式账号的升深与耗材回包待联验。 [指定潜艇升深证据](QQHelper_1547_Function_Parity.md#desktop-deepsea-upgrade-cache)

深海油桶刷新和领取按原版表单最多尝试四次。刷新保留桶位并重置本轮统计，领油可读拒绝计零并继续。缺油标记优先检查付费库存，领取成功后清除，再检查后续免费桶。领油日志恢复当前余额、两种扳手、单次上限与跨日清零的累计值。隔离 x86 回放验证原版循环、扳手更新和跨日累计，隔离浏览器验证刷新被拒后继续领油、第 2 桶用满四次后继续第 3 桶，燃油从 10 增至 80。网页保留第四次仍不可读时结束当前油桶循环。前后端构建及 914 项后端回归通过。正式账号的领油和付费扳手扣减待联验。 [深海油桶证据](QQHelper_1547_Function_Parity.md#desktop-deepsea-fuel-cache)

深海面板补齐当前与升级所需经验、已解锁海域范围、潜艇槽位和真实艇号、探索深度加成及四项属性。潜艇到期区分可返航和可收获，订单用已确认矿石库存判断是否可提交，艇队与订单一起切换倒计时和绝对时间。逐项核对了原版 71 个等级门槛与兜底值，隔离浏览器验证新增字段、提示和时间切换。前后端构建及 916 项后端回归通过。正式账号属性回包待验收。 [深海面板证据](QQHelper_1547_Function_Parity.md#desktop-deepsea-view)

深海潜艇表与订单表实现原版的首次降序、每次点表头反向、数字与日期时间比较和 GBK 文本顺序。两表分别记住方向，成功回读后恢复原数组顺序。原版手动刷新使用排序后的行位置，网页使用该行原始订单槽号。隔离 x86 回放验证原版方向和比较参数，隔离浏览器验证两表排序、换列反向、读回重置，以及把 3 号订单排到首行后发送 `id=3`。前后端构建与 916 项后端回归通过。正式账号的刷新回包待联验。 [深海表头与订单槽位证据](QQHelper_1547_Function_Parity.md#desktop-deepsea-list-sort)

深海矿石仓库首次读取内存，缺少库存快照时按目录显示 22 种零库存矿石。显式刷新只在自动订单开启时请求订单首页，失败后保留已确认数量并显示提示。矿石海域列恢复原版缩进。农牧场仓库首次单击表头降序，之后按每张表各自的方向反转。矿石刷新恢复目录顺序并记住下次应使用的方向。隔离 x86 回放验证窗体入口、刷新顺序、表头比较和海域文本，隔离浏览器验证页面进入零深海请求、显式刷新开关、22 行目录及重排序。网页切回矿石页签时会读取当前内存快照，保留搜索和分页。前后端构建与 916 项后端回归通过。正式账号的订单库存回包待联验。 [矿石仓库和排序证据](QQHelper_1547_Function_Parity.md#desktop-fish-workshop-ore-storage)

果实和成鱼合并普通及购入区后按目录等级降序交换，牧场副产品按库存回包等级使用同样算法。果实的服务端锁值 0 采用目录默认值，1 明确锁定，2 明确解锁。仓库与自动出售共用该规则。已补齐三类仓库刷新后恢复默认行序的行为。隔离 x86 回放验证同级行交换及两区锁值，隔离浏览器验证三类默认行序、果实锁与刷新后的表头方向。前后端构建和 916 项后端回归通过。已定位农牧场窗口的缓存填表消息及显式刷新入口，网页打开三类仓库仍有实时预读差异，正式账号库存联动待验证。 [仓库入口与默认顺序证据](QQHelper_1547_Function_Parity.md#desktop-warehouse-initial-order)

仓库预读已移到授权后首次有效自家首页。农场按果实、加工成品、成鱼的顺序读取，牧场读取副产品。打开仓库和切换页签复用本会话已确认库存。显式刷新与出售、锁定所需的核对仍使用各自的请求路径。隔离 x86 回放验证两个原版初始化分支，隔离浏览器和 HTTP 验证预读顺序、打开与切换页签未发库存请求、显式两区刷新及退出清空。前后端构建、917 项后端回归、动作与设置文档、24 份 DFM 核验通过。网页切回仓库页签会显示最新内存快照，原版已填过的窗口保留上次结果。正式账号联动待验收。 [仓库预读与浏览证据](QQHelper_1547_Function_Parity.md#desktop-warehouse-initial-order)

农牧场仓库已保留同一授权会话内的已填充行、行序、勾选和最后打开的页签。首次打开或重开只填空表，显式刷新只重建当前表并保留下次点表头的方向。锁定操作先核对实际库存，再更新同分区的确认行，拒绝保留原记号，未知回包停止其余写入。网页的搜索和分页仍作为网页控件使用。隔离 x86 与浏览器验证空表重开、原行锁记号、后台库存变化期间保存原显示、手动刷新和退出。前后端构建与 918 项后端回归通过。正式账号的锁定回包与并行库存变更仍待联验。 [仓库显示与锁定证据](QQHelper_1547_Function_Parity.md#desktop-warehouse-initial-order)

果实、成鱼和副产品出售后的库存回读已由同一服务端队列完成，网页直接使用出售回包中的已确认库存。明确拒绝后仍回读，成鱼部分成交后的未知回包停止剩余写入并允许只读核对。授权失效、封禁及限频停止收尾。回读失败或结果未知时保留暂停。隔离 x86 回放验证原版回读与恢复顺序，隔离浏览器验证取消、果实拒绝后回读、成鱼 40,000 余量和牧场全部卖出后空表，并发测试验证排队刷新不会抢先。前后端构建及 919 项后端回归通过。正式账号部分成交和库存回包待联验。 [仓库出售收尾证据](QQHelper_1547_Function_Parity.md#desktop-warehouse-sale-finish)

牧场余额恢复首次进入时派发已配置的牧场副产品、幼崽、农场果实、种子和成鱼出售，后续进入才设置或清除牧场暂停。凌晨 QQ 分时重置派发标记。常规牧场出售进入登录、设置确认、凌晨及两小时定时入口，移除每轮牧场工作重复派发。网页装饰购买在首轮恢复时等待已配置出售完成后继续本批。隔离 x86 回放、隔离浏览器跨域出售和重复拒绝验收、前后端构建及 920 项回归通过。正式账号的恢复回包和后台重叠待联验。 [牧场余额恢复证据](QQHelper_1547_Function_Parity.md#desktop-ranch-funds-recovery)

农场资金恢复首次进入时依次派发已配置的果实、种子、成鱼、副产品和幼崽出售。后续进入才设置或清除农场暂停，凌晨 QQ 分时复位派发标志。普通地与 VIP 地的缺种由直接停工改为可恢复的农场暂停，与自动和手动购苗、魔法池余额不足以及点券种子购买明确拒绝共用入口。农场设置确认和定时刷新均可恢复工作。网页手动刷新等首页同步结束后恢复新一轮工作。隔离 x86 与浏览器覆盖首次跨域出售、再次不足只暂停农场、手动刷新、未知成交保持暂停和确认售鱼回读后的恢复。正式账号仓库回包待联验。 [农场资金恢复证据](QQHelper_1547_Function_Parity.md#desktop-farm-funds-recovery)

时光农地改为整轮预选再逐地播种。同批首选节气种子耗尽时保留空地并设置共用等待，下一轮按新库存选择。非节气无候选、已选种子不可购买且没有节气等待，以及明确的购种拒绝接入农场资金恢复。隔离 x86 和浏览器覆盖节气等待、跨轮补种、暂停仅影响农场，以及设置确认后的新一轮工作。网页继续按确认结果提交和扣减库存，原版补购返回后会继续提交播种。正式账号购种和播种拒绝回包待联验。 [时光农地缺种证据](QQHelper_1547_Function_Parity.md#desktop-time-planting-recovery)

运输和加工低库存选种按原版逆序扫描已启用订单槽位，在订单目录内分别处理缺货与有货的候选。零库存走缺货分支，同量正库存保留先扫描的作物，两区同编号使用仓库等级交换后的第一条正库存。订单候选都不可用时，按原版目录顺序回退到有运输或加工标记的作物。隔离 x86 和浏览器验证选择及播种顺序。正式账号仓库与订单回包待联验。 [低库存回退证据](QQHelper_1547_Function_Parity.md#desktop-time-fruit-low-stock)

时光农地进入备选时，按原版用本轮已确认库存重建订单和加工缺口，保留两类候选游标。缺口按实际在种扣减，低库存筛选继续考虑同轮预选。加工主策略空表借订单缺口，加工备选空表用低库存目录。隔离 x86 回放和浏览器验证两个游标及第三块地重用恢复的缺口。实号回包待联验。 [备选缺口重建证据](QQHelper_1547_Function_Parity.md#desktop-time-fruit-rebuild)

普通地和 VIP 地完成同轮预选后再逐地播种。启用备选时从缓存重建两张缺口表，保持相应游标和已经预选的地块占用。首次缺种派发资金恢复后可继续当前轮，后续暂停时停止。原版 x86 回放验证两个地块组各三条备选路径，隔离浏览器验证两块普通地与一块 VIP 地的播种顺序和表单。前后端构建及 928 项后端回归通过。网页按确认回包处理购种及播种，部分无效主种子和节气周切换边界、实号回包待核对。 [普通和 VIP 地预选证据](QQHelper_1547_Function_Parity.md#desktop-farm-planting-plan)

运输单记录 `+0x28` 已定位为仓库材料齐备标志。普通地、VIP 地和时光农地在建立播种缺口表时先按库存和可购资格筛种，再初始化订单游标。果实缺口累加此前同编号条件，常备加工配方末尾补入最后合格配方的材料。隔离 x86 验证原版状态位、种源门槛和配方重复，隔离浏览器验证三类土地使用的订单候选。实号库存变化及原版已标记订单跨轮的缓存时序待联验。 [运输单齐备标志与候选](QQHelper_1547_Function_Parity.md#desktop-planting-demand-admission)

普通地、VIP 地和时光农地共用节气选种顺序，按首页原始槽位读取首选，从本周品种循环，找不到时按背包挑选。普通和 VIP 地使用指定种子等策略时，也可按已确认的节气库存解除共用等待。隔离 x86 回放验证两组选种和等待状态，隔离浏览器验证三类土地的实际播种表单。真实账号跨周回包待联验。 [节气选种与等待对照](QQHelper_1547_Function_Parity.md#desktop-season-planting-order)

节气首页临时失败后，按原版清除本周品种并复用本次授权已确认的名单。登录节气刷新与工作轮采集名单，三类土地统一回退。隔离 x86 回放确认原版缓存状态，隔离浏览器复现首页失败后的三类地块播种，回归覆盖账号、限频和授权隔离。 [首页失败分支](QQHelper_1547_Function_Parity.md#desktop-season-planting-order)

网页登录页增加快速登录。列表显示已保存的 QQ、昵称和授权状态，选中后可通过双击、登录按钮或 Enter 提交。网页登录校验复用已保存的授权，原版列表来自桌面 QQ。隔离 x86 回放验证无选中行与指定 QQ 的分支。隔离浏览器验证 320 与 390 像素宽度下的授权成功、失效提示、重新扫码及扫码会话取消。 [快速登录功能对照](QQHelper_1547_Function_Parity.md#desktop-quick-login)

登录窗补齐农场、牧场和登录后自动工作。农牧选择随已授权账号保存，自动工作在登录窗的改动用于当前登录。快速登录、扫码和凭据导入都在初始化前应用选择。原版 x86 回放验证农牧勾选与自动工作初值，浏览器和隔离 HTTP 验证分域启动、关闭自动工作及授权失效后的设置。前后端构建和 938 项后端回归通过。 [登录选项与原版证据](QQHelper_1547_Function_Parity.md#desktop-login-work-options)
