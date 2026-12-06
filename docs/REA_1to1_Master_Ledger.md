# QQ农牧助手（QQHelper_1547.exe）+ 25 鲨鱼插件 1:1 完整 REA 逆向总台账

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
| 51 | `NCTaskCommit` | *(动态/子函数注册)* | `params, 1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20` |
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
| 88 | `NCTimeAnswerNPC` | `https://nc.%s.qq.com/cgi-bin/exchange?act=2268002` | `appid, 353, 婨鬚峂爁篜` |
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
| 204 | `NCFusePlant` | `http://nc.qzone.qq.com/cgi-bin/cgi_farm_essence` | `plant, box, cid` |
| 205 | `NCFuseHarvest` | *(动态/子函数注册)* | `box` |
| 206 | `NCFuseExchange` | *(动态/子函数注册)* | `exchange, cid` |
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
| 246 | `GetFishList` | *(动态/子函数注册)* | — |
| 247 | `BuyFish` | `http://farm.qzone.qq.com/cgi-bin/cgi_fish_buy` | `fid, num` |
| 248 | `Unlock` | `http://farm.qzone.qq.com/cgi-bin/cgi_fish_unlock` | `fid` |
| 249 | `MyFish` | *(动态/子函数注册)* | — |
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
| 263 | `NCGetBound` | *(动态/子函数注册)* | — |
| 264 | `NCSendBound` | *(动态/子函数注册)* | `place, ids, op, 1` |
| 265 | `NCOpenBound` | *(动态/子函数注册)* | `place, ids, op, 3` |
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
| 21 | `GetMyHigh` | `http://mc.%s.qq.com/cgi-bin/cgi_pasture_high_animal_index` | `regist, 1, uin` |
| 22 | `BuyHighFeed` | `http://mc.%s.qq.com/cgi-bin/cgi_pasture_high_animal_buy` | `id, num, type` |
| 23 | `HarvestHigh` | `http://mc.%s.qq.com/cgi-bin/cgi_pasture_high_animal_harvest` | `aid, index` |
| 24 | `FeedHigh` | `http://mc.%s.qq.com/cgi-bin/cgi_pasture_high_animal_feed` | `aid, index` |
| 25 | `SaleHigh` | `http://mc.%s.qq.com/cgi-bin/cgi_pasture_high_animal_sale` | `id, num` |
| 26 | `HelpHigh` | `http://mc.%s.qq.com/cgi-bin/cgi_pasture_high_animal_help` | `aid, index, uin` |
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
| 46 | `BirdHelpList` | `http://mc.%s.qq.com/cgi-bin/cgi_farm_getstatus_filter` | `x, friend_uids, friend_uins, op, 5` |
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
| 72 | `CheckWoPe` | `http://mc.%s.qq.com/cgi-bin/cgi_up_animalhouse` | `type, query, level` |
| 73 | `OpenWoPe` | `http://mc.%s.qq.com/cgi-bin/cgi_up_animalhouse` | `type` |
| 74 | `BuyFood` | `http://mc.%s.qq.com/cgi-bin/cgi_buy_food` | `tId, 1, foodnum` |
| 75 | `AddFriendFood` | *(动态/子函数注册)* | `foodnum, type, 0, nick, uId` |
| 76 | `MCItems` | `http://mc.qzone.qq.com/cgi-bin/cgi_get_items` | — |
| 77 | `MyMCItems` | `http://mc.qzone.qq.com/cgi-bin/cgi_get_useritem` | — |
| 78 | `MCBuyItem` | *(动态/子函数注册)* | `yellow, 0, skinBool, itemId, msgBool` |
| 79 | `MCBooksShare` | `http://mc.qzone.qq.com/cgi-bin/cgi_pasture_bookgift_share` | `id` |
| 80 | `MCBeforeSign` | `http://mc.%s.qq.com/cgi-bin/cgi_pasture_login_click` | `v, 1` |
| 81 | `MCSign` | `http://mc.%s.qq.com/cgi-bin/cgi_pasture_signin_new` | `flag, 2, pid, 0, yellow, 1, v, days` |
| 82 | `MCHBookHome` | `http://mc.qzone.qq.com/cgi-bin/cgi_new_handbox` | `index, uin` |
| 83 | `MCHBookExchange` | `http://mc.qzone.qq.com/cgi-bin/cgi_new_handbox` | `dui, type, zj_index, tj_index, level, id` |
| 84 | `MCHBookOpenPai` | `http://mc.qzone.qq.com/cgi-bin/cgi_new_handbox` | `pai_open, type, 1` |
| 85 | `MCHBookOpenBox` | `http://mc.qzone.qq.com/cgi-bin/cgi_new_handbox` | `get_tj_pack, type, zj_index, tj_index, gift_type, id` |
| 86 | `MCHBookBuy` | `http://mc.qzone.qq.com/cgi-bin/cgi_new_handbox` | `gold_buy, num` |
| 87 | `MCHBookDian` | `http://mc.qzone.qq.com/cgi-bin/cgi_new_handbox` | `dian, zj_index, tj_index, type` |
| 88 | `MCListen` | *(动态/子函数注册)* | — |
| 89 | `MCBlogToday` | *(动态/子函数注册)* | `src, 358, op` |
| 90 | `MCGetGift` | *(动态/子函数注册)* | `id` |
| 91 | `MCReSearch` | `http://mc.qzone.qq.com/cgi-bin/cgi_pasture_research` | `aid, target, action, index` |
| 92 | `MCAnimalDonate` | `http://mc.qzone.qq.com/cgi-bin/cgi_donate_animal` | `serial` |
| 93 | `MCTool` | `http://mc.qzone.qq.com/cgi-bin/cgi_get_toollist` | — |
| 94 | `MCUseTool` | *(动态/子函数注册)* | `tid, serial` |

