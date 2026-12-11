# QQHelper 1.5.4.603 动作调用核对

依据本地 [动作注册表](../web/backend/src/qq/actionRegistry.ts) 与 [原版 RTTI 历史记录](REA_1to1_Master_Ledger.md#三qqhelper_1547exe-完整-362-动作枚举总表delphi-rtti-原名)。本页由 TypeScript 源码静态生成。

- 按名直接调用表示找到 `callNC`、`callNCOnce`、`callMC` 或 `callMCOnce` 的同域字符串参数。包装函数可能尚未被业务调用。
- 同名字符串表示找到可能用于间接调用的源码字面量，包含策略数组和普通字符串。
- 同路径候选表示找到相同端点路径和原注册表中的固定查询参数，主机、额外参数、调用时机和返回处理仍需复核。
- 未定位表示在 `web/backend/src` 的上述搜索范围内未找到锚点，动态拼接或不同包装方式仍需人工追踪。
- 端点未确认表示保留原版 RTTI 动作编号，注册表的 URL 为空，客户端收到该动作时直接返回未确认。
- 原版停用表示已取证的原版发送分支被跳过，网页按动作编号调用时直接返回停用。旧编号与实际发送路径的对照见[动作入口复核](QQHelper_1547_Function_Parity.md#desktop-action-entry-audit)。

更新命令 `node web/backend/scripts/audit-native-actions.mjs`。加 `--check` 验证生成结果。

| 域 | 动作总数 | 按名直接调用 | 同名字符串 | 同路径候选 | 未定位 | 端点未确认 | 原版停用 |
|---|---:|---:|---:|---:|---:|---:|---:|
| NC | 267 | 205 | 52 | 0 | 0 | 9 | 1 |
| MC | 95 | 78 | 7 | 0 | 0 | 8 | 2 |

## NC

| ID | 注册动作 | 本地锚点类型 | 位置 |
|---:|---|---|---|
| 0 | [GetMyFarm](../web/backend/src/qq/actionRegistry.ts#L21) | 按名直接调用 | [cgi.ts:946](../web/backend/src/qq/cgi.ts#L946) |
| 1 | [BuySeed](../web/backend/src/qq/actionRegistry.ts#L37) | 按名直接调用 | [cgi.ts:1043](../web/backend/src/qq/cgi.ts#L1043)、[farmEngine.ts:1147](../web/backend/src/workers/farmEngine.ts#L1147)、[desktopFarmPlanting.ts:392](../web/backend/src/workers/modules/desktopFarmPlanting.ts#L392) 等 9 处 |
| 2 | [Planting](../web/backend/src/qq/actionRegistry.ts#L47) | 按名直接调用 | [cgi.ts:1118](../web/backend/src/qq/cgi.ts#L1118)、[farmEngine.ts:1153](../web/backend/src/workers/farmEngine.ts#L1153)、[farmLandMenu.ts:56](../web/backend/src/workers/modules/farmLandMenu.ts#L56) |
| 3 | [Scarify](../web/backend/src/qq/actionRegistry.ts#L61) | 按名直接调用 | [cgi.ts:1115](../web/backend/src/qq/cgi.ts#L1115)、[farmEngine.ts:1050](../web/backend/src/workers/farmEngine.ts#L1050)、[farmLandMenu.ts:55](../web/backend/src/workers/modules/farmLandMenu.ts#L55) 等 4 处 |
| 4 | [Harvest](../web/backend/src/qq/actionRegistry.ts#L73) | 按名直接调用 | [cgi.ts:1112](../web/backend/src/qq/cgi.ts#L1112) |
| 5 | [GetFriend](../web/backend/src/qq/actionRegistry.ts#L84) | 按名直接调用 | [cgi.ts:1101](../web/backend/src/qq/cgi.ts#L1101) |
| 6 | [SetOutPut](../web/backend/src/qq/actionRegistry.ts#L91) | 按名直接调用 | [farmOutput.ts:101](../web/backend/src/workers/modules/farmOutput.ts#L101) |
| 7 | [PlantingVIP](../web/backend/src/qq/actionRegistry.ts#L98) | 按名直接调用 | [cgi.ts:1150](../web/backend/src/qq/cgi.ts#L1150)、[farmEngine.ts:924](../web/backend/src/workers/farmEngine.ts#L924) |
| 8 | [OpenVIPLand](../web/backend/src/qq/actionRegistry.ts#L109) | 按名直接调用 | [farmVip.ts:80](../web/backend/src/workers/modules/farmVip.ts#L80) |
| 9 | [HarvestVIP](../web/backend/src/qq/actionRegistry.ts#L118) | 按名直接调用 | [cgi.ts:1142](../web/backend/src/qq/cgi.ts#L1142) |
| 10 | [ScarifyVIP](../web/backend/src/qq/actionRegistry.ts#L125) | 按名直接调用 | [cgi.ts:1146](../web/backend/src/qq/cgi.ts#L1146)、[farmEngine.ts:1049](../web/backend/src/workers/farmEngine.ts#L1049) |
| 11 | [SetVIPOutPut](../web/backend/src/qq/actionRegistry.ts#L135) | 按名直接调用 | [farmOutput.ts:119](../web/backend/src/workers/modules/farmOutput.ts#L119) |
| 12 | [GetHelp](../web/backend/src/qq/actionRegistry.ts#L142) | 按名直接调用 | [cgi.ts:1240](../web/backend/src/qq/cgi.ts#L1240)、[xiaotan.ts:388](../web/backend/src/workers/modules/xiaotan.ts#L388) |
| 13 | [GetStorage](../web/backend/src/qq/actionRegistry.ts#L155) | 按名直接调用 | [desktopJieqiOrders.ts:164](../web/backend/src/workers/modules/desktopJieqiOrders.ts#L164)、[desktopJieqiOrders.ts:214](../web/backend/src/workers/modules/desktopJieqiOrders.ts#L214)、[timeYard.ts:404](../web/backend/src/workers/modules/timeYard.ts#L404) |
| 14 | [GetYTool](../web/backend/src/qq/actionRegistry.ts#L165) | 按名直接调用 | [cgi.ts:1054](../web/backend/src/qq/cgi.ts#L1054)、[cgi.ts:1244](../web/backend/src/qq/cgi.ts#L1244) |
| 15 | [NCCheckSG](../web/backend/src/qq/actionRegistry.ts#L179) | 按名直接调用 | [farmEngine.ts:1855](../web/backend/src/workers/farmEngine.ts#L1855) |
| 16 | [NCDoSG](../web/backend/src/qq/actionRegistry.ts#L189) | 按名直接调用 | [farmEngine.ts:1859](../web/backend/src/workers/farmEngine.ts#L1859) |
| 17 | [NCGetSXMoney](../web/backend/src/qq/actionRegistry.ts#L196) | 按名直接调用 | [cgi.ts:1247](../web/backend/src/qq/cgi.ts#L1247) |
| 18 | [LockCrop](../web/backend/src/qq/actionRegistry.ts#L203) | 按名直接调用 | [cgi.ts:1069](../web/backend/src/qq/cgi.ts#L1069)、[cgi.ts:1072](../web/backend/src/qq/cgi.ts#L1072) |
| 19 | [NCMussleTool](../web/backend/src/qq/actionRegistry.ts#L215) | 按名直接调用 | [mussel.ts:85](../web/backend/src/workers/modules/mussel.ts#L85) |
| 20 | [NCMussleGift](../web/backend/src/qq/actionRegistry.ts#L222) | 按名直接调用 | [fishPieces.ts:254](../web/backend/src/workers/modules/fishPieces.ts#L254) |
| 21 | [NCMussleRef](../web/backend/src/qq/actionRegistry.ts#L231) | 按名直接调用 | [fishPieces.ts:262](../web/backend/src/workers/modules/fishPieces.ts#L262) |
| 22 | [GetBag](../web/backend/src/qq/actionRegistry.ts#L238) | 按名直接调用 | [cgi.ts:1041](../web/backend/src/qq/cgi.ts#L1041) |
| 23 | [GetDQSeed](../web/backend/src/qq/actionRegistry.ts#L245) | 端点未确认 | — |
| 24 | [Scrounge](../web/backend/src/qq/actionRegistry.ts#L252) | 按名直接调用 | [cgi.ts:1221](../web/backend/src/qq/cgi.ts#L1221)、[cgi.ts:1224](../web/backend/src/qq/cgi.ts#L1224) |
| 25 | [ClearWeed](../web/backend/src/qq/actionRegistry.ts#L259) | 按名直接调用 | [cgi.ts:1121](../web/backend/src/qq/cgi.ts#L1121) |
| 26 | [Spraying](../web/backend/src/qq/actionRegistry.ts#L266) | 按名直接调用 | [cgi.ts:1124](../web/backend/src/qq/cgi.ts#L1124) |
| 27 | [Water](../web/backend/src/qq/actionRegistry.ts#L273) | 按名直接调用 | [cgi.ts:1127](../web/backend/src/qq/cgi.ts#L1127) |
| 28 | [VIP](../web/backend/src/qq/actionRegistry.ts#L280) | 按名直接调用 | [cgi.ts:1066](../web/backend/src/qq/cgi.ts#L1066) |
| 29 | [NewVIP](../web/backend/src/qq/actionRegistry.ts#L289) | 按名直接调用 | [farmVip.ts:66](../web/backend/src/workers/modules/farmVip.ts#L66) |
| 30 | [SaleSeed](../web/backend/src/qq/actionRegistry.ts#L299) | 按名直接调用 | [cgi.ts:1047](../web/backend/src/qq/cgi.ts#L1047)、[cgi.ts:1050](../web/backend/src/qq/cgi.ts#L1050) |
| 31 | [SaleCrop](../web/backend/src/qq/actionRegistry.ts#L313) | 按名直接调用 | [cgi.ts:1230](../web/backend/src/qq/cgi.ts#L1230)、[cgi.ts:1233](../web/backend/src/qq/cgi.ts#L1233) |
| 32 | [NCFishHistory](../web/backend/src/qq/actionRegistry.ts#L327) | 按名直接调用 | [fishPieces.ts:173](../web/backend/src/workers/modules/fishPieces.ts#L173) |
| 33 | [NCFishGetBookGift](../web/backend/src/qq/actionRegistry.ts#L334) | 按名直接调用 | [fishPieces.ts:180](../web/backend/src/workers/modules/fishPieces.ts#L180) |
| 34 | [NCAcceptTask](../web/backend/src/qq/actionRegistry.ts#L345) | 按名直接调用 | [cgi.ts:1075](../web/backend/src/qq/cgi.ts#L1075) |
| 35 | [NCUpdateTask](../web/backend/src/qq/actionRegistry.ts#L352) | 按名直接调用 | [cgi.ts:1076](../web/backend/src/qq/cgi.ts#L1076) |
| 36 | [SaleAll](../web/backend/src/qq/actionRegistry.ts#L359) | 按名直接调用 | [cgi.ts:1236](../web/backend/src/qq/cgi.ts#L1236) |
| 37 | [OpenLand](../web/backend/src/qq/actionRegistry.ts#L371) | 按名直接调用 | [cgi.ts:1099](../web/backend/src/qq/cgi.ts#L1099) |
| 38 | [CheckNewLand](../web/backend/src/qq/actionRegistry.ts#L378) | 按名直接调用 | [cgi.ts:1100](../web/backend/src/qq/cgi.ts#L1100)、[farmEngine.ts:1207](../web/backend/src/workers/farmEngine.ts#L1207) |
| 39 | [CheckNewRedLand](../web/backend/src/qq/actionRegistry.ts#L385) | 按名直接调用 | [farmEngine.ts:1317](../web/backend/src/workers/farmEngine.ts#L1317) |
| 40 | [OpenRedLand](../web/backend/src/qq/actionRegistry.ts#L392) | 同名字符串 | [farmEngine.ts:1192](../web/backend/src/workers/farmEngine.ts#L1192)、[farmEngine.ts:1315](../web/backend/src/workers/farmEngine.ts#L1315) |
| 41 | [NCItems](../web/backend/src/qq/actionRegistry.ts#L402) | 按名直接调用 | [scheduler.ts:9045](../web/backend/src/workers/scheduler.ts#L9045) |
| 42 | [MyItems](../web/backend/src/qq/actionRegistry.ts#L409) | 按名直接调用 | [cgi.ts:1058](../web/backend/src/qq/cgi.ts#L1058)、[scheduler.ts:9056](../web/backend/src/workers/scheduler.ts#L9056) |
| 43 | [NCBuyItem](../web/backend/src/qq/actionRegistry.ts#L416) | 按名直接调用 | [cgi.ts:1056](../web/backend/src/qq/cgi.ts#L1056)、[farmShop.ts:380](../web/backend/src/workers/modules/farmShop.ts#L380) |
| 44 | [LockFish](../web/backend/src/qq/actionRegistry.ts#L425) | 按名直接调用 | [cgi.ts:1288](../web/backend/src/qq/cgi.ts#L1288) |
| 45 | [NCSendGifts](../web/backend/src/qq/actionRegistry.ts#L436) | 同名字符串 | [farmDaily.ts:197](../web/backend/src/workers/modules/farmDaily.ts#L197) |
| 46 | [NCScore](../web/backend/src/qq/actionRegistry.ts#L452) | 按名直接调用 | [desktopLoginRewards.ts:117](../web/backend/src/workers/modules/desktopLoginRewards.ts#L117) |
| 47 | [NCScoreDraw](../web/backend/src/qq/actionRegistry.ts#L459) | 按名直接调用 | [desktopLoginRewards.ts:126](../web/backend/src/workers/modules/desktopLoginRewards.ts#L126) |
| 48 | [NCGetBooksGift](../web/backend/src/qq/actionRegistry.ts#L466) | 按名直接调用 | [cgi.ts:1167](../web/backend/src/qq/cgi.ts#L1167) |
| 49 | [NCCheckBooksList](../web/backend/src/qq/actionRegistry.ts#L478) | 按名直接调用 | [desktopFarmDailyRewards.ts:129](../web/backend/src/workers/modules/desktopFarmDailyRewards.ts#L129) |
| 50 | [NCComeBack](../web/backend/src/qq/actionRegistry.ts#L485) | 按名直接调用 | [desktopSignin.ts:69](../web/backend/src/workers/modules/desktopSignin.ts#L69) |
| 51 | [NCTaskCommit](../web/backend/src/qq/actionRegistry.ts#L492) | 端点未确认 | — |
| 52 | [NCNewAndroid](../web/backend/src/qq/actionRegistry.ts#L502) | 按名直接调用 | [desktopLoginRewards.ts:81](../web/backend/src/workers/modules/desktopLoginRewards.ts#L81) |
| 53 | [NCNewAndroidHome](../web/backend/src/qq/actionRegistry.ts#L518) | 按名直接调用 | [desktopLoginRewards.ts:80](../web/backend/src/workers/modules/desktopLoginRewards.ts#L80) |
| 54 | [BeforeSign](../web/backend/src/qq/actionRegistry.ts#L534) | 按名直接调用 | [desktopSignin.ts:65](../web/backend/src/workers/modules/desktopSignin.ts#L65) |
| 55 | [NCMyHistory](../web/backend/src/qq/actionRegistry.ts#L544) | 按名直接调用 | [cgi.ts:1061](../web/backend/src/qq/cgi.ts#L1061)、[scheduler.ts:8936](../web/backend/src/workers/scheduler.ts#L8936)、[scheduler.ts:8991](../web/backend/src/workers/scheduler.ts#L8991) 等 4 处 |
| 56 | [NCBag](../web/backend/src/qq/actionRegistry.ts#L558) | 按名直接调用 | [cgi.ts:1040](../web/backend/src/qq/cgi.ts#L1040)、[desktopJieqi.ts:117](../web/backend/src/workers/modules/desktopJieqi.ts#L117)、[fishFood.ts:134](../web/backend/src/workers/modules/fishFood.ts#L134) 等 6 处 |
| 57 | [NCFullBag](../web/backend/src/qq/actionRegistry.ts#L565) | 按名直接调用 | [desktopLuckyBags.ts:36](../web/backend/src/workers/modules/desktopLuckyBags.ts#L36) |
| 58 | [NCRecvNewGifts](../web/backend/src/qq/actionRegistry.ts#L574) | 原版停用 | — |
| 59 | [NCBuLing](../web/backend/src/qq/actionRegistry.ts#L590) | 按名直接调用 | [desktopFarmDailyRewards.ts:38](../web/backend/src/workers/modules/desktopFarmDailyRewards.ts#L38) |
| 60 | [NCBuLingExchangeHome](../web/backend/src/qq/actionRegistry.ts#L599) | 按名直接调用 | [desktopFarmDailyRewards.ts:51](../web/backend/src/workers/modules/desktopFarmDailyRewards.ts#L51) |
| 61 | [NCBuLingExchange](../web/backend/src/qq/actionRegistry.ts#L606) | 按名直接调用 | [desktopFarmDailyRewards.ts:63](../web/backend/src/workers/modules/desktopFarmDailyRewards.ts#L63) |
| 62 | [NCTimeTaskCancel](../web/backend/src/qq/actionRegistry.ts#L615) | 按名直接调用 | [cgi.ts:1197](../web/backend/src/qq/cgi.ts#L1197) |
| 63 | [NCTimeTaskCommit](../web/backend/src/qq/actionRegistry.ts#L625) | 按名直接调用 | [cgi.ts:1194](../web/backend/src/qq/cgi.ts#L1194) |
| 64 | [NCTimeYardHome](../web/backend/src/qq/actionRegistry.ts#L635) | 按名直接调用 | [cgi.ts:1173](../web/backend/src/qq/cgi.ts#L1173) |
| 65 | [NCTimeYardTaskHome](../web/backend/src/qq/actionRegistry.ts#L642) | 按名直接调用 | [cgi.ts:1176](../web/backend/src/qq/cgi.ts#L1176) |
| 66 | [NCTimeRoomMoney](../web/backend/src/qq/actionRegistry.ts#L649) | 按名直接调用 | [cgi.ts:1179](../web/backend/src/qq/cgi.ts#L1179) |
| 67 | [NCTimeExCrop](../web/backend/src/qq/actionRegistry.ts#L658) | 按名直接调用 | [cgi.ts:1203](../web/backend/src/qq/cgi.ts#L1203) |
| 68 | [NCTimeTalk](../web/backend/src/qq/actionRegistry.ts#L667) | 按名直接调用 | [cgi.ts:1191](../web/backend/src/qq/cgi.ts#L1191) |
| 69 | [NCTimeXTUp](../web/backend/src/qq/actionRegistry.ts#L677) | 按名直接调用 | [cgi.ts:1209](../web/backend/src/qq/cgi.ts#L1209) |
| 70 | [NCTimeXTDown](../web/backend/src/qq/actionRegistry.ts#L691) | 按名直接调用 | [cgi.ts:1212](../web/backend/src/qq/cgi.ts#L1212) |
| 71 | [NCTimeNPCGift](../web/backend/src/qq/actionRegistry.ts#L702) | 按名直接调用 | [cgi.ts:1200](../web/backend/src/qq/cgi.ts#L1200) |
| 72 | [NCTimeNPCFavorGift](../web/backend/src/qq/actionRegistry.ts#L712) | 按名直接调用 | [cgi.ts:1218](../web/backend/src/qq/cgi.ts#L1218) |
| 73 | [NCTimeFreeSilver](../web/backend/src/qq/actionRegistry.ts#L722) | 按名直接调用 | [cgi.ts:1182](../web/backend/src/qq/cgi.ts#L1182) |
| 74 | [NCTimeOnceDraw](../web/backend/src/qq/actionRegistry.ts#L732) | 按名直接调用 | [cgi.ts:1188](../web/backend/src/qq/cgi.ts#L1188) |
| 75 | [NCWeeklyGift](../web/backend/src/qq/actionRegistry.ts#L739) | 按名直接调用 | [farmWeeklyGift.ts:68](../web/backend/src/workers/modules/farmWeeklyGift.ts#L68) |
| 76 | [NCFreeZhuZao](../web/backend/src/qq/actionRegistry.ts#L749) | 按名直接调用 | [desktopFarmDailyRewards.ts:98](../web/backend/src/workers/modules/desktopFarmDailyRewards.ts#L98) |
| 77 | [NCGetTimeFarm](../web/backend/src/qq/actionRegistry.ts#L758) | 按名直接调用 | [cgi.ts:975](../web/backend/src/qq/cgi.ts#L975) |
| 78 | [NCCheckTimeSeed](../web/backend/src/qq/actionRegistry.ts#L765) | 按名直接调用 | [farmEngine.ts:1969](../web/backend/src/workers/farmEngine.ts#L1969)、[timePlanting.ts:219](../web/backend/src/workers/modules/timePlanting.ts#L219) |
| 79 | [NCTimeHarvest](../web/backend/src/qq/actionRegistry.ts#L774) | 按名直接调用 | [cgi.ts:1252](../web/backend/src/qq/cgi.ts#L1252) |
| 80 | [NCTimeDig](../web/backend/src/qq/actionRegistry.ts#L781) | 按名直接调用 | [timeFarmTraining.ts:42](../web/backend/src/workers/modules/timeFarmTraining.ts#L42)、[timePlanting.ts:423](../web/backend/src/workers/modules/timePlanting.ts#L423)、[scheduler.ts:6772](../web/backend/src/workers/scheduler.ts#L6772) |
| 81 | [NCTimeDigAll](../web/backend/src/qq/actionRegistry.ts#L790) | 按名直接调用 | [cgi.ts:1253](../web/backend/src/qq/cgi.ts#L1253) |
| 82 | [NCTimePlant](../web/backend/src/qq/actionRegistry.ts#L797) | 按名直接调用 | [cgi.ts:1254](../web/backend/src/qq/cgi.ts#L1254) |
| 83 | [NCTimeOpenLand](../web/backend/src/qq/actionRegistry.ts#L807) | 按名直接调用 | [timeLandGrowth.ts:109](../web/backend/src/workers/modules/timeLandGrowth.ts#L109) |
| 84 | [NCTimeSellCrop](../web/backend/src/qq/actionRegistry.ts#L817) | 按名直接调用 | [cgi.ts:1206](../web/backend/src/qq/cgi.ts#L1206) |
| 85 | [NCTimeBuySeed](../web/backend/src/qq/actionRegistry.ts#L830) | 按名直接调用 | [timePlanting.ts:234](../web/backend/src/workers/modules/timePlanting.ts#L234) |
| 86 | [NCTimeGetTaskGift](../web/backend/src/qq/actionRegistry.ts#L843) | 按名直接调用 | [desktopTimeFarmTasks.ts:89](../web/backend/src/workers/modules/desktopTimeFarmTasks.ts#L89) |
| 87 | [NCTimeUseTool](../web/backend/src/qq/actionRegistry.ts#L854) | 按名直接调用 | [cgi.ts:1255](../web/backend/src/qq/cgi.ts#L1255) |
| 88 | [NCTimeAnswerNPC](../web/backend/src/qq/actionRegistry.ts#L866) | 按名直接调用 | [timeQuiz.ts:97](../web/backend/src/workers/modules/timeQuiz.ts#L97) |
| 89 | [NCTimeAskNPC](../web/backend/src/qq/actionRegistry.ts#L877) | 按名直接调用 | [timeQuiz.ts:74](../web/backend/src/workers/modules/timeQuiz.ts#L74) |
| 90 | [NCTimeUpgradeCheck](../web/backend/src/qq/actionRegistry.ts#L887) | 按名直接调用 | [timeLandGrowth.ts:116](../web/backend/src/workers/modules/timeLandGrowth.ts#L116) |
| 91 | [NCTimeUpgrade](../web/backend/src/qq/actionRegistry.ts#L894) | 按名直接调用 | [timeLandGrowth.ts:135](../web/backend/src/workers/modules/timeLandGrowth.ts#L135) |
| 92 | [NCInvitList](../web/backend/src/qq/actionRegistry.ts#L903) | 按名直接调用 | [farmEngine.ts:788](../web/backend/src/workers/farmEngine.ts#L788) |
| 93 | [NCAcceptFri](../web/backend/src/qq/actionRegistry.ts#L910) | 按名直接调用 | [cgi.ts:1103](../web/backend/src/qq/cgi.ts#L1103) |
| 94 | [NCDelFri](../web/backend/src/qq/actionRegistry.ts#L920) | 按名直接调用 | [farmEngine.ts:727](../web/backend/src/workers/farmEngine.ts#L727)、[scheduler.ts:1530](../web/backend/src/workers/scheduler.ts#L1530) |
| 95 | [NCAddFri](../web/backend/src/qq/actionRegistry.ts#L929) | 按名直接调用 | [scheduler.ts:1602](../web/backend/src/workers/scheduler.ts#L1602) |
| 96 | [NCQTHome](../web/backend/src/qq/actionRegistry.ts#L938) | 按名直接调用 | [cgi.ts:1038](../web/backend/src/qq/cgi.ts#L1038)、[deepSea.ts:37](../web/backend/src/workers/modules/deepSea.ts#L37) |
| 97 | [NCQTGetOil](../web/backend/src/qq/actionRegistry.ts#L948) | 按名直接调用 | [deepSea.ts:81](../web/backend/src/workers/modules/deepSea.ts#L81) |
| 98 | [NCQTCallBack](../web/backend/src/qq/actionRegistry.ts#L957) | 按名直接调用 | [scheduler.ts:1520](../web/backend/src/workers/scheduler.ts#L1520) |
| 99 | [NCQTHarvest](../web/backend/src/qq/actionRegistry.ts#L966) | 同名字符串 | [cgi.ts:588](../web/backend/src/qq/cgi.ts#L588)、[deepSea.ts:536](../web/backend/src/workers/modules/deepSea.ts#L536)、[deepSea.ts:548](../web/backend/src/workers/modules/deepSea.ts#L548) 等 4 处 |
| 100 | [NCQTGo](../web/backend/src/qq/actionRegistry.ts#L975) | 按名直接调用 | [deepSea.ts:509](../web/backend/src/workers/modules/deepSea.ts#L509) |
| 101 | [NCQTOilRef](../web/backend/src/qq/actionRegistry.ts#L985) | 按名直接调用 | [deepSea.ts:61](../web/backend/src/workers/modules/deepSea.ts#L61)、[scheduler.ts:1522](../web/backend/src/workers/scheduler.ts#L1522) |
| 102 | [NCQTOrderHome](../web/backend/src/qq/actionRegistry.ts#L992) | 按名直接调用 | [cgi.ts:1039](../web/backend/src/qq/cgi.ts#L1039) |
| 103 | [NCQTOrderCommit](../web/backend/src/qq/actionRegistry.ts#L999) | 同名字符串 | [cgi.ts:589](../web/backend/src/qq/cgi.ts#L589)、[deepSea.ts:599](../web/backend/src/workers/modules/deepSea.ts#L599)、[deepSea.ts:608](../web/backend/src/workers/modules/deepSea.ts#L608) 等 5 处 |
| 104 | [NCQTOrderRefresh](../web/backend/src/qq/actionRegistry.ts#L1008) | 按名直接调用 | [scheduler.ts:8076](../web/backend/src/workers/scheduler.ts#L8076) |
| 105 | [NCQTUnlockArea](../web/backend/src/qq/actionRegistry.ts#L1017) | 端点未确认 | — |
| 106 | [NCQTUnlockQT](../web/backend/src/qq/actionRegistry.ts#L1024) | 按名直接调用 | [deepSea.ts:128](../web/backend/src/workers/modules/deepSea.ts#L128) |
| 107 | [NCQTUnlockOrder](../web/backend/src/qq/actionRegistry.ts#L1031) | 按名直接调用 | [deepSea.ts:144](../web/backend/src/workers/modules/deepSea.ts#L144) |
| 108 | [NCQTShopHome](../web/backend/src/qq/actionRegistry.ts#L1038) | 按名直接调用 | [deepSea.ts:302](../web/backend/src/workers/modules/deepSea.ts#L302) |
| 109 | [NCQTShopBuy](../web/backend/src/qq/actionRegistry.ts#L1045) | 按名直接调用 | [deepSea.ts:308](../web/backend/src/workers/modules/deepSea.ts#L308) |
| 110 | [NCQTLevelUpQT](../web/backend/src/qq/actionRegistry.ts#L1054) | 同名字符串 | [cgi.ts:590](../web/backend/src/qq/cgi.ts#L590)、[deepSea.ts:202](../web/backend/src/workers/modules/deepSea.ts#L202)、[deepSea.ts:240](../web/backend/src/workers/modules/deepSea.ts#L240) 等 4 处 |
| 111 | [NCQTPlusDeep](../web/backend/src/qq/actionRegistry.ts#L1066) | 同名字符串 | [cgi.ts:590](../web/backend/src/qq/cgi.ts#L590)、[deepSea.ts:202](../web/backend/src/workers/modules/deepSea.ts#L202)、[deepSea.ts:211](../web/backend/src/workers/modules/deepSea.ts#L211) |
| 112 | [NCMPHome](../web/backend/src/qq/actionRegistry.ts#L1077) | 按名直接调用 | [cgi.ts:1031](../web/backend/src/qq/cgi.ts#L1031)、[scheduler.ts:5254](../web/backend/src/workers/scheduler.ts#L5254) |
| 113 | [NCMPHarvest](../web/backend/src/qq/actionRegistry.ts#L1084) | 按名直接调用 | [scheduler.ts:5516](../web/backend/src/workers/scheduler.ts#L5516) |
| 114 | [NCMPPickUp](../web/backend/src/qq/actionRegistry.ts#L1091) | 同名字符串 | [magicPoolDaily.ts:12](../web/backend/src/workers/modules/magicPoolDaily.ts#L12)、[magicPoolDaily.ts:40](../web/backend/src/workers/modules/magicPoolDaily.ts#L40)、[magicPoolDaily.ts:108](../web/backend/src/workers/modules/magicPoolDaily.ts#L108) 等 4 处 |
| 115 | [NCMPPlant](../web/backend/src/qq/actionRegistry.ts#L1101) | 按名直接调用 | [magicPoolPlanting.ts:81](../web/backend/src/workers/modules/magicPoolPlanting.ts#L81) |
| 116 | [NCMPAddFood](../web/backend/src/qq/actionRegistry.ts#L1114) | 按名直接调用 | [guardFeeding.ts:78](../web/backend/src/workers/modules/guardFeeding.ts#L78)、[guardWash.ts:256](../web/backend/src/workers/modules/guardWash.ts#L256) |
| 117 | [NCMPOpenLand](../web/backend/src/qq/actionRegistry.ts#L1125) | 按名直接调用 | [magicPoolLandDevelopment.ts:86](../web/backend/src/workers/modules/magicPoolLandDevelopment.ts#L86) |
| 118 | [NCMPBuySeed](../web/backend/src/qq/actionRegistry.ts#L1136) | 按名直接调用 | [magicPoolPlanting.ts:145](../web/backend/src/workers/modules/magicPoolPlanting.ts#L145) |
| 119 | [NCMPPKHome](../web/backend/src/qq/actionRegistry.ts#L1146) | 按名直接调用 | [magicPoolArena.ts:54](../web/backend/src/workers/modules/magicPoolArena.ts#L54) |
| 120 | [NCMPPKDayGift](../web/backend/src/qq/actionRegistry.ts#L1153) | 同名字符串 | [magicPoolArena.ts:82](../web/backend/src/workers/modules/magicPoolArena.ts#L82) |
| 121 | [NCMPPKMonthGift](../web/backend/src/qq/actionRegistry.ts#L1160) | 同名字符串 | [magicPoolArena.ts:84](../web/backend/src/workers/modules/magicPoolArena.ts#L84) |
| 122 | [NCMPPKPutOnHeros](../web/backend/src/qq/actionRegistry.ts#L1167) | 按名直接调用 | [magicPoolArena.ts:114](../web/backend/src/workers/modules/magicPoolArena.ts#L114) |
| 123 | [NCMPPKMatchPK](../web/backend/src/qq/actionRegistry.ts#L1178) | 按名直接调用 | [magicPoolArena.ts:130](../web/backend/src/workers/modules/magicPoolArena.ts#L130) |
| 124 | [NCMPPKDoPK](../web/backend/src/qq/actionRegistry.ts#L1187) | 按名直接调用 | [magicPoolArena.ts:151](../web/backend/src/workers/modules/magicPoolArena.ts#L151) |
| 125 | [NCMPPKExchange](../web/backend/src/qq/actionRegistry.ts#L1194) | 按名直接调用 | [magicPoolArena.ts:174](../web/backend/src/workers/modules/magicPoolArena.ts#L174) |
| 126 | [NCMPPKExchangeHome](../web/backend/src/qq/actionRegistry.ts#L1203) | 按名直接调用 | [magicPoolArena.ts:165](../web/backend/src/workers/modules/magicPoolArena.ts#L165) |
| 127 | [NCMPHistory](../web/backend/src/qq/actionRegistry.ts#L1210) | 按名直接调用 | [magicPoolDaily.ts:95](../web/backend/src/workers/modules/magicPoolDaily.ts#L95) |
| 128 | [NCMPCrop](../web/backend/src/qq/actionRegistry.ts#L1217) | 按名直接调用 | [cgi.ts:1036](../web/backend/src/qq/cgi.ts#L1036) |
| 129 | [NCMPHero](../web/backend/src/qq/actionRegistry.ts#L1224) | 按名直接调用 | [guardFeeding.ts:35](../web/backend/src/workers/modules/guardFeeding.ts#L35)、[guardWash.ts:150](../web/backend/src/workers/modules/guardWash.ts#L150)、[magicPoolArena.ts:101](../web/backend/src/workers/modules/magicPoolArena.ts#L101) 等 5 处 |
| 130 | [NCPMUpgradeLand](../web/backend/src/qq/actionRegistry.ts#L1231) | 按名直接调用 | [magicPoolLandDevelopment.ts:65](../web/backend/src/workers/modules/magicPoolLandDevelopment.ts#L65) |
| 131 | [NCMPUseTool](../web/backend/src/qq/actionRegistry.ts#L1240) | 按名直接调用 | [magicPoolGreen.ts:35](../web/backend/src/workers/modules/magicPoolGreen.ts#L35) |
| 132 | [NCMPMissionHome](../web/backend/src/qq/actionRegistry.ts#L1253) | 按名直接调用 | [magicPoolDaily.ts:86](../web/backend/src/workers/modules/magicPoolDaily.ts#L86) |
| 133 | [NCMPMissionGift](../web/backend/src/qq/actionRegistry.ts#L1260) | 同名字符串 | [magicPoolDaily.ts:12](../web/backend/src/workers/modules/magicPoolDaily.ts#L12)、[magicPoolDaily.ts:67](../web/backend/src/workers/modules/magicPoolDaily.ts#L67) |
| 134 | [NCMPMissionBox](../web/backend/src/qq/actionRegistry.ts#L1269) | 同名字符串 | [magicPoolDaily.ts:12](../web/backend/src/workers/modules/magicPoolDaily.ts#L12)、[magicPoolDaily.ts:78](../web/backend/src/workers/modules/magicPoolDaily.ts#L78) |
| 135 | [NCMPVIPHome](../web/backend/src/qq/actionRegistry.ts#L1278) | 按名直接调用 | [magicPoolDaily.ts:124](../web/backend/src/workers/modules/magicPoolDaily.ts#L124) |
| 136 | [NCMPVIPDayGift](../web/backend/src/qq/actionRegistry.ts#L1285) | 同名字符串 | [magicPoolDaily.ts:12](../web/backend/src/workers/modules/magicPoolDaily.ts#L12)、[magicPoolDaily.ts:41](../web/backend/src/workers/modules/magicPoolDaily.ts#L41)、[magicPoolDaily.ts:128](../web/backend/src/workers/modules/magicPoolDaily.ts#L128) |
| 137 | [NCMPXYHome](../web/backend/src/qq/actionRegistry.ts#L1292) | 按名直接调用 | [magicPoolXuanyuan.ts:21](../web/backend/src/workers/modules/magicPoolXuanyuan.ts#L21) |
| 138 | [NCMPXYGetDailyGift](../web/backend/src/qq/actionRegistry.ts#L1299) | 同名字符串 | [magicPoolXuanyuan.ts:36](../web/backend/src/workers/modules/magicPoolXuanyuan.ts#L36) |
| 139 | [NCMPXYGetWeeklyGift](../web/backend/src/qq/actionRegistry.ts#L1308) | 同名字符串 | [magicPoolXuanyuan.ts:38](../web/backend/src/workers/modules/magicPoolXuanyuan.ts#L38) |
| 140 | [NCMPXYGetDailyLastGift](../web/backend/src/qq/actionRegistry.ts#L1317) | 同名字符串 | [magicPoolXuanyuan.ts:33](../web/backend/src/workers/modules/magicPoolXuanyuan.ts#L33) |
| 141 | [NCHBHome](../web/backend/src/qq/actionRegistry.ts#L1326) | 按名直接调用 | [farmEngine.ts:351](../web/backend/src/workers/farmEngine.ts#L351)、[farmEngine.ts:1568](../web/backend/src/workers/farmEngine.ts#L1568)、[farmEngine.ts:1629](../web/backend/src/workers/farmEngine.ts#L1629) 等 11 处 |
| 142 | [NCHBGetSeeds](../web/backend/src/qq/actionRegistry.ts#L1333) | 按名直接调用 | [desktopJieqi.ts:106](../web/backend/src/workers/modules/desktopJieqi.ts#L106) |
| 143 | [NCHBOrderHome](../web/backend/src/qq/actionRegistry.ts#L1340) | 按名直接调用 | [desktopJieqiOrders.ts:138](../web/backend/src/workers/modules/desktopJieqiOrders.ts#L138)、[timeFarmSuite.ts:204](../web/backend/src/workers/modules/timeFarmSuite.ts#L204) |
| 144 | [NCHBOrderCommit](../web/backend/src/qq/actionRegistry.ts#L1349) | 同名字符串 | [desktopJieqiOrders.ts:7](../web/backend/src/workers/modules/desktopJieqiOrders.ts#L7)、[desktopJieqiOrders.ts:184](../web/backend/src/workers/modules/desktopJieqiOrders.ts#L184)、[desktopJieqiOrders.ts:190](../web/backend/src/workers/modules/desktopJieqiOrders.ts#L190) 等 9 处 |
| 145 | [NCHBOrderRefresh](../web/backend/src/qq/actionRegistry.ts#L1358) | 同名字符串 | [desktopJieqiOrders.ts:7](../web/backend/src/workers/modules/desktopJieqiOrders.ts#L7)、[desktopJieqiOrders.ts:184](../web/backend/src/workers/modules/desktopJieqiOrders.ts#L184)、[desktopJieqiOrders.ts:185](../web/backend/src/workers/modules/desktopJieqiOrders.ts#L185) 等 9 处 |
| 146 | [NCHBShopHome](../web/backend/src/qq/actionRegistry.ts#L1367) | 按名直接调用 | [desktopJieqiUpgrades.ts:95](../web/backend/src/workers/modules/desktopJieqiUpgrades.ts#L95)、[timeFarmSuite.ts:198](../web/backend/src/workers/modules/timeFarmSuite.ts#L198) |
| 147 | [NCHBShopBuy](../web/backend/src/qq/actionRegistry.ts#L1376) | 按名直接调用 | [desktopJieqiUpgrades.ts:110](../web/backend/src/workers/modules/desktopJieqiUpgrades.ts#L110) |
| 148 | [NCHBSunGift](../web/backend/src/qq/actionRegistry.ts#L1386) | 按名直接调用 | [desktopJieqi.ts:93](../web/backend/src/workers/modules/desktopJieqi.ts#L93) |
| 149 | [NCHBSkillHome](../web/backend/src/qq/actionRegistry.ts#L1395) | 按名直接调用 | [desktopJieqiUpgrades.ts:128](../web/backend/src/workers/modules/desktopJieqiUpgrades.ts#L128)、[timeFarmSuite.ts:201](../web/backend/src/workers/modules/timeFarmSuite.ts#L201) |
| 150 | [NCHBSkillLevelUp](../web/backend/src/qq/actionRegistry.ts#L1402) | 按名直接调用 | [desktopJieqiUpgrades.ts:146](../web/backend/src/workers/modules/desktopJieqiUpgrades.ts#L146) |
| 151 | [NCJZHome](../web/backend/src/qq/actionRegistry.ts#L1411) | 同名字符串 | [desktopFarmFamily.ts:108](../web/backend/src/workers/modules/desktopFarmFamily.ts#L108) |
| 152 | [NCJZSign](../web/backend/src/qq/actionRegistry.ts#L1418) | 按名直接调用 | [cgi.ts:1249](../web/backend/src/qq/cgi.ts#L1249) |
| 153 | [NCJZTaskList](../web/backend/src/qq/actionRegistry.ts#L1425) | 同名字符串 | [desktopFarmFamily.ts:195](../web/backend/src/workers/modules/desktopFarmFamily.ts#L195) |
| 154 | [NCJZTaskGift](../web/backend/src/qq/actionRegistry.ts#L1432) | 同名字符串 | [desktopFarmFamily.ts:201](../web/backend/src/workers/modules/desktopFarmFamily.ts#L201) |
| 155 | [NCJZShopList](../web/backend/src/qq/actionRegistry.ts#L1441) | 同名字符串 | [desktopFarmFamily.ts:206](../web/backend/src/workers/modules/desktopFarmFamily.ts#L206) |
| 156 | [NCJZShopGift](../web/backend/src/qq/actionRegistry.ts#L1448) | 同名字符串 | [desktopFarmFamily.ts:221](../web/backend/src/workers/modules/desktopFarmFamily.ts#L221) |
| 157 | [NCJZJoin](../web/backend/src/qq/actionRegistry.ts#L1457) | 同名字符串 | [desktopFarmFamily.ts:141](../web/backend/src/workers/modules/desktopFarmFamily.ts#L141) |
| 158 | [NCJZCancelJoin](../web/backend/src/qq/actionRegistry.ts#L1466) | 同名字符串 | [desktopFarmFamily.ts:126](../web/backend/src/workers/modules/desktopFarmFamily.ts#L126) |
| 159 | [NCJZNOJoin](../web/backend/src/qq/actionRegistry.ts#L1475) | 同名字符串 | [desktopFarmFamily.ts:129](../web/backend/src/workers/modules/desktopFarmFamily.ts#L129) |
| 160 | [NCJZMyJoin](../web/backend/src/qq/actionRegistry.ts#L1484) | 按名直接调用 | [desktopFarmFamily.ts:111](../web/backend/src/workers/modules/desktopFarmFamily.ts#L111) |
| 161 | [NCJZAccept](../web/backend/src/qq/actionRegistry.ts#L1491) | 同名字符串 | [desktopFarmFamily.ts:184](../web/backend/src/workers/modules/desktopFarmFamily.ts#L184) |
| 162 | [NCJZAcceptList](../web/backend/src/qq/actionRegistry.ts#L1502) | 同名字符串 | [desktopFarmFamily.ts:178](../web/backend/src/workers/modules/desktopFarmFamily.ts#L178) |
| 163 | [NCJZMemberList](../web/backend/src/qq/actionRegistry.ts#L1509) | 同名字符串 | [desktopFarmFamily.ts:166](../web/backend/src/workers/modules/desktopFarmFamily.ts#L166) |
| 164 | [NCJZMemberOut](../web/backend/src/qq/actionRegistry.ts#L1516) | 同名字符串 | [desktopFarmFamily.ts:173](../web/backend/src/workers/modules/desktopFarmFamily.ts#L173) |
| 165 | [NCJZTreeHome](../web/backend/src/qq/actionRegistry.ts#L1527) | 同名字符串 | [desktopFarmFamily.ts:228](../web/backend/src/workers/modules/desktopFarmFamily.ts#L228) |
| 166 | [NCJZTreeGift](../web/backend/src/qq/actionRegistry.ts#L1534) | 同名字符串 | [desktopFarmFamily.ts:233](../web/backend/src/workers/modules/desktopFarmFamily.ts#L233) |
| 167 | [NCJZXBHome](../web/backend/src/qq/actionRegistry.ts#L1541) | 同名字符串 | [desktopFarmFamily.ts:238](../web/backend/src/workers/modules/desktopFarmFamily.ts#L238) |
| 168 | [NCJZXBExchange](../web/backend/src/qq/actionRegistry.ts#L1548) | 同名字符串 | [desktopFarmFamily.ts:252](../web/backend/src/workers/modules/desktopFarmFamily.ts#L252) |
| 169 | [NCMPTowerHome](../web/backend/src/qq/actionRegistry.ts#L1557) | 按名直接调用 | [cgi.ts:1037](../web/backend/src/qq/cgi.ts#L1037) |
| 170 | [NCMPTowerDig](../web/backend/src/qq/actionRegistry.ts#L1564) | 按名直接调用 | [magicPoolTowerExploration.ts:124](../web/backend/src/workers/modules/magicPoolTowerExploration.ts#L124) |
| 171 | [NCMPTowerUD](../web/backend/src/qq/actionRegistry.ts#L1574) | 同名字符串 | [magicPoolTowerRoster.ts:66](../web/backend/src/workers/modules/magicPoolTowerRoster.ts#L66) |
| 172 | [NCMPUD](../web/backend/src/qq/actionRegistry.ts#L1585) | 同名字符串 | [magicPoolTowerRoster.ts:66](../web/backend/src/workers/modules/magicPoolTowerRoster.ts#L66) |
| 173 | [NCMPTowerUP](../web/backend/src/qq/actionRegistry.ts#L1596) | 按名直接调用 | [magicPoolTowerExploration.ts:104](../web/backend/src/workers/modules/magicPoolTowerExploration.ts#L104) |
| 174 | [NCMPTowerDown](../web/backend/src/qq/actionRegistry.ts#L1603) | 同名字符串 | [magicPoolTower.ts:24](../web/backend/src/workers/modules/magicPoolTower.ts#L24)、[magicPoolTower.ts:35](../web/backend/src/workers/modules/magicPoolTower.ts#L35)、[magicPoolTower.ts:46](../web/backend/src/workers/modules/magicPoolTower.ts#L46) |
| 175 | [NCMPTowerUnlock](../web/backend/src/qq/actionRegistry.ts#L1610) | 同名字符串 | [magicPoolTower.ts:24](../web/backend/src/workers/modules/magicPoolTower.ts#L24)、[magicPoolTower.ts:34](../web/backend/src/workers/modules/magicPoolTower.ts#L34)、[magicPoolTower.ts:42](../web/backend/src/workers/modules/magicPoolTower.ts#L42) 等 4 处 |
| 176 | [NCXTHome](../web/backend/src/qq/actionRegistry.ts#L1617) | 按名直接调用 | [cgi.ts:1030](../web/backend/src/qq/cgi.ts#L1030)、[xiaotan.ts:283](../web/backend/src/workers/modules/xiaotan.ts#L283) |
| 177 | [NCXTSaleNPC](../web/backend/src/qq/actionRegistry.ts#L1629) | 按名直接调用 | [xiaotanSales.ts:118](../web/backend/src/workers/modules/xiaotanSales.ts#L118) |
| 178 | [NCXTNPCGift](../web/backend/src/qq/actionRegistry.ts#L1644) | 按名直接调用 | [xiaotanSales.ts:133](../web/backend/src/workers/modules/xiaotanSales.ts#L133) |
| 179 | [NCXTShowGoods](../web/backend/src/qq/actionRegistry.ts#L1651) | 同名字符串 | [xiaotanSales.ts:344](../web/backend/src/workers/modules/xiaotanSales.ts#L344) |
| 180 | [NCXTOffGoods](../web/backend/src/qq/actionRegistry.ts#L1664) | 同名字符串 | [xiaotanSales.ts:306](../web/backend/src/workers/modules/xiaotanSales.ts#L306)、[scheduler.ts:1494](../web/backend/src/workers/scheduler.ts#L1494) |
| 181 | [NCXTADGoods](../web/backend/src/qq/actionRegistry.ts#L1673) | 同名字符串 | [xiaotanSales.ts:288](../web/backend/src/workers/modules/xiaotanSales.ts#L288)、[scheduler.ts:1494](../web/backend/src/workers/scheduler.ts#L1494) |
| 182 | [NCXTHarvest](../web/backend/src/qq/actionRegistry.ts#L1682) | 同名字符串 | [farmDaily.ts:225](../web/backend/src/workers/modules/farmDaily.ts#L225)、[xiaotanSales.ts:275](../web/backend/src/workers/modules/xiaotanSales.ts#L275) |
| 183 | [NCXTLevelUpShelf](../web/backend/src/qq/actionRegistry.ts#L1691) | 按名直接调用 | [xiaotanUpgrades.ts:89](../web/backend/src/workers/modules/xiaotanUpgrades.ts#L89) |
| 184 | [NCXTLevelUp](../web/backend/src/qq/actionRegistry.ts#L1701) | 按名直接调用 | [xiaotanUpgrades.ts:48](../web/backend/src/workers/modules/xiaotanUpgrades.ts#L48) |
| 185 | [NCXTBuyGoods](../web/backend/src/qq/actionRegistry.ts#L1708) | 按名直接调用 | [xiaotan.ts:300](../web/backend/src/workers/modules/xiaotan.ts#L300) |
| 186 | [NCXTGetADs](../web/backend/src/qq/actionRegistry.ts#L1719) | 按名直接调用 | [xiaotan.ts:402](../web/backend/src/workers/modules/xiaotan.ts#L402) |
| 187 | [NCNewLandHome](../web/backend/src/qq/actionRegistry.ts#L1726) | 按名直接调用 | [nutrientTasks.ts:69](../web/backend/src/workers/modules/nutrientTasks.ts#L69) |
| 188 | [NCNewLandTask](../web/backend/src/qq/actionRegistry.ts#L1733) | 按名直接调用 | [nutrientTasks.ts:88](../web/backend/src/workers/modules/nutrientTasks.ts#L88) |
| 189 | [NCNewLandBuy](../web/backend/src/qq/actionRegistry.ts#L1743) | 按名直接调用 | [nutrientTasks.ts:109](../web/backend/src/workers/modules/nutrientTasks.ts#L109) |
| 190 | [NCOpenPool](../web/backend/src/qq/actionRegistry.ts#L1750) | 按名直接调用 | [fishPool.ts:68](../web/backend/src/workers/modules/fishPool.ts#L68) |
| 191 | [NCLevelUpPool](../web/backend/src/qq/actionRegistry.ts#L1757) | 按名直接调用 | [fishPieces.ts:158](../web/backend/src/workers/modules/fishPieces.ts#L158)、[fishPool.ts:74](../web/backend/src/workers/modules/fishPool.ts#L74) |
| 192 | [NCFishPutIn](../web/backend/src/qq/actionRegistry.ts#L1764) | 按名直接调用 | [fishPair.ts:35](../web/backend/src/workers/modules/fishPair.ts#L35)、[fishPair.ts:63](../web/backend/src/workers/modules/fishPair.ts#L63) |
| 193 | [NCFishGet](../web/backend/src/qq/actionRegistry.ts#L1775) | 按名直接调用 | [fishPair.ts:46](../web/backend/src/workers/modules/fishPair.ts#L46)、[fishPair.ts:68](../web/backend/src/workers/modules/fishPair.ts#L68) |
| 194 | [NCFishMaker](../web/backend/src/qq/actionRegistry.ts#L1786) | 按名直接调用 | [fishPieces.ts:202](../web/backend/src/workers/modules/fishPieces.ts#L202) |
| 195 | [NCFishUsePearl](../web/backend/src/qq/actionRegistry.ts#L1795) | 按名直接调用 | [fishPieces.ts:134](../web/backend/src/workers/modules/fishPieces.ts#L134) |
| 196 | [NCFishPDHome](../web/backend/src/qq/actionRegistry.ts#L1805) | 按名直接调用 | [fishPair.ts:19](../web/backend/src/workers/modules/fishPair.ts#L19) |
| 197 | [NCFishPiece](../web/backend/src/qq/actionRegistry.ts#L1812) | 按名直接调用 | [fishPieces.ts:226](../web/backend/src/workers/modules/fishPieces.ts#L226) |
| 198 | [NCMussleHome](../web/backend/src/qq/actionRegistry.ts#L1819) | 按名直接调用 | [cgi.ts:1270](../web/backend/src/qq/cgi.ts#L1270)、[mussel.ts:67](../web/backend/src/workers/modules/mussel.ts#L67) |
| 199 | [NCMussleHarvest](../web/backend/src/qq/actionRegistry.ts#L1826) | 按名直接调用 | [cgi.ts:1271](../web/backend/src/qq/cgi.ts#L1271)、[mussel.ts:74](../web/backend/src/workers/modules/mussel.ts#L74) |
| 200 | [NCMussleBuy](../web/backend/src/qq/actionRegistry.ts#L1833) | 按名直接调用 | [mussel.ts:99](../web/backend/src/workers/modules/mussel.ts#L99) |
| 201 | [NCMussleFeed](../web/backend/src/qq/actionRegistry.ts#L1845) | 按名直接调用 | [cgi.ts:1272](../web/backend/src/qq/cgi.ts#L1272)、[mussel.ts:106](../web/backend/src/workers/modules/mussel.ts#L106) |
| 202 | [NCMussleSick](../web/backend/src/qq/actionRegistry.ts#L1854) | 按名直接调用 | [cgi.ts:1273](../web/backend/src/qq/cgi.ts#L1273)、[mussel.ts:91](../web/backend/src/workers/modules/mussel.ts#L91) |
| 203 | [NCFuseHome](../web/backend/src/qq/actionRegistry.ts#L1863) | 按名直接调用 | [cgi.ts:1029](../web/backend/src/qq/cgi.ts#L1029) |
| 204 | [NCFusePlant](../web/backend/src/qq/actionRegistry.ts#L1870) | 同名字符串 | [seedEssence.ts:296](../web/backend/src/workers/modules/seedEssence.ts#L296)、[seedEssence.ts:320](../web/backend/src/workers/modules/seedEssence.ts#L320) |
| 205 | [NCFuseHarvest](../web/backend/src/qq/actionRegistry.ts#L1881) | 按名直接调用 | [cgi.ts:1263](../web/backend/src/qq/cgi.ts#L1263) |
| 206 | [NCFuseExchange](../web/backend/src/qq/actionRegistry.ts#L1890) | 按名直接调用 | [seedEssence.ts:170](../web/backend/src/workers/modules/seedEssence.ts#L170) |
| 207 | [NCFuseReFresh](../web/backend/src/qq/actionRegistry.ts#L1900) | 按名直接调用 | [seedEssence.ts:177](../web/backend/src/workers/modules/seedEssence.ts#L177) |
| 208 | [NCFuseSale](../web/backend/src/qq/actionRegistry.ts#L1907) | 同名字符串 | [seedEssence.ts:296](../web/backend/src/workers/modules/seedEssence.ts#L296)、[seedEssence.ts:337](../web/backend/src/workers/modules/seedEssence.ts#L337) |
| 209 | [UseFishTool](../web/backend/src/qq/actionRegistry.ts#L1916) | 按名直接调用 | [cgi.ts:1277](../web/backend/src/qq/cgi.ts#L1277)、[fishFood.ts:191](../web/backend/src/workers/modules/fishFood.ts#L191) |
| 210 | [NCTool](../web/backend/src/qq/actionRegistry.ts#L1926) | 按名直接调用 | [cgi.ts:1052](../web/backend/src/qq/cgi.ts#L1052)、[desktopTimeFarmTasks.ts:44](../web/backend/src/workers/modules/desktopTimeFarmTasks.ts#L44)、[fishFood.ts:138](../web/backend/src/workers/modules/fishFood.ts#L138) 等 4 处 |
| 211 | [NCGetGift](../web/backend/src/qq/actionRegistry.ts#L1933) | 端点未确认 | — |
| 212 | [NCBooksGift](../web/backend/src/qq/actionRegistry.ts#L1942) | 端点未确认 | — |
| 213 | [NCSeedsMix](../web/backend/src/qq/actionRegistry.ts#L1949) | 按名直接调用 | [seedMix.ts:210](../web/backend/src/workers/modules/seedMix.ts#L210) |
| 214 | [NCBuyDQ](../web/backend/src/qq/actionRegistry.ts#L1959) | 按名直接调用 | [desktopFarmDailyRewards.ts:182](../web/backend/src/workers/modules/desktopFarmDailyRewards.ts#L182)、[desktopFarmPlanting.ts:391](../web/backend/src/workers/modules/desktopFarmPlanting.ts#L391)、[farmShop.ts:302](../web/backend/src/workers/modules/farmShop.ts#L302) 等 6 处 |
| 215 | [NCPlantWish](../web/backend/src/qq/actionRegistry.ts#L1970) | 按名直接调用 | [wishTree.ts:329](../web/backend/src/workers/modules/wishTree.ts#L329) |
| 216 | [NCHelpWish](../web/backend/src/qq/actionRegistry.ts#L1980) | 按名直接调用 | [cgi.ts:1020](../web/backend/src/qq/cgi.ts#L1020) |
| 217 | [NCTreeStar](../web/backend/src/qq/actionRegistry.ts#L1987) | 按名直接调用 | [wishTree.ts:199](../web/backend/src/workers/modules/wishTree.ts#L199)、[wishTree.ts:210](../web/backend/src/workers/modules/wishTree.ts#L210) |
| 218 | [NCGetWish](../web/backend/src/qq/actionRegistry.ts#L1997) | 按名直接调用 | [cgi.ts:1003](../web/backend/src/qq/cgi.ts#L1003)、[cgi.ts:1013](../web/backend/src/qq/cgi.ts#L1013) |
| 219 | [NCHarvWish](../web/backend/src/qq/actionRegistry.ts#L2006) | 按名直接调用 | [cgi.ts:1260](../web/backend/src/qq/cgi.ts#L1260) |
| 220 | [NCWishPool](../web/backend/src/qq/actionRegistry.ts#L2013) | 按名直接调用 | [wishTree.ts:154](../web/backend/src/workers/modules/wishTree.ts#L154) |
| 221 | [NCOpenWishPool](../web/backend/src/qq/actionRegistry.ts#L2022) | 按名直接调用 | [wishTree.ts:155](../web/backend/src/workers/modules/wishTree.ts#L155) |
| 222 | [NCExchangeDQ](../web/backend/src/qq/actionRegistry.ts#L2031) | 按名直接调用 | [cgi.ts:1074](../web/backend/src/qq/cgi.ts#L1074) |
| 223 | [NCHiveHome](../web/backend/src/qq/actionRegistry.ts#L2040) | 按名直接调用 | [cgi.ts:979](../web/backend/src/qq/cgi.ts#L979) |
| 224 | [NCHiveWork](../web/backend/src/qq/actionRegistry.ts#L2049) | 按名直接调用 | [cgi.ts:1259](../web/backend/src/qq/cgi.ts#L1259) |
| 225 | [NCHiveUpgrade](../web/backend/src/qq/actionRegistry.ts#L2056) | 同名字符串 | [hive.ts:169](../web/backend/src/workers/modules/hive.ts#L169)、[hive.ts:226](../web/backend/src/workers/modules/hive.ts#L226) |
| 226 | [NCBeeUpgrade](../web/backend/src/qq/actionRegistry.ts#L2065) | 同名字符串 | [hive.ts:169](../web/backend/src/workers/modules/hive.ts#L169)、[hive.ts:214](../web/backend/src/workers/modules/hive.ts#L214) |
| 227 | [NCHiveFeed](../web/backend/src/qq/actionRegistry.ts#L2074) | 同名字符串 | [hive.ts:169](../web/backend/src/workers/modules/hive.ts#L169)、[hive.ts:176](../web/backend/src/workers/modules/hive.ts#L176)、[hive.ts:256](../web/backend/src/workers/modules/hive.ts#L256) |
| 228 | [NCHiveSale](../web/backend/src/qq/actionRegistry.ts#L2083) | 同名字符串 | [hive.ts:169](../web/backend/src/workers/modules/hive.ts#L169)、[hive.ts:191](../web/backend/src/workers/modules/hive.ts#L191) |
| 229 | [NCHiveHarvest](../web/backend/src/qq/actionRegistry.ts#L2093) | 按名直接调用 | [cgi.ts:1258](../web/backend/src/qq/cgi.ts#L1258) |
| 230 | [NCWorkHome](../web/backend/src/qq/actionRegistry.ts#L2100) | 按名直接调用 | [cgi.ts:1026](../web/backend/src/qq/cgi.ts#L1026) |
| 231 | [NCWorkPlant](../web/backend/src/qq/actionRegistry.ts#L2109) | 按名直接调用 | [farmEngine.ts:2433](../web/backend/src/workers/farmEngine.ts#L2433) |
| 232 | [NCWorkHarvest](../web/backend/src/qq/actionRegistry.ts#L2119) | 按名直接调用 | [cgi.ts:1261](../web/backend/src/qq/cgi.ts#L1261) |
| 233 | [NCWorkUpgrade](../web/backend/src/qq/actionRegistry.ts#L2126) | 按名直接调用 | [farmEngine.ts:2322](../web/backend/src/workers/farmEngine.ts#L2322) |
| 234 | [NCWorkBuy](../web/backend/src/qq/actionRegistry.ts#L2133) | 按名直接调用 | [farmEngine.ts:2423](../web/backend/src/workers/farmEngine.ts#L2423) |
| 235 | [NCWorkSendTimes](../web/backend/src/qq/actionRegistry.ts#L2142) | 按名直接调用 | [scheduler.ts:1572](../web/backend/src/workers/scheduler.ts#L1572)、[scheduler.ts:2956](../web/backend/src/workers/scheduler.ts#L2956) |
| 236 | [NCWorkGetTimes](../web/backend/src/qq/actionRegistry.ts#L2153) | 按名直接调用 | [farmEngine.ts:2292](../web/backend/src/workers/farmEngine.ts#L2292) |
| 237 | [NCMyWorkList](../web/backend/src/qq/actionRegistry.ts#L2164) | 按名直接调用 | [cgi.ts:1262](../web/backend/src/qq/cgi.ts#L1262) |
| 238 | [NCWorkSale](../web/backend/src/qq/actionRegistry.ts#L2171) | 按名直接调用 | [workshop.ts:251](../web/backend/src/workers/modules/workshop.ts#L251) |
| 239 | [NCWorkFreeCD](../web/backend/src/qq/actionRegistry.ts#L2181) | 按名直接调用 | [farmEngine.ts:2411](../web/backend/src/workers/farmEngine.ts#L2411) |
| 240 | [NCOrderHome](../web/backend/src/qq/actionRegistry.ts#L2190) | 按名直接调用 | [cgi.ts:1028](../web/backend/src/qq/cgi.ts#L1028) |
| 241 | [NCOrderCancel](../web/backend/src/qq/actionRegistry.ts#L2197) | 按名直接调用 | [transportOrders.ts:304](../web/backend/src/workers/modules/transportOrders.ts#L304)、[scheduler.ts:8225](../web/backend/src/workers/scheduler.ts#L8225) |
| 242 | [NCOrderCommit](../web/backend/src/qq/actionRegistry.ts#L2206) | 按名直接调用 | [transportOrders.ts:341](../web/backend/src/workers/modules/transportOrders.ts#L341)、[scheduler.ts:8224](../web/backend/src/workers/scheduler.ts#L8224) |
| 243 | [NCOrderFreeCD](../web/backend/src/qq/actionRegistry.ts#L2215) | 按名直接调用 | [transportOrders.ts:320](../web/backend/src/workers/modules/transportOrders.ts#L320)、[scheduler.ts:8226](../web/backend/src/workers/scheduler.ts#L8226) |
| 244 | [NCUseTool](../web/backend/src/qq/actionRegistry.ts#L2225) | 按名直接调用 | [desktopFarmFertilizer.ts:246](../web/backend/src/workers/modules/desktopFarmFertilizer.ts#L246) |
| 245 | [FishHarvest](../web/backend/src/qq/actionRegistry.ts#L2236) | 按名直接调用 | [cgi.ts:1274](../web/backend/src/qq/cgi.ts#L1274)、[fishPool.ts:106](../web/backend/src/workers/modules/fishPool.ts#L106)、[fishPool.ts:145](../web/backend/src/workers/modules/fishPool.ts#L145) |
| 246 | [GetFishList](../web/backend/src/qq/actionRegistry.ts#L2247) | 端点未确认 | — |
| 247 | [BuyFish](../web/backend/src/qq/actionRegistry.ts#L2254) | 按名直接调用 | [cgi.ts:1280](../web/backend/src/qq/cgi.ts#L1280)、[farmShop.ts:300](../web/backend/src/workers/modules/farmShop.ts#L300)、[fishStock.ts:215](../web/backend/src/workers/modules/fishStock.ts#L215) |
| 248 | [Unlock](../web/backend/src/qq/actionRegistry.ts#L2264) | 按名直接调用 | [cgi.ts:1285](../web/backend/src/qq/cgi.ts#L1285)、[farmShop.ts:322](../web/backend/src/workers/modules/farmShop.ts#L322)、[fishStock.ts:218](../web/backend/src/workers/modules/fishStock.ts#L218) |
| 249 | [MyFish](../web/backend/src/qq/actionRegistry.ts#L2273) | 按名直接调用 | [cgi.ts:1266](../web/backend/src/qq/cgi.ts#L1266)、[cgi.ts:1268](../web/backend/src/qq/cgi.ts#L1268)、[fishFood.ts:148](../web/backend/src/workers/modules/fishFood.ts#L148) 等 9 处 |
| 250 | [FishSteal](../web/backend/src/qq/actionRegistry.ts#L2280) | 按名直接调用 | [farmEngine.ts:1900](../web/backend/src/workers/farmEngine.ts#L1900) |
| 251 | [NCDoBad](../web/backend/src/qq/actionRegistry.ts#L2292) | 按名直接调用 | [cgi.ts:1136](../web/backend/src/qq/cgi.ts#L1136) |
| 252 | [SignHome](../web/backend/src/qq/actionRegistry.ts#L2299) | 按名直接调用 | [desktopSignin.ts:46](../web/backend/src/workers/modules/desktopSignin.ts#L46) |
| 253 | [SignDay](../web/backend/src/qq/actionRegistry.ts#L2306) | 按名直接调用 | [desktopSignin.ts:51](../web/backend/src/workers/modules/desktopSignin.ts#L51) |
| 254 | [SignDraw](../web/backend/src/qq/actionRegistry.ts#L2313) | 按名直接调用 | [desktopSignin.ts:40](../web/backend/src/workers/modules/desktopSignin.ts#L40) |
| 255 | [FishRaise](../web/backend/src/qq/actionRegistry.ts#L2322) | 按名直接调用 | [cgi.ts:1275](../web/backend/src/qq/cgi.ts#L1275)、[fishStock.ts:151](../web/backend/src/workers/modules/fishStock.ts#L151) |
| 256 | [FishOpen](../web/backend/src/qq/actionRegistry.ts#L2331) | 按名直接调用 | [cgi.ts:1286](../web/backend/src/qq/cgi.ts#L1286)、[fishPool.ts:56](../web/backend/src/workers/modules/fishPool.ts#L56) |
| 257 | [FishStore](../web/backend/src/qq/actionRegistry.ts#L2338) | 按名直接调用 | [cgi.ts:1279](../web/backend/src/qq/cgi.ts#L1279) |
| 258 | [OpenBlackLand](../web/backend/src/qq/actionRegistry.ts#L2348) | 同名字符串 | [farmEngine.ts:1193](../web/backend/src/workers/farmEngine.ts#L1193)、[farmEngine.ts:1236](../web/backend/src/workers/farmEngine.ts#L1236)、[farmEngine.ts:1240](../web/backend/src/workers/farmEngine.ts#L1240) |
| 259 | [OpenGoldLand](../web/backend/src/qq/actionRegistry.ts#L2357) | 同名字符串 | [farmEngine.ts:1194](../web/backend/src/workers/farmEngine.ts#L1194)、[farmEngine.ts:1236](../web/backend/src/workers/farmEngine.ts#L1236)、[farmEngine.ts:1241](../web/backend/src/workers/farmEngine.ts#L1241) |
| 260 | [OpenPurpleLand](../web/backend/src/qq/actionRegistry.ts#L2366) | 同名字符串 | [farmEngine.ts:1195](../web/backend/src/workers/farmEngine.ts#L1195)、[farmEngine.ts:1202](../web/backend/src/workers/farmEngine.ts#L1202)、[farmEngine.ts:1236](../web/backend/src/workers/farmEngine.ts#L1236) 等 5 处 |
| 261 | [OpenBlueLand](../web/backend/src/qq/actionRegistry.ts#L2375) | 同名字符串 | [farmEngine.ts:1196](../web/backend/src/workers/farmEngine.ts#L1196)、[farmEngine.ts:1275](../web/backend/src/workers/farmEngine.ts#L1275)、[farmEngine.ts:1277](../web/backend/src/workers/farmEngine.ts#L1277) 等 4 处 |
| 262 | [OpenBlackGoldLand](../web/backend/src/qq/actionRegistry.ts#L2384) | 同名字符串 | [farmEngine.ts:1197](../web/backend/src/workers/farmEngine.ts#L1197)、[farmEngine.ts:1275](../web/backend/src/workers/farmEngine.ts#L1275) |
| 263 | [NCGetBound](../web/backend/src/qq/actionRegistry.ts#L2393) | 端点未确认 | — |
| 264 | [NCSendBound](../web/backend/src/qq/actionRegistry.ts#L2400) | 端点未确认 | — |
| 265 | [NCOpenBound](../web/backend/src/qq/actionRegistry.ts#L2410) | 端点未确认 | — |
| 266 | [FishSale](../web/backend/src/qq/actionRegistry.ts#L2420) | 按名直接调用 | [cgi.ts:1281](../web/backend/src/qq/cgi.ts#L1281)、[cgi.ts:1283](../web/backend/src/qq/cgi.ts#L1283) |

## MC

| ID | 注册动作 | 本地锚点类型 | 位置 |
|---:|---|---|---|
| 0 | [GetMyPasture](../web/backend/src/qq/actionRegistry.ts#L2438) | 按名直接调用 | [cgi.ts:1547](../web/backend/src/qq/cgi.ts#L1547)、[cgi.ts:1550](../web/backend/src/qq/cgi.ts#L1550) |
| 1 | [BuyAnimal](../web/backend/src/qq/actionRegistry.ts#L2450) | 同名字符串 | [cgi.ts:408](../web/backend/src/qq/cgi.ts#L408)、[cgi.ts:774](../web/backend/src/qq/cgi.ts#L774)、[cgi.ts:1050](../web/backend/src/qq/cgi.ts#L1050) 等 12 处 |
| 2 | [HarvestA](../web/backend/src/qq/actionRegistry.ts#L2461) | 按名直接调用 | [cgi.ts:1582](../web/backend/src/qq/cgi.ts#L1582) |
| 3 | [HarvestP](../web/backend/src/qq/actionRegistry.ts#L2476) | 按名直接调用 | [cgi.ts:1160](../web/backend/src/qq/cgi.ts#L1160)、[cgi.ts:1579](../web/backend/src/qq/cgi.ts#L1579) |
| 4 | [MCVIPGift](../web/backend/src/qq/actionRegistry.ts#L2489) | 按名直接调用 | [scheduler.ts:3759](../web/backend/src/workers/scheduler.ts#L3759) |
| 5 | [MCGetSprite](../web/backend/src/qq/actionRegistry.ts#L2499) | 按名直接调用 | [cgi.ts:1562](../web/backend/src/qq/cgi.ts#L1562)、[cgi.ts:1564](../web/backend/src/qq/cgi.ts#L1564) |
| 6 | [MCSpriteRank](../web/backend/src/qq/actionRegistry.ts#L2510) | 按名直接调用 | [ranchEngine.ts:1193](../web/backend/src/workers/ranchEngine.ts#L1193)、[scheduler.ts:7861](../web/backend/src/workers/scheduler.ts#L7861) |
| 7 | [MCSpritePlay](../web/backend/src/qq/actionRegistry.ts#L2517) | 按名直接调用 | [cgi.ts:1626](../web/backend/src/qq/cgi.ts#L1626) |
| 8 | [MCSpriteUseTool](../web/backend/src/qq/actionRegistry.ts#L2529) | 按名直接调用 | [cgi.ts:1629](../web/backend/src/qq/cgi.ts#L1629) |
| 9 | [MCSpritePK](../web/backend/src/qq/actionRegistry.ts#L2542) | 按名直接调用 | [cgi.ts:1627](../web/backend/src/qq/cgi.ts#L1627)、[ranchSpriteGarden.ts:201](../web/backend/src/workers/modules/ranchSpriteGarden.ts#L201) |
| 10 | [MCSpriteBag](../web/backend/src/qq/actionRegistry.ts#L2554) | 按名直接调用 | [ranchSpriteGarden.ts:153](../web/backend/src/workers/modules/ranchSpriteGarden.ts#L153)、[ranchEngine.ts:1199](../web/backend/src/workers/ranchEngine.ts#L1199)、[scheduler.ts:7847](../web/backend/src/workers/scheduler.ts#L7847) |
| 11 | [MCSpriteBuyTool](../web/backend/src/qq/actionRegistry.ts#L2564) | 按名直接调用 | [ranchSpriteDaily.ts:31](../web/backend/src/workers/modules/ranchSpriteDaily.ts#L31) |
| 12 | [MCGetSpritePKHome](../web/backend/src/qq/actionRegistry.ts#L2574) | 端点未确认 | — |
| 13 | [MCSpritePKRank](../web/backend/src/qq/actionRegistry.ts#L2581) | 端点未确认 | — |
| 14 | [MCDoSpritePKHome](../web/backend/src/qq/actionRegistry.ts#L2588) | 端点未确认 | — |
| 15 | [MCGetPKGift](../web/backend/src/qq/actionRegistry.ts#L2597) | 按名直接调用 | [scheduler.ts:7915](../web/backend/src/workers/scheduler.ts#L7915) |
| 16 | [MCHitCan](../web/backend/src/qq/actionRegistry.ts#L2606) | 按名直接调用 | [desktopSignin.ts:207](../web/backend/src/workers/modules/desktopSignin.ts#L207) |
| 17 | [MCHitCanHome](../web/backend/src/qq/actionRegistry.ts#L2616) | 按名直接调用 | [desktopSignin.ts:206](../web/backend/src/workers/modules/desktopSignin.ts#L206) |
| 18 | [MCFreeSPHome](../web/backend/src/qq/actionRegistry.ts#L2623) | 按名直接调用 | [ranchSpriteDaily.ts:14](../web/backend/src/workers/modules/ranchSpriteDaily.ts#L14) |
| 19 | [MCFreeSPGet](../web/backend/src/qq/actionRegistry.ts#L2630) | 按名直接调用 | [ranchSpriteDaily.ts:18](../web/backend/src/workers/modules/ranchSpriteDaily.ts#L18) |
| 20 | [GetMCFriend](../web/backend/src/qq/actionRegistry.ts#L2640) | 按名直接调用 | [cgi.ts:1557](../web/backend/src/qq/cgi.ts#L1557) |
| 21 | [GetMyHigh](../web/backend/src/qq/actionRegistry.ts#L2651) | 按名直接调用 | [cgi.ts:1560](../web/backend/src/qq/cgi.ts#L1560) |
| 22 | [BuyHighFeed](../web/backend/src/qq/actionRegistry.ts#L2662) | 按名直接调用 | [ranchHighHall.ts:167](../web/backend/src/workers/modules/ranchHighHall.ts#L167)、[ranchHighHall.ts:297](../web/backend/src/workers/modules/ranchHighHall.ts#L297) |
| 23 | [HarvestHigh](../web/backend/src/qq/actionRegistry.ts#L2673) | 按名直接调用 | [cgi.ts:1622](../web/backend/src/qq/cgi.ts#L1622) |
| 24 | [FeedHigh](../web/backend/src/qq/actionRegistry.ts#L2683) | 按名直接调用 | [cgi.ts:1623](../web/backend/src/qq/cgi.ts#L1623) |
| 25 | [SaleHigh](../web/backend/src/qq/actionRegistry.ts#L2693) | 按名直接调用 | [ranchHighHall.ts:222](../web/backend/src/workers/modules/ranchHighHall.ts#L222) |
| 26 | [HelpHigh](../web/backend/src/qq/actionRegistry.ts#L2703) | 按名直接调用 | [ranchHighHall.ts:284](../web/backend/src/workers/modules/ranchHighHall.ts#L284) |
| 27 | [HighUseTool](../web/backend/src/qq/actionRegistry.ts#L2715) | 按名直接调用 | [ranchHighHall.ts:202](../web/backend/src/workers/modules/ranchHighHall.ts#L202) |
| 28 | [GetMCXunBaoHome](../web/backend/src/qq/actionRegistry.ts#L2726) | 按名直接调用 | [ranchTreasure.ts:176](../web/backend/src/workers/modules/ranchTreasure.ts#L176) |
| 29 | [MCXunBaoDig](../web/backend/src/qq/actionRegistry.ts#L2733) | 同名字符串 | [cgi.ts:368](../web/backend/src/qq/cgi.ts#L368)、[cgi.ts:776](../web/backend/src/qq/cgi.ts#L776)、[ranchTreasure.ts:193](../web/backend/src/workers/modules/ranchTreasure.ts#L193) |
| 30 | [MCXunBaoHarvest](../web/backend/src/qq/actionRegistry.ts#L2742) | 同名字符串 | [cgi.ts:369](../web/backend/src/qq/cgi.ts#L369)、[cgi.ts:776](../web/backend/src/qq/cgi.ts#L776)、[ranchTreasure.ts:193](../web/backend/src/workers/modules/ranchTreasure.ts#L193) |
| 31 | [SignHomeMC](../web/backend/src/qq/actionRegistry.ts#L2751) | 按名直接调用 | [desktopSignin.ts:87](../web/backend/src/workers/modules/desktopSignin.ts#L87) |
| 32 | [SignDayMC](../web/backend/src/qq/actionRegistry.ts#L2758) | 按名直接调用 | [desktopSignin.ts:92](../web/backend/src/workers/modules/desktopSignin.ts#L92) |
| 33 | [SignDrawMC](../web/backend/src/qq/actionRegistry.ts#L2765) | 按名直接调用 | [desktopSignin.ts:81](../web/backend/src/workers/modules/desktopSignin.ts#L81) |
| 34 | [GetTreeHome](../web/backend/src/qq/actionRegistry.ts#L2774) | 按名直接调用 | [cgi.ts:1561](../web/backend/src/qq/cgi.ts#L1561) |
| 35 | [GetTreeGift](../web/backend/src/qq/actionRegistry.ts#L2783) | 按名直接调用 | [scheduler.ts:8030](../web/backend/src/workers/scheduler.ts#L8030) |
| 36 | [BirdLevelUp](../web/backend/src/qq/actionRegistry.ts#L2790) | 按名直接调用 | [ranchBirdTree.ts:167](../web/backend/src/workers/modules/ranchBirdTree.ts#L167) |
| 37 | [TreeLevelUp](../web/backend/src/qq/actionRegistry.ts#L2799) | 按名直接调用 | [ranchBirdTree.ts:307](../web/backend/src/workers/modules/ranchBirdTree.ts#L307)、[scheduler.ts:4048](../web/backend/src/workers/scheduler.ts#L4048) |
| 38 | [BirdHarvest](../web/backend/src/qq/actionRegistry.ts#L2806) | 按名直接调用 | [cgi.ts:1624](../web/backend/src/qq/cgi.ts#L1624) |
| 39 | [BirdSale](../web/backend/src/qq/actionRegistry.ts#L2815) | 按名直接调用 | [ranchBirdTree.ts:251](../web/backend/src/workers/modules/ranchBirdTree.ts#L251) |
| 40 | [BirdWork](../web/backend/src/qq/actionRegistry.ts#L2825) | 按名直接调用 | [cgi.ts:1625](../web/backend/src/qq/cgi.ts#L1625) |
| 41 | [BirdBuy](../web/backend/src/qq/actionRegistry.ts#L2834) | 端点未确认 | — |
| 42 | [BirdBuyPiece](../web/backend/src/qq/actionRegistry.ts#L2841) | 按名直接调用 | [ranchBirdTree.ts:162](../web/backend/src/workers/modules/ranchBirdTree.ts#L162) |
| 43 | [HelpBirdHarvest](../web/backend/src/qq/actionRegistry.ts#L2850) | 按名直接调用 | [ranchBirdTree.ts:285](../web/backend/src/workers/modules/ranchBirdTree.ts#L285) |
| 44 | [HelpBirdWork](../web/backend/src/qq/actionRegistry.ts#L2857) | 按名直接调用 | [ranchBirdTree.ts:230](../web/backend/src/workers/modules/ranchBirdTree.ts#L230) |
| 45 | [BirdBag](../web/backend/src/qq/actionRegistry.ts#L2866) | 按名直接调用 | [ranchBirdTree.ts:241](../web/backend/src/workers/modules/ranchBirdTree.ts#L241) |
| 46 | [BirdHelpList](../web/backend/src/qq/actionRegistry.ts#L2873) | 按名直接调用 | [ranchBirdTree.ts:224](../web/backend/src/workers/modules/ranchBirdTree.ts#L224) |
| 47 | [GetMCHelp](../web/backend/src/qq/actionRegistry.ts#L2884) | 按名直接调用 | [ranchHighHall.ts:269](../web/backend/src/workers/modules/ranchHighHall.ts#L269)、[ranchEngine.ts:1659](../web/backend/src/workers/ranchEngine.ts#L1659)、[scheduler.ts:1577](../web/backend/src/workers/scheduler.ts#L1577) |
| 48 | [Steal](../web/backend/src/qq/actionRegistry.ts#L2896) | 按名直接调用 | [cgi.ts:1609](../web/backend/src/qq/cgi.ts#L1609) |
| 49 | [ClearDejecta](../web/backend/src/qq/actionRegistry.ts#L2908) | 同名字符串 | [cgi.ts:407](../web/backend/src/qq/cgi.ts#L407)、[cgi.ts:770](../web/backend/src/qq/cgi.ts#L770)、[cgi.ts:1603](../web/backend/src/qq/cgi.ts#L1603) 等 5 处 |
| 50 | [KillMosquito](../web/backend/src/qq/actionRegistry.ts#L2920) | 同名字符串 | [cgi.ts:406](../web/backend/src/qq/cgi.ts#L406)、[cgi.ts:770](../web/backend/src/qq/cgi.ts#L770)、[cgi.ts:1603](../web/backend/src/qq/cgi.ts#L1603) 等 7 处 |
| 51 | [MCMyHistory](../web/backend/src/qq/actionRegistry.ts#L2932) | 按名直接调用 | [ranchAtlas.ts:294](../web/backend/src/workers/modules/ranchAtlas.ts#L294)、[scheduler.ts:8637](../web/backend/src/workers/scheduler.ts#L8637)、[scheduler.ts:8681](../web/backend/src/workers/scheduler.ts#L8681) |
| 52 | [GetAnimals](../web/backend/src/qq/actionRegistry.ts#L2939) | 按名直接调用 | [cgi.ts:1566](../web/backend/src/qq/cgi.ts#L1566)、[scheduler.ts:8433](../web/backend/src/workers/scheduler.ts#L8433) |
| 53 | [Post](../web/backend/src/qq/actionRegistry.ts#L2946) | 按名直接调用 | [cgi.ts:1591](../web/backend/src/qq/cgi.ts#L1591) |
| 54 | [MCGetBag](../web/backend/src/qq/actionRegistry.ts#L2958) | 按名直接调用 | [cgi.ts:1559](../web/backend/src/qq/cgi.ts#L1559) |
| 55 | [MCGetStorage](../web/backend/src/qq/actionRegistry.ts#L2965) | 按名直接调用 | [cgi.ts:1558](../web/backend/src/qq/cgi.ts#L1558) |
| 56 | [SaleAnimal](../web/backend/src/qq/actionRegistry.ts#L2972) | 同名字符串 | [cgi.ts:357](../web/backend/src/qq/cgi.ts#L357)、[cgi.ts:772](../web/backend/src/qq/cgi.ts#L772)、[cgi.ts:1612](../web/backend/src/qq/cgi.ts#L1612) 等 5 处 |
| 57 | [SaleAllAnimal](../web/backend/src/qq/actionRegistry.ts#L2982) | 同名字符串 | [cgi.ts:358](../web/backend/src/qq/cgi.ts#L358)、[cgi.ts:772](../web/backend/src/qq/cgi.ts#L772)、[cgi.ts:1612](../web/backend/src/qq/cgi.ts#L1612) 等 4 处 |
| 58 | [MCCheckGifts](../web/backend/src/qq/actionRegistry.ts#L2992) | 端点未确认 | — |
| 59 | [MCRecvNewGifts](../web/backend/src/qq/actionRegistry.ts#L2999) | 原版停用 | — |
| 60 | [MCFullBag](../web/backend/src/qq/actionRegistry.ts#L3015) | 按名直接调用 | [desktopLuckyBags.ts:36](../web/backend/src/workers/modules/desktopLuckyBags.ts#L36) |
| 61 | [MCSendGifts](../web/backend/src/qq/actionRegistry.ts#L3024) | 原版停用 | [ranchDaily.ts:79](../web/backend/src/workers/modules/ranchDaily.ts#L79) |
| 62 | [MCAcceptTask](../web/backend/src/qq/actionRegistry.ts#L3040) | 按名直接调用 | [ranchTasks.ts:40](../web/backend/src/workers/modules/ranchTasks.ts#L40) |
| 63 | [MCUpdateTask](../web/backend/src/qq/actionRegistry.ts#L3047) | 按名直接调用 | [ranchTasks.ts:41](../web/backend/src/workers/modules/ranchTasks.ts#L41) |
| 64 | [AddFood](../web/backend/src/qq/actionRegistry.ts#L3054) | 按名直接调用 | [cgi.ts:1594](../web/backend/src/qq/cgi.ts#L1594) |
| 65 | [MCVIP](../web/backend/src/qq/actionRegistry.ts#L3065) | 按名直接调用 | [scheduler.ts:3751](../web/backend/src/workers/scheduler.ts#L3751) |
| 66 | [LockAnimal](../web/backend/src/qq/actionRegistry.ts#L3072) | 按名直接调用 | [cgi.ts:1619](../web/backend/src/qq/cgi.ts#L1619) |
| 67 | [MCGetBooksGift](../web/backend/src/qq/actionRegistry.ts#L3084) | 按名直接调用 | [cgi.ts:1586](../web/backend/src/qq/cgi.ts#L1586) |
| 68 | [MCCheckBooksList](../web/backend/src/qq/actionRegistry.ts#L3096) | 按名直接调用 | [ranchAtlas.ts:313](../web/backend/src/workers/modules/ranchAtlas.ts#L313) |
| 69 | [RaiseCub](../web/backend/src/qq/actionRegistry.ts#L3103) | 按名直接调用 | [cgi.ts:1606](../web/backend/src/qq/cgi.ts#L1606) |
| 70 | [SaleCub](../web/backend/src/qq/actionRegistry.ts#L3113) | 按名直接调用 | [ranchCubBag.ts:118](../web/backend/src/workers/modules/ranchCubBag.ts#L118) |
| 71 | [SaleAllCub](../web/backend/src/qq/actionRegistry.ts#L3125) | 按名直接调用 | [scheduler.ts:8753](../web/backend/src/workers/scheduler.ts#L8753)、[scheduler.ts:8754](../web/backend/src/workers/scheduler.ts#L8754) |
| 72 | [CheckWoPe](../web/backend/src/qq/actionRegistry.ts#L3135) | 按名直接调用 | [ranchEngine.ts:716](../web/backend/src/workers/ranchEngine.ts#L716) |
| 73 | [OpenWoPe](../web/backend/src/qq/actionRegistry.ts#L3146) | 按名直接调用 | [cgi.ts:1621](../web/backend/src/qq/cgi.ts#L1621) |
| 74 | [BuyFood](../web/backend/src/qq/actionRegistry.ts#L3155) | 按名直接调用 | [cgi.ts:1600](../web/backend/src/qq/cgi.ts#L1600) |
| 75 | [AddFriendFood](../web/backend/src/qq/actionRegistry.ts#L3166) | 按名直接调用 | [cgi.ts:1597](../web/backend/src/qq/cgi.ts#L1597) |
| 76 | [MCItems](../web/backend/src/qq/actionRegistry.ts#L3179) | 按名直接调用 | [scheduler.ts:8449](../web/backend/src/workers/scheduler.ts#L8449) |
| 77 | [MyMCItems](../web/backend/src/qq/actionRegistry.ts#L3186) | 按名直接调用 | [scheduler.ts:8456](../web/backend/src/workers/scheduler.ts#L8456) |
| 78 | [MCBuyItem](../web/backend/src/qq/actionRegistry.ts#L3193) | 按名直接调用 | [ranchShop.ts:288](../web/backend/src/workers/modules/ranchShop.ts#L288) |
| 79 | [MCBooksShare](../web/backend/src/qq/actionRegistry.ts#L3206) | 按名直接调用 | [ranchAtlas.ts:62](../web/backend/src/workers/modules/ranchAtlas.ts#L62) |
| 80 | [MCBeforeSign](../web/backend/src/qq/actionRegistry.ts#L3216) | 按名直接调用 | [desktopSignin.ts:154](../web/backend/src/workers/modules/desktopSignin.ts#L154) |
| 81 | [MCSign](../web/backend/src/qq/actionRegistry.ts#L3226) | 按名直接调用 | [desktopSignin.ts:173](../web/backend/src/workers/modules/desktopSignin.ts#L173)、[desktopSignin.ts:186](../web/backend/src/workers/modules/desktopSignin.ts#L186) |
| 82 | [MCHBookHome](../web/backend/src/qq/actionRegistry.ts#L3242) | 按名直接调用 | [ranchGoldBook.ts:48](../web/backend/src/workers/modules/ranchGoldBook.ts#L48) |
| 83 | [MCHBookExchange](../web/backend/src/qq/actionRegistry.ts#L3252) | 按名直接调用 | [ranchGoldBook.ts:101](../web/backend/src/workers/modules/ranchGoldBook.ts#L101) |
| 84 | [MCHBookOpenPai](../web/backend/src/qq/actionRegistry.ts#L3266) | 按名直接调用 | [ranchGoldBook.ts:117](../web/backend/src/workers/modules/ranchGoldBook.ts#L117) |
| 85 | [MCHBookOpenBox](../web/backend/src/qq/actionRegistry.ts#L3276) | 按名直接调用 | [ranchGoldBook.ts:138](../web/backend/src/workers/modules/ranchGoldBook.ts#L138) |
| 86 | [MCHBookBuy](../web/backend/src/qq/actionRegistry.ts#L3290) | 按名直接调用 | [ranchGoldBook.ts:91](../web/backend/src/workers/modules/ranchGoldBook.ts#L91) |
| 87 | [MCHBookDian](../web/backend/src/qq/actionRegistry.ts#L3300) | 按名直接调用 | [ranchGoldBook.ts:106](../web/backend/src/workers/modules/ranchGoldBook.ts#L106)、[ranchGoldBook.ts:145](../web/backend/src/workers/modules/ranchGoldBook.ts#L145) |
| 88 | [MCListen](../web/backend/src/qq/actionRegistry.ts#L3312) | 端点未确认 | — |
| 89 | [MCBlogToday](../web/backend/src/qq/actionRegistry.ts#L3319) | 端点未确认 | — |
| 90 | [MCGetGift](../web/backend/src/qq/actionRegistry.ts#L3330) | 端点未确认 | — |
| 91 | [MCReSearch](../web/backend/src/qq/actionRegistry.ts#L3339) | 按名直接调用 | [ranchEngine.ts:665](../web/backend/src/workers/ranchEngine.ts#L665)、[ranchEngine.ts:682](../web/backend/src/workers/ranchEngine.ts#L682) |
| 92 | [MCAnimalDonate](../web/backend/src/qq/actionRegistry.ts#L3351) | 按名直接调用 | [cgi.ts:1577](../web/backend/src/qq/cgi.ts#L1577) |
| 93 | [MCTool](../web/backend/src/qq/actionRegistry.ts#L3360) | 按名直接调用 | [ranchCanClock.ts:96](../web/backend/src/workers/modules/ranchCanClock.ts#L96)、[scheduler.ts:3703](../web/backend/src/workers/scheduler.ts#L3703)、[scheduler.ts:8648](../web/backend/src/workers/scheduler.ts#L8648) |
| 94 | [MCUseTool](../web/backend/src/qq/actionRegistry.ts#L3367) | 按名直接调用 | [ranchCanClock.ts:124](../web/backend/src/workers/modules/ranchCanClock.ts#L124) |
