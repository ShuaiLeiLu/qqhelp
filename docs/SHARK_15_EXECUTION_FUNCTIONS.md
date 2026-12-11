# 十五个 Shark 插件的原包执行功能

依 REA 清单读取 313 份 JSC，按 QuickJS-ng 序列化结构定位 2493 个函数记录，其中 2180 个带原包函数文本。每个解包文件均解析至末尾。两个包使用相同代码时分别计数。

操作明细逐模块列出带 url 的对象及 bizUtils.actpost 的位置参数、请求数据和外层分支与循环条件，相同明细在同一模块内合并。提前返回、辅助函数和上层调用者也可能限制发包；空判断不能视为无条件执行。偏移以解码后的 JSC 字节为单位。有函数文本时指向文本，否则指向字节码。操作栏摘录中文 name 属性、actpost 操作参数和 action 等选择分支。空栏表示未从该记录的函数文本提取到对应字段。入口调用、默认值、宿主行为与本地实现的差异见[逐插件对照](SHARK_15_FUNCTION_AUDIT.md)。

下表按包统计静态证据。判断一次操作是否与原包一致，还需查看对应验收记录中的触发条件、输入、回包和结果。

|包|JSC|带文本的函数|仅字节码的模块入口|仅字节码的其他函数|证据|
|---|---:|---:|---:|---:|---|
|01　农•功能[番茄]@0.0.1|21|268|21|0|[函数与偏移](#plugin-01) · [逐项验收](shark-plugins/01.md)|
|02　农•时光[番茄]@0.0.1|7|371|7|0|[函数与偏移](#plugin-02) · [逐项验收](shark-plugins/02.md)|
|03　农•活动[番茄]@0.0.1|116|246|116|0|[函数与偏移](#plugin-03) · [逐项验收](shark-plugins/03.md)|
|04　农场仓库作物果实锁定、解锁[朝暮夕阳]@5.0|1|1|1|0|[函数与偏移](#plugin-04) · [逐项验收](shark-plugins/04.md)|
|05　农场助手[毛巴马]@0.7.5|23|296|23|0|[函数与偏移](#plugin-05) · [逐项验收](shark-plugins/05.md)|
|06　农场土地种植[戒]@1.6.3|5|117|5|0|[函数与偏移](#plugin-06) · [逐项验收](shark-plugins/06.md)|
|07　守卫装备管理[佚名]@1.0.0|1|48|1|0|[函数与偏移](#plugin-07) · [逐项验收](shark-plugins/07.md)|
|08　宝石合成[佚名]@1.1.0|1|51|1|0|[函数与偏移](#plugin-08) · [逐项验收](shark-plugins/08.md)|
|09　家族科技升级[佚名]@1.0.0|2|27|2|0|[函数与偏移](#plugin-09) · [逐项验收](shark-plugins/09.md)|
|10　梦幻竞技场[戒]@1.3.2|6|73|6|0|[函数与偏移](#plugin-10) · [逐项验收](shark-plugins/10.md)|
|11　活动[戒]@2.7.1|112|193|112|0|[函数与偏移](#plugin-11) · [逐项验收](shark-plugins/11.md)|
|12　潜艇自动化[柠檬]@1.0.8|3|112|3|0|[函数与偏移](#plugin-12) · [逐项验收](shark-plugins/12.md)|
|13　灵宝自动处理[王叔]@1.6.1|3|86|3|0|[函数与偏移](#plugin-13) · [逐项验收](shark-plugins/13.md)|
|14　牧•功能[番茄]@0.0.1|10|196|10|0|[函数与偏移](#plugin-14) · [逐项验收](shark-plugins/14.md)|
|15　牧场家族任务与商店[朝暮夕阳]@6.5|2|95|2|0|[函数与偏移](#plugin-15) · [逐项验收](shark-plugins/15.md)|

<a id="plugin-01"></a>

## 1　农•功能[番茄]@0.0.1

### [main.jsc](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/main.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 1431 | — | — | — |
| 回调 #0 @ 1585 | — | — | — |
| 回调 #0 @ 1727 | — | — | — |
| 回调 #0 @ 1872 | — | — | — |
| 回调 #0 @ 2020 | — | — | — |
| 回调 #0 @ 2162 | — | — | — |
| 回调 #0 @ 2304 | — | — | — |
| 回调 #0 @ 2449 | — | — | — |
| 回调 #0 @ 2594 | — | — | — |
| 回调 #0 @ 2742 | — | — | — |
| 回调 #0 @ 2884 | — | — | — |
| 回调 #0 @ 3026 | — | — | — |
| 回调 #0 @ 3168 | — | — | — |
| 回调 #0 @ 3264 | — | — | — |
| 回调 #0 @ 3302 | — | — | — |
| pluginMain @ 3822 | — | — | — |
| 模块入口 @ 6302（字节码） | — | — | — |

从 Shark 宿主导入 delay、logger。

### [src/cropRepo.jsc](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/cropRepo.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 456 | — | — | — |
| 回调 #0 @ 736 | — | — | — |
| cropList @ 894 | — | — | — |
| 模块入口 @ 1347（字节码） | — | — | — |

### [src/farm/bee.jsc](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/farm/bee.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| runBeeAuto @ 2434 | — | — | — |
| 回调 #0 @ 3346 | — | — | — |
| 回调 #0 @ 3491 | — | — | — |
| passBee @ 7387 | `${P}-信息查询`、`${P}-收获`、`${P}-派出蜜蜂x${hive.level}`、`${P}-售出蜂蜜x${hive.honey}`、`${P}-升级${i}=&gt;${i + 1}` | — | {!nc}cgi_farm_hive_index、{!nc}cgi_farm_hive_harvest、{!nc}cgi_farm_hive_work、{!nc}cgi_farm_hive_sale、{!nc}cgi_farm_hive_upgrade |
| toFeed @ 15604 | `${P}-加速(${feedtip})` | — | {!nc}cgi_farm_hive_restend |
| upBeeBox @ 16479 | `${P}-${acttip}蜂箱${box.id}${uptip}` | — | {!nc}cgi_farm_hive_upgrade |
| needFeedHuaFen @ 17383 | — | — | — |
| jinHuaNeedFWJ @ 17540 | — | — | — |
| jinHuaStepMax @ 17684 | — | — | — |
| beeName @ 17836 | — | — | — |
| 模块入口 @ 17960（字节码） | — | — | — |

从 Shark 宿主导入 player。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| passBee @ 7387 | `${P}-信息查询` | {!nc}cgi_farm_hive_index | { ownerId: player.uid } | — | — |
| passBee @ 7387 | `${P}-收获` | {!nc}cgi_farm_hive_harvest | { ownerId: player.uid } | — | rule.hive_auto && beeStatus === '收' |
| passBee @ 7387 | `${P}-派出蜜蜂x${hive.level}` | {!nc}cgi_farm_hive_work | { ownerId: player.uid } | — | rule.hive_auto && beeStatus === '派' |
| passBee @ 7387 | `${P}-售出蜂蜜x${hive.honey}` | {!nc}cgi_farm_hive_sale | { num: hive.honey } | — | rule.hive_honey_sell === 1 && hive.honey &gt; 0 |
| passBee @ 7387 | `${P}-升级${i}=&gt;${i + 1}` | {!nc}cgi_farm_hive_upgrade | {} | — | maxlevel &gt; 0 && hive.level &lt; maxlevel && beeStatus === '忙' && i &lt; maxlevel |
| toFeed @ 15604 | `${P}-加速(${feedtip})` | {!nc}cgi_farm_hive_restend | feeddata | — | — |
| upBeeBox @ 16479 | `${P}-${acttip}蜂箱${box.id}${uptip}` | {!nc}cgi_farm_hive_upgrade | { act: 'bee', id: box.id } | — | — |

### [src/farm/common.jsc](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/farm/common.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| timestamp @ 1026 | — | — | — |
| fmtsec @ 1374 | — | — | — |
| getNextDayMS @ 1833 | — | — | — |
| isFarmVip @ 2027 | — | — | — |
| loadOtherConfig @ 2318 | — | — | — |
| loadOtherConfigArray @ 3103 | — | — | — |
| cropNameMap @ 3459 | — | — | — |
| newModuleState @ 3725 | — | — | — |
| slog @ 4240 | — | — | — |
| getRatings @ 4869 | — | — | — |
| 模块入口 @ 5326（字节码） | — | — | — |

从 Shark 宿主导入 player、logger、utils、time。

### [src/farm/exchange.jsc](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/farm/exchange.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| runExchangeAuto @ 2387 | — | — | — |
| 回调 #0 @ 3277 | — | — | — |
| 回调 #0 @ 3445 | — | — | — |
| passExchange @ 6525 | `${P}-金币换点券`、`${P}-VIP兑换化肥x${addNum}`、`${P}-购买${t.name}`、`${P}-查看福袋`、`${P}-使用${bag.name}`、`${P}-查看土地评级`、`${P}-领取评级奖励`、`${P}-捕鱼商店查询`、`${P}-捕鱼商店兑换[${name}]` | — | {!nc}cgi_farm_money_coupon_change、{!ncf}cgi_farm_tool_vip、{!ncf}cgi_farm_buy_tools、{!nc}cgi_farm_get_virtualtools、{!nc}cgi_farm_virtualtool_usage、{!nc}cgi_farm_judge_score_index、{!nc}cgi_farm_judge_score_draw、{!nc}cgi_farm_buling?act=shopIndex、{!nc}cgi_farm_buling?act=shopEx |
| 回调 #0 @ 12911 | — | — | — |
| backpackFertilizerCount @ 13049 | — | — | — |
| todayStr @ 13399 | — | — | — |
| 模块入口 @ 13530（字节码） | — | — | — |

从 Shark 宿主导入 player、cache、time、delay。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| passExchange @ 6525 | `${P}-金币换点券` | {!nc}cgi_farm_money_coupon_change | { chgid: rule.exchangeCoupon } | — | rule.exchangeCoupon && cache.get('exchange_coupon_done') !== todayStr() |
| passExchange @ 6525 | `${P}-VIP兑换化肥x${addNum}` | {!ncf}cgi_farm_tool_vip | { itemId: '1', moneytype: '1', itemNum: addNum, } | — | rule.exchangeFertilizer && player.farm_vip_expired &gt; timestamp() && num &gt; 0 |
| passExchange @ 6525 | `${P}-购买${t.name}` | {!ncf}cgi_farm_buy_tools | { number: 1, type: t.type, tId: t.tId, } | — | — |
| passExchange @ 6525 | `${P}-查看福袋` | {!nc}cgi_farm_get_virtualtools | {} | — | rule.copperLuckyBags \|\| rule.silverLuckyBag \|\| rule.goldenLuckyBag |
| passExchange @ 6525 | `${P}-使用${bag.name}` | {!nc}cgi_farm_virtualtool_usage | { id: bag.id, num: 1 } | — | rule.copperLuckyBags \|\| rule.silverLuckyBag \|\| rule.goldenLuckyBag && vt && vt.ecode == 0 && Array.isArray(vt.virtualtool) && remaining &gt; 0 |
| passExchange @ 6525 | `${P}-查看土地评级` | {!nc}cgi_farm_judge_score_index | {} | — | rule.landRating |
| passExchange @ 6525 | `${P}-领取评级奖励` | {!nc}cgi_farm_judge_score_draw | {} | — | rule.landRating && land && land.ecode == 0 && !time.isToday(land.draw) |
| passExchange @ 6525 | `${P}-捕鱼商店查询` | {!nc}cgi_farm_buling?act=shopIndex | {} | — | Array.isArray(rule.buyu_buy) && rule.buyu_buy.length &gt; 0 |
| passExchange @ 6525 | `${P}-捕鱼商店兑换[${name}]` | {!nc}cgi_farm_buling?act=shopEx | { id: i + 1 } | — | Array.isArray(rule.buyu_buy) && rule.buyu_buy.length &gt; 0 && shop && Array.isArray(shop.list) && shop.list.length &gt; 0 && i &lt; shop.list.length |

### [src/farm/fish.jsc](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/farm/fish.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| runFishAuto @ 3968 | — | — | — |
| expToGrade @ 4631 | — | — | — |
| 回调 #0 @ 5500 | — | — | — |
| 回调 #0 @ 5609 | — | — | — |
| 回调 #0 @ 5769 | — | — | — |
| 回调 #0 @ 6012 | — | — | — |
| 回调 #0 @ 6482 | — | — | — |
| 回调 #0 @ 6562 | — | — | — |
| 回调 #0 @ 6635 | — | — | — |
| passFish @ 16154 | `${P}-农场信息`、`${P}-鱼塘信息`、`${P}-碎片商店`、`${P}-背包`、`${P}-珍珠蚌`、`${P}-道具`、`${P}-订单小屋信息`、`${P}-鱼库存`、`${P}-仓库成鱼`、`${P}-出售${(fishdata[item.fid] \|\| {}).crop_name \|\| item.fid}`、`${P}-收获${desc}`、`${P}-放养${(fishdata[fit.fId] \|\| {}).crop_name \|\| fit.fId}`、`${P}-购买鱼苗x${fn}`、`${P}-使用${food.tName \|\| '鱼食'}`、`${P}-配对信息`、`${P}-公鱼入槽`、`${P}-公鱼配对`、`${P}-母鱼入槽${slot}`、`${P}-母鱼配对槽${slot}`、`${P}-碎片兑换`、`${P}-刷新碎片商店`、`${P}-免费抽奖`、`${P}-收获珍珠`、`${P}-升级珍珠蚌`、`${P}-购买普通蚌食`、`${P}-喂食珍珠蚌`、`${P}-治疗珍珠蚌`、`${P}-合成鱼苗碎片` | — | {!nc}cgi_farm_index、{!nc}cgi_fish_index、{!nc}cgi_fish_piece、{!ncf}cgi_farm_getuserseed、{!nc}cgi_pearl_mussles、{!nc}cgi_farm_get_virtualtools、{!nc}act_ios_dingdan、{!ncf}cgi_fish_user_rep、{!ncf}cgi_fish_sale、{!nc}cgi_fish_harvest、{!nc}cgi_fish_plant、posturl、{!nc}cgi_fish_fertilize、{!nc}cgi_fish_pair、{!nc}cgi_fish_pearl_gift |
| 回调 #0 @ 35515 | — | — | — |
| pkgToStr @ 35607 | — | — | — |
| 模块入口 @ 35765（字节码） | — | — | — |

从 Shark 宿主导入 player、cache、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| passFish @ 16154 | `${P}-农场信息` | {!nc}cgi_farm_index | { mod: 'user', act: 'run', v_client: 1 } | — | — |
| passFish @ 16154 | `${P}-鱼塘信息` | {!nc}cgi_fish_index | { ownerId: player.uid } | — | — |
| passFish @ 16154 | `${P}-碎片商店` | {!nc}cgi_fish_piece | { act: 'index' } | — | — |
| passFish @ 16154 | `${P}-背包` | {!ncf}cgi_farm_getuserseed | { act: 'getUserSeed', mod: 'repertory' } | — | — |
| passFish @ 16154 | `${P}-珍珠蚌` | {!nc}cgi_pearl_mussles | { act: 'index', ownerId: player.uid } | — | — |
| passFish @ 16154 | `${P}-道具` | {!nc}cgi_farm_get_virtualtools | {} | — | — |
| passFish @ 16154 | `${P}-订单小屋信息` | {!nc}act_ios_dingdan | { act: 'index', platform: 14 } | — | plantfish === 99999 |
| passFish @ 16154 | `${P}-鱼库存` | {!ncf}cgi_fish_user_rep | {} | — | plantfish === 99999 && !(orderFish.length &gt; 0) |
| passFish @ 16154 | `${P}-仓库成鱼` | {!ncf}cgi_fish_user_rep | buyway === 1 ? { buyway: 1 } : {} | — | rule.fish_sell |
| passFish @ 16154 | `${P}-出售${(fishdata[item.fid] \|\| {}).crop_name \|\| item.fid}` | {!ncf}cgi_fish_sale | actdata | — | rule.fish_sell |
| passFish @ 16154 | `${P}-收获${desc}` | {!nc}cgi_fish_harvest | { index: fit.i } | — | fit.g == 4 && (fit.o &gt; 0 \|\| fit.l &gt; 0) && canharvest |
| passFish @ 16154 | `${P}-放养${(fishdata[fit.fId] \|\| {}).crop_name \|\| fit.fId}` | {!nc}cgi_fish_plant | { fid: fit.fId } | — | poolcount &gt; 0 && (rule.bagfish_first \|\| []).includes(1) && j &lt; fit.amount |
| passFish @ 16154 | `${P}-购买鱼苗x${fn}` | posturl | actdata | — | poolcount &gt; 0 && plantfish &gt; 0 && fishnum &gt; 0 && fn &gt; 0 |
| passFish @ 16154 | `${P}-鱼塘信息` | {!nc}cgi_fish_index | { ownerId: player.uid } | — | rule.fishFood && food && food.amount &gt; 0 |
| passFish @ 16154 | `${P}-使用${food.tName \|\| '鱼食'}` | {!nc}cgi_fish_fertilize | { index: i, tid: rule.fishFood } | — | rule.fishFood && food && food.amount &gt; 0 && 'lv' in poolNow && Array.isArray(poolNow.fish) && i &lt; poolNow.fish.length |
| passFish @ 16154 | `${P}-配对信息` | {!nc}cgi_fish_pair | { act: 'index' } | — | (rule.xyfish_pair \|\| []).length &gt; 0 |
| passFish @ 16154 | `${P}-公鱼入槽` | {!nc}cgi_fish_pair | { act: 'putin', index: fit.i, type: 1 } | — | (rule.xyfish_pair \|\| []).length &gt; 0 && pairinfo && pairinfo.ecode == 0 && maleSt == 0 && maleFid == 0 && pairfish.male.length &gt; 0 |
| passFish @ 16154 | `${P}-公鱼配对` | {!nc}cgi_fish_pair | { act: 'get', id: pairinfo.pair_list[0].id } | — | (rule.xyfish_pair \|\| []).length &gt; 0 && pairinfo && pairinfo.ecode == 0 && maleFid &gt; 0 && Array.isArray(pairinfo.pair_list) && pairinfo.pair_list.length &gt; 0 |
| passFish @ 16154 | `${P}-母鱼入槽${slot}` | {!nc}cgi_fish_pair | { act: 'putin', index: fit.i, box: slot, type: 2 } | — | (rule.xyfish_pair \|\| []).length &gt; 0 && pairinfo && pairinfo.ecode == 0 && fSt == 0 && box.id == 0 && pairfish.female.length &gt; 0 |
| passFish @ 16154 | `${P}-母鱼配对槽${slot}` | {!nc}cgi_fish_pair | { act: 'get', box: slot, type: 2 } | — | (rule.xyfish_pair \|\| []).length &gt; 0 && pairinfo && pairinfo.ecode == 0 && box.id &gt; 0 && box.stamp == 0 |
| passFish @ 16154 | `${P}-碎片兑换` | {!nc}cgi_fish_piece | { act: 'exchange', id: item.index } | — | (rule.shop_exchange \|\| []).length &gt; 0 |
| passFish @ 16154 | `${P}-刷新碎片商店` | {!nc}cgi_fish_piece | { act: 'ref' } | — | (rule.shop_exchange \|\| []).length &gt; 0 && noexc == 0 && shopinfo.n == 0 |
| passFish @ 16154 | `${P}-免费抽奖` | {!nc}cgi_fish_pearl_gift | { type: 1, free: 1 } | — | i &lt; 5 && freeTimes &lt; 5 |
| passFish @ 16154 | `${P}-收获珍珠` | {!nc}cgi_pearl_mussles | { act: 'harvest' } | — | musselinfo.pearl &gt; 0 |
| passFish @ 16154 | `${P}-升级珍珠蚌` | {!nc}cgi_pearl_mussles | { act: 'levelup' } | — | musselinfo.canProduct != 1 && musselinfo.level &lt; 10 && (mit.needExp \|\| 0) &gt; 0 && musselinfo.exp &gt;= mit.needExp && poolinfo.pearl &gt;= (mit.upCostZZ \|\| 0) |
| passFish @ 16154 | `${P}-购买普通蚌食` | {!nc}cgi_pearl_mussles | { act: 'buy', id: 285, num: 1 } | — | (rule.mussel_hungry \|\| []).includes(1) && musselStatus == '饥饿中' && tid == 0 && (rule.mussel_hungry \|\| []).includes(285) && ncinfo.coupon &gt;= (MUSSEL_FOOD[285] \|\| 300) |
| passFish @ 16154 | `${P}-喂食珍珠蚌` | {!nc}cgi_pearl_mussles | { act: 'feed', id: tid } | — | (rule.mussel_hungry \|\| []).includes(1) && musselStatus == '饥饿中' && tid != 0 |
| passFish @ 16154 | `${P}-治疗珍珠蚌` | {!nc}cgi_pearl_mussles | { act: 'sick', id } | — | (rule.mussel_hungry \|\| []).includes(1) && musselStatus == '生病中' \|\| musselStatus == '重病中' && (myvtool[id] \|\| 0) &gt; 0 |
| passFish @ 16154 | `${P}-合成鱼苗碎片` | {!nc}cgi_fish_piece | { act: 'compose', id: item.fid } | — | rule.piece_compose && Array.isArray(poolinfo.piece) && item.num &gt;= pn |

### [src/farm/qt.jsc](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/farm/qt.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 3877 | — | — | — |
| runQtAuto @ 4280 | — | — | — |
| nextBoundary @ 4986 | — | — | — |
| 回调 #0 @ 5648 | — | — | — |
| 回调 #0 @ 5736 | — | — | — |
| 回调 #0 @ 5822 | — | — | — |
| 回调 #0 @ 5887 | — | — | — |
| 回调 #0 @ 5958 | — | — | — |
| 回调 #0 @ 6035 | — | — | — |
| 回调 #0 @ 6114 | — | — | — |
| 回调 #0 @ 6203 | — | — | — |
| 回调 #0 @ 6290 | — | — | — |
| 回调 #0 @ 6335 | — | — | — |
| 回调 #0 @ 6388 | — | — | — |
| 回调 #0 @ 6493 | — | — | — |
| 回调 #0 @ 6612 | — | — | — |
| 回调 #0 @ 6672 | — | — | — |
| 回调 #0 @ 6741 | — | — | — |
| 回调 #0 @ 6870 | — | — | — |
| 回调 #0 @ 7039 | — | — | — |
| 回调 #0 @ 7089 | — | — | — |
| 回调 #0 @ 7154 | — | — | — |
| 回调 #0 @ 7383 | — | — | — |
| 回调 #0 @ 7637 | — | — | — |
| 回调 #0 @ 7698 | — | — | — |
| 回调 #0 @ 7790 | — | — | — |
| 回调 #0 @ 7900 | — | — | — |
| 回调 #0 @ 7976 | — | — | — |
| passQt @ 14276 | `${P}-全量信息`、`${P}-${canSubmit ? '提交' : '刷新'}${id}号订单(${itemsText})`、`${P}-商店信息`、`${P}-购买${good.name}`、upCfg.index + '号潜艇'、`${P}-${ship.name}使用${part.name}x${num}升级`、`${P}-${ship.name}加点${QT_TYPES[upCfg.type].name}`、`${P}-刷新油桶`、`${P}-开${startIndex}号油桶`、sub.index + '号潜艇'、`${P}-${ship.name}返航`、`${P}-${ship.name}领奖`、`${P}-外派${sub.name}→${area.name}` | — | {!nc}query、{!nc}exchange |
| 模块入口 @ 26888（字节码） | — | — | — |

从 Shark 宿主导入 player。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| passQt @ 14276 | `${P}-全量信息` | {!nc}query | { act: 2110001 } | — | — |
| passQt @ 14276 | `${P}-${canSubmit ? '提交' : '刷新'}${id}号订单(${itemsText})` | {!nc}exchange | { act: 2110008, cmd, id } | — | rule.orderEnable && Array.isArray(res.order) && id &lt;= res.order.length |
| passQt @ 14276 | `${P}-商店信息` | {!nc}query | { act: 2110010 } | — | rule.shopEnable && Array.isArray(rule.shopItemIds) && rule.shopItemIds.length &gt; 0 && !(st._shopNext && timestamp() &lt; st._shopNext) |
| passQt @ 14276 | `${P}-购买${good.name}` | {!nc}exchange | { act: 2110012, id: good.id } | — | rule.shopEnable && Array.isArray(rule.shopItemIds) && rule.shopItemIds.length &gt; 0 && !(st._shopNext && timestamp() &lt; st._shopNext) && shopRes && !shopRes.ecode |
| passQt @ 14276 | `${P}-${ship.name}使用${part.name}x${num}升级` | {!nc}exchange | { act: 2110003, id: part.idx, num, index: upCfg.index } | — | rule.upgradeEnable && upCfg.index &gt; 0 && submarines.length &gt;= upCfg.index && guard &lt; 60 && level &lt; target |
| passQt @ 14276 | `${P}-${ship.name}加点${QT_TYPES[upCfg.type].name}` | {!nc}exchange | { act: 2110014, index: upCfg.index, type: upCfg.type } | — | rule.upgradeEnable && upCfg.index &gt; 0 && submarines.length &gt;= upCfg.index && upCfg.type && QT_TYPES[upCfg.type] && guard &lt; 30 && extra &gt; 0 |
| passQt @ 14276 | `${P}-刷新油桶` | {!nc}exchange | { act: 2110007, cmd: 'ref' } | — | rule.freeWrench \|\| rule.wrench && wrench &gt; 0 && guard &lt; 60 && wrench &gt; 0 && drums.some((v) =&gt; v) |
| passQt @ 14276 | `${P}-开${startIndex}号油桶` | {!nc}exchange | { act: 2110007, cmd: 'draw', id: startIndex } | — | rule.freeWrench \|\| rule.wrench && wrench &gt; 0 && guard &lt; 60 && wrench &gt; 0 |
| passQt @ 14276 | `${P}-${ship.name}返航` | {!nc}exchange | { act: 2110009, cmd: 'end', index: sub.index } | — | rule.sendEnable && i &lt; submarines.length && sub.status === 1 |
| passQt @ 14276 | `${P}-${ship.name}领奖` | {!nc}exchange | { act: 2110009, cmd: 'draw', index: sub.index } | — | rule.sendEnable && i &lt; submarines.length && !(sub.status === 1) && sub.status === 2 |
| passQt @ 14276 | `${P}-外派${sub.name}→${area.name}` | {!nc}exchange | { act: 2110009, cmd: 'go', index: sub.index, areaid: area.id } | — | rule.sendEnable && saveMax + oil &gt;= minOil && Array.isArray(rule.submarines) && rule.submarines.length &gt; 0 |

### [src/farm/seedFuse.jsc](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/farm/seedFuse.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| runSeedFuseAuto @ 1827 | — | — | — |
| 回调 #0 @ 2947 | — | — | — |
| passSeedFuse @ 5742 | `${P}-工作台查询`、`${P}-种子列表`、`${P}-图鉴收获查询`、`${P}-收取槽位${item.box}`、`${P}-提炼[${names[sit.cId] \|\| sit.cId}]x1`、`${P}-出售精华x${saleNum}` | — | {!nc}cgi_farm_essence、{!ncf}cgi_farm_seed_list、{!ncf}cgi_farm_getallinfo |
| fmtSecCn @ 11400 | — | — | — |
| 模块入口 @ 11744（字节码） | — | — | — |

从 Shark 宿主导入 player。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| passSeedFuse @ 5742 | `${P}-工作台查询` | {!nc}cgi_farm_essence | { act: 'index' } | — | — |
| passSeedFuse @ 5742 | `${P}-种子列表` | {!ncf}cgi_farm_seed_list | {} | — | — |
| passSeedFuse @ 5742 | `${P}-图鉴收获查询` | {!ncf}cgi_farm_getallinfo | { act: 'getAllInfo', mod: 'chat', flag: 8, uId: player.uid, ownerId: player.uid, } | — | — |
| passSeedFuse @ 5742 | `${P}-收取槽位${item.box}` | {!nc}cgi_farm_essence | { act: 'harvest', box: item.box } | — | item.status == 2 |
| passSeedFuse @ 5742 | `${P}-提炼[${names[sit.cId] \|\| sit.cId}]x1` | {!nc}cgi_farm_essence | { act: 'plant', cid: sit.cId, box: item.box } | — | item.status == 0 && cand.length &gt; 0 && Number(sit.amount) &gt; 0 |
| passSeedFuse @ 5742 | `${P}-出售精华x${saleNum}` | {!nc}cgi_farm_essence | { act: 'sale', num: saleNum } | — | keep_essence &gt;= 0 && saleNum &gt; 0 |

### [src/farm/square.jsc](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/farm/square.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| runSquareAuto @ 2983 | — | — | — |
| 回调 #0 @ 3944 | — | — | — |
| 回调 #0 @ 4007 | — | — | — |
| 回调 #0 @ 4077 | — | — | — |
| 回调 #0 @ 4148 | — | — | — |
| 回调 #0 @ 4284 | — | — | — |
| passSquare @ 8444 | `${P}-信息查询`、`${P}-产品库存`、`${P}-加工[${doIt.name}]`、`${P}-使用免费加速卡x${useCards}`、`${P}-收获${tip}`、`${P}-升级${i}=&gt;${i + 1}`、`${P}-解锁配方[${fit.name}]`、`${P}-领取赠送次数[${rit.uin}]`、`${P}-赠送${uins.length}位好友次数`、`${P}-售出[${fit.name}]x${batch}` | — | {!nc}cgi_farm_work_index、{!nc}cgi_farm_work_productList、{!nc}cgi_farm_work_do、{!nc}cgi_farm_work_freecd、{!nc}cgi_farm_work_harvest、{!nc}cgi_farm_work_upgrade、{!nc}cgi_farm_work_buy、{!nc}cgi_farm_work_recieve、{!nc}cgi_farm_work_present、{!nc}cgi_farm_work_sale |
| 回调 #0 @ 17118 | — | — | — |
| 回调 #0 @ 17175 | — | — | — |
| 回调 #0 @ 17303 | — | — | — |
| 回调 #0 @ 17354 | — | — | — |
| 回调 #0 @ 17405 | — | — | — |
| 回调 #0 @ 17729 | `${P}-运输机订单查询` | — | {!nc}cgi_farm_order_index |
| 回调 #0 @ 18289 | — | — | — |
| 回调 #0 @ 18352 | — | — | — |
| 回调 #0 @ 18431 | — | — | — |
| 回调 #0 @ 18528 | — | — | — |
| 回调 #0 @ 18572 | — | — | — |
| 回调 #0 @ 18635 | — | — | — |
| 回调 #0 @ 18705 | — | — | — |
| 回调 #0 @ 18764 | — | — | — |
| selectProducts @ 19696 | `${P}-运输机订单查询` | — | {!nc}cgi_farm_order_index |
| 回调 #0 @ 22875 | — | — | — |
| 回调 #0 @ 22933 | — | — | — |
| 回调 #0 @ 22993 | — | — | — |
| pickPresentFriends @ 23354 | 加工坊-好友列表 | — | {!nc}cgi_farm_getFriendList |
| ncIndexCoupon @ 24257 | `${P}-农场信息` | — | {!nc}cgi_farm_index |
| 模块入口 @ 24479（字节码） | — | — | — |

从 Shark 宿主导入 player、cache。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| passSquare @ 8444 | `${P}-信息查询` | {!nc}cgi_farm_work_index | { uId: player.uid } | — | — |
| passSquare @ 8444 | `${P}-产品库存` | {!nc}cgi_farm_work_productList | {} | — | — |
| passSquare @ 8444 | `${P}-加工[${doIt.name}]` | {!nc}cgi_farm_work_do | { recipe: doIt.id, num: 1 } | — | cdRemain &lt;= 0 && doProduct.length &gt; 0 && workTimes &gt; 0 && wdata.workRecipe == 0 && wdata.num == 0 && doIt |
| passSquare @ 8444 | `${P}-使用免费加速卡x${useCards}` | {!nc}cgi_farm_work_freecd | { num: useCards } | — | !(cdRemain &lt;= 0) && rule.sm_freecd && jgf.freeCDTimes &gt; 0 && hours &gt;= 1 |
| passSquare @ 8444 | `${P}-收获${tip}` | {!nc}cgi_farm_work_harvest | {} | — | wdata.workRecipe &gt; 0 && wdata.num &gt; 0 |
| passSquare @ 8444 | `${P}-升级${i}=&gt;${i + 1}` | {!nc}cgi_farm_work_upgrade | {} | — | rule.sm_upgrade && squareCfg && i &lt; squareCfg.length |
| passSquare @ 8444 | `${P}-解锁配方[${fit.name}]` | {!nc}cgi_farm_work_buy | { recipeid: fit.id } | — | rule.sm_unlock && fit.unlock_level &lt;= jgf.level && !jgf.recipeList.includes(fit.id) && coupon &gt;= fit.buy_coupon |
| passSquare @ 8444 | `${P}-领取赠送次数[${rit.uin}]` | {!nc}cgi_farm_work_recieve | { cmd: rit.status == 1 ? 1 : 0, index: rit.index, uin: rit.uin, } | — | — |
| passSquare @ 8444 | `${P}-赠送${uins.length}位好友次数` | {!nc}cgi_farm_work_present | { uins: uins.join(',') } | — | rule.sm_present && presentCnt &lt; 10 && uins.length &gt; 0 |
| passSquare @ 8444 | `${P}-售出[${fit.name}]x${batch}` | {!nc}cgi_farm_work_sale | { id: item.id, num: batch } | — | keep &gt;= 0 && saleNum &gt; 0 && remaining &gt; 0 |
| 回调 #0 @ 17729 | `${P}-运输机订单查询` | {!nc}cgi_farm_order_index | { queryData: 1 } | — | — |
| selectProducts @ 19696 | `${P}-运输机订单查询` | {!nc}cgi_farm_order_index | { queryData: 1 } | — | !(smFormula.some((v) =&gt; v == 999993)) && !(smFormula.some((v) =&gt; v == 999990)) && smFormula.some((v) =&gt; v == 999991) |
| pickPresentFriends @ 23354 | 加工坊-好友列表 | {!nc}cgi_farm_getFriendList | { mod: 'friend' } | — | — |
| ncIndexCoupon @ 24257 | `${P}-农场信息` | {!nc}cgi_farm_index | { act: 'run', mod: 'user', v_client: 1 } | — | — |

### [src/farm/transport.jsc](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/farm/transport.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| canFreeRefresh @ 1821 | — | — | — |
| runTransportAuto @ 2254 | — | — | — |
| 回调 #0 @ 3221 | — | — | — |
| 回调 #0 @ 3339 | — | — | — |
| 回调 #0 @ 3381 | — | — | — |
| 回调 #0 @ 3604 | — | — | — |
| 回调 #0 @ 3674 | — | — | — |
| 回调 #0 @ 3799 | — | — | — |
| 回调 #0 @ 3870 | — | — | — |
| passTransport @ 6949 | `${P}-订单查询`、`${P}-加工产品查询`、`${P}-提交订单${tip}`、`${P}-使用免费刷新卡` | — | {!nc}cgi_farm_order_index、{!nc}cgi_farm_work_productList、{!nc}cgi_farm_order_commit、{!nc}cgi_farm_order_freecd |
| doRefresh @ 14171 | `${P}-免费刷新订单${level}` | — | {!nc}cgi_farm_order_refresh |
| extraAdd @ 14607 | — | — | — |
| 模块入口 @ 14689（字节码） | — | — | — |

从 Shark 宿主导入 player、cache。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| passTransport @ 6949 | `${P}-订单查询` | {!nc}cgi_farm_order_index | { queryData: 1 } | — | — |
| passTransport @ 6949 | `${P}-加工产品查询` | {!nc}cgi_farm_work_productList | {} | — | — |
| passTransport @ 6949 | `${P}-提交订单${tip}` | {!nc}cgi_farm_order_commit | { level: item.level } | — | isit && n == item.condition.length |
| passTransport @ 6949 | `${P}-使用免费刷新卡` | {!nc}cgi_farm_order_freecd | { num: 1, level: tItem.level } | — | rule.om_freecd && order.freeCDTimes &gt; 0 && i &lt; useCards |
| doRefresh @ 14171 | `${P}-免费刷新订单${level}` | {!nc}cgi_farm_order_refresh | { level } | — | — |

### [src/farm/wish.jsc](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/farm/wish.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| runWishAuto @ 2386 | — | — | — |
| 回调 #0 @ 3290 | — | — | — |
| 回调 #0 @ 3333 | — | — | — |
| 回调 #0 @ 3392 | — | — | — |
| 回调 #0 @ 3456 | — | — | — |
| 回调 #0 @ 3519 | — | — | — |
| 回调 #0 @ 3597 | — | — | — |
| 回调 #0 @ 3703 | — | — | — |
| 回调 #0 @ 3867 | — | — | — |
| 回调 #0 @ 3994 | — | — | — |
| passWish @ 8500 | `${P}-好友列表`、`${P}-查好友祝福状态`、`${P}-许愿[${names.join(',')}]`、`${P}-收获许愿奖励`、`${P}-魔法棒一键摘星`、`${P}-摘星${i}`、`${P}-许愿星升阶x${need}`、`${P}-许愿池抽奖` | — | {!nc}cgi_farm_getFriendList、{!nc}cgi_farm_getstatus_filter、{!nc}cgi_farm_wish_plant、{!nc}cgi_farm_wish_harvest、{!nc}cgi_farm_wish_star |
| getWishTree @ 17371 | `${P}-${tip}` | — | {!nc}cgi_farm_wish_index |
| toBless @ 18248 | `${P}-祝福[${who}]` | — | {!nc}cgi_farm_wish_help |
| needCheckItemid @ 18703 | — | — | — |
| 模块入口 @ 18770（字节码） | — | — | — |

从 Shark 宿主导入 player、cache、delay。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| passWish @ 8500 | `${P}-好友列表` | {!nc}cgi_farm_getFriendList | { mod: 'friend' } | — | rule.wish_helpfriend && tree.send &lt; 12 |
| passWish @ 8500 | `${P}-查好友祝福状态` | {!nc}cgi_farm_getstatus_filter | { cmd: 3, friend_uids: fUids.join(','), friend_uins: fUins.join(','), } | — | rule.wish_helpfriend && tree.send &lt; 12 && Array.isArray(frs) && frs.length &gt; 0 |
| passWish @ 8500 | `${P}-许愿[${names.join(',')}]` | {!nc}cgi_farm_wish_plant | { id: idlist[0], idlist: idlist.join('_') } | — | myWish.length &gt; 0 && tree.status == 0 && Array.isArray(wishdata[tree.lv]) && wishdata[tree.lv].length &gt;= 10 |
| passWish @ 8500 | `${P}-收获许愿奖励` | {!nc}cgi_farm_wish_harvest | {} | — | tree.status == 4 |
| passWish @ 8500 | `${P}-魔法棒一键摘星` | {!nc}cgi_farm_wish_star | { type: 1 } | — | starlist.length &lt; 10 && rule.wish_magicwand && tree.tool &gt; 0 |
| passWish @ 8500 | `${P}-摘星${i}` | {!nc}cgi_farm_wish_star | { type: 0, id: i } | — | starlist.length &lt; 10 && !pickedAll && ts &lt;= 0 && i &lt;= 10 && !starlist.includes(i) |
| passWish @ 8500 | `${P}-许愿星升阶x${need}` | {!nc}cgi_farm_wish_star | { act: 'upgrade', num: need } | — | vstarMode === 1 && tree.star_lv &lt; 15 && tree.vstar &gt; 0 && need &gt; 0 |
| passWish @ 8500 | `${P}-许愿池抽奖` | {!nc}cgi_farm_wish_star | { act: 'random' } | — | !(vstarMode === 1 && tree.star_lv &lt; 15 && tree.vstar &gt; 0) && vstarMode === 2 && tree.vstar &gt; 0 && limit &gt; 0 |
| getWishTree @ 17371 | `${P}-${tip}` | {!nc}cgi_farm_wish_index | { ownerId: player.uid } | — | — |
| toBless @ 18248 | `${P}-祝福[${who}]` | {!nc}cgi_farm_wish_help | { ownerId: uid } | — | — |

### [src/farm/xiaotan.jsc](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/farm/xiaotan.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| shelfStageCfg @ 3530 | — | — | — |
| shelfLvlInfo @ 4044 | — | — | — |
| 回调 #0 @ 4668 | — | — | — |
| salePrices @ 4843 | — | — | — |
| 回调 #0 @ 5250 | — | — | — |
| runXiaotanAuto @ 5668 | — | — | — |
| getXiaotan @ 6511 | `${P}-查询${who}` | — | {!nc}cgi_farm_xiaotan_index |
| 回调 #0 @ 7592 | — | — | — |
| 回调 #0 @ 7897 | — | — | — |
| 回调 #0 @ 8306 | — | — | — |
| 回调 #0 @ 8348 | — | — | — |
| 回调 #0 @ 8429 | — | — | — |
| 回调 #0 @ 8480 | — | — | — |
| 回调 #0 @ 8536 | — | — | — |
| 回调 #0 @ 8603 | — | — | — |
| 回调 #0 @ 8855 | — | — | — |
| 回调 #0 @ 9272 | — | — | — |
| 回调 #0 @ 9754 | `${P}-购买${nick \|\| uin}的${tip}` | — | {!nc}cgi_farm_xiaotan_buygoods |
| 回调 #0 @ 11082 | — | — | — |
| 回调 #0 @ 11134 | — | — | — |
| passXiaotan @ 18508 | `${P}-升级小摊${i}=&gt;${i + 1}`、`${P}-解锁货架${it.index}`、`${P}-升级货架${i + 1}至${j + 1}级`、`${P}-提升货架${i + 1}品质`、`${P}-打广告货架${i + 1}`、`${P}-收取货架${i + 1}所得`、`${P}-上架[${names[item.cId] \|\| item.cId}x${saleNum}]`、`${P}-提交NPC[${names[nit.id] \|\| nit.id}x${submitNum}]`、`${P}-领取NPC奖励`、`${P}-购买${nick \|\| uin}的${tip}`、`${P}-查询好友开摊状态`、`${P}-查询小报广告`、`${P}-搜索陌生人(${i})` | — | {!nc}cgi_farm_xiaotan_upgrade、{!nc}cgi_farm_xiaotan_openshelf、{!nc}cgi_farm_xiaotan_upshelf、{!nc}cgi_farm_xiaotan_onadvs、{!nc}cgi_farm_xiaotan_harvest、{!nc}cgi_farm_xiaotan_showgoods、{!nc}cgi_farm_xiaotan_salenpc、{!nc}cgi_farm_xiaotan_draw、{!nc}cgi_farm_xiaotan_buygoods、{!nc}cgi_farm_getstatus_filter、{!nc}cgi_farm_xiaotan_getadvs、{!nc}cgi_farm_xiaotan_find |
| queryNicks @ 36864 | `${P}-查询昵称` | — | {!nc}query |
| 模块入口 @ 37299（字节码） | — | — | — |

从 Shark 宿主导入 player。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| getXiaotan @ 6511 | `${P}-查询${who}` | {!nc}cgi_farm_xiaotan_index | { uin, from } | — | — |
| 回调 #0 @ 9754 | `${P}-购买${nick \|\| uin}的${tip}` | {!nc}cgi_farm_xiaotan_buygoods | { shelf: i, uin } | — | — |
| passXiaotan @ 18508 | `${P}-升级小摊${i}=&gt;${i + 1}` | {!nc}cgi_farm_xiaotan_upgrade | {} | — | rule.tsm_upgrade && i &lt; levelCfgList.length && (Number(xtinfo.exp) \|\| 0) &gt;= cfg.coupon |
| passXiaotan @ 18508 | `${P}-解锁货架${it.index}` | {!nc}cgi_farm_xiaotan_openshelf | { shelf: it.index } | — | rule.tsm_shelf_unlock && shelfnum &lt;= it.index && xtinfo.level &gt;= it.level && coupon &gt;= it.coupon |
| passXiaotan @ 18508 | `${P}-升级货架${i + 1}至${j + 1}级` | {!nc}cgi_farm_xiaotan_upshelf | { shelf: i, uppin: 0 } | — | rule.tsm_shelf_level && i &lt; xtinfo.shelf.length && sit.level &gt;= 0 && sit.status == 0 && stageCfg && sit.level &lt; stageCfg.shelfMaxLv && j &lt; stageCfg.shelfMaxLv && coupon &gt;= lvCfg.reqCoupon |
| passXiaotan @ 18508 | `${P}-提升货架${i + 1}品质` | {!nc}cgi_farm_xiaotan_upshelf | { shelf: i, uppin: 1 } | — | rule.tsm_shelf_stage && i &lt; xtinfo.shelf.length && sit.level &gt;= 0 && sit.status == 0 && j &lt; 1 && sit.level == curCfg.shelfMaxLv && coupon &gt;= nextCfg.reqCoupon |
| passXiaotan @ 18508 | `${P}-打广告货架${i + 1}` | {!nc}cgi_farm_xiaotan_onadvs | { shelf: i } | — | i &lt; xtinfo.shelf.length && sit.status == 1 && adRemain &lt;= 0 && cdRemain &lt;= 0 && rule.tsm_advertise |
| passXiaotan @ 18508 | `${P}-收取货架${i + 1}所得` | {!nc}cgi_farm_xiaotan_harvest | { shelf: i } | — | i &lt; xtinfo.shelf.length && sit.status == 2 |
| passXiaotan @ 18508 | `${P}-上架[${names[item.cId] \|\| item.cId}x${saleNum}]` | {!nc}cgi_farm_xiaotan_showgoods | { shelf: i, type: saleprice_type - 1, itemid: item.cId, num: saleNum, price: salePrice, } | — | i &lt; xtinfo.shelf.length && sit.status == 0 && cdRemain &lt;= 0 && salecrop_id.length &gt; 0 && !npc_itemid.includes(item.cId) && salecrop_id.includes(item.cId) && item.amount &gt;= 10 |
| passXiaotan @ 18508 | `${P}-提交NPC[${names[nit.id] \|\| nit.id}x${submitNum}]` | {!nc}cgi_farm_xiaotan_salenpc | { index: i, itemid: cit.cId, num: submitNum, type: rule.tsm_npc - 1, } | — | Array.isArray(xtinfo.npc) && xtinfo.npc.length &gt; 0 && rule.tsm_npc &gt; 0 && i &lt; xtinfo.npc.length && neednum &gt; 0 && cit && cit.amount &gt; 0 && submitNum &gt; 0 |
| passXiaotan @ 18508 | `${P}-领取NPC奖励` | {!nc}cgi_farm_xiaotan_draw | {} | — | Array.isArray(xtinfo.npc) && xtinfo.npc.length &gt; 0 && npcDone == xtinfo.npc.length && (xtinfo.gifttime == 0 \|\| dayStr(xtinfo.gifttime) &lt; dayStr(timestamp())) |
| passXiaotan @ 18508 | `${P}-购买${nick \|\| uin}的${tip}` | {!nc}cgi_farm_xiaotan_buygoods | { shelf: i, uin } | — | Array.isArray(rule.tsm_buy) && rule.tsm_buy.length &gt; 0 && curCfg |
| passXiaotan @ 18508 | `${P}-查询好友开摊状态` | {!nc}cgi_farm_getstatus_filter | { cmd: 3, op: 4, new: 1, friend_uins: fUins.join(','), friend_uids: fUids.join(','), } | — | Array.isArray(rule.tsm_buy) && rule.tsm_buy.length &gt; 0 && curCfg && rule.tsm_buy.includes(1) && buyCnt &gt; 0 |
| passXiaotan @ 18508 | `${P}-查询小报广告` | {!nc}cgi_farm_xiaotan_getadvs | {} | — | Array.isArray(rule.tsm_buy) && rule.tsm_buy.length &gt; 0 && curCfg && rule.tsm_buy.includes(2) && buyCnt &gt; 0 |
| passXiaotan @ 18508 | `${P}-搜索陌生人(${i})` | {!nc}cgi_farm_xiaotan_find | {} | — | Array.isArray(rule.tsm_buy) && rule.tsm_buy.length &gt; 0 && curCfg && rule.tsm_buy.includes(2) && buyCnt &gt; 0 && hour &gt;= 12 && buyCnt &gt; 0 && findCnt &gt; 0 && i &gt;= 1 |
| queryNicks @ 36864 | `${P}-查询昵称` | {!nc}query | { act: 2010029, uinlist: uins.join(',') } | — | — |

### [src/farm/xiaowu.jsc](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/farm/xiaowu.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| runXiaowuAuto @ 1276 | — | — | — |
| 回调 #0 @ 2042 | — | — | — |
| 回调 #0 @ 2100 | — | — | — |
| 回调 #0 @ 2307 | — | — | — |
| passXiaowu @ 3324 | `${P}-查看订单信息`、`${P}-刷新订单` | — | {!nc}act_ios_dingdan |
| submitOrder @ 5834 | `${P}-提交${order}号订单` | — | {!nc}act_ios_dingdan |
| 模块入口 @ 6302（字节码） | — | — | — |

从 Shark 宿主导入 player。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| passXiaowu @ 3324 | `${P}-查看订单信息` | {!nc}act_ios_dingdan | { act: 'index', platform: 14 } | — | — |
| passXiaowu @ 3324 | `${P}-刷新订单` | {!nc}act_ios_dingdan | { act: 'ref', platform: 14, market: 16, appid: 353, } | — | !hasDiamond && rule.xiaowu_refresh && timestamp() - info.ref_t &gt; 24 * 3 * 60 * 60 |
| submitOrder @ 5834 | `${P}-提交${order}号订单` | {!nc}act_ios_dingdan | { act: 'ex', id: order, platform: 14, market: 16, appid: 353, } | — | — |

### [src/farm/xiaoxian.jsc](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/farm/xiaoxian.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| runXiaoxianAuto @ 2036 | — | — | — |
| passXiaoxian @ 3392 | `${P}-收取供奉` | — | {!nc}cgi_farm_sx_get_money |
| 回调 #0 @ 5055 | — | — | — |
| 回调 #0 @ 5105 | — | — | — |
| 回调 #0 @ 5171 | — | — | — |
| 回调 #0 @ 5236 | — | — | — |
| dedicateMyFriends @ 6350 | `${P}-好友列表`、`${P}-查看好友${friend.uin}小仙`、`${P}-供奉好友${f.uin}的${IMMORTAL_NAMES[task.id]}` | — | {!nc}cgi_farm_getFriendList、{!nc}cgi_farm_sx_dedicate_list、{!nc}cgi_farm_sx_dedicate |
| todayStr @ 8713 | — | — | — |
| 回调 #0 @ 9021 | — | — | — |
| addFriendsByGuardian @ 10128 | `${P}-好友推荐列表`、`${P}-推荐好友信息`、`${P}-查看陌生人${info.uin}小仙`、`${P}-向${info.uin}发送好友申请[${name}]` | — | {!nc}cgi_farm_friend、{!nc}cgi_farm_getFriendList、{!nc}cgi_farm_sx_dedicate_list |
| 模块入口 @ 12131（字节码） | — | — | — |

从 Shark 宿主导入 player、cache、delay。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| passXiaoxian @ 3392 | `${P}-收取供奉` | {!nc}cgi_farm_sx_get_money | {} | — | rule.getMoney |
| dedicateMyFriends @ 6350 | `${P}-好友列表` | {!nc}cgi_farm_getFriendList | { mod: 'friend' } | — | — |
| dedicateMyFriends @ 6350 | `${P}-查看好友${friend.uin}小仙` | {!nc}cgi_farm_sx_dedicate_list | { ownerId: friend.uId, f: 1 } | — | — |
| dedicateMyFriends @ 6350 | `${P}-供奉好友${f.uin}的${IMMORTAL_NAMES[task.id]}` | {!nc}cgi_farm_sx_dedicate | { ownerId: f.uId } | — | retry &lt; 3 |
| addFriendsByGuardian @ 10128 | `${P}-好友推荐列表` | {!nc}cgi_farm_friend | { act: 's', id: 6 } | — | — |
| addFriendsByGuardian @ 10128 | `${P}-推荐好友信息` | {!nc}cgi_farm_getFriendList | { uinlist: list.join(',') } | — | — |
| addFriendsByGuardian @ 10128 | `${P}-查看陌生人${info.uin}小仙` | {!nc}cgi_farm_sx_dedicate_list | { ownerId: info.uId, f: 2 } | — | — |
| addFriendsByGuardian @ 10128 | `${P}-向${info.uin}发送好友申请[${name}]` | {!nc}cgi_farm_friend | { act: 'invit', fuin: info.uin } | — | — |

### [src/handle.jsc](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/handle.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 1638 | — | — | — |
| 回调 #0 @ 1835 | — | — | — |
| 回调 #0 @ 2109 | — | — | — |
| 回调 #0 @ 2707 | names[id] \|\| `未知果实${id}` | — | — |
| 回调 #0 @ 2797 | names[id] \|\| `未知果实${id}` | — | — |
| 回调 #0 @ 3014 | — | — | — |
| 回调 #0 @ 3122 | — | — | — |
| 回调 #0 @ 3311 | — | — | — |
| 回调 #0 @ 3492 | open、query | — | — |
| 回调 #0 @ 3821 | — | — | — |
| 回调 #0 @ 4262 | sync、refreshOne、history、clearHistory、pool、clearPool | — | — |
| 模块入口 @ 5158（字节码） | — | — | — |

从 Shark 宿主导入 handle、logger。

### [src/model.jsc](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/model.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 模块入口 @ 214（字节码） | — | — | — |

### [src/ncApi.jsc](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/ncApi.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| authParams @ 754 | — | — | — |
| 回调 #0 @ 932 | 种植-农场主界面 | — | {!nc}cgi_farm_index |
| 回调 #0 @ 1201 | 种植-查看背包 | — | {!ncf}cgi_farm_getuserseed |
| 回调 #0 @ 1503 | buyway ? '查看背包点券果实' : '查看背包果实' | — | {!nc}cgi_farm_getusercrop |
| 回调 #0 @ 1855 | 查询包裹数量 | — | {!nc}cgi_multipkg |
| 回调 #0 @ 2096 | `打开包裹${itemid}x${num}` | — | {!nc}cgi_multipkg |
| 回调 #0 @ 2382 | `节气种子-act${act}` | — | {!nc}cgi_farm_seedhb |
| 回调 #0 @ 2635 | 查询时光商店 | — | {!nc}query |
| 回调 #0 @ 2883 | uinlist ? `查询好友[${uinlist}]` : '好友列表' | — | {!nc}cgi_farm_getFriendList |
| 模块入口 @ 3107（字节码） | — | — | — |

从 Shark 宿主导入 player。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| 回调 #0 @ 932 | 种植-农场主界面 | {!nc}cgi_farm_index | { act: 'run', mod: 'user', v_client: 1, } | — | — |
| 回调 #0 @ 1201 | 种植-查看背包 | {!ncf}cgi_farm_getuserseed | { act: 'getUserSeed', mod: 'repertory', } | — | — |
| 回调 #0 @ 1503 | buyway ? '查看背包点券果实' : '查看背包果实' | {!nc}cgi_farm_getusercrop | params | — | — |
| 回调 #0 @ 1855 | 查询包裹数量 | {!nc}cgi_multipkg | { act: 'index', showtype: 1 } | — | — |
| 回调 #0 @ 2096 | `打开包裹${itemid}x${num}` | {!nc}cgi_multipkg | { act: 'use', itemid, num } | — | — |
| 回调 #0 @ 2382 | `节气种子-act${act}` | {!nc}cgi_farm_seedhb | { act, ...authParams(), ...extra, } | — | — |
| 回调 #0 @ 2635 | 查询时光商店 | {!nc}query | { act: 2280001, shopid: 1 } | — | — |
| 回调 #0 @ 2883 | uinlist ? `查询好友[${uinlist}]` : '好友列表' | {!nc}cgi_farm_getFriendList | data | — | — |

### [src/pkgMgr.jsc](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/pkgMgr.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 1195 | — | — | — |
| pushLog @ 1397 | — | — | — |
| 回调 #0 @ 1731 | — | — | — |
| queryPkgs @ 1920 | — | — | — |
| openPkg @ 2461 | — | — | — |
| 回调 #0 @ 2977 | — | — | — |
| 回调 #0 @ 3049 | — | — | — |
| checkAndOpen @ 3694 | — | pkg_ids | — |
| 回调 #0 @ 5006 | — | — | — |
| queryOnly @ 5192 | — | — | — |
| triggerOpen @ 5671 | — | — | — |
| intervalMinutes @ 6013 | — | — | — |
| getPkgState @ 6544 | — | pkg_auto_open | — |
| runPkgAuto @ 7200 | — | — | — |
| 模块入口 @ 7542（字节码） | — | — | — |

从 Shark 宿主导入 player、logger、delay、time、utils。

### [src/shopApi.jsc](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/shopApi.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 2786 | — | — | — |
| 回调 #0 @ 3232 | 魅力之星-首页、魅力之星 | — | {!nc}act_vipland_shop |
| 回调 #0 @ 3975 | — | — | — |
| 回调 #0 @ 4081 | — | — | — |
| 回调 #0 @ 4361 | — | — | — |
| 回调 #0 @ 4900 | (isMobile ? '手农家族' : '家族贡献') + '-首页'、isMobile ? '手农家族' : '家族贡献' | — | {!nc}cgi_farm_family?act=shop&shop_type=query |
| 回调 #0 @ 6179 | — | — | — |
| 回调 #0 @ 6880 | 惊喜商城-首页、惊喜商城 | — | {!nc}query?act=2192001 |
| 回调 #0 @ 8584 | 捕鱼补偿-首页、捕鱼补偿 | — | {!nc}cgi_farm_buling?act=shopIndex |
| 回调 #0 @ 10294 | 种子精华-首页、种子精华 | — | {!nc}cgi_farm_essence |
| 回调 #0 @ 11343 | — | — | — |
| 回调 #0 @ 11803 | 牧场九宫格-状态、牧场九宫格 | — | {!mc}cgi_pasture_login_click |
| 回调 #0 @ 13284 | t.taskName \|\| `任务${i + 1}` | — | — |
| 回调 #0 @ 14923 | 牧场家族任务-家族信息、牧场家族任务-任务列表、t.taskName \|\| `任务${i + 1}`、牧场家族任务 | — | {!mc}cgi_pasture_family |
| 回调 #0 @ 18352 | 许愿星-首页、许愿星 | — | {!nc}cgi_farm_wish_index |
| 回调 #0 @ 20509 | — | — | — |
| 回调 #0 @ 21466 | — | — | — |
| 回调 #0 @ 22184 | — | — | — |
| 模块入口 @ 23088（字节码） | — | — | — |

从 Shark 宿主导入 logger、utils、player。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| 回调 #0 @ 3232 | 魅力之星-首页 | {!nc}act_vipland_shop | { act: 'index', r: Math.floor(Math.random() * 1e9), } | — | — |
| 回调 #0 @ 4900 | (isMobile ? '手农家族' : '家族贡献') + '-首页' | {!nc}cgi_farm_family?act=shop&shop_type=query | postData | — | — |
| 回调 #0 @ 6880 | 惊喜商城-首页 | {!nc}query?act=2192001 | {} | — | — |
| 回调 #0 @ 8584 | 捕鱼补偿-首页 | {!nc}cgi_farm_buling?act=shopIndex | {} | — | — |
| 回调 #0 @ 10294 | 种子精华-首页 | {!nc}cgi_farm_essence | { act: 'index' } | — | — |
| 回调 #0 @ 11803 | 牧场九宫格-状态 | {!mc}cgi_pasture_login_click | {} | — | — |
| 回调 #0 @ 14923 | 牧场家族任务-家族信息 | {!mc}cgi_pasture_family | { act: 'index' } | — | — |
| 回调 #0 @ 14923 | 牧场家族任务-任务列表 | {!mc}cgi_pasture_family | { act: 'task', task_type: 'query', } | — | — |
| 回调 #0 @ 18352 | 许愿星-首页 | {!nc}cgi_farm_wish_index | { ownerId: player.uid, } | — | — |

### [src/shopStat.jsc](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/shopStat.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 2999 | — | — | — |
| updatePool @ 3694 | — | — | — |
| alertErr @ 4941 | — | stat_error_alert | — |
| formatDate @ 5221 | — | — | — |
| 回调 #0 @ 5748 | — | — | — |
| getShopHours @ 6524 | — | — | — |
| shopSlotNow @ 7970 | — | — | — |
| slotKeyOfNow @ 8386 | — | — | — |
| shopsForHour @ 8616 | — | — | — |
| syncOne @ 10087 | — | — | — |
| applyLast @ 12440 | — | — | — |
| 回调 #0 @ 12977 | — | — | — |
| 回调 #0 @ 13128 | — | — | — |
| runShopSync @ 14411 | — | — | — |
| 回调 #0 @ 17921 | — | — | — |
| 回调 #0 @ 17984 | — | — | — |
| dedupHistory @ 18998 | — | — | — |
| storePriceMap @ 21245 | — | — | — |
| 回调 #0 @ 21786 | — | — | — |
| 回调 #0 @ 21918 | — | — | — |
| scheduleRetry @ 22286 | — | — | — |
| restoreShopStat @ 23458 | — | — | — |
| getShopStatState @ 24362 | — | — | — |
| runShopStatAuto @ 24877 | — | — | — |
| 回调 #0 @ 25241 | — | — | — |
| triggerShopSync @ 25334 | — | — | — |
| 回调 #0 @ 25665 | — | — | — |
| triggerRefreshOne @ 25889 | — | — | — |
| getShopChanges @ 26561 | — | — | — |
| clearShopChanges @ 26932 | — | — | — |
| 回调 #0 @ 27135 | — | — | — |
| getShopPool @ 27360 | — | — | — |
| clearShopPool @ 27814 | — | — | — |
| 模块入口 @ 27942（字节码） | — | — | — |

从 Shark 宿主导入 player、logger、delay、time、cache。

### [src/utils.jsc](../_shark/%E5%86%9C%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/utils.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 758 | — | — | posturl |
| 模块入口 @ 1454（字节码） | — | — | — |

从 Shark 宿主导入 request、delay。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| 回调 #0 @ 758 | tip | posturl | postdata | logEcodeError: false | — |

<a id="plugin-02"></a>

## 2　农•时光[番茄]@0.0.1

### [main.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/main.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 721 | — | — | — |
| 回调 #0 @ 893 | — | — | — |
| 回调 #0 @ 1035 | — | — | — |
| 回调 #0 @ 1137 | — | — | — |
| 回调 #0 @ 1175 | — | — | — |
| pluginMain @ 1700 | — | time_interval、enable_time | — |
| 模块入口 @ 3953（字节码） | — | — | — |

从 Shark 宿主导入 player、delay、logger、time。

### [src/handle.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/handle.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| buildTimeRow @ 2321 | — | — | — |
| 回调 #0 @ 3881 | — | — | — |
| 回调 #0 @ 3933 | — | — | — |
| runTimeSync @ 4485 | — | — | — |
| 回调 #0 @ 5440 | — | — | — |
| 回调 #0 @ 5565 | — | — | — |
| 回调 #0 @ 5677 | — | — | — |
| 回调 #0 @ 5918 | — | — | — |
| 回调 #0 @ 6062 | — | — | — |
| 回调 #0 @ 6379 | — | — | — |
| 回调 #0 @ 6485 | — | — | — |
| 回调 #0 @ 6703 | — | — | — |
| 回调 #0 @ 6888 | — | — | — |
| 回调 #0 @ 7044 | — | — | — |
| 回调 #0 @ 7521 | — | — | — |
| 回调 #0 @ 7705 | — | — | — |
| 回调 #0 @ 7986 | — | — | — |
| 回调 #0 @ 8611 | — | — | — |
| 回调 #0 @ 9292 | — | — | — |
| 回调 #0 @ 10140 | — | — | — |
| 回调 #0 @ 10239 | — | — | — |
| 回调 #0 @ 10514 | — | — | — |
| 回调 #0 @ 11143 | — | — | — |
| 回调 #0 @ 12161 | — | — | — |
| 回调 #0 @ 12708 | — | — | — |
| 模块入口 @ 13285（字节码） | — | — | — |

从 Shark 宿主导入 handle、logger、utils、time。

### [src/model.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/model.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 模块入口 @ 504（字节码） | — | — | — |

### [src/ncApi.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/ncApi.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| authParams @ 2560 | — | — | — |
| 回调 #0 @ 2706 | 种植-查看背包 | — | {!ncf}cgi_farm_getuserseed |
| 回调 #0 @ 3008 | buyway ? '查看背包点券果实' : '查看背包果实' | — | {!nc}cgi_farm_getusercrop |
| 回调 #0 @ 3350 | 种植-运输机订单 | — | {!nc}cgi_farm_order_index |
| 回调 #0 @ 3576 | 种植-路边小摊 | — | {!nc}cgi_farm_xiaotan_index |
| 回调 #0 @ 3837 | 获取订单小屋信息 | — | {!nc}act_ios_dingdan |
| 回调 #0 @ 4132 | `节气种子-act${act}` | — | {!nc}cgi_farm_seedhb |
| 回调 #0 @ 4399 | 获取星钻信息 | — | {!nc}cgi_farm_qzuan_query |
| 回调 #0 @ 4640 | 获取时光土地信息 | — | {!nc}cgi_farm_time_space |
| 回调 #0 @ 4881 | `时光土地${landid}-种植` | — | {!nc}cgi_farm_time_space |
| 回调 #0 @ 5168 | `时光土地${landid}-收获` | — | {!nc}cgi_farm_time_space |
| 回调 #0 @ 5448 | `时光土地${landid}-施肥` | — | {!nc}cgi_farm_time_space |
| 回调 #0 @ 5739 | `铲除时光土地${landid}` | — | {!nc}cgi_farm_time_space |
| 回调 #0 @ 5975 | 时光开垦条件 | — | {!nc}cgi_farm_time_space |
| 回调 #0 @ 6187 | 时光开垦新土地 | — | {!nc}cgi_farm_time_space |
| 回调 #0 @ 6394 | 时光升级条件 | — | {!nc}cgi_farm_time_space |
| 回调 #0 @ 6615 | 时光土地升级 | — | {!nc}cgi_farm_time_space |
| 回调 #0 @ 6851 | 时光任务查询 | — | {!nc}cgi_farm_time_space |
| 回调 #0 @ 7084 | `时光任务${taskid}-领奖` | — | {!nc}cgi_farm_time_space |
| 回调 #0 @ 7356 | `时光出售作物x${num}` | — | {!nc}cgi_farm_time_space |
| 回调 #0 @ 7593 | NPC问答取题 | — | {!nc}query |
| 回调 #0 @ 7798 | `NPC问答提交选项${opt}` | — | {!nc}exchange |
| 回调 #0 @ 8011 | 获取时光商店信息 | — | {!nc}query |
| 回调 #0 @ 8251 | `购买时光种子x${buycount}` | — | {!nc}exchange |
| 回调 #0 @ 8521 | 获取时光庭院信息 | — | {!nc}cgi_farm_time_yard |
| 回调 #0 @ 8767 | 庭院任务提交 | — | {!nc}cgi_farm_time_yard |
| 回调 #0 @ 9065 | 庭院任务放弃 | — | {!nc}cgi_farm_time_yard |
| 回调 #0 @ 9288 | 庭院闲聊 | — | {!nc}cgi_farm_time_yard |
| 回调 #0 @ 9515 | `庭院房间${roomid}-结账` | — | {!nc}cgi_farm_time_yard |
| 回调 #0 @ 9767 | 庭院赠送礼物 | — | {!nc}cgi_farm_time_yard |
| 回调 #0 @ 10002 | 庭院供奉 | — | {!nc}cgi_farm_time_yard |
| 回调 #0 @ 10232 | 庭院好感度奖励 | — | {!nc}cgi_farm_time_yard |
| 回调 #0 @ 10489 | `庭院徽章-type${type}` | — | {!nc}cgi_farm_time_yard |
| 回调 #0 @ 10724 | 庭院出售奇珍 | — | {!nc}cgi_farm_time_yard |
| 回调 #0 @ 10970 | 庭院物华天宝提交 | — | {!nc}cgi_farm_time_yard |
| 回调 #0 @ 11243 | `庭院小摊-type${params.type}` | — | {!nc}cgi_farm_time_yard |
| 回调 #0 @ 11497 | 庭院小摊搜索 | — | {!nc}cgi_farm_time_yard |
| 回调 #0 @ 11732 | 秘宝寻珍信息 | — | {!nc}query |
| 回调 #0 @ 11941 | `秘宝寻珍探宝x${num}` | — | {!nc}exchange |
| 回调 #0 @ 12180 | 秘宝寻珍兑换 | — | {!nc}exchange |
| 回调 #0 @ 12427 | `秘宝寻珍累计奖励${gid}` | — | {!nc}exchange |
| 回调 #0 @ 12624 | — | — | — |
| 回调 #0 @ 12752 | — | — | — |
| 回调 #0 @ 12887 | 偷种子-查看好友列表 | — | {!nc}cgi_farm_getFriendList?mod=friend |
| 回调 #0 @ 13103 | `偷种子-查好友${uin}` | — | {!nc}cgi_farm_getFriendList |
| 回调 #0 @ 13324 | 偷种子-查看好友农场 | — | {!nc}cgi_farm_index |
| 回调 #0 @ 13557 | 偷种子-偷取作物 | — | {!nc}cgi_farm_steal_v2?mod=farmlandstatus&act=scrounge |
| 模块入口 @ 13775（字节码） | — | — | — |

从 Shark 宿主导入 player。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| 回调 #0 @ 2706 | 种植-查看背包 | {!ncf}cgi_farm_getuserseed | { act: 'getUserSeed', mod: 'repertory', } | — | — |
| 回调 #0 @ 3008 | buyway ? '查看背包点券果实' : '查看背包果实' | {!nc}cgi_farm_getusercrop | params | — | — |
| 回调 #0 @ 3350 | 种植-运输机订单 | {!nc}cgi_farm_order_index | { queryData: 1 } | — | — |
| 回调 #0 @ 3576 | 种植-路边小摊 | {!nc}cgi_farm_xiaotan_index | { uId: player.uid, uIdx: player.uid, from: 0, } | — | — |
| 回调 #0 @ 3837 | 获取订单小屋信息 | {!nc}act_ios_dingdan | { act: 'index', platform: 14, } | — | — |
| 回调 #0 @ 4132 | `节气种子-act${act}` | {!nc}cgi_farm_seedhb | { act, ...authParams(), ...extra, } | — | — |
| 回调 #0 @ 4399 | 获取星钻信息 | {!nc}cgi_farm_qzuan_query | { ...authParams(), version: player.version, } | — | — |
| 回调 #0 @ 4640 | 获取时光土地信息 | {!nc}cgi_farm_time_space | { act: 'index' } | — | — |
| 回调 #0 @ 4881 | `时光土地${landid}-种植` | {!nc}cgi_farm_time_space | { act: 'plant', landid, cropid, } | — | — |
| 回调 #0 @ 5168 | `时光土地${landid}-收获` | {!nc}cgi_farm_time_space | { act: 'harvest', landid, } | — | — |
| 回调 #0 @ 5448 | `时光土地${landid}-施肥` | {!nc}cgi_farm_time_space | { act: 'fertilize', landid, toolid, } | — | — |
| 回调 #0 @ 5739 | `铲除时光土地${landid}` | {!nc}cgi_farm_time_space | { act: 'dig', landid, } | — | — |
| 回调 #0 @ 5975 | 时光开垦条件 | {!nc}cgi_farm_time_space | { act: 'newlandcond' } | — | — |
| 回调 #0 @ 6187 | 时光开垦新土地 | {!nc}cgi_farm_time_space | { act: 'newland' } | — | — |
| 回调 #0 @ 6394 | 时光升级条件 | {!nc}cgi_farm_time_space | { act: 'landupcond' } | — | — |
| 回调 #0 @ 6615 | 时光土地升级 | {!nc}cgi_farm_time_space | { act: 'landup', target: targetBitmap } | — | — |
| 回调 #0 @ 6851 | 时光任务查询 | {!nc}cgi_farm_time_space | { act: 'querytask' } | — | — |
| 回调 #0 @ 7084 | `时光任务${taskid}-领奖` | {!nc}cgi_farm_time_space | { act: 'gettaskaward', taskid } | — | — |
| 回调 #0 @ 7356 | `时光出售作物x${num}` | {!nc}cgi_farm_time_space | { act: 'sell', cropid, num, type: 1 } | — | — |
| 回调 #0 @ 7593 | NPC问答取题 | {!nc}query | { act: 2268001 } | — | — |
| 回调 #0 @ 7798 | `NPC问答提交选项${opt}` | {!nc}exchange | { act: 2268002, opt } | — | — |
| 回调 #0 @ 8011 | 获取时光商店信息 | {!nc}query | { act: 2280001, shopid: 1 } | — | — |
| 回调 #0 @ 8251 | `购买时光种子x${buycount}` | {!nc}exchange | { act: 2280002, shopid: 1, buyid, buycount, } | — | — |
| 回调 #0 @ 8521 | 获取时光庭院信息 | {!nc}cgi_farm_time_yard | { act: 'index' } | — | — |
| 回调 #0 @ 8767 | 庭院任务提交 | {!nc}cgi_farm_time_yard | params | — | — |
| 回调 #0 @ 9065 | 庭院任务放弃 | {!nc}cgi_farm_time_yard | { act: 'giveup', npcid } | — | — |
| 回调 #0 @ 9288 | 庭院闲聊 | {!nc}cgi_farm_time_yard | { act: 'talk', npcid } | — | — |
| 回调 #0 @ 9515 | `庭院房间${roomid}-结账` | {!nc}cgi_farm_time_yard | { act: 'roommoney', roomid } | — | — |
| 回调 #0 @ 9767 | 庭院赠送礼物 | {!nc}cgi_farm_time_yard | { act: 'gift', npcid, itemid } | — | — |
| 回调 #0 @ 10002 | 庭院供奉 | {!nc}cgi_farm_time_yard | { act: 'excrop', itemid } | — | — |
| 回调 #0 @ 10232 | 庭院好感度奖励 | {!nc}cgi_farm_time_yard | { act: 'drawfavor', giftid, npcid } | — | — |
| 回调 #0 @ 10489 | `庭院徽章-type${type}` | {!nc}cgi_farm_time_yard | { act: 'drawsilver', type } | — | — |
| 回调 #0 @ 10724 | 庭院出售奇珍 | {!nc}cgi_farm_time_yard | { act: 'convertitem', itemid } | — | — |
| 回调 #0 @ 10970 | 庭院物华天宝提交 | {!nc}cgi_farm_time_yard | { act: 'usebookitem', itemid, itemnum } | — | — |
| 回调 #0 @ 11243 | `庭院小摊-type${params.type}` | {!nc}cgi_farm_time_yard | { act: 'xiaotan', ...params } | — | — |
| 回调 #0 @ 11497 | 庭院小摊搜索 | {!nc}cgi_farm_time_yard | { act: 'searchxt', upid, needid } | — | — |
| 回调 #0 @ 11732 | 秘宝寻珍信息 | {!nc}query | { act: '2275001' } | — | — |
| 回调 #0 @ 11941 | `秘宝寻珍探宝x${num}` | {!nc}exchange | { act: '2275002', num } | — | — |
| 回调 #0 @ 12180 | 秘宝寻珍兑换 | {!nc}exchange | { act: '2275003', id, exidx, nums } | — | — |
| 回调 #0 @ 12427 | `秘宝寻珍累计奖励${gid}` | {!nc}exchange | { act: '2275004', id: gid } | — | — |
| 回调 #0 @ 12887 | 偷种子-查看好友列表 | {!nc}cgi_farm_getFriendList?mod=friend | {} | — | — |
| 回调 #0 @ 13103 | `偷种子-查好友${uin}` | {!nc}cgi_farm_getFriendList | { uinlist: uin } | — | — |
| 回调 #0 @ 13324 | 偷种子-查看好友农场 | {!nc}cgi_farm_index | { act: 'run', ownerId } | — | — |
| 回调 #0 @ 13557 | 偷种子-偷取作物 | {!nc}cgi_farm_steal_v2?mod=farmlandstatus&act=scrounge | { v_client: 1, place, ownerId, } | — | — |

### [src/plantEngine.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/plantEngine.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| nextMidnight @ 15489 | — | — | — |
| cacheGet @ 15714 | — | — | — |
| cacheSet @ 16029 | — | — | — |
| cacheDelete @ 16247 | — | — | — |
| 回调 #0 @ 16395 | — | — | — |
| addTimeLog @ 16626 | — | — | — |
| bumpTime @ 17028 | — | — | — |
| 回调 #0 @ 17311 | — | — | — |
| 回调 #0 @ 17477 | — | — | — |
| backpack @ 17795 | — | — | — |
| getOrder @ 18855 | — | — | — |
| 回调 #0 @ 19366 | — | — | — |
| 回调 #0 @ 19491 | — | — | — |
| getJieQiInfo @ 19986 | — | — | — |
| getJieQiBuyInfo @ 21342 | — | — | — |
| getStarDiamonds @ 21801 | — | — | — |
| 回调 #0 @ 22281 | — | — | — |
| 回调 #0 @ 22353 | — | — | — |
| buyJieqiSeedsByConfig @ 23389 | — | — | — |
| 回调 #0 @ 25678 | — | — | — |
| 回调 #0 @ 25802 | — | — | — |
| 回调 #0 @ 26055 | — | — | — |
| 回调 #0 @ 26160 | — | — | — |
| ensureJieQiSeed @ 26664 | — | — | — |
| 回调 #0 @ 28208 | — | — | — |
| 回调 #0 @ 28310 | — | — | — |
| sortSeedListByAmount @ 28412 | — | — | — |
| 回调 #0 @ 28745 | — | — | — |
| xiaowuSeedIds @ 28999 | — | — | — |
| 回调 #0 @ 29557 | — | — | — |
| 回调 #0 @ 29600 | — | — | — |
| 回调 #0 @ 29657 | — | — | — |
| 回调 #0 @ 29746 | — | — | — |
| 回调 #0 @ 29808 | — | — | — |
| 回调 #0 @ 29992 | — | — | — |
| 回调 #0 @ 30054 | — | — | — |
| resolveSeedByPlanIndex @ 30940 | — | — | — |
| 回调 #0 @ 33409 | — | — | — |
| getXiaotanIds @ 33562 | — | — | — |
| 回调 #0 @ 33914 | — | — | — |
| timeFertilizes @ 34145 | — | — | — |
| 回调 #0 @ 35196 | — | — | — |
| computeTimeStage @ 36406 | — | — | — |
| 回调 #0 @ 37869 | — | — | — |
| 回调 #0 @ 37937 | — | — | — |
| 回调 #0 @ 38005 | — | — | — |
| 回调 #0 @ 38174 | — | — | — |
| 回调 #0 @ 38226 | — | — | — |
| 回调 #0 @ 38301 | — | — | — |
| 回调 #0 @ 38376 | — | — | — |
| timeFertilizeGrow @ 39628 | — | — | — |
| 回调 #0 @ 43016 | — | — | — |
| 回调 #0 @ 43089 | — | — | — |
| 回调 #0 @ 43166 | — | — | — |
| 回调 #0 @ 43246 | — | — | — |
| 回调 #0 @ 43319 | — | — | — |
| 回调 #0 @ 43416 | — | — | — |
| 回调 #0 @ 43517 | — | — | — |
| 回调 #0 @ 43610 | — | — | — |
| 回调 #0 @ 43727 | — | — | — |
| 回调 #0 @ 43832 | — | — | — |
| 回调 #0 @ 43901 | — | — | — |
| secondsRipeTime @ 44738 | — | time_ripen_tool | — |
| timeHarvest @ 47422 | — | — | — |
| 回调 #0 @ 47797 | — | — | — |
| 回调 #0 @ 47857 | — | — | — |
| timePlant @ 48085 | — | — | — |
| timeDig @ 48961 | — | — | — |
| 回调 #0 @ 49342 | — | — | — |
| 回调 #0 @ 49402 | — | — | — |
| timeDigBatch @ 49837 | — | — | — |
| timeSeedID @ 51889 | — | — | — |
| logTimeSeedDiag @ 54415 | — | — | — |
| 回调 #0 @ 54629 | — | — | — |
| hasTimeSeed @ 54728 | — | — | — |
| 回调 #0 @ 55034 | — | — | — |
| 回调 #0 @ 55158 | — | — | — |
| dailyClaimJieQi @ 55598 | — | getJieQiSeed | — |
| 回调 #0 @ 56502 | — | — | — |
| getTimeStoreSeedIds @ 56773 | — | — | — |
| isTimeSeedItem @ 57533 | — | — | — |
| 回调 #0 @ 58046 | — | — | — |
| 回调 #0 @ 58120 | — | — | — |
| 回调 #0 @ 58181 | — | — | — |
| stockUpTimeSeeds @ 59490 | — | — | — |
| 回调 #0 @ 63011 | — | — | — |
| 回调 #0 @ 63078 | — | — | — |
| 回调 #0 @ 63161 | — | — | — |
| 回调 #0 @ 63235 | — | — | — |
| buyDefaultTimeSeed @ 64110 | — | time_default_seed | — |
| roundPlannedReset @ 65817 | — | — | — |
| 回调 #0 @ 65945 | — | — | — |
| roundStockOf @ 66048 | — | — | — |
| roundPlannedAdd @ 66294 | — | — | — |
| pickTimeSeedStocked @ 66522 | — | — | — |
| 回调 #0 @ 66830 | — | — | — |
| pickJieQiStocked @ 66902 | — | — | — |
| resolveTimeSchemeSeed @ 67478 | — | — | — |
| hostCacheGet @ 69009 | — | — | — |
| hostCacheSet @ 69326 | — | — | — |
| 回调 #0 @ 69826 | — | — | — |
| autoSellRice @ 70305 | — | auto_sell_rice | — |
| 回调 #0 @ 71131 | — | — | — |
| 回调 #0 @ 71319 | — | — | — |
| 回调 #0 @ 71400 | — | — | — |
| autoClaimTaskReward @ 71943 | — | auto_claim_task | — |
| 回调 #0 @ 73058 | — | — | — |
| autoAnswerNpc @ 74149 | — | auto_answer_npc | — |
| autoReclaimLand @ 76544 | — | auto_reclaim_land | — |
| 回调 #0 @ 77272 | — | — | — |
| 回调 #0 @ 77329 | — | — | — |
| 回调 #0 @ 77375 | — | — | — |
| 回调 #0 @ 77430 | — | — | — |
| autoUpgradeLand @ 78036 | — | auto_upgrade_land | — |
| 回调 #0 @ 79427 | — | — | — |
| yardForbiddenNpcs @ 79542 | — | yard_forbidden_npcs | — |
| 回调 #0 @ 79854 | — | — | — |
| yardAbandonKeywords @ 79950 | — | yard_abandon_tasks | — |
| 回调 #0 @ 80298 | — | — | — |
| 回调 #0 @ 80357 | — | — | — |
| 回调 #0 @ 80452 | — | — | — |
| initYardConfig @ 82343 | — | — | — |
| getYardIndex @ 86349 | — | — | — |
| yardCalczp @ 87205 | — | — | — |
| yardTogongfeng @ 87858 | — | — | — |
| yardAutoGongfeng @ 88584 | 蕙肴兰藉 | yard_auto_gongfeng_lj | — |
| 回调 #0 @ 89168 | — | — | — |
| 回调 #0 @ 89245 | — | — | — |
| 回调 #0 @ 89321 | — | — | — |
| yardBuildTaskList @ 89714 | — | — | — |
| yardAccept @ 90716 | — | — | — |
| yardGiveup @ 91287 | — | — | — |
| 回调 #0 @ 91628 | — | — | — |
| 回调 #0 @ 91684 | — | — | — |
| 回调 #0 @ 91742 | — | — | — |
| yardCheckInTask @ 92310 | — | yard_fixed_room_check_in | — |
| yardTreasureTask @ 93877 | — | — | — |
| yardOfferingTask @ 94850 | — | — | — |
| 回调 #0 @ 95505 | — | — | — |
| yardSellRiceTask @ 95860 | — | — | — |
| yardChatTask @ 96815 | — | — | — |
| yardSimpleTask @ 97313 | — | — | — |
| 回调 #0 @ 97597 | — | — | — |
| yardXiaotanUpTask @ 98023 | — | — | — |
| 回调 #0 @ 99033 | — | — | — |
| 回调 #0 @ 99195 | — | — | — |
| yardXiaotanExchangeTask @ 99495 | — | — | — |
| yardProcessTask @ 100332 | — | — | — |
| 回调 #0 @ 100979 | — | — | — |
| yardVisitorTasks @ 101456 | — | — | — |
| 回调 #0 @ 102587 | — | — | — |
| yardUpXiaotan @ 102907 | — | — | — |
| yardDownXiaotan @ 103672 | — | — | — |
| yardHarvXiaotan @ 104167 | — | — | — |
| yardExchangeXiaotan @ 104809 | — | — | — |
| 回调 #0 @ 105395 | — | — | — |
| yardGetMatch @ 105594 | — | — | — |
| yardProduceNeeded @ 106172 | — | — | — |
| yardPerformExchange @ 106979 | — | — | — |
| 回调 #0 @ 107984 | — | — | — |
| 回调 #0 @ 108146 | — | — | — |
| 回调 #0 @ 108239 | — | — | — |
| yardProduceAndUpload @ 108689 | — | — | — |
| yardGiftGiving @ 110140 | — | yard_gift_giving_rule | — |
| 回调 #0 @ 110951 | — | — | — |
| yardKeepNames @ 111047 | — | yard_keep_treasures | — |
| 回调 #0 @ 111301 | — | — | — |
| 回调 #0 @ 111438 | — | — | — |
| 回调 #0 @ 111512 | — | — | — |
| 回调 #0 @ 111679 | — | — | — |
| 回调 #0 @ 111752 | — | — | — |
| yardGiftFilter @ 111928 | — | — | — |
| 回调 #0 @ 112523 | — | — | — |
| 回调 #0 @ 112645 | — | — | — |
| 回调 #0 @ 112791 | — | — | — |
| yardGiftByHobby @ 113044 | — | — | — |
| 回调 #0 @ 113729 | — | — | — |
| 回调 #0 @ 113839 | — | — | — |
| 回调 #0 @ 113985 | — | — | — |
| yardGiftByRole @ 114224 | — | — | — |
| 回调 #0 @ 114935 | — | — | — |
| yardPerformGifting @ 115408 | — | — | — |
| 回调 #0 @ 116470 | — | — | — |
| yardFavorRewards @ 117006 | — | — | — |
| yardProsperityBadge @ 118103 | — | — | — |
| yardGetMbxz @ 118596 | — | — | — |
| 回调 #0 @ 118937 | — | — | — |
| 回调 #0 @ 119033 | — | — | — |
| 回调 #0 @ 119129 | — | — | — |
| yardTreasureHunt @ 120316 | — | yard_auto_claim_treasure_reward、yard_treasure_max、yard_treasure_ten、yard_treasure_single | — |
| yardSubmitTreasures @ 123038 | — | yard_submit_treasures | — |
| yardSellTreasure @ 124115 | — | — | — |
| 回调 #0 @ 124710 | — | — | — |
| 回调 #0 @ 124775 | — | — | — |
| 回调 #0 @ 124870 | — | — | — |
| yardExchangeTreasure @ 125685 | — | — | — |
| 回调 #0 @ 127631 | — | — | — |
| 回调 #0 @ 127933 | — | — | — |
| 回调 #0 @ 128183 | — | — | — |
| 回调 #0 @ 128711 | — | — | — |
| 回调 #0 @ 129134 | — | — | — |
| 回调 #0 @ 129609 | — | — | — |
| yardSnapshot @ 130418 | — | — | — |
| syncYardStatus @ 132772 | — | — | — |
| 回调 #0 @ 133448 | — | — | — |
| 回调 #0 @ 133576 | — | — | — |
| runTimeYard @ 134539 | — | — | — |
| jqActiveSrc @ 136947 | — | — | — |
| jqParseDayMap @ 137950 | — | — | — |
| jqParseTypeSet @ 138865 | — | — | — |
| jqParseNormalSig @ 139844 | — | — | — |
| jqSigMatch @ 140254 | — | — | — |
| 回调 #0 @ 140651 | — | — | — |
| jqTodayConf @ 141158 | — | — | — |
| jqVipOrderMax @ 142357 | — | — | — |
| 回调 #0 @ 142565 | — | — | — |
| 回调 #0 @ 142621 | — | — | — |
| jqQuery @ 142952 | — | — | — |
| 回调 #0 @ 143499 | — | — | — |
| 回调 #0 @ 143547 | — | — | — |
| 回调 #0 @ 143607 | — | — | — |
| 回调 #0 @ 143668 | — | — | — |
| 回调 #0 @ 143750 | — | — | — |
| 回调 #0 @ 143875 | — | — | — |
| 回调 #0 @ 144000 | — | — | — |
| jqParseTasks @ 144348 | — | — | — |
| jqRefresh @ 145147 | — | — | — |
| 回调 #0 @ 145487 | — | — | — |
| jqSubmit @ 145781 | — | — | — |
| jqAbandon @ 146427 | — | — | — |
| jqCrops @ 146965 | — | — | — |
| 回调 #0 @ 147351 | — | — | — |
| 回调 #0 @ 147398 | — | — | — |
| 回调 #0 @ 147444 | — | — | — |
| jqShop @ 147647 | — | — | — |
| jqExchange @ 148323 | — | — | — |
| 回调 #0 @ 148983 | — | — | — |
| jqExchangeLoop @ 149465 | — | jq_exchange_time、jq_exchange | — |
| jqClaimRewards @ 150891 | — | jq_reward_time | — |
| 回调 #0 @ 151800 | — | — | — |
| 回调 #0 @ 151937 | — | — | — |
| jqSnapshot @ 153109 | — | jq_plan | — |
| 回调 #0 @ 155219 | — | — | — |
| 回调 #0 @ 155295 | — | — | — |
| 回调 #0 @ 155381 | — | — | — |
| runJieqiScore @ 158070 | — | — | — |
| 回调 #0 @ 164288 | — | — | — |
| 回调 #0 @ 164352 | — | — | — |
| 回调 #0 @ 164421 | — | — | — |
| runKeji @ 165282 | — | — | — |
| 回调 #0 @ 167143 | — | — | — |
| computeTimeNextWakeAt @ 167840 | — | — | — |
| 回调 #0 @ 169766 | — | — | — |
| 回调 #0 @ 169855 | — | — | — |
| 回调 #0 @ 169932 | — | — | — |
| 回调 #0 @ 169993 | — | — | — |
| 回调 #0 @ 170109 | — | — | — |
| 回调 #0 @ 170273 | — | — | — |
| runTimeEngine @ 173835 | — | enable_time | — |
| 模块入口 @ 184920（字节码） | — | — | — |

从 Shark 宿主导入 player、logger、delay、time、utils。

### [src/stealSeeds.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/stealSeeds.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 2058 | — | — | — |
| addLog @ 2328 | — | — | — |
| syncStatus @ 2979 | — | — | — |
| dayKey @ 3497 | — | — | — |
| aborted @ 3692 | — | jq_steal_enable | — |
| 回调 #0 @ 4547 | — | — | — |
| parseStealPlan @ 4980 | — | — | — |
| defaultQuota @ 5843 | — | — | — |
| weekIdxOf @ 6112 | — | — | — |
| stealAvailTime @ 6525 | — | — | — |
| otherHourNum @ 6925 | — | jq_steal_other_hour | — |
| 回调 #0 @ 7226 | — | — | — |
| 回调 #0 @ 7282 | — | — | — |
| refreshPlan @ 7965 | — | jq_steal_plans | — |
| 回调 #0 @ 9426 | — | — | — |
| scanFriends @ 10503 | — | jq_steal_friends | — |
| delFarm @ 12688 | — | — | — |
| purgeSeed @ 12999 | — | — | — |
| markFinish @ 13260 | — | — | — |
| 回调 #0 @ 13508 | — | — | — |
| 回调 #0 @ 13550 | — | — | — |
| doSteal @ 14128 | — | — | — |
| 回调 #0 @ 15321 | — | — | — |
| 回调 #0 @ 15390 | — | — | — |
| stealDue @ 15540 | — | — | — |
| 回调 #0 @ 15927 | — | — | — |
| stealCycle @ 16150 | — | — | — |
| 回调 #0 @ 16777 | — | — | — |
| 回调 #0 @ 16950 | — | — | — |
| stealTick @ 17183 | — | jq_steal_enable | — |
| 回调 #0 @ 17933 | — | — | — |
| 回调 #0 @ 18118 | — | — | — |
| stealOnce @ 18337 | — | — | — |
| 模块入口 @ 18981（字节码） | — | — | — |

从 Shark 宿主导入 player、delay、logger、time。

### [src/utils.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%97%B6%E5%85%89%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/utils.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 758 | — | — | posturl |
| 模块入口 @ 1454（字节码） | — | — | — |

从 Shark 宿主导入 request、delay。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| 回调 #0 @ 758 | tip | posturl | postdata | logEcodeError: false | — |

<a id="plugin-03"></a>

## 3　农•活动[番茄]@0.0.1

### [main.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/main.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 423 | — | — | — |
| 回调 #0 @ 461 | — | — | — |
| pluginMain @ 657 | — | enable_activity | — |
| 模块入口 @ 1477（字节码） | — | — | — |

从 Shark 宿主导入 player、delay、logger。

### [src/activities/ActivityFuShengRuoMeng.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/ActivityFuShengRuoMeng.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 2955 | `查看${activityName}信息`、`查看${activityName}当前邀请信息`、浮生若梦活动中搜寻一次、`浮生若梦活动中邀请好友[qq:${qq}]`、`浮生若梦活动中[${type == 1 ? '同意' : '拒绝'}]好友[${res.name} qq:${res.uin}]的邀请` | fsrm | {!nc}query、{!nc}cgi_farm_friend、{!nc}exchange |
| 模块入口 @ 7400（字节码） | — | — | — |

从 Shark 宿主导入 cache、logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 2955 | `查看${activityName}信息` | {!nc}query | { act: '2211001' } | retryCount: 3 | — |
| activityLogic @ 2955 | `查看${activityName}当前邀请信息` | {!nc}cgi_farm_friend | { act: 'actindex' } | retryCount: 3 | — |
| activityLogic @ 2955 | 浮生若梦活动中搜寻一次 | {!nc}exchange | { act: '2211002', } | — | player.rule.fsrm.auto_search && counter &lt; 100 |
| activityLogic @ 2955 | `浮生若梦活动中邀请好友[qq:${qq}]` | {!nc}cgi_farm_friend | { act: 'actshare', fuin: qq, } | — | — |
| activityLogic @ 2955 | `浮生若梦活动中[${type == 1 ? '同意' : '拒绝'}]好友[${res.name} qq:${res.uin}]的邀请` | {!nc}cgi_farm_friend | { act: 'actapply', type: type, fuin: res.uin, } | — | — |

### [src/activities/ActivitySheJianMeiShi.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/ActivitySheJianMeiShi.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 2117 | `查看${activityName}信息` | sjms | {!nc}act_ios_tt |
| doGetTili @ 3755 | 领取每日赠送的体力与智慧点 | sjms | {!nc}act_ios_tt |
| getLeftNeedTiLi @ 4506 | — | — | — |
| getLeftGetTili @ 4891 | — | — | — |
| canRepeatCook @ 5090 | — | sjms | — |
| getTotalCookCount @ 5404 | — | — | — |
| doCook @ 6516 | — | sjms | {!nc}act_ios_tt |
| doRefresh @ 9536 | 重新寻找食谱、`查看${activityName}信息` | sjms | {!nc}act_ios_tt |
| doDelete @ 11281 | `[${typestr}]删除当前食谱${activityData.p_id}-${activityData.p_sid}` | sjms | {!nc}act_ios_tt |
| doGetXunZhangGift @ 13531 | 使用[勋章x30]兑换一个礼盒 | sjms | {!nc}act_ios_tt |
| doGetMeiShiLiBao @ 14708 | `领取美食礼包${giftId}` | sjms | {!nc}act_ios_tt |
| doGetDianLiangLiBao @ 16208 | `领取点亮礼包${pid}` | sjms | {!nc}act_ios_tt |
| 模块入口 @ 17198（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、timestamp、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 2117 | `查看${activityName}信息` | {!nc}act_ios_tt | { act: 'index', platform: 13, } | retryCount: 3 | — |
| doGetTili @ 3755 | 领取每日赠送的体力与智慧点 | {!nc}act_ios_tt | { act: 'get', platform: 13, } | — | — |
| doCook @ 6516 | `[${typeStr}]制作美食${activityData.p_id}-${ activityData.p_sid }, 总进度: ${totalCookCount} =&gt; ${ isCooked ? totalCookCount : totalCookCount + 1 } 可用体力: ${leftTotalTili} =&gt; ${leftTotalTili - tili} 还需体力: ${leftNeedTili} =&gt; ${ isCooked ? leftNeedTili : leftNeedTili - tili }` | {!nc}act_ios_tt | { act: 'harvest', platform: 13, } | retryCount: 3 | — |
| doRefresh @ 9536 | 重新寻找食谱 | {!nc}act_ios_tt | { act: 'plant', platform: 13, } | — | — |
| doDelete @ 11281 | `[${typestr}]删除当前食谱${activityData.p_id}-${activityData.p_sid}` | {!nc}act_ios_tt | { act: 'cancel', platform: 13, } | — | — |
| doGetXunZhangGift @ 13531 | 使用[勋章x30]兑换一个礼盒 | {!nc}act_ios_tt | { act: 'random', platform: 13, } | — | counter &lt; 100 |
| doGetMeiShiLiBao @ 14708 | `领取美食礼包${giftId}` | {!nc}act_ios_tt | { act: 'ex', id: giftId, platform: 13, } | — | giftIdx &lt;= 3 |
| doGetDianLiangLiBao @ 16208 | `领取点亮礼包${pid}` | {!nc}act_ios_tt | { act: 'ex', id: giftId, platform: 13, } | — | giftId &lt;= 7 |

### [src/activities/ActivityYuYueLongMen.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/ActivityYuYueLongMen.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 1837 | — | — | — |
| activityLogic @ 4632 | `查看${activityName}信息`、`查看${activityName}当前邀请信息`、`查看${activityName}本周助力信息`、鱼跃龙门活动中跳跃一次、`鱼跃龙门活动中邀请好友[qq:${qq}]`、`鱼跃龙门活动中[${type == 1 ? '同意' : '拒绝'}]好友[${res.uin}]的邀请`、`领取鱼跃龙门${activityInfo.gift_height[giftName]}米礼包`、`查看${activityName}助力排行榜信息`、`领取鱼跃龙门助力排行榜[${ activityRankData.index &gt; 0 ? activityRankData.index + '名' : '未上榜' }]奖励` | yylm | {!nc}query、{!nc}exchange |
| 模块入口 @ 12313（字节码） | — | — | — |

从 Shark 宿主导入 cache、logger、player、time、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 4632 | `查看${activityName}信息` | {!nc}query | { act: '2231001' } | retryCount: 3 | — |
| activityLogic @ 4632 | `查看${activityName}当前邀请信息` | {!nc}exchange | { act: '2231011' } | retryCount: 3 | — |
| activityLogic @ 4632 | `查看${activityName}本周助力信息` | {!nc}exchange | { act: '2231010' } | retryCount: 3 | — |
| activityLogic @ 4632 | 鱼跃龙门活动中跳跃一次 | {!nc}exchange | { act: '2231002', } | — | player.rule.yylm.auto_jump && counter &lt; 100 |
| activityLogic @ 4632 | `鱼跃龙门活动中邀请好友[qq:${qq}]` | {!nc}exchange | { act: '2231012', frienduin: qq, } | — | — |
| activityLogic @ 4632 | `鱼跃龙门活动中[${type == 1 ? '同意' : '拒绝'}]好友[${res.uin}]的邀请` | {!nc}exchange | { act: '2231013', apply: type, frienduin: res.uin, } | — | — |
| activityLogic @ 4632 | `领取鱼跃龙门${activityInfo.gift_height[giftName]}米礼包` | {!nc}exchange | { act: '2231005', id: giftId, } | — | player.rule.yylm.auto_get |
| activityLogic @ 4632 | `查看${activityName}助力排行榜信息` | {!nc}exchange | { act: '2231004' } | retryCount: 3 | player.rule.yylm.auto_get_rank_gift |
| activityLogic @ 4632 | `领取鱼跃龙门助力排行榜[${ activityRankData.index &gt; 0 ? activityRankData.index + '名' : '未上榜' }]奖励` | {!nc}exchange | { act: '2231008', } | — | player.rule.yylm.auto_get_rank_gift && !activityRankData.getRankGiftFlag |

### [src/activities/AppFarm14QianDao.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/AppFarm14QianDao.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1349 | `查看${activityName}信息`、领取十四日签到奖励 | app_farm_fourteenqiandao | {!nc}query、{!nc}exchange |
| 模块入口 @ 3019（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1349 | `查看${activityName}信息` | {!nc}query | { act: '2319001', appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | — |
| activityLogic @ 1349 | 领取十四日签到奖励 | {!nc}exchange | { act: '2319002', id: activityData.day, appid: '353', platform: player.platform, version: player.version, } | — | !(activityData.reward.toString(2).split('').reverse()[activityData.day - 1]) \|\| activityData.reward.toString(2).split('').reverse()[activityData.day - 1] == '0' |

### [src/activities/AppFarm30FanLiGou.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/AppFarm30FanLiGou.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1227 | `查看${activityName}信息`、手农全额返利购签到一次 | app_farm_fanligou | {!nc}act_ios_allmoneyback |
| 模块入口 @ 2555（字节码） | — | — | — |

从 Shark 宿主导入 cache、logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1227 | `查看${activityName}信息` | {!nc}act_ios_allmoneyback | { act: 'index', appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | — |
| activityLogic @ 1227 | 手农全额返利购签到一次 | {!nc}act_ios_allmoneyback | { act: 'signin', appid: '353', platform: player.platform, version: player.version, } | — | — |

### [src/activities/AppFarm30JingJiChangGift.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/AppFarm30JingJiChangGift.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1415 | `查看${activityName}信息`、领取手农竞技场礼包、领取手农竞技场礼包2 | app_farm_jingjichang_gift | {!nc}act_ios_121 |
| 模块入口 @ 3140（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1415 | `查看${activityName}信息` | {!nc}act_ios_121 | { act: 'index', appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | — |
| activityLogic @ 1415 | 领取手农竞技场礼包 | {!nc}act_ios_121 | { act: 'get', appid: '353', platform: player.platform, version: player.version, } | — | activityData.limit_pk && !activityData.limit |
| activityLogic @ 1415 | 领取手农竞技场礼包2 | {!nc}act_ios_121 | { act: 'comget', appid: '353', platform: player.platform, version: player.version, } | — | !activityData.limit_ex |

### [src/activities/AppFarm30KuangGongHeCheng.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/AppFarm30KuangGongHeCheng.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1463 | `查看${activityName}信息`、在手农矿工合成中签到一次、领取手农矿工合成累积签到礼包 | app_farm_kuanggonghecheng | {!nc}act_ios_aersi |
| 模块入口 @ 3308（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、time、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1463 | `查看${activityName}信息` | {!nc}act_ios_aersi | { act: 'index', appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | — |
| activityLogic @ 1463 | 在手农矿工合成中签到一次 | {!nc}act_ios_aersi | { act: 'sign', appid: '353', platform: player.platform, version: player.version, } | — | !time.isToday(activityData.l_login_ts) |
| activityLogic @ 1463 | 领取手农矿工合成累积签到礼包 | {!nc}act_ios_aersi | { act: 'getlogingift', appid: '353', platform: player.platform, version: player.version, } | — | activityData.l_login &gt;= 7 |

### [src/activities/AppFarm30LiBaoTeMai.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/AppFarm30LiBaoTeMai.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1108 | `查看${activityName}信息`、领取手农礼包特卖免费礼包 | app_farm_libaotemai | {!nc}act_ios_50 |
| 模块入口 @ 2366（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1108 | `查看${activityName}信息` | {!nc}act_ios_50 | { act: 'index', appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | — |
| activityLogic @ 1108 | 领取手农礼包特卖免费礼包 | {!nc}act_ios_50 | { act: 'buy', id: 1, appid: '353', // 使用老版本苹果参数 防止扣钻 platform: '13', version: '3.3.3', // platform: player.platform, // version: player.version, } | — | activityData.num == 0 |

### [src/activities/AppFarm30Passport.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/AppFarm30Passport.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 2052 | `查看${activityName}信息` | app_farm_passport_normal、app_farm_passport_master、app_farm_passport_normal_final、app_farm_passport_master_final | {!nc}act_ios_passport |
| getAppFarmPassportGift @ 4949 | `领取手农[${type == 1 ? '免' : '付'}费通行证 lv:${drawId}]奖励` | — | {!nc}act_ios_passport |
| getAppFarmPassportFinalGift @ 5936 | `领取手农[${type == 1 ? '免' : '付'}费通行证 ${type == 1 ? '勤劳' : '豪华'}礼包]奖励` | — | {!nc}act_ios_passport |
| 模块入口 @ 6574（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 2052 | `查看${activityName}信息` | {!nc}act_ios_passport | { act: 'index', appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | — |
| getAppFarmPassportGift @ 4949 | `领取手农[${type == 1 ? '免' : '付'}费通行证 lv:${drawId}]奖励` | {!nc}act_ios_passport | { act: 'ex', type: type, id: drawId, appid: '353', platform: player.platform, version: player.version, } | — | — |
| getAppFarmPassportFinalGift @ 5936 | `领取手农[${type == 1 ? '免' : '付'}费通行证 ${type == 1 ? '勤劳' : '豪华'}礼包]奖励` | {!nc}act_ios_passport | { act: type == 1 ? 'exd' : 'exf', appid: '353', platform: player.platform, version: player.version, } | — | — |

### [src/activities/AppFarm30QiRiQiYuanLi.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/AppFarm30QiRiQiYuanLi.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1159 | `查看${activityName}信息`、手农七日祈愿礼中领取一次 | app_farm_qiriqiyuanli | {!nc}cgi_common_activity |
| 模块入口 @ 2486（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1159 | `查看${activityName}信息` | {!nc}cgi_common_activity | { act: 'day7Login_index', appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | — |
| activityLogic @ 1159 | 手农七日祈愿礼中领取一次 | {!nc}cgi_common_activity | { act: 'day7Login_draw', id: 0, appid: '353', platform: player.platform, version: player.version, } | — | !(activityData.flag & flag) |

### [src/activities/AppFarm30UpdateGift.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/AppFarm30UpdateGift.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1376 | `查看${activityName}信息`、领取手农更新礼包1、领取手农更新礼包2 | app_farm_update_gift | {!nc}act_ios_12 |
| 模块入口 @ 3065（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1376 | `查看${activityName}信息` | {!nc}act_ios_12 | { act: 'index', appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | — |
| activityLogic @ 1376 | 领取手农更新礼包1 | {!nc}act_ios_12 | { act: 'get', appid: '353', platform: player.platform, version: player.version, } | — | !activityData.limit |
| activityLogic @ 1376 | 领取手农更新礼包2 | {!nc}act_ios_12 | { act: 'comget', appid: '353', platform: player.platform, version: player.version, } | — | !activityData.limit_ex |

### [src/activities/AppFarm30XinNianKuangGong.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/AppFarm30XinNianKuangGong.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 2422 | `查看${activityName}信息`、新年矿工中点亮一次、`领取点亮礼包${giftId}`、`领取春节礼包${giftId - 5}` | app_farm_xinniankuanggong、app_farm_xinniankuanggong_get、app_farm_xinniankuanggong_time_get | {!nc}act_ios_babytiger |
| 模块入口 @ 7038（字节码） | — | — | — |

从 Shark 宿主导入 cache、logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 2422 | `查看${activityName}信息` | {!nc}act_ios_babytiger | { act: 'index', appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | — |
| activityLogic @ 2422 | 新年矿工中点亮一次 | {!nc}act_ios_babytiger | { act: 'light', id: 0, appid: '353', platform: player.platform, version: player.version, } | — | activityData.l_light_num &lt;= 2 && counter &lt; 28 |
| activityLogic @ 2422 | `领取点亮礼包${giftId}` | {!nc}act_ios_babytiger | { act: 'exchange', id: giftId, appid: '353', platform: player.platform, version: player.version, } | — | player.rule.app_farm_xinniankuanggong_get && giftId &lt;= 4 |
| activityLogic @ 2422 | `领取春节礼包${giftId - 5}` | {!nc}act_ios_babytiger | { act: 'exchange', id: giftId, appid: '353', platform: player.platform, version: player.version, } | — | player.rule.app_farm_xinniankuanggong_time_get && !cache.get('app_farm_xinniankuanggong_today_get') && giftId &lt;= 8 |

### [src/activities/AppFarm30XingJue.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/AppFarm30XingJue.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1100 | `查看${activityName}信息`、领取星爵每日礼包 | app_farm_xingjue | {!nc}cgi_farm_mobile_vip |
| 模块入口 @ 2298（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、time、timestamp、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1100 | `查看${activityName}信息` | {!nc}cgi_farm_mobile_vip | { act: 'minevip_index', appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | — |
| activityLogic @ 1100 | 领取星爵每日礼包 | {!nc}cgi_farm_mobile_vip | { act: 'minevip_get', appid: '353', platform: player.platform, version: player.version, } | — | activityData.lv &gt; 0 && !time.isToday(activityData.dayts) |

### [src/activities/AppFarm30XingKongQiYuan.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/AppFarm30XingKongQiYuan.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 2686 | `查看${activityName}信息`、购买手农星空祈愿免费礼包、`领取[${taskInfo.title}]的任务奖励[活跃积分x${taskInfo.num}]`、`手农星空祈愿中消耗[活跃积分x${maxGiftInfo.buyneed}]购买[${maxGiftInfo.name}x${maxGiftInfo.num}]` | app_farm_xingkongqiyuan、app_farm_xingkongqiyuan_exchange | {!nc}cgi_common_activity |
| 模块入口 @ 6637（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、time、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 2686 | `查看${activityName}信息` | {!nc}cgi_common_activity | { act: 'xkqy_index', appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | — |
| activityLogic @ 2686 | 购买手农星空祈愿免费礼包 | {!nc}cgi_common_activity | { act: 'xkqy_buy', id: 1, appid: '353', platform: player.platform, version: player.version, } | — | !time.isToday(activityData.b1) |
| activityLogic @ 2686 | `领取[${taskInfo.title}]的任务奖励[活跃积分x${taskInfo.num}]` | {!nc}cgi_common_activity | { act: 'xkqy_drawtask', id: taskInfo.id, appid: '353', platform: player.platform, version: player.version, } | — | — |
| activityLogic @ 2686 | `手农星空祈愿中消耗[活跃积分x${maxGiftInfo.buyneed}]购买[${maxGiftInfo.name}x${maxGiftInfo.num}]` | {!nc}cgi_common_activity | { act: 'xkqy_ex', id: maxGiftInfo.id, appid: '353', platform: player.platform, version: player.version, } | — | counter &lt; 100 |

### [src/activities/AppFarm30ZhouLiBao.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/AppFarm30ZhouLiBao.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1181 | `查看${activityName}信息`、领取手农周礼包 | app_farm_zhoulibao | {!nc}act_ios_weekshop |
| 模块入口 @ 2432（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1181 | `查看${activityName}信息` | {!nc}act_ios_weekshop | { act: 'weekgift_index', appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | — |
| activityLogic @ 1181 | 领取手农周礼包 | {!nc}act_ios_weekshop | { act: 'weekgift_get', appid: '353', platform: player.platform, version: player.version, } | — | !activityData.l |

### [src/activities/AppFarmBoJinMine.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/AppFarmBoJinMine.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1482 | `查看${activityName}信息`、生成铂金、采集铂金 | app_farm_bojinmine、farm_jingzuanmijing_exchange | {!nc}query、{!nc}exchange |
| 模块入口 @ 3173（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1482 | `查看${activityName}信息` | {!nc}query | { act: '2423001', appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | — |
| activityLogic @ 1482 | 生成铂金 | {!nc}exchange | { act: '2423003', appid: '353', platform: player.platform, version: player.version, } | — | — |
| activityLogic @ 1482 | 采集铂金 | {!nc}exchange | { act: '2423002', appid: '353', platform: player.platform, version: player.version, } | — | — |

### [src/activities/AppFarmDaFuWeng.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/AppFarmDaFuWeng.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1280 | `查看${activityName}信息`、`${activityName}投掷一次` | app_farm_dafuweng、app_farm_dafuweng_exchange | {!nc}cgi_common_activity |
| 模块入口 @ 2960（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1280 | `查看${activityName}信息` | {!nc}cgi_common_activity | { act: 'dfw_index', appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | — |
| activityLogic @ 1280 | `${activityName}投掷一次` | {!nc}cgi_common_activity | { act: 'dfw_play', appid: '353', type: 0, platform: player.platform, version: player.version, } | — | player.rule.app_farm_dafuweng_exchange && activityData.dice &gt; 0 |

### [src/activities/AppFarmGoldVeinRank.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/AppFarmGoldVeinRank.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1148 | `查看${activityName}信息`、`${activityName}每周分享` | app_farm_goldvein | {!nc}query、{!nc}exchange |
| 模块入口 @ 2438（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1148 | `查看${activityName}信息` | {!nc}query | { act: '2410001', appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | — |
| activityLogic @ 1148 | `${activityName}每周分享` | {!nc}exchange | { act: '2410002', appid: '353', platform: player.platform, version: player.version, } | — | activityData.wshare |

### [src/activities/AppFarmJingDing.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/AppFarmJingDing.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 1080 | — | — | — |
| 回调 #0 @ 1138 | — | — | — |
| activityLogic @ 2304 | `查看${activityName}信息`、`${activityName}消耗[秘钥钥匙x${useCount}]开启秘钥熔炉`、`${activityName}消耗[青铜钥匙x${useCount}]开启青铜熔炉` | app_farm_jingding | {!nc}cgi_ios_mine、{!nc}cgi_equip_mine |
| 模块入口 @ 6010（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、request、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 2304 | `查看${activityName}信息` | {!nc}cgi_ios_mine | { act: 'index', appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | — |
| activityLogic @ 2304 | `${activityName}消耗[秘钥钥匙x${useCount}]开启秘钥熔炉` | {!nc}cgi_equip_mine | { act: 'miyin', id: requestId, resolve: '2_3', appid: '353', platform: player.platform, version: player.version, } | — | yaosi && yaosi.num &gt; 0 && yaosi.num &gt; 0 |
| activityLogic @ 2304 | `${activityName}消耗[青铜钥匙x${useCount}]开启青铜熔炉` | {!nc}cgi_equip_mine | { act: 'qing_tong', id: requestId, resolve: '2_3', appid: '353', platform: player.platform, version: player.version, } | — | qtyaoshi && qtyaoshi.num &gt; 0 && qtyaoshi.num &gt; 0 |

### [src/activities/AppFarmNewYear.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/AppFarmNewYear.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1121 | `查看${activityName}信息`、`${activityName}分享` | app_farm_newyear | {!nc}cgi_common_activity |
| 模块入口 @ 2456（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1121 | `查看${activityName}信息` | {!nc}cgi_common_activity | { act: 'nylitter_index', appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | — |
| activityLogic @ 1121 | `${activityName}分享` | {!nc}cgi_common_activity | { act: 'nylitter_reward', appid: '353', platform: player.platform, version: player.version, } | — | activityData.reward == 0 |

### [src/activities/AppFarmXiaoFeiXIngZuanLi.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/AppFarmXiaoFeiXIngZuanLi.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1729 | `查看${activityName}信息`、`领取${activityName}礼包${i}` | app_farm_xfshl | {!nc}act_ios_paygift |
| 模块入口 @ 4573（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1729 | `查看${activityName}信息` | {!nc}act_ios_paygift | { act: 'index', appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | — |
| activityLogic @ 1729 | `领取${activityName}礼包${i}` | {!nc}act_ios_paygift | { act: 'get', id: i, appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | i &lt;= 7 |

### [src/activities/AppFarmYueDuChongZhiFanLi.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/AppFarmYueDuChongZhiFanLi.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 2165 | `查看${activityName}信息`、`领取${activityName}礼包${i + 1}(${requiredScore}积分)` | app_farm_ydczfl、app_farm_ydczfl_7000 | {!nc}cgi_farm_mobile_vip |
| 模块入口 @ 5441（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 2165 | `查看${activityName}信息` | {!nc}cgi_farm_mobile_vip | { act: 'monthcharge_index', appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | — |
| activityLogic @ 2165 | `领取${activityName}礼包${i + 1}(${requiredScore}积分)` | {!nc}cgi_farm_mobile_vip | { act: 'monthcharge_get', id: i + 1, appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | i &lt; monthlyConfig.length |

### [src/activities/Farm30BuChangGift.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm30BuChangGift.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1318 | `查看${activityName}信息`、`领取${activityName}[${giftId}]` | farm_buchanggift | {!nc}query、{!nc}exchange |
| 模块入口 @ 2787（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1318 | `查看${activityName}信息` | {!nc}query | { act: '2040001' } | retryCount: 3 | — |
| activityLogic @ 1318 | `领取${activityName}[${giftId}]` | {!nc}exchange | { act: '2040002', id: giftId, } | — | — |

### [src/activities/Farm30BuChangGift2.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm30BuChangGift2.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1460 | `查看${activityName}信息`、`领取${activityName}[${giftId}]` | farm_buchanggift2 | {!nc}query、{!nc}exchange |
| 模块入口 @ 3181（字节码） | — | — | — |

从 Shark 宿主导入 cache、logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1460 | `查看${activityName}信息` | {!nc}query | { act: '2214001' } | retryCount: 3 | — |
| activityLogic @ 1460 | `领取${activityName}[${giftId}]` | {!nc}exchange | { act: '2214002', id: giftId, } | — | — |

### [src/activities/Farm30BuyuBuLing.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm30BuyuBuLing.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 976 | `查看${activityName}信息`、领取捕鱼每日补偿 | farm_buyubuling | {!nc}cgi_farm_buling |
| 模块入口 @ 2027（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 976 | `查看${activityName}信息` | {!nc}cgi_farm_buling | { act: 'fishIdx' } | retryCount: 3 | — |
| activityLogic @ 976 | 领取捕鱼每日补偿 | {!nc}cgi_farm_buling | { act: 'getGift', platform: player.platform, } | — | — |

### [src/activities/Farm30DengJiLiBao.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm30DengJiLiBao.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1178 | `查看${activityName}信息`、`领取农场等级礼包${activityData.get_bit + 1}` | farm_dengjilibao | {!nc}query、{!nc}exchange |
| 模块入口 @ 2421（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1178 | `查看${activityName}信息` | {!nc}query | { act: '2254001' } | retryCount: 3 | — |
| activityLogic @ 1178 | `领取农场等级礼包${activityData.get_bit + 1}` | {!nc}exchange | { act: '2254002', id: activityData.get_bit + 1, } | — | counter &lt;= 10 |

### [src/activities/Farm30FangTianDeng.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm30FangTianDeng.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 2715 | `查看${activityName}信息`、领取VIP额外赠送的天灯、放飞天灯一次、`领取放天灯累计礼包${giftId}`、`消耗[积分x${activityInfo.exchange_limit[exchangeLimitNameBest]}]兑换放天灯积分礼包${giftId}` | farm_fangtiandeng、farm_fangtiandeng_exchange | {!nc}query、{!nc}exchange |
| 模块入口 @ 7484（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、time、timestamp、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 2715 | `查看${activityName}信息` | {!nc}query | { act: '2026001' } | retryCount: 3 | — |
| activityLogic @ 2715 | 领取VIP额外赠送的天灯 | {!nc}exchange | { act: '2026005', id: '2', } | — | timestamp() &lt; player.farm_vip_expired && !time.isToday(activityData.vip_draw_ts) |
| activityLogic @ 2715 | 放飞天灯一次 | {!nc}exchange | { act: '2026002', id: 1, } | — | counter &lt; 100 |
| activityLogic @ 2715 | `领取放天灯累计礼包${giftId}` | {!nc}exchange | { act: '2026003', id: giftId, } | — | — |
| activityLogic @ 2715 | `消耗[积分x${activityInfo.exchange_limit[exchangeLimitNameBest]}]兑换放天灯积分礼包${giftId}` | {!nc}exchange | { act: '2026004', id: giftId, } | — | counter &lt; 100 |

### [src/activities/Farm30FangYanHua.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm30FangYanHua.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 3255 | `查看${activityName}信息`、领取VIP额外赠送的鞭炮、`点燃一个${itemName}`、`领取点燃鞭炮累计礼包${giftId}`、`消耗[积分x${activityInfo.exchange_limit[exchangeLimitNameBest]}]兑换放烟花积分礼包${giftId}` | farm_fangyanhua、farm_fangyanhua_exchange | {!nc}query、{!nc}exchange |
| 模块入口 @ 9071（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、time、timestamp、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 3255 | `查看${activityName}信息` | {!nc}query | { act: '2028001' } | retryCount: 3 | — |
| activityLogic @ 3255 | 领取VIP额外赠送的鞭炮 | {!nc}exchange | { act: '2028005', id: '2', } | — | timestamp() &lt; player.farm_vip_expired && !time.isToday(activityData.vip_draw_ts) |
| activityLogic @ 3255 | `点燃一个${itemName}` | {!nc}exchange | { act: '2028002', id: itemId, } | — | counter &lt; 100 |
| activityLogic @ 3255 | `领取点燃鞭炮累计礼包${giftId}` | {!nc}exchange | { act: '2028003', id: giftId, } | — | — |
| activityLogic @ 3255 | `消耗[积分x${activityInfo.exchange_limit[exchangeLimitNameBest]}]兑换放烟花积分礼包${giftId}` | {!nc}exchange | { act: '2028004', id: giftId, } | — | counter &lt; 100 |

### [src/activities/Farm30FengShouHaoLi.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm30FengShouHaoLi.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 2726 | `查看${activityName}信息`、领取VIP额外赠送的次数、收获一次作物、`提交10堆${names[id]}`、`消耗[积分x${activityInfo.exchange_limit[exchangeLimitNameBest]}]兑换丰收好礼积分礼包${giftId}` | farm_fengshouhaoli、farm_fengshouhaoli_exchange | {!nc}query、{!nc}exchange |
| 模块入口 @ 6937（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、time、timestamp、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 2726 | `查看${activityName}信息` | {!nc}query | { act: '2103001' } | retryCount: 3 | — |
| activityLogic @ 2726 | 领取VIP额外赠送的次数 | {!nc}exchange | { act: '2103005', id: '2', } | — | timestamp() &lt; player.farm_vip_expired && !time.isToday(activityData.vip_draw_ts) |
| activityLogic @ 2726 | 收获一次作物 | {!nc}exchange | { act: '2103002', } | — | counter &lt; 100 |
| activityLogic @ 2726 | `提交10堆${names[id]}` | {!nc}exchange | { act: '2103003', id: id, } | — | counter &lt; 100 && id &lt;= 3 |
| activityLogic @ 2726 | `消耗[积分x${activityInfo.exchange_limit[exchangeLimitNameBest]}]兑换丰收好礼积分礼包${giftId}` | {!nc}exchange | { act: '2103004', id: giftId, } | — | counter &lt; 100 |

### [src/activities/Farm30HuanLeFuDai.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm30HuanLeFuDai.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 3063 | `查看${activityName}信息`、领取VIP额外赠送的福袋、activityData.vt2110 &gt; 0 ? '打开一个欢乐福袋' : '打开一个惊喜福袋'、`领取福袋累计礼包${giftId}`、`消耗[积分x${activityInfo.exchange_limit[exchangeLimitNameBest]}]兑换丰收好礼积分礼包${giftId}` | farm_huanlefudai、farm_huanlefudai_exchange | {!nc}query、{!nc}exchange |
| 模块入口 @ 8538（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、time、timestamp、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 3063 | `查看${activityName}信息` | {!nc}query | { act: '2083001' } | retryCount: 3 | — |
| activityLogic @ 3063 | 领取VIP额外赠送的福袋 | {!nc}exchange | { act: '2083004', id: '2', } | — | timestamp() &lt; player.farm_vip_expired && !time.isToday(activityData.vip_draw_ts) |
| activityLogic @ 3063 | activityData.vt2110 &gt; 0 ? '打开一个欢乐福袋' : '打开一个惊喜福袋' | {!nc}exchange | { act: '2083002', id: activityData.vt2110 &gt; 0 ? '1' : '2', } | — | counter &lt; 100 |
| activityLogic @ 3063 | `领取福袋累计礼包${giftId}` | {!nc}exchange | { act: '2083006', id: giftId, } | — | — |
| activityLogic @ 3063 | `消耗[积分x${activityInfo.exchange_limit[exchangeLimitNameBest]}]兑换丰收好礼积分礼包${giftId}` | {!nc}exchange | { act: '2083003', id: giftId, } | — | counter &lt; 100 |

### [src/activities/Farm30HuoYueLiBao.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm30HuoYueLiBao.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| getGuardInfo @ 1271 | 获取守卫信息 | — | {!nc}magicquery |
| feedFruit @ 1801 | `给守卫[${heroIndex}]补普通果子` | — | {!nc}magicexchange |
| 回调 #0 @ 2400 | — | — | — |
| 回调 #0 @ 2475 | — | — | — |
| autoFeedNormalFruit @ 2659 | — | — | — |
| getGuardInfo @ 3384 | 获取守卫信息 | — | {!nc}magicquery |
| feedFruit @ 3914 | `给守卫[${heroIndex}]补普通果子` | — | {!nc}magicexchange |
| 回调 #0 @ 4513 | — | — | — |
| 回调 #0 @ 4588 | — | — | — |
| autoFeedNormalFruit @ 4772 | — | — | — |
| activityLogic @ 5967 | 获取守卫信息、`给守卫[${heroIndex}]补普通果子`、`查看${activityName}信息`、`领取农场第[${week}]周活跃礼包${giftId}` | farm_huoyuelibao | {!nc}magicquery、{!nc}magicexchange、{!nc}query、{!nc}exchange |
| 模块入口 @ 9143（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、request、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| getGuardInfo @ 1271 | 获取守卫信息 | {!nc}magicquery | {uin: player.uin, uid: player.uid, act: 2010058, from: 1} | — | — |
| feedFruit @ 1801 | `给守卫[${heroIndex}]补普通果子` | {!nc}magicexchange | {uin: player.uin, uid: player.uid, act: 2010007, index: heroIndex, id: cropId, num} | — | — |
| activityLogic @ 5967 | `查看${activityName}信息` | {!nc}query | { act: '2221001' } | retryCount: 3 | — |
| activityLogic @ 5967 | `领取农场第[${week}]周活跃礼包${giftId}` | {!nc}exchange | { act: '2221002', week: week, id: giftId, } | — | week &lt;= activityData.week && giftId &lt;= 5 |

### [src/activities/Farm30JiangLiBuLing.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm30JiangLiBuLing.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 799 | — | — | — |
| activityLogic @ 1366 | `查看${activityName}信息`、`领取${itemsInfo.name}${itemsInfo.desc}` | farm_jianglibuling | {!nc}cgi_farm_buling |
| 模块入口 @ 3080（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1366 | `查看${activityName}信息` | {!nc}cgi_farm_buling | {act: 'index'} | retryCount: 3 | — |
| activityLogic @ 1366 | `领取${itemsInfo.name}${itemsInfo.desc}` | {!nc}cgi_farm_buling | { act: 'get', id: id, platform: player.platform, } | — | — |

### [src/activities/Farm30JingZuanYueKa.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm30JingZuanYueKa.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1288 | `查看${activityName}信息`、领取晶钻月卡每日晶钻 | farm_jingzuanyueka | {!nc}query、{!nc}exchange |
| 模块入口 @ 2648（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、time、timestamp、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1288 | `查看${activityName}信息` | {!nc}query | { act: '2085001', appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | — |
| activityLogic @ 1288 | 领取晶钻月卡每日晶钻 | {!nc}exchange | { act: '2085002', id: 2, appid: '353', platform: player.platform, version: player.version, } | — | — |

### [src/activities/Farm30LaMeiXiang.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm30LaMeiXiang.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 2859 | `查看${activityName}信息`、领取VIP额外赠送的次数、赏梅一次、`领取元旦腊梅香累计礼包${giftId}`、`消耗[积分x${activityInfo.exchange_limit[exchangeLimitNameBest]}]兑换元旦腊梅香积分礼包${giftId}` | farm_lameixiang、farm_lameixiang_exchange | {!nc}query、{!nc}exchange |
| 模块入口 @ 7798（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、time、timestamp、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 2859 | `查看${activityName}信息` | {!nc}query | { act: '2026001' } | retryCount: 3 | — |
| activityLogic @ 2859 | 领取VIP额外赠送的次数 | {!nc}exchange | { act: '2026005', id: '2', } | — | timestamp() &lt; player.farm_vip_expired && !time.isToday(activityData.vip_draw_ts) |
| activityLogic @ 2859 | 赏梅一次 | {!nc}exchange | { act: '2026002', id: 1, } | — | counter &lt; 100 |
| activityLogic @ 2859 | `领取元旦腊梅香累计礼包${giftId}` | {!nc}exchange | { act: '2026003', id: giftId, } | — | — |
| activityLogic @ 2859 | `消耗[积分x${activityInfo.exchange_limit[exchangeLimitNameBest]}]兑换元旦腊梅香积分礼包${giftId}` | {!nc}exchange | { act: '2026004', id: giftId, } | — | counter &lt; 100 |

### [src/activities/Farm30MoTianLun.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm30MoTianLun.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 993 | `查看${activityName}信息`、转动手农摩天轮 | farm_motianlun | {!nc}cgi_farm_ios_zhuanpan_index、{!nc}cgi_farm_ios_zhuanpan_gift |
| 模块入口 @ 2059（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 993 | `查看${activityName}信息` | {!nc}cgi_farm_ios_zhuanpan_index | { appid: '353', platform: 13, version: player.version } | retryCount: 3 | — |
| activityLogic @ 993 | 转动手农摩天轮 | {!nc}cgi_farm_ios_zhuanpan_gift | { appid: '353', platform: 13, version: player.version } | — | activityData.free_num |

### [src/activities/Farm30MonthSignin.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm30MonthSignin.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1625 | `查看${activityName}信息`、农场每日签到、`领取农场累计签到[${needSignDay}天]奖励` | farm_month_signin | {!nc}cgi_farm_month_signin_home、{!nc}cgi_farm_month_signin_day、{!nc}cgi_farm_month_signin_draw |
| 模块入口 @ 3697（字节码） | — | — | — |

从 Shark 宿主导入 cache、logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1625 | `查看${activityName}信息` | {!nc}cgi_farm_month_signin_home | — | retryCount: 3, options: { successEcodes: [0, -10], } | — |
| activityLogic @ 1625 | 农场每日签到 | {!nc}cgi_farm_month_signin_day | { isbu: '0', } | — | !activityData.today_signin |
| activityLogic @ 1625 | `领取农场累计签到[${needSignDay}天]奖励` | {!nc}cgi_farm_month_signin_draw | { act: '2064003', id: drawId } | — | activityData.signin_can_draw_id && drawId &lt;= 6 |

### [src/activities/Farm30Passport.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm30Passport.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 2056 | `查看${activityName}信息` | farm_passport_normal、farm_passport_master、farm_passport_normal_final、farm_passport_master_final | {!nc}query |
| getFarmPassportGift @ 5111 | `领取农场[${type == 1 ? '免' : '付'}费通行证 lv:${drawId}]奖励` | — | {!nc}exchange |
| getFarmPassportFinalGift @ 5977 | `领取农场[${type == 1 ? '免' : '付'}费通行证 ${type == 1 ? '勤劳' : '豪华'}礼包]奖励` | — | {!nc}exchange |
| 模块入口 @ 6579（字节码） | — | — | — |

从 Shark 宿主导入 cache、logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 2056 | `查看${activityName}信息` | {!nc}query | { act: '2197001' } | retryCount: 3, options: { successEcodes: [0, -10], } | — |
| getFarmPassportGift @ 5111 | `领取农场[${type == 1 ? '免' : '付'}费通行证 lv:${drawId}]奖励` | {!nc}exchange | { act: '2197002', type: type, id: drawId } | — | — |
| getFarmPassportFinalGift @ 5977 | `领取农场[${type == 1 ? '免' : '付'}费通行证 ${type == 1 ? '勤劳' : '豪华'}礼包]奖励` | {!nc}exchange | { act: type == 1 ? '2197004' : '2197003' } | — | — |

### [src/activities/Farm30ShenBingXianShi.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm30ShenBingXianShi.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 1054 | — | — | — |
| activityLogic @ 1951 | `查看${activityName}信息`、`使用[${opId == 1 ? 1 : 5}]次锻造锤`、`使用[${itemInfo?.name}x5]进行合成` | farm_shenbingxianshi | {!nc}query、{!nc}exchange |
| 模块入口 @ 4324（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1951 | `查看${activityName}信息` | {!nc}query | { act: '2153001' } | retryCount: 3 | — |
| activityLogic @ 1951 | `使用[${opId == 1 ? 1 : 5}]次锻造锤` | {!nc}exchange | { act: '2153002', id: opId, } | — | counter &lt; 100 |
| activityLogic @ 1951 | `使用[${itemInfo?.name}x5]进行合成` | {!nc}exchange | { act: '2153003', id: id, } | — | id &lt;= 4 && activityData[vtKey] &gt;= 5 |

### [src/activities/Farm30ShenHaiZhuanZhuanLe.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm30ShenHaiZhuanZhuanLe.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 2286 | `查看${activityName}信息`、领取VIP额外赠送的抽奖券、使用抽奖券转动转盘一次、`领取深海转转乐累计礼包${giftId}` | farm_zhuanzhuanle、farm_zhuanzhuanle_exchange、farm_zhuanzhuanle_exchangeon20 | {!nc}query、{!nc}exchange |
| 模块入口 @ 5857（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、time、timestamp、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 2286 | `查看${activityName}信息` | {!nc}query | { act: '1121001' } | retryCount: 3 | — |
| activityLogic @ 2286 | 领取VIP额外赠送的抽奖券 | {!nc}exchange | { act: '1121003', id: '1', } | — | timestamp() &lt; player.farm_vip_expired && !time.isToday(activityData.vip_daily) |
| activityLogic @ 2286 | 使用抽奖券转动转盘一次 | {!nc}exchange | { act: '1121002', } | — | player.rule.farm_zhuanzhuanle_exchange && counter &lt; 100 |
| activityLogic @ 2286 | `领取深海转转乐累计礼包${giftId}` | {!nc}exchange | { act: '1121004', id: giftId, } | — | giftId &lt;= 3 |

### [src/activities/Farm30ShouWeiJinJie.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm30ShouWeiJinJie.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1223 | `查看${activityName}信息`、领取赠送的封神气韵 | farm_showweijinjie | {!nc}query、{!nc}exchange |
| 模块入口 @ 2478（字节码） | — | — | — |

从 Shark 宿主导入 cache、logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1223 | `查看${activityName}信息` | {!nc}query | { act: '2101001' } | retryCount: 3 | — |
| activityLogic @ 1223 | 领取赠送的封神气韵 | {!nc}exchange | { act: '2101010', } | — | !cache.get('shou_wei_get_reward_today') |

### [src/activities/Farm30ShouWeiJinJie2.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm30ShouWeiJinJie2.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 1555 | — | — | — |
| 回调 #0 @ 1967 | — | — | — |
| activityLogic @ 3204 | `查看${activityName}信息`、领取VIP额外赠送的体力、农场守卫进阶二中使用体力一次、`消耗[积分x${exchangeNeed}]兑换守卫进阶二积分礼包${giftId}` | farm_showweijinjie2、farm_showweijinjie2_exchange | {!nc}query、{!nc}exchange |
| 模块入口 @ 7070（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、time、timestamp、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 3204 | `查看${activityName}信息` | {!nc}query | { act: '2041001' } | retryCount: 3 | — |
| activityLogic @ 3204 | 领取VIP额外赠送的体力 | {!nc}exchange | { act: '2041004', id: '2', } | — | timestamp() &lt; player.farm_vip_expired && !time.isToday(activityData.vip_draw_ts) |
| activityLogic @ 3204 | 农场守卫进阶二中使用体力一次 | {!nc}exchange | { act: '2041002', id: 1, } | — | counter &lt; 100 |
| activityLogic @ 3204 | `消耗[积分x${exchangeNeed}]兑换守卫进阶二积分礼包${giftId}` | {!nc}exchange | { act: '2041003', id: giftId, } | — | counter &lt; 100 |

### [src/activities/Farm30ShouWeiJinJie3.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm30ShouWeiJinJie3.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 1365 | — | — | — |
| 回调 #0 @ 1437 | — | — | — |
| 回调 #0 @ 1528 | — | — | — |
| activityLogic @ 2826 | `查看${activityName}信息`、领取VIP额外赠送的体力、农场山海洪荒中使用体力一次、`消耗[积分x${giftInfoExchange[3]}]兑换山海洪荒积分礼包${giftId}` | farm_showweijinjie3、farm_showweijinjie3_exchange | {!nc}query、{!nc}exchange |
| 模块入口 @ 6654（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、time、timestamp、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 2826 | `查看${activityName}信息` | {!nc}query | { act: '2256001' } | retryCount: 3 | — |
| activityLogic @ 2826 | 领取VIP额外赠送的体力 | {!nc}exchange | { act: '2256007', id: '1', } | — | timestamp() &lt; player.farm_vip_expired && !time.isToday(activityData.vipts) |
| activityLogic @ 2826 | 农场山海洪荒中使用体力一次 | {!nc}exchange | { act: '2256004', id: 1, } | — | counter &lt; 100 |
| activityLogic @ 2826 | `消耗[积分x${giftInfoExchange[3]}]兑换山海洪荒积分礼包${giftId}` | {!nc}exchange | { act: '2256006', id: giftId, } | — | counter &lt; 100 && idx &lt; giftInfoExchangs.length |

### [src/activities/Farm30ShouWeiPeiYang.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm30ShouWeiPeiYang.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1880 | `查看${activityName}信息`、`领取守卫培养任务${idx}-${offset + 1}奖励`、`领取守卫培养进度${id}奖励` | farm_shouweipeiyang | {!nc}query、{!nc}exchange |
| 模块入口 @ 4195（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1880 | `查看${activityName}信息` | {!nc}query | { act: '2243001' } | retryCount: 3 | — |
| activityLogic @ 1880 | `领取守卫培养任务${idx}-${offset + 1}奖励` | {!nc}exchange | { act: '2243002', id: (idx - 1) * 10 + offset + 1, } | — | idx &lt;= 5 && offset &lt;= 10 && completeStates[offset] == '1' && exchangeStates[offset] != '1' |
| activityLogic @ 1880 | `领取守卫培养进度${id}奖励` | {!nc}exchange | { act: '2243003', id: id, } | — | id &lt;= 3 |

### [src/activities/Farm30TanSuoTaoHuaYuan.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm30TanSuoTaoHuaYuan.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 1370 | — | — | — |
| activityLogic @ 2843 | `查看${activityName}信息`、领取VIP额外赠送的体力、`兑换桃花好礼礼包${giftId}`、`探索${names[id]}桃花源一次` | farm_tansuotaohuayuan、farm_tansuotaohuayuan_exchange | {!nc}query、{!nc}exchange |
| 模块入口 @ 7124（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、time、timestamp、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 2843 | `查看${activityName}信息` | {!nc}query | { act: '2098001' } | retryCount: 3 | — |
| activityLogic @ 2843 | 领取VIP额外赠送的体力 | {!nc}exchange | { act: '2098004', id: '2', } | — | timestamp() &lt; player.farm_vip_expired && !time.isToday(activityData.vip_draw_ts) |
| activityLogic @ 2843 | `兑换桃花好礼礼包${giftId}` | {!nc}exchange | { act: '2098003', id: giftId, } | — | counter &lt; 100 && curItem0Count &gt;= exchangeNeed && curItem1Count &gt;= exchangeNeed |
| activityLogic @ 2843 | `探索${names[id]}桃花源一次` | {!nc}exchange | { act: '2098002', id: id, } | — | counter &lt; 100 && activityData.vt1843 &gt; 0 && item0NeedTili + item1NeedTili &lt;= activityData.vt1843 |

### [src/activities/Farm30TongNianJiYi.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm30TongNianJiYi.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 3537 | `查看${activityName}信息`、领取VIP额外赠送的次数、`打开童年卡包${kabaoId}`、`使用[${name}]兑换[积分x${score}]`、`消耗[积分x${activityInfo.exchange_limit[exchangeLimitNameBest]}]兑换童年记忆积分礼包${giftId}` | farm_tongnianjiyi、farm_tongnianjiyi_exchange | {!nc}query、{!nc}exchange |
| 模块入口 @ 9278（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、time、timestamp、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 3537 | `查看${activityName}信息` | {!nc}query | { act: '2036001' } | retryCount: 3 | — |
| activityLogic @ 3537 | 领取VIP额外赠送的次数 | {!nc}exchange | { act: '2036005', id: '2', } | — | timestamp() &lt; player.farm_vip_expired && !time.isToday(activityData.vip_draw_ts) |
| activityLogic @ 3537 | `打开童年卡包${kabaoId}` | {!nc}exchange | { act: '2036002', id: kabaoId, } | — | counter &lt; 100 |
| activityLogic @ 3537 | `使用[${name}]兑换[积分x${score}]` | {!nc}exchange | { act: '2036003', id: id, type: type, } | — | counter &lt; 100 |
| activityLogic @ 3537 | `消耗[积分x${activityInfo.exchange_limit[exchangeLimitNameBest]}]兑换童年记忆积分礼包${giftId}` | {!nc}exchange | { act: '2036004', id: giftId, } | — | counter &lt; 100 |

### [src/activities/Farm30VipDayGift.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm30VipDayGift.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1023 | `查看${activityName}信息` | farm_vipdaygift | {!nc}query |
| doGetVipGift @ 2081 | `领取第${names[id]}个VIP每日礼包` | — | {!nc}exchange |
| 模块入口 @ 3132（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、timestamp、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1023 | `查看${activityName}信息` | {!nc}query | { act: '2273001' } | retryCount: 3 | — |
| doGetVipGift @ 2081 | `领取第${names[id]}个VIP每日礼包` | {!nc}exchange | { act: '2273002', id: id, } | — | — |

### [src/activities/Farm30VipGift.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm30VipGift.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1584 | `查看${activityName}信息`、领取VIP惊喜礼包、领取VIP开通礼包 | farm_vipgift | {!nc}query、{!nc}exchange |
| 模块入口 @ 3586（字节码） | — | — | — |

从 Shark 宿主导入 cache、logger、player、timestamp、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1584 | `查看${activityName}信息` | {!nc}query | { act: '2154001' } | retryCount: 3 | — |
| activityLogic @ 1584 | 领取VIP惊喜礼包 | {!nc}exchange | { act: '2154002', id: '1', } | — | !activityData.vipgift |
| activityLogic @ 1584 | 领取VIP开通礼包 | {!nc}exchange | { act: '2154002', id: '2', } | — | activityData.isopen && !activityData.openvipgift |

### [src/activities/Farm30WeiDuanGift.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm30WeiDuanGift.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1009 | `查看${activityName}信息`、领取农场新微端周礼包 | farm_weiduan_week_gift | {!nc}query、{!nc}exchange |
| 模块入口 @ 2020（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1009 | `查看${activityName}信息` | {!nc}query | { act: '2235001' } | retryCount: 3, options: { successEcodes: [0, -10], } | — |
| activityLogic @ 1009 | 领取农场新微端周礼包 | {!nc}exchange | { act: '2235002', id: '2', } | — | !activityData.l_week_gift |

### [src/activities/Farm30XianHuangDianJiang.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm30XianHuangDianJiang.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 2477 | `查看${activityName}信息`、仙皇点将中抽奖一次、`兑换一个仙皇点将礼包${maxGiftId}` | farm_xianhuangdianjiang、farm_xianhuangdianjiang_bet、farm_xianhuangdianjiang_exchange | {!nc}query、{!nc}exchange |
| 模块入口 @ 6397（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 2477 | `查看${activityName}信息` | {!nc}query | { act: '2054001' } | retryCount: 3 | — |
| activityLogic @ 2477 | 仙皇点将中抽奖一次 | {!nc}exchange | { act: '2054002', ci: 1, } | — | player.rule.farm_xianhuangdianjiang_bet && counter &lt; 100 |
| activityLogic @ 2477 | `兑换一个仙皇点将礼包${maxGiftId}` | {!nc}exchange | { act: '2054003', id: maxGiftId, } | — | counter &lt; 100 |

### [src/activities/Farm30XinCunHongBao.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm30XinCunHongBao.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 2048 | `查看${activityName}信息`、领取农场新春VIP红包、`兑换一个农场新春礼包${maxGiftId}` | farm_xincunhongbao、farm_xincunhongbao_exchange | {!nc}query、{!nc}exchange |
| 模块入口 @ 4946（字节码） | — | — | — |

从 Shark 宿主导入 cache、logger、player、timestamp、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 2048 | `查看${activityName}信息` | {!nc}query | { act: '2228001' } | retryCount: 3 | — |
| activityLogic @ 2048 | 领取农场新春VIP红包 | {!nc}exchange | { act: '2228003', } | — | timestamp() &lt; player.farm_vip_expired && !cache.get('farm_xincunhongbao_today_get') |
| activityLogic @ 2048 | `兑换一个农场新春礼包${maxGiftId}` | {!nc}exchange | { act: '2228004', id: maxGiftId, } | — | counter &lt; 100 |

### [src/activities/Farm30XinXiangShiCheng.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm30XinXiangShiCheng.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 2352 | `查看${activityName}信息`、抽取一次、`领取累计礼包${activityData.curaward + 1}`、`消耗[积分x${exchangeLimitNameBest.jf}]兑换礼包${exchangeLimitNameBest.name}` | farm_xinxiangshicheng、farm_xinxiangshicheng_exchange | {!nc}query、{!nc}exchange |
| 模块入口 @ 6208（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 2352 | `查看${activityName}信息` | {!nc}query | {act: '2294001'} | retryCount: 3 | — |
| activityLogic @ 2352 | 抽取一次 | {!nc}exchange | { act: '2294002', num: 1, } | — | counter &lt; 100 |
| activityLogic @ 2352 | `领取累计礼包${activityData.curaward + 1}` | {!nc}exchange | { act: '2294005' } | — | activityData.curaward &lt; Math.floor(activityData.totalcount / 20) |
| activityLogic @ 2352 | `消耗[积分x${exchangeLimitNameBest.jf}]兑换礼包${exchangeLimitNameBest.name}` | {!nc}exchange | { act: '2294003', id: exchangeLimitNameBest.id, } | — | counter &lt; 100 |

### [src/activities/Farm30YellowGift.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm30YellowGift.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 832 | 领取农场黄钻礼包 | farm_yellow_gift | {!ncf}cgi_farm_getpackage |
| 模块入口 @ 1576（字节码） | — | — | — |

从 Shark 宿主导入 cache、logger、player。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 832 | 领取农场黄钻礼包 | {!ncf}cgi_farm_getpackage | { pays: '0' } | — | — |

### [src/activities/Farm30YueDuLiBao.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm30YueDuLiBao.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1007 | `查看${activityName}信息`、领取农场月度礼包 | farm_yuedulibao | {!nc}query、{!nc}exchange |
| 模块入口 @ 1929（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1007 | `查看${activityName}信息` | {!nc}query | { act: '2241001' } | retryCount: 3 | — |
| activityLogic @ 1007 | 领取农场月度礼包 | {!nc}exchange | { act: '2241002', } | — | !activityData.l_gift |

### [src/activities/Farm30ZhaoCaiMao.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm30ZhaoCaiMao.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1591 | `查看${activityName}信息`、查看农场晶钻数量信息、`农场消耗[晶钻x${needJinZuan}]招财一次` | farm_zhaocaimao | {!nc}query、{!nc}cgi_farm_index、{!nc}exchange |
| 模块入口 @ 3371（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、timestamp、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1591 | `查看${activityName}信息` | {!nc}query | { act: '2109001' } | retryCount: 3 | — |
| activityLogic @ 1591 | 查看农场晶钻数量信息 | {!nc}cgi_farm_index | — | query: { mod: 'user', act: 'run', wd: '0', }, retryCount: 3 | — |
| activityLogic @ 1591 | `农场消耗[晶钻x${needJinZuan}]招财一次` | {!nc}exchange | { act: '2109002', } | — | counter &lt; 100 |

### [src/activities/Farm30ZhouKouLing.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm30ZhouKouLing.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 2470 | 获取农牧场公告列表、获取农牧场公告内容、`使用周口令: ${weekCommand}` | farm_zhoukouling | https://qqnc.qq.com、link、{!nc}cgi_multipkg |
| 模块入口 @ 5040（字节码） | — | — | — |

从 Shark 宿主导入 cache、delay、http、logger、player。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 2470 | 获取农牧场公告列表 | https://qqnc.qq.com | — | responseType: 'text' | — |
| activityLogic @ 2470 | 获取农牧场公告内容 | link | — | responseType: 'text' | — |
| activityLogic @ 2470 | `使用周口令: ${weekCommand}` | {!nc}cgi_multipkg | { act: 'ex', key: weekCommand, } | — | — |

### [src/activities/Farm30ZhouYiFanPai.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm30ZhouYiFanPai.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1051 | `查看${activityName}信息`、`${activityName}翻${activityData.limit+1}张牌` | farm_zhouyifanpai | {!nc}act_ios_monday |
| 模块入口 @ 2215（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、time。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1051 | `查看${activityName}信息` | {!nc}act_ios_monday | { act: 'index', appid: '353', platform: 13, version: player.version } | retryCount: 3 | — |
| activityLogic @ 1051 | `${activityName}翻${activityData.limit+1}张牌` | {!nc}act_ios_monday | { act: 'get', id: `${activityData.limit+1}`, appid: '353', platform: 13, version: player.version } | — | !activityData.limit &gt;= 2 |

### [src/activities/Farm7QianDao.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/Farm7QianDao.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1216 | `查看${activityName}信息`、领取七日签到奖励 | farm_sevenqiandao | {!nc}query、{!nc}exchange |
| 模块入口 @ 2659（字节码） | — | — | — |

从 Shark 宿主导入 cache、logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1216 | `查看${activityName}信息` | {!nc}query | { act: '2318001', appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | — |
| activityLogic @ 1216 | 领取七日签到奖励 | {!nc}exchange | { act: '2318002', id: activityData.day, appid: '353', platform: player.platform, version: player.version, } | — | !cache.get('farm_sevenqiandao_' + activityData.day) |

### [src/activities/FarmBackGift.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/FarmBackGift.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1043 | `查看${activityName}信息`、`领取${activityName}礼包` | farm_backgift | {!nc}query、{!nc}exchange |
| 模块入口 @ 1968（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1043 | `查看${activityName}信息` | {!nc}query | { act: '2292001' } | retryCount: 3 | — |
| activityLogic @ 1043 | `领取${activityName}礼包` | {!nc}exchange | { act: '2292002' } | retryCount: 3 | activityData.rewardst != 1 |

### [src/activities/FarmFriend.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/FarmFriend.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 2333 | `查看${activityName}信息`、`${activityName}领取今日礼包`、`${activityName}邀请更多人`、`领取${activityName}${value.taskName}` | farm_friend、farm_friend_no | {!nc}cgi_farm_friend |
| 模块入口 @ 5986（字节码） | — | — | — |

从 Shark 宿主导入 cache、delay、logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 2333 | `查看${activityName}信息` | {!nc}cgi_farm_friend | { act: 'fcbindex', appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | — |
| activityLogic @ 2333 | `${activityName}领取今日礼包` | {!nc}cgi_farm_friend | { act: 'fcbdaygift', appid: '353', platform: player.platform, version: player.version, } | — | !cache.get('farm_friend') |
| activityLogic @ 2333 | `${activityName}邀请更多人` | {!nc}cgi_farm_friend | { act: 'fcbshare', appid: '353', platform: player.platform, version: player.version, } | — | — |
| activityLogic @ 2333 | `领取${activityName}${value.taskName}` | {!nc}cgi_farm_friend | { act: 'fcbscoregift', id: Number(key) - 1, appid: '353', platform: player.platform, version: player.version, } | — | activityData.bit == 0 \|\| !activityData.bit.toString(2).split('').reverse()[i - 1] \|\| (activityData.bit.toString(2).split('').reverse()[i - 1] && activityData.bit.toString(2).split('').reverse()[i - 1] == '0') |

### [src/activities/FarmJingZuanMiJing.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/FarmJingZuanMiJing.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1162 | `查看${activityName}信息`、采集气韵 | farm_jingzuanmijing、farm_jingzuanmijing_exchange | {!nc}query、{!nc}exchange |
| 模块入口 @ 2331（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1162 | `查看${activityName}信息` | {!nc}query | { act: '2403001', appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | — |
| activityLogic @ 1162 | 采集气韵 | {!nc}exchange | { act: '2403002', appid: '353', platform: player.platform, version: player.version, } | — | — |

### [src/activities/FarmLingShi.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/FarmLingShi.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1067 | `查看${activityName}信息`、`领取${activityName}` | farm_lingshi | {!nc}query、{!nc}exchange |
| 模块入口 @ 2116（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1067 | `查看${activityName}信息` | {!nc}query | { act: '2237001', appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | — |
| activityLogic @ 1067 | `领取${activityName}` | {!nc}exchange | { act: '2237002', appid: '353', id: 1, platform: player.platform, version: player.version, } | — | !activityData.l_gift |

### [src/activities/FarmMuGuang.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/FarmMuGuang.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 3373 | `查看${activityName}信息`、`领取${activityName}-任务${String(task.taskid).slice(-2)}奖励`、`查看${activityName}功德商店`、`${activityName}功德商店兑换[${id}](${cnt + 1}/${limit})`、`查看${activityName}神仙典籍`、`${activityName}解锁图鉴[${k + 1}]`、`查看${activityName}商城信息`、`${activityName}商城零元购` | farm_muguang、farm_muguang_gongde、farm_muguang_dianji、farm_muguang_exchange | {!nc}query、{!nc}exchange |
| 模块入口 @ 10082（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、time、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 3373 | `查看${activityName}信息` | {!nc}query | { act: '2404001', appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | i &lt; 2 |
| activityLogic @ 3373 | `领取${activityName}-任务${String(task.taskid).slice(-2)}奖励` | {!nc}exchange | { act: '2404002', appid: '353', id: task.taskid, platform: player.platform, version: player.version, } | — | i &lt; 2 && task.flag == 0 && !activityData.l_gift |
| activityLogic @ 3373 | `查看${activityName}功德商店` | {!nc}query | { act: '2405001', appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | player.rule.farm_muguang_gongde |
| activityLogic @ 3373 | `${activityName}功德商店兑换[${id}](${cnt + 1}/${limit})` | {!nc}exchange | { act: '2405002', appid: '353', id: 3000 + Number(id), num: 1, platform: player.platform, version: player.version, } | — | player.rule.farm_muguang_gongde && gdData.ecode == 0 && isLastDay && time.getHours() &gt;= 20 && vt &gt;= price && cnt &lt; limit |
| activityLogic @ 3373 | `查看${activityName}神仙典籍` | {!nc}query | { act: '2407001', appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | player.rule.farm_muguang_dianji |
| activityLogic @ 3373 | `${activityName}解锁图鉴[${k + 1}]` | {!nc}exchange | { act: '2407002', appid: '353', id: k + 1, platform: player.platform, version: player.version, } | — | player.rule.farm_muguang_dianji && djData.ecode == 0 && djData.flag && djData.flag.length &gt;= 1 && k &lt; 5 && djData['vt' + vts[k]] && (djData.flag[0] & (1 &lt;&lt; k)) == 0 |
| activityLogic @ 3373 | `查看${activityName}商城信息` | {!nc}query | { act: '2406001', id: 4, appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | — |
| activityLogic @ 3373 | `${activityName}商城零元购` | {!nc}exchange | { act: '2406002', appid: '353', id: 4001, num: 1, platform: player.platform, version: player.version, } | — | activityScData.limit1 == 0 |

### [src/activities/FarmPartConversion.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/FarmPartConversion.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| selectedToolNames @ 2254 | — | — | — |
| 回调 #0 @ 2476 | — | — | — |
| nameMatched @ 2557 | — | — | — |
| parseHour @ 2816 | — | — | — |
| parseOrder @ 3448 | — | — | — |
| 回调 #0 @ 4089 | — | — | — |
| 回调 #0 @ 4234 | — | — | — |
| 回调 #0 @ 4366 | — | — | — |
| 回调 #0 @ 4438 | — | — | — |
| 回调 #0 @ 4520 | — | — | — |
| 回调 #0 @ 4718 | — | — | — |
| 回调 #0 @ 4792 | — | — | — |
| activityLogic @ 5760 | — | app_farm_partConversion、app_farm_partConversion_exTime | — |
| processConverter @ 9286 | `${activityName}[${def.name}]查看数据` | — | {!nc}cgi_common_activity |
| 回调 #0 @ 11106 | — | — | — |
| 回调 #0 @ 11176 | — | — | — |
| convertScoreByNeed @ 11684 | — | — | — |
| changeScore @ 13504 | `${activityName}[${cname}]使用${name}x${num}兑换${score}积分` | — | {!nc}cgi_common_activity |
| echangeItem @ 14797 | `${activityName}[${cname}]使用${score}积分兑换${name}x${num}` | — | {!nc}cgi_common_activity |
| 模块入口 @ 15629（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、utils、cache。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| processConverter @ 9286 | `${activityName}[${def.name}]查看数据` | {!nc}cgi_common_activity | { act: 'ckdhb_exindex', appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | — |
| changeScore @ 13504 | `${activityName}[${cname}]使用${name}x${num}兑换${score}积分` | {!nc}cgi_common_activity | { act: 'ckdhb_convert', index: index, num: num, appid: '353', platform: player.platform, version: player.version, } | — | — |
| echangeItem @ 14797 | `${activityName}[${cname}]使用${score}积分兑换${name}x${num}` | {!nc}cgi_common_activity | { act: 'ckdhb_ex', id: id, num: num, appid: '353', platform: player.platform, version: player.version, } | — | — |

### [src/activities/FarmSpring.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/FarmSpring.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| exchange @ 898 | 领取春节礼包奖励 | — | {!nc}exchange |
| exchange @ 1898 | 领取春节礼包奖励 | — | {!nc}exchange |
| activityLogic @ 2817 | `查看${activityName}信息`、领取春节礼包奖励 | farm_spring | {!nc}query、{!nc}exchange |
| 模块入口 @ 4275（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| exchange @ 898 | 领取春节礼包奖励 | {!nc}exchange | { act: '2293002', id: id, appid: '353', platform: player.platform, version: player.version, } | — | — |
| activityLogic @ 2817 | `查看${activityName}信息` | {!nc}query | { act: '2293001', appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | — |

### [src/activities/FarmWuHuaMiXin.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/FarmWuHuaMiXin.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| setFirstVtValue @ 1501 | — | — | — |
| getVtValueFromObj @ 1794 | — | — | — |
| activityLogic @ 3791 | `查看${activityName}信息`、`${activityName}领取每日登陆汤圆`、`${activityName}领取每日任意充值汤圆`、`${activityName}复制每日分享`、`${activityName}领取每日分享汤圆`、`${activityName}翻牌一次` | farm_wuhuamixin、farm_wuhuamixin_exchange | {!nc}query、{!nc}exchange |
| generateDrawableIds @ 9849 | — | — | — |
| parseDrawnRows @ 11805 | — | — | — |
| nextFloor @ 12784 | `${activityName}进入下一层`、`查看${activityName}信息` | — | {!nc}exchange、{!nc}query |
| getCategory @ 13673 | — | — | — |
| 模块入口 @ 13794（字节码） | — | — | — |

从 Shark 宿主导入 cache、delay、logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 3791 | `查看${activityName}信息` | {!nc}query | { act: '2401001', appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | — |
| activityLogic @ 3791 | `${activityName}领取每日登陆汤圆` | {!nc}exchange | { act: '2401006', id: 1, appid: '353', platform: player.platform, version: player.version, } | — | !cache.get('farm_wuhuamixin_1') |
| activityLogic @ 3791 | `${activityName}领取每日任意充值汤圆` | {!nc}exchange | { act: '2401006', appid: '353', id: 2, platform: player.platform, version: player.version, uIdx: player.uid, uinY: player.uin, } | — | !cache.get('farm_wuhuamixin_2') |
| activityLogic @ 3791 | `${activityName}复制每日分享` | {!nc}exchange | { act: '2401005', appid: '353', platform: player.platform, version: player.version, } | — | !cache.get('farm_wuhuamixin_3') |
| activityLogic @ 3791 | `${activityName}领取每日分享汤圆` | {!nc}exchange | { act: '2401006', appid: '353', id: 3, platform: player.platform, version: player.version, uIdx: player.uid, uinY: player.uin, } | — | !cache.get('farm_wuhuamixin_3') && exchangeResult.ecode === 0 |
| activityLogic @ 3791 | `${activityName}翻牌一次` | {!nc}exchange | { act: '2401002', id: drawList[i], appid: '353', platform: player.platform, version: player.version, } | — | vtKey && activityData[vtKey] &gt; 0 && activityData[vtKey] &gt; 0 |
| nextFloor @ 12784 | `${activityName}进入下一层` | {!nc}exchange | { act: '2401003', appid: '353', platform: player.platform, version: player.version, } | — | — |
| nextFloor @ 12784 | `查看${activityName}信息` | {!nc}query | { act: '2401001', appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | nextFloorResult.ecode == 0 |

### [src/activities/FarmYanLingChouKa.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/FarmYanLingChouKa.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 1561 | — | — | — |
| 回调 #0 @ 1672 | — | — | — |
| activityLogic @ 4586 | `查看${activityName}信息`、`${activityName}免费抽取一次`、`${activityName}抽取一次`、`查看${activityName}折扣礼包信息`、`${activityName}零元购封神气韵`、`查看${activityName}兑换信息`、`${activityName}500气韵兑换唤灵符·源x5`、`${activityName}领取累积抽奖${key}次奖励`、`${activityName}查看任务`、`${activityName}领取任务${String(task.taskid).slice(-2)}奖励`、`${activityName}领取累计任务${task}奖励` | farm_yanlingchouka、farm_yanlingchouka_free、farm_yanlingchouka_exchange | {!nc}query、{!nc}exchange |
| 模块入口 @ 12991（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 4586 | `查看${activityName}信息` | {!nc}query | { act: '2314001', appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | — |
| activityLogic @ 4586 | `${activityName}免费抽取一次` | {!nc}exchange | { act: '2314002', num: 0, appid: '353', platform: player.platform, version: player.version, } | — | activityData.free && activityData.free &gt; 0 |
| activityLogic @ 4586 | `${activityName}抽取一次` | {!nc}exchange | { act: '2314002', num: 1, appid: '353', platform: player.platform, version: player.version, } | — | activityData.vt11101 &gt; 0 && !player.rule.farm_yanlingchouka_free && activityData.vt11101 &gt; 0 |
| activityLogic @ 4586 | `查看${activityName}折扣礼包信息` | {!nc}query | { act: '2400001', appid: '353', id: 2, platform: player.platform, version: player.version, } | retryCount: 3 | — |
| activityLogic @ 4586 | `${activityName}零元购封神气韵` | {!nc}exchange | { act: '2400002', num: 1, id: 2001, appid: '353', platform: player.platform, version: player.version, } | — | activityData_zk.limit1 === 0 |
| activityLogic @ 4586 | `查看${activityName}兑换信息` | {!nc}query | { act: '2316001', id: 1, appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | player.rule.farm_yanlingchouka_exchange && activityData.vt10009 &gt;= 500 |
| activityLogic @ 4586 | `${activityName}500气韵兑换唤灵符·源x5` | {!nc}exchange | { act: '2316002', appid: '353', id: 1003, num: 1, platform: player.platform, version: player.version, } | — | player.rule.farm_yanlingchouka_exchange && activityData.vt10009 &gt;= 500 && activityData_dh.limit3 === 0 |
| activityLogic @ 4586 | `${activityName}领取累积抽奖${key}次奖励` | {!nc}exchange | { act: '2314003', id: i, appid: '353', platform: player.platform, version: player.version, } | — | activityData.tFlag == 0 \|\| !activityData.tFlag.toString(2).split('').reverse()[i - 1] \|\| (activityData.tFlag.toString(2).split('').reverse()[i - 1] && activityData.tFlag.toString(2).split('').reverse()[i - 1] == '0') |
| activityLogic @ 4586 | `${activityName}查看任务` | {!nc}query | { act: '2315001', appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | — |
| activityLogic @ 4586 | `${activityName}领取任务${String(task.taskid).slice(-2)}奖励` | {!nc}exchange | { act: '2315002', id: task.taskid, appid: '353', platform: player.platform, version: player.version, } | — | task.flag == 0 && flagList.some(item =&gt; item.taskid === task.taskid && item.value &lt;= task.value) |
| activityLogic @ 4586 | `${activityName}领取累计任务${task}奖励` | {!nc}exchange | { act: '2315003', id: 23150180 + i, appid: '353', platform: player.platform, version: player.version, } | — | num &gt;= task && (activityData_rw.rflag == 0 \|\| !(activityData_rw.rflag.toString().split('').reverse()[i]) \|\| (activityData_rw.rflag.toString().split('').reverse()[i] && activityData_rw.rflag.toString().split('').reverse()[i] == '0')) |

### [src/activities/FarmYanLingSign.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/FarmYanLingSign.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1894 | `查看${activityName}信息`、`${activityName}领取今日礼包`、`${activityName}领取至臻礼包`、`${activityName}领取第${ts[i]}级贵族礼包` | farm_yanling | {!nc}query、{!nc}exchange |
| 模块入口 @ 4817（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1894 | `查看${activityName}信息` | {!nc}query | { act: '2416001', appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | — |
| activityLogic @ 1894 | `${activityName}领取今日礼包` | {!nc}exchange | { act: '2416003', appid: '353', platform: player.platform, version: player.version, } | — | i &lt; activityData.sign && i &lt; 7 |
| activityLogic @ 1894 | `${activityName}领取至臻礼包` | {!nc}exchange | { act: '2416002', appid: '353', platform: player.platform, version: player.version, } | — | activityData.mvip2 &gt; 0 && activityData.sflag == 0 |
| activityLogic @ 1894 | `${activityName}领取第${ts[i]}级贵族礼包` | {!nc}exchange | { act: '2416004', appid: '353', platform: player.platform, version: player.version, id: i + 1 } | — | i &lt; activityData.sign && i &lt; ts.length && activityData.mvip &gt;= ts[i] && (activityData.vflag & (1 &lt;&lt; i)) === 0 |

### [src/activities/MineActivitymineunearth.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/MineActivitymineunearth.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 974 | — | — | — |
| activityLogic @ 1834 | `查看${activityName}信息`、`${activityName}分享`、`${activityName}查看随机包裹`、`${activityName}开启矿山随机箱x${find.num}` | app_farm_activitymineunearth、app_farm_activitymineunearthChange | {!nc}cgi_common_activity、{!nc}cgi_multipkg |
| 模块入口 @ 4424（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1834 | `查看${activityName}信息` | {!nc}cgi_common_activity | { act: 'ckdhb_index' } | retryCount: 3 | — |
| activityLogic @ 1834 | `${activityName}分享` | {!nc}cgi_common_activity | { act: 'ckdhb_share' } | — | activityData.bj == 0 |
| activityLogic @ 1834 | `${activityName}查看随机包裹` | {!nc}cgi_multipkg | { act: 'index', showtype: 1, platform: player.platform, version: player.version, uIdx: player.uid, uinY: player.uin } | — | player.rule.app_farm_activitymineunearthChange |
| activityLogic @ 1834 | `${activityName}开启矿山随机箱x${find.num}` | {!nc}cgi_multipkg | { act: 'use', itemid: find.id, num: find.num, platform: player.platform, version: player.version, uIdx: player.uid, uinY: player.uin } | — | player.rule.app_farm_activitymineunearthChange && activityInfo.rewardIcon1 && find |

### [src/activities/MineBaoShiChouJiang.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/MineBaoShiChouJiang.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| fetchIndex @ 1536 | `查看${activityName}信息` | — | {!nc}act_ios_bs |
| fetchBaoshi @ 1991 | `获取${activityName}宝石余额` | — | {!nc}cgi_ios_mine |
| exchangeOne @ 2659 | `${activityName}兑换-礼品${gid}` | — | {!nc}act_ios_bs |
| activityLogic @ 5604 | `${activityName}抽奖-${i}` | kaikaile_enable、kaikaile_method、kaikaile_open_count、kaikaile_reserve_baoshi、kaikaile_ticket_target、kaikaile_exchange_list、kaikaile_the_last_day | {!nc}act_ios_bs |
| 模块入口 @ 11219（字节码） | — | — | — |

从 Shark 宿主导入 delay、logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| fetchIndex @ 1536 | `查看${activityName}信息` | {!nc}act_ios_bs | { act: 'index', version: player.version, platform: player.platform, appid: 353 } | retryCount: 3 | — |
| fetchBaoshi @ 1991 | `获取${activityName}宝石余额` | {!nc}cgi_ios_mine | { act: 'index' } | retryCount: 3 | — |
| exchangeOne @ 2659 | `${activityName}兑换-礼品${gid}` | {!nc}act_ios_bs | { act: 'ex', id: gid, version: player.version, platform: player.platform } | retryCount: 3 | — |
| activityLogic @ 5604 | `${activityName}抽奖-${i}` | {!nc}act_ios_bs | { act: 'rand', id: poolId, count: drawMode, version: player.version, platform: player.platform } | retryCount: 3 | needDraw &gt;= drawMode && i &lt;= needDraw |

### [src/activities/MineCaiBi.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/MineCaiBi.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1408 | `查看${activityName}信息`、`兑换幸运彩币礼包${idx+1}` | app_farm_caibi | {!nc}act_ios_xyb |
| 模块入口 @ 3315（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1408 | `查看${activityName}信息` | {!nc}act_ios_xyb | {act: 'index'} | retryCount: 3 | — |
| activityLogic @ 1408 | `兑换幸运彩币礼包${idx+1}` | {!nc}act_ios_xyb | { act: 'ex', id: idx+1, } | retryCount: 3 | idx &gt;= 0 && activityData.ex1 &gt;= item1Count && activityData.ex2 &gt;= item2Count && activityData.ex3 &gt;= item3Count |

### [src/activities/MineKaoGuShiDai.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/MineKaoGuShiDai.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1361 | `查看${activityName}信息`、`兑换${info.name}礼包` | app_farm_kaogushidai | {!nc}act_ios_kgsd |
| 模块入口 @ 3134（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1361 | `查看${activityName}信息` | {!nc}act_ios_kgsd | {act: 'index'} | retryCount: 3 | — |
| activityLogic @ 1361 | `兑换${info.name}礼包` | {!nc}act_ios_kgsd | { act: 'ex', id: i, } | retryCount: 3 | i &lt; 4 && activityData.ex1 &gt;= info.ex1 && activityData.ex2 &gt;= info.ex2 && activityData.ex3 &gt;= info.ex3 |

### [src/activities/MineTangGuo.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/MineTangGuo.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1413 | `查看${activityName}信息`、`兑换矿工糖果礼包${idx+1}` | app_farm_tangguo | {!nc}act_ios_kgtg |
| 模块入口 @ 3325（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1413 | `查看${activityName}信息` | {!nc}act_ios_kgtg | {act: 'index'} | retryCount: 3 | — |
| activityLogic @ 1413 | `兑换矿工糖果礼包${idx+1}` | {!nc}act_ios_kgtg | { act: 'ex', id: idx+1, } | retryCount: 3 | idx &gt;= 0 && activityData.ex1 &gt;= item1Count && activityData.ex2 &gt;= item2Count && activityData.ex3 &gt;= item3Count |

### [src/activities/PastureBaoHuHuanJing.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureBaoHuHuanJing.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 2240 | `查看${activityName}信息`、牧场保护环境领取每日赠送的企鹅、牧场保护环境兑换一个夹子、牧场保护环境收拾垃圾一次、`牧场保护环境兑换礼包${giftId}` | pasture_baohuhuanjing、pasture_baohuhuanjing_exchange | {!nc}query、{!nc}exchange |
| 模块入口 @ 5480（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、time、timestamp、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 2240 | `查看${activityName}信息` | {!nc}query | { act: '2094001' } | retryCount: 3 | — |
| activityLogic @ 2240 | 牧场保护环境领取每日赠送的企鹅 | {!nc}exchange | { act: '2094002' } | — | !time.isToday(activityData.l_draw_ts) |
| activityLogic @ 2240 | 牧场保护环境兑换一个夹子 | {!nc}exchange | { act: '2094003' } | — | activityData.l_times &lt; maxTimes && activityData.rep &gt;= 5 |
| activityLogic @ 2240 | 牧场保护环境收拾垃圾一次 | {!nc}exchange | { act: '2094004', id: 1 } | — | activityData.vt1310 &gt; 0 |
| activityLogic @ 2240 | `牧场保护环境兑换礼包${giftId}` | {!nc}exchange | { act: '2094006', id: giftId } | — | counter &lt; 100 |

### [src/activities/PastureBingXueDiaoYu.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureBingXueDiaoYu.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 1364 | — | — | — |
| 回调 #0 @ 1438 | — | — | — |
| 回调 #0 @ 1504 | — | — | — |
| 回调 #0 @ 1570 | — | — | — |
| activityLogic @ 3257 | `查看${activityName}信息`、使用一个鱼饵垂钓一次、`领取冰雪钓鱼累计礼包${giftId}`、`兑换一个冰雪钓鱼${giftInfo?.desc}` | pasture_bingxuediaoyu、pasture_bingxuediaoyu_exchange | {!nc}query、{!nc}exchange |
| 模块入口 @ 7748（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 3257 | `查看${activityName}信息` | {!nc}query | { act: '2186001' } | retryCount: 3 | — |
| activityLogic @ 3257 | 使用一个鱼饵垂钓一次 | {!nc}exchange | { act: '2186002' } | — | activityData.vt1961 &gt; 0 |
| activityLogic @ 3257 | `领取冰雪钓鱼累计礼包${giftId}` | {!nc}exchange | { act: '2186004', id: giftId } | — | giftId &lt;= 5 |
| activityLogic @ 3257 | `兑换一个冰雪钓鱼${giftInfo?.desc}` | {!nc}exchange | { act: '2186003', id: giftId } | — | counter &lt; 100 |

### [src/activities/PastureBuChangGift.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureBuChangGift.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1006 | `查看${activityName}信息`、领取牧场全民礼包 | pasture_buchanggift | {!nc}query、{!nc}exchange |
| 模块入口 @ 2056（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1006 | `查看${activityName}信息` | {!nc}query | { act: '2206001' } | retryCount: 3 | — |
| activityLogic @ 1006 | 领取牧场全民礼包 | {!nc}exchange | { act: '2206002' } | — | !activityData.l_limit |

### [src/activities/PastureChristmasLuckGift.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureChristmasLuckGift.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 3373 | `查看${activityName}信息`、VIP领取、`领取${successThresholds[i] &lt; successThresholds[successThresholds.length - 1] ? "连对" + successThresholds[i] : "闯关"}奖励`、`${activityName}进入下一轮`、`${activityName}开始游戏`、`${activityName}进行选择`、使用闯关卡、`领取积分兑换礼包${item}` | pasture_christmas_luck_gift、pasture_christmas_luck_gift_exchange | {!nc}query、{!nc}exchange |
| 模块入口 @ 10545（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、timestamp、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 3373 | `查看${activityName}信息` | {!nc}query | { act: 2080001 } | retryCount: 3 | — |
| activityLogic @ 3373 | VIP领取 | {!nc}exchange | { act: 2080005 } | retryCount: 3 | player.pasture_vip_expired &gt; timestamp() |
| activityLogic @ 3373 | `查看${activityName}信息` | {!nc}query | { act: 2080001 } | retryCount: 3 | player.pasture_vip_expired &gt; timestamp() && vipResult.ecode === 0 |
| activityLogic @ 3373 | `领取${successThresholds[i] &lt; successThresholds[successThresholds.length - 1] ? "连对" + successThresholds[i] : "闯关"}奖励` | {!nc}exchange | { act: 2080003, id: i + 1 } | — | activityData.vt1022 &gt; 0 && activityData.l_fail !== 0 \|\| activityData.l_times &gt;= successThresholds[successThresholds.length - 1] && i &lt; successThresholds.length && activityData.l_times &gt;= successThresholds[i] |
| activityLogic @ 3373 | `${activityName}进入下一轮` | {!nc}exchange | { act: 2080002, id: 3 } | retryCount: 3 | activityData.vt1022 &gt; 0 && activityData.l_fail !== 0 \|\| activityData.l_times &gt;= successThresholds[successThresholds.length - 1] |
| activityLogic @ 3373 | `查看${activityName}信息` | {!nc}query | { act: 2080001 } | — | activityData.vt1022 &gt; 0 && activityData.l_fail !== 0 \|\| activityData.l_times &gt;= successThresholds[successThresholds.length - 1] && nextRoundResult.ecode === 0 |
| activityLogic @ 3373 | `${activityName}开始游戏` | {!nc}exchange | { act: 2080002, id: 0 } | — | activityData.vt1022 &gt; 0 && activityData.l_status === 0 |
| activityLogic @ 3373 | `${activityName}进行选择` | {!nc}exchange | { act: 2080002, id: 1 } | — | activityData.vt1022 &gt; 0 |
| activityLogic @ 3373 | 使用闯关卡 | {!nc}exchange | { act: 2080002, id: 2 } | — | activityData.vt1022 &gt; 0 && chooseResult.ecode === 0 && !(chooseResult.isSucc === 1) && chooseResult.vt1023 &gt; 0 |
| activityLogic @ 3373 | `领取积分兑换礼包${item}` | {!nc}exchange | { act: 2080004, id: item } | — | i &lt;= limitNum |

### [src/activities/PastureHuaLingMiJing.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureHuaLingMiJing.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1140 | `查看${activityName}信息`、采集灵气 | farm_hualingmijing、farm_jingzuanmijing_exchange | {!nc}query、{!nc}exchange |
| 模块入口 @ 2284（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1140 | `查看${activityName}信息` | {!nc}query | { act: '3002001', appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | — |
| activityLogic @ 1140 | 采集灵气 | {!nc}exchange | { act: '3002002', appid: '353', platform: player.platform, version: player.version, } | — | — |

### [src/activities/PastureHuanLeBiaoYanJi.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureHuanLeBiaoYanJi.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1618 | `查看${activityName}信息`、`兑换欢乐表演季${activityInfo.config.exchange_info[i-1].name}` | pasture_biaoyanentrance | {!nc}query、{!nc}exchange |
| 模块入口 @ 3808（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1618 | `查看${activityName}信息` | {!nc}query | {act: '2195001'} | retryCount: 3 | — |
| activityLogic @ 1618 | `兑换欢乐表演季${activityInfo.config.exchange_info[i-1].name}` | {!nc}exchange | { act: '2195002', id: i } | — | counter &lt; 100 && i &gt;= 1 && activityData.vt2506 &gt;= gift[0] && activityData.vt2507 &gt;= gift[1] && activityData.vt2508 &gt;= gift[2] |

### [src/activities/PastureHuoYueLiBao.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureHuoYueLiBao.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 1023 | — | — | — |
| activityLogic @ 1834 | `查看${activityName}信息`、`领取牧场第[${week}]周活跃礼包${giftId}` | pasture_huoyuelibao | {!nc}query、{!nc}exchange |
| 模块入口 @ 3943（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1834 | `查看${activityName}信息` | {!nc}query | { act: '2222001' } | retryCount: 3 | — |
| activityLogic @ 1834 | `领取牧场第[${week}]周活跃礼包${giftId}` | {!nc}exchange | { act: '2222002', week: week, id: giftId } | — | week &lt;= activityData.week && giftId &lt;= 5 |

### [src/activities/PastureJingLingBaoKu.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureJingLingBaoKu.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1225 | `查看${activityName}奇幻商店信息`、免费抽取一次奇幻商店、`查看${activityName}精灵宝库信息`、免费抽取一次精灵宝库 | pasture_jinglingbaoku | {!mc}cgi_pasture_kingdoms_activity |
| 模块入口 @ 2982（字节码） | — | — | — |

从 Shark 宿主导入 logger、player。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1225 | `查看${activityName}奇幻商店信息` | {!mc}cgi_pasture_kingdoms_activity | { act: 'a22index' } | retryCount: 3 | — |
| activityLogic @ 1225 | 免费抽取一次奇幻商店 | {!mc}cgi_pasture_kingdoms_activity | { act: 'a22draw', type: 1, opt: 1 } | — | !activityData.free |
| activityLogic @ 1225 | `查看${activityName}精灵宝库信息` | {!mc}cgi_pasture_kingdoms_activity | { act: 'a17index' } | retryCount: 3 | — |
| activityLogic @ 1225 | 免费抽取一次精灵宝库 | {!mc}cgi_pasture_kingdoms_activity | { act: 'a17draw', type: 1, opt: 1 } | — | !activityData1.free |

### [src/activities/PastureJingLingMiBao.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureJingLingMiBao.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 1264 | — | — | — |
| 回调 #0 @ 1343 | — | — | — |
| activityLogic @ 2816 | `查看${activityName}信息`、牧场精灵秘宝使用魔法石一次、`使用秘宝兑换第[${giftId}]个精灵` | pasture_jinglingmibao、pasture_jinglingmibao_exchange | {!nc}query、{!nc}exchange |
| 模块入口 @ 6751（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 2816 | `查看${activityName}信息` | {!nc}query | { act: '1167001' } | retryCount: 3 | — |
| activityLogic @ 2816 | 牧场精灵秘宝使用魔法石一次 | {!nc}exchange | { act: '1167002', id: 1 } | — | activityData.vt2234 &gt; 0 |
| activityLogic @ 2816 | `使用秘宝兑换第[${giftId}]个精灵` | {!nc}exchange | { act: '1167003', id: giftId } | — | counter &lt; 100 |

### [src/activities/PastureJingLingQiYu.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureJingLingQiYu.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 1842 | — | — | — |
| 回调 #0 @ 1922 | — | — | — |
| 回调 #0 @ 2008 | — | — | — |
| activityLogic @ 4351 | `查看${activityName}信息`、`领取精灵奇遇任务${taskDesc}奖励`、精灵奇遇抽奖一次、`领取精灵奇遇累计抽奖${rewardLimits[i]}次奖励`、`兑换奇遇商店物品${goods.name}` | pasture_jing_ling_qi_yu、jing_ling_qi_yu_raffle、pasture_jing_ling_qi_yu_exchange | {!mc}cgi_pasture_kingdoms_activity |
| 模块入口 @ 11498（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 4351 | `查看${activityName}信息` | {!mc}cgi_pasture_kingdoms_activity | { act: 'a20index' } | retryCount: 3 | — |
| activityLogic @ 4351 | `领取精灵奇遇任务${taskDesc}奖励` | {!mc}cgi_pasture_kingdoms_activity | { act: 'a20drawtask', id: taskId } | — | i &lt; taskConfigs.length && allTaskDrawFlags[taskId-1] === "0" && activityData['t' + taskGroupId] &gt;= taskLimit |
| activityLogic @ 4351 | 精灵奇遇抽奖一次 | {!mc}cgi_pasture_kingdoms_activity | { act: 'a20draw', type: 1 } | retryCount: 3 | activityData.tool &gt;= 1 && player.rule.jing_ling_qi_yu_raffle |
| activityLogic @ 4351 | `领取精灵奇遇累计抽奖${rewardLimits[i]}次奖励` | {!mc}cgi_pasture_kingdoms_activity | { act: 'a20cal', type: i + 1 } | — | rewardElements && i &lt; rewardLimits.length && rewardDrawFlags[i] === "0" && activityData.total &gt;= rewardLimits[i] |
| activityLogic @ 4351 | `兑换奇遇商店物品${goods.name}` | {!mc}cgi_pasture_kingdoms_activity | { act: 'a20ex', id: goods.value } | — | await utils.isActivityLastDay(activityType, activityId) && isExchangeTime() && player.rule.pasture_jing_ling_qi_yu_exchange && goodsElements && i &lt; goodsConfigs.length && i &lt;= exchangeNum && tool &gt;= goods.price |

### [src/activities/PastureJiuGongGe.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureJiuGongGe.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1284 | 查看牧场九宫格信息、领取牧场九宫格连续签到奖励、牧场九宫格签到 | pasture_jiugongge_signin | {!mc}cgi_pasture_login_click、{!mc}cgi_pasture_signin_new |
| 模块入口 @ 3319（字节码） | — | — | — |

从 Shark 宿主导入 cache、logger、player。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1284 | 查看牧场九宫格信息 | {!mc}cgi_pasture_login_click | — | retryCount: 3 | — |
| activityLogic @ 1284 | 领取牧场九宫格连续签到奖励 | {!mc}cgi_pasture_signin_new | { v: '0', flag: '1', days: activityData.days } | — | activityData.bonus |
| activityLogic @ 1284 | 牧场九宫格签到 | {!mc}cgi_pasture_signin_new | { flag: '2', v: '0', pid: pid, yellow: yellow } | — | activityData.sign_num &lt; 2 |

### [src/activities/PastureJuBaoPeng.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureJuBaoPeng.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1341 | `查看${activityName}信息`、`使用粮票×${activityInfo.exchange[activityData.count]['need_coupon']}开启第${activityData.count + 1}聚宝盆` | pasture_jubaopeng | {!nc}query、{!nc}exchange |
| 模块入口 @ 3092（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1341 | `查看${activityName}信息` | {!nc}query | { act: '2310001' } | retryCount: 3 | — |
| activityLogic @ 1341 | `使用粮票×${activityInfo.exchange[activityData.count]['need_coupon']}开启第${activityData.count + 1}聚宝盆` | {!nc}exchange | { act: '2310002' } | — | activityInfo.exchange.length &gt; activityData.count && activityData.coupon &gt;= activityInfo.exchange[activityData.count]['need_coupon'] |

### [src/activities/PastureKouQinDeMoLi.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureKouQinDeMoLi.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 1413 | — | — | — |
| 回调 #0 @ 1501 | — | — | — |
| 回调 #0 @ 1581 | — | — | — |
| 回调 #0 @ 1661 | — | — | — |
| activityLogic @ 3398 | `查看${activityName}信息`、`使用${activityData.vt1834 &gt; 0 ? '银' : '金'}口琴吹奏一次`、`领取口琴的魔力累计礼包${giftId}`、`兑换一个口琴的魔力${giftInfo?.desc}` | pasture_kuoqindemoli、pasture_kuoqindemoli_exchange | {!nc}query、{!nc}exchange |
| 模块入口 @ 7926（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 3398 | `查看${activityName}信息` | {!nc}query | { act: '2045001' } | retryCount: 3 | — |
| activityLogic @ 3398 | `使用${activityData.vt1834 &gt; 0 ? '银' : '金'}口琴吹奏一次` | {!nc}exchange | { act: '2045002', id: activityData.vt1834 &gt; 0 ? 1 : 2 } | — | activityData.vt1834 + activityData.vt1835 &gt; 0 |
| activityLogic @ 3398 | `领取口琴的魔力累计礼包${giftId}` | {!nc}exchange | { act: '2045003', id: giftId } | — | giftId &lt;= 5 |
| activityLogic @ 3398 | `兑换一个口琴的魔力${giftInfo?.desc}` | {!nc}exchange | { act: '2045004', id: giftId } | — | counter &lt; 100 |

### [src/activities/PastureKuangHuanLi.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureKuangHuanLi.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 1111 | — | — | — |
| activityLogic @ 1960 | `查看${activityName}信息`、`领取今日${activityName}`、`领取狂欢礼累计礼包${activityName}` | pasture_kuanghuanli | {!nc}query、{!nc}exchange |
| 模块入口 @ 4374（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、time、timestamp、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1960 | `查看${activityName}信息` | {!nc}query | {act: '2151001'} | retryCount: 3 | — |
| activityLogic @ 1960 | `领取今日${activityName}` | {!nc}exchange | {act: '2151002'} | retryCount: 3 | !time.isToday(activityData.l_limit_ts) |
| activityLogic @ 1960 | `领取狂欢礼累计礼包${activityName}` | {!nc}exchange | {act: '2151004', id: giftId} | retryCount: 3 | player.farm_vip_expired &gt; timestamp() && giftId &lt;= 3 |

### [src/activities/PastureLianHuan.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureLianHuan.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 1586 | — | — | — |
| 回调 #0 @ 1666 | — | — | — |
| 回调 #0 @ 1755 | — | — | — |
| activityLogic @ 3384 | `查看${activityName}信息`、`领取联欢任务${taskId}奖励`、`领取联欢积分礼包${i + 1}`、领取联欢排行榜奖励 | pasture_lian_huan | {!mc}cgi_pasture_kingdoms_activity |
| 模块入口 @ 7877（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 3384 | `查看${activityName}信息` | {!mc}cgi_pasture_kingdoms_activity | { act: 'a15index' } | retryCount: 3 | — |
| activityLogic @ 3384 | `领取联欢任务${taskId}奖励` | {!mc}cgi_pasture_kingdoms_activity | { act: 'a15drawtask', id: taskId } | retryCount: 3 | i &lt; taskConfigs.length && allTaskDrawFlags[i] === "0" && activityData[`l_type${taskType}`] &gt;= taskLimit |
| activityLogic @ 3384 | `领取联欢积分礼包${i + 1}` | {!mc}cgi_pasture_kingdoms_activity | { act: 'a15drawcum', id: i + 1 } | retryCount: 3 | scoreElements && i &lt; scoreLimits.length && scoreDrawFlags[i] === "0" && activityData.score &gt;= scoreLimits[i] |
| activityLogic @ 3384 | 领取联欢排行榜奖励 | {!mc}cgi_pasture_kingdoms_activity | { act: 'a15rank', type: i // 根据原代码，这里可能是2 } | — | await utils.isActivityLastDay(activityType, activityId) && isExchangeTime() |

### [src/activities/PastureLiangPiaoYueKa.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureLiangPiaoYueKa.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1293 | `查看${activityName}信息`、领取粮票月卡每日粮票 | pasture_liangpiaoyueka | {!nc}query、{!nc}exchange |
| 模块入口 @ 2656（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、time、timestamp、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1293 | `查看${activityName}信息` | {!nc}query | { act: id + '001' } | retryCount: 3 | — |
| activityLogic @ 1293 | 领取粮票月卡每日粮票 | {!nc}exchange | { act: id + '002', id: 2 } | — | activityData.vt2814 &gt; 0 && !time.isToday(activityData.l_limit_ts) && activityData.l_limit &lt; 31 |

### [src/activities/PastureMonthSignin.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureMonthSignin.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1568 | 查看牧场签到信息、牧场每日签到、`领取牧场累计签到[${needSignDay}天]奖励` | pasture_month_signin | {!nc}cgi_pasture_month_signin_home、{!nc}cgi_pasture_month_signin_day、{!nc}cgi_pasture_month_signin_draw |
| 模块入口 @ 3515（字节码） | — | — | — |

从 Shark 宿主导入 cache、logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1568 | 查看牧场签到信息 | {!nc}cgi_pasture_month_signin_home | { act: '2064001' } | retryCount: 3 | — |
| activityLogic @ 1568 | 牧场每日签到 | {!nc}cgi_pasture_month_signin_day | { act: '2064002', isbu: '0' } | — | !signinData.today_signin |
| activityLogic @ 1568 | `领取牧场累计签到[${needSignDay}天]奖励` | {!nc}cgi_pasture_month_signin_draw | { act: '2064003', id: drawId.toString() } | — | drawId &lt;= 6 |

### [src/activities/PastureQiaoGuanZi.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureQiaoGuanZi.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1230 | 查看牧场敲罐子信息、免费敲一次罐子 | pasture_qiaoguanzi | {!nc}query、{!nc}exchange |
| 模块入口 @ 2525（字节码） | — | — | — |

从 Shark 宿主导入 cache、logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1230 | 查看牧场敲罐子信息 | {!nc}query | { act: '2219001' } | retryCount: 3 | — |
| activityLogic @ 1230 | 免费敲一次罐子 | {!nc}exchange | { act: '2219002', type: '1' } | — | — |

### [src/activities/PastureQinLaoMuChangZhu.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureQinLaoMuChangZhu.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1079 | `查看${activityName}信息`、一键领取勤劳牧场主所有奖励 | pasture_qinlaomuchangzhu | {!nc}query、{!nc}exchange |
| 模块入口 @ 2071（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1079 | `查看${activityName}信息` | {!nc}query | { act: '2191001' } | retryCount: 3 | — |
| activityLogic @ 1079 | 一键领取勤劳牧场主所有奖励 | {!nc}exchange | { act: '2191003', type: '1', id: '0' } | — | — |

### [src/activities/PastureQuanEFanLi.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureQuanEFanLi.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1008 | `${activityName}签到` | pasture_quanefanli | {!mc}cgi_common_activity |
| 模块入口 @ 1981（字节码） | — | — | — |

从 Shark 宿主导入 cache、logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1008 | `${activityName}签到` | {!mc}cgi_common_activity | {act: 'qeflg_signin'} | — | — |

### [src/activities/PastureSSJingLing.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureSSJingLing.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1811 | `查看${activityName}信息`、`兑换${limit[i].name}` | pasture_yuedu | {!nc}query、{!nc}exchange |
| 模块入口 @ 4116（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、time、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1811 | `查看${activityName}信息` | {!nc}query | {act: `${actId}001`} | retryCount: 3 | — |
| activityLogic @ 1811 | `兑换${limit[i].name}` | {!nc}exchange | { act: `${actId}003`, id: i + 1, } | retryCount: 3 | i &gt;= 0 && activityData.vt_1 &gt;= needNum[0] && activityData.vt_2 &gt;= needNum[1] && activityData['l_limit_libao' + (i + 1)] &lt; Number(limit[i].limitBuyTimes) |

### [src/activities/PastureShenMiDeTaoGuan.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureShenMiDeTaoGuan.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 1509 | — | — | — |
| 回调 #0 @ 1598 | — | — | — |
| 回调 #0 @ 1678 | — | — | — |
| activityLogic @ 3385 | `查看${activityName}信息`、领取牧场VIP额外赠送的免费锤子、使用锤子敲一次陶罐、`领取神秘的陶罐累计礼包${giftId}`、`兑换一个神秘的陶罐${gitNames[Number(giftId)]}` | pasture_shenmitaoguan、pasture_shenmitaoguan_exchange | {!nc}query、{!nc}exchange |
| 模块入口 @ 8027（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、time、timestamp、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 3385 | `查看${activityName}信息` | {!nc}query | { act: '2138001' } | retryCount: 3 | — |
| activityLogic @ 3385 | 领取牧场VIP额外赠送的免费锤子 | {!nc}exchange | { act: '2138004', id: 2 } | — | (player.pasture_vip_expired &gt; timestamp()) && !time.isToday(activityData.vip_draw_ts) |
| activityLogic @ 3385 | 使用锤子敲一次陶罐 | {!nc}exchange | { act: '2138002', id: 2 } | — | activityData.vt763 &gt; 0 |
| activityLogic @ 3385 | `领取神秘的陶罐累计礼包${giftId}` | {!nc}exchange | { act: '2138005', id: giftId } | — | giftId &lt;= 5 |
| activityLogic @ 3385 | `兑换一个神秘的陶罐${gitNames[Number(giftId)]}` | {!nc}exchange | { act: '2138003', id: giftId } | — | counter &lt; 100 |

### [src/activities/PastureShouHuoShiGuang.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureShouHuoShiGuang.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 1562 | — | — | — |
| getPriceValue @ 1735 | — | — | — |
| 回调 #0 @ 2368 | — | — | — |
| getPriceValue @ 2540 | — | — | — |
| activityLogic @ 4555 | `查看${activityName}信息`、`领取时光累登${i + 1}天奖励`、`领取时光任务${i + 1}奖励`、`兑换收获时光商品${shopIndex}` | pasture_shouhuo_shiguang、pasture_shouhuo_shiguang_exchange、pasture_shouhuo_shiguang_list、pasture_shouhuo_shiguang_lp | {!mc}cgi_pasture_kingdoms_activity |
| 模块入口 @ 10397（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 4555 | `查看${activityName}信息` | {!mc}cgi_pasture_kingdoms_activity | { act: 'a16index' } | retryCount: 3 | — |
| activityLogic @ 4555 | `领取时光累登${i + 1}天奖励` | {!mc}cgi_pasture_kingdoms_activity | { act: 'a16draw', id: i + 1 } | — | i &lt; activityData.l_day && i &lt; 7 && dayDrawFlags[i] === "0" |
| activityLogic @ 4555 | `领取时光任务${i + 1}奖励` | {!mc}cgi_pasture_kingdoms_activity | { act: 'a16task', id: i + 1 } | — | i &lt; taskDrawFlags.length && taskDrawFlags[i] === "0" && activityData[sgtaskid[i + 1]] &gt;= limit[i] |
| activityLogic @ 4555 | `兑换收获时光商品${shopIndex}` | {!mc}cgi_pasture_kingdoms_activity | { act: 'a16buy', id: shopIndex } | retryCount: 3 | player.rule.pasture_shouhuo_shiguang_exchange && await utils.isActivityLastDay(activityType, activityId) && isExchangeTime() && choice &gt;= 1 && choice &lt;= 13 && i &lt; remainingExchanges |

### [src/activities/PastureSpringFestival.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureSpringFestival.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 2141 | `查看${activityName}信息`、`领取任务${i}奖励`、`消耗红包[${exchangeItem.price}]兑换${exchangeItem.rewardName}` | pasture_springfestival、pasture_springfestival_exchange | {!mc}cgi_pasture_kingdoms_activity |
| 模块入口 @ 5158（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 2141 | `查看${activityName}信息` | {!mc}cgi_pasture_kingdoms_activity | { act: 'a25index' } | retryCount: 3 | — |
| activityLogic @ 2141 | `领取任务${i}奖励` | {!mc}cgi_pasture_kingdoms_activity | { act: 'a25task', id: i } | — | i &lt;= 10 && activityData['t' + i] && activityData['t' + i] &gt; 0 && (activityData.s == 0 \|\| !activityData.s.toString(2).split('').reverse()[i - 1] \|\| (activityData.s.toString(2).split('').reverse()[i - 1] && activityData.s.toString(2).split('').reverse()[i - 1] == '0')) |
| activityLogic @ 2141 | `消耗红包[${exchangeItem.price}]兑换${exchangeItem.rewardName}` | {!mc}cgi_pasture_kingdoms_activity | { act: 'a25ex', id: i + 1, num: 1 } | — | i &lt; activityInfo.config.exchangeList.length && exchangeItem.LimitCount &gt; activityData['e' + (i + 1)] && activityData.num &gt;= exchangeItem.price |

### [src/activities/PastureSuperRaceWeek.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureSuperRaceWeek.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1535 | `查看${activityName}信息`、`查看${activityName}领取信息`、`${task.taskDesc},领取奖励` | pasture_superraceweek | {!mc}cgi_pasture_kingdoms_activity、{!nc}query |
| 模块入口 @ 3214（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1535 | `查看${activityName}信息` | {!mc}cgi_pasture_kingdoms_activity | {act: 'a28index'} | retryCount: 3 | — |
| activityLogic @ 1535 | `查看${activityName}领取信息` | {!nc}query | {act: '9995001'} | retryCount: 3 | — |
| activityLogic @ 1535 | `${task.taskDesc},领取奖励` | {!mc}cgi_pasture_kingdoms_activity | { act: 'a28task', id: task.taskId } | — | i &lt; taskCount && task.targetValue &lt;= activityData[`t_${task.taskType}`] |

### [src/activities/PastureTianZiWeiLie.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureTianZiWeiLie.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1787 | `查看${activityName}信息`、`${activityName}投掷骰子一次`、`${activityName}领取${Number.parseInt(activityData.roundl) + 1}圈数达成奖励` | pasture_tianziweilie | {!nc}cgi_common_activity |
| 模块入口 @ 3893（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1787 | `查看${activityName}信息` | {!nc}cgi_common_activity | {act: 'dfwmc_index'} | retryCount: 3 | — |
| activityLogic @ 1787 | `${activityName}投掷骰子一次` | {!nc}cgi_common_activity | {act: 'dfwmc_play', type: 0} | — | activityData.dice &gt; 0 && activityData.dice &gt; 0 |
| activityLogic @ 1787 | `${activityName}领取${Number.parseInt(activityData.roundl) + 1}圈数达成奖励` | {!nc}cgi_common_activity | {act: 'dfwmc_ex', id: activityData.roundl} | — | activityData.round &gt; 0 && activityData.roundl != activityData.round && activityData.roundl != activityData.round |

### [src/activities/PastureVIPXingYunLi.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureVIPXingYunLi.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1031 | `查看${activityName}信息`、消耗一张抽奖券抽取一次幸运礼 | pasture_vipxingyunli | {!nc}query、{!nc}exchange |
| 模块入口 @ 2026（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1031 | `查看${activityName}信息` | {!nc}query | { act: '2168001' } | retryCount: 3 | — |
| activityLogic @ 1031 | 消耗一张抽奖券抽取一次幸运礼 | {!nc}exchange | { act: '2168002' } | — | activityData.vt2246 &gt; 0 |

### [src/activities/PastureVipDayGift.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureVipDayGift.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1219 | `查看${activityName}信息`、领取牧场VIP每日礼包、领取牧场VIP每日特权礼包 | pasture_vipdaygift | {!mc}cgi_pasture_vip |
| 模块入口 @ 2852（字节码） | — | — | — |

从 Shark 宿主导入 cache、logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1219 | `查看${activityName}信息` | {!mc}cgi_pasture_vip | { act: 'index' } | retryCount: 3 | — |
| activityLogic @ 1219 | 领取牧场VIP每日礼包 | {!mc}cgi_pasture_vip | { act: 'daygift' } | — | !activityData.daygift_num |
| activityLogic @ 1219 | 领取牧场VIP每日特权礼包 | {!mc}cgi_pasture_vip | { act: 'get' } | — | activityData.vip_s == 1 && !(await cache.get('pasture_vipGiftMCActivity_today')) |

### [src/activities/PastureVipGift.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureVipGift.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1660 | `查看${activityName}信息`、领取牧场VIP回馈礼包、领取牧场VIP开通礼包、领取牧场VIP年费礼包 | pasture_vipgift | {!nc}query、{!nc}exchange、{!mc}cgi_pasture_vip_score |
| 模块入口 @ 3853（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1660 | `查看${activityName}信息` | {!nc}query | { act: '2157001' } | retryCount: 3 | — |
| activityLogic @ 1660 | 领取牧场VIP回馈礼包 | {!nc}exchange | { act: '2157002', id: 1 } | — | !activityData.vipgift && activityData.isvip |
| activityLogic @ 1660 | 领取牧场VIP开通礼包 | {!mc}cgi_pasture_vip_score | { act: 'get', itemid: 2 } | — | !activityData.openvipgift && activityData.isopen |
| activityLogic @ 1660 | 领取牧场VIP年费礼包 | {!mc}cgi_pasture_vip_score | { act: 'get', itemid: 3 } | — | !activityData.yearvipgift && activityData.isyearvip |

### [src/activities/PastureWeiDuanGift.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureWeiDuanGift.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1172 | `查看${activityName}信息`、领取牧场新微端礼包、领取牧场新微端周礼包 | pasture_weiduan_gift | {!nc}query、{!nc}exchange |
| 模块入口 @ 2619（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1172 | `查看${activityName}信息` | {!nc}query | { act: '2152001' } | retryCount: 3 | — |
| activityLogic @ 1172 | 领取牧场新微端礼包 | {!nc}exchange | { act: '2152002', id: '1' } | — | !activityData.l_limit |
| activityLogic @ 1172 | 领取牧场新微端周礼包 | {!nc}exchange | { act: '2152002', id: '2' } | — | !activityData.l_week |

### [src/activities/PastureXinCunHongBao.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureXinCunHongBao.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1992 | `查看${activityName}信息`、领取牧场新春VIP红包、`兑换一个牧场新春礼包${maxLimitInfo}` | pasture_xincunhongbao、pasture_xincunhongbao_exchange | {!nc}query、{!nc}exchange |
| 模块入口 @ 4679（字节码） | — | — | — |

从 Shark 宿主导入 cache、logger、player、timestamp、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1992 | `查看${activityName}信息` | {!nc}query | { act: '2230001' } | retryCount: 3 | — |
| activityLogic @ 1992 | 领取牧场新春VIP红包 | {!nc}exchange | { act: '2230003' } | — | player.pasture_vip_expired &gt; timestamp() && !(await cache.get('pasture_xincunhongbao_today_get')) |
| activityLogic @ 1992 | `兑换一个牧场新春礼包${maxLimitInfo}` | {!nc}exchange | { act: '2230004', id: maxLimitInfo } | — | counter &lt; 100 |

### [src/activities/PastureXingYunXiaoHaiXing.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureXingYunXiaoHaiXing.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 1311 | — | — | — |
| 回调 #0 @ 1386 | — | — | — |
| activityLogic @ 3283 | `查看${activityName}信息`、使用面包收集海星一次、使用海星兑换大奖一次、`领取幸运小海星累计礼包${giftId}`、`兑换一个幸运小海星${giftLimit?.desc}` | pasture_xingyunxiaohaixing、pasture_xingyunxiaohaixing_exchange | {!nc}query、{!nc}exchange |
| 模块入口 @ 8860（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 3283 | `查看${activityName}信息` | {!nc}query | {act: '2089001'} | retryCount: 3 | — |
| activityLogic @ 3283 | 使用面包收集海星一次 | {!nc}exchange | { act: '2089002' } | — | activityData.vt1915 &gt; 0 \|\| activityData.vt1916 &gt; 0 |
| activityLogic @ 3283 | 使用海星兑换大奖一次 | {!nc}exchange | { act: '2089003' } | — | activityData.vt1912 &gt;= 2 && activityData.vt1913 &gt;= 2 && activityData.vt1914 &gt;= 2 |
| activityLogic @ 3283 | `领取幸运小海星累计礼包${giftId}` | {!nc}exchange | { act: '2089005', id: giftId } | — | giftId &lt;= 5 |
| activityLogic @ 3283 | `兑换一个幸运小海星${giftLimit?.desc}` | {!nc}exchange | { act: '2089004', id: giftId[i-1] } | — | counter &lt; 100 && i &lt;= 4 |

### [src/activities/PastureXingZuoXingYunZhu.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureXingZuoXingYunZhu.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 1680 | — | — | — |
| 回调 #0 @ 1769 | — | — | — |
| 回调 #0 @ 1849 | — | — | — |
| 回调 #0 @ 1929 | — | — | — |
| activityLogic @ 3936 | `查看${activityName}信息`、领取牧场VIP额外赠送的免费星座符、领取星座幸运珠幸运大奖、星座幸运珠探险一次、`领取星座幸运珠累计礼包${giftId}`、`兑换一个星座幸运珠${giftInfo?.desc}` | pasture_xingzuoxingyunzhu、pasture_xingzuoxingyunzhu_exchange | {!nc}query、{!nc}exchange |
| 模块入口 @ 10068（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、time、timestamp、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 3936 | `查看${activityName}信息` | {!nc}query | { act: '2068001' } | retryCount: 3 | — |
| activityLogic @ 3936 | 领取牧场VIP额外赠送的免费星座符 | {!nc}exchange | { act: '2068004' } | — | player.pasture_vip_expired &gt; timestamp() && !time.isToday(activityData.vip_draw_ts) |
| activityLogic @ 3936 | 领取星座幸运珠幸运大奖 | {!nc}exchange | { act: '2068005' } | — | activityData.l_level &gt;= 6 |
| activityLogic @ 3936 | 星座幸运珠探险一次 | {!nc}exchange | { act: '2068002' } | — | activityData.vt1846 + activityData.vt1950 &gt; 0 |
| activityLogic @ 3936 | `领取星座幸运珠累计礼包${giftId}` | {!nc}exchange | { act: '2068006', id: giftId } | — | giftId &lt;= 5 |
| activityLogic @ 3936 | `兑换一个星座幸运珠${giftInfo?.desc}` | {!nc}exchange | { act: '2068003', id: giftId } | — | counter &lt; 100 |

### [src/activities/PastureYellowGift.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureYellowGift.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 893 | 领取牧场黄钻礼包 | pasture_yellow_gift | {!mc}cgi_accept_gift |
| 模块入口 @ 1711（字节码） | — | — | — |

从 Shark 宿主导入 cache、logger、player。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 893 | 领取牧场黄钻礼包 | {!mc}cgi_accept_gift | — | — | — |

### [src/activities/PastureYouYuanXunBao.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureYouYuanXunBao.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 2237 | `查看${activityName}信息`、领取游园寻宝每日免费门票、`兑换游园寻宝礼包${giftId}`、领取游园寻宝进度礼包 | pasture_youyuanxunbao、pasture_youyuanxunbao_exchange | {!nc}query、{!nc}exchange |
| 模块入口 @ 5527（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 2237 | `查看${activityName}信息` | {!nc}query | { act: '2164001' } | retryCount: 3 | — |
| activityLogic @ 2237 | 领取游园寻宝每日免费门票 | {!nc}exchange | { act: '2164004' } | — | !activityData.l_limitdiff |
| activityLogic @ 2237 | `兑换游园寻宝礼包${giftId}` | {!nc}exchange | { act: '2164002', id: giftId } | — | counter &lt; 100 |
| activityLogic @ 2237 | 领取游园寻宝进度礼包 | {!nc}exchange | { act: '2164003' } | — | activityData.l_complete &gt;= 100 |

### [src/activities/PastureYuLinLingZhu.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureYuLinLingZhu.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1295 | `${activityName}信息`、`${activityName}领取领主${activityData.viplv}每日礼包`、`${activityName}领取领主${activityData.viplv}礼包` | pasture_yulinglingzhu | {!mc}cgi_pasture_sprite_garden |
| 模块入口 @ 3087（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1295 | `${activityName}信息` | {!mc}cgi_pasture_sprite_garden | {act: 'mod_vip',opt:1} | retryCount: 3 | — |
| activityLogic @ 1295 | `${activityName}领取领主${activityData.viplv}每日礼包` | {!mc}cgi_pasture_sprite_garden | {act: 'mod_vip', opt: 3} | retryCount: 3 | activityData.daylimit &lt;= activityData.viplv |
| activityLogic @ 1295 | `${activityName}领取领主${activityData.viplv}礼包` | {!mc}cgi_pasture_sprite_garden | {act: 'mod_vip', opt: 2, id: activityData.viplv} | retryCount: 3 | activityData.limit &lt;= activityData.viplv |

### [src/activities/PastureYueKa.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureYueKa.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1225 | `查看${activityName}信息`、领取表演体力普通月卡、领取表演体力高级月卡 | pasture_biaoyanyueka | {!nc}query、{!nc}exchange |
| 模块入口 @ 2732（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1225 | `查看${activityName}信息` | {!nc}query | { act: '2210001' } | retryCount: 3 | — |
| activityLogic @ 1225 | 领取表演体力普通月卡 | {!nc}exchange | { act: '2210002', type: 1, } | — | activityData.l_ldays &gt; 0 && activityData.l_llimit == 0 |
| activityLogic @ 1225 | 领取表演体力高级月卡 | {!nc}exchange | { act: '2210002', type: 2 } | — | activityData.l_hdays &gt; 0 && activityData.l_hlimit == 0 |

### [src/activities/PastureZhouNianQingDian.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/PastureZhouNianQingDian.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1070 | `查看${activityName}信息`、领取牧场周年庆典礼包 | pasture_zhounianqingdian | {!nc}query、{!nc}exchange |
| 模块入口 @ 2128（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1070 | `查看${activityName}信息` | {!nc}query | { act: '2238001' } | retryCount: 3 | — |
| activityLogic @ 1070 | 领取牧场周年庆典礼包 | {!nc}exchange | { act: '2238002' } | — | activityData.l_gift &lt; 2 && activityData.vt2655 &gt;= 100 |

### [src/activities/_runtime.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/_runtime.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| isExchangeTime @ 584 | — | — | — |
| exchangeTimeLeft @ 789 | — | — | — |
| delayRequest @ 1023 | — | — | — |
| parseQQListStr @ 1346 | — | — | — |
| isYellowDiamond @ 1782 | 获取是否是黄钻 | — | {!nc}cgi_farm_index |
| 模块入口 @ 2035（字节码） | — | — | — |

从 Shark 宿主导入 time、timestamp、delay、request。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| isYellowDiamond @ 1782 | 获取是否是黄钻 | {!nc}cgi_farm_index | { act: 'run' } | retryCount: 3 | — |

### [src/activities/index.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activities/index.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 模块入口 @ 6163（字节码） | — | — | — |

### [src/activity.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activity.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| dayKey @ 1051 | — | — | — |
| executeActivity @ 1634 | — | — | — |
| 回调 #0 @ 2760 | — | — | — |
| 回调 #0 @ 3191 | — | — | — |
| runActivityAuto @ 4129 | — | — | — |
| 回调 #0 @ 5480 | — | — | — |
| getActivityStatus @ 5802 | — | — | — |
| 模块入口 @ 6228（字节码） | — | — | — |

从 Shark 宿主导入 logger、delay、time。

### [src/activityConfig.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/activityConfig.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| unwrapList @ 847 | — | — | — |
| timeToNum @ 1581 | — | — | — |
| nowNum @ 2048 | — | — | — |
| fmtType @ 2421 | — | — | — |
| 回调 #0 @ 2663 | — | — | — |
| slim @ 2771 | — | — | — |
| listActivityConfigRows @ 3474 | — | — | — |
| buildInProgressSet @ 4698 | — | — | — |
| 模块入口 @ 5003（字节码） | — | — | — |

从 Shark 宿主导入 time、utils。

### [src/handle.jsc](../_shark/%E5%86%9C%E2%80%A2%E6%B4%BB%E5%8A%A8%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/handle.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 1136 | — | — | — |
| 回调 #0 @ 1351 | — | — | — |
| 回调 #0 @ 1972 | — | — | — |
| 回调 #0 @ 2220 | — | — | — |
| 回调 #0 @ 2433 | — | — | — |
| 回调 #0 @ 2835 | — | — | — |
| 回调 #0 @ 3912 | — | — | — |
| 回调 #0 @ 6184 | — | — | — |
| 回调 #0 @ 6329 | — | — | — |
| 回调 #0 @ 6461 | — | — | — |
| 回调 #0 @ 6533 | — | — | — |
| 回调 #0 @ 6615 | — | — | — |
| 回调 #0 @ 7272 | — | — | — |
| 模块入口 @ 8580（字节码） | — | — | — |

从 Shark 宿主导入 handle、logger、utils、cache。

<a id="plugin-04"></a>

## 4　农场仓库作物果实锁定、解锁[朝暮夕阳]@5.0

### [main.jsc](../_shark/%E5%86%9C%E5%9C%BA%E4%BB%93%E5%BA%93%E4%BD%9C%E7%89%A9%E6%9E%9C%E5%AE%9E%E9%94%81%E5%AE%9A%E3%80%81%E8%A7%A3%E9%94%81%5B%E6%9C%9D%E6%9A%AE%E5%A4%95%E9%98%B3%5D%405.0/main.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| fruitLock @ 15789 | 获取本期节气作物id、查看仓库作物、查看仓库成鱼、fruitName + "锁定"、fruitName + "解锁"、fishName + "锁定"、fishName + "解锁" | isLock2、isLock3、isLock1、isLock4、isLock5、isLock6、isLock8、isLock9、isLock7 | {!nc}cgi_farm_seedhb、{!nc}cgi_farm_getusercrop、{!ncf}cgi_fish_user_rep、{!ncf}cgi_farm_set_lock、{!ncf}cgi_fish_rep_lock |
| 模块入口 @ 56903（字节码） | — | — | — |

从 Shark 宿主导入 delay、logger、player、request、time。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| fruitLock @ 15789 | 获取本期节气作物id | {!nc}cgi_farm_seedhb | {act: "9"} | — | — |
| fruitLock @ 15789 | 查看仓库作物 | {!nc}cgi_farm_getusercrop | {f: 1} | — | — |
| fruitLock @ 15789 | 查看仓库成鱼 | {!ncf}cgi_fish_user_rep | {} | — | — |
| fruitLock @ 15789 | fruitName + "锁定" | {!ncf}cgi_farm_set_lock | { crop: fruitId + ":" + isLock1, uin: player.uin } | — | isLock1 && isLock1 == 1 && isLock1 != isLock |
| fruitLock @ 15789 | fruitName + "解锁" | {!ncf}cgi_farm_set_lock | { crop: fruitId + ":" + isLock1, uin: player.uin } | — | !(isLock1 && isLock1 == 1) && isLock1 && isLock1 == 2 && isLock1 != isLock |
| fruitLock @ 15789 | fruitName + "锁定" | {!ncf}cgi_farm_set_lock | { crop: fruitId + ":" + isLock2, uin: player.uin } | — | isLock2 && isLock2 == 1 && isLock2 != isLock |
| fruitLock @ 15789 | fruitName + "解锁" | {!ncf}cgi_farm_set_lock | { crop: fruitId + ":" + isLock2, uin: player.uin } | — | !(isLock2 && isLock2 == 1) && isLock2 && isLock2 == 2 && isLock2 != isLock |
| fruitLock @ 15789 | fruitName + "解锁" | {!ncf}cgi_farm_set_lock | { crop: fruitId + ":" + isLock3, uin: player.uin } | — | isLock3 && isLock3 == 2 && isLock3 != isLock |
| fruitLock @ 15789 | fruitName + "锁定" | {!ncf}cgi_farm_set_lock | { crop: fruitId + ":" + isLock4, uin: player.uin } | — | isLock4 && isLock4 == 1 && isLock4 != isLock |
| fruitLock @ 15789 | fruitName + "解锁" | {!ncf}cgi_farm_set_lock | { crop: fruitId + ":" + isLock4, uin: player.uin } | — | !(isLock4 && isLock4 == 1) && isLock4 && isLock4 == 2 && isLock4 != isLock |
| fruitLock @ 15789 | fruitName + "锁定" | {!ncf}cgi_farm_set_lock | { crop: fruitId + ":" + isLock5, uin: player.uin } | — | isLock5 && isLock5 == 1 && isLock5 != isLock |
| fruitLock @ 15789 | fruitName + "解锁" | {!ncf}cgi_farm_set_lock | { crop: fruitId + ":" + isLock5, uin: player.uin } | — | !(isLock5 && isLock5 == 1) && isLock5 && isLock5 == 2 && isLock5 != isLock |
| fruitLock @ 15789 | fruitName + "锁定" | {!ncf}cgi_farm_set_lock | { crop: fruitId + ":" + isLock6, uin: player.uin } | — | isLock6 && isLock6 == 1 && isLock6 != isLock |
| fruitLock @ 15789 | fruitName + "解锁" | {!ncf}cgi_farm_set_lock | { crop: fruitId + ":" + isLock6, uin: player.uin } | — | !(isLock6 && isLock6 == 1) && isLock6 && isLock6 == 2 && isLock6 != isLock |
| fruitLock @ 15789 | fruitName + "锁定" | {!ncf}cgi_farm_set_lock | { crop: fruitId + ":" + isLock8, uin: player.uin } | — | isLock8 && isLock8 == 1 && isLock8 != isLock |
| fruitLock @ 15789 | fishName + "锁定" | {!ncf}cgi_fish_rep_lock | { flag: 'lock', fId: fishId } | — | isLock8 && isLock8 == 1 && isLock == 0 |
| fruitLock @ 15789 | fruitName + "解锁" | {!ncf}cgi_farm_set_lock | { crop: fruitId + ":" + isLock8, uin: player.uin } | — | !(isLock8 && isLock8 == 1) && isLock8 && isLock8 == 2 && isLock8 != isLock |
| fruitLock @ 15789 | fishName + "解锁" | {!ncf}cgi_fish_rep_lock | { flag: 'unlock', fId: fishId } | — | !(isLock8 && isLock8 == 1) && isLock8 && isLock8 == 2 && isLock == 1 |
| fruitLock @ 15789 | fruitName + "锁定" | {!ncf}cgi_farm_set_lock | { crop: fruitId + ":" + isLock9, uin: player.uin } | — | isLock9 && isLock9 == 1 && isLock9 != isLock |
| fruitLock @ 15789 | fruitName + "解锁" | {!ncf}cgi_farm_set_lock | { crop: fruitId + ":" + isLock9, uin: player.uin } | — | !(isLock9 && isLock9 == 1) && isLock9 && isLock9 == 2 && isLock9 != isLock |
| fruitLock @ 15789 | fruitName + "解锁" | {!ncf}cgi_farm_set_lock | { crop: fruitId + ":" + isLock7, uin: player.uin } | — | isLock7 && isLock7 == 2 && isLock7 != isLock |
| fruitLock @ 15789 | fishName + "解锁" | {!ncf}cgi_fish_rep_lock | { flag: 'unlock', fId: fishId } | — | isLock7 && isLock7 == 2 && isLock == 1 |
| fruitLock @ 15789 | fruitName + "解锁" | {!ncf}cgi_farm_set_lock | { crop: fruitId + ":" + 2, uin: player.uin } | — | isLock7 && isLock7 == 3 && isLock == 1 |
| fruitLock @ 15789 | fishName + "解锁" | {!ncf}cgi_fish_rep_lock | { flag: 'unlock', fId: fishId } | — | isLock7 && isLock7 == 4 && isLock == 1 |

<a id="plugin-05"></a>

## 5　农场助手[毛巴马]@0.7.5

### [main.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/main.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 模块入口 @ 232（字节码） | — | — | — |

### [src/config.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/src/config.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| ensureCropData @ 1339 | — | — | — |
| 回调 #0 @ 2107 | — | — | — |
| searchCropOptions @ 2380 | — | — | — |
| loadCropParamState @ 3203 | — | — | — |
| loadShiguangSeedIds @ 3949 | — | — | — |
| 模块入口 @ 4369（字节码） | — | — | — |

从 Shark 宿主导入 utils。

### [src/friend-farm/handle.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/src/friend-farm/handle.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 161 | — | — | — |
| 模块入口 @ 191（字节码） | — | — | — |

从 Shark 宿主导入 handle。

### [src/friend-farm/logic.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/src/friend-farm/logic.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| addFail @ 1425 | — | — | — |
| 回调 #0 @ 1626 | — | — | — |
| formatFailReasons @ 1738 | — | — | — |
| addExp @ 2025 | — | — | — |
| friendFarmOpt @ 2366 | — | — | — |
| clearPest @ 2932 | — | — | — |
| clearWeed @ 3110 | — | — | — |
| water @ 3289 | — | — | — |
| runFriendFarmRound @ 4453 | — | friend_farm_enable、friend_farm_scan_modes、friend_farm_friends | — |
| friendFarmLoop @ 6849 | — | friend_farm_interval | — |
| startFriendFarmLoop @ 7609 | — | — | — |
| resetFriendFarmLoopForTest @ 7805 | — | — | — |
| onFriendFarmStart @ 7961 | — | friend_farm_enable | — |
| 模块入口 @ 8158（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、delay。

### [src/friend-farm/scanner.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/src/friend-farm/scanner.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 1196 | — | — | — |
| parseFriendUins @ 1342 | — | — | — |
| pushFriend @ 1689 | — | — | — |
| buildFriendScanList @ 2254 | — | — | — |
| getFriendList @ 3305 | — | — | — |
| getFriendStatus @ 4181 | — | — | — |
| getFriendFarm @ 4890 | — | — | — |
| scanFriendFarms @ 5711 | — | — | — |
| 模块入口 @ 6483（字节码） | — | — | — |

从 Shark 宿主导入 player。

### [src/garden/config.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/src/garden/config.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 模块入口 @ 213（字节码） | — | — | — |

从 Shark 宿主导入 utils。

### [src/garden/handle.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/src/garden/handle.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| getRankEndTime @ 1663 | — | — | — |
| refreshStar @ 2171 | 查看星星数量和奖励列表 | — | {!nc}act_vipland_shop |
| refreshRank @ 2866 | `查看${type}` | — | {!nc}cgi_vip_land |
| 回调 #0 @ 3670 | — | — | — |
| 回调 #0 @ 3740 | — | — | — |
| 回调 #0 @ 3822 | — | — | — |
| 回调 #0 @ 5558 | 其他作物、未种植、迷人藤、无 | — | — |
| 回调 #0 @ 9175 | 手动刷新商店列表 | — | {!nc}act_vipland_shop |
| 回调 #0 @ 9693 | — | — | — |
| 回调 #0 @ 10026 | `手动选择兑换[${shopData.name}x${shopData.num}]` | — | {!nc}act_vipland_shop |
| 模块入口 @ 10752（字节码） | — | — | — |

从 Shark 宿主导入 request、delay、handle、timestamp、logger、time、player。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| refreshStar @ 2171 | 查看星星数量和奖励列表 | {!nc}act_vipland_shop | { act: 'index' } | — | — |
| refreshRank @ 2866 | `查看${type}` | {!nc}cgi_vip_land | { act: type == '魅力榜' ? 'rank' : 'wrank' } | — | — |
| 回调 #0 @ 9175 | 手动刷新商店列表 | {!nc}act_vipland_shop | { act: 'ref', id: 0 } | — | — |
| 回调 #0 @ 10026 | `手动选择兑换[${shopData.name}x${shopData.num}]` | {!nc}act_vipland_shop | { act: 'get', id: no } | — | — |

### [src/garden/logic.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/src/garden/logic.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 3569 | — | — | — |
| 回调 #0 @ 3895 | — | garden_debug、garden_lands | — |
| requestVipLandInfo @ 4701 | 获取vip土地信息 | garden_enable、garden_debug、garden_lands | {!nc}query |
| 回调 #0 @ 6195 | — | garden_debug | — |
| requestVipLandInfo2 @ 7120 | 获取花园信息 | garden_debug | {!nc}cgi_vip_land |
| 回调 #0 @ 8310 | — | — | — |
| analyzeExecute @ 8624 | — | garden_debug、garden_lands | — |
| 回调 #0 @ 9339 | — | — | — |
| autoUpgrade @ 9713 | `消耗[${price}]个V币升级花园: ${model.lv} =&gt; ${model.lv + 1}` | garden_auto_upgrade、garden_upgrade_level_max、garden_save_vcoin_amount | {!nc}cgi_vip_land |
| 回调 #0 @ 10668 | — | — | — |
| 回调 #0 @ 10737 | — | — | — |
| 回调 #0 @ 10806 | — | — | — |
| 回调 #0 @ 11089 | — | — | — |
| 回调 #0 @ 11860 | — | — | — |
| autoShow @ 12937 | `将[花园 ${minIndex}]上的[花藤 ${minMl}]下掉`、`往[花园 ${minIndex}]上放置[花藤 ${maxMl}]` | garden_auto_show | {!nc}cgi_vip_land |
| 回调 #0 @ 15600 | — | — | — |
| 回调 #0 @ 15655 | — | — | — |
| 回调 #0 @ 15833 | — | — | — |
| autoHarvest @ 16743 | `[花园] 对[VIP土地 ${newland.lanid}]进行收获` | garden_debug、garden_lands | {!nc}cgi_vip_land |
| 回调 #0 @ 18476 | — | — | — |
| 回调 #0 @ 18691 | — | — | — |
| 回调 #0 @ 18792 | — | — | — |
| 回调 #0 @ 18933 | — | — | — |
| saleOne @ 19650 | `[VIP土地 ${land.index}] 出售[${ml}魅力值的迷人藤] 获得[${price}个V币]`、`从仓库出售[${maxMl}魅力值的迷人藤]` | garden_sale_max_ml、garden_save_amount | {!nc}cgi_vip_land |
| 回调 #0 @ 21286 | — | — | — |
| 回调 #0 @ 21369 | — | — | — |
| autoPlant @ 22014 | — | garden_debug、garden_auto_calculate、garden_lands | — |
| 回调 #0 @ 23704 | — | — | — |
| 回调 #0 @ 24276 | — | — | — |
| plantSeed @ 24852 | `[${sname}种子]不足, 使用[${sprice}]个V币为[VIP土地 ${landIndx}]购买[1]个`、`在[VIP土地 ${landIndx}]种植一株[${sname}]` | — | {!nc}cgi_vip_land |
| 回调 #0 @ 26501 | — | — | — |
| 回调 #0 @ 26574 | — | — | — |
| 回调 #0 @ 26657 | — | — | — |
| autoUseTool @ 28031 | — | garden_lands、garden_use_land_tool、garden_land_tool_id、garden_use_speed_tool、garden_use_cd_tool、garden_max_count、garden_use_leaf_tool、garden_old_lands、garden_leaf_tool_id、garden_use_time_tool_until_ml、garden_left_day_use_time_tool | — |
| 回调 #0 @ 31674 | — | — | — |
| 回调 #0 @ 32253 | — | — | — |
| 回调 #0 @ 32324 | — | — | — |
| 回调 #0 @ 32630 | — | — | — |
| useTool @ 33826 | `[${tname}]不足, 使用[${tprice * buyAmount}]个V币为[VIP土地 ${landIndx}]购买[${buyAmount}]个` | — | {!nc}cgi_vip_land |
| 模块入口 @ 36248（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、timestamp。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| requestVipLandInfo @ 4701 | 获取vip土地信息 | {!nc}query | { act: '2033006' } | — | — |
| requestVipLandInfo2 @ 7120 | 获取花园信息 | {!nc}cgi_vip_land | { act: 'index' } | — | — |
| autoUpgrade @ 9713 | `消耗[${price}]个V币升级花园: ${model.lv} =&gt; ${model.lv + 1}` | {!nc}cgi_vip_land | { act: 'lvup' } | — | — |
| autoShow @ 12937 | `将[花园 ${minIndex}]上的[花藤 ${minMl}]下掉` | {!nc}cgi_vip_land | { act: 'show', id: minId.toString(), gid: minIndex.toString() } | — | minId |
| autoShow @ 12937 | `往[花园 ${minIndex}]上放置[花藤 ${maxMl}]` | {!nc}cgi_vip_land | { act: 'show', id: maxId.toString(), gid: minIndex.toString() } | — | !(minId) |
| autoHarvest @ 16743 | `[花园] 对[VIP土地 ${newland.lanid}]进行收获` | {!nc}cgi_vip_land | { act: 'harvest', index: newland.lanid.toString() } | — | land && land.harvest_t && land.harvest_t &lt; timestamp() |
| saleOne @ 19650 | `[VIP土地 ${land.index}] 出售[${ml}魅力值的迷人藤] 获得[${price}个V币]` | {!nc}cgi_vip_land | { act: 'sale_land', index: land.index.toString() } | — | land |
| saleOne @ 19650 | `从仓库出售[${maxMl}魅力值的迷人藤]` | {!nc}cgi_vip_land | { act: 'sale', id: maxIndex.toString() } | — | — |
| plantSeed @ 24852 | `[${sname}种子]不足, 使用[${sprice}]个V币为[VIP土地 ${landIndx}]购买[1]个` | {!nc}cgi_vip_land | { act: 'buy', cid: sid.toString(), num: '1' } | — | seedAmount == 0 |
| plantSeed @ 24852 | `在[VIP土地 ${landIndx}]种植一株[${sname}]` | {!nc}cgi_vip_land | { act: 'plant', index: landIndx.toString(), cid: sid.toString() } | — | — |
| useTool @ 33826 | `[${tname}]不足, 使用[${tprice * buyAmount}]个V币为[VIP土地 ${landIndx}]购买[${buyAmount}]个` | {!nc}cgi_vip_land | { act: 'buytool', tid: tid.toString(), num: buyAmount.toString() } | — | toolAmount &lt; amount && buyAmount &gt; 0 |
| useTool @ 33826 | tipsName | {!nc}cgi_vip_land | { act: 'rs', index: landIndx.toString(), tid: tid.toString() } | — | — |

### [src/garden/model.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/src/garden/model.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 702 | — | garden_sale_max_ml | — |
| 回调 #0 @ 800 | — | — | — |
| 回调 #0 @ 934 | — | garden_sale_max_ml、garden_save_amount | — |
| 回调 #0 @ 1346 | — | — | — |
| 回调 #0 @ 1598 | — | garden_old_lands | — |
| 回调 #0 @ 2121 | — | — | — |
| 回调 #0 @ 2453 | — | — | — |
| 回调 #0 @ 2820 | — | — | — |
| 回调 #0 @ 3042 | — | — | — |
| 模块入口 @ 3524（字节码） | — | — | — |

从 Shark 宿主导入 player、timestamp。

### [src/garden/utils.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/src/garden/utils.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| requestEx @ 201 | — | — | — |
| delayEx @ 326 | — | — | — |
| 模块入口 @ 400（字节码） | — | — | — |

从 Shark 宿主导入 request、delay。

### [src/handle.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/src/handle.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 197 | — | — | — |
| 回调 #0 @ 278 | — | — | — |
| 回调 #0 @ 357 | — | — | — |
| 模块入口 @ 405（字节码） | — | — | — |

从 Shark 宿主导入 handle。

### [src/jieqi/config.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/src/jieqi/config.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 模块入口 @ 1451（字节码） | — | — | — |

### [src/jieqi/handle.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/src/jieqi/handle.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 256 | — | — | — |
| 模块入口 @ 308（字节码） | — | — | — |

从 Shark 宿主导入 handle、player、logger。

### [src/jieqi/logic.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/src/jieqi/logic.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| toParse @ 6037 | — | — | — |
| resolveStealConfig @ 6764 | — | — | — |
| 回调 #0 @ 7409 | — | — | — |
| buildStealRule @ 7861 | — | — | — |
| createEmptyStealCache @ 8957 | — | — | — |
| saveJieqiStealCache @ 9151 | — | — | — |
| 回调 #0 @ 9334 | — | — | — |
| 回调 #0 @ 9386 | — | — | — |
| normalizeStealCache @ 9829 | — | — | — |
| readJieqiStealCache @ 10940 | — | — | — |
| formatStealFullLog @ 11511 | — | — | — |
| logStealProgress @ 12326 | — | — | — |
| getWeekSeedIndex @ 12983 | — | — | — |
| getJieqiStealInfo @ 13456 | — | — | — |
| 回调 #0 @ 13893 | — | — | — |
| getJieqiOrder @ 14152 | — | — | — |
| getJieqiShopTool @ 14961 | — | — | — |
| 回调 #0 @ 15488 | — | — | — |
| 回调 #0 @ 15553 | — | — | — |
| getJieqiSkill @ 15846 | — | — | — |
| getJieqiInfo @ 16888 | — | — | — |
| 回调 #0 @ 17628 | — | — | — |
| getJieqiRepCrop @ 17913 | — | — | — |
| 回调 #0 @ 18549 | — | — | — |
| getJieqiDailySeed @ 18816 | — | — | — |
| 回调 #0 @ 19371 | — | — | — |
| 回调 #0 @ 19441 | — | — | — |
| submitOrder @ 19951 | — | — | — |
| 回调 #0 @ 20861 | — | — | — |
| abandonOrder @ 21346 | — | — | — |
| getCropOutput @ 22485 | — | — | — |
| stealSeed @ 23246 | — | — | — |
| 回调 #0 @ 23957 | — | — | — |
| getScoreReward @ 24237 | — | — | — |
| exchangeTool @ 25009 | — | — | — |
| upgradeSkill @ 25835 | — | — | — |
| 回调 #0 @ 26722 | — | — | — |
| 回调 #0 @ 26785 | — | — | — |
| doStealLoop @ 28239 | — | steal_friend | — |
| runJieqiStealRound @ 32898 | — | steal_seed、steal_fallback_hour | — |
| jieqiStealLoop @ 35171 | — | — | — |
| startJieqiStealLoop @ 35894 | — | — | — |
| resetJieqiStealLoopForTest @ 36090 | — | — | — |
| 回调 #0 @ 38388 | — | — | — |
| 回调 #0 @ 39035 | — | — | — |
| 回调 #0 @ 39089 | — | — | — |
| 回调 #0 @ 39215 | — | — | — |
| 回调 #0 @ 39276 | — | — | — |
| 回调 #0 @ 39349 | — | — | — |
| 回调 #0 @ 39434 | — | — | — |
| 回调 #0 @ 39670 | — | — | — |
| jieqiMainLoop @ 45201 | — | weekset、seed_daily、score_reward、tool_exchange、tool_exchange_when、skill_upgrade | — |
| 回调 #0 @ 61627 | — | — | — |
| getJieqiShowData @ 62670 | — | — | — |
| onJieqiStart @ 64851 | — | jieqi_enable | — |
| 模块入口 @ 65034（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、time、cache、delay。

### [src/jieqi/model.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/src/jieqi/model.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 模块入口 @ 194（字节码） | — | — | — |

### [src/logic.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/src/logic.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| remainTime @ 11722 | — | — | — |
| 回调 #0 @ 13223 | — | — | — |
| expandNumberRule @ 13555 | — | — | — |
| expandSeedRule @ 14371 | — | — | — |
| buildPreharvestFertilizeCacheKey @ 14853 | — | — | — |
| parsePreharvestFertilizeRules @ 16000 | — | — | — |
| parseStageFertilizeRules @ 18298 | — | — | — |
| getPreharvestFertilizeAction @ 19762 | — | — | — |
| buildStageFertilizeCacheKey @ 20596 | — | — | — |
| isFinalStageFertilizeStep @ 20791 | — | — | — |
| getStageFertilizeAction @ 21316 | — | — | — |
| getVipLandSeason @ 22269 | — | — | — |
| getVipLandStep @ 22429 | — | — | — |
| 回调 #0 @ 22643 | — | — | — |
| getVipLandRemain @ 22899 | — | — | — |
| createVipFertilizeLandAdapter @ 23461 | — | — | — |
| extractAdvancedSeedIds @ 23796 | — | — | — |
| updateAdvancedSeedFlag @ 24086 | — | — | — |
| buildNoLightSeedIds @ 24443 | — | — | — |
| getDirectSeedIdForAutoBuy @ 25017 | — | — | — |
| getzuan @ 25451 | — | — | — |
| getAdvancedSeeds @ 26145 | — | — | — |
| getjieqi @ 26913 | — | — | — |
| 回调 #0 @ 27482 | — | — | — |
| getjieqiseed @ 27801 | — | — | — |
| get_rep_seed @ 28982 | 普通化肥1h、高速化肥2.5h、极速化肥5.5h、飞速化肥8h、普通有机化肥1h、高速有机化肥2.5h、极速有机化肥5.5h、飞速有机化肥8h、高速点券化肥2.5h、极速点券化肥5.5h、飞速点券化肥8h | — | — |
| get_rep_crop @ 30543 | — | — | — |
| get_rep_couponcrop @ 31227 | — | — | — |
| get_rep_tool @ 31934 | — | — | — |
| 回调 #0 @ 32489 | — | — | — |
| 回调 #0 @ 32540 | — | — | — |
| getNC @ 33385 | — | — | — |
| getjudgescore @ 35202 | — | — | — |
| drawjudgescore @ 35807 | — | — | — |
| getyingyangye @ 36439 | — | — | — |
| drawyetask @ 37385 | — | — | — |
| freebuyyingyangye @ 38512 | — | — | — |
| to_exchangecoupon @ 39440 | — | — | — |
| to_useglove @ 40184 | — | — | — |
| buy_seed_money @ 40957 | — | — | — |
| buy_seed_coupon @ 41807 | — | — | — |
| 回调 #0 @ 42434 | — | — | — |
| buy_exp_seeds @ 42904 | — | — | — |
| to_clearpest @ 44102 | — | — | — |
| to_clearweed @ 44967 | — | — | — |
| to_watering @ 45833 | — | — | — |
| get_output @ 46627 | — | — | — |
| to_harvest @ 47899 | — | — | — |
| to_fertilize @ 49465 | — | — | — |
| to_scarify @ 50764 | — | — | — |
| to_plant @ 52266 | — | — | — |
| 回调 #0 @ 53018 | — | — | — |
| 回调 #0 @ 53085 | — | — | — |
| expFarmingLoop @ 54133 | — | — | — |
| tolockcrop @ 56880 | — | — | — |
| tosalecrop @ 58180 | — | — | — |
| tosaletimecrop @ 59462 | — | — | — |
| buy_fertilizer_vip @ 60206 | — | — | — |
| get_coupon_shop @ 60854 | — | — | — |
| buy_fertilizer_coupon @ 61538 | — | — | — |
| getreclaimPay @ 62248 | — | — | — |
| toreclaimPay @ 62899 | — | — | — |
| get_red_upgrade @ 63516 | — | — | — |
| to_upgrade_red @ 64180 | — | — | — |
| get_black_upgrade @ 64885 | — | — | — |
| to_upgrade_black @ 65557 | — | — | — |
| get_gold_upgrade @ 66267 | — | — | — |
| to_upgrade_gold @ 66942 | — | — | — |
| get_purplejing_upgrade @ 67654 | — | — | — |
| to_upgrade_purplejing @ 68331 | — | — | — |
| get_bluejing_upgrade @ 69046 | — | — | — |
| to_upgrade_bluejing @ 69722 | — | — | — |
| get_blackjing_upgrade @ 70438 | — | — | — |
| to_upgrade_blackjing @ 71120 | — | — | — |
| processIds @ 72230 | — | — | — |
| 回调 #0 @ 74200 | — | — | — |
| 回调 #0 @ 74246 | — | — | — |
| 回调 #0 @ 74293 | — | — | — |
| 回调 #0 @ 74341 | — | — | — |
| 回调 #0 @ 74389 | — | — | — |
| 回调 #0 @ 75024 | — | — | — |
| 回调 #0 @ 75094 | — | — | — |
| 回调 #0 @ 75309 | — | — | — |
| 回调 #0 @ 76541 | — | — | — |
| 回调 #0 @ 76728 | — | — | — |
| 回调 #0 @ 76797 | — | — | — |
| 回调 #0 @ 76854 | — | — | — |
| 回调 #0 @ 77019 | — | — | — |
| 回调 #0 @ 77212 | — | — | — |
| 回调 #0 @ 77282 | — | — | — |
| 回调 #0 @ 77369 | — | — | — |
| 回调 #0 @ 77449 | — | — | — |
| 回调 #0 @ 77618 | — | — | — |
| mainLoop @ 93702 | 黄金手套、青铜手套、红营养液、黄营养液、白营养液、深海红晶石、深海蓝晶石、深海绿晶石、深海黄晶石、三色精华、七彩精华 | seed_lock、fruit_lock、fruit_sale、farm_plant、farm_fertilize、farm_preharvest_fertilize、vip_fertilize、vip_preharvest_fertilize、farm_judge_score、farm_yingyangye_task、farm_yingyangye_freebuy、money_coupon_change、vip_buy_fertilizer、coupon_buy_fertilizer、harvest_refuse、glove_use_plan、farm_use_bronzeglove、farm_use_goldglove、farm_exp_mode、keep_health、harvest_delay、scarify_refuse、farm_buy_seed、reclaim_upgrade_land、vip_plant | — |
| runMainLoopOnce @ 137011 | — | — | — |
| onPluginStart @ 137279 | — | farm_enable | — |
| 回调 #0 @ 137628 | — | — | — |
| getShowData @ 138457 | — | — | — |
| searchCrop @ 140225 | — | — | — |
| getVipLandInfo @ 140432 | — | — | — |
| getVipGardenIndex @ 140766 | — | — | — |
| vipPlant @ 141070 | — | — | — |
| vipHarvest @ 141315 | — | — | — |
| vipScarify @ 141535 | — | — | — |
| vipFertilize @ 141760 | — | — | — |
| 回调 #0 @ 142056 | — | — | — |
| 回调 #0 @ 142102 | — | — | — |
| 回调 #0 @ 142161 | — | — | — |
| getVipShowData @ 143203 | — | — | — |
| 模块入口 @ 145676（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、timestamp、time、cache、delay。

### [src/model.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/src/model.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 模块入口 @ 211（字节码） | — | — | — |

### [src/request.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/src/request.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| buildActpostRequest @ 547 | — | — | posturl |
| actpost @ 1475 | — | — | — |
| actpostQuiet @ 2484 | — | — | — |
| 模块入口 @ 2656（字节码） | — | — | — |

从 Shark 宿主导入 request、delay、logger。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| buildActpostRequest @ 547 | — | posturl | postdata | — | — |

### [src/slim-state.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/src/slim-state.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| slimCropConfig @ 867 | — | — | — |
| slimCropParamConfig @ 1171 | — | — | — |
| slimSeedItem @ 1414 | — | — | — |
| slimCropItem @ 1684 | — | — | — |
| slimToolItem @ 1870 | — | — | — |
| slimZuanInfo @ 2055 | — | — | — |
| 回调 #0 @ 2296 | — | — | — |
| slimJieqiInfo @ 2420 | — | — | — |
| slimJudgeInfo @ 2661 | — | — | — |
| 回调 #0 @ 2810 | — | — | — |
| 回调 #0 @ 2958 | — | — | — |
| slimYingyangyeInfo @ 3206 | — | — | — |
| slimLand @ 3893 | — | — | — |
| 回调 #0 @ 4205 | — | — | — |
| slimFarmIndex @ 4451 | — | — | — |
| 模块入口 @ 4967（字节码） | — | — | — |

### [src/utils.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/src/utils.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| expToGrade @ 647 | — | — | — |
| gradeToExp @ 763 | — | — | — |
| expToBar @ 921 | — | — | — |
| getBigNum @ 1459 | — | — | — |
| fmtsec @ 2000 | — | — | — |
| fmtdt @ 2351 | — | — | — |
| addzero @ 2611 | — | — | — |
| idState @ 3297 | — | — | — |
| 模块入口 @ 4397（字节码） | — | — | — |

从 Shark 宿主导入 time。

### [src/xiaoxian/config.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/src/xiaoxian/config.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 模块入口 @ 205（字节码） | — | — | — |

### [src/xiaoxian/handle.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/src/xiaoxian/handle.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 309 | — | — | — |
| 回调 #0 @ 429 | — | — | — |
| 模块入口 @ 513（字节码） | — | — | — |

从 Shark 宿主导入 handle、player、logger。

### [src/xiaoxian/logic.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%8A%A9%E6%89%8B%5B%E6%AF%9B%E5%B7%B4%E9%A9%AC%5D%400.7.5/src/xiaoxian/logic.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| formatValidTime @ 2148 | — | — | — |
| offerToImmortal @ 3115 | '供奉好友【' + qqList[i] + '】的' + typeName、删除该好友 | xiaoxian_delete_friend | {!nc}cgi_farm_sx_dedicate、{!nc}cgi_farm_friend |
| 回调 #0 @ 4902 | — | — | — |
| 回调 #0 @ 4943 | — | — | — |
| dedicateToFriends @ 5656 | 获取好友、'查看好友【' + friUinQQ[i] + '】的守护小仙' | xiaoxian_dedicate | {!nc}cgi_farm_getFriendList、{!nc}cgi_farm_sx_dedicate_list |
| getOwnXiaoxianMoney @ 7554 | 查看我的小仙 | — | {!nc}cgi_farm_sx_get_money |
| 回调 #0 @ 8024 | — | — | — |
| 回调 #0 @ 8065 | — | — | — |
| addFriendsWithImmortals @ 8833 | 查看好友推荐列表、查看推荐好友信息、'向玩家【' + friendUins[i] + '】发送好友请求' | xiaoxian_add_friends、xiaoxian_interval | {!nc}cgi_farm_friend、{!nc}cgi_farm_getFriendList、{!nc}cgi_farm_sx_dedicate_list |
| xiaoxianMain @ 11072 | — | xiaoxian_modules、xiaoxian_add_friends | — |
| 回调 #0 @ 11655 | IMMORTAL_TYPES[id]?.name \|\| '未知' | — | — |
| getXiaoxianShowData @ 12154 | 查看当前小仙、IMMORTAL_TYPES[id]?.name \|\| '未知'、currentId ? (IMMORTAL_TYPES[currentId]?.name \|\| '未知') : '无' | — | {!nc}cgi_farm_sx_list |
| refreshXiaoxian @ 13246 | 刷新小仙 | — | {!nc}cgi_farm_sx_ref |
| 模块入口 @ 13606（字节码） | — | — | — |

从 Shark 宿主导入 request、delay、logger、player、timestamp。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| offerToImmortal @ 3115 | '供奉好友【' + qqList[i] + '】的' + typeName | {!nc}cgi_farm_sx_dedicate | { ownerId: uidList[i] } | — | i &lt; uidList.length && dedicate.ecode == -10000 |
| offerToImmortal @ 3115 | 删除该好友 | {!nc}cgi_farm_friend | { act: 'del', fuin: qqList[i] } | — | i &lt; uidList.length && !(dedicate.ecode == 0) && dedicate.ecode == -10002 && player.rule.xiaoxian_delete_friend === true |
| dedicateToFriends @ 5656 | 获取好友 | {!nc}cgi_farm_getFriendList | { mod: 'friend' } | — | — |
| dedicateToFriends @ 5656 | '查看好友【' + friUinQQ[i] + '】的守护小仙' | {!nc}cgi_farm_sx_dedicate_list | { ownerId: friUid[i], f: 1 } | — | i &lt; friUid.length && guardianImmortal.ecode != 0 |
| getOwnXiaoxianMoney @ 7554 | 查看我的小仙 | {!nc}cgi_farm_sx_get_money | {} | — | — |
| addFriendsWithImmortals @ 8833 | 查看好友推荐列表 | {!nc}cgi_farm_friend | { act: 's', id: 6 } | — | true && nik &lt; 10 && recommendFriends.ecode != 0 |
| addFriendsWithImmortals @ 8833 | 查看推荐好友信息 | {!nc}cgi_farm_getFriendList | { uinlist: uinList } | — | true && nik &lt; 10 |
| addFriendsWithImmortals @ 8833 | — | {!nc}cgi_farm_sx_dedicate_list | { ownerId: friendUids[i], f: 2 } | — | true && nik &lt; 10 && i &lt; friendUids.length && dedicateList.ecode != 0 |
| addFriendsWithImmortals @ 8833 | '向玩家【' + friendUins[i] + '】发送好友请求' | {!nc}cgi_farm_friend | { act: 'invit', fuin: friendUins[i] } | — | true && nik &lt; 10 && i &lt; friendUids.length && dedicateList.id != 0 && dedicateList.validTime &gt; getFarmTime && (module == 4 && dedicateList.id == 92004) \|\| (module == 3 && dedicateList.id == 92003) \|\| (module == 2 && dedicateList.id == 92002) \|\| (module == 1 && dedicateList.id == 92001) |
| getXiaoxianShowData @ 12154 | 查看当前小仙 | {!nc}cgi_farm_sx_list | {} | — | — |
| refreshXiaoxian @ 13246 | 刷新小仙 | {!nc}cgi_farm_sx_ref | {} | — | — |

<a id="plugin-06"></a>

## 6　农场土地种植[戒]@1.6.3

### [handle.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%9C%9F%E5%9C%B0%E7%A7%8D%E6%A4%8D%5B%E6%88%92%5D%401.6.3/handle.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 1906 | — | — | — |
| 回调 #0 @ 5337 | — | — | — |
| 回调 #0 @ 6726 | — | — | — |
| 回调 #0 @ 8255 | — | — | — |
| 模块入口 @ 8728（字节码） | — | — | — |

从 Shark 宿主导入 cache、handle、logger、player、timestamp、utils。

### [main.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%9C%9F%E5%9C%B0%E7%A7%8D%E6%A4%8D%5B%E6%88%92%5D%401.6.3/main.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 模块入口 @ 136（字节码） | — | — | — |

从 Shark 宿主导入 delay、player。

### [src/logic.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%9C%9F%E5%9C%B0%E7%A7%8D%E6%A4%8D%5B%E6%88%92%5D%401.6.3/src/logic.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 6469 | — | gloveHarvest | — |
| 回调 #0 @ 6626 | — | — | — |
| 回调 #0 @ 6794 | — | — | — |
| 回调 #0 @ 7070 | — | — | — |
| 回调 #0 @ 7142 | — | — | — |
| 回调 #0 @ 7212 | — | — | — |
| 回调 #0 @ 7277 | — | — | — |
| 回调 #0 @ 7351 | — | — | — |
| 回调 #0 @ 7425 | — | — | — |
| 回调 #0 @ 7499 | — | — | — |
| 回调 #0 @ 7572 | — | — | — |
| 回调 #0 @ 7645 | — | — | — |
| 回调 #0 @ 7743 | — | — | — |
| 回调 #0 @ 7810 | — | — | — |
| 回调 #0 @ 7915 | — | — | — |
| 回调 #0 @ 7971 | — | — | — |
| 回调 #0 @ 8027 | — | — | — |
| 回调 #0 @ 8083 | — | — | — |
| 回调 #0 @ 8137 | — | — | — |
| 回调 #0 @ 8258 | — | — | — |
| 回调 #0 @ 8393 | — | — | — |
| 回调 #0 @ 8650 | — | gloveHarvest | — |
| 回调 #0 @ 9046 | — | — | — |
| 回调 #0 @ 9113 | — | — | — |
| 回调 #0 @ 9219 | — | — | — |
| 回调 #0 @ 9273 | — | — | — |
| 回调 #0 @ 9367 | — | — | — |
| 回调 #0 @ 9471 | — | — | — |
| main @ 13811 | — | gloveHarvest、gloveHarvestDate、eradicate、operateLand、delayHarvest、autoBuySeeds、instantCooked、instantCookedTwo、instantCookedTwoDate、fertilizeMode、fertilizeInterval、fertilizeToolId、toolId、gloveHarvestJie | — |
| act @ 31858 | — | — | — |
| harvest @ 32997 | — | — | — |
| eradicate @ 34660 | — | — | — |
| 回调 #0 @ 35372 | — | — | — |
| planting @ 35730 | — | — | — |
| 回调 #0 @ 36526 | — | — | — |
| fertilization @ 36758 | — | — | — |
| backpack @ 37439 | — | — | — |
| 回调 #0 @ 37933 | — | — | — |
| buySeeds @ 38304 | — | — | — |
| getOrder @ 39250 | — | — | — |
| operateLand @ 39882 | — | — | — |
| landOperations @ 40943 | — | — | — |
| 回调 #0 @ 41888 | — | — | — |
| 回调 #0 @ 41959 | — | — | — |
| 回调 #0 @ 42107 | — | — | — |
| 回调 #0 @ 42178 | — | — | — |
| 回调 #0 @ 42346 | — | — | — |
| 回调 #0 @ 42468 | — | — | — |
| 回调 #0 @ 42947 | — | — | — |
| 回调 #0 @ 43002 | — | — | — |
| 回调 #0 @ 43078 | — | — | — |
| 回调 #0 @ 43157 | — | — | — |
| 回调 #0 @ 43240 | — | — | — |
| 回调 #0 @ 43343 | — | — | — |
| 回调 #0 @ 43403 | — | — | — |
| seedIDRequiredForPlanting @ 45680 | — | planting_rules、priorityPlanting、priorityMissingFruit、getJieQiSeed、purchaseJieQi、purchaseJieQiLimit、autoBuySeeds | — |
| 回调 #0 @ 54757 | — | — | — |
| 回调 #0 @ 54896 | — | — | — |
| sortSeedListByAmount @ 55083 | — | — | — |
| 回调 #0 @ 55645 | — | — | — |
| 回调 #0 @ 55763 | — | — | — |
| 回调 #0 @ 56040 | — | — | — |
| sortSeedListByMissingFruits @ 57010 | — | — | — |
| 回调 #0 @ 58694 | — | — | — |
| 回调 #0 @ 58753 | — | — | — |
| 回调 #0 @ 58808 | — | — | — |
| 回调 #0 @ 58895 | — | — | — |
| 回调 #0 @ 58956 | — | — | — |
| 回调 #0 @ 59167 | — | — | — |
| 回调 #0 @ 59228 | — | — | — |
| resolveSeedByPlanIndex @ 60106 | — | autoBuySeeds | — |
| 回调 #0 @ 63115 | — | — | — |
| isNumberInRange @ 63454 | — | autoBuySeeds | — |
| 回调 #0 @ 64717 | — | — | — |
| 回调 #0 @ 64872 | — | — | — |
| getJieQiInfo @ 65463 | — | — | — |
| 回调 #0 @ 67161 | — | — | — |
| automaticallyUpgradeTheLand @ 68176 | 红土地、黑土地、金土地、紫晶土地、蓝晶土地、黑晶土地 | upgradeTheLand | cgi_farm_upgrade、cgi_farm_upgrade_black、cgi_farm_upgrade_gold_land、cgi_farm_upgrade_zi、cgi_farm_upgrade_lan、cgi_farm_upgrade_newblack |
| 回调 #0 @ 71000 | — | — | — |
| generateSequence @ 71057 | — | — | — |
| 回调 #0 @ 71246 | — | — | — |
| useProps @ 71633 | — | — | — |
| getProps @ 72535 | — | — | — |
| getJieQiBuyInfo @ 73164 | — | — | — |
| getStarDiamonds @ 73831 | — | — | — |
| 回调 #0 @ 74490 | — | — | — |
| 回调 #0 @ 74589 | — | — | — |
| 回调 #0 @ 74683 | — | — | — |
| 回调 #0 @ 74834 | — | — | — |
| 回调 #0 @ 75032 | — | — | — |
| 回调 #0 @ 75099 | — | — | — |
| automaticFertilization @ 75833 | — | — | — |
| 回调 #0 @ 78539 | — | — | — |
| 回调 #0 @ 78638 | — | — | — |
| 回调 #0 @ 78732 | — | — | — |
| 回调 #0 @ 78883 | — | — | — |
| 回调 #0 @ 79081 | — | — | — |
| 回调 #0 @ 79148 | — | — | — |
| secondsRipeTime @ 79839 | — | — | — |
| 回调 #0 @ 82438 | — | — | — |
| timeFertilizes @ 82656 | — | — | — |
| 模块入口 @ 83107（字节码） | — | — | — |

从 Shark 宿主导入 cache、delay、logger、player、request、time、timestamp、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| automaticallyUpgradeTheLand @ 68176 | 红土地 | cgi_farm_upgrade | — | — | player.rule.upgradeTheLand && player.rule.upgradeTheLand.length &gt; 0 |
| automaticallyUpgradeTheLand @ 68176 | 黑土地 | cgi_farm_upgrade_black | — | — | player.rule.upgradeTheLand && player.rule.upgradeTheLand.length &gt; 0 |
| automaticallyUpgradeTheLand @ 68176 | 金土地 | cgi_farm_upgrade_gold_land | — | — | player.rule.upgradeTheLand && player.rule.upgradeTheLand.length &gt; 0 |
| automaticallyUpgradeTheLand @ 68176 | 紫晶土地 | cgi_farm_upgrade_zi | — | — | player.rule.upgradeTheLand && player.rule.upgradeTheLand.length &gt; 0 |
| automaticallyUpgradeTheLand @ 68176 | 蓝晶土地 | cgi_farm_upgrade_lan | — | — | player.rule.upgradeTheLand && player.rule.upgradeTheLand.length &gt; 0 |
| automaticallyUpgradeTheLand @ 68176 | 黑晶土地 | cgi_farm_upgrade_newblack | — | — | player.rule.upgradeTheLand && player.rule.upgradeTheLand.length &gt; 0 |

### [src/simpleCrypto.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%9C%9F%E5%9C%B0%E7%A7%8D%E6%A4%8D%5B%E6%88%92%5D%401.6.3/src/simpleCrypto.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 736 | — | — | — |
| 回调 #0 @ 5338 | — | — | — |
| 回调 #0 @ 5718 | — | — | — |
| 回调 #0 @ 6200 | — | — | — |
| 回调 #0 @ 6921 | — | — | — |
| 回调 #0 @ 8098 | — | — | — |
| 回调 #0 @ 8359 | — | — | — |
| 回调 #0 @ 9053 | — | — | — |
| 模块入口 @ 10029（字节码） | — | — | — |

### [src/utils.jsc](../_shark/%E5%86%9C%E5%9C%BA%E5%9C%9F%E5%9C%B0%E7%A7%8D%E6%A4%8D%5B%E6%88%92%5D%401.6.3/src/utils.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 575 | — | — | — |
| checkAuth @ 958 | — | — | — |
| actpost @ 2424 | — | — | posturl |
| actpostByOne @ 3853 | — | — | posturl |
| 模块入口 @ 4804（字节码） | — | — | — |

从 Shark 宿主导入 request、delay、player、handle、logger、timestamp。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| actpost @ 2424 | action | posturl | _postdata | — | — |

<a id="plugin-07"></a>

## 7　守卫装备管理[佚名]@1.0.0

### [main.jsc](../_shark/%E5%AE%88%E5%8D%AB%E8%A3%85%E5%A4%87%E7%AE%A1%E7%90%86%5B%E4%BD%9A%E5%90%8D%5D%401.0.0/main.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 6122 | — | — | — |
| heroName @ 6476 | — | — | — |
| 回调 #0 @ 6858 | — | — | — |
| 回调 #0 @ 7026 | — | — | — |
| getExcludeQualities @ 7192 | — | excludeQualities | — |
| 回调 #0 @ 7523 | — | — | — |
| delayResolve @ 7559 | — | — | — |
| 回调 #0 @ 7692 | — | — | — |
| delayReject @ 7739 | — | — | — |
| withTimeout @ 7925 | — | — | — |
| raceTaskTimeout @ 8172 | — | — | — |
| parseRes @ 8604 | — | — | — |
| fetchWithRetry @ 9373 | — | — | {!nc}magicquery |
| fetchHeroes @ 10202 | — | — | — |
| fetchEquips @ 10581 | — | — | — |
| syncData @ 11206 | — | — | — |
| 回调 #0 @ 12022 | — | — | — |
| 回调 #0 @ 12084 | — | — | — |
| getWornGroups @ 12294 | — | — | — |
| exchangeEquip @ 12957 | — | — | {!nc}magicexchange |
| 回调 #0 @ 13790 | — | — | — |
| unequipWithVerify @ 14241 | — | — | — |
| equipEquip @ 15475 | — | — | — |
| fmtEquipObj @ 15874 | — | — | — |
| 回调 #0 @ 16457 | — | — | — |
| fmtEquip @ 16717 | — | — | — |
| 回调 #0 @ 17252 | — | — | — |
| logWornReport @ 17764 | — | — | — |
| 回调 #0 @ 18769 | — | — | — |
| 回调 #0 @ 18912 | — | — | — |
| 回调 #0 @ 19032 | — | — | — |
| doUnequipBatch @ 19911 | — | — | — |
| 回调 #0 @ 22395 | — | — | — |
| 回调 #0 @ 22772 | — | — | — |
| 回调 #0 @ 22838 | — | — | — |
| 回调 #0 @ 23022 | — | — | — |
| 回调 #0 @ 23983 | — | — | — |
| 回调 #0 @ 24542 | — | — | — |
| 回调 #0 @ 25127 | — | — | — |
| 回调 #0 @ 26443 | — | — | — |
| 回调 #0 @ 26907 | — | — | — |
| 回调 #0 @ 28189 | — | — | — |
| 回调 #0 @ 28258 | — | — | — |
| 回调 #0 @ 28726 | — | — | — |
| 回调 #0 @ 30048 | — | — | — |
| 回调 #0 @ 30691 | — | — | — |
| 回调 #0 @ 32154 | — | — | — |
| runMain @ 32440 | — | — | — |
| 模块入口 @ 33127（字节码） | — | — | — |

从 Shark 宿主导入 delay、logger、player、request、handle。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| fetchWithRetry @ 9373 | tag | {!nc}magicquery | data | — | attempt &lt;= 3 |
| exchangeEquip @ 12957 | tagName | {!nc}magicexchange | { act: '2010040', heroindex: aHeroIndex, op: aOp, equipindex: aEquipIndex, type: aEquipType, version: player.version } | — | — |

<a id="plugin-08"></a>

## 8　宝石合成[佚名]@1.1.0

### [main.jsc](../_shark/%E5%AE%9D%E7%9F%B3%E5%90%88%E6%88%90%5B%E4%BD%9A%E5%90%8D%5D%401.1.0/main.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 4147 | — | — | — |
| 回调 #0 @ 4477 | — | — | — |
| 回调 #0 @ 4627 | — | — | — |
| 回调 #0 @ 4878 | — | — | — |
| 回调 #0 @ 5396 | — | — | — |
| 回调 #0 @ 5710 | — | — | — |
| 回调 #0 @ 6322 | — | — | — |
| 回调 #0 @ 7022 | — | — | — |
| 回调 #0 @ 7694 | — | — | — |
| 回调 #0 @ 8052 | — | — | — |
| 回调 #0 @ 8129 | — | — | — |
| 回调 #0 @ 8200 | — | — | — |
| 回调 #0 @ 8580 | — | — | — |
| 回调 #0 @ 9415 | — | — | — |
| 回调 #0 @ 9817 | — | — | — |
| 回调 #0 @ 10190 | — | — | — |
| 回调 #0 @ 10267 | — | — | — |
| 回调 #0 @ 10338 | — | — | — |
| parseRules @ 11163 | — | gemTypes、gemTargetLv、roundGap、embedOn、ignoreNames、ungemThreshold、embedLv、fallbackToLowLv、priorityHeroes | — |
| requestWithRetry @ 13053 | — | — | — |
| 回调 #0 @ 14312 | — | — | — |
| 回调 #0 @ 14540 | 宝石数量查询 | — | {!nc}magicquery?act=2010058 |
| 回调 #0 @ 14802 | `宝石合成${gemName(id)}(op=${op})` | — | {!nc}magicexchange?act=2010072 |
| gemOpReq @ 15298 | `宝石操作 eid=${eid} place=${place} gemid=${gemid}` | — | {!nc}magicexchange?act=2010074 |
| 回调 #0 @ 16149 | `装备查询${heroIndex !== null && heroIndex !== undefined ? `(守卫${heroIndex})` : ''}` | — | {!nc}magicquery?act=2010039 |
| 回调 #0 @ 16487 | `守卫${heroIndex}一键镶嵌` | — | {!nc}magicexchange?act=2010076 |
| applyBag @ 16876 | — | — | — |
| decBag @ 17370 | — | — | — |
| incBag @ 17597 | — | — | — |
| 回调 #0 @ 17737 | — | — | — |
| 回调 #0 @ 17806 | — | — | — |
| 回调 #0 @ 17910 | — | — | — |
| fetchBagSnapshot @ 18272 | — | — | — |
| synthOnce @ 19631 | — | — | — |
| synthBatch @ 21040 | — | — | — |
| equipPriority @ 21569 | — | — | — |
| 回调 #0 @ 22003 | — | — | — |
| 回调 #0 @ 22088 | — | — | — |
| 回调 #0 @ 22299 | — | — | — |
| getHeroEquips @ 22501 | — | — | — |
| pickBestGem @ 23052 | — | — | — |
| updateEquipGemSnapshot @ 23842 | — | — | — |
| 回调 #0 @ 24359 | — | — | — |
| 回调 #0 @ 24464 | — | — | — |
| embedHero @ 25675 | — | — | — |
| 回调 #0 @ 28786 | — | — | — |
| 回调 #0 @ 28891 | — | — | — |
| ungemHeroEquips @ 29946 | — | — | — |
| synthRound @ 32859 | — | — | — |
| 回调 #0 @ 34232 | — | — | — |
| runMain @ 34848 | — | — | — |
| 模块入口 @ 36372（字节码） | — | — | — |

从 Shark 宿主导入 delay、logger、player、request、timestamp、handle。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| 回调 #0 @ 14540 | 宝石数量查询 | {!nc}magicquery?act=2010058 | { ...buildBaseData() } | — | — |
| 回调 #0 @ 14802 | `宝石合成${gemName(id)}(op=${op})` | {!nc}magicexchange?act=2010072 | { ...buildBaseData(), op, id } | — | — |
| gemOpReq @ 15298 | `宝石操作 eid=${eid} place=${place} gemid=${gemid}` | {!nc}magicexchange?act=2010074 | { ...buildBaseData(), eid, place, gemid } | — | attempt &lt;= OP_RETRY |
| 回调 #0 @ 16149 | `装备查询${heroIndex !== null && heroIndex !== undefined ? `(守卫${heroIndex})` : ''}` | {!nc}magicquery?act=2010039 | { ...buildBaseData(), heroindex: heroIndex } | — | — |
| 回调 #0 @ 16487 | `守卫${heroIndex}一键镶嵌` | {!nc}magicexchange?act=2010076 | { ...buildBaseData(), heroindex: heroIndex } | — | — |

<a id="plugin-09"></a>

## 9　家族科技升级[佚名]@1.0.0

### [main.jsc](../_shark/%E5%AE%B6%E6%97%8F%E7%A7%91%E6%8A%80%E5%8D%87%E7%BA%A7%5B%E4%BD%9A%E5%90%8D%5D%401.0.0/main.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| addLog @ 3196 | — | — | — |
| getRule @ 3539 | — | — | — |
| getReservePoint @ 3850 | — | — | — |
| 回调 #0 @ 4252 | — | — | — |
| 回调 #0 @ 4309 | — | — | — |
| parseTechSpecs @ 5064 | — | — | — |
| baseParams @ 7379 | — | — | — |
| 回调 #0 @ 7802 | — | — | — |
| 回调 #0 @ 8002 | — | — | — |
| requestWithTimeout @ 8421 | — | — | — |
| getIndex @ 9252 | — | — | — |
| techUp @ 9611 | — | — | — |
| getCoupon @ 10246 | — | — | — |
| readTechInfo @ 11215 | — | — | — |
| 回调 #0 @ 11765 | — | — | — |
| refreshLevels @ 12107 | — | — | — |
| doUpgrade @ 14085 | — | — | — |
| 回调 #0 @ 17772 | — | — | — |
| runTask @ 18569 | — | — | — |
| runMain @ 21312 | — | — | — |
| getShowData @ 22189 | — | — | — |
| manualUpgrade @ 22434 | — | — | — |
| 模块入口 @ 22851（字节码） | — | — | — |

从 Shark 宿主导入 delay、logger、player、request。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| requestWithTimeout @ 8421 | name | url | data | — | — |

### [src/utils.jsc](../_shark/%E5%AE%B6%E6%97%8F%E7%A7%91%E6%8A%80%E5%8D%87%E7%BA%A7%5B%E4%BD%9A%E5%90%8D%5D%401.0.0/src/utils.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| fuzzyMatch @ 355 | — | — | — |
| 回调 #0 @ 815 | — | — | — |
| parseKeywords @ 894 | — | — | — |
| clamp @ 1160 | — | — | — |
| parseIntSafe @ 1388 | — | — | — |
| 模块入口 @ 1512（字节码） | — | — | — |

<a id="plugin-10"></a>

## 10　梦幻竞技场[戒]@1.3.2

### [handle.jsc](../_shark/%E6%A2%A6%E5%B9%BB%E7%AB%9E%E6%8A%80%E5%9C%BA%5B%E6%88%92%5D%401.3.2/handle.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 1112 | 无限PK次数 | pk_num | {!nc}cgi_ios_mine?act=qh&eid=218&id=81 |
| 回调 #0 @ 2093 | — | group1、group2、group3 | — |
| 回调 #0 @ 3025 | — | — | — |
| 回调 #0 @ 3129 | — | — | — |
| 回调 #0 @ 3285 | — | — | — |
| 回调 #0 @ 3441 | — | — | — |
| 回调 #0 @ 4073 | — | — | — |
| 回调 #0 @ 5690 | — | excludeQQs | — |
| 回调 #0 @ 6035 | — | — | — |
| 模块入口 @ 6253（字节码） | — | — | — |

从 Shark 宿主导入 delay、handle、logger、player、request。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| 回调 #0 @ 1112 | 无限PK次数 | {!nc}cgi_ios_mine?act=qh&eid=218&id=81 | — | — | num &gt; 0 && i &lt; num |

### [main.jsc](../_shark/%E6%A2%A6%E5%B9%BB%E7%AB%9E%E6%8A%80%E5%9C%BA%5B%E6%88%92%5D%401.3.2/main.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 模块入口 @ 272（字节码） | — | — | — |

从 Shark 宿主导入 logger、player。

### [simpleCrypto.jsc](../_shark/%E6%A2%A6%E5%B9%BB%E7%AB%9E%E6%8A%80%E5%9C%BA%5B%E6%88%92%5D%401.3.2/simpleCrypto.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 732 | — | — | — |
| 回调 #0 @ 5334 | — | — | — |
| 回调 #0 @ 5714 | — | — | — |
| 回调 #0 @ 6196 | — | — | — |
| 回调 #0 @ 6917 | — | — | — |
| 回调 #0 @ 8094 | — | — | — |
| 回调 #0 @ 8355 | — | — | — |
| 回调 #0 @ 9049 | — | — | — |
| 模块入口 @ 10025（字节码） | — | — | — |

### [src/logic.jsc](../_shark/%E6%A2%A6%E5%B9%BB%E7%AB%9E%E6%8A%80%E5%9C%BA%5B%E6%88%92%5D%401.3.2/src/logic.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| main @ 3425 | — | encrypted、time | — |
| isRank @ 4446 | — | encrypted、rank_refreshTime | — |
| 回调 #0 @ 5668 | — | — | — |
| 回调 #0 @ 5824 | — | — | — |
| getRankList @ 6427 | — | encrypted、refreshTime、specify_qq | — |
| pkMain @ 8533 | — | power、excludeQQs | — |
| getTeam @ 11111 | — | — | — |
| pkOpponent @ 11774 | — | — | {!nc}cgi_dreamy_arena |
| getRank @ 12888 | — | — | — |
| 回调 #0 @ 13297 | — | pkQQNumber | — |
| 回调 #0 @ 13457 | — | pkQQNumber | — |
| 回调 #0 @ 13621 | — | — | — |
| 回调 #0 @ 13883 | — | pkIndex | — |
| 回调 #0 @ 14014 | — | pkIndex | — |
| 回调 #0 @ 14153 | — | pkIndex | — |
| 回调 #0 @ 14237 | — | — | — |
| winTheFirstPlace @ 17715 | — | encrypted、startTime、endTime、pkIndex、pkQQNumber、pkQQPower、attack、pkTime、is_pk_qq、monthReward、pkPower | — |
| 回调 #0 @ 30100 | — | pkIndex、pkQQNumber | — |
| 回调 #0 @ 30286 | — | — | — |
| 回调 #0 @ 30523 | — | scopePower、scope、approaching | — |
| 回调 #0 @ 30699 | — | — | — |
| automaticRefresh @ 32024 | — | pkIndex、pkQQNumber、scope、scopePower、approaching | — |
| 回调 #0 @ 35945 | — | — | — |
| 回调 #0 @ 36038 | — | — | — |
| viewHistoricalRecords @ 36149 | — | — | — |
| wuXianPk @ 36573 | 无限PK次数 | — | {!nc}cgi_ios_mine?act=qh&eid=218&id=81 |
| automaticTeam @ 37883 | — | encrypted、auto_team、autoTime、up_team、upTime | — |
| setTeam @ 40705 | — | group1、group2、group3 | — |
| 模块入口 @ 41445（字节码） | — | — | — |

从 Shark 宿主导入 cache、delay、logger、player、request、time、timestamp。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| pkOpponent @ 11774 | action | {!nc}cgi_dreamy_arena | { act: "pk", team: 1, idx: idx, destuin: destuin, uinY: player.uin, uIdx: player.uid, revenge: revenge } | — | pf |
| wuXianPk @ 36573 | 无限PK次数 | {!nc}cgi_ios_mine?act=qh&eid=218&id=81 | — | — | num &gt; 0 && i &lt; num |

### [src/miningTime.jsc](../_shark/%E6%A2%A6%E5%B9%BB%E7%AB%9E%E6%8A%80%E5%9C%BA%5B%E6%88%92%5D%401.3.2/src/miningTime.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| calculateCrystallizationProperties @ 2442 | — | — | — |
| 回调 #0 @ 3432 | — | — | — |
| 回调 #0 @ 3490 | — | — | — |
| 回调 #0 @ 3569 | — | — | — |
| 回调 #0 @ 3660 | — | — | — |
| 回调 #0 @ 3762 | — | — | — |
| 回调 #0 @ 3990 | — | — | — |
| getMiningTime @ 9207 | — | encrypted | — |
| getMinerInfo @ 23802 | — | — | — |
| 回调 #0 @ 24053 | — | — | — |
| 回调 #0 @ 24122 | — | — | — |
| equipmentAttributes @ 25148 | — | — | — |
| 回调 #0 @ 27422 | — | — | — |
| 回调 #0 @ 27566 | — | — | — |
| findMinerInfo @ 27695 | — | — | — |
| 回调 #0 @ 28243 | — | — | — |
| 回调 #0 @ 28392 | — | — | — |
| findEquipInfo @ 28516 | — | — | — |
| 模块入口 @ 28954（字节码） | — | — | — |

从 Shark 宿主导入 logger、player、request、utils。

### [utils.jsc](../_shark/%E6%A2%A6%E5%B9%BB%E7%AB%9E%E6%8A%80%E5%9C%BA%5B%E6%88%92%5D%401.3.2/utils.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 1074 | — | — | — |
| checkAuth @ 1568 | — | — | — |
| actpost @ 3224 | — | — | posturl |
| scheduleNextExecution @ 4354 | — | — | — |
| calculateNextExecution @ 5308 | — | — | — |
| startScheduling @ 6126 | — | — | — |
| 回调 #0 @ 6488 | — | — | — |
| 回调 #0 @ 6687 | — | — | — |
| 回调 #0 @ 6904 | — | — | — |
| createDailyScheduler @ 7173 | — | — | — |
| 模块入口 @ 9851（字节码） | — | — | — |

从 Shark 宿主导入 delay、handle、logger、player、request、time、timestamp、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| actpost @ 3224 | action | posturl | postdata | — | — |

<a id="plugin-11"></a>

## 11　活动[戒]@2.7.1

### [main.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/main.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 7504 | — | — | — |
| executeActivity @ 8325 | — | — | — |
| executeActivityUntilNotFailed @ 9208 | — | earlyWarningTips | — |
| 模块入口 @ 10099（字节码） | — | — | — |

从 Shark 宿主导入 delay、logger、handle、warning、player。

### [src/ActivityFuShengRuoMeng.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/ActivityFuShengRuoMeng.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 2941 | `查看${activityName}信息`、`查看${activityName}当前邀请信息`、浮生若梦活动中搜寻一次、`浮生若梦活动中邀请好友[qq:${qq}]`、`浮生若梦活动中[${type == 1 ? '同意' : '拒绝'}]好友[${res.name} qq:${res.uin}]的邀请` | fsrm | {!nc}query、{!nc}cgi_farm_friend、{!nc}exchange |
| 模块入口 @ 7546（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、cache。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 2941 | `查看${activityName}信息` | {!nc}query | { act: '2211001' } | retryCount: 3 | — |
| activityLogic @ 2941 | `查看${activityName}当前邀请信息` | {!nc}cgi_farm_friend | { act: 'actindex' } | retryCount: 3 | — |
| activityLogic @ 2941 | 浮生若梦活动中搜寻一次 | {!nc}exchange | { act: '2211002', } | — | player.rule.fsrm.auto_search && counter &lt; 100 |
| activityLogic @ 2941 | `浮生若梦活动中邀请好友[qq:${qq}]` | {!nc}cgi_farm_friend | { act: 'actshare', fuin: qq, } | — | — |
| activityLogic @ 2941 | `浮生若梦活动中[${type == 1 ? '同意' : '拒绝'}]好友[${res.name} qq:${res.uin}]的邀请` | {!nc}cgi_farm_friend | { act: 'actapply', type: type, fuin: res.uin, } | — | — |

### [src/ActivitySheJianMeiShi.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/ActivitySheJianMeiShi.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 2118 | `查看${activityName}信息` | sjms | {!nc}act_ios_tt |
| doGetTili @ 3807 | 领取每日赠送的体力与智慧点 | sjms | {!nc}act_ios_tt |
| getLeftNeedTiLi @ 4582 | — | — | — |
| getLeftGetTili @ 4981 | — | — | — |
| canRepeatCook @ 5183 | — | sjms | — |
| getTotalCookCount @ 5502 | — | — | — |
| doCook @ 6625 | — | sjms | {!nc}act_ios_tt |
| doRefresh @ 9744 | 重新寻找食谱、`查看${activityName}信息` | sjms | {!nc}act_ios_tt |
| doDelete @ 11540 | `[${typestr}]删除当前食谱${activityData.p_id}-${activityData.p_sid}` | sjms | {!nc}act_ios_tt |
| doGetXunZhangGift @ 13859 | 使用[勋章x30]兑换一个礼盒 | sjms | {!nc}act_ios_tt |
| doGetMeiShiLiBao @ 15064 | `领取美食礼包${giftId}` | sjms | {!nc}act_ios_tt |
| doGetDianLiangLiBao @ 16599 | `领取点亮礼包${pid}` | sjms | {!nc}act_ios_tt |
| 模块入口 @ 17627（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、cache、timestamp。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 2118 | `查看${activityName}信息` | {!nc}act_ios_tt | { act: 'index', platform: 13, } | retryCount: 3 | — |
| doGetTili @ 3807 | 领取每日赠送的体力与智慧点 | {!nc}act_ios_tt | { act: 'get', platform: 13, } | — | — |
| doCook @ 6625 | `[${typeStr}]制作美食${activityData.p_id}-${ activityData.p_sid }, 总进度: ${totalCookCount} =&gt; ${ isCooked ? totalCookCount : totalCookCount + 1 } 可用体力: ${leftTotalTili} =&gt; ${leftTotalTili - tili} 还需体力: ${leftNeedTili} =&gt; ${ isCooked ? leftNeedTili : leftNeedTili - tili }` | {!nc}act_ios_tt | { act: 'harvest', platform: 13, } | retryCount: 3 | — |
| doRefresh @ 9744 | 重新寻找食谱 | {!nc}act_ios_tt | { act: 'plant', platform: 13, } | — | — |
| doDelete @ 11540 | `[${typestr}]删除当前食谱${activityData.p_id}-${activityData.p_sid}` | {!nc}act_ios_tt | { act: 'cancel', platform: 13, } | — | — |
| doGetXunZhangGift @ 13859 | 使用[勋章x30]兑换一个礼盒 | {!nc}act_ios_tt | { act: 'random', platform: 13, } | — | counter &lt; 100 |
| doGetMeiShiLiBao @ 15064 | `领取美食礼包${giftId}` | {!nc}act_ios_tt | { act: 'ex', id: giftId, platform: 13, } | — | giftIdx &lt;= 3 |
| doGetDianLiangLiBao @ 16599 | `领取点亮礼包${pid}` | {!nc}act_ios_tt | { act: 'ex', id: giftId, platform: 13, } | — | giftId &lt;= 7 |

### [src/ActivityYuYueLongMen.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/ActivityYuYueLongMen.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 1823 | — | — | — |
| activityLogic @ 4618 | `查看${activityName}信息`、`查看${activityName}当前邀请信息`、`查看${activityName}本周助力信息`、鱼跃龙门活动中跳跃一次、`鱼跃龙门活动中邀请好友[qq:${qq}]`、`鱼跃龙门活动中[${type == 1 ? '同意' : '拒绝'}]好友[${res.uin}]的邀请`、`领取鱼跃龙门${activityInfo.gift_height[giftName]}米礼包`、`查看${activityName}助力排行榜信息`、`领取鱼跃龙门助力排行榜[${ activityRankData.index &gt; 0 ? activityRankData.index + '名' : '未上榜' }]奖励` | yylm | {!nc}query、{!nc}exchange |
| 模块入口 @ 12574（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、cache、time。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 4618 | `查看${activityName}信息` | {!nc}query | { act: '2231001' } | retryCount: 3 | — |
| activityLogic @ 4618 | `查看${activityName}当前邀请信息` | {!nc}exchange | { act: '2231011' } | retryCount: 3 | — |
| activityLogic @ 4618 | `查看${activityName}本周助力信息` | {!nc}exchange | { act: '2231010' } | retryCount: 3 | — |
| activityLogic @ 4618 | 鱼跃龙门活动中跳跃一次 | {!nc}exchange | { act: '2231002', } | — | player.rule.yylm.auto_jump && counter &lt; 100 |
| activityLogic @ 4618 | `鱼跃龙门活动中邀请好友[qq:${qq}]` | {!nc}exchange | { act: '2231012', frienduin: qq, } | — | — |
| activityLogic @ 4618 | `鱼跃龙门活动中[${type == 1 ? '同意' : '拒绝'}]好友[${res.uin}]的邀请` | {!nc}exchange | { act: '2231013', apply: type, frienduin: res.uin, } | — | — |
| activityLogic @ 4618 | `领取鱼跃龙门${activityInfo.gift_height[giftName]}米礼包` | {!nc}exchange | { act: '2231005', id: giftId, } | — | player.rule.yylm.auto_get |
| activityLogic @ 4618 | `查看${activityName}助力排行榜信息` | {!nc}exchange | { act: '2231004' } | retryCount: 3 | player.rule.yylm.auto_get_rank_gift |
| activityLogic @ 4618 | `领取鱼跃龙门助力排行榜[${ activityRankData.index &gt; 0 ? activityRankData.index + '名' : '未上榜' }]奖励` | {!nc}exchange | { act: '2231008', } | — | player.rule.yylm.auto_get_rank_gift && !activityRankData.getRankGiftFlag |

### [src/AppFarm14QianDao.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/AppFarm14QianDao.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1383 | `查看${activityName}信息`、领取十四日签到奖励 | app_farm_fourteenqiandao | {!nc}query、{!nc}exchange |
| 模块入口 @ 3103（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、time、timestamp、cache。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1383 | `查看${activityName}信息` | {!nc}query | { act: '2319001', appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | — |
| activityLogic @ 1383 | 领取十四日签到奖励 | {!nc}exchange | { act: '2319002', id: activityData.day, appid: '353', platform: player.platform, version: player.version, } | — | !(activityData.reward.toString(2).split('').reverse()[activityData.day - 1]) \|\| activityData.reward.toString(2).split('').reverse()[activityData.day - 1] == '0' |

### [src/AppFarm30FanLiGou.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/AppFarm30FanLiGou.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1209 | `查看${activityName}信息`、手农全额返利购签到一次 | app_farm_fanligou | {!nc}act_ios_allmoneyback |
| 模块入口 @ 2585（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、cache。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1209 | `查看${activityName}信息` | {!nc}act_ios_allmoneyback | { act: 'index', appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | — |
| activityLogic @ 1209 | 手农全额返利购签到一次 | {!nc}act_ios_allmoneyback | { act: 'signin', appid: '353', platform: player.platform, version: player.version, } | — | — |

### [src/AppFarm30JingJiChangGift.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/AppFarm30JingJiChangGift.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1416 | `查看${activityName}信息`、领取手农竞技场礼包、领取手农竞技场礼包2 | app_farm_jingjichang_gift | {!nc}act_ios_121 |
| 模块入口 @ 3205（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、cache。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1416 | `查看${activityName}信息` | {!nc}act_ios_121 | { act: 'index', appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | — |
| activityLogic @ 1416 | 领取手农竞技场礼包 | {!nc}act_ios_121 | { act: 'get', appid: '353', platform: player.platform, version: player.version, } | — | activityData.limit_pk && !activityData.limit |
| activityLogic @ 1416 | 领取手农竞技场礼包2 | {!nc}act_ios_121 | { act: 'comget', appid: '353', platform: player.platform, version: player.version, } | — | !activityData.limit_ex |

### [src/AppFarm30KuangGongHeCheng.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/AppFarm30KuangGongHeCheng.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1464 | `查看${activityName}信息`、在手农矿工合成中签到一次、领取手农矿工合成累积签到礼包 | app_farm_kuanggonghecheng | {!nc}act_ios_aersi |
| 模块入口 @ 3376（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、cache、time。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1464 | `查看${activityName}信息` | {!nc}act_ios_aersi | { act: 'index', appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | — |
| activityLogic @ 1464 | 在手农矿工合成中签到一次 | {!nc}act_ios_aersi | { act: 'sign', appid: '353', platform: player.platform, version: player.version, } | — | !time.isToday(activityData.l_login_ts) |
| activityLogic @ 1464 | 领取手农矿工合成累积签到礼包 | {!nc}act_ios_aersi | { act: 'getlogingift', appid: '353', platform: player.platform, version: player.version, } | — | activityData.l_login &gt;= 7 |

### [src/AppFarm30LiBaoTeMai.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/AppFarm30LiBaoTeMai.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1123 | `查看${activityName}信息`、领取手农礼包特卖免费礼包 | app_farm_libaotemai | {!nc}act_ios_50 |
| 模块入口 @ 2430（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、cache、time。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1123 | `查看${activityName}信息` | {!nc}act_ios_50 | { act: 'index', appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | — |
| activityLogic @ 1123 | 领取手农礼包特卖免费礼包 | {!nc}act_ios_50 | { act: 'buy', id: 1, appid: '353', // 使用老版本苹果参数 防止扣钻 platform: '13', version: '3.3.3', // platform: player.platform, // version: player.version, } | — | activityData.num == 0 |

### [src/AppFarm30Passport.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/AppFarm30Passport.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 2067 | `查看${activityName}信息` | app_farm_passport_normal、app_farm_passport_master、app_farm_passport_normal_final、app_farm_passport_master_final | {!nc}act_ios_passport |
| getAppFarmPassportGift @ 5064 | `领取手农[${type == 1 ? '免' : '付'}费通行证 lv:${drawId}]奖励` | — | {!nc}act_ios_passport |
| getAppFarmPassportFinalGift @ 6071 | `领取手农[${type == 1 ? '免' : '付'}费通行证 ${type == 1 ? '勤劳' : '豪华'}礼包]奖励` | — | {!nc}act_ios_passport |
| 模块入口 @ 6728（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、cache、time。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 2067 | `查看${activityName}信息` | {!nc}act_ios_passport | { act: 'index', appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | — |
| getAppFarmPassportGift @ 5064 | `领取手农[${type == 1 ? '免' : '付'}费通行证 lv:${drawId}]奖励` | {!nc}act_ios_passport | { act: 'ex', type: type, id: drawId, appid: '353', platform: player.platform, version: player.version, } | — | — |
| getAppFarmPassportFinalGift @ 6071 | `领取手农[${type == 1 ? '免' : '付'}费通行证 ${type == 1 ? '勤劳' : '豪华'}礼包]奖励` | {!nc}act_ios_passport | { act: type == 1 ? 'exd' : 'exf', appid: '353', platform: player.platform, version: player.version, } | — | — |

### [src/AppFarm30QiRiQiYuanLi.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/AppFarm30QiRiQiYuanLi.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1174 | `查看${activityName}信息`、手农七日祈愿礼中领取一次 | app_farm_qiriqiyuanli | {!nc}cgi_common_activity |
| 模块入口 @ 2551（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、cache、time。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1174 | `查看${activityName}信息` | {!nc}cgi_common_activity | { act: 'day7Login_index', appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | — |
| activityLogic @ 1174 | 手农七日祈愿礼中领取一次 | {!nc}cgi_common_activity | { act: 'day7Login_draw', id: 0, appid: '353', platform: player.platform, version: player.version, } | — | !(activityData.flag & flag) |

### [src/AppFarm30UpdateGift.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/AppFarm30UpdateGift.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1391 | `查看${activityName}信息`、领取手农更新礼包1、领取手农更新礼包2 | app_farm_update_gift | {!nc}act_ios_12 |
| 模块入口 @ 3145（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、cache、time。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1391 | `查看${activityName}信息` | {!nc}act_ios_12 | { act: 'index', appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | — |
| activityLogic @ 1391 | 领取手农更新礼包1 | {!nc}act_ios_12 | { act: 'get', appid: '353', platform: player.platform, version: player.version, } | — | !activityData.limit |
| activityLogic @ 1391 | 领取手农更新礼包2 | {!nc}act_ios_12 | { act: 'comget', appid: '353', platform: player.platform, version: player.version, } | — | !activityData.limit_ex |

### [src/AppFarm30XinNianKuangGong.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/AppFarm30XinNianKuangGong.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 2422 | `查看${activityName}信息`、新年矿工中点亮一次、`领取点亮礼包${giftId}`、`领取春节礼包${giftId - 5}` | app_farm_xinniankuanggong、app_farm_xinniankuanggong_get、app_farm_xinniankuanggong_time_get | {!nc}act_ios_babytiger |
| 模块入口 @ 7168（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、cache、time。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 2422 | `查看${activityName}信息` | {!nc}act_ios_babytiger | { act: 'index', appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | — |
| activityLogic @ 2422 | 新年矿工中点亮一次 | {!nc}act_ios_babytiger | { act: 'light', id: 0, appid: '353', platform: player.platform, version: player.version, } | — | activityData.l_light_num &lt;= 2 && counter &lt; 28 |
| activityLogic @ 2422 | `领取点亮礼包${giftId}` | {!nc}act_ios_babytiger | { act: 'exchange', id: giftId, appid: '353', platform: player.platform, version: player.version, } | — | player.rule.app_farm_xinniankuanggong_get && giftId &lt;= 4 |
| activityLogic @ 2422 | `领取春节礼包${giftId - 5}` | {!nc}act_ios_babytiger | { act: 'exchange', id: giftId, appid: '353', platform: player.platform, version: player.version, } | — | player.rule.app_farm_xinniankuanggong_time_get && !cache.get('app_farm_xinniankuanggong_today_get') && giftId &lt;= 8 |

### [src/AppFarm30XingJue.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/AppFarm30XingJue.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1097 | `查看${activityName}信息`、领取星爵每日礼包 | app_farm_xingjue | {!nc}cgi_farm_mobile_vip |
| 模块入口 @ 2340（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、cache、time、timestamp。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1097 | `查看${activityName}信息` | {!nc}cgi_farm_mobile_vip | { act: 'minevip_index', appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | — |
| activityLogic @ 1097 | 领取星爵每日礼包 | {!nc}cgi_farm_mobile_vip | { act: 'minevip_get', appid: '353', platform: player.platform, version: player.version, } | — | activityData.lv &gt; 0 && !time.isToday(activityData.dayts) |

### [src/AppFarm30XingKongQiYuan.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/AppFarm30XingKongQiYuan.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 2706 | `查看${activityName}信息`、购买手农星空祈愿免费礼包、`领取[${taskInfo.title}]的任务奖励[活跃积分x${taskInfo.num}]`、`手农星空祈愿中消耗[活跃积分x${maxGiftInfo.buyneed}]购买[${maxGiftInfo.name}x${maxGiftInfo.num}]` | app_farm_xingkongqiyuan、app_farm_xingkongqiyuan_exchange | {!nc}cgi_common_activity |
| 模块入口 @ 6796（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、cache、time、timestamp。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 2706 | `查看${activityName}信息` | {!nc}cgi_common_activity | { act: 'xkqy_index', appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | — |
| activityLogic @ 2706 | 购买手农星空祈愿免费礼包 | {!nc}cgi_common_activity | { act: 'xkqy_buy', id: 1, appid: '353', platform: player.platform, version: player.version, } | — | !time.isToday(activityData.b1) |
| activityLogic @ 2706 | `领取[${taskInfo.title}]的任务奖励[活跃积分x${taskInfo.num}]` | {!nc}cgi_common_activity | { act: 'xkqy_drawtask', id: taskInfo.id, appid: '353', platform: player.platform, version: player.version, } | — | — |
| activityLogic @ 2706 | `手农星空祈愿中消耗[活跃积分x${maxGiftInfo.buyneed}]购买[${maxGiftInfo.name}x${maxGiftInfo.num}]` | {!nc}cgi_common_activity | { act: 'xkqy_ex', id: maxGiftInfo.id, appid: '353', platform: player.platform, version: player.version, } | — | counter &lt; 100 |

### [src/AppFarm30ZhouLiBao.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/AppFarm30ZhouLiBao.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1215 | `查看${activityName}信息`、领取手农周礼包 | app_farm_zhoulibao | {!nc}act_ios_weekshop |
| 模块入口 @ 2515（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、cache、time、timestamp。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1215 | `查看${activityName}信息` | {!nc}act_ios_weekshop | { act: 'weekgift_index', appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | — |
| activityLogic @ 1215 | 领取手农周礼包 | {!nc}act_ios_weekshop | { act: 'weekgift_get', appid: '353', platform: player.platform, version: player.version, } | — | !activityData.l |

### [src/AppFarmBoJinMine.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/AppFarmBoJinMine.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1501 | `查看${activityName}信息`、生成铂金、采集铂金 | app_farm_bojinmine、farm_jingzuanmijing_exchange | {!nc}query、{!nc}exchange |
| 模块入口 @ 3260（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、time、timestamp。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1501 | `查看${activityName}信息` | {!nc}query | { act: '2423001', appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | — |
| activityLogic @ 1501 | 生成铂金 | {!nc}exchange | { act: '2423003', appid: '353', platform: player.platform, version: player.version, } | — | — |
| activityLogic @ 1501 | 采集铂金 | {!nc}exchange | { act: '2423002', appid: '353', platform: player.platform, version: player.version, } | — | — |

### [src/AppFarmDaFuWeng.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/AppFarmDaFuWeng.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1295 | `查看${activityName}信息`、`${activityName}投掷一次` | app_farm_dafuweng、app_farm_dafuweng_exchange | {!nc}cgi_common_activity |
| 模块入口 @ 3026（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、cache、time。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1295 | `查看${activityName}信息` | {!nc}cgi_common_activity | { act: 'dfw_index', appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | — |
| activityLogic @ 1295 | `${activityName}投掷一次` | {!nc}cgi_common_activity | { act: 'dfw_play', appid: '353', type: 0, platform: player.platform, version: player.version, } | — | player.rule.app_farm_dafuweng_exchange && activityData.dice &gt; 0 |

### [src/AppFarmGoldVeinRank.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/AppFarmGoldVeinRank.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1159 | `查看${activityName}信息`、`${activityName}每周分享` | app_farm_goldvein | {!nc}query、{!nc}exchange |
| 模块入口 @ 2496（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、cache。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1159 | `查看${activityName}信息` | {!nc}query | { act: '2410001', appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | — |
| activityLogic @ 1159 | `${activityName}每周分享` | {!nc}exchange | { act: '2410002', appid: '353', platform: player.platform, version: player.version, } | — | activityData.wshare |

### [src/AppFarmJingDing.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/AppFarmJingDing.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 1095 | — | — | — |
| 回调 #0 @ 1153 | — | — | — |
| activityLogic @ 2319 | `查看${activityName}信息`、`${activityName}消耗[秘钥钥匙x${useCount}]开启秘钥熔炉`、`${activityName}消耗[青铜钥匙x${useCount}]开启青铜熔炉` | app_farm_jingding | {!nc}cgi_ios_mine、{!nc}cgi_equip_mine |
| 模块入口 @ 6129（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、cache、time、request。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 2319 | `查看${activityName}信息` | {!nc}cgi_ios_mine | { act: 'index', appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | — |
| activityLogic @ 2319 | `${activityName}消耗[秘钥钥匙x${useCount}]开启秘钥熔炉` | {!nc}cgi_equip_mine | { act: 'miyin', id: requestId, resolve: '2_3', appid: '353', platform: player.platform, version: player.version, } | — | yaosi && yaosi.num &gt; 0 && yaosi.num &gt; 0 |
| activityLogic @ 2319 | `${activityName}消耗[青铜钥匙x${useCount}]开启青铜熔炉` | {!nc}cgi_equip_mine | { act: 'qing_tong', id: requestId, resolve: '2_3', appid: '353', platform: player.platform, version: player.version, } | — | qtyaoshi && qtyaoshi.num &gt; 0 && qtyaoshi.num &gt; 0 |

### [src/AppFarmNewYear.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/AppFarmNewYear.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1155 | `查看${activityName}信息`、`${activityName}分享` | app_farm_newyear | {!nc}cgi_common_activity |
| 模块入口 @ 2535（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、time、timestamp、cache。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1155 | `查看${activityName}信息` | {!nc}cgi_common_activity | { act: 'nylitter_index', appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | — |
| activityLogic @ 1155 | `${activityName}分享` | {!nc}cgi_common_activity | { act: 'nylitter_reward', appid: '353', platform: player.platform, version: player.version, } | — | activityData.reward == 0 |

### [src/AppFarmXiaoFeiXIngZuanLi.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/AppFarmXiaoFeiXIngZuanLi.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1730 | `查看${activityName}信息`、`领取${activityName}礼包${i}` | app_farm_xfshl | {!nc}act_ios_paygift |
| 模块入口 @ 4660（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、cache。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1730 | `查看${activityName}信息` | {!nc}act_ios_paygift | { act: 'index', appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | — |
| activityLogic @ 1730 | `领取${activityName}礼包${i}` | {!nc}act_ios_paygift | { act: 'get', id: i, appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | i &lt;= 7 |

### [src/AppFarmYueDuChongZhiFanLi.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/AppFarmYueDuChongZhiFanLi.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 2166 | `查看${activityName}信息`、`领取${activityName}礼包${i + 1}(${requiredScore}积分)` | app_farm_ydczfl、app_farm_ydczfl_7000 | {!nc}cgi_farm_mobile_vip |
| 模块入口 @ 5541（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、cache。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 2166 | `查看${activityName}信息` | {!nc}cgi_farm_mobile_vip | { act: 'monthcharge_index', appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | — |
| activityLogic @ 2166 | `领取${activityName}礼包${i + 1}(${requiredScore}积分)` | {!nc}cgi_farm_mobile_vip | { act: 'monthcharge_get', id: i + 1, appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | i &lt; monthlyConfig.length |

### [src/Farm30BuChangGift.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30BuChangGift.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1304 | `查看${activityName}信息`、`领取${activityName}[${giftId}]` | farm_buchanggift | {!nc}query、{!nc}exchange |
| 模块入口 @ 2829（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1304 | `查看${activityName}信息` | {!nc}query | { act: '2040001' } | retryCount: 3 | — |
| activityLogic @ 1304 | `领取${activityName}[${giftId}]` | {!nc}exchange | { act: '2040002', id: giftId, } | — | — |

### [src/Farm30BuChangGift2.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30BuChangGift2.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1446 | `查看${activityName}信息`、`领取${activityName}[${giftId}]` | farm_buchanggift2 | {!nc}query、{!nc}exchange |
| 模块入口 @ 3234（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、cache。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1446 | `查看${activityName}信息` | {!nc}query | { act: '2214001' } | retryCount: 3 | — |
| activityLogic @ 1446 | `领取${activityName}[${giftId}]` | {!nc}exchange | { act: '2214002', id: giftId, } | — | — |

### [src/Farm30BuyuBuLing.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30BuyuBuLing.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 962 | `查看${activityName}信息`、领取捕鱼每日补偿 | farm_buyubuling | {!nc}cgi_farm_buling |
| 模块入口 @ 2055（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 962 | `查看${activityName}信息` | {!nc}cgi_farm_buling | { act: 'fishIdx' } | retryCount: 3 | — |
| activityLogic @ 962 | 领取捕鱼每日补偿 | {!nc}cgi_farm_buling | { act: 'getGift', platform: player.platform, } | — | — |

### [src/Farm30DengJiLiBao.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30DengJiLiBao.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1164 | `查看${activityName}信息`、`领取农场等级礼包${activityData.get_bit + 1}` | farm_dengjilibao | {!nc}query、{!nc}exchange |
| 模块入口 @ 2451（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1164 | `查看${activityName}信息` | {!nc}query | { act: '2254001' } | retryCount: 3 | — |
| activityLogic @ 1164 | `领取农场等级礼包${activityData.get_bit + 1}` | {!nc}exchange | { act: '2254002', id: activityData.get_bit + 1, } | — | counter &lt;= 10 |

### [src/Farm30FangTianDeng.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30FangTianDeng.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 2701 | `查看${activityName}信息`、领取VIP额外赠送的天灯、放飞天灯一次、`领取放天灯累计礼包${giftId}`、`消耗[积分x${activityInfo.exchange_limit[exchangeLimitNameBest]}]兑换放天灯积分礼包${giftId}` | farm_fangtiandeng、farm_fangtiandeng_exchange | {!nc}query、{!nc}exchange |
| 模块入口 @ 7633（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、timestamp、time。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 2701 | `查看${activityName}信息` | {!nc}query | { act: '2026001' } | retryCount: 3 | — |
| activityLogic @ 2701 | 领取VIP额外赠送的天灯 | {!nc}exchange | { act: '2026005', id: '2', } | — | timestamp() &lt; player.farm_vip_expired && !time.isToday(activityData.vip_draw_ts) |
| activityLogic @ 2701 | 放飞天灯一次 | {!nc}exchange | { act: '2026002', id: 1, } | — | counter &lt; 100 |
| activityLogic @ 2701 | `领取放天灯累计礼包${giftId}` | {!nc}exchange | { act: '2026003', id: giftId, } | — | — |
| activityLogic @ 2701 | `消耗[积分x${activityInfo.exchange_limit[exchangeLimitNameBest]}]兑换放天灯积分礼包${giftId}` | {!nc}exchange | { act: '2026004', id: giftId, } | — | counter &lt; 100 |

### [src/Farm30FangYanHua.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30FangYanHua.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 3241 | `查看${activityName}信息`、领取VIP额外赠送的鞭炮、`点燃一个${itemName}`、`领取点燃鞭炮累计礼包${giftId}`、`消耗[积分x${activityInfo.exchange_limit[exchangeLimitNameBest]}]兑换放烟花积分礼包${giftId}` | farm_fangyanhua、farm_fangyanhua_exchange | {!nc}query、{!nc}exchange |
| 模块入口 @ 9246（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、timestamp、time。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 3241 | `查看${activityName}信息` | {!nc}query | { act: '2028001' } | retryCount: 3 | — |
| activityLogic @ 3241 | 领取VIP额外赠送的鞭炮 | {!nc}exchange | { act: '2028005', id: '2', } | — | timestamp() &lt; player.farm_vip_expired && !time.isToday(activityData.vip_draw_ts) |
| activityLogic @ 3241 | `点燃一个${itemName}` | {!nc}exchange | { act: '2028002', id: itemId, } | — | counter &lt; 100 |
| activityLogic @ 3241 | `领取点燃鞭炮累计礼包${giftId}` | {!nc}exchange | { act: '2028003', id: giftId, } | — | — |
| activityLogic @ 3241 | `消耗[积分x${activityInfo.exchange_limit[exchangeLimitNameBest]}]兑换放烟花积分礼包${giftId}` | {!nc}exchange | { act: '2028004', id: giftId, } | — | counter &lt; 100 |

### [src/Farm30FengShouHaoLi.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30FengShouHaoLi.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 2710 | `查看${activityName}信息`、领取VIP额外赠送的次数、收获一次作物、`提交10堆${names[id]}`、`消耗[积分x${activityInfo.exchange_limit[exchangeLimitNameBest]}]兑换丰收好礼积分礼包${giftId}` | farm_fengshouhaoli、farm_fengshouhaoli_exchange | {!nc}query、{!nc}exchange |
| 模块入口 @ 7066（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、timestamp、time。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 2710 | `查看${activityName}信息` | {!nc}query | { act: '2103001' } | retryCount: 3 | — |
| activityLogic @ 2710 | 领取VIP额外赠送的次数 | {!nc}exchange | { act: '2103005', id: '2', } | — | timestamp() &lt; player.farm_vip_expired && !time.isToday(activityData.vip_draw_ts) |
| activityLogic @ 2710 | 收获一次作物 | {!nc}exchange | { act: '2103002', } | — | counter &lt; 100 |
| activityLogic @ 2710 | `提交10堆${names[id]}` | {!nc}exchange | { act: '2103003', id: id, } | — | counter &lt; 100 && id &lt;= 3 |
| activityLogic @ 2710 | `消耗[积分x${activityInfo.exchange_limit[exchangeLimitNameBest]}]兑换丰收好礼积分礼包${giftId}` | {!nc}exchange | { act: '2103004', id: giftId, } | — | counter &lt; 100 |

### [src/Farm30HuanLeFuDai.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30HuanLeFuDai.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 3049 | `查看${activityName}信息`、领取VIP额外赠送的福袋、activityData.vt2110 &gt; 0 ? '打开一个欢乐福袋' : '打开一个惊喜福袋'、`领取福袋累计礼包${giftId}`、`消耗[积分x${activityInfo.exchange_limit[exchangeLimitNameBest]}]兑换丰收好礼积分礼包${giftId}` | farm_huanlefudai、farm_huanlefudai_exchange | {!nc}query、{!nc}exchange |
| 模块入口 @ 8700（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、timestamp、time。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 3049 | `查看${activityName}信息` | {!nc}query | { act: '2083001' } | retryCount: 3 | — |
| activityLogic @ 3049 | 领取VIP额外赠送的福袋 | {!nc}exchange | { act: '2083004', id: '2', } | — | timestamp() &lt; player.farm_vip_expired && !time.isToday(activityData.vip_draw_ts) |
| activityLogic @ 3049 | activityData.vt2110 &gt; 0 ? '打开一个欢乐福袋' : '打开一个惊喜福袋' | {!nc}exchange | { act: '2083002', id: activityData.vt2110 &gt; 0 ? '1' : '2', } | — | counter &lt; 100 |
| activityLogic @ 3049 | `领取福袋累计礼包${giftId}` | {!nc}exchange | { act: '2083006', id: giftId, } | — | — |
| activityLogic @ 3049 | `消耗[积分x${activityInfo.exchange_limit[exchangeLimitNameBest]}]兑换丰收好礼积分礼包${giftId}` | {!nc}exchange | { act: '2083003', id: giftId, } | — | counter &lt; 100 |

### [src/Farm30HuoYueLiBao.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30HuoYueLiBao.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| getGuardInfo @ 1351 | 获取守卫信息 | — | {!nc}magicquery |
| feedFruit @ 1888 | `给守卫[${heroIndex}]补普通果子` | — | {!nc}magicexchange |
| 回调 #0 @ 2499 | — | — | — |
| 回调 #0 @ 2574 | — | — | — |
| autoFeedNormalFruit @ 2758 | — | — | — |
| activityLogic @ 3970 | 获取守卫信息、`给守卫[${heroIndex}]补普通果子`、`查看${activityName}信息`、`领取农场第[${week}]周活跃礼包${giftId}` | farm_huoyuelibao | {!nc}magicquery、{!nc}magicexchange、{!nc}query、{!nc}exchange |
| 模块入口 @ 7254（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、request。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| getGuardInfo @ 1351 | 获取守卫信息 | {!nc}magicquery | {uin: player.uin, uid: player.uid, act: 2010058, from: 1} | — | — |
| feedFruit @ 1888 | `给守卫[${heroIndex}]补普通果子` | {!nc}magicexchange | {uin: player.uin, uid: player.uid, act: 2010007, index: heroIndex, id: cropId, num} | — | — |
| activityLogic @ 3970 | `查看${activityName}信息` | {!nc}query | { act: '2221001' } | retryCount: 3 | — |
| activityLogic @ 3970 | `领取农场第[${week}]周活跃礼包${giftId}` | {!nc}exchange | { act: '2221002', week: week, id: giftId, } | — | week &lt;= activityData.week && giftId &lt;= 5 |

### [src/Farm30JiangLiBuLing.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30JiangLiBuLing.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 785 | — | — | — |
| activityLogic @ 1352 | `查看${activityName}信息`、`领取${itemsInfo.name}${itemsInfo.desc}` | farm_jianglibuling | {!nc}cgi_farm_buling |
| 模块入口 @ 3121（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1352 | `查看${activityName}信息` | {!nc}cgi_farm_buling | {act: 'index'} | retryCount: 3 | — |
| activityLogic @ 1352 | `领取${itemsInfo.name}${itemsInfo.desc}` | {!nc}cgi_farm_buling | { act: 'get', id: id, platform: player.platform, } | — | — |

### [src/Farm30JingZuanYueKa.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30JingZuanYueKa.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1274 | `查看${activityName}信息`、领取晶钻月卡每日晶钻 | farm_jingzuanyueka | {!nc}query、{!nc}exchange |
| 模块入口 @ 2692（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、time、timestamp。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1274 | `查看${activityName}信息` | {!nc}query | { act: '2085001', appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | — |
| activityLogic @ 1274 | 领取晶钻月卡每日晶钻 | {!nc}exchange | { act: '2085002', id: 2, appid: '353', platform: player.platform, version: player.version, } | — | — |

### [src/Farm30LaMeiXiang.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30LaMeiXiang.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 2845 | `查看${activityName}信息`、领取VIP额外赠送的次数、赏梅一次、`领取元旦腊梅香累计礼包${giftId}`、`消耗[积分x${activityInfo.exchange_limit[exchangeLimitNameBest]}]兑换元旦腊梅香积分礼包${giftId}` | farm_lameixiang、farm_lameixiang_exchange | {!nc}query、{!nc}exchange |
| 模块入口 @ 7951（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、timestamp、time。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 2845 | `查看${activityName}信息` | {!nc}query | { act: '2026001' } | retryCount: 3 | — |
| activityLogic @ 2845 | 领取VIP额外赠送的次数 | {!nc}exchange | { act: '2026005', id: '2', } | — | timestamp() &lt; player.farm_vip_expired && !time.isToday(activityData.vip_draw_ts) |
| activityLogic @ 2845 | 赏梅一次 | {!nc}exchange | { act: '2026002', id: 1, } | — | counter &lt; 100 |
| activityLogic @ 2845 | `领取元旦腊梅香累计礼包${giftId}` | {!nc}exchange | { act: '2026003', id: giftId, } | — | — |
| activityLogic @ 2845 | `消耗[积分x${activityInfo.exchange_limit[exchangeLimitNameBest]}]兑换元旦腊梅香积分礼包${giftId}` | {!nc}exchange | { act: '2026004', id: giftId, } | — | counter &lt; 100 |

### [src/Farm30MoTianLun.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30MoTianLun.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 979 | `查看${activityName}信息`、转动手农摩天轮 | farm_motianlun | {!nc}cgi_farm_ios_zhuanpan_index、{!nc}cgi_farm_ios_zhuanpan_gift |
| 模块入口 @ 2077（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 979 | `查看${activityName}信息` | {!nc}cgi_farm_ios_zhuanpan_index | { appid: '353', platform: 13, version: player.version } | retryCount: 3 | — |
| activityLogic @ 979 | 转动手农摩天轮 | {!nc}cgi_farm_ios_zhuanpan_gift | { appid: '353', platform: 13, version: player.version } | — | activityData.free_num |

### [src/Farm30MonthSignin.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30MonthSignin.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1611 | `查看${activityName}信息`、农场每日签到、`领取农场累计签到[${needSignDay}天]奖励` | farm_month_signin | {!nc}cgi_farm_month_signin_home、{!nc}cgi_farm_month_signin_day、{!nc}cgi_farm_month_signin_draw |
| 模块入口 @ 3752（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、cache。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1611 | `查看${activityName}信息` | {!nc}cgi_farm_month_signin_home | — | retryCount: 3, options: { successEcodes: [0, -10], } | — |
| activityLogic @ 1611 | 农场每日签到 | {!nc}cgi_farm_month_signin_day | { isbu: '0', } | — | !activityData.today_signin |
| activityLogic @ 1611 | `领取农场累计签到[${needSignDay}天]奖励` | {!nc}cgi_farm_month_signin_draw | { act: '2064003', id: drawId } | — | activityData.signin_can_draw_id && drawId &lt;= 6 |

### [src/Farm30Passport.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30Passport.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 2042 | `查看${activityName}信息` | farm_passport_normal、farm_passport_master、farm_passport_normal_final、farm_passport_master_final | {!nc}query |
| getFarmPassportGift @ 5207 | `领取农场[${type == 1 ? '免' : '付'}费通行证 lv:${drawId}]奖励` | — | {!nc}exchange |
| getFarmPassportFinalGift @ 6086 | `领取农场[${type == 1 ? '免' : '付'}费通行证 ${type == 1 ? '勤劳' : '豪华'}礼包]奖励` | — | {!nc}exchange |
| 模块入口 @ 6703（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、cache。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 2042 | `查看${activityName}信息` | {!nc}query | { act: '2197001' } | retryCount: 3, options: { successEcodes: [0, -10], } | — |
| getFarmPassportGift @ 5207 | `领取农场[${type == 1 ? '免' : '付'}费通行证 lv:${drawId}]奖励` | {!nc}exchange | { act: '2197002', type: type, id: drawId } | — | — |
| getFarmPassportFinalGift @ 6086 | `领取农场[${type == 1 ? '免' : '付'}费通行证 ${type == 1 ? '勤劳' : '豪华'}礼包]奖励` | {!nc}exchange | { act: type == 1 ? '2197004' : '2197003' } | — | — |

### [src/Farm30ShenBingXianShi.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30ShenBingXianShi.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 1040 | — | — | — |
| activityLogic @ 1937 | `查看${activityName}信息`、`使用[${opId == 1 ? 1 : 5}]次锻造锤`、`使用[${itemInfo?.name}x5]进行合成` | farm_shenbingxianshi | {!nc}query、{!nc}exchange |
| 模块入口 @ 4393（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1937 | `查看${activityName}信息` | {!nc}query | { act: '2153001' } | retryCount: 3 | — |
| activityLogic @ 1937 | `使用[${opId == 1 ? 1 : 5}]次锻造锤` | {!nc}exchange | { act: '2153002', id: opId, } | — | counter &lt; 100 |
| activityLogic @ 1937 | `使用[${itemInfo?.name}x5]进行合成` | {!nc}exchange | { act: '2153003', id: id, } | — | id &lt;= 4 && activityData[vtKey] &gt;= 5 |

### [src/Farm30ShenHaiZhuanZhuanLe.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30ShenHaiZhuanZhuanLe.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 2272 | `查看${activityName}信息`、领取VIP额外赠送的抽奖券、使用抽奖券转动转盘一次、`领取深海转转乐累计礼包${giftId}` | farm_zhuanzhuanle、farm_zhuanzhuanle_exchange、farm_zhuanzhuanle_exchangeon20 | {!nc}query、{!nc}exchange |
| 模块入口 @ 5964（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、time、timestamp。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 2272 | `查看${activityName}信息` | {!nc}query | { act: '1121001' } | retryCount: 3 | — |
| activityLogic @ 2272 | 领取VIP额外赠送的抽奖券 | {!nc}exchange | { act: '1121003', id: '1', } | — | timestamp() &lt; player.farm_vip_expired && !time.isToday(activityData.vip_daily) |
| activityLogic @ 2272 | 使用抽奖券转动转盘一次 | {!nc}exchange | { act: '1121002', } | — | player.rule.farm_zhuanzhuanle_exchange && counter &lt; 100 |
| activityLogic @ 2272 | `领取深海转转乐累计礼包${giftId}` | {!nc}exchange | { act: '1121004', id: giftId, } | — | giftId &lt;= 3 |

### [src/Farm30ShouWeiJinJie.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30ShouWeiJinJie.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1209 | `查看${activityName}信息`、领取赠送的封神气韵 | farm_showweijinjie | {!nc}query、{!nc}exchange |
| 模块入口 @ 2509（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、cache。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1209 | `查看${activityName}信息` | {!nc}query | { act: '2101001' } | retryCount: 3 | — |
| activityLogic @ 1209 | 领取赠送的封神气韵 | {!nc}exchange | { act: '2101010', } | — | !cache.get('shou_wei_get_reward_today') |

### [src/Farm30ShouWeiJinJie2.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30ShouWeiJinJie2.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 1541 | — | — | — |
| 回调 #0 @ 1962 | — | — | — |
| activityLogic @ 3199 | `查看${activityName}信息`、领取VIP额外赠送的体力、农场守卫进阶二中使用体力一次、`消耗[积分x${exchangeNeed}]兑换守卫进阶二积分礼包${giftId}` | farm_showweijinjie2、farm_showweijinjie2_exchange | {!nc}query、{!nc}exchange |
| 模块入口 @ 7195（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、timestamp、time。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 3199 | `查看${activityName}信息` | {!nc}query | { act: '2041001' } | retryCount: 3 | — |
| activityLogic @ 3199 | 领取VIP额外赠送的体力 | {!nc}exchange | { act: '2041004', id: '2', } | — | timestamp() &lt; player.farm_vip_expired && !time.isToday(activityData.vip_draw_ts) |
| activityLogic @ 3199 | 农场守卫进阶二中使用体力一次 | {!nc}exchange | { act: '2041002', id: 1, } | — | counter &lt; 100 |
| activityLogic @ 3199 | `消耗[积分x${exchangeNeed}]兑换守卫进阶二积分礼包${giftId}` | {!nc}exchange | { act: '2041003', id: giftId, } | — | counter &lt; 100 |

### [src/Farm30ShouWeiJinJie3.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30ShouWeiJinJie3.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 1351 | — | — | — |
| 回调 #0 @ 1423 | — | — | — |
| 回调 #0 @ 1516 | — | — | — |
| activityLogic @ 2814 | `查看${activityName}信息`、领取VIP额外赠送的体力、农场山海洪荒中使用体力一次、`消耗[积分x${giftInfoExchange[3]}]兑换山海洪荒积分礼包${giftId}` | farm_showweijinjie3、farm_showweijinjie3_exchange | {!nc}query、{!nc}exchange |
| 模块入口 @ 6772（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、timestamp、time。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 2814 | `查看${activityName}信息` | {!nc}query | { act: '2256001' } | retryCount: 3 | — |
| activityLogic @ 2814 | 领取VIP额外赠送的体力 | {!nc}exchange | { act: '2256007', id: '1', } | — | timestamp() &lt; player.farm_vip_expired && !time.isToday(activityData.vipts) |
| activityLogic @ 2814 | 农场山海洪荒中使用体力一次 | {!nc}exchange | { act: '2256004', id: 1, } | — | counter &lt; 100 |
| activityLogic @ 2814 | `消耗[积分x${giftInfoExchange[3]}]兑换山海洪荒积分礼包${giftId}` | {!nc}exchange | { act: '2256006', id: giftId, } | — | counter &lt; 100 && idx &lt; giftInfoExchangs.length |

### [src/Farm30ShouWeiPeiYang.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30ShouWeiPeiYang.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1866 | `查看${activityName}信息`、`领取守卫培养任务${idx}-${offset + 1}奖励`、`领取守卫培养进度${id}奖励` | farm_shouweipeiyang | {!nc}query、{!nc}exchange |
| 模块入口 @ 4257（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1866 | `查看${activityName}信息` | {!nc}query | { act: '2243001' } | retryCount: 3 | — |
| activityLogic @ 1866 | `领取守卫培养任务${idx}-${offset + 1}奖励` | {!nc}exchange | { act: '2243002', id: (idx - 1) * 10 + offset + 1, } | — | idx &lt;= 5 && offset &lt;= 10 && completeStates[offset] == '1' && exchangeStates[offset] != '1' |
| activityLogic @ 1866 | `领取守卫培养进度${id}奖励` | {!nc}exchange | { act: '2243003', id: id, } | — | id &lt;= 3 |

### [src/Farm30TanSuoTaoHuaYuan.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30TanSuoTaoHuaYuan.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 1356 | — | — | — |
| activityLogic @ 2829 | `查看${activityName}信息`、领取VIP额外赠送的体力、`兑换桃花好礼礼包${giftId}`、`探索${names[id]}桃花源一次` | farm_tansuotaohuayuan、farm_tansuotaohuayuan_exchange | {!nc}query、{!nc}exchange |
| 模块入口 @ 7243（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、timestamp、time。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 2829 | `查看${activityName}信息` | {!nc}query | { act: '2098001' } | retryCount: 3 | — |
| activityLogic @ 2829 | 领取VIP额外赠送的体力 | {!nc}exchange | { act: '2098004', id: '2', } | — | timestamp() &lt; player.farm_vip_expired && !time.isToday(activityData.vip_draw_ts) |
| activityLogic @ 2829 | `兑换桃花好礼礼包${giftId}` | {!nc}exchange | { act: '2098003', id: giftId, } | — | counter &lt; 100 && curItem0Count &gt;= exchangeNeed && curItem1Count &gt;= exchangeNeed |
| activityLogic @ 2829 | `探索${names[id]}桃花源一次` | {!nc}exchange | { act: '2098002', id: id, } | — | counter &lt; 100 && activityData.vt1843 &gt; 0 && item0NeedTili + item1NeedTili &lt;= activityData.vt1843 |

### [src/Farm30TongNianJiYi.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30TongNianJiYi.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 3523 | `查看${activityName}信息`、领取VIP额外赠送的次数、`打开童年卡包${kabaoId}`、`使用[${name}]兑换[积分x${score}]`、`消耗[积分x${activityInfo.exchange_limit[exchangeLimitNameBest]}]兑换童年记忆积分礼包${giftId}` | farm_tongnianjiyi、farm_tongnianjiyi_exchange | {!nc}query、{!nc}exchange |
| 模块入口 @ 9472（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、timestamp、time。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 3523 | `查看${activityName}信息` | {!nc}query | { act: '2036001' } | retryCount: 3 | — |
| activityLogic @ 3523 | 领取VIP额外赠送的次数 | {!nc}exchange | { act: '2036005', id: '2', } | — | timestamp() &lt; player.farm_vip_expired && !time.isToday(activityData.vip_draw_ts) |
| activityLogic @ 3523 | `打开童年卡包${kabaoId}` | {!nc}exchange | { act: '2036002', id: kabaoId, } | — | counter &lt; 100 |
| activityLogic @ 3523 | `使用[${name}]兑换[积分x${score}]` | {!nc}exchange | { act: '2036003', id: id, type: type, } | — | counter &lt; 100 |
| activityLogic @ 3523 | `消耗[积分x${activityInfo.exchange_limit[exchangeLimitNameBest]}]兑换童年记忆积分礼包${giftId}` | {!nc}exchange | { act: '2036004', id: giftId, } | — | counter &lt; 100 |

### [src/Farm30VipDayGift.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30VipDayGift.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1009 | `查看${activityName}信息` | farm_vipdaygift | {!nc}query |
| doGetVipGift @ 2093 | `领取第${names[id]}个VIP每日礼包` | — | {!nc}exchange |
| 模块入口 @ 3186（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、timestamp。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1009 | `查看${activityName}信息` | {!nc}query | { act: '2273001' } | retryCount: 3 | — |
| doGetVipGift @ 2093 | `领取第${names[id]}个VIP每日礼包` | {!nc}exchange | { act: '2273002', id: id, } | — | — |

### [src/Farm30VipGift.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30VipGift.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1570 | `查看${activityName}信息`、领取VIP惊喜礼包、领取VIP开通礼包 | farm_vipgift | {!nc}query、{!nc}exchange |
| 模块入口 @ 3645（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、cache、timestamp。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1570 | `查看${activityName}信息` | {!nc}query | { act: '2154001' } | retryCount: 3 | — |
| activityLogic @ 1570 | 领取VIP惊喜礼包 | {!nc}exchange | { act: '2154002', id: '1', } | — | !activityData.vipgift |
| activityLogic @ 1570 | 领取VIP开通礼包 | {!nc}exchange | { act: '2154002', id: '2', } | — | activityData.isopen && !activityData.openvipgift |

### [src/Farm30WeiDuanGift.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30WeiDuanGift.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 995 | `查看${activityName}信息`、领取农场新微端周礼包 | farm_weiduan_week_gift | {!nc}query、{!nc}exchange |
| 模块入口 @ 2046（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 995 | `查看${activityName}信息` | {!nc}query | { act: '2235001' } | retryCount: 3, options: { successEcodes: [0, -10], } | — |
| activityLogic @ 995 | 领取农场新微端周礼包 | {!nc}exchange | { act: '2235002', id: '2', } | — | !activityData.l_week_gift |

### [src/Farm30XianHuangDianJiang.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30XianHuangDianJiang.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 2463 | `查看${activityName}信息`、仙皇点将中抽奖一次、`兑换一个仙皇点将礼包${maxGiftId}` | farm_xianhuangdianjiang、farm_xianhuangdianjiang_bet、farm_xianhuangdianjiang_exchange | {!nc}query、{!nc}exchange |
| 模块入口 @ 6519（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 2463 | `查看${activityName}信息` | {!nc}query | { act: '2054001' } | retryCount: 3 | — |
| activityLogic @ 2463 | 仙皇点将中抽奖一次 | {!nc}exchange | { act: '2054002', ci: 1, } | — | player.rule.farm_xianhuangdianjiang_bet && counter &lt; 100 |
| activityLogic @ 2463 | `兑换一个仙皇点将礼包${maxGiftId}` | {!nc}exchange | { act: '2054003', id: maxGiftId, } | — | counter &lt; 100 |

### [src/Farm30XinCunHongBao.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30XinCunHongBao.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 2034 | `查看${activityName}信息`、领取农场新春VIP红包、`兑换一个农场新春礼包${maxGiftId}` | farm_xincunhongbao、farm_xincunhongbao_exchange | {!nc}query、{!nc}exchange |
| 模块入口 @ 5038（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、timestamp、cache。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 2034 | `查看${activityName}信息` | {!nc}query | { act: '2228001' } | retryCount: 3 | — |
| activityLogic @ 2034 | 领取农场新春VIP红包 | {!nc}exchange | { act: '2228003', } | — | timestamp() &lt; player.farm_vip_expired && !cache.get('farm_xincunhongbao_today_get') |
| activityLogic @ 2034 | `兑换一个农场新春礼包${maxGiftId}` | {!nc}exchange | { act: '2228004', id: maxGiftId, } | — | counter &lt; 100 |

### [src/Farm30XinXiangShiCheng.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30XinXiangShiCheng.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 2371 | `查看${activityName}信息`、抽取一次、`领取累计礼包${activityData.curaward + 1}`、`消耗[积分x${exchangeLimitNameBest.jf}]兑换礼包${exchangeLimitNameBest.name}` | farm_xinxiangshicheng、farm_xinxiangshicheng_exchange | {!nc}query、{!nc}exchange |
| 模块入口 @ 6335（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、timestamp、time。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 2371 | `查看${activityName}信息` | {!nc}query | {act: '2294001'} | retryCount: 3 | — |
| activityLogic @ 2371 | 抽取一次 | {!nc}exchange | { act: '2294002', num: 1, } | — | counter &lt; 100 |
| activityLogic @ 2371 | `领取累计礼包${activityData.curaward + 1}` | {!nc}exchange | { act: '2294005' } | — | activityData.curaward &lt; Math.floor(activityData.totalcount / 20) |
| activityLogic @ 2371 | `消耗[积分x${exchangeLimitNameBest.jf}]兑换礼包${exchangeLimitNameBest.name}` | {!nc}exchange | { act: '2294003', id: exchangeLimitNameBest.id, } | — | counter &lt; 100 |

### [src/Farm30XingJuBianLiang.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30XingJuBianLiang.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 3058 | `查看${activityName}信息`、`${activityName} ${i === 1 ? '购买免费礼包' : '气韵抵扣'}`、抽取一次、`领取累计礼包${i + 1}`、`消耗[积分x${exchangeLimitNameBest.jf}]兑换礼包${exchangeLimitNameBest.name}` | farm_xingjubianliang、farm_xingjubianliang_exchange_500、farm_xingjubianliang_exchange | {!nc}cgi_common_activity |
| 模块入口 @ 7924（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、timestamp、time。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 3058 | `查看${activityName}信息` | {!nc}cgi_common_activity | {act: 'ncslqy_index', platform: 14} | retryCount: 3 | — |
| activityLogic @ 3058 | `${activityName} ${i === 1 ? '购买免费礼包' : '气韵抵扣'}` | {!nc}cgi_common_activity | { act: 'ncslqy_buy', id: i, platform: 14 } | — | i &lt; 3 && activityData['b' + i] == 0 |
| activityLogic @ 3058 | 抽取一次 | {!nc}cgi_common_activity | { act: 'ncslqy_draw', type: 1, platform: 14 } | — | counter &lt; 100 |
| activityLogic @ 3058 | `领取累计礼包${i + 1}` | {!nc}cgi_common_activity | { act: 'ncslqy_cal', platform: 14, id: i + 1, } | — | i &lt; activityInfo.reward.length && number &lt;= activityData.tool |
| activityLogic @ 3058 | `消耗[积分x${exchangeLimitNameBest.jf}]兑换礼包${exchangeLimitNameBest.name}` | {!nc}cgi_common_activity | { act: 'ncslqy_ex', platform: 14, id: exchangeLimitNameBest.id } | — | counter &lt; 100 |

### [src/Farm30YellowGift.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30YellowGift.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 833 | 领取农场黄钻礼包 | farm_yellow_gift | {!ncf}cgi_farm_getpackage |
| 模块入口 @ 1602（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、cache。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 833 | 领取农场黄钻礼包 | {!ncf}cgi_farm_getpackage | { pays: '0' } | — | — |

### [src/Farm30YueDuLiBao.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30YueDuLiBao.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 993 | `查看${activityName}信息`、领取农场月度礼包 | farm_yuedulibao | {!nc}query、{!nc}exchange |
| 模块入口 @ 1951（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 993 | `查看${activityName}信息` | {!nc}query | { act: '2241001' } | retryCount: 3 | — |
| activityLogic @ 993 | 领取农场月度礼包 | {!nc}exchange | { act: '2241002', } | — | !activityData.l_gift |

### [src/Farm30ZhaoCaiMao.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30ZhaoCaiMao.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1577 | `查看${activityName}信息`、查看农场晶钻数量信息、`农场消耗[晶钻x${needJinZuan}]招财一次` | farm_zhaocaimao | {!nc}query、{!nc}cgi_farm_index、{!nc}exchange |
| 模块入口 @ 3426（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、timestamp。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1577 | `查看${activityName}信息` | {!nc}query | { act: '2109001' } | retryCount: 3 | — |
| activityLogic @ 1577 | 查看农场晶钻数量信息 | {!nc}cgi_farm_index | — | query: { mod: 'user', act: 'run', wd: '0', }, retryCount: 3 | — |
| activityLogic @ 1577 | `农场消耗[晶钻x${needJinZuan}]招财一次` | {!nc}exchange | { act: '2109002', } | — | counter &lt; 100 |

### [src/Farm30ZhouKouLing.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30ZhouKouLing.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 962 | — | — | — |
| activityLogic @ 2393 | 获取农牧场公告列表、获取农牧场公告内容、`使用周口令: ${weekCommand}` | farm_zhoukouling | https://qqnc.qq.com、link、{!nc}cgi_multipkg |
| 模块入口 @ 5038（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、http、cache、delay。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 2393 | 获取农牧场公告列表 | https://qqnc.qq.com | — | responseType: 'text' | — |
| activityLogic @ 2393 | 获取农牧场公告内容 | link | — | responseType: 'text' | — |
| activityLogic @ 2393 | `使用周口令: ${weekCommand}` | {!nc}cgi_multipkg | { act: 'ex', key: weekCommand, } | — | — |

### [src/Farm30ZhouYiFanPai.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm30ZhouYiFanPai.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1052 | `查看${activityName}信息`、`${activityName}翻${activityData.limit+1}张牌` | farm_zhouyifanpai | {!nc}act_ios_monday |
| 模块入口 @ 2253（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、time。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1052 | `查看${activityName}信息` | {!nc}act_ios_monday | { act: 'index', appid: '353', platform: 13, version: player.version } | retryCount: 3 | — |
| activityLogic @ 1052 | `${activityName}翻${activityData.limit+1}张牌` | {!nc}act_ios_monday | { act: 'get', id: `${activityData.limit+1}`, appid: '353', platform: 13, version: player.version } | — | !activityData.limit &gt;= 2 |

### [src/Farm7QianDao.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/Farm7QianDao.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1235 | `查看${activityName}信息`、领取七日签到奖励 | farm_sevenqiandao | {!nc}query、{!nc}exchange |
| 模块入口 @ 2725（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、time、timestamp、cache。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1235 | `查看${activityName}信息` | {!nc}query | { act: '2318001', appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | — |
| activityLogic @ 1235 | 领取七日签到奖励 | {!nc}exchange | { act: '2318002', id: activityData.day, appid: '353', platform: player.platform, version: player.version, } | — | !cache.get('farm_sevenqiandao_' + activityData.day) |

### [src/FarmFriend.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/FarmFriend.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 2352 | `查看${activityName}信息`、`${activityName}领取今日礼包`、`${activityName}邀请更多人`、`领取${activityName}${value.taskName}` | farm_friend、farm_friend_no | {!nc}cgi_farm_friend |
| 模块入口 @ 6107（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、time、timestamp、cache、delay。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 2352 | `查看${activityName}信息` | {!nc}cgi_farm_friend | { act: 'fcbindex', appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | — |
| activityLogic @ 2352 | `${activityName}领取今日礼包` | {!nc}cgi_farm_friend | { act: 'fcbdaygift', appid: '353', platform: player.platform, version: player.version, } | — | !cache.get('farm_friend') |
| activityLogic @ 2352 | `${activityName}邀请更多人` | {!nc}cgi_farm_friend | { act: 'fcbshare', appid: '353', platform: player.platform, version: player.version, } | — | — |
| activityLogic @ 2352 | `领取${activityName}${value.taskName}` | {!nc}cgi_farm_friend | { act: 'fcbscoregift', id: Number(key) - 1, appid: '353', platform: player.platform, version: player.version, } | — | activityData.bit == 0 \|\| !activityData.bit.toString(2).split('').reverse()[i - 1] \|\| (activityData.bit.toString(2).split('').reverse()[i - 1] && activityData.bit.toString(2).split('').reverse()[i - 1] == '0') |

### [src/FarmJingZuanMiJing.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/FarmJingZuanMiJing.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1181 | `查看${activityName}信息`、采集气韵 | farm_jingzuanmijing、farm_jingzuanmijing_exchange | {!nc}query、{!nc}exchange |
| 模块入口 @ 2398（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、time、timestamp。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1181 | `查看${activityName}信息` | {!nc}query | { act: '2403001', appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | — |
| activityLogic @ 1181 | 采集气韵 | {!nc}exchange | { act: '2403002', appid: '353', platform: player.platform, version: player.version, } | — | — |

### [src/FarmLingShi.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/FarmLingShi.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1086 | `查看${activityName}信息`、`领取${activityName}` | farm_lingshi | {!nc}query、{!nc}exchange |
| 模块入口 @ 2179（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、time、timestamp。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1086 | `查看${activityName}信息` | {!nc}query | { act: '2237001', appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | — |
| activityLogic @ 1086 | `领取${activityName}` | {!nc}exchange | { act: '2237002', appid: '353', id: 1, platform: player.platform, version: player.version, } | — | !activityData.l_gift |

### [src/FarmMoFaChi.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/FarmMoFaChi.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 2229 | `查看${activityName}信息`、`${activityName}领取任务${i + 1}第${activityData.mission_ex_times_list[i] + 1}次奖励`、`${activityName}领取完成${ts[i]}次任务奖励` | farm_mofachi | {!nc}query、{!nc}exchange |
| 模块入口 @ 5823（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、time、timestamp、cache、delay。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 2229 | `查看${activityName}信息` | {!nc}query | { act: '2245001', appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | — |
| activityLogic @ 2229 | `${activityName}领取任务${i + 1}第${activityData.mission_ex_times_list[i] + 1}次奖励` | {!nc}exchange | { act: '2245002', id: activityData.mission_complete_times_list[i] + i * 10, appid: '353', platform: player.platform, version: player.version, } | — | i &lt; activityData.mission_complete_times_list.length && j &lt; 3 && activityData.mission_complete_times_list[i] &gt; activityData.mission_ex_times_list[i] |
| activityLogic @ 2229 | `${activityName}领取完成${ts[i]}次任务奖励` | {!nc}exchange | { act: '2245003', appid: '353', platform: player.platform, version: player.version, id: i + 1 } | — | i &lt; ts.length && activityData.score &gt;= ts[i] && (activityData.score_ex_flag & (1 &lt;&lt; i)) === 0 |

### [src/FarmMuGuang.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/FarmMuGuang.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1793 | `查看${activityName}信息`、`领取${activityName}-任务${String(task.taskid).slice(-2)}奖励`、`查看${activityName}商城信息`、`${activityName}商城零元购` | farm_muguang、farm_muguang_exchange | {!nc}query、{!nc}exchange |
| 模块入口 @ 4849（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、time、timestamp。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1793 | `查看${activityName}信息` | {!nc}query | { act: '2404001', appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | i &lt; 2 |
| activityLogic @ 1793 | `领取${activityName}-任务${String(task.taskid).slice(-2)}奖励` | {!nc}exchange | { act: '2404002', appid: '353', id: task.taskid, platform: player.platform, version: player.version, } | — | i &lt; 2 && task.flag == 0 && !activityData.l_gift |
| activityLogic @ 1793 | `查看${activityName}商城信息` | {!nc}query | { act: '2406001', id: 4, appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | — |
| activityLogic @ 1793 | `${activityName}商城零元购` | {!nc}exchange | { act: '2406002', appid: '353', id: 4001, num: 1, platform: player.platform, version: player.version, } | — | activityScData.limit1 == 0 |

### [src/FarmPartConversion.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/FarmPartConversion.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 2329 | `查看${activityName}信息` | app_farm_partConversion、app_farm_partConversionExchange | {!nc}cgi_common_activity |
| convertScoreByNeed @ 6995 | — | — | — |
| changeScore @ 9511 | `${activityName}使用${name}x${num}兑换${score}积分` | — | {!nc}cgi_common_activity |
| echangeItem @ 10902 | `${activityName}使用${score}积分兑换${name}x${num}` | — | {!nc}cgi_common_activity |
| 模块入口 @ 11874（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、time、timestamp、cache、delay。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 2329 | `查看${activityName}信息` | {!nc}cgi_common_activity | { act: 'ckdhb_exindex', appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | — |
| changeScore @ 9511 | `${activityName}使用${name}x${num}兑换${score}积分` | {!nc}cgi_common_activity | { act: 'ckdhb_convert', index: index, num: num, appid: '353', platform: player.platform, version: player.version, } | — | — |
| echangeItem @ 10902 | `${activityName}使用${score}积分兑换${name}x${num}` | {!nc}cgi_common_activity | { act: 'ckdhb_ex', id: id, num: num, appid: '353', platform: player.platform, version: player.version, } | — | — |

### [src/FarmSpring.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/FarmSpring.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| exchange @ 999 | 领取春节礼包奖励 | — | {!nc}exchange |
| activityLogic @ 1938 | `查看${activityName}信息`、领取春节礼包奖励 | farm_spring | {!nc}query、{!nc}exchange |
| 模块入口 @ 3450（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、time、timestamp、cache。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| exchange @ 999 | 领取春节礼包奖励 | {!nc}exchange | { act: '2293002', id: id, appid: '353', platform: player.platform, version: player.version, } | — | — |
| activityLogic @ 1938 | `查看${activityName}信息` | {!nc}query | { act: '2293001', appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | — |

### [src/FarmWuHuaMiXin.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/FarmWuHuaMiXin.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| setFirstVtValue @ 1520 | — | — | — |
| getVtValueFromObj @ 1813 | — | — | — |
| activityLogic @ 3810 | `查看${activityName}信息`、`${activityName}领取每日登陆汤圆`、`${activityName}领取每日任意充值汤圆`、`${activityName}复制每日分享`、`${activityName}领取每日分享汤圆`、`${activityName}翻牌一次` | farm_wuhuamixin、farm_wuhuamixin_exchange | {!nc}query、{!nc}exchange |
| generateDrawableIds @ 9868 | — | — | — |
| parseDrawnRows @ 11824 | — | — | — |
| nextFloor @ 12803 | `${activityName}进入下一层`、`查看${activityName}信息` | — | {!nc}exchange、{!nc}query |
| getCategory @ 13692 | — | — | — |
| 模块入口 @ 13813（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、time、timestamp、cache、delay。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 3810 | `查看${activityName}信息` | {!nc}query | { act: '2401001', appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | — |
| activityLogic @ 3810 | `${activityName}领取每日登陆汤圆` | {!nc}exchange | { act: '2401006', id: 1, appid: '353', platform: player.platform, version: player.version, } | — | !cache.get('farm_wuhuamixin_1') |
| activityLogic @ 3810 | `${activityName}领取每日任意充值汤圆` | {!nc}exchange | { act: '2401006', appid: '353', id: 2, platform: player.platform, version: player.version, uIdx: player.uid, uinY: player.uin, } | — | !cache.get('farm_wuhuamixin_2') |
| activityLogic @ 3810 | `${activityName}复制每日分享` | {!nc}exchange | { act: '2401005', appid: '353', platform: player.platform, version: player.version, } | — | !cache.get('farm_wuhuamixin_3') |
| activityLogic @ 3810 | `${activityName}领取每日分享汤圆` | {!nc}exchange | { act: '2401006', appid: '353', id: 3, platform: player.platform, version: player.version, uIdx: player.uid, uinY: player.uin, } | — | !cache.get('farm_wuhuamixin_3') && exchangeResult.ecode === 0 |
| activityLogic @ 3810 | `${activityName}翻牌一次` | {!nc}exchange | { act: '2401002', id: drawList[i], appid: '353', platform: player.platform, version: player.version, } | — | vtKey && activityData[vtKey] &gt; 0 && activityData[vtKey] &gt; 0 |
| nextFloor @ 12803 | `${activityName}进入下一层` | {!nc}exchange | { act: '2401003', appid: '353', platform: player.platform, version: player.version, } | — | — |
| nextFloor @ 12803 | `查看${activityName}信息` | {!nc}query | { act: '2401001', appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | nextFloorResult.ecode == 0 |

### [src/FarmYanLingChouKa.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/FarmYanLingChouKa.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 1595 | — | — | — |
| 回调 #0 @ 1706 | — | — | — |
| activityLogic @ 4620 | `查看${activityName}信息`、`${activityName}免费抽取一次`、`${activityName}抽取一次`、`查看${activityName}折扣礼包信息`、`${activityName}零元购封神气韵`、`查看${activityName}兑换信息`、`${activityName}500气韵兑换唤灵符·源x5`、`${activityName}领取累积抽奖${key}次奖励`、`${activityName}查看任务`、`${activityName}领取任务${String(task.taskid).slice(-2)}奖励`、`${activityName}领取累计任务${task}奖励` | farm_yanlingchouka、farm_yanlingchouka_free、farm_yanlingchouka_exchange | {!nc}query、{!nc}exchange |
| 模块入口 @ 13260（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、time、timestamp、cache。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 4620 | `查看${activityName}信息` | {!nc}query | { act: '2314001', appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | — |
| activityLogic @ 4620 | `${activityName}免费抽取一次` | {!nc}exchange | { act: '2314002', num: 0, appid: '353', platform: player.platform, version: player.version, } | — | activityData.free && activityData.free &gt; 0 |
| activityLogic @ 4620 | `${activityName}抽取一次` | {!nc}exchange | { act: '2314002', num: 1, appid: '353', platform: player.platform, version: player.version, } | — | activityData.vt11101 &gt; 0 && !player.rule.farm_yanlingchouka_free && activityData.vt11101 &gt; 0 |
| activityLogic @ 4620 | `查看${activityName}折扣礼包信息` | {!nc}query | { act: '2400001', appid: '353', id: 2, platform: player.platform, version: player.version, } | retryCount: 3 | — |
| activityLogic @ 4620 | `${activityName}零元购封神气韵` | {!nc}exchange | { act: '2400002', num: 1, id: 2001, appid: '353', platform: player.platform, version: player.version, } | — | activityData_zk.limit1 === 0 |
| activityLogic @ 4620 | `查看${activityName}兑换信息` | {!nc}query | { act: '2316001', id: 1, appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | player.rule.farm_yanlingchouka_exchange && activityData.vt10009 &gt;= 500 |
| activityLogic @ 4620 | `${activityName}500气韵兑换唤灵符·源x5` | {!nc}exchange | { act: '2316002', appid: '353', id: 1003, num: 1, platform: player.platform, version: player.version, } | — | player.rule.farm_yanlingchouka_exchange && activityData.vt10009 &gt;= 500 && activityData_dh.limit3 === 0 |
| activityLogic @ 4620 | `${activityName}领取累积抽奖${key}次奖励` | {!nc}exchange | { act: '2314003', id: i, appid: '353', platform: player.platform, version: player.version, } | — | activityData.tFlag == 0 \|\| !activityData.tFlag.toString(2).split('').reverse()[i - 1] \|\| (activityData.tFlag.toString(2).split('').reverse()[i - 1] && activityData.tFlag.toString(2).split('').reverse()[i - 1] == '0') |
| activityLogic @ 4620 | `${activityName}查看任务` | {!nc}query | { act: '2315001', appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | — |
| activityLogic @ 4620 | `${activityName}领取任务${String(task.taskid).slice(-2)}奖励` | {!nc}exchange | { act: '2315002', id: task.taskid, appid: '353', platform: player.platform, version: player.version, } | — | task.flag == 0 && flagList.some(item =&gt; item.taskid === task.taskid && item.value &lt;= task.value) |
| activityLogic @ 4620 | `${activityName}领取累计任务${task}奖励` | {!nc}exchange | { act: '2315003', id: 23150180 + i, appid: '353', platform: player.platform, version: player.version, } | — | num &gt;= task && (activityData_rw.rflag == 0 \|\| !(activityData_rw.rflag.toString().split('').reverse()[i]) \|\| (activityData_rw.rflag.toString().split('').reverse()[i] && activityData_rw.rflag.toString().split('').reverse()[i] == '0')) |

### [src/FarmYanLingSign.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/FarmYanLingSign.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1943 | `查看${activityName}信息`、`${activityName}领取今日礼包`、`${activityName}领取至臻礼包`、`${activityName}领取第${ts[i]}级贵族礼包` | farm_yanling | {!nc}query、{!nc}exchange |
| 模块入口 @ 4949（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、time、timestamp、cache、delay。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1943 | `查看${activityName}信息` | {!nc}query | { act: '2416001', appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | — |
| activityLogic @ 1943 | `${activityName}领取今日礼包` | {!nc}exchange | { act: '2416003', appid: '353', platform: player.platform, version: player.version, } | — | i &lt; activityData.sign && i &lt; 7 |
| activityLogic @ 1943 | `${activityName}领取至臻礼包` | {!nc}exchange | { act: '2416002', appid: '353', platform: player.platform, version: player.version, } | — | activityData.mvip2 &gt; 0 && activityData.sflag == 0 |
| activityLogic @ 1943 | `${activityName}领取第${ts[i]}级贵族礼包` | {!nc}exchange | { act: '2416004', appid: '353', platform: player.platform, version: player.version, id: i + 1 } | — | i &lt; activityData.sign && i &lt; ts.length && activityData.mvip &gt;= ts[i] && (activityData.vflag & (1 &lt;&lt; i)) === 0 |

### [src/MineActivitymineunearth.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/MineActivitymineunearth.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 960 | — | — | — |
| activityLogic @ 1820 | `查看${activityName}信息`、`${activityName}分享`、`${activityName}查看随机包裹`、`${activityName}开启矿山随机箱x${find.num}` | app_farm_activitymineunearth、app_farm_activitymineunearthChange | {!nc}cgi_common_activity、{!nc}cgi_multipkg |
| 模块入口 @ 4493（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1820 | `查看${activityName}信息` | {!nc}cgi_common_activity | { act: 'ckdhb_index' } | retryCount: 3 | — |
| activityLogic @ 1820 | `${activityName}分享` | {!nc}cgi_common_activity | { act: 'ckdhb_share' } | — | activityData.bj == 0 |
| activityLogic @ 1820 | `${activityName}查看随机包裹` | {!nc}cgi_multipkg | { act: 'index', showtype: 1, platform: player.platform, version: player.version, uIdx: player.uid, uinY: player.uin } | — | player.rule.app_farm_activitymineunearthChange |
| activityLogic @ 1820 | `${activityName}开启矿山随机箱x${find.num}` | {!nc}cgi_multipkg | { act: 'use', itemid: find.id, num: find.num, platform: player.platform, version: player.version, uIdx: player.uid, uinY: player.uin } | — | player.rule.app_farm_activitymineunearthChange && activityInfo.rewardIcon1 && find |

### [src/MineCaiBi.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/MineCaiBi.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1450 | `查看${activityName}信息`、`兑换幸运彩币礼包${idx+1}` | app_farm_caibi | {!nc}act_ios_xyb |
| 模块入口 @ 3417（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、timestamp、time。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1450 | `查看${activityName}信息` | {!nc}act_ios_xyb | {act: 'index'} | retryCount: 3 | — |
| activityLogic @ 1450 | `兑换幸运彩币礼包${idx+1}` | {!nc}act_ios_xyb | { act: 'ex', id: idx+1, } | retryCount: 3 | idx &gt;= 0 && activityData.ex1 &gt;= item1Count && activityData.ex2 &gt;= item2Count && activityData.ex3 &gt;= item3Count |

### [src/MineKaoGuShiDai.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/MineKaoGuShiDai.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1405 | `查看${activityName}信息`、`兑换${info.name}礼包` | app_farm_kaogushidai | {!nc}act_ios_kgsd |
| 模块入口 @ 3237（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、timestamp、time。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1405 | `查看${activityName}信息` | {!nc}act_ios_kgsd | {act: 'index'} | retryCount: 3 | — |
| activityLogic @ 1405 | `兑换${info.name}礼包` | {!nc}act_ios_kgsd | { act: 'ex', id: i, } | retryCount: 3 | i &lt; 4 && activityData.ex1 &gt;= info.ex1 && activityData.ex2 &gt;= info.ex2 && activityData.ex3 &gt;= info.ex3 |

### [src/MineTangGuo.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/MineTangGuo.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1451 | `查看${activityName}信息`、`兑换矿工糖果礼包${idx+1}` | app_farm_tangguo | {!nc}act_ios_kgtg |
| 模块入口 @ 3423（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、timestamp、time。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1451 | `查看${activityName}信息` | {!nc}act_ios_kgtg | {act: 'index'} | retryCount: 3 | — |
| activityLogic @ 1451 | `兑换矿工糖果礼包${idx+1}` | {!nc}act_ios_kgtg | { act: 'ex', id: idx+1, } | retryCount: 3 | idx &gt;= 0 && activityData.ex1 &gt;= item1Count && activityData.ex2 &gt;= item2Count && activityData.ex3 &gt;= item3Count |

### [src/PastureBaoHuHuanJing.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureBaoHuHuanJing.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 2226 | `查看${activityName}信息`、牧场保护环境领取每日赠送的企鹅、牧场保护环境兑换一个夹子、牧场保护环境收拾垃圾一次、`牧场保护环境兑换礼包${giftId}` | pasture_baohuhuanjing、pasture_baohuhuanjing_exchange | {!nc}query、{!nc}exchange |
| 模块入口 @ 5604（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、timestamp、time。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 2226 | `查看${activityName}信息` | {!nc}query | { act: '2094001' } | retryCount: 3 | — |
| activityLogic @ 2226 | 牧场保护环境领取每日赠送的企鹅 | {!nc}exchange | { act: '2094002' } | — | !time.isToday(activityData.l_draw_ts) |
| activityLogic @ 2226 | 牧场保护环境兑换一个夹子 | {!nc}exchange | { act: '2094003' } | — | activityData.l_times &lt; maxTimes && activityData.rep &gt;= 5 |
| activityLogic @ 2226 | 牧场保护环境收拾垃圾一次 | {!nc}exchange | { act: '2094004', id: 1 } | — | activityData.vt1310 &gt; 0 |
| activityLogic @ 2226 | `牧场保护环境兑换礼包${giftId}` | {!nc}exchange | { act: '2094006', id: giftId } | — | counter &lt; 100 |

### [src/PastureBingXueDiaoYu.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureBingXueDiaoYu.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 1383 | — | — | — |
| 回调 #0 @ 1457 | — | — | — |
| 回调 #0 @ 1522 | — | — | — |
| 回调 #0 @ 1588 | — | — | — |
| activityLogic @ 3275 | `查看${activityName}信息`、使用一个鱼饵垂钓一次、`领取冰雪钓鱼累计礼包${giftId}`、`兑换一个冰雪钓鱼${giftInfo?.desc}` | pasture_bingxuediaoyu、pasture_bingxuediaoyu_exchange | {!nc}query、{!nc}exchange |
| 模块入口 @ 7933（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、timestamp、time。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 3275 | `查看${activityName}信息` | {!nc}query | { act: '2186001' } | retryCount: 3 | — |
| activityLogic @ 3275 | 使用一个鱼饵垂钓一次 | {!nc}exchange | { act: '2186002' } | — | activityData.vt1961 &gt; 0 |
| activityLogic @ 3275 | `领取冰雪钓鱼累计礼包${giftId}` | {!nc}exchange | { act: '2186004', id: giftId } | — | giftId &lt;= 5 |
| activityLogic @ 3275 | `兑换一个冰雪钓鱼${giftInfo?.desc}` | {!nc}exchange | { act: '2186003', id: giftId } | — | counter &lt; 100 |

### [src/PastureBuChangGift.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureBuChangGift.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1049 | `查看${activityName}信息`、领取牧场全民礼包 | pasture_buchanggift | {!nc}query、{!nc}exchange |
| 模块入口 @ 2136（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、timestamp、time。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1049 | `查看${activityName}信息` | {!nc}query | { act: '2206001' } | retryCount: 3 | — |
| activityLogic @ 1049 | 领取牧场全民礼包 | {!nc}exchange | { act: '2206002' } | — | !activityData.l_limit |

### [src/PastureChristmasLuckGift.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureChristmasLuckGift.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 3369 | `查看${activityName}信息`、VIP领取、`领取${successThresholds[i] &lt; successThresholds[successThresholds.length - 1] ? "连对" + successThresholds[i] : "闯关"}奖励`、`${activityName}进入下一轮`、`${activityName}开始游戏`、`${activityName}进行选择`、使用闯关卡、`领取积分兑换礼包${item}` | pasture_christmas_luck_gift、pasture_christmas_luck_gift_exchange | {!nc}query、{!nc}exchange |
| 模块入口 @ 10756（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、timestamp、time。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 3369 | `查看${activityName}信息` | {!nc}query | { act: 2080001 } | retryCount: 3 | — |
| activityLogic @ 3369 | VIP领取 | {!nc}exchange | { act: 2080005 } | retryCount: 3 | player.pasture_vip_expired &gt; timestamp() |
| activityLogic @ 3369 | `查看${activityName}信息` | {!nc}query | { act: 2080001 } | retryCount: 3 | player.pasture_vip_expired &gt; timestamp() && vipResult.ecode === 0 |
| activityLogic @ 3369 | `领取${successThresholds[i] &lt; successThresholds[successThresholds.length - 1] ? "连对" + successThresholds[i] : "闯关"}奖励` | {!nc}exchange | { act: 2080003, id: i + 1 } | — | activityData.vt1022 &gt; 0 && activityData.l_fail !== 0 \|\| activityData.l_times &gt;= successThresholds[successThresholds.length - 1] && i &lt; successThresholds.length && activityData.l_times &gt;= successThresholds[i] |
| activityLogic @ 3369 | `${activityName}进入下一轮` | {!nc}exchange | { act: 2080002, id: 3 } | retryCount: 3 | activityData.vt1022 &gt; 0 && activityData.l_fail !== 0 \|\| activityData.l_times &gt;= successThresholds[successThresholds.length - 1] |
| activityLogic @ 3369 | `查看${activityName}信息` | {!nc}query | { act: 2080001 } | — | activityData.vt1022 &gt; 0 && activityData.l_fail !== 0 \|\| activityData.l_times &gt;= successThresholds[successThresholds.length - 1] && nextRoundResult.ecode === 0 |
| activityLogic @ 3369 | `${activityName}开始游戏` | {!nc}exchange | { act: 2080002, id: 0 } | — | activityData.vt1022 &gt; 0 && activityData.l_status === 0 |
| activityLogic @ 3369 | `${activityName}进行选择` | {!nc}exchange | { act: 2080002, id: 1 } | — | activityData.vt1022 &gt; 0 |
| activityLogic @ 3369 | 使用闯关卡 | {!nc}exchange | { act: 2080002, id: 2 } | — | activityData.vt1022 &gt; 0 && chooseResult.ecode === 0 && !(chooseResult.isSucc === 1) && chooseResult.vt1023 &gt; 0 |
| activityLogic @ 3369 | `领取积分兑换礼包${item}` | {!nc}exchange | { act: 2080004, id: item } | — | i &lt;= limitNum |

### [src/PastureHuaLingMiJing.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureHuaLingMiJing.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1159 | `查看${activityName}信息`、采集灵气 | farm_hualingmijing、farm_jingzuanmijing_exchange | {!nc}query、{!nc}exchange |
| 模块入口 @ 2351（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、time、timestamp。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1159 | `查看${activityName}信息` | {!nc}query | { act: '3002001', appid: '353', platform: player.platform, version: player.version, } | retryCount: 3 | — |
| activityLogic @ 1159 | 采集灵气 | {!nc}exchange | { act: '3002002', appid: '353', platform: player.platform, version: player.version, } | — | — |

### [src/PastureHuanLeBiaoYanJi.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureHuanLeBiaoYanJi.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1637 | `查看${activityName}信息`、`兑换欢乐表演季${activityInfo.config.exchange_info[i-1].name}` | pasture_biaoyanentrance | {!nc}query、{!nc}exchange |
| 模块入口 @ 3893（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、timestamp、time。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1637 | `查看${activityName}信息` | {!nc}query | {act: '2195001'} | retryCount: 3 | — |
| activityLogic @ 1637 | `兑换欢乐表演季${activityInfo.config.exchange_info[i-1].name}` | {!nc}exchange | { act: '2195002', id: i } | — | counter &lt; 100 && i &gt;= 1 && activityData.vt2506 &gt;= gift[0] && activityData.vt2507 &gt;= gift[1] && activityData.vt2508 &gt;= gift[2] |

### [src/PastureHuoYueLiBao.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureHuoYueLiBao.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 1070 | — | — | — |
| activityLogic @ 1881 | `查看${activityName}信息`、`领取牧场第[${week}]周活跃礼包${giftId}` | pasture_huoyuelibao | {!nc}query、{!nc}exchange |
| 模块入口 @ 4064（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、timestamp、time。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1881 | `查看${activityName}信息` | {!nc}query | { act: '2222001' } | retryCount: 3 | — |
| activityLogic @ 1881 | `领取牧场第[${week}]周活跃礼包${giftId}` | {!nc}exchange | { act: '2222002', week: week, id: giftId } | — | week &lt;= activityData.week && giftId &lt;= 5 |

### [src/PastureJingLingBaoKu.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureJingLingBaoKu.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1299 | `查看${activityName}奇幻商店信息`、免费抽取一次奇幻商店、`查看${activityName}精灵宝库信息`、免费抽取一次精灵宝库 | pasture_jinglingbaoku | {!mc}cgi_pasture_kingdoms_activity |
| 模块入口 @ 3122（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、timestamp、time。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1299 | `查看${activityName}奇幻商店信息` | {!mc}cgi_pasture_kingdoms_activity | { act: 'a22index' } | retryCount: 3 | — |
| activityLogic @ 1299 | 免费抽取一次奇幻商店 | {!mc}cgi_pasture_kingdoms_activity | { act: 'a22draw', type: 1, opt: 1 } | — | !activityData.free |
| activityLogic @ 1299 | `查看${activityName}精灵宝库信息` | {!mc}cgi_pasture_kingdoms_activity | { act: 'a17index' } | retryCount: 3 | — |
| activityLogic @ 1299 | 免费抽取一次精灵宝库 | {!mc}cgi_pasture_kingdoms_activity | { act: 'a17draw', type: 1, opt: 1 } | — | !activityData1.free |

### [src/PastureJingLingMiBao.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureJingLingMiBao.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 1287 | — | — | — |
| 回调 #0 @ 1366 | — | — | — |
| activityLogic @ 2839 | `查看${activityName}信息`、牧场精灵秘宝使用魔法石一次、`使用秘宝兑换第[${giftId}]个精灵` | pasture_jinglingmibao、pasture_jinglingmibao_exchange | {!nc}query、{!nc}exchange |
| 模块入口 @ 6915（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、timestamp、time。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 2839 | `查看${activityName}信息` | {!nc}query | { act: '1167001' } | retryCount: 3 | — |
| activityLogic @ 2839 | 牧场精灵秘宝使用魔法石一次 | {!nc}exchange | { act: '1167002', id: 1 } | — | activityData.vt2234 &gt; 0 |
| activityLogic @ 2839 | `使用秘宝兑换第[${giftId}]个精灵` | {!nc}exchange | { act: '1167003', id: giftId } | — | counter &lt; 100 |

### [src/PastureJingLingQiYu.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureJingLingQiYu.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 1865 | — | — | — |
| 回调 #0 @ 1945 | — | — | — |
| 回调 #0 @ 2030 | — | — | — |
| activityLogic @ 4373 | `查看${activityName}信息`、`领取精灵奇遇任务${taskDesc}奖励`、精灵奇遇抽奖一次、`领取精灵奇遇累计抽奖${rewardLimits[i]}次奖励`、`兑换奇遇商店物品${goods.name}` | pasture_jing_ling_qi_yu、jing_ling_qi_yu_raffle、pasture_jing_ling_qi_yu_exchange | {!mc}cgi_pasture_kingdoms_activity |
| 模块入口 @ 11692（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、timestamp、time。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 4373 | `查看${activityName}信息` | {!mc}cgi_pasture_kingdoms_activity | { act: 'a20index' } | retryCount: 3 | — |
| activityLogic @ 4373 | `领取精灵奇遇任务${taskDesc}奖励` | {!mc}cgi_pasture_kingdoms_activity | { act: 'a20drawtask', id: taskId } | — | i &lt; taskConfigs.length && allTaskDrawFlags[taskId-1] === "0" && activityData['t' + taskGroupId] &gt;= taskLimit |
| activityLogic @ 4373 | 精灵奇遇抽奖一次 | {!mc}cgi_pasture_kingdoms_activity | { act: 'a20draw', type: 1 } | retryCount: 3 | activityData.tool &gt;= 1 && player.rule.jing_ling_qi_yu_raffle |
| activityLogic @ 4373 | `领取精灵奇遇累计抽奖${rewardLimits[i]}次奖励` | {!mc}cgi_pasture_kingdoms_activity | { act: 'a20cal', type: i + 1 } | — | rewardElements && i &lt; rewardLimits.length && rewardDrawFlags[i] === "0" && activityData.total &gt;= rewardLimits[i] |
| activityLogic @ 4373 | `兑换奇遇商店物品${goods.name}` | {!mc}cgi_pasture_kingdoms_activity | { act: 'a20ex', id: goods.value } | — | await utils.isActivityLastDay(activityType, activityId) && isExchangeTime() && player.rule.pasture_jing_ling_qi_yu_exchange && goodsElements && i &lt; goodsConfigs.length && i &lt;= exchangeNum && tool &gt;= goods.price |

### [src/PastureJiuGongGe.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureJiuGongGe.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1342 | 查看牧场九宫格信息、领取牧场九宫格连续签到奖励、牧场九宫格签到 | pasture_jiugongge_signin | {!mc}cgi_pasture_login_click、{!mc}cgi_pasture_signin_new |
| 模块入口 @ 3455（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、timestamp、time、cache。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1342 | 查看牧场九宫格信息 | {!mc}cgi_pasture_login_click | — | retryCount: 3 | — |
| activityLogic @ 1342 | 领取牧场九宫格连续签到奖励 | {!mc}cgi_pasture_signin_new | { v: '0', flag: '1', days: activityData.days } | — | activityData.bonus |
| activityLogic @ 1342 | 牧场九宫格签到 | {!mc}cgi_pasture_signin_new | { flag: '2', v: '0', pid: pid, yellow: yellow } | — | activityData.sign_num &lt; 2 |

### [src/PastureJuBaoPeng.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureJuBaoPeng.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1327 | `查看${activityName}信息`、`使用粮票×${activityInfo.exchange[activityData.count]['need_coupon']}开启第${activityData.count + 1}聚宝盆` | pasture_jubaopeng | {!nc}query、{!nc}exchange |
| 模块入口 @ 3131（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1327 | `查看${activityName}信息` | {!nc}query | { act: '2310001' } | retryCount: 3 | — |
| activityLogic @ 1327 | `使用粮票×${activityInfo.exchange[activityData.count]['need_coupon']}开启第${activityData.count + 1}聚宝盆` | {!nc}exchange | { act: '2310002' } | — | activityInfo.exchange.length &gt; activityData.count && activityData.coupon &gt;= activityInfo.exchange[activityData.count]['need_coupon'] |

### [src/PastureKouQinDeMoLi.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureKouQinDeMoLi.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 1436 | — | — | — |
| 回调 #0 @ 1524 | — | — | — |
| 回调 #0 @ 1603 | — | — | — |
| 回调 #0 @ 1683 | — | — | — |
| activityLogic @ 3420 | `查看${activityName}信息`、`使用${activityData.vt1834 &gt; 0 ? '银' : '金'}口琴吹奏一次`、`领取口琴的魔力累计礼包${giftId}`、`兑换一个口琴的魔力${giftInfo?.desc}` | pasture_kuoqindemoli、pasture_kuoqindemoli_exchange | {!nc}query、{!nc}exchange |
| 模块入口 @ 8106（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、timestamp、time。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 3420 | `查看${activityName}信息` | {!nc}query | { act: '2045001' } | retryCount: 3 | — |
| activityLogic @ 3420 | `使用${activityData.vt1834 &gt; 0 ? '银' : '金'}口琴吹奏一次` | {!nc}exchange | { act: '2045002', id: activityData.vt1834 &gt; 0 ? 1 : 2 } | — | activityData.vt1834 + activityData.vt1835 &gt; 0 |
| activityLogic @ 3420 | `领取口琴的魔力累计礼包${giftId}` | {!nc}exchange | { act: '2045003', id: giftId } | — | giftId &lt;= 5 |
| activityLogic @ 3420 | `兑换一个口琴的魔力${giftInfo?.desc}` | {!nc}exchange | { act: '2045004', id: giftId } | — | counter &lt; 100 |

### [src/PastureKuangHuanLi.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureKuangHuanLi.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 1140 | — | — | — |
| activityLogic @ 1989 | `查看${activityName}信息`、`领取今日${activityName}`、`领取狂欢礼累计礼包${activityName}` | pasture_kuanghuanli | {!nc}query、{!nc}exchange |
| 模块入口 @ 4470（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、cache、timestamp、time。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1989 | `查看${activityName}信息` | {!nc}query | {act: '2151001'} | retryCount: 3 | — |
| activityLogic @ 1989 | `领取今日${activityName}` | {!nc}exchange | {act: '2151002'} | retryCount: 3 | !time.isToday(activityData.l_limit_ts) |
| activityLogic @ 1989 | `领取狂欢礼累计礼包${activityName}` | {!nc}exchange | {act: '2151004', id: giftId} | retryCount: 3 | player.farm_vip_expired &gt; timestamp() && giftId &lt;= 3 |

### [src/PastureLianHuan.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureLianHuan.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 1609 | — | — | — |
| 回调 #0 @ 1689 | — | — | — |
| 回调 #0 @ 1778 | — | — | — |
| activityLogic @ 3407 | `查看${activityName}信息`、`领取联欢任务${taskId}奖励`、`领取联欢积分礼包${i + 1}`、领取联欢排行榜奖励 | pasture_lian_huan | {!mc}cgi_pasture_kingdoms_activity |
| 模块入口 @ 8003（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、timestamp、time。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 3407 | `查看${activityName}信息` | {!mc}cgi_pasture_kingdoms_activity | { act: 'a15index' } | retryCount: 3 | — |
| activityLogic @ 3407 | `领取联欢任务${taskId}奖励` | {!mc}cgi_pasture_kingdoms_activity | { act: 'a15drawtask', id: taskId } | retryCount: 3 | i &lt; taskConfigs.length && allTaskDrawFlags[i] === "0" && activityData[`l_type${taskType}`] &gt;= taskLimit |
| activityLogic @ 3407 | `领取联欢积分礼包${i + 1}` | {!mc}cgi_pasture_kingdoms_activity | { act: 'a15drawcum', id: i + 1 } | retryCount: 3 | scoreElements && i &lt; scoreLimits.length && scoreDrawFlags[i] === "0" && activityData.score &gt;= scoreLimits[i] |
| activityLogic @ 3407 | 领取联欢排行榜奖励 | {!mc}cgi_pasture_kingdoms_activity | { act: 'a15rank', type: i // 根据原代码，这里可能是2 } | — | await utils.isActivityLastDay(activityType, activityId) && isExchangeTime() |

### [src/PastureLiangPiaoYueKa.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureLiangPiaoYueKa.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1303 | `查看${activityName}信息`、领取粮票月卡每日粮票 | pasture_liangpiaoyueka | {!nc}query、{!nc}exchange |
| 模块入口 @ 2724（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、timestamp、time。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1303 | `查看${activityName}信息` | {!nc}query | { act: id + '001' } | retryCount: 3 | — |
| activityLogic @ 1303 | 领取粮票月卡每日粮票 | {!nc}exchange | { act: id + '002', id: 2 } | — | activityData.vt2814 &gt; 0 && !time.isToday(activityData.l_limit_ts) && activityData.l_limit &lt; 31 |

### [src/PastureMonthSignin.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureMonthSignin.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1607 | 查看牧场签到信息、牧场每日签到、`领取牧场累计签到[${needSignDay}天]奖励` | pasture_month_signin | {!nc}cgi_pasture_month_signin_home、{!nc}cgi_pasture_month_signin_day、{!nc}cgi_pasture_month_signin_draw |
| 模块入口 @ 3624（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、timestamp、time、cache。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1607 | 查看牧场签到信息 | {!nc}cgi_pasture_month_signin_home | { act: '2064001' } | retryCount: 3 | — |
| activityLogic @ 1607 | 牧场每日签到 | {!nc}cgi_pasture_month_signin_day | { act: '2064002', isbu: '0' } | — | !signinData.today_signin |
| activityLogic @ 1607 | `领取牧场累计签到[${needSignDay}天]奖励` | {!nc}cgi_pasture_month_signin_draw | { act: '2064003', id: drawId.toString() } | — | drawId &lt;= 6 |

### [src/PastureQiaoGuanZi.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureQiaoGuanZi.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1273 | 查看牧场敲罐子信息、免费敲一次罐子 | pasture_qiaoguanzi | {!nc}query、{!nc}exchange |
| 模块入口 @ 2617（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、timestamp、time、cache。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1273 | 查看牧场敲罐子信息 | {!nc}query | { act: '2219001' } | retryCount: 3 | — |
| activityLogic @ 1273 | 免费敲一次罐子 | {!nc}exchange | { act: '2219002', type: '1' } | — | — |

### [src/PastureQinLaoMuChangZhu.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureQinLaoMuChangZhu.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1122 | `查看${activityName}信息`、一键领取勤劳牧场主所有奖励 | pasture_qinlaomuchangzhu | {!nc}query、{!nc}exchange |
| 模块入口 @ 2158（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、timestamp、time。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1122 | `查看${activityName}信息` | {!nc}query | { act: '2191001' } | retryCount: 3 | — |
| activityLogic @ 1122 | 一键领取勤劳牧场主所有奖励 | {!nc}exchange | { act: '2191003', type: '1', id: '0' } | — | — |

### [src/PastureQuanEFanLi.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureQuanEFanLi.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1051 | `${activityName}签到` | pasture_quanefanli | {!mc}cgi_common_activity |
| 模块入口 @ 2056（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、timestamp、time、cache。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1051 | `${activityName}签到` | {!mc}cgi_common_activity | {act: 'qeflg_signin'} | — | — |

### [src/PastureSSJingLing.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureSSJingLing.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1816 | `查看${activityName}信息`、`兑换${limit[i].name}` | pasture_yuedu | {!nc}query、{!nc}exchange |
| 模块入口 @ 4189（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、timestamp、time。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1816 | `查看${activityName}信息` | {!nc}query | {act: `${actId}001`} | retryCount: 3 | — |
| activityLogic @ 1816 | `兑换${limit[i].name}` | {!nc}exchange | { act: `${actId}003`, id: i + 1, } | retryCount: 3 | i &gt;= 0 && activityData.vt_1 &gt;= needNum[0] && activityData.vt_2 &gt;= needNum[1] && activityData['l_limit_libao' + (i + 1)] &lt; Number(limit[i].limitBuyTimes) |

### [src/PastureShenMiDeTaoGuan.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureShenMiDeTaoGuan.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 1499 | — | — | — |
| 回调 #0 @ 1588 | — | — | — |
| 回调 #0 @ 1668 | — | — | — |
| activityLogic @ 3375 | `查看${activityName}信息`、领取牧场VIP额外赠送的免费锤子、使用锤子敲一次陶罐、`领取神秘的陶罐累计礼包${giftId}`、`兑换一个神秘的陶罐${gitNames[Number(giftId)]}` | pasture_shenmitaoguan、pasture_shenmitaoguan_exchange | {!nc}query、{!nc}exchange |
| 模块入口 @ 8192（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、timestamp、time。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 3375 | `查看${activityName}信息` | {!nc}query | { act: '2138001' } | retryCount: 3 | — |
| activityLogic @ 3375 | 领取牧场VIP额外赠送的免费锤子 | {!nc}exchange | { act: '2138004', id: 2 } | — | (player.pasture_vip_expired &gt; timestamp()) && !time.isToday(activityData.vip_draw_ts) |
| activityLogic @ 3375 | 使用锤子敲一次陶罐 | {!nc}exchange | { act: '2138002', id: 2 } | — | activityData.vt763 &gt; 0 |
| activityLogic @ 3375 | `领取神秘的陶罐累计礼包${giftId}` | {!nc}exchange | { act: '2138005', id: giftId } | — | giftId &lt;= 5 |
| activityLogic @ 3375 | `兑换一个神秘的陶罐${gitNames[Number(giftId)]}` | {!nc}exchange | { act: '2138003', id: giftId } | — | counter &lt; 100 |

### [src/PastureShouHuoShiGuang.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureShouHuoShiGuang.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 1757 | — | — | — |
| getPriceValue @ 1929 | — | — | — |
| activityLogic @ 3954 | `查看${activityName}信息`、`领取时光累登${i + 1}天奖励`、`领取时光任务${i + 1}奖励`、`兑换收获时光商品${shopIndex}` | pasture_shouhuo_shiguang、pasture_shouhuo_shiguang_exchange、pasture_shouhuo_shiguang_list、pasture_shouhuo_shiguang_lp | {!mc}cgi_pasture_kingdoms_activity |
| 模块入口 @ 9948（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、timestamp、time。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 3954 | `查看${activityName}信息` | {!mc}cgi_pasture_kingdoms_activity | { act: 'a16index' } | retryCount: 3 | — |
| activityLogic @ 3954 | `领取时光累登${i + 1}天奖励` | {!mc}cgi_pasture_kingdoms_activity | { act: 'a16draw', id: i + 1 } | — | i &lt; activityData.l_day && i &lt; 7 && dayDrawFlags[i] === "0" |
| activityLogic @ 3954 | `领取时光任务${i + 1}奖励` | {!mc}cgi_pasture_kingdoms_activity | { act: 'a16task', id: i + 1 } | — | i &lt; taskDrawFlags.length && taskDrawFlags[i] === "0" && activityData[sgtaskid[i + 1]] &gt;= limit[i] |
| activityLogic @ 3954 | `兑换收获时光商品${shopIndex}` | {!mc}cgi_pasture_kingdoms_activity | { act: 'a16buy', id: shopIndex } | retryCount: 3 | player.rule.pasture_shouhuo_shiguang_exchange && await utils.isActivityLastDay(activityType, activityId) && isExchangeTime() && choice &gt;= 1 && choice &lt;= 13 && i &lt; remainingExchanges |

### [src/PastureSpringFestival.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureSpringFestival.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 2160 | `查看${activityName}信息`、`领取任务${i}奖励`、`消耗红包[${exchangeItem.price}]兑换${exchangeItem.rewardName}` | pasture_springfestival、pasture_springfestival_exchange | {!mc}cgi_pasture_kingdoms_activity |
| 模块入口 @ 5253（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、timestamp、time。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 2160 | `查看${activityName}信息` | {!mc}cgi_pasture_kingdoms_activity | { act: 'a25index' } | retryCount: 3 | — |
| activityLogic @ 2160 | `领取任务${i}奖励` | {!mc}cgi_pasture_kingdoms_activity | { act: 'a25task', id: i } | — | i &lt;= 10 && activityData['t' + i] && activityData['t' + i] &gt; 0 && (activityData.s == 0 \|\| !activityData.s.toString(2).split('').reverse()[i - 1] \|\| (activityData.s.toString(2).split('').reverse()[i - 1] && activityData.s.toString(2).split('').reverse()[i - 1] == '0')) |
| activityLogic @ 2160 | `消耗红包[${exchangeItem.price}]兑换${exchangeItem.rewardName}` | {!mc}cgi_pasture_kingdoms_activity | { act: 'a25ex', id: i + 1, num: 1 } | — | i &lt; activityInfo.config.exchangeList.length && exchangeItem.LimitCount &gt; activityData['e' + (i + 1)] && activityData.num &gt;= exchangeItem.price |

### [src/PastureSuperRaceWeek.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureSuperRaceWeek.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1578 | `查看${activityName}信息`、`查看${activityName}领取信息`、`${task.taskDesc},领取奖励` | pasture_superraceweek | {!mc}cgi_pasture_kingdoms_activity、{!nc}query |
| 模块入口 @ 3320（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、timestamp、time。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1578 | `查看${activityName}信息` | {!mc}cgi_pasture_kingdoms_activity | {act: 'a28index'} | retryCount: 3 | — |
| activityLogic @ 1578 | `查看${activityName}领取信息` | {!nc}query | {act: '9995001'} | retryCount: 3 | — |
| activityLogic @ 1578 | `${task.taskDesc},领取奖励` | {!mc}cgi_pasture_kingdoms_activity | { act: 'a28task', id: task.taskId } | — | i &lt; taskCount && task.targetValue &lt;= activityData[`t_${task.taskType}`] |

### [src/PastureTianZiWeiLie.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureTianZiWeiLie.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1812 | `查看${activityName}信息`、`${activityName}投掷骰子一次`、`${activityName}领取${Number.parseInt(activityData.roundl) + 1}圈数达成奖励` | pasture_tianziweilie | {!nc}cgi_common_activity |
| 模块入口 @ 3970（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、cache。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1812 | `查看${activityName}信息` | {!nc}cgi_common_activity | {act: 'dfwmc_index'} | retryCount: 3 | — |
| activityLogic @ 1812 | `${activityName}投掷骰子一次` | {!nc}cgi_common_activity | {act: 'dfwmc_play', type: 0} | — | activityData.dice &gt; 0 && activityData.dice &gt; 0 |
| activityLogic @ 1812 | `${activityName}领取${Number.parseInt(activityData.roundl) + 1}圈数达成奖励` | {!nc}cgi_common_activity | {act: 'dfwmc_ex', id: activityData.roundl} | — | activityData.round &gt; 0 && activityData.roundl != activityData.round && activityData.roundl != activityData.round |

### [src/PastureVIPXingYunLi.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureVIPXingYunLi.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1074 | `查看${activityName}信息`、消耗一张抽奖券抽取一次幸运礼 | pasture_vipxingyunli | {!nc}query、{!nc}exchange |
| 模块入口 @ 2109（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、timestamp、time。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1074 | `查看${activityName}信息` | {!nc}query | { act: '2168001' } | retryCount: 3 | — |
| activityLogic @ 1074 | 消耗一张抽奖券抽取一次幸运礼 | {!nc}exchange | { act: '2168002' } | — | activityData.vt2246 &gt; 0 |

### [src/PastureVipDayGift.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureVipDayGift.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1281 | `查看${activityName}信息`、领取牧场VIP每日礼包、领取牧场VIP每日特权礼包 | pasture_vipdaygift | {!mc}cgi_pasture_vip |
| 模块入口 @ 2967（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、timestamp、time、cache。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1281 | `查看${activityName}信息` | {!mc}cgi_pasture_vip | { act: 'index' } | retryCount: 3 | — |
| activityLogic @ 1281 | 领取牧场VIP每日礼包 | {!mc}cgi_pasture_vip | { act: 'daygift' } | — | !activityData.daygift_num |
| activityLogic @ 1281 | 领取牧场VIP每日特权礼包 | {!mc}cgi_pasture_vip | { act: 'get' } | — | activityData.vip_s == 1 && !(await cache.get('pasture_vipGiftMCActivity_today')) |

### [src/PastureVipGift.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureVipGift.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1703 | `查看${activityName}信息`、领取牧场VIP回馈礼包、领取牧场VIP开通礼包、领取牧场VIP年费礼包 | pasture_vipgift | {!nc}query、{!nc}exchange、{!mc}cgi_pasture_vip_score |
| 模块入口 @ 3979（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、timestamp、time。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1703 | `查看${activityName}信息` | {!nc}query | { act: '2157001' } | retryCount: 3 | — |
| activityLogic @ 1703 | 领取牧场VIP回馈礼包 | {!nc}exchange | { act: '2157002', id: 1 } | — | !activityData.vipgift && activityData.isvip |
| activityLogic @ 1703 | 领取牧场VIP开通礼包 | {!mc}cgi_pasture_vip_score | { act: 'get', itemid: 2 } | — | !activityData.openvipgift && activityData.isopen |
| activityLogic @ 1703 | 领取牧场VIP年费礼包 | {!mc}cgi_pasture_vip_score | { act: 'get', itemid: 3 } | — | !activityData.yearvipgift && activityData.isyearvip |

### [src/PastureWeiDuanGift.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureWeiDuanGift.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1107 | `查看${activityName}信息`、领取牧场新微端礼包、领取牧场新微端周礼包 | pasture_weiduan_gift | {!nc}query、{!nc}exchange |
| 模块入口 @ 2604（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1107 | `查看${activityName}信息` | {!nc}query | { act: '2152001' } | retryCount: 3 | — |
| activityLogic @ 1107 | 领取牧场新微端礼包 | {!nc}exchange | { act: '2152002', id: '1' } | — | !activityData.l_limit |
| activityLogic @ 1107 | 领取牧场新微端周礼包 | {!nc}exchange | { act: '2152002', id: '2' } | — | !activityData.l_week |

### [src/PastureXinCunHongBao.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureXinCunHongBao.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1992 | `查看${activityName}信息`、领取牧场新春VIP红包、`兑换一个牧场新春礼包${maxLimitInfo}` | pasture_xincunhongbao、pasture_xincunhongbao_exchange | {!nc}query、{!nc}exchange |
| 模块入口 @ 4788（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、timestamp、time、cache。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1992 | `查看${activityName}信息` | {!nc}query | { act: '2230001' } | retryCount: 3 | — |
| activityLogic @ 1992 | 领取牧场新春VIP红包 | {!nc}exchange | { act: '2230003' } | — | player.pasture_vip_expired &gt; timestamp() && !(await cache.get('pasture_xincunhongbao_today_get')) |
| activityLogic @ 1992 | `兑换一个牧场新春礼包${maxLimitInfo}` | {!nc}exchange | { act: '2230004', id: maxLimitInfo } | — | counter &lt; 100 |

### [src/PastureXingYunXiaoHaiXing.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureXingYunXiaoHaiXing.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 1330 | — | — | — |
| 回调 #0 @ 1405 | — | — | — |
| activityLogic @ 3302 | `查看${activityName}信息`、使用面包收集海星一次、使用海星兑换大奖一次、`领取幸运小海星累计礼包${giftId}`、`兑换一个幸运小海星${giftLimit?.desc}` | pasture_xingyunxiaohaixing、pasture_xingyunxiaohaixing_exchange | {!nc}query、{!nc}exchange |
| 模块入口 @ 9047（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、timestamp、time。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 3302 | `查看${activityName}信息` | {!nc}query | {act: '2089001'} | retryCount: 3 | — |
| activityLogic @ 3302 | 使用面包收集海星一次 | {!nc}exchange | { act: '2089002' } | — | activityData.vt1915 &gt; 0 \|\| activityData.vt1916 &gt; 0 |
| activityLogic @ 3302 | 使用海星兑换大奖一次 | {!nc}exchange | { act: '2089003' } | — | activityData.vt1912 &gt;= 2 && activityData.vt1913 &gt;= 2 && activityData.vt1914 &gt;= 2 |
| activityLogic @ 3302 | `领取幸运小海星累计礼包${giftId}` | {!nc}exchange | { act: '2089005', id: giftId } | — | giftId &lt;= 5 |
| activityLogic @ 3302 | `兑换一个幸运小海星${giftLimit?.desc}` | {!nc}exchange | { act: '2089004', id: giftId[i-1] } | — | counter &lt; 100 && i &lt;= 4 |

### [src/PastureXingZuoXingYunZhu.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureXingZuoXingYunZhu.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 1670 | — | — | — |
| 回调 #0 @ 1759 | — | — | — |
| 回调 #0 @ 1839 | — | — | — |
| 回调 #0 @ 1919 | — | — | — |
| activityLogic @ 3926 | `查看${activityName}信息`、领取牧场VIP额外赠送的免费星座符、领取星座幸运珠幸运大奖、星座幸运珠探险一次、`领取星座幸运珠累计礼包${giftId}`、`兑换一个星座幸运珠${giftInfo?.desc}` | pasture_xingzuoxingyunzhu、pasture_xingzuoxingyunzhu_exchange | {!nc}query、{!nc}exchange |
| 模块入口 @ 10239（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、timestamp、time。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 3926 | `查看${activityName}信息` | {!nc}query | { act: '2068001' } | retryCount: 3 | — |
| activityLogic @ 3926 | 领取牧场VIP额外赠送的免费星座符 | {!nc}exchange | { act: '2068004' } | — | player.pasture_vip_expired &gt; timestamp() && !time.isToday(activityData.vip_draw_ts) |
| activityLogic @ 3926 | 领取星座幸运珠幸运大奖 | {!nc}exchange | { act: '2068005' } | — | activityData.l_level &gt;= 6 |
| activityLogic @ 3926 | 星座幸运珠探险一次 | {!nc}exchange | { act: '2068002' } | — | activityData.vt1846 + activityData.vt1950 &gt; 0 |
| activityLogic @ 3926 | `领取星座幸运珠累计礼包${giftId}` | {!nc}exchange | { act: '2068006', id: giftId } | — | giftId &lt;= 5 |
| activityLogic @ 3926 | `兑换一个星座幸运珠${giftInfo?.desc}` | {!nc}exchange | { act: '2068003', id: giftId } | — | counter &lt; 100 |

### [src/PastureYellowGift.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureYellowGift.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 951 | 领取牧场黄钻礼包 | pasture_yellow_gift | {!mc}cgi_accept_gift |
| 模块入口 @ 1799（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、timestamp、time、cache。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 951 | 领取牧场黄钻礼包 | {!mc}cgi_accept_gift | — | — | — |

### [src/PastureYouYuanXunBao.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureYouYuanXunBao.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 2296 | `查看${activityName}信息`、领取游园寻宝每日免费门票、`兑换游园寻宝礼包${giftId}`、领取游园寻宝进度礼包 | pasture_youyuanxunbao、pasture_youyuanxunbao_exchange | {!nc}query、{!nc}exchange |
| 模块入口 @ 5717（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、timestamp、time。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 2296 | `查看${activityName}信息` | {!nc}query | { act: '2164001' } | retryCount: 3 | — |
| activityLogic @ 2296 | 领取游园寻宝每日免费门票 | {!nc}exchange | { act: '2164004' } | — | !activityData.l_limitdiff |
| activityLogic @ 2296 | `兑换游园寻宝礼包${giftId}` | {!nc}exchange | { act: '2164002', id: giftId } | — | counter &lt; 100 |
| activityLogic @ 2296 | 领取游园寻宝进度礼包 | {!nc}exchange | { act: '2164003' } | — | activityData.l_complete &gt;= 100 |

### [src/PastureYuLinLingZhu.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureYuLinLingZhu.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1353 | `${activityName}信息`、`${activityName}领取领主${activityData.viplv}每日礼包`、`${activityName}领取领主${activityData.viplv}礼包` | pasture_yulinglingzhu | {!mc}cgi_pasture_sprite_garden |
| 模块入口 @ 3196（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、timestamp、time、cache。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1353 | `${activityName}信息` | {!mc}cgi_pasture_sprite_garden | {act: 'mod_vip',opt:1} | retryCount: 3 | — |
| activityLogic @ 1353 | `${activityName}领取领主${activityData.viplv}每日礼包` | {!mc}cgi_pasture_sprite_garden | {act: 'mod_vip', opt: 3} | retryCount: 3 | activityData.daylimit &lt;= activityData.viplv |
| activityLogic @ 1353 | `${activityName}领取领主${activityData.viplv}礼包` | {!mc}cgi_pasture_sprite_garden | {act: 'mod_vip', opt: 2, id: activityData.viplv} | retryCount: 3 | activityData.limit &lt;= activityData.viplv |

### [src/PastureYueKa.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureYueKa.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1268 | `查看${activityName}信息`、领取表演体力普通月卡、领取表演体力高级月卡 | pasture_biaoyanyueka | {!nc}query、{!nc}exchange |
| 模块入口 @ 2828（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、timestamp、time。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1268 | `查看${activityName}信息` | {!nc}query | { act: '2210001' } | retryCount: 3 | — |
| activityLogic @ 1268 | 领取表演体力普通月卡 | {!nc}exchange | { act: '2210002', type: 1, } | — | activityData.l_ldays &gt; 0 && activityData.l_llimit == 0 |
| activityLogic @ 1268 | 领取表演体力高级月卡 | {!nc}exchange | { act: '2210002', type: 2 } | — | activityData.l_hdays &gt; 0 && activityData.l_hlimit == 0 |

### [src/PastureZhouNianQingDian.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/PastureZhouNianQingDian.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| activityLogic @ 1113 | `查看${activityName}信息`、领取牧场周年庆典礼包 | pasture_zhounianqingdian | {!nc}query、{!nc}exchange |
| 模块入口 @ 2215（字节码） | — | — | — |

从 Shark 宿主导入 utils、player、logger、timestamp、time。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| activityLogic @ 1113 | `查看${activityName}信息` | {!nc}query | { act: '2238001' } | retryCount: 3 | — |
| activityLogic @ 1113 | 领取牧场周年庆典礼包 | {!nc}exchange | { act: '2238002' } | — | activityData.l_gift &lt; 2 && activityData.vt2655 &gt;= 100 |

### [src/utils.jsc](../_shark/%E6%B4%BB%E5%8A%A8%5B%E6%88%92%5D%402.7.1/src/utils.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| isExchangeTime @ 571 | — | — | — |
| exchangeTimeLeft @ 816 | — | — | — |
| delayRequest @ 1055 | — | — | — |
| parseQQListStr @ 1382 | — | — | — |
| isYellowDiamond @ 1832 | 获取是否是黄钻 | — | {!nc}cgi_farm_index |
| 模块入口 @ 2093（字节码） | — | — | — |

从 Shark 宿主导入 time、timestamp、delay、request。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| isYellowDiamond @ 1832 | 获取是否是黄钻 | {!nc}cgi_farm_index | { act: 'run' } | retryCount: 3 | — |

<a id="plugin-12"></a>

## 12　潜艇自动化[柠檬]@1.0.8

### [adpter.jsc](../_shark/%E6%BD%9C%E8%89%87%E8%87%AA%E5%8A%A8%E5%8C%96%5B%E6%9F%A0%E6%AA%AC%5D%401.0.8/adpter.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 2486 | — | — | — |
| 回调 #0 @ 2566 | — | — | — |
| 回调 #0 @ 2647 | — | — | — |
| 回调 #0 @ 2717 | — | — | — |
| 回调 #0 @ 2812 | — | — | — |
| 回调 #0 @ 2902 | — | — | — |
| 回调 #0 @ 3000 | — | — | — |
| 回调 #0 @ 3071 | — | — | — |
| 回调 #0 @ 3123 | — | — | — |
| 回调 #0 @ 3289 | — | — | — |
| 回调 #0 @ 3902 | — | — | — |
| 回调 #0 @ 4405 | — | — | — |
| 回调 #0 @ 4481 | — | — | — |
| 回调 #0 @ 4532 | — | — | — |
| 回调 #0 @ 4583 | — | — | — |
| 回调 #0 @ 4634 | — | — | — |
| 回调 #0 @ 4685 | — | — | — |
| 回调 #0 @ 4736 | — | — | — |
| 回调 #0 @ 4787 | — | — | — |
| 回调 #0 @ 4838 | — | — | — |
| 回调 #0 @ 4889 | — | — | — |
| 回调 #0 @ 4941 | — | — | — |
| 回调 #0 @ 4993 | — | — | — |
| 回调 #0 @ 5045 | — | — | — |
| 回调 #0 @ 5097 | — | — | — |
| 回调 #0 @ 5149 | — | — | — |
| 回调 #0 @ 5201 | — | — | — |
| 回调 #0 @ 5253 | — | — | — |
| 回调 #0 @ 5305 | — | — | — |
| 回调 #0 @ 5357 | — | — | — |
| 回调 #0 @ 5409 | — | — | — |
| 回调 #0 @ 5461 | — | — | — |
| 回调 #0 @ 5513 | — | — | — |
| 回调 #0 @ 5565 | — | — | — |
| 回调 #0 @ 5617 | — | — | — |
| 回调 #0 @ 5669 | — | — | — |
| 回调 #0 @ 5721 | — | — | — |
| 回调 #0 @ 5773 | — | — | — |
| 回调 #0 @ 5835 | — | — | — |
| 回调 #0 @ 6019 | — | — | — |
| 回调 #0 @ 6469 | — | — | — |
| 回调 #0 @ 7030 | — | — | — |
| 回调 #0 @ 7329 | — | — | — |
| 回调 #0 @ 7465 | — | — | — |
| 回调 #0 @ 7630 | — | — | — |
| 回调 #0 @ 7748 | — | — | — |
| 回调 #0 @ 7976 | — | — | req.url |
| 回调 #0 @ 8416 | — | — | — |
| 回调 #0 @ 9251 | — | — | — |
| 回调 #0 @ 10796 | — | — | — |
| 回调 #0 @ 12886 | — | — | — |
| 回调 #0 @ 13374 | — | — | — |
| 模块入口 @ 13616（字节码） | — | — | — |

从 Shark 宿主导入 handle、logger、request、delay、timestamp、player、utils、time、cache、warning。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| 回调 #0 @ 7976 | req.name | req.url | req.data | query: req.query, retryCount: req.retryCount, retryDelay: req.retryDelay, options: { successEcodes: req.successEcodes, startTime: req.start ? Math.floor(req.start / 1000) : 0, requestCount: req.count, requestInterval: req.interval, } | — |

### [main.jsc](../_shark/%E6%BD%9C%E8%89%87%E8%87%AA%E5%8A%A8%E5%8C%96%5B%E6%9F%A0%E6%AA%AC%5D%401.0.8/main.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 模块入口 @ 78（字节码） | — | — | — |

### [plugin.jsc](../_shark/%E6%BD%9C%E8%89%87%E8%87%AA%E5%8A%A8%E5%8C%96%5B%E6%9F%A0%E6%AA%AC%5D%401.0.8/plugin.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| initData @ 8109 | — | — | — |
| 回调 #0 @ 8326 | — | — | — |
| 回调 #0 @ 8405 | — | — | — |
| 回调 #0 @ 8467 | — | — | — |
| 回调 #0 @ 8516 | — | — | — |
| 回调 #0 @ 8578 | — | — | — |
| buildData @ 13434 | 初心者号、探险家号、勇气号、阳光号、挑战者号、梦想号、寻宝者号、追光者号、海恋号、终结者号、外星人号、大鲨鱼号、魔法球号、三栖豪车、土豪金号、1号海域(最大深度9)、2号海域(最大深度14)、3号海域(最大深度20)、4号海域(最大深度28)、5号海域(最大深度38)、6号海域(最大深度50)、7号海域(最大深度64)、8号海域(最大深度80)、9号海域(最大深度98)、10号海域(最大深度118)、初级零件、中级零件、高级零件、超级零件、抵御碎片、加速碎片、探索碎片、节能碎片、掠夺碎片、红色营养液、黄色营养液、白色营养液、深海红晶石、深海蓝晶石、深海绿晶石、深海黄晶石、三色精华、七彩精华、改装晶块、叉枝藻、粗枝软骨藻、鹅掌菜、海人草、海蛇草、拟厚膜藻、石莼、小石花菜、初级零件×1、初级零件×2、初级零件×5、中级零件×1、中级零件×2、中级零件×5、高级零件×1、高级零件×2、高级零件×5、超级零件×1、超级零件×2、超级零件×5、抵御碎片×1、加速碎片×1、探索碎片×1、节能碎片×1、掠夺碎片×1、抵御碎片×2、加速碎片×2、探索碎片×2、节能碎片×2、掠夺碎片×2、深海红晶石×1、深海蓝晶石×1、深海绿晶石×1、深海黄晶石×1、白色营养液×1、红色营养液×1、黄色营养液×1、白色营养液×2、红色营养液×2、黄色营养液×2、白色营养液×5、红色营养液×5、黄色营养液×5、深海红晶石×2、深海蓝晶石×2、深海绿晶石×2、深海黄晶石×2、深海红晶石×5、深海蓝晶石×5、深海绿晶石×5、深海黄晶石×5、三色精华×1、三色精华×2、三色精华×5、七彩精华×1、七彩精华×2、七彩精华×5、抵御、加速、探险、节能、掠夺 | — | — |
| num @ 30908 | — | — | — |
| nextTimestamp @ 31289 | — | — | — |
| 回调 #0 @ 31838 | — | — | — |
| getSkillDepth @ 32256 | — | — | — |
| warningStart @ 32587 | — | — | — |
| warningStop @ 32865 | — | — | — |
| 回调 #0 @ 34700 | — | — | — |
| 回调 #0 @ 34849 | — | — | — |
| 回调 #0 @ 35241 | — | — | — |
| 回调 #0 @ 35485 | — | — | — |
| 回调 #0 @ 35665 | — | — | — |
| 回调 #0 @ 35704 | — | — | — |
| 回调 #0 @ 35763 | — | — | — |
| 回调 #0 @ 35825 | — | — | — |
| 回调 #0 @ 35882 | — | — | — |
| 回调 #0 @ 35939 | — | — | — |
| 回调 #0 @ 36088 | — | — | — |
| 回调 #0 @ 36197 | — | — | — |
| 回调 #0 @ 36322 | — | — | — |
| 回调 #0 @ 36364 | — | — | — |
| 回调 #0 @ 36566 | — | — | — |
| 回调 #0 @ 36845 | — | — | — |
| 回调 #0 @ 36891 | — | — | — |
| 回调 #0 @ 36948 | — | — | — |
| 回调 #0 @ 37003 | — | — | — |
| 回调 #0 @ 37049 | — | — | — |
| 回调 #0 @ 37110 | — | — | — |
| 回调 #0 @ 37249 | — | — | — |
| 回调 #0 @ 37470 | — | — | — |
| 回调 #0 @ 37530 | — | — | — |
| 回调 #0 @ 37596 | — | — | — |
| 回调 #0 @ 37721 | — | — | — |
| 回调 #0 @ 38035 | — | — | — |
| 回调 #0 @ 38675 | — | — | — |
| 回调 #0 @ 39117 | — | — | — |
| 回调 #0 @ 39311 | — | — | — |
| 回调 #0 @ 39705 | — | — | — |
| 回调 #0 @ 56190 | 获取潜艇订单及存货列表、`提交深海${id}号订单, 金币×${addCoin}, 经验×${addExp}, ${message}!`、`刷新深海${id}号订单, 金币×${addCoin}, 经验×${addExp}, ${message}!`、获取深海探险所有信息、`消耗改装晶块×1, 重置${s.index}号潜艇[${subName}]!`、`卸下${s.index}号潜艇[${subName}]槽${bit}技能[${initData('skill')[sk.id].name} lv.${sk.level}]${swapInfo}!`、`安装[${initData('skill')[sid].name} lv.${target.level}]到${s.index}号潜艇[${subName}]槽${emptyBit}!`、获取潜艇商店物品列表、`花费${price}购买${name}`、`使用${itemName}×${data.num}升级${name}!`、`提升${name}深度到${high + 1}!`、`消耗金币×${unlockCoin}, 解锁潜艇[${name}]!`、`消耗金币×${needCoin}, 解锁${next}号订单!`、`消耗${fragName}×100, 合成技能[${itemObj[1550 + sid]}]!`、`消耗${fragName}×${need}, 升级技能[${itemObj[1550 + sid]}]到${best.level + 1}级!`、`消耗${fragName}×10, 解锁${nextArea}号海域!`、刷新油桶、`正在打开${startIndex}号油桶`、`${name}正在返航, 五分钟后可领取奖励!`、`${name}探险结束!正在结算!`、`消耗燃油${areaOil}升,派出${name}前往${id}号海域探索!预计可获得: ${itemNames.join(', ')}!` | — | {!nc}exchange、{!nc}query |
| 回调 #0 @ 106914 | — | — | — |
| 回调 #0 @ 107310 | — | — | — |
| 回调 #0 @ 107777 | — | — | — |
| 回调 #0 @ 108117 | — | — | — |
| 回调 #0 @ 108200 | — | — | — |
| 回调 #0 @ 108261 | — | — | — |
| 回调 #0 @ 108334 | — | — | — |
| 回调 #0 @ 108405 | — | — | — |
| 回调 #0 @ 108462 | — | — | — |
| 回调 #0 @ 108927 | cfg.name \|\| `技能${e.id}` | — | — |
| 回调 #0 @ 109975 | itemObj[1550 + sid] \|\| `技能碎片${sid}` | — | — |
| 回调 #0 @ 110351 | — | — | — |
| 回调 #0 @ 110618 | (ships[s.index - 1] \|\| {}).name \|\| '未知' | — | — |
| 回调 #0 @ 112794 | 获取深海探险面板信息、异常、编号、潜艇、经验等级、状态、剩余工作时间、信息、技能、cfg.name \|\| `技能${e.id}`、itemObj[1550 + sid] \|\| `技能碎片${sid}`、(ships[s.index - 1] \|\| {}).name \|\| '未知' | — | {!nc}query |
| 回调 #0 @ 119228 | levelup、`手动升级技能[${name}]到${level + 1}级!`、install、`安装[${name}]到${shipIndex}号潜艇[${shipName}]槽${bit}!`、compose、`消耗技能碎片×100, 手动合成技能[${name}]!` | — | {!nc}exchange |
| 模块入口 @ 121111（字节码） | — | — | — |

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| 回调 #0 @ 56190 | 获取潜艇订单及存货列表 | {!nc}exchange | { act: 2110008, cmd: 'index' } | — | 1 && oresLength |
| 回调 #0 @ 56190 | `提交深海${id}号订单, 金币×${addCoin}, 经验×${addExp}, ${message}!` | {!nc}exchange | { act: 2110008, cmd: 'draw', id, } | — | 1 && oresLength && !status && pass |
| 回调 #0 @ 56190 | `刷新深海${id}号订单, 金币×${addCoin}, 经验×${addExp}, ${message}!` | {!nc}exchange | { act: 2110008, cmd: 'ref', id, } | — | 1 && oresLength && !status && !(pass) |
| 回调 #0 @ 56190 | 获取深海探险所有信息 | {!nc}query | { act: 2110001, uin: selfUin } | — | 1 |
| 回调 #0 @ 56190 | `消耗改装晶块×1, 重置${s.index}号潜艇[${subName}]!` | {!nc}exchange | { act: 2110015, index: s.index, } | — | 1 && autoResetShip && i &lt; submarines.length && (s.jg \|\| 0) &gt; 5 \|\| (s.wz \|\| 0) &gt; 5 \|\| (s.shb \|\| 0) &gt; 5 \|\| (s.xy \|\| 0) &gt; 5 |
| 回调 #0 @ 56190 | `卸下${s.index}号潜艇[${subName}]槽${bit}技能[${initData('skill')[sk.id].name} lv.${sk.level}]${swapInfo}!` | {!nc}exchange | { act: 2110005, cmd: 'down', skillindex: skIdx, bit, index: s.index, } | — | 1 && autoInstallSkill && bit &lt;= 3 && sk && (sk.id === 1 \|\| sk.id === 5 \|\| canSwap) |
| 回调 #0 @ 56190 | `安装[${initData('skill')[sid].name} lv.${target.level}]到${s.index}号潜艇[${subName}]槽${emptyBit}!` | {!nc}exchange | { act: 2110005, cmd: 'up', skillindex: target.index, bit: emptyBit, index: s.index, } | — | 1 && autoInstallSkill |
| 回调 #0 @ 56190 | 获取潜艇商店物品列表 | {!nc}query | { act: 2110010 } | — | 1 && goodsIds.length && (!finish && enoughMoney \|\| now &gt;= shopTimestamp) |
| 回调 #0 @ 56190 | `花费${price}购买${name}` | {!nc}exchange | { act: 2110012, id, } | — | 1 && goodsIds.length && (!finish && enoughMoney \|\| now &gt;= shopTimestamp) && runMode === 1 && goodsList.some(g =&gt; g.goodsId === gid) |
| 回调 #0 @ 56190 | `花费${price}购买${name}` | {!nc}exchange | { act: 2110012, id, } | — | 1 && goodsIds.length && (!finish && enoughMoney \|\| now &gt;= shopTimestamp) && runMode === 1 && i &gt; 0 && goodsIds.find(gid =&gt; gid === goodsId) && !autoGoodsSet.has(goodsId) && coin &gt;= price |
| 回调 #0 @ 56190 | `花费${price}购买${name}` | {!nc}exchange | { act: 2110012, id, } | — | 1 && goodsIds.length && (!finish && enoughMoney \|\| now &gt;= shopTimestamp) && !(runMode === 1) && i &gt; 0 && goodsIds.find(id =&gt; id === goodsId) && coin &gt;= price |
| 回调 #0 @ 56190 | `使用${itemName}×${data.num}升级${name}!` | {!nc}exchange | data | — | 1 && goodsIds.length && (!finish && enoughMoney \|\| now &gt;= shopTimestamp) && upgradeShipId && upgradeShipId &lt;= submarines.length && !(!/^[0-9]+$/.test(String(depth))) && targetLevel &gt;= 0 && autoUpgrade \|\| shipLevel + targetLevel &lt;= maxLevel && shipLevel &lt;= targetLevel && vt1571 * 10 + vt1572 * 50 + vt1573 * 100 + vt1574 * 500 &gt;= total |
| 回调 #0 @ 56190 | `提升${name}深度到${high + 1}!` | {!nc}exchange | { act: 2110014, index: upgradeShipId, type: 5 } | — | 1 && goodsIds.length && (!finish && enoughMoney \|\| now &gt;= shopTimestamp) && upgradeShipId && upgradeShipId &lt;= submarines.length && !(!/^[0-9]+$/.test(String(depth))) && targetLevel &gt;= 0 && autoUpgrade \|\| shipLevel + targetLevel &lt;= maxLevel && extra && high &lt; targetSelfDepth |
| 回调 #0 @ 56190 | `消耗金币×${unlockCoin}, 解锁潜艇[${name}]!` | {!nc}exchange | { act: 2110002, } | — | 1 && autoUnlockShip && submarines.length &lt; 15 |
| 回调 #0 @ 56190 | `消耗金币×${needCoin}, 解锁${next}号订单!` | {!nc}exchange | { act: 2110008, cmd: 'unlock', } | — | 1 && autoUnlockOrder && orders.length &lt; 8 |
| 回调 #0 @ 56190 | `消耗${fragName}×100, 合成技能[${itemObj[1550 + sid]}]!` | {!nc}exchange | { act: 2110006, cmd: 'compose', id: sid, } | — | 1 && autoSkill && sid &lt;= 5 && !best && (result[vtKey] \|\| 0) &gt;= 100 |
| 回调 #0 @ 56190 | `消耗${fragName}×${need}, 升级技能[${itemObj[1550 + sid]}]到${best.level + 1}级!` | {!nc}exchange | { act: 2110006, cmd: 'levelup', skillindex: best.index, } | — | 1 && autoSkill && sid &lt;= 5 && !(!best) && best.level &lt; 10 && (result[vtKey] \|\| 0) &gt;= need |
| 回调 #0 @ 56190 | `消耗${fragName}×10, 解锁${nextArea}号海域!` | {!nc}exchange | { act: 2110013, } | — | 1 && autoUnlockArea && unlockArea &lt; 10 |
| 回调 #0 @ 56190 | 刷新油桶 | {!nc}exchange | { act: 2110007, cmd: 'ref' } | — | 1 && now &gt;= timestamp && wrench && wrench && drums.some(v =&gt; v) |
| 回调 #0 @ 56190 | `正在打开${startIndex}号油桶` | {!nc}exchange | { act: 2110007, cmd: 'draw', id: startIndex } | — | 1 && now &gt;= timestamp && wrench && wrench |
| 回调 #0 @ 56190 | `${name}正在返航, 五分钟后可领取奖励!` | {!nc}exchange | { act: 2110009, cmd: 'end', index } | — | 1 && activeShipIds.length && i &gt; 0 && stamp &lt;= now && status === 1 |
| 回调 #0 @ 56190 | `${name}探险结束!正在结算!` | {!nc}exchange | { act: 2110009, cmd: 'draw', index } | — | 1 && activeShipIds.length && i &gt; 0 && stamp &lt;= now && !(status === 1) && status === 2 |
| 回调 #0 @ 56190 | `消耗燃油${areaOil}升,派出${name}前往${id}号海域探索!预计可获得: ${itemNames.join(', ')}!` | {!nc}exchange | { act: 2110009, cmd: 'go', index, areaid: id } | — | 1 && activeShipIds.length && submarines.length && unlockAreaIds.length && saveMax + oil &gt;= minOil && offset &lt; areaCount |
| 回调 #0 @ 112794 | 获取深海探险面板信息 | {!nc}query | { act: 2110001, uin: shark.selfUin } | — | — |
| 回调 #0 @ 119228 | `手动升级技能[${name}]到${level + 1}级!` | {!nc}exchange | { act: 2110006, cmd: 'levelup', skillindex, } | — | action === 'levelup' |
| 回调 #0 @ 119228 | `安装[${name}]到${shipIndex}号潜艇[${shipName}]槽${bit}!` | {!nc}exchange | { act: 2110005, cmd: 'up', skillindex, bit, index: shipIndex, } | — | action === 'install' |
| 回调 #0 @ 119228 | `消耗技能碎片×100, 手动合成技能[${name}]!` | {!nc}exchange | { act: 2110006, cmd: 'compose', id: sid, } | — | action === 'compose' |

<a id="plugin-13"></a>

## 13　灵宝自动处理[王叔]@1.6.1

### [adpter.jsc](../_shark/%E7%81%B5%E5%AE%9D%E8%87%AA%E5%8A%A8%E5%A4%84%E7%90%86%5B%E7%8E%8B%E5%8F%94%5D%401.6.1/adpter.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 2268 | — | — | — |
| 回调 #0 @ 2361 | — | — | — |
| 回调 #0 @ 2449 | — | — | — |
| 回调 #0 @ 2545 | — | — | — |
| 回调 #0 @ 2614 | — | — | — |
| 回调 #0 @ 2664 | — | — | — |
| 回调 #0 @ 2828 | — | — | — |
| 回调 #0 @ 3431 | — | — | — |
| 回调 #0 @ 3924 | — | — | — |
| 回调 #0 @ 3998 | — | — | — |
| 回调 #0 @ 4047 | — | — | — |
| 回调 #0 @ 4096 | — | — | — |
| 回调 #0 @ 4145 | — | — | — |
| 回调 #0 @ 4194 | — | — | — |
| 回调 #0 @ 4243 | — | — | — |
| 回调 #0 @ 4292 | — | — | — |
| 回调 #0 @ 4341 | — | — | — |
| 回调 #0 @ 4390 | — | — | — |
| 回调 #0 @ 4439 | — | — | — |
| 回调 #0 @ 4488 | — | — | — |
| 回调 #0 @ 4538 | — | — | — |
| 回调 #0 @ 4588 | — | — | — |
| 回调 #0 @ 4638 | — | — | — |
| 回调 #0 @ 4688 | — | — | — |
| 回调 #0 @ 4738 | — | — | — |
| 回调 #0 @ 4788 | — | — | — |
| 回调 #0 @ 4838 | — | — | — |
| 回调 #0 @ 4888 | — | — | — |
| 回调 #0 @ 4938 | — | — | — |
| 回调 #0 @ 4988 | — | — | — |
| 回调 #0 @ 5038 | — | — | — |
| 回调 #0 @ 5088 | — | — | — |
| 回调 #0 @ 5138 | — | — | — |
| 回调 #0 @ 5188 | — | — | — |
| 回调 #0 @ 5238 | — | — | — |
| 回调 #0 @ 5298 | — | — | — |
| 回调 #0 @ 5480 | — | — | — |
| 回调 #0 @ 5923 | — | — | — |
| 回调 #0 @ 6470 | — | — | — |
| 回调 #0 @ 6761 | — | — | — |
| 回调 #0 @ 6895 | — | — | — |
| 回调 #0 @ 7058 | — | — | — |
| 回调 #0 @ 7174 | — | — | — |
| 回调 #0 @ 7400 | — | — | req.url |
| 回调 #0 @ 7825 | — | — | — |
| 回调 #0 @ 8386 | — | — | — |
| 回调 #0 @ 9387 | — | — | — |
| 回调 #0 @ 9666 | — | — | — |
| 回调 #0 @ 10124 | — | — | — |
| 回调 #0 @ 10347 | — | — | — |
| 回调 #0 @ 12177 | — | — | — |
| 模块入口 @ 12410（字节码） | — | — | — |

从 Shark 宿主导入 handle、logger、request、delay、timestamp、player、utils、time、cache。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| 回调 #0 @ 7400 | req.name | req.url | req.data | query: req.query, retryCount: req.retryCount, retryDelay: req.retryDelay, options: { successEcodes: req.successEcodes, startTime: req.start ? Math.floor(req.start / 1000) : 0, requestCount: req.count, requestInterval: req.interval, } | — |

### [main.jsc](../_shark/%E7%81%B5%E5%AE%9D%E8%87%AA%E5%8A%A8%E5%A4%84%E7%90%86%5B%E7%8E%8B%E5%8F%94%5D%401.6.1/main.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 模块入口 @ 78（字节码） | — | — | — |

### [plugin.jsc](../_shark/%E7%81%B5%E5%AE%9D%E8%87%AA%E5%8A%A8%E5%A4%84%E7%90%86%5B%E7%8E%8B%E5%8F%94%5D%401.6.1/plugin.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| initParams @ 3521 | — | xzlb_cj、txlb_cj、xzlb_lingcui_choice、tx_szlb_pool、setorder、setindex_list、forbid_1star、forbid_1level、forbid_same_quality、forbid_locked、time_interval | — |
| 回调 #0 @ 4453 | — | — | — |
| 回调 #0 @ 4537 | — | — | — |
| 回调 #0 @ 4621 | — | — | — |
| 回调 #0 @ 4751 | — | — | — |
| 回调 #0 @ 5254 | 未穿金色、未穿紫色、未穿蓝色 | — | — |
| 回调 #0 @ 6415 | — | — | — |
| isTxSzlb @ 7198 | — | — | — |
| start1 @ 8990 | — | — | — |
| szlbexc @ 11250 | — | — | — |
| txszlbexc @ 12337 | — | — | — |
| szlbchou @ 13542 | — | — | — |
| txszlbchou @ 14834 | — | — | — |
| getszlb @ 15995 | — | — | — |
| gettxszlb @ 17029 | — | — | — |
| settxszlb @ 17997 | — | — | — |
| start2 @ 18520 | — | — | — |
| 回调 #0 @ 18727 | — | — | — |
| 回调 #0 @ 18801 | — | — | — |
| dayManage @ 19232 | — | — | — |
| handleHeroLingbao @ 20613 | — | — | — |
| 回调 #0 @ 21122 | — | — | — |
| getNewLingbaoForPlace @ 21225 | — | — | — |
| 回调 #0 @ 21611 | — | — | — |
| 回调 #0 @ 21676 | — | — | — |
| 回调 #0 @ 21754 | — | — | — |
| replaceLingbao @ 22067 | — | — | — |
| 回调 #0 @ 23097 | — | — | — |
| uplingbao @ 24155 | — | — | — |
| downlingbao @ 25401 | — | — | — |
| 回调 #0 @ 26319 | — | — | — |
| getmanaPool @ 27301 | — | — | — |
| compareLingbaos @ 29878 | — | — | — |
| actpost @ 30915 | — | — | posturl |
| 回调 #0 @ 31661 | — | — | — |
| 模块入口 @ 31703（字节码） | — | — | — |

从 Shark 宿主导入 cache、utils、logger、player、delay、time、request、handle。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| actpost @ 30915 | action + tip | posturl | postdata | retries: retries, retry_delay: 2 | — |

<a id="plugin-14"></a>

## 14　牧•功能[番茄]@0.0.1

### [main.jsc](../_shark/%E7%89%A7%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/main.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 872 | — | — | — |
| 回调 #0 @ 1014 | — | — | — |
| 回调 #0 @ 1162 | — | — | — |
| 回调 #0 @ 1310 | — | — | — |
| 回调 #0 @ 1455 | — | — | — |
| 回调 #0 @ 1554 | — | — | — |
| 回调 #0 @ 1592 | — | — | — |
| pluginMain @ 1919 | — | — | — |
| 模块入口 @ 3267（字节码） | — | — | — |

从 Shark 宿主导入 delay、logger。

### [src/handle.jsc](../_shark/%E7%89%A7%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/handle.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 1966 | — | — | — |
| 回调 #0 @ 2166 | — | — | — |
| 回调 #0 @ 2474 | — | — | — |
| 回调 #0 @ 3068 | — | — | — |
| 回调 #0 @ 3132 | — | — | — |
| 回调 #0 @ 3192 | — | — | — |
| 回调 #0 @ 3654 | — | — | — |
| 回调 #0 @ 5197 | 养殖-图鉴牧场信息 | — | {!mc}cgi_enter |
| 回调 #0 @ 6652 | — | — | — |
| 回调 #0 @ 7052 | — | — | — |
| 回调 #0 @ 7386 | — | — | — |
| 回调 #0 @ 8379 | — | — | — |
| 回调 #0 @ 8615 | — | — | — |
| 回调 #0 @ 8764 | — | — | — |
| 回调 #0 @ 9147 | — | — | — |
| 回调 #0 @ 9181 | — | — | — |
| 回调 #0 @ 9265 | — | — | — |
| 回调 #0 @ 9299 | — | — | — |
| 回调 #0 @ 9382 | — | — | — |
| hallOverview @ 9834 | 饲养大厅-概览、`动物${slot.aid}` | — | {!mc}cgi_pasture_high_animal_index |
| 模块入口 @ 10577（字节码） | — | — | — |

从 Shark 宿主导入 handle、logger、player、timestamp。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| 回调 #0 @ 5197 | 养殖-图鉴牧场信息 | {!mc}cgi_enter | {} | — | — |
| hallOverview @ 9834 | 饲养大厅-概览 | {!mc}cgi_pasture_high_animal_index | { regist: 1, uin: player.uin, uId: player.uid } | — | — |

### [src/model.jsc](../_shark/%E7%89%A7%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/model.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 模块入口 @ 214（字节码） | — | — | — |

### [src/pasture/aquaculture.jsc](../_shark/%E7%89%A7%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/pasture/aquaculture.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| st @ 6623 | — | — | — |
| runAquacultureAuto @ 7007 | — | — | — |
| 回调 #0 @ 8059 | — | — | — |
| 回调 #0 @ 8187 | — | — | — |
| 回调 #0 @ 8319 | — | — | — |
| 回调 #0 @ 8416 | — | — | — |
| 回调 #0 @ 8467 | — | — | — |
| passAqua @ 13488 | — | — | — |
| 回调 #0 @ 24473 | — | — | — |
| 回调 #0 @ 24927 | — | — | — |
| upgradeBuildings @ 25961 | — | — | — |
| 回调 #0 @ 27324 | — | — | — |
| feedFood @ 27989 | — | — | — |
| 回调 #0 @ 29345 | — | — | — |
| 回调 #0 @ 29437 | — | — | — |
| 回调 #0 @ 29618 | — | — | — |
| 回调 #0 @ 29677 | — | — | — |
| 回调 #0 @ 29741 | — | — | — |
| 回调 #0 @ 29806 | — | — | — |
| 回调 #0 @ 29875 | — | — | — |
| 回调 #0 @ 29953 | — | — | — |
| feedCannedOnce @ 30713 | — | — | — |
| 回调 #0 @ 33028 | — | — | — |
| passResearch @ 34064 | — | — | — |
| harvestResearch @ 35782 | — | — | — |
| startResearch @ 36645 | — | — | — |
| 回调 #0 @ 37274 | — | — | — |
| releasePenguin @ 37534 | — | — | — |
| 回调 #0 @ 38253 | — | — | — |
| 回调 #0 @ 38362 | — | — | — |
| 回调 #0 @ 38466 | — | — | — |
| 回调 #0 @ 38569 | — | — | — |
| 回调 #0 @ 38674 | — | — | — |
| 回调 #0 @ 38789 | — | — | — |
| 回调 #0 @ 38906 | — | — | — |
| 回调 #0 @ 39092 | — | — | — |
| releaseNormal @ 40445 | — | — | — |
| releaseBookAnimals @ 43656 | — | — | — |
| 回调 #0 @ 44651 | — | — | — |
| 回调 #0 @ 44885 | — | — | — |
| 回调 #0 @ 45101 | — | — | — |
| 回调 #0 @ 45286 | — | — | — |
| 回调 #0 @ 45428 | — | — | — |
| 回调 #0 @ 45558 | — | — | — |
| 回调 #0 @ 45685 | — | — | — |
| 回调 #0 @ 45794 | — | — | — |
| autoExchangeBook @ 48755 | — | — | — |
| 回调 #0 @ 55961 | — | — | — |
| 回调 #0 @ 56016 | — | — | — |
| 回调 #0 @ 56141 | — | — | — |
| 回调 #0 @ 56356 | — | — | — |
| 回调 #0 @ 56425 | — | — | — |
| 回调 #0 @ 56480 | — | — | — |
| buildIllustratedBook @ 57638 | — | — | — |
| getHandbook @ 60216 | — | — | — |
| exchangeBookAnimal @ 61206 | — | — | `${MC}cgi_new_handbox` |
| 回调 #0 @ 62642 | — | — | — |
| claimBookRewards @ 63447 | — | — | — |
| 回调 #0 @ 65016 | — | — | — |
| notClaimedYet @ 65188 | — | — | — |
| claimReward @ 65908 | — | — | — |
| passPropsAndGoldenCard @ 67763 | — | — | — |
| 回调 #0 @ 70444 | — | — | — |
| 回调 #0 @ 70584 | — | — | — |
| 回调 #0 @ 70688 | — | — | — |
| instantMatureRun @ 71179 | — | — | — |
| 回调 #0 @ 72615 | — | — | — |
| 回调 #0 @ 72721 | — | — | — |
| 回调 #0 @ 72815 | — | — | — |
| 回调 #0 @ 73002 | — | — | — |
| 回调 #0 @ 73074 | — | — | — |
| instantMatureSingle @ 74237 | — | — | — |
| releaseOneKind @ 77294 | — | — | — |
| 回调 #0 @ 77945 | — | — | — |
| buyAnimal @ 78393 | — | — | — |
| 回调 #0 @ 79219 | — | — | — |
| buyAndRelease @ 79353 | — | — | — |
| getBackpack @ 79767 | — | — | — |
| getScientificAnimals @ 80037 | — | — | — |
| actpost @ 80271 | action | — | posturl |
| request @ 80426 | — | — | — |
| expiredAfter @ 80535 | — | — | — |
| 回调 #0 @ 80763 | — | — | — |
| aquaOverview @ 82042 | 空位、attrs.name \|\| `动物(${item.cId})` | — | — |
| 模块入口 @ 84242（字节码） | — | — | — |

从 Shark 宿主导入 player、timestamp、delay、cache。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| exchangeBookAnimal @ 61206 | — | `${MC}cgi_new_handbox` | { act: 'dian', zj_index: zjIndex, tj_index: tjIndex, type, uIdx: player.uid, version: player.version, appid: 358 } | — | — |
| actpost @ 80271 | action | posturl | postdata | — | — |

### [src/pasture/common.jsc](../_shark/%E7%89%A7%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/pasture/common.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| newModuleState @ 1961 | — | — | — |
| 回调 #0 @ 2642 | — | — | — |
| slog @ 2916 | — | — | — |
| 回调 #0 @ 3363 | — | — | — |
| idList @ 3440 | — | — | — |
| getAnimalAttr @ 3725 | — | — | — |
| getAnimalName @ 4125 | — | — | — |
| getJsonCfg @ 4492 | — | — | — |
| gateWait @ 4866 | — | — | — |
| 模块入口 @ 5166（字节码） | — | — | — |

从 Shark 宿主导入 utils、logger、timestamp。

### [src/pasture/elfShow.jsc](../_shark/%E7%89%A7%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/pasture/elfShow.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| st @ 3101 | — | — | — |
| runElfShowAuto @ 3502 | — | — | — |
| stageIdle @ 4117 | — | — | — |
| 回调 #0 @ 4639 | — | — | — |
| 回调 #0 @ 4840 | — | — | — |
| 回调 #0 @ 4941 | — | — | — |
| 回调 #0 @ 5037 | — | — | — |
| 回调 #0 @ 5095 | — | — | — |
| passShow @ 8782 | — | — | — |
| 回调 #0 @ 16838 | — | — | — |
| 回调 #0 @ 16946 | — | — | — |
| upgradeWarehouse @ 17846 | — | — | — |
| 回调 #0 @ 19624 | — | — | — |
| 回调 #0 @ 19783 | — | — | — |
| deployFromLists @ 20389 | — | — | — |
| 回调 #0 @ 21714 | — | — | — |
| deployAway @ 22531 | — | — | — |
| stageUpAndPerform @ 24522 | — | — | — |
| 回调 #0 @ 25647 | — | — | — |
| 回调 #0 @ 25747 | — | — | — |
| 回调 #0 @ 25807 | — | — | — |
| 回调 #0 @ 25926 | — | — | — |
| doPk @ 26943 | — | — | — |
| actpost @ 28916 | action | — | posturl |
| 回调 #0 @ 29264 | — | — | — |
| showOverview @ 29976 | — | — | — |
| 模块入口 @ 31093（字节码） | — | — | — |

从 Shark 宿主导入 player、cache、timestamp、delay、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| actpost @ 28916 | action | posturl | postdata | — | — |

### [src/pasture/hallFeeding.jsc](../_shark/%E7%89%A7%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/pasture/hallFeeding.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| st @ 2019 | — | — | — |
| runHallFeedingAuto @ 2420 | — | — | — |
| 回调 #0 @ 3293 | `动物${aid}` | — | — |
| passHall @ 6017 | `动物${aid}` | — | — |
| getHelpLimit @ 11746 | — | — | — |
| 回调 #0 @ 12540 | — | — | — |
| 回调 #0 @ 12594 | — | — | — |
| 回调 #0 @ 12678 | — | — | — |
| 回调 #0 @ 12759 | — | — | — |
| helpFriends @ 13677 | — | — | — |
| actpost @ 15493 | action | — | posturl |
| 模块入口 @ 15604（字节码） | — | — | — |

从 Shark 宿主导入 player、timestamp、delay、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| actpost @ 15493 | action | posturl | postdata | — | — |

### [src/pasture/perchingTree.jsc](../_shark/%E7%89%A7%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/pasture/perchingTree.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| ensureConfigs @ 2947 | — | — | — |
| vipData @ 3692 | — | — | — |
| getBirdStatus @ 4074 | — | — | — |
| st @ 4683 | — | — | — |
| runPerchingTreeAuto @ 5084 | — | — | — |
| 回调 #0 @ 6191 | — | — | — |
| 回调 #0 @ 6466 | — | — | — |
| 回调 #0 @ 6510 | — | — | — |
| 回调 #0 @ 6574 | — | — | — |
| 回调 #0 @ 6714 | — | — | — |
| 回调 #0 @ 6937 | — | — | — |
| passBird @ 12807 | — | — | — |
| actpost @ 24097 | action | — | posturl |
| 回调 #0 @ 24462 | — | — | — |
| getOwnedBirds @ 24959 | — | — | — |
| 回调 #0 @ 26074 | — | — | — |
| birdOverview @ 27217 | — | bd_work_time | — |
| 模块入口 @ 28761（字节码） | — | — | — |

从 Shark 宿主导入 player、timestamp、delay。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| actpost @ 24097 | action | posturl | postdata | — | — |

### [src/pasture/stealAnimal.jsc](../_shark/%E7%89%A7%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/pasture/stealAnimal.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| st @ 2105 | — | — | — |
| runStealAnimalAuto @ 2617 | — | — | — |
| 回调 #0 @ 3562 | — | — | — |
| runOneRound @ 3954 | — | — | — |
| processPending @ 5562 | — | — | — |
| 回调 #0 @ 6303 | — | — | — |
| 回调 #0 @ 6492 | — | — | — |
| 回调 #0 @ 6821 | — | — | — |
| stealReadyFriends @ 7260 | — | — | — |
| 回调 #0 @ 8626 | — | — | — |
| 回调 #0 @ 8697 | — | — | — |
| observeFriends @ 9456 | — | — | — |
| stealFromFriend @ 12608 | — | — | — |
| applyCooldown @ 14190 | — | — | — |
| enterFriendFarm @ 14794 | — | — | — |
| helpPostProduct @ 15381 | — | — | — |
| getFriendList @ 15904 | — | — | — |
| getSelfNick @ 16452 | — | — | — |
| actpost @ 17003 | action | — | posturl |
| 模块入口 @ 17114（字节码） | — | — | — |

从 Shark 宿主导入 player、cache、timestamp、delay。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| actpost @ 17003 | action | posturl | postdata | — | — |

### [src/utils.jsc](../_shark/%E7%89%A7%E2%80%A2%E5%8A%9F%E8%83%BD%5B%E7%95%AA%E8%8C%84%5D%400.0.1/src/utils.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| 回调 #0 @ 770 | — | — | posturl |
| 回调 #0 @ 1502 | — | — | — |
| 模块入口 @ 1564（字节码） | — | — | — |

从 Shark 宿主导入 request、delay。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| 回调 #0 @ 770 | tip | posturl | postdata | logEcodeError: false | — |

<a id="plugin-15"></a>

## 15　牧场家族任务与商店[朝暮夕阳]@6.5

### [config_mc_ini_info.jsc](../_shark/%E7%89%A7%E5%9C%BA%E5%AE%B6%E6%97%8F%E4%BB%BB%E5%8A%A1%E4%B8%8E%E5%95%86%E5%BA%97%5B%E6%9C%9D%E6%9A%AE%E5%A4%95%E9%98%B3%5D%406.5/config_mc_ini_info.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| jinglingshopJSON @ 223841 | — | — | — |
| duikangshopJSON @ 231823 | — | — | — |
| dayConfrontJSON @ 233925 | — | — | — |
| duanConfrontJSON @ 234883 | — | — | — |
| newConfrontRankJSON @ 238703 | — | — | — |
| eachspriteConfig @ 248718 | — | — | — |
| spriteConflist @ 323723 | — | — | — |
| goldtreeJSON @ 339357 | — | — | — |
| KingDomItemJSON @ 341829 | — | — | — |
| 模块入口 @ 344607（字节码） | — | — | — |

### [main.jsc](../_shark/%E7%89%A7%E5%9C%BA%E5%AE%B6%E6%97%8F%E4%BB%BB%E5%8A%A1%E4%B8%8E%E5%95%86%E5%BA%97%5B%E6%9C%9D%E6%9A%AE%E5%A4%95%E9%98%B3%5D%406.5/main.jsc)

| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |
|---|---|---|---|
| mainLoop @ 14240 | — | — | — |
| 回调 #0 @ 21266 | — | — | — |
| 回调 #0 @ 21346 | — | — | — |
| 回调 #0 @ 21609 | — | — | — |
| 回调 #0 @ 21728 | — | — | — |
| 回调 #0 @ 21802 | — | — | — |
| 回调 #0 @ 21899 | — | — | — |
| 回调 #0 @ 22387 | — | — | — |
| 回调 #0 @ 22452 | — | — | — |
| 回调 #0 @ 22659 | — | — | — |
| 回调 #0 @ 22879 | — | — | — |
| 回调 #0 @ 23089 | — | — | — |
| 回调 #0 @ 23190 | — | — | — |
| 回调 #0 @ 23701 | — | — | — |
| 回调 #0 @ 24170 | — | — | — |
| 回调 #0 @ 24237 | — | — | — |
| 回调 #0 @ 24542 | — | — | — |
| 回调 #0 @ 24625 | — | — | — |
| 回调 #0 @ 24712 | — | — | — |
| 回调 #0 @ 25047 | — | — | — |
| 回调 #0 @ 25335 | — | — | — |
| 回调 #0 @ 25414 | — | — | — |
| 回调 #0 @ 25512 | — | — | — |
| 回调 #0 @ 25600 | — | — | — |
| 回调 #0 @ 25722 | — | — | — |
| 回调 #0 @ 25810 | — | — | — |
| 回调 #0 @ 25955 | — | — | — |
| familyMissionAndStore @ 61457 | 精灵升级药水(小)、精灵升级药水(中)、精灵升级药水(大)、普通训练糖果、高级训练糖果、普通精灵玩具、中级精灵玩具、精致精灵玩具、精灵升级药水(小)x10、精灵升级药水(中)x10、精灵升级药水(大)x10、花园雨露(小)、花园雨露(中)、花园雨露(大)、精灵初级技能书、精灵中级技能书、精灵高级技能书、精灵超级技能书、精灵技能遗忘书、初级进修辅导书、高级进修辅导书、普通能力药水、高级能力药水、应援棒、灯牌、幸运礼券、普通天赋书、高级天赋书、免费对抗次数、对战次数、阵法刷新卡、对抗令牌(小)、对抗令牌(大)、鼓舞药水(小)、鼓舞药水(大)、持久药水(小)、持久药水(大)、积分保护药剂(小)、积分保护药剂(大)、火阵、冰阵、风阵、雷阵、花园精华、小鱼苗、宠物时代、星辉硬币、命运硬币、竞技币、万能币 | work_hour、jingling_shop、hysprite_list、bycsprite_list、shop_exc、shiguang_exc、pk_jl1、pk_jl2、pk_jl3、bt_jl1、bt_jl2、bt_jl3、linshi、openfudai、family_sign、sponsorbox_get、dailygift_get、jingling_release、lingzhugift_get、goldtree、uplv_do、train_do、play_do、feed_do、task_get、shiguang_do、upbility_do、lianhuan_do、jlqy_do、jlqy_chou、qytask_do、jlqy_gift、jlqy_qyexc、jlqy_hyexc、month_taskdraw、month_taskexc、culture_do、baokuchou、qihuanchou、all_play_do、battle_do、battle_reward、battle_like、pk_do | — |
| jlqyexc @ 176869 | — | — | — |
| jlqycalc @ 178133 | — | — | — |
| jlqychou @ 179355 | — | — | — |
| jlqylibao @ 180529 | — | — | — |
| jlqysign @ 181688 | — | — | — |
| getjlqy @ 182842 | — | — | — |
| getseasonreward @ 183880 | — | — | — |
| getseasonrecord @ 184816 | — | — | — |
| ydflrwdraw @ 185747 | — | — | — |
| ydflrwexchange @ 186649 | — | — | — |
| tolike @ 187540 | — | — | — |
| torefbattle @ 188393 | — | — | — |
| tobattle @ 189272 | — | — | — |
| 回调 #0 @ 190099 | — | — | — |
| setbattleteam @ 190578 | — | — | — |
| getbtindex @ 192424 | — | — | — |
| getbattlesprite @ 194544 | — | — | — |
| getbtreward @ 195423 | — | — | — |
| tobtreward @ 196425 | — | — | — |
| 回调 #0 @ 197252 | — | — | — |
| upgoldtree @ 197626 | — | — | — |
| collectgoldtree @ 198711 | — | — | — |
| toopenfd @ 199794 | — | — | — |
| bkchou @ 201268 | — | — | — |
| qhchou @ 202385 | — | — | — |
| getrankgift @ 203582 | — | — | — |
| getscoregift @ 204905 | — | — | — |
| getlhtask @ 205993 | — | — | — |
| getnick @ 206925 | — | — | — |
| getdailytask @ 208789 | — | — | — |
| getsponsorbox @ 213312 | — | — | — |
| sellsponsorbox @ 215966 | — | — | — |
| getsgsign @ 216968 | — | — | — |
| getsgtask @ 217954 | — | — | — |
| getjztask @ 218800 | — | — | — |
| getvtool @ 219624 | — | — | — |
| actpost @ 220674 | — | — | posturl |
| getBattleDuanDesc @ 221750 | — | — | — |
| getBattleNextScore @ 222514 | — | — | — |
| getbattleresult @ 223087 | — | — | — |
| getMaxElfinLv @ 223363 | — | — | — |
| getNameByMood @ 223748 | — | — | — |
| SpriteBility @ 224296 | — | — | — |
| SpriteBysj @ 224628 | — | — | — |
| SpriteShxl @ 224897 | — | — | — |
| SpriteXysj @ 225199 | — | — | — |
| SpriteBilityMax @ 225408 | — | — | — |
| SpriteBysjMax @ 225485 | — | — | — |
| SpriteShxlMax @ 225561 | — | — | — |
| SpriteXysjMax @ 225631 | — | — | — |
| SpriteCultivate @ 226089 | — | — | — |
| getElfinMaxExp @ 227102 | — | — | — |
| bigNum @ 227688 | — | — | — |
| showreward @ 228477 | — | — | — |
| getendtime @ 229081 | — | — | — |
| fmtsec @ 229428 | — | — | — |
| fmtdt @ 229959 | — | — | — |
| addzero @ 230502 | — | — | — |
| 模块入口 @ 230587（字节码） | — | — | — |

从 Shark 宿主导入 cache、delay、logger、player、request、time、utils。

| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |
|---|---|---|---|---|---|
| actpost @ 220674 | action + tip | posturl | postdata | — | — |