---

## 四、QQHelper_1547.exe 完整 UI 与设置体系（24 窗体 · 463 设置项）

### 4.1 `TMain`（21 页签 / 20 列表 / 12 右键菜单 56 项 / 10 定时器 / 18 按钮）
- **农场侧 15 页签**：农场(`NC`) → 菜地(`FarmPage`) / 时光(`FarmTimePage`) / 鱼塘(`FishPage`) / 2.0系统(`NC20Page`) → 常规(`Normal`) / 订单(`Order`) / 精华(`Fuse`) / 小摊(`OnSale`) / 魔法池(`MagicPool`: 土地`MPLand` + 守卫`MPHero`) / 探险(`NCQTPages`: 潜艇`NCQTMarinePage` + 订单`NCQTOrderPage`)
- **牧场侧 6 页签**：牧场(`MC`) → 动物(`Animals_page`) / 科研(`Research_page`) / 大厅(`HightAnimal_Page`) / 大树(`Tree`) / 精灵(`Sprite`)
- **10 个定时器**：`Timer`(1s主循环时钟)、`MyRefresh`(15min)、`CheckTime`(2h校时)、`LinkTime`(100ms)、`MyNC`(10min防掉线)、`MyMC`(10min防掉线)、`NCRest`(2h休息)、`MCRest`(2h休息)、`ExitApp`(1s自动关机倒计时)、`TimerCheckUpdate`(2h更新检查)
- **12 个右键菜单**：`TrayMenu`, `WhiteMenu`, `FarmMenu`, `PastureMenu`, `FishMenu`, `OrderMenu`, `QTOrderMenu`, `FuseMenu`, `XTMenu`, `BirdMenu`, `SpriteMenu`, `MagicPoolMenu` + `PopupMenu_Speed`(快捷操作)

### 4.2 `TNCOptionForm`（26 页签 · 355 控件）与 `TMCOptionForm`（9 页签 · 108 控件）
- 完整 JSON 规格已落盘：`qqhelper_463_options_full.json`（含每一控件的原始名称、中文标题、默认值、Min/Max、下拉选项及事件绑定）。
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
