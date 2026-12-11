/**
 * 25 个鲨鱼助手插件完整目录（由 REA 解码 shark-plugins/*.spz + shark.json5 + rule.vue + QuickJS^0x7B 自动生成）
 * 已安全剥离全部非官方第三方域名（如 yp86wz14487.vicp.fun / shark5.cn），仅保留纯本地逻辑与 *.qq.com 接口。
 */
export const SHARK_DOMAINS = [
    { id: 'farm', label: '农场' },
    { id: 'ranch', label: '牧场' },
];
export const SHARK_PLUGINS = [
    {
        "id": "农_功能_番茄_0_0_1",
        "plugin": "农•功能",
        "dir": "农•功能[番茄]@0.0.1",
        "author": "番茄",
        "version": "0.0.1",
        "domain": "farm",
        "description": "农•功能（单版块插件）：其它功能模块——运输机/种子精华/蜂巢/路边小摊/加工坊/许愿树/订单小屋/兑换/鱼塘/小仙/潜艇/包裹管理/商店统计，各模块独立开关",
        "restart": "newday",
        "order": 60,
        "spz": "农•功能[番茄]@0.0.1.spz",
        "sha256": "d63e4a25e389091791341ffec494a3b40f0f47c5bc0771ad70b24afde2319855",
        "cgiEndpoints": [
            "cgi_farm_work_freecd",
            "cgi_fish_plant",
            "{!mc}cgi_pasture_family",
            "{!mc}cgi_pasture_login_click",
            "{!ncf}cgi_farm_buy_tools",
            "{!ncf}cgi_farm_getallinfo",
            "{!ncf}cgi_farm_getuserseed",
            "{!ncf}cgi_farm_seed_list",
            "{!ncf}cgi_farm_tool_vip",
            "{!ncf}cgi_fish_buy",
            "{!ncf}cgi_fish_sale",
            "{!ncf}cgi_fish_user_rep",
            "{!nc}act_ios_dingdan",
            "{!nc}cgi_farm_buling?act=shopEx",
            "{!nc}cgi_farm_buling?act=shopIndex",
            "{!nc}cgi_farm_essence",
            "{!nc}cgi_farm_family?act=shop&shop_type=query",
            "{!nc}cgi_farm_friend",
            "{!nc}cgi_farm_getFriendList",
            "{!nc}cgi_farm_get_virtualtools",
            "{!nc}cgi_farm_getstatus_filter",
            "{!nc}cgi_farm_getusercrop",
            "{!nc}cgi_farm_hive_harvest",
            "{!nc}cgi_farm_hive_index",
            "{!nc}cgi_farm_hive_restend",
            "{!nc}cgi_farm_hive_sale",
            "{!nc}cgi_farm_hive_upgrade",
            "{!nc}cgi_farm_hive_work",
            "{!nc}cgi_farm_index",
            "{!nc}cgi_farm_judge_score_draw",
            "{!nc}cgi_farm_judge_score_index",
            "{!nc}cgi_farm_money_coupon_change",
            "{!nc}cgi_farm_order_commit",
            "{!nc}cgi_farm_order_freecd",
            "{!nc}cgi_farm_order_index",
            "{!nc}cgi_farm_order_refresh",
            "{!nc}cgi_farm_seedhb",
            "{!nc}cgi_farm_sx_dedicate",
            "{!nc}cgi_farm_sx_dedicate_list",
            "{!nc}cgi_farm_sx_get_money",
            "{!nc}cgi_farm_virtualtool_usage",
            "{!nc}cgi_farm_wish_harvest",
            "{!nc}cgi_farm_wish_help",
            "{!nc}cgi_farm_wish_index",
            "{!nc}cgi_farm_wish_plant",
            "{!nc}cgi_farm_wish_star",
            "{!nc}cgi_farm_work_buy",
            "{!nc}cgi_farm_work_do",
            "{!nc}cgi_farm_work_freecd",
            "{!nc}cgi_farm_work_harvest",
            "{!nc}cgi_farm_work_index",
            "{!nc}cgi_farm_work_present",
            "{!nc}cgi_farm_work_productList",
            "{!nc}cgi_farm_work_recieve",
            "{!nc}cgi_farm_work_sale",
            "{!nc}cgi_farm_work_upgrade",
            "{!nc}cgi_farm_xiaotan_buygoods",
            "{!nc}cgi_farm_xiaotan_draw",
            "{!nc}cgi_farm_xiaotan_find",
            "{!nc}cgi_farm_xiaotan_getadvs",
            "{!nc}cgi_farm_xiaotan_harvest",
            "{!nc}cgi_farm_xiaotan_index",
            "{!nc}cgi_farm_xiaotan_onadvs",
            "{!nc}cgi_farm_xiaotan_openshelf",
            "{!nc}cgi_farm_xiaotan_salenpc",
            "{!nc}cgi_farm_xiaotan_showgoods",
            "{!nc}cgi_farm_xiaotan_upgrade",
            "{!nc}cgi_farm_xiaotan_upshelf",
            "{!nc}cgi_fish_fertilize",
            "{!nc}cgi_fish_harvest",
            "{!nc}cgi_fish_index",
            "{!nc}cgi_fish_pair",
            "{!nc}cgi_fish_pearl_gift",
            "{!nc}cgi_fish_piece",
            "{!nc}cgi_fish_plant",
            "{!nc}cgi_multipkg",
            "{!nc}cgi_pearl_mussles",
            "{!nc}exchange",
            "{!nc}query",
            "{!nc}query?act=2192001"
        ],
        "defaultRule": {
            "enable": false,
            "enable_stat": false,
            "stat_error_alert": false,
            "stat_charm": false,
            "stat_charm_hour": 1,
            "stat_surprise": false,
            "stat_surprise_hour": 2,
            "stat_family": false,
            "stat_family_hour_1": 3,
            "stat_family_hour_2": 13,
            "stat_fish": false,
            "stat_fish_hour": 4,
            "stat_mbfamily": false,
            "stat_mbfamily_hour": 5,
            "stat_seed": false,
            "stat_seed_hour": 6,
            "stat_pasture": false,
            "stat_pasture_hour": 7,
            "stat_pfamtask": false,
            "stat_pfamtask_hour": 8,
            "stat_wishstar": false,
            "stat_wishstar_hour": 9,
            "pkg_auto_open": false,
            "pkg_interval_hour": 24,
            "pkg_ids": [
                171,
                31,
                105
            ],
            "enable_transport": false,
            "om_interval": 10,
            "om_type": [
                -1
            ],
            "om_currency": [
                -1
            ],
            "om_fixedlimit": false,
            "om_refresh_enough": false,
            "om_refresh_material": false,
            "om_freecd": false,
            "om_freecd_last": true,
            "enable_sfm": false,
            "sfm_interval": 30,
            "sfm_essence_sale": 1000000,
            "sfm_seed_exceeded": 10,
            "sfm_seed_select": "",
            "enable_bee": false,
            "hive_interval": 10,
            "hive_auto": true,
            "hive_pollen_use": false,
            "hive_money_use": false,
            "hive_honey_sell": 0,
            "hive_upgrade": 0,
            "enable_xiaotan": false,
            "tsm_interval": 10,
            "tsm_upgrade": true,
            "tsm_shelf_unlock": true,
            "tsm_shelf_level": true,
            "tsm_shelf_stage": true,
            "tsm_advertise": true,
            "tsm_up_crop": [],
            "tsm_up_price": 2,
            "tsm_up_type": 2,
            "tsm_npc": 2,
            "tsm_npc_way": 0,
            "tsm_buy": [],
            "tsm_buy_friend": "",
            "tsm_buy_crop": [],
            "tsm_buy_num": 60,
            "tsm_buy_type": [],
            "enable_sm": false,
            "sm_interval": 10,
            "sm_upgrade": true,
            "sm_unlock": true,
            "sm_present": false,
            "sm_friend": "",
            "sm_sale": -1,
            "sm_formula": [],
            "sm_formula_quantity": 0,
            "sm_freecd": false,
            "enable_wish": false,
            "wish_interval": 30,
            "wish_helpfriend": false,
            "wish_list": [],
            "wish_magicwand": false,
            "wish_vstar": 0,
            "enable_xiaowu": false,
            "xiaowu_interval": 30,
            "xiaowu_orders": [],
            "xiaowu_refresh": false,
            "enable_exchange": false,
            "exchange_interval": 60,
            "exchangeCoupon": 0,
            "exchangeFertilizer": false,
            "coupon_exchange_fertilizer_20": false,
            "coupon_exchange_yushi_20": false,
            "copperLuckyBags": false,
            "silverLuckyBag": false,
            "goldenLuckyBag": false,
            "landRating": false,
            "buyu_buy": [],
            "enable_fish": false,
            "fish_interval": 60,
            "fish_feed": 0,
            "bagfish_first": [],
            "fishFood": 0,
            "xyfish_pair": [],
            "fish_sell": false,
            "mussel_hungry": [],
            "shop_exchange": [],
            "piece_compose": false,
            "enable_xiaoxian": false,
            "xiaoxian_interval": 30,
            "getMoney": false,
            "gongFdelect": [],
            "xiaoxian_addfris": [],
            "enable_qt": false,
            "qt_interval": 30,
            "freeWrench": true,
            "wrench": false,
            "wrenchLimit": 9999,
            "orderEnable": false,
            "orderMoneyLimit": 0,
            "orderExpLimit": 0,
            "orderItemLimit": 0,
            "orderOreTopN": 0,
            "sendEnable": false,
            "submarines": [
                {
                    "index": 0,
                    "areaid": 0
                }
            ],
            "upgradeEnable": false,
            "upgradeSubmarine": {
                "index": 0,
                "targetLevel": 0,
                "type": 0
            },
            "shopEnable": false,
            "shopItemIds": []
        },
        "modules": [
            {
                "id": "mod_1",
                "name": "核心功能",
                "features": [
                    {
                        "id": "feat_1",
                        "name": "核心功能",
                        "desc": "农•功能（单版块插件）：其它功能模块——运输机/种子精华/蜂巢/路边小摊/加工坊/许愿树/订单小屋/兑换/鱼塘/小仙/潜艇/包裹管理/商店统计，各模块独立开关 · 涉及 80 个官方 CGI 接口",
                        "canonical": true,
                        "merged": [
                            "农场助手[毛巴马]@0.7.5",
                            "农场土地种植[戒]@1.6.3"
                        ],
                        "keys": [
                            {
                                "key": "enable",
                                "def": false,
                                "desc": "插件总开关，关闭则主循环退出"
                            },
                            {
                                "key": "enable_stat",
                                "def": false,
                                "desc": "商店统计子项总开关（其它版块下，与插件总开关同时打开才工作）"
                            },
                            {
                                "key": "stat_error_alert",
                                "def": false,
                                "desc": "执行错误爆红预警: true=logger.error爆红 false=只warn安静记录"
                            },
                            {
                                "key": "stat_charm",
                                "def": false,
                                "desc": "魅力之星: 开关 + 时间点(0~23点)"
                            },
                            {
                                "key": "stat_charm_hour",
                                "def": 1,
                                "desc": "stat_charm_hour"
                            },
                            {
                                "key": "stat_surprise",
                                "def": false,
                                "desc": "惊喜商城: 开关 + 时间点"
                            },
                            {
                                "key": "stat_surprise_hour",
                                "def": 2,
                                "desc": "stat_surprise_hour"
                            },
                            {
                                "key": "stat_family",
                                "def": false,
                                "desc": "家族贡献: 开关 + 两个时间点(免费刷新前后都有价值)"
                            },
                            {
                                "key": "stat_family_hour_1",
                                "def": 3,
                                "desc": "stat_family_hour_1"
                            },
                            {
                                "key": "stat_family_hour_2",
                                "def": 13,
                                "desc": "stat_family_hour_2"
                            },
                            {
                                "key": "stat_fish",
                                "def": false,
                                "desc": "捕鱼补偿: 开关 + 时间点"
                            },
                            {
                                "key": "stat_fish_hour",
                                "def": 4,
                                "desc": "stat_fish_hour"
                            },
                            {
                                "key": "stat_mbfamily",
                                "def": false,
                                "desc": "手农家族: 开关 + 时间点(货架与电脑端独立)"
                            },
                            {
                                "key": "stat_mbfamily_hour",
                                "def": 5,
                                "desc": "stat_mbfamily_hour"
                            },
                            {
                                "key": "stat_seed",
                                "def": false,
                                "desc": "种子精华: 开关 + 时间点"
                            },
                            {
                                "key": "stat_seed_hour",
                                "def": 6,
                                "desc": "stat_seed_hour"
                            },
                            {
                                "key": "stat_pasture",
                                "def": false,
                                "desc": "牧场九宫格: 开关 + 时间点(只查询不签到翻格)"
                            },
                            {
                                "key": "stat_pasture_hour",
                                "def": 7,
                                "desc": "stat_pasture_hour"
                            },
                            {
                                "key": "stat_pfamtask",
                                "def": false,
                                "desc": "牧场家族任务: 开关 + 时间点(只查询任务进度, 不领取奖励)"
                            },
                            {
                                "key": "stat_pfamtask_hour",
                                "def": 8,
                                "desc": "stat_pfamtask_hour"
                            },
                            {
                                "key": "stat_wishstar",
                                "def": false,
                                "desc": "许愿星: 开关 + 时间点(只查询礼物池, 不许愿/不摘星)"
                            },
                            {
                                "key": "stat_wishstar_hour",
                                "def": 9,
                                "desc": "========== 其它 - 包裹管理 =========="
                            },
                            {
                                "key": "pkg_auto_open",
                                "def": false,
                                "desc": "自动开启勾选包裹（按间隔查询，数量>0全部打开）"
                            },
                            {
                                "key": "pkg_interval_hour",
                                "def": 24,
                                "desc": "自动开启间隔（小时，默认24小时；旧字段pkg_interval分钟自动换算）"
                            },
                            {
                                "key": "pkg_ids",
                                "def": [
                                    171,
                                    31,
                                    105
                                ],
                                "desc": "pkg_ids"
                            },
                            {
                                "key": "enable_transport",
                                "def": false,
                                "desc": "运输机子项总开关"
                            },
                            {
                                "key": "om_interval",
                                "def": 10,
                                "desc": "扫描间隔（分钟）"
                            },
                            {
                                "key": "om_type",
                                "def": [
                                    -1
                                ],
                                "desc": "提交订单级别（-1全部 102固定-栗子 104固定-金桔 1村级..7世界级）"
                            },
                            {
                                "key": "om_currency",
                                "def": [
                                    -1
                                ],
                                "desc": "提交订单奖励类型（-1全部 30经验 6金币 39点券）"
                            },
                            {
                                "key": "om_fixedlimit",
                                "def": false,
                                "desc": "固定订单每日仅提交一次"
                            },
                            {
                                "key": "om_refresh_enough",
                                "def": false,
                                "desc": "不满足提交条件时免费刷新订单"
                            },
                            {
                                "key": "om_refresh_material",
                                "def": false,
                                "desc": "材料不足时也免费刷新订单"
                            },
                            {
                                "key": "om_freecd",
                                "def": false,
                                "desc": "使用免费刷新卡（抵扣订单等待时间）"
                            },
                            {
                                "key": "om_freecd_last",
                                "def": true,
                                "desc": "免费刷新卡仅对最后一个订单使用"
                            },
                            {
                                "key": "enable_sfm",
                                "def": false,
                                "desc": "种子精华子项总开关"
                            },
                            {
                                "key": "sfm_interval",
                                "def": 30,
                                "desc": "扫描间隔（分钟）"
                            },
                            {
                                "key": "sfm_essence_sale",
                                "def": 1000000,
                                "desc": "保留多少精华，其余自动售出"
                            },
                            {
                                "key": "sfm_seed_exceeded",
                                "def": 10,
                                "desc": "未指定种子时：只提取数量超过该值的种子"
                            },
                            {
                                "key": "sfm_seed_select",
                                "def": "",
                                "desc": "指定要提取的种子（名称或ID，任意符号分隔）"
                            },
                            {
                                "key": "enable_bee",
                                "def": false,
                                "desc": "蜂巢子项总开关"
                            },
                            {
                                "key": "hive_interval",
                                "def": 10,
                                "desc": "扫描间隔（分钟）"
                            },
                            {
                                "key": "hive_auto",
                                "def": true,
                                "desc": "自动派出和收取蜜蜂"
                            },
                            {
                                "key": "hive_pollen_use",
                                "def": false,
                                "desc": "自动喂食花粉加速休息"
                            },
                            {
                                "key": "hive_money_use",
                                "def": false,
                                "desc": "花粉不足时用金币加速休息"
                            },
                            {
                                "key": "hive_honey_sell",
                                "def": 0,
                                "desc": "蜂蜜处理 0保留 1出售(40点券/蜂蜜) 2升级蜜蜂(优先最低级)"
                            },
                            {
                                "key": "hive_upgrade",
                                "def": 0,
                                "desc": "自动升级蜂巢目标等级（0=不升级）"
                            },
                            {
                                "key": "enable_xiaotan",
                                "def": false,
                                "desc": "路边小摊子项总开关"
                            },
                            {
                                "key": "tsm_interval",
                                "def": 10,
                                "desc": "扫描间隔（分钟）"
                            },
                            {
                                "key": "tsm_upgrade",
                                "def": true,
                                "desc": "自动升级小摊"
                            },
                            {
                                "key": "tsm_shelf_unlock",
                                "def": true,
                                "desc": "自动解锁货架"
                            },
                            {
                                "key": "tsm_shelf_level",
                                "def": true,
                                "desc": "自动升级货架"
                            },
                            {
                                "key": "tsm_shelf_stage",
                                "def": true,
                                "desc": "货架满级后自动提升品质"
                            },
                            {
                                "key": "tsm_advertise",
                                "def": true,
                                "desc": "自动打广告"
                            },
                            {
                                "key": "tsm_up_crop",
                                "def": [],
                                "desc": "自动上架的果实ID（999990=加工坊材料 999991=运输机材料）"
                            },
                            {
                                "key": "tsm_up_price",
                                "def": 2,
                                "desc": "出售单价 1最小 2最大"
                            },
                            {
                                "key": "tsm_up_type",
                                "def": 2,
                                "desc": "出售币种 1金币 2点券"
                            },
                            {
                                "key": "tsm_npc",
                                "def": 2,
                                "desc": "提交NPC需求 0不提交 1换金币 2换点券"
                            },
                            {
                                "key": "tsm_npc_way",
                                "def": 0,
                                "desc": "果实不足时 0不提交 1提交一颗"
                            },
                            {
                                "key": "tsm_buy",
                                "def": [],
                                "desc": "自动购买 1好友摊 2陌生人摊"
                            },
                            {
                                "key": "tsm_buy_friend",
                                "def": "",
                                "desc": "仅从指定QQ号好友购买（逗号分隔，空=全部）"
                            },
                            {
                                "key": "tsm_buy_crop",
                                "def": [],
                                "desc": "购买的果实ID（空=默认运输机+加工坊材料）"
                            },
                            {
                                "key": "tsm_buy_num",
                                "def": 60,
                                "desc": "在售数量少于该值不购买（10-60）"
                            },
                            {
                                "key": "tsm_buy_type",
                                "def": [],
                                "desc": "购买支付币种 1金币 2点券（空=不限）"
                            },
                            {
                                "key": "enable_sm",
                                "def": false,
                                "desc": "加工坊子项总开关"
                            },
                            {
                                "key": "sm_interval",
                                "def": 10,
                                "desc": "扫描间隔（分钟）"
                            },
                            {
                                "key": "sm_upgrade",
                                "def": true,
                                "desc": "自动升级加工坊（消耗点券）"
                            },
                            {
                                "key": "sm_unlock",
                                "def": true,
                                "desc": "自动解锁配方（等级达到、点券充足时）"
                            },
                            {
                                "key": "sm_present",
                                "def": false,
                                "desc": "自动赠送好友工作次数（每日10次）"
                            },
                            {
                                "key": "sm_friend",
                                "def": "",
                                "desc": "指定赠送好友QQ号（逗号分隔，空=随机好友）"
                            },
                            {
                                "key": "sm_sale",
                                "def": -1,
                                "desc": "每种产品保留数量（超出自动售出换点券；-1=不出售）"
                            },
                            {
                                "key": "sm_formula",
                                "def": [],
                                "desc": "指定加工产品（999993库存<N 999990库存<3 999991运输机缺料 999992最赚点券 999994库存"
                            },
                            {
                                "key": "sm_formula_quantity",
                                "def": 0,
                                "desc": "999993 模式下的库存阈值N"
                            },
                            {
                                "key": "sm_freecd",
                                "def": false,
                                "desc": "使用免费加速卡"
                            },
                            {
                                "key": "enable_wish",
                                "def": false,
                                "desc": "许愿树子项总开关"
                            },
                            {
                                "key": "wish_interval",
                                "def": 30,
                                "desc": "扫描间隔（分钟）"
                            },
                            {
                                "key": "wish_helpfriend",
                                "def": false,
                                "desc": "帮好友祝福（每日12次）"
                            },
                            {
                                "key": "wish_list",
                                "def": [],
                                "desc": "许愿物品（\"type,itemId\"串数组，如\"39,1\"点券\"37,2173\"三色精华；空=不自动许愿）"
                            },
                            {
                                "key": "wish_magicwand",
                                "def": false,
                                "desc": "使用魔法棒一键摘星（星星未满10颗且有魔法棒时）"
                            },
                            {
                                "key": "wish_vstar",
                                "def": 0,
                                "desc": "使用许愿星（0=不使用 1=自动升阶(星阶<15) 2=许愿池抽奖(每日3次)）"
                            },
                            {
                                "key": "enable_xiaowu",
                                "def": false,
                                "desc": "订单小屋子项总开关"
                            },
                            {
                                "key": "xiaowu_interval",
                                "def": 30,
                                "desc": "扫描间隔（分钟）"
                            },
                            {
                                "key": "xiaowu_orders",
                                "def": [],
                                "desc": "勾选提交的订单奖励类型（空=全部，1=钻石订单）"
                            },
                            {
                                "key": "xiaowu_refresh",
                                "def": false,
                                "desc": "订单超过3天且无钻石订单时自动刷新"
                            },
                            {
                                "key": "enable_exchange",
                                "def": false,
                                "desc": "兑换子项总开关"
                            },
                            {
                                "key": "exchange_interval",
                                "def": 60,
                                "desc": "扫描间隔（分钟）"
                            },
                            {
                                "key": "exchangeCoupon",
                                "def": 0,
                                "desc": "金币换点券档位chgid（0=不兑换）"
                            },
                            {
                                "key": "exchangeFertilizer",
                                "def": false,
                                "desc": "VIP兑换普通化肥（背包补到99999，需农场VIP）"
                            },
                            {
                                "key": "coupon_exchange_fertilizer_20",
                                "def": false,
                                "desc": "每日点券商城化肥包x20"
                            },
                            {
                                "key": "coupon_exchange_yushi_20",
                                "def": false,
                                "desc": "每日点券商城鱼食包x20"
                            },
                            {
                                "key": "copperLuckyBags",
                                "def": false,
                                "desc": "自动开铜福袋"
                            },
                            {
                                "key": "silverLuckyBag",
                                "def": false,
                                "desc": "自动开银福袋"
                            },
                            {
                                "key": "goldenLuckyBag",
                                "def": false,
                                "desc": "自动开金福袋"
                            },
                            {
                                "key": "landRating",
                                "def": false,
                                "desc": "每日领取土地评级奖励"
                            },
                            {
                                "key": "buyu_buy",
                                "def": [],
                                "desc": "捕鱼商店自动兑换（\"itemtype,itemId\"串数组，用贝壳）"
                            },
                            {
                                "key": "enable_fish",
                                "def": false,
                                "desc": "鱼塘子项总开关"
                            },
                            {
                                "key": "fish_interval",
                                "def": 60,
                                "desc": "扫描间隔（分钟）"
                            },
                            {
                                "key": "fish_feed",
                                "def": 0,
                                "desc": "放养鱼苗（0=不放养 99999=订单小屋缺鱼优先 其它=指定鱼id 2/4/5...225）"
                            },
                            {
                                "key": "bagfish_first",
                                "def": [],
                                "desc": "1=优先放养背包鱼苗 2=不放养稀有鱼苗"
                            },
                            {
                                "key": "fishFood",
                                "def": 0,
                                "desc": "每阶段自动使用的鱼食fId（1普通/2高级/3超级/5-7点券鱼食，0=不使用）"
                            },
                            {
                                "key": "xyfish_pair",
                                "def": [],
                                "desc": "参与配对的阶段（3=成熟期 4=收获期）"
                            },
                            {
                                "key": "fish_sell",
                                "def": false,
                                "desc": "自动出售仓库成鱼"
                            },
                            {
                                "key": "mussel_hungry",
                                "def": [],
                                "desc": "1=珍珠蚌自动喂食/治疗 285=蚌食不足自动购买普通蚌食"
                            },
                            {
                                "key": "shop_exchange",
                                "def": [],
                                "desc": "珍珠商店兑换（1星座鱼全部 2升级鱼塘鱼苗 3白/4红/5黄营养液 或指定星座碎片id 192-203）"
                            },
                            {
                                "key": "piece_compose",
                                "def": false,
                                "desc": "鱼苗碎片自动合成"
                            },
                            {
                                "key": "enable_xiaoxian",
                                "def": false,
                                "desc": "小仙子项总开关"
                            },
                            {
                                "key": "xiaoxian_interval",
                                "def": 30,
                                "desc": "扫描间隔（分钟）"
                            },
                            {
                                "key": "getMoney",
                                "def": false,
                                "desc": "收取供奉金币"
                            },
                            {
                                "key": "gongFdelect",
                                "def": [],
                                "desc": "供奉小仙类型（1小仙女 2土地公 3财神爷 4仙皇，每日供奉一轮好友的对应小仙）"
                            },
                            {
                                "key": "xiaoxian_addfris",
                                "def": [],
                                "desc": "自动添加好友（按对方守护小仙类型：1小仙女 2土地公 3财神爷 4仙皇 5无条件）"
                            },
                            {
                                "key": "enable_qt",
                                "def": false,
                                "desc": "潜艇子项总开关"
                            },
                            {
                                "key": "qt_interval",
                                "def": 30,
                                "desc": "扫描间隔（分钟）"
                            },
                            {
                                "key": "freeWrench",
                                "def": true,
                                "desc": "使用免费扳手开油桶"
                            },
                            {
                                "key": "wrench",
                                "def": false,
                                "desc": "使用付费扳手开油桶"
                            },
                            {
                                "key": "wrenchLimit",
                                "def": 9999,
                                "desc": "付费扳手保留数量"
                            },
                            {
                                "key": "orderEnable",
                                "def": false,
                                "desc": "探险订单开关"
                            },
                            {
                                "key": "orderMoneyLimit",
                                "def": 0,
                                "desc": "金币至少N才交单"
                            },
                            {
                                "key": "orderExpLimit",
                                "def": 0,
                                "desc": "经验至少N才交单"
                            },
                            {
                                "key": "orderItemLimit",
                                "def": 0,
                                "desc": "矿物至少N种才交单"
                            },
                            {
                                "key": "orderOreTopN",
                                "def": 0,
                                "desc": "库存前N种矿物的单矿订单才交单（0=不限）"
                            },
                            {
                                "key": "sendEnable",
                                "def": false,
                                "desc": "潜艇派遣开关"
                            },
                            {
                                "key": "submarines",
                                "def": [
                                    {
                                        "index": 0,
                                        "areaid": 0
                                    }
                                ],
                                "desc": "submarines"
                            },
                            {
                                "key": "upgradeEnable",
                                "def": false,
                                "desc": "潜艇升级开关"
                            },
                            {
                                "key": "upgradeSubmarine",
                                "def": {
                                    "index": 0,
                                    "targetLevel": 0,
                                    "type": 0
                                },
                                "desc": "upgradeSubmarine"
                            },
                            {
                                "key": "shopEnable",
                                "def": false,
                                "desc": "潜艇商店开关（每12小时一轮）"
                            },
                            {
                                "key": "shopItemIds",
                                "def": [],
                                "desc": "商店购买道具itemId清单（1571-1574零件/1551-1555碎片/274-276营养液/1575-1578晶"
                            },
                            {
                                "key": "poolView",
                                "def": false,
                                "desc": "poolView"
                            },
                            {
                                "key": "shark.rule.bagfish_first",
                                "def": [],
                                "desc": "shark.rule.bagfish_first"
                            },
                            {
                                "key": "shark.rule.buyu_buy",
                                "def": [],
                                "desc": "shark.rule.buyu_buy"
                            },
                            {
                                "key": "shark.rule.copperLuckyBags",
                                "def": false,
                                "desc": "shark.rule.copperLuckyBags"
                            },
                            {
                                "key": "shark.rule.coupon_exchange_fertilizer_20",
                                "def": false,
                                "desc": "shark.rule.coupon_exchange_fertilizer_20"
                            },
                            {
                                "key": "shark.rule.coupon_exchange_yushi_20",
                                "def": false,
                                "desc": "shark.rule.coupon_exchange_yushi_20"
                            },
                            {
                                "key": "shark.rule.enable_bee",
                                "def": false,
                                "desc": "shark.rule.enable_bee"
                            },
                            {
                                "key": "shark.rule.enable_exchange",
                                "def": false,
                                "desc": "shark.rule.enable_exchange"
                            },
                            {
                                "key": "shark.rule.enable_fish",
                                "def": false,
                                "desc": "shark.rule.enable_fish"
                            },
                            {
                                "key": "shark.rule.enable_qt",
                                "def": false,
                                "desc": "shark.rule.enable_qt"
                            },
                            {
                                "key": "shark.rule.enable_sfm",
                                "def": false,
                                "desc": "shark.rule.enable_sfm"
                            },
                            {
                                "key": "shark.rule.enable_sm",
                                "def": false,
                                "desc": "shark.rule.enable_sm"
                            },
                            {
                                "key": "shark.rule.enable_stat",
                                "def": false,
                                "desc": "shark.rule.enable_stat"
                            },
                            {
                                "key": "shark.rule.enable_transport",
                                "def": false,
                                "desc": "shark.rule.enable_transport"
                            },
                            {
                                "key": "shark.rule.enable_wish",
                                "def": false,
                                "desc": "shark.rule.enable_wish"
                            },
                            {
                                "key": "shark.rule.enable_xiaotan",
                                "def": false,
                                "desc": "shark.rule.enable_xiaotan"
                            },
                            {
                                "key": "shark.rule.enable_xiaowu",
                                "def": false,
                                "desc": "shark.rule.enable_xiaowu"
                            },
                            {
                                "key": "shark.rule.enable_xiaoxian",
                                "def": false,
                                "desc": "shark.rule.enable_xiaoxian"
                            },
                            {
                                "key": "shark.rule.exchangeCoupon",
                                "def": 0,
                                "desc": "shark.rule.exchangeCoupon"
                            },
                            {
                                "key": "shark.rule.exchangeFertilizer",
                                "def": false,
                                "desc": "shark.rule.exchangeFertilizer"
                            },
                            {
                                "key": "shark.rule.exchange_interval",
                                "def": 60,
                                "desc": "shark.rule.exchange_interval"
                            },
                            {
                                "key": "shark.rule.fishFood",
                                "def": 0,
                                "desc": "shark.rule.fishFood"
                            },
                            {
                                "key": "shark.rule.fish_feed",
                                "def": 0,
                                "desc": "shark.rule.fish_feed"
                            },
                            {
                                "key": "shark.rule.fish_interval",
                                "def": 60,
                                "desc": "shark.rule.fish_interval"
                            },
                            {
                                "key": "shark.rule.fish_sell",
                                "def": false,
                                "desc": "shark.rule.fish_sell"
                            },
                            {
                                "key": "shark.rule.freeWrench",
                                "def": true,
                                "desc": "shark.rule.freeWrench"
                            },
                            {
                                "key": "shark.rule.getMoney",
                                "def": false,
                                "desc": "shark.rule.getMoney"
                            },
                            {
                                "key": "shark.rule.goldenLuckyBag",
                                "def": false,
                                "desc": "shark.rule.goldenLuckyBag"
                            },
                            {
                                "key": "shark.rule.gongFdelect",
                                "def": [],
                                "desc": "shark.rule.gongFdelect"
                            },
                            {
                                "key": "shark.rule.hive_auto",
                                "def": true,
                                "desc": "shark.rule.hive_auto"
                            },
                            {
                                "key": "shark.rule.hive_honey_sell",
                                "def": 0,
                                "desc": "shark.rule.hive_honey_sell"
                            },
                            {
                                "key": "shark.rule.hive_interval",
                                "def": 10,
                                "desc": "shark.rule.hive_interval"
                            },
                            {
                                "key": "shark.rule.hive_money_use",
                                "def": false,
                                "desc": "shark.rule.hive_money_use"
                            },
                            {
                                "key": "shark.rule.hive_pollen_use",
                                "def": false,
                                "desc": "shark.rule.hive_pollen_use"
                            },
                            {
                                "key": "shark.rule.hive_upgrade",
                                "def": 0,
                                "desc": "shark.rule.hive_upgrade"
                            },
                            {
                                "key": "shark.rule.landRating",
                                "def": false,
                                "desc": "shark.rule.landRating"
                            },
                            {
                                "key": "shark.rule.mussel_hungry",
                                "def": [],
                                "desc": "shark.rule.mussel_hungry"
                            },
                            {
                                "key": "shark.rule.om_currency",
                                "def": [
                                    -1
                                ],
                                "desc": "shark.rule.om_currency"
                            },
                            {
                                "key": "shark.rule.om_fixedlimit",
                                "def": false,
                                "desc": "shark.rule.om_fixedlimit"
                            },
                            {
                                "key": "shark.rule.om_freecd",
                                "def": false,
                                "desc": "shark.rule.om_freecd"
                            },
                            {
                                "key": "shark.rule.om_freecd_last",
                                "def": true,
                                "desc": "shark.rule.om_freecd_last"
                            },
                            {
                                "key": "shark.rule.om_interval",
                                "def": 10,
                                "desc": "shark.rule.om_interval"
                            },
                            {
                                "key": "shark.rule.om_refresh_enough",
                                "def": false,
                                "desc": "shark.rule.om_refresh_enough"
                            },
                            {
                                "key": "shark.rule.om_refresh_material",
                                "def": false,
                                "desc": "shark.rule.om_refresh_material"
                            },
                            {
                                "key": "shark.rule.om_type",
                                "def": [
                                    -1
                                ],
                                "desc": "shark.rule.om_type"
                            },
                            {
                                "key": "shark.rule.orderEnable",
                                "def": false,
                                "desc": "shark.rule.orderEnable"
                            },
                            {
                                "key": "shark.rule.orderExpLimit",
                                "def": 0,
                                "desc": "shark.rule.orderExpLimit"
                            },
                            {
                                "key": "shark.rule.orderItemLimit",
                                "def": 0,
                                "desc": "shark.rule.orderItemLimit"
                            },
                            {
                                "key": "shark.rule.orderMoneyLimit",
                                "def": 0,
                                "desc": "shark.rule.orderMoneyLimit"
                            },
                            {
                                "key": "shark.rule.orderOreTopN",
                                "def": 0,
                                "desc": "shark.rule.orderOreTopN"
                            },
                            {
                                "key": "shark.rule.piece_compose",
                                "def": false,
                                "desc": "shark.rule.piece_compose"
                            },
                            {
                                "key": "shark.rule.pkg_auto_open",
                                "def": false,
                                "desc": "shark.rule.pkg_auto_open"
                            },
                            {
                                "key": "shark.rule.pkg_ids",
                                "def": [
                                    171,
                                    31,
                                    105
                                ],
                                "desc": "shark.rule.pkg_ids"
                            },
                            {
                                "key": "shark.rule.pkg_interval_hour",
                                "def": 24,
                                "desc": "shark.rule.pkg_interval_hour"
                            },
                            {
                                "key": "shark.rule.qt_interval",
                                "def": 30,
                                "desc": "shark.rule.qt_interval"
                            },
                            {
                                "key": "shark.rule.sendEnable",
                                "def": false,
                                "desc": "shark.rule.sendEnable"
                            },
                            {
                                "key": "shark.rule.sfm_essence_sale",
                                "def": 1000000,
                                "desc": "shark.rule.sfm_essence_sale"
                            },
                            {
                                "key": "shark.rule.sfm_interval",
                                "def": 30,
                                "desc": "shark.rule.sfm_interval"
                            },
                            {
                                "key": "shark.rule.sfm_seed_exceeded",
                                "def": 10,
                                "desc": "shark.rule.sfm_seed_exceeded"
                            },
                            {
                                "key": "shark.rule.sfm_seed_select",
                                "def": "",
                                "desc": "shark.rule.sfm_seed_select"
                            },
                            {
                                "key": "shark.rule.shopEnable",
                                "def": false,
                                "desc": "shark.rule.shopEnable"
                            },
                            {
                                "key": "shark.rule.shopItemIds",
                                "def": [],
                                "desc": "shark.rule.shopItemIds"
                            },
                            {
                                "key": "shark.rule.shop_exchange",
                                "def": [],
                                "desc": "shark.rule.shop_exchange"
                            },
                            {
                                "key": "shark.rule.silverLuckyBag",
                                "def": false,
                                "desc": "shark.rule.silverLuckyBag"
                            },
                            {
                                "key": "shark.rule.sm_formula",
                                "def": [],
                                "desc": "shark.rule.sm_formula"
                            },
                            {
                                "key": "shark.rule.sm_formula_quantity",
                                "def": 0,
                                "desc": "shark.rule.sm_formula_quantity"
                            },
                            {
                                "key": "shark.rule.sm_freecd",
                                "def": false,
                                "desc": "shark.rule.sm_freecd"
                            },
                            {
                                "key": "shark.rule.sm_friend",
                                "def": "",
                                "desc": "shark.rule.sm_friend"
                            },
                            {
                                "key": "shark.rule.sm_interval",
                                "def": 10,
                                "desc": "shark.rule.sm_interval"
                            },
                            {
                                "key": "shark.rule.sm_present",
                                "def": false,
                                "desc": "shark.rule.sm_present"
                            },
                            {
                                "key": "shark.rule.sm_sale",
                                "def": -1,
                                "desc": "shark.rule.sm_sale"
                            },
                            {
                                "key": "shark.rule.sm_unlock",
                                "def": true,
                                "desc": "shark.rule.sm_unlock"
                            },
                            {
                                "key": "shark.rule.sm_upgrade",
                                "def": true,
                                "desc": "shark.rule.sm_upgrade"
                            },
                            {
                                "key": "shark.rule.tsm_advertise",
                                "def": true,
                                "desc": "shark.rule.tsm_advertise"
                            },
                            {
                                "key": "shark.rule.tsm_buy",
                                "def": [],
                                "desc": "shark.rule.tsm_buy"
                            },
                            {
                                "key": "shark.rule.tsm_buy_crop",
                                "def": [],
                                "desc": "shark.rule.tsm_buy_crop"
                            },
                            {
                                "key": "shark.rule.tsm_buy_friend",
                                "def": "",
                                "desc": "shark.rule.tsm_buy_friend"
                            },
                            {
                                "key": "shark.rule.tsm_buy_num",
                                "def": 60,
                                "desc": "shark.rule.tsm_buy_num"
                            },
                            {
                                "key": "shark.rule.tsm_buy_type",
                                "def": [],
                                "desc": "shark.rule.tsm_buy_type"
                            },
                            {
                                "key": "shark.rule.tsm_interval",
                                "def": 10,
                                "desc": "shark.rule.tsm_interval"
                            },
                            {
                                "key": "shark.rule.tsm_npc",
                                "def": 2,
                                "desc": "shark.rule.tsm_npc"
                            },
                            {
                                "key": "shark.rule.tsm_npc_way",
                                "def": 0,
                                "desc": "shark.rule.tsm_npc_way"
                            },
                            {
                                "key": "shark.rule.tsm_shelf_level",
                                "def": true,
                                "desc": "shark.rule.tsm_shelf_level"
                            },
                            {
                                "key": "shark.rule.tsm_shelf_stage",
                                "def": true,
                                "desc": "shark.rule.tsm_shelf_stage"
                            },
                            {
                                "key": "shark.rule.tsm_shelf_unlock",
                                "def": true,
                                "desc": "shark.rule.tsm_shelf_unlock"
                            },
                            {
                                "key": "shark.rule.tsm_up_crop",
                                "def": [],
                                "desc": "shark.rule.tsm_up_crop"
                            },
                            {
                                "key": "shark.rule.tsm_up_price",
                                "def": 2,
                                "desc": "shark.rule.tsm_up_price"
                            },
                            {
                                "key": "shark.rule.tsm_up_type",
                                "def": 2,
                                "desc": "shark.rule.tsm_up_type"
                            },
                            {
                                "key": "shark.rule.tsm_upgrade",
                                "def": true,
                                "desc": "shark.rule.tsm_upgrade"
                            },
                            {
                                "key": "shark.rule.upgradeEnable",
                                "def": false,
                                "desc": "shark.rule.upgradeEnable"
                            },
                            {
                                "key": "shark.rule.upgradeSubmarine.index",
                                "def": false,
                                "desc": "shark.rule.upgradeSubmarine.index"
                            },
                            {
                                "key": "shark.rule.upgradeSubmarine.targetLevel",
                                "def": false,
                                "desc": "shark.rule.upgradeSubmarine.targetLevel"
                            },
                            {
                                "key": "shark.rule.upgradeSubmarine.type",
                                "def": false,
                                "desc": "shark.rule.upgradeSubmarine.type"
                            },
                            {
                                "key": "shark.rule.wish_helpfriend",
                                "def": false,
                                "desc": "shark.rule.wish_helpfriend"
                            },
                            {
                                "key": "shark.rule.wish_interval",
                                "def": 30,
                                "desc": "shark.rule.wish_interval"
                            },
                            {
                                "key": "shark.rule.wish_list",
                                "def": [],
                                "desc": "shark.rule.wish_list"
                            },
                            {
                                "key": "shark.rule.wish_magicwand",
                                "def": false,
                                "desc": "shark.rule.wish_magicwand"
                            },
                            {
                                "key": "shark.rule.wish_vstar",
                                "def": 0,
                                "desc": "shark.rule.wish_vstar"
                            },
                            {
                                "key": "shark.rule.wrench",
                                "def": false,
                                "desc": "shark.rule.wrench"
                            },
                            {
                                "key": "shark.rule.wrenchLimit",
                                "def": 9999,
                                "desc": "shark.rule.wrenchLimit"
                            },
                            {
                                "key": "shark.rule.xiaowu_interval",
                                "def": 30,
                                "desc": "shark.rule.xiaowu_interval"
                            },
                            {
                                "key": "shark.rule.xiaowu_orders",
                                "def": [],
                                "desc": "shark.rule.xiaowu_orders"
                            },
                            {
                                "key": "shark.rule.xiaowu_refresh",
                                "def": false,
                                "desc": "shark.rule.xiaowu_refresh"
                            },
                            {
                                "key": "shark.rule.xiaoxian_addfris",
                                "def": [],
                                "desc": "shark.rule.xiaoxian_addfris"
                            },
                            {
                                "key": "shark.rule.xiaoxian_interval",
                                "def": 30,
                                "desc": "shark.rule.xiaoxian_interval"
                            },
                            {
                                "key": "shark.rule.xyfish_pair",
                                "def": [],
                                "desc": "shark.rule.xyfish_pair"
                            },
                            {
                                "key": "sub.areaid",
                                "def": false,
                                "desc": "sub.areaid"
                            },
                            {
                                "key": "sub.index",
                                "def": false,
                                "desc": "sub.index"
                            }
                        ]
                    }
                ]
            }
        ],
        "dedupNotes": "农场 2.0 综合功能详细版（运输机/精华/蜂巢/小摊/加工坊/许愿树/订单/鱼塘）"
    },
    {
        "id": "农_时光_番茄_0_0_1",
        "plugin": "农•时光",
        "dir": "农•时光[番茄]@0.0.1",
        "author": "番茄",
        "version": "0.0.1",
        "domain": "farm",
        "description": "时光农场：时光土地自动化（种植/收获/秒熟/铲除）/阶段·间隔施肥/时光庭院/节气控分/偷节气种子，各动作独立开关",
        "restart": "newday",
        "order": 51,
        "spz": "农•时光[番茄]@0.0.1.spz",
        "sha256": "cff010185c25a137dcf136d6b748abe4d8f1dd08f462817f51d66f859ce29a2b",
        "cgiEndpoints": [
            "{!ncf}cgi_farm_getuserseed",
            "{!nc}act_ios_dingdan",
            "{!nc}cgi_farm_getFriendList",
            "{!nc}cgi_farm_getFriendList?mod=friend",
            "{!nc}cgi_farm_getusercrop",
            "{!nc}cgi_farm_index",
            "{!nc}cgi_farm_order_index",
            "{!nc}cgi_farm_qzuan_query",
            "{!nc}cgi_farm_seedhb",
            "{!nc}cgi_farm_steal_v2?mod=farmlandstatus&act=scrounge",
            "{!nc}cgi_farm_time_space",
            "{!nc}cgi_farm_time_yard",
            "{!nc}cgi_farm_xiaotan_index",
            "{!nc}exchange",
            "{!nc}query"
        ],
        "defaultRule": {
            "enable": false,
            "enable_time": false,
            "time_interval": 5,
            "enable_time_plant": true,
            "time_planting_rules": "",
            "time_scheme": "3",
            "time_scheme_v2": true,
            "time_scheme_v3": true,
            "time_scheme_v4": true,
            "time_default_seed": 0,
            "auto_buy_time_seed": true,
            "time_auto_ripen": false,
            "time_ripen_tool": null,
            "time_auto_dig": false,
            "autoBuySeeds": false,
            "time_fertilizeMode": "stage",
            "time_fertilize_seed_ids": "",
            "time_fertilizeInterval": 30,
            "time_fertilizeToolId": null,
            "time_toolId": null,
            "time_toolId_0_0": null,
            "time_toolId_0_1": null,
            "time_toolId_0_2": null,
            "time_toolId_0_3": null,
            "time_toolId_0_4": null,
            "time_toolId_1_0": null,
            "time_toolId_1_1": null,
            "time_toolId_1_2": null,
            "time_toolId_1_3": null,
            "time_toolId_1_4": null,
            "getJieQiSeed": true,
            "purchaseJieQi": false,
            "purchaseJieQiNums": [
                0,
                0,
                0,
                0
            ],
            "auto_sell_rice": true,
            "auto_answer_npc": true,
            "auto_claim_task": true,
            "auto_reclaim_land": true,
            "auto_upgrade_land": true,
            "yard_auto_gongfeng": true,
            "yard_auto_gongfeng_lj": false,
            "yard_auto_visitor_tasks": true,
            "yard_abandon_tasks": "",
            "yard_gift_giving_rule": 1,
            "yard_forbidden_npcs": "",
            "yard_fixed_room_check_in": true,
            "yard_auto_claim_favor": true,
            "yard_auto_claim_badge": true,
            "yard_treasure_single": false,
            "yard_treasure_ten": false,
            "yard_treasure_max": 0,
            "yard_auto_claim_treasure_reward": true,
            "yard_submit_treasures": [],
            "yard_auto_sell_treasure": true,
            "yard_auto_exchange_treasure": true,
            "yard_keep_treasures": "",
            "jq_score_enable": true,
            "jq_plan": "a",
            "jq_plan_b": {
                "jq_task_limit": 100,
                "jq_special": 6,
                "jq_exceed": 3,
                "jq_threshold": 100,
                "jq_week_scores": [
                    600,
                    600,
                    600,
                    8000
                ],
                "jq_special_set": [
                    "1-7=2,3",
                    "1-7=2,3",
                    "1-7=2,3",
                    "1-7=2,3"
                ],
                "jq_normal_set": [
                    "1-7=光:12,分:2",
                    "1-7=光:12,分:2",
                    "1-7=光:12,分:2",
                    "1-2=光:12,分:2|3=分:6|4-7=光:12,分:2"
                ],
                "jq_order_limit": [
                    "1-2=12|3=50|4-7=12",
                    "1-2=32|3=60|4-7=32",
                    "1-2=32|3=60|4-7=32",
                    "1-2=80|3=100|4-7=40"
                ],
                "jq_giveup_time": [
                    "4-7=17|1-3=14",
                    "1-7=12",
                    "1-7=12",
                    "1-7=12"
                ]
            },
            "jq_plan_c": {
                "jq_task_limit": 100,
                "jq_special": 6,
                "jq_exceed": 3,
                "jq_threshold": 100,
                "jq_week_scores": [
                    600,
                    600,
                    600,
                    8000
                ],
                "jq_special_set": [
                    "1-7=2,3",
                    "1-7=2,3",
                    "1-7=2,3",
                    "1-7=2,3"
                ],
                "jq_normal_set": [
                    "1-7=光:12,分:2",
                    "1-7=光:12,分:2",
                    "1-2=光:12,分:4|3=分:6|4-7=光:12,分:4",
                    "1-2=光:10,分:6|3=分:9|4-7=光:12,分:4"
                ],
                "jq_order_limit": [
                    "1-2=12|3=50|4-7=12",
                    "1-2=12|3=60|4-7=12",
                    "1-2=50|3=100|4-7=50",
                    "1-2=70|3=100|4-7=50"
                ],
                "jq_giveup_time": [
                    "4-7=17|1-3=14",
                    "4-7=17|1-3=14",
                    "1-7=12",
                    "1-7=12"
                ]
            },
            "jq_task_limit": 30,
            "jq_special": 6,
            "jq_exceed": 5,
            "jq_week_scores": [
                600,
                600,
                600,
                8000
            ],
            "jq_threshold": 120,
            "jq_reward_time": "10/10",
            "jq_exchange": [
                13
            ],
            "jq_exchange_time": "10/0",
            "jq_steal_enable": false,
            "jq_steal_plans": [
                "4-2=4,2,2,2|3=0,5,3,2",
                "4-2=0,5,3,2|3=0,0,8,2",
                "4-2=0,0,8,2|3=0,0,0,10",
                "4-3=0,0,0,10"
            ],
            "jq_steal_friends": "",
            "jq_steal_other_hour": 12,
            "keji_ids": [],
            "keji_lv": "30"
        },
        "modules": [
            {
                "id": "mod_1",
                "name": "核心功能",
                "features": [
                    {
                        "id": "feat_1",
                        "name": "核心功能",
                        "desc": "时光农场：时光土地自动化（种植/收获/秒熟/铲除）/阶段·间隔施肥/时光庭院/节气控分/偷节气种子，各动作独立开关 · 涉及 15 个官方 CGI 接口",
                        "canonical": true,
                        "merged": [],
                        "keys": [
                            {
                                "key": "cropKeyword",
                                "def": false,
                                "desc": "cropKeyword"
                            },
                            {
                                "key": "shark.rule.auto_answer_npc",
                                "def": true,
                                "desc": "shark.rule.auto_answer_npc"
                            },
                            {
                                "key": "shark.rule.auto_buy_time_seed",
                                "def": true,
                                "desc": "shark.rule.auto_buy_time_seed"
                            },
                            {
                                "key": "shark.rule.auto_claim_task",
                                "def": true,
                                "desc": "shark.rule.auto_claim_task"
                            },
                            {
                                "key": "shark.rule.auto_reclaim_land",
                                "def": true,
                                "desc": "shark.rule.auto_reclaim_land"
                            },
                            {
                                "key": "shark.rule.auto_sell_rice",
                                "def": true,
                                "desc": "shark.rule.auto_sell_rice"
                            },
                            {
                                "key": "shark.rule.auto_upgrade_land",
                                "def": true,
                                "desc": "shark.rule.auto_upgrade_land"
                            },
                            {
                                "key": "shark.rule.enable_time",
                                "def": false,
                                "desc": "shark.rule.enable_time"
                            },
                            {
                                "key": "shark.rule.getJieQiSeed",
                                "def": true,
                                "desc": "shark.rule.getJieQiSeed"
                            },
                            {
                                "key": "shark.rule.jq_exceed",
                                "def": 5,
                                "desc": "shark.rule.jq_exceed"
                            },
                            {
                                "key": "shark.rule.jq_exchange",
                                "def": [
                                    13
                                ],
                                "desc": "shark.rule.jq_exchange"
                            },
                            {
                                "key": "shark.rule.jq_exchange_time",
                                "def": "10/0",
                                "desc": "shark.rule.jq_exchange_time"
                            },
                            {
                                "key": "shark.rule.jq_plan",
                                "def": "a",
                                "desc": "shark.rule.jq_plan"
                            },
                            {
                                "key": "shark.rule.jq_reward_time",
                                "def": "10/10",
                                "desc": "shark.rule.jq_reward_time"
                            },
                            {
                                "key": "shark.rule.jq_score_enable",
                                "def": true,
                                "desc": "shark.rule.jq_score_enable"
                            },
                            {
                                "key": "shark.rule.jq_special",
                                "def": 6,
                                "desc": "shark.rule.jq_special"
                            },
                            {
                                "key": "shark.rule.jq_steal_enable",
                                "def": false,
                                "desc": "shark.rule.jq_steal_enable"
                            },
                            {
                                "key": "shark.rule.jq_steal_friends",
                                "def": "",
                                "desc": "shark.rule.jq_steal_friends"
                            },
                            {
                                "key": "shark.rule.jq_steal_other_hour",
                                "def": 12,
                                "desc": "shark.rule.jq_steal_other_hour"
                            },
                            {
                                "key": "shark.rule.jq_task_limit",
                                "def": 30,
                                "desc": "shark.rule.jq_task_limit"
                            },
                            {
                                "key": "shark.rule.jq_threshold",
                                "def": 120,
                                "desc": "shark.rule.jq_threshold"
                            },
                            {
                                "key": "shark.rule.keji_ids",
                                "def": [],
                                "desc": "shark.rule.keji_ids"
                            },
                            {
                                "key": "shark.rule.keji_lv",
                                "def": "30",
                                "desc": "shark.rule.keji_lv"
                            },
                            {
                                "key": "shark.rule.purchaseJieQi",
                                "def": false,
                                "desc": "shark.rule.purchaseJieQi"
                            },
                            {
                                "key": "shark.rule.time_auto_ripen",
                                "def": false,
                                "desc": "shark.rule.time_auto_ripen"
                            },
                            {
                                "key": "shark.rule.time_default_seed",
                                "def": 0,
                                "desc": "shark.rule.time_default_seed"
                            },
                            {
                                "key": "shark.rule.time_fertilizeInterval",
                                "def": 30,
                                "desc": "shark.rule.time_fertilizeInterval"
                            },
                            {
                                "key": "shark.rule.time_fertilizeMode",
                                "def": "stage",
                                "desc": "shark.rule.time_fertilizeMode"
                            },
                            {
                                "key": "shark.rule.time_fertilizeToolId",
                                "def": null,
                                "desc": "shark.rule.time_fertilizeToolId"
                            },
                            {
                                "key": "shark.rule.time_fertilize_seed_ids",
                                "def": "",
                                "desc": "shark.rule.time_fertilize_seed_ids"
                            },
                            {
                                "key": "shark.rule.time_interval",
                                "def": 5,
                                "desc": "shark.rule.time_interval"
                            },
                            {
                                "key": "shark.rule.time_planting_rules",
                                "def": "",
                                "desc": "shark.rule.time_planting_rules"
                            },
                            {
                                "key": "shark.rule.time_ripen_tool",
                                "def": null,
                                "desc": "shark.rule.time_ripen_tool"
                            },
                            {
                                "key": "shark.rule.time_scheme",
                                "def": "3",
                                "desc": "shark.rule.time_scheme"
                            },
                            {
                                "key": "shark.rule.time_toolId",
                                "def": null,
                                "desc": "shark.rule.time_toolId"
                            },
                            {
                                "key": "shark.rule.yard_abandon_tasks",
                                "def": "",
                                "desc": "shark.rule.yard_abandon_tasks"
                            },
                            {
                                "key": "shark.rule.yard_auto_claim_badge",
                                "def": true,
                                "desc": "shark.rule.yard_auto_claim_badge"
                            },
                            {
                                "key": "shark.rule.yard_auto_claim_favor",
                                "def": true,
                                "desc": "shark.rule.yard_auto_claim_favor"
                            },
                            {
                                "key": "shark.rule.yard_auto_claim_treasure_reward",
                                "def": true,
                                "desc": "shark.rule.yard_auto_claim_treasure_reward"
                            },
                            {
                                "key": "shark.rule.yard_auto_exchange_treasure",
                                "def": true,
                                "desc": "shark.rule.yard_auto_exchange_treasure"
                            },
                            {
                                "key": "shark.rule.yard_auto_gongfeng",
                                "def": true,
                                "desc": "shark.rule.yard_auto_gongfeng"
                            },
                            {
                                "key": "shark.rule.yard_auto_gongfeng_lj",
                                "def": false,
                                "desc": "shark.rule.yard_auto_gongfeng_lj"
                            },
                            {
                                "key": "shark.rule.yard_auto_sell_treasure",
                                "def": true,
                                "desc": "shark.rule.yard_auto_sell_treasure"
                            },
                            {
                                "key": "shark.rule.yard_auto_visitor_tasks",
                                "def": true,
                                "desc": "shark.rule.yard_auto_visitor_tasks"
                            },
                            {
                                "key": "shark.rule.yard_fixed_room_check_in",
                                "def": true,
                                "desc": "shark.rule.yard_fixed_room_check_in"
                            },
                            {
                                "key": "shark.rule.yard_forbidden_npcs",
                                "def": "",
                                "desc": "shark.rule.yard_forbidden_npcs"
                            },
                            {
                                "key": "shark.rule.yard_gift_giving_rule",
                                "def": 1,
                                "desc": "shark.rule.yard_gift_giving_rule"
                            },
                            {
                                "key": "shark.rule.yard_keep_treasures",
                                "def": "",
                                "desc": "shark.rule.yard_keep_treasures"
                            },
                            {
                                "key": "shark.rule.yard_submit_treasures",
                                "def": [],
                                "desc": "shark.rule.yard_submit_treasures"
                            },
                            {
                                "key": "shark.rule.yard_treasure_max",
                                "def": 0,
                                "desc": "shark.rule.yard_treasure_max"
                            },
                            {
                                "key": "shark.rule.yard_treasure_single",
                                "def": false,
                                "desc": "shark.rule.yard_treasure_single"
                            },
                            {
                                "key": "shark.rule.yard_treasure_ten",
                                "def": false,
                                "desc": "shark.rule.yard_treasure_ten"
                            }
                        ]
                    }
                ]
            },
            {
                "id": "manifest-defaults",
                "name": "清单默认配置",
                "features": [
                    {
                        "id": "manifest-defaults",
                        "name": "清单中的其余配置项",
                        "desc": "原版清单定义的规则及默认值。",
                        "canonical": true,
                        "merged": [],
                        "keys": [
                            {
                                "key": "enable",
                                "def": false,
                                "desc": ""
                            },
                            {
                                "key": "enable_time_plant",
                                "def": true,
                                "desc": ""
                            },
                            {
                                "key": "time_scheme_v2",
                                "def": true,
                                "desc": ""
                            },
                            {
                                "key": "time_scheme_v3",
                                "def": true,
                                "desc": ""
                            },
                            {
                                "key": "time_scheme_v4",
                                "def": true,
                                "desc": ""
                            },
                            {
                                "key": "time_auto_dig",
                                "def": false,
                                "desc": ""
                            },
                            {
                                "key": "autoBuySeeds",
                                "def": false,
                                "desc": ""
                            },
                            {
                                "key": "time_toolId_0_0",
                                "def": null,
                                "desc": ""
                            },
                            {
                                "key": "time_toolId_0_1",
                                "def": null,
                                "desc": ""
                            },
                            {
                                "key": "time_toolId_0_2",
                                "def": null,
                                "desc": ""
                            },
                            {
                                "key": "time_toolId_0_3",
                                "def": null,
                                "desc": ""
                            },
                            {
                                "key": "time_toolId_0_4",
                                "def": null,
                                "desc": ""
                            },
                            {
                                "key": "time_toolId_1_0",
                                "def": null,
                                "desc": ""
                            },
                            {
                                "key": "time_toolId_1_1",
                                "def": null,
                                "desc": ""
                            },
                            {
                                "key": "time_toolId_1_2",
                                "def": null,
                                "desc": ""
                            },
                            {
                                "key": "time_toolId_1_3",
                                "def": null,
                                "desc": ""
                            },
                            {
                                "key": "time_toolId_1_4",
                                "def": null,
                                "desc": ""
                            },
                            {
                                "key": "purchaseJieQiNums",
                                "def": [
                                    0,
                                    0,
                                    0,
                                    0
                                ],
                                "desc": ""
                            },
                            {
                                "key": "jq_plan_b",
                                "def": {
                                    "jq_task_limit": 100,
                                    "jq_special": 6,
                                    "jq_exceed": 3,
                                    "jq_threshold": 100,
                                    "jq_week_scores": [
                                        600,
                                        600,
                                        600,
                                        8000
                                    ],
                                    "jq_special_set": [
                                        "1-7=2,3",
                                        "1-7=2,3",
                                        "1-7=2,3",
                                        "1-7=2,3"
                                    ],
                                    "jq_normal_set": [
                                        "1-7=光:12,分:2",
                                        "1-7=光:12,分:2",
                                        "1-7=光:12,分:2",
                                        "1-2=光:12,分:2|3=分:6|4-7=光:12,分:2"
                                    ],
                                    "jq_order_limit": [
                                        "1-2=12|3=50|4-7=12",
                                        "1-2=32|3=60|4-7=32",
                                        "1-2=32|3=60|4-7=32",
                                        "1-2=80|3=100|4-7=40"
                                    ],
                                    "jq_giveup_time": [
                                        "4-7=17|1-3=14",
                                        "1-7=12",
                                        "1-7=12",
                                        "1-7=12"
                                    ]
                                },
                                "desc": ""
                            },
                            {
                                "key": "jq_plan_c",
                                "def": {
                                    "jq_task_limit": 100,
                                    "jq_special": 6,
                                    "jq_exceed": 3,
                                    "jq_threshold": 100,
                                    "jq_week_scores": [
                                        600,
                                        600,
                                        600,
                                        8000
                                    ],
                                    "jq_special_set": [
                                        "1-7=2,3",
                                        "1-7=2,3",
                                        "1-7=2,3",
                                        "1-7=2,3"
                                    ],
                                    "jq_normal_set": [
                                        "1-7=光:12,分:2",
                                        "1-7=光:12,分:2",
                                        "1-2=光:12,分:4|3=分:6|4-7=光:12,分:4",
                                        "1-2=光:10,分:6|3=分:9|4-7=光:12,分:4"
                                    ],
                                    "jq_order_limit": [
                                        "1-2=12|3=50|4-7=12",
                                        "1-2=12|3=60|4-7=12",
                                        "1-2=50|3=100|4-7=50",
                                        "1-2=70|3=100|4-7=50"
                                    ],
                                    "jq_giveup_time": [
                                        "4-7=17|1-3=14",
                                        "4-7=17|1-3=14",
                                        "1-7=12",
                                        "1-7=12"
                                    ]
                                },
                                "desc": ""
                            },
                            {
                                "key": "jq_week_scores",
                                "def": [
                                    600,
                                    600,
                                    600,
                                    8000
                                ],
                                "desc": ""
                            },
                            {
                                "key": "jq_steal_plans",
                                "def": [
                                    "4-2=4,2,2,2|3=0,5,3,2",
                                    "4-2=0,5,3,2|3=0,0,8,2",
                                    "4-2=0,0,8,2|3=0,0,0,10",
                                    "4-3=0,0,0,10"
                                ],
                                "desc": ""
                            }
                        ]
                    }
                ]
            }
        ],
        "dedupNotes": ""
    },
    {
        "id": "农_活动_番茄_0_0_1",
        "plugin": "农•活动",
        "dir": "农•活动[番茄]@0.0.1",
        "author": "番茄",
        "version": "0.0.1",
        "domain": "farm",
        "description": "农•活动（单版块插件）：农场/牧场/应用（矿山）限时活动共111个模块，每天一轮、失败每小时重试，各活动独立开关",
        "restart": "newday",
        "order": 61,
        "spz": "农•活动[番茄]@0.0.1.spz",
        "sha256": "44b5a8b6d12ed29b68527a728a0a5c08322054c5d7c853a6e8cce9a04858f82a",
        "cgiEndpoints": [
            "{!mc}cgi_accept_gift",
            "{!mc}cgi_common_activity",
            "{!mc}cgi_pasture_kingdoms_activity",
            "{!mc}cgi_pasture_login_click",
            "{!mc}cgi_pasture_signin_new",
            "{!mc}cgi_pasture_sprite_garden",
            "{!mc}cgi_pasture_vip",
            "{!mc}cgi_pasture_vip_score",
            "{!ncf}cgi_farm_getpackage",
            "{!nc}act_ios_12",
            "{!nc}act_ios_121",
            "{!nc}act_ios_50",
            "{!nc}act_ios_aersi",
            "{!nc}act_ios_allmoneyback",
            "{!nc}act_ios_babytiger",
            "{!nc}act_ios_bs",
            "{!nc}act_ios_kgsd",
            "{!nc}act_ios_kgtg",
            "{!nc}act_ios_monday",
            "{!nc}act_ios_passport",
            "{!nc}act_ios_paygift",
            "{!nc}act_ios_tt",
            "{!nc}act_ios_weekshop",
            "{!nc}act_ios_xyb",
            "{!nc}cgi_common_activity",
            "{!nc}cgi_equip_mine",
            "{!nc}cgi_farm_buling",
            "{!nc}cgi_farm_friend",
            "{!nc}cgi_farm_index",
            "{!nc}cgi_farm_ios_zhuanpan_gift",
            "{!nc}cgi_farm_ios_zhuanpan_index",
            "{!nc}cgi_farm_mobile_vip",
            "{!nc}cgi_farm_month_signin_day",
            "{!nc}cgi_farm_month_signin_draw",
            "{!nc}cgi_farm_month_signin_home",
            "{!nc}cgi_ios_mine",
            "{!nc}cgi_multipkg",
            "{!nc}cgi_pasture_month_signin_day",
            "{!nc}cgi_pasture_month_signin_draw",
            "{!nc}cgi_pasture_month_signin_home",
            "{!nc}exchange",
            "{!nc}magicexchange",
            "{!nc}magicquery",
            "{!nc}query"
        ],
        "defaultRule": {
            "enable": false,
            "enable_activity": false,
            "app_farm_fourteenqiandao": true,
            "app_farm_fanligou": true,
            "app_farm_jingjichang_gift": true,
            "app_farm_kuanggonghecheng": true,
            "app_farm_libaotemai": true,
            "app_farm_passport_master": true,
            "app_farm_passport_master_final": true,
            "app_farm_passport_normal": true,
            "app_farm_passport_normal_final": true,
            "app_farm_qiriqiyuanli": true,
            "app_farm_update_gift": true,
            "app_farm_xinniankuanggong": true,
            "app_farm_xinniankuanggong_get": true,
            "app_farm_xinniankuanggong_time_get": true,
            "app_farm_xingjue": true,
            "app_farm_xingkongqiyuan": true,
            "app_farm_xingkongqiyuan_exchange": true,
            "app_farm_zhoulibao": true,
            "app_farm_bojinmine": true,
            "farm_jingzuanmijing_exchange": true,
            "app_farm_dafuweng": true,
            "app_farm_dafuweng_exchange": true,
            "app_farm_goldvein": true,
            "app_farm_jingding": true,
            "app_farm_newyear": true,
            "app_farm_xfshl": true,
            "app_farm_ydczfl": true,
            "app_farm_ydczfl_7000": true,
            "farm_buchanggift": true,
            "farm_buchanggift2": true,
            "farm_buyubuling": true,
            "farm_dengjilibao": true,
            "farm_fangtiandeng": true,
            "farm_fangtiandeng_exchange": true,
            "farm_fangyanhua": true,
            "farm_fangyanhua_exchange": true,
            "farm_fengshouhaoli": true,
            "farm_fengshouhaoli_exchange": true,
            "farm_huanlefudai": true,
            "farm_huanlefudai_exchange": true,
            "farm_huoyuelibao": true,
            "farm_jianglibuling": true,
            "farm_jingzuanyueka": true,
            "farm_lameixiang": true,
            "farm_lameixiang_exchange": true,
            "farm_motianlun": true,
            "farm_month_signin": true,
            "farm_passport_master": true,
            "farm_passport_master_final": true,
            "farm_passport_normal": true,
            "farm_passport_normal_final": true,
            "farm_shenbingxianshi": true,
            "farm_zhuanzhuanle": true,
            "farm_zhuanzhuanle_exchange": true,
            "farm_zhuanzhuanle_exchangeon20": true,
            "farm_showweijinjie": true,
            "farm_showweijinjie2": true,
            "farm_showweijinjie2_exchange": true,
            "farm_showweijinjie3": true,
            "farm_showweijinjie3_exchange": true,
            "farm_shouweipeiyang": true,
            "farm_tansuotaohuayuan": true,
            "farm_tansuotaohuayuan_exchange": true,
            "farm_tongnianjiyi": true,
            "farm_tongnianjiyi_exchange": true,
            "farm_vipdaygift": true,
            "farm_vipgift": true,
            "farm_weiduan_week_gift": true,
            "farm_xianhuangdianjiang": true,
            "farm_xianhuangdianjiang_bet": true,
            "farm_xianhuangdianjiang_exchange": true,
            "farm_xincunhongbao": true,
            "farm_xincunhongbao_exchange": true,
            "farm_xinxiangshicheng": true,
            "farm_xinxiangshicheng_exchange": true,
            "farm_yellow_gift": true,
            "farm_yuedulibao": true,
            "farm_zhaocaimao": true,
            "farm_zhoukouling": true,
            "farm_zhouyifanpai": true,
            "farm_sevenqiandao": true,
            "farm_friend": true,
            "farm_friend_no": true,
            "farm_jingzuanmijing": true,
            "farm_lingshi": true,
            "farm_muguang": true,
            "farm_muguang_exchange": true,
            "app_farm_partConversion": false,
            "app_farm_partConversion_exTime": "21:30",
            "app_farm_partConversion_order_xsmpy": "3,2,6,1,4,5",
            "app_farm_partConversion_order_gjsp": "1,4,2,3,5,6",
            "app_farm_partConversion_order_cjjj": "1,4,2,3,5,6",
            "app_farm_partConversion_tools_xsmpy": [
                "红色招聘券",
                "绿色招聘券",
                "小勇气瓶",
                "小生命瓶"
            ],
            "app_farm_partConversion_tools_gjsp": [
                "工具碎片",
                "钉子",
                "木板",
                "钉锤"
            ],
            "app_farm_partConversion_tools_cjjj": [
                "炼金石",
                "钛矿山碎片1级",
                "财宝山碎片",
                "赤晶结晶"
            ],
            "farm_spring": true,
            "farm_wuhuamixin": true,
            "farm_wuhuamixin_exchange": true,
            "farm_yanlingchouka": true,
            "farm_yanlingchouka_exchange": true,
            "farm_yanlingchouka_free": true,
            "farm_yanling": true,
            "app_farm_activitymineunearth": true,
            "app_farm_activitymineunearthChange": true,
            "app_farm_caibi": true,
            "app_farm_kaogushidai": true,
            "app_farm_tangguo": true,
            "kaikaile_enable": false,
            "kaikaile_method": "1,1",
            "kaikaile_open_count": "",
            "kaikaile_exchange_list": "",
            "kaikaile_ticket_target": "",
            "kaikaile_reserve_baoshi": "",
            "kaikaile_the_last_day": false,
            "pasture_baohuhuanjing": true,
            "pasture_baohuhuanjing_exchange": true,
            "pasture_bingxuediaoyu": true,
            "pasture_bingxuediaoyu_exchange": true,
            "pasture_buchanggift": true,
            "pasture_christmas_luck_gift": true,
            "pasture_christmas_luck_gift_exchange": true,
            "farm_hualingmijing": true,
            "pasture_biaoyanentrance": true,
            "pasture_huoyuelibao": true,
            "pasture_jinglingbaoku": true,
            "pasture_jinglingmibao": true,
            "pasture_jinglingmibao_exchange": true,
            "jing_ling_qi_yu_raffle": true,
            "pasture_jing_ling_qi_yu": true,
            "pasture_jing_ling_qi_yu_exchange": true,
            "pasture_jiugongge_signin": true,
            "pasture_jubaopeng": true,
            "pasture_kuoqindemoli": true,
            "pasture_kuoqindemoli_exchange": true,
            "pasture_kuanghuanli": true,
            "pasture_lian_huan": true,
            "pasture_liangpiaoyueka": true,
            "pasture_month_signin": true,
            "pasture_qiaoguanzi": true,
            "pasture_qinlaomuchangzhu": true,
            "pasture_quanefanli": true,
            "pasture_yuedu": true,
            "pasture_shenmitaoguan": true,
            "pasture_shenmitaoguan_exchange": true,
            "pasture_shouhuo_shiguang": true,
            "pasture_shouhuo_shiguang_exchange": false,
            "pasture_shouhuo_shiguang_list": "",
            "pasture_shouhuo_shiguang_lp": false,
            "pasture_springfestival": true,
            "pasture_springfestival_exchange": true,
            "pasture_superraceweek": true,
            "pasture_tianziweilie": true,
            "pasture_vipxingyunli": true,
            "pasture_vipdaygift": true,
            "pasture_vipgift": true,
            "pasture_weiduan_gift": true,
            "pasture_xincunhongbao": true,
            "pasture_xincunhongbao_exchange": true,
            "pasture_xingyunxiaohaixing": true,
            "pasture_xingyunxiaohaixing_exchange": true,
            "pasture_xingzuoxingyunzhu": true,
            "pasture_xingzuoxingyunzhu_exchange": true,
            "pasture_yellow_gift": true,
            "pasture_youyuanxunbao": true,
            "pasture_youyuanxunbao_exchange": true,
            "pasture_yulinglingzhu": true,
            "pasture_biaoyanyueka": true,
            "pasture_zhounianqingdian": true,
            "fsrm": {
                "enable": false,
                "auto_search": false,
                "agree_model": 0,
                "invite_qq_list": ""
            },
            "yylm": {
                "enable": false,
                "auto_jump": false,
                "auto_get": false,
                "auto_get_rank_gift": false,
                "agree_model": 0,
                "invite_qq_list": ""
            },
            "sjms": {
                "enable": false,
                "free": false,
                "cook": false,
                "cook_area": [],
                "map": false,
                "meishi": false,
                "xunzhang": false
            },
            "farm_backgift": true,
            "farm_muguang_gongde": true,
            "farm_muguang_dianji": true
        },
        "modules": [
            {
                "id": "mod_1",
                "name": "核心功能",
                "features": [
                    {
                        "id": "feat_1",
                        "name": "核心功能",
                        "desc": "农•活动（单版块插件）：农场/牧场/应用（矿山）限时活动共111个模块，每天一轮、失败每小时重试，各活动独立开关 · 涉及 44 个官方 CGI 接口",
                        "canonical": true,
                        "merged": [
                            "活动[戒]@2.7.1"
                        ],
                        "keys": [
                            {
                                "key": "enable",
                                "def": false,
                                "desc": "插件总开关，关闭则主循环退出"
                            },
                            {
                                "key": "enable_activity",
                                "def": false,
                                "desc": "活动大版块总开关（111个活动模块，与插件总开关同时打开才工作）"
                            },
                            {
                                "key": "app_farm_fourteenqiandao",
                                "def": true,
                                "desc": "农场·矿山返利购 (AppFarm30FanLiGou)"
                            },
                            {
                                "key": "app_farm_fanligou",
                                "def": true,
                                "desc": "农场·矿山竞技场礼包 (AppFarm30JingJiChangGift)"
                            },
                            {
                                "key": "app_farm_jingjichang_gift",
                                "def": true,
                                "desc": "农场·矿山矿工合成 (AppFarm30KuangGongHeCheng)"
                            },
                            {
                                "key": "app_farm_kuanggonghecheng",
                                "def": true,
                                "desc": "农场·矿山礼包特卖 (AppFarm30LiBaoTeMai)"
                            },
                            {
                                "key": "app_farm_libaotemai",
                                "def": true,
                                "desc": "农场·矿山通行证 (AppFarm30Passport)"
                            },
                            {
                                "key": "app_farm_passport_master",
                                "def": true,
                                "desc": "app_farm_passport_master"
                            },
                            {
                                "key": "app_farm_passport_master_final",
                                "def": true,
                                "desc": "app_farm_passport_master_final"
                            },
                            {
                                "key": "app_farm_passport_normal",
                                "def": true,
                                "desc": "app_farm_passport_normal"
                            },
                            {
                                "key": "app_farm_passport_normal_final",
                                "def": true,
                                "desc": "农场·矿山七日祈愿礼 (AppFarm30QiRiQiYuanLi)"
                            },
                            {
                                "key": "app_farm_qiriqiyuanli",
                                "def": true,
                                "desc": "农场·矿山更新礼包 (AppFarm30UpdateGift)"
                            },
                            {
                                "key": "app_farm_update_gift",
                                "def": true,
                                "desc": "农场·矿山新年矿工 (AppFarm30XinNianKuangGong)"
                            },
                            {
                                "key": "app_farm_xinniankuanggong",
                                "def": true,
                                "desc": "app_farm_xinniankuanggong"
                            },
                            {
                                "key": "app_farm_xinniankuanggong_get",
                                "def": true,
                                "desc": "app_farm_xinniankuanggong_get"
                            },
                            {
                                "key": "app_farm_xinniankuanggong_time_get",
                                "def": true,
                                "desc": "农场·矿山星爵 (AppFarm30XingJue)"
                            },
                            {
                                "key": "app_farm_xingjue",
                                "def": true,
                                "desc": "农场·矿山星空祈愿 (AppFarm30XingKongQiYuan)"
                            },
                            {
                                "key": "app_farm_xingkongqiyuan",
                                "def": true,
                                "desc": "app_farm_xingkongqiyuan"
                            },
                            {
                                "key": "app_farm_xingkongqiyuan_exchange",
                                "def": true,
                                "desc": "农场·矿山周礼包 (AppFarm30ZhouLiBao)"
                            },
                            {
                                "key": "app_farm_zhoulibao",
                                "def": true,
                                "desc": "农场·矿山隐秘的铂金矿洞 (AppFarmBoJinMine)"
                            },
                            {
                                "key": "app_farm_bojinmine",
                                "def": true,
                                "desc": "app_farm_bojinmine"
                            },
                            {
                                "key": "farm_jingzuanmijing_exchange",
                                "def": true,
                                "desc": "农场·矿山大富翁 (AppFarmDaFuWeng)"
                            },
                            {
                                "key": "app_farm_dafuweng",
                                "def": true,
                                "desc": "app_farm_dafuweng"
                            },
                            {
                                "key": "app_farm_dafuweng_exchange",
                                "def": true,
                                "desc": "农场·矿山黄金矿脉-全服积分礼 (AppFarmGoldVeinRank)"
                            },
                            {
                                "key": "app_farm_goldvein",
                                "def": true,
                                "desc": "农场·矿山金鼎精气大爆发 (AppFarmJingDing)"
                            },
                            {
                                "key": "app_farm_jingding",
                                "def": true,
                                "desc": "农场·矿山新年的一封信 (AppFarmNewYear)"
                            },
                            {
                                "key": "app_farm_newyear",
                                "def": true,
                                "desc": "农场·矿山消费星钻礼 (AppFarmXiaoFeiXIngZuanLi)"
                            },
                            {
                                "key": "app_farm_xfshl",
                                "def": true,
                                "desc": "农场·矿山星钻月度充值返利 (AppFarmYueDuChongZhiFanLi)"
                            },
                            {
                                "key": "app_farm_ydczfl",
                                "def": true,
                                "desc": "app_farm_ydczfl"
                            },
                            {
                                "key": "app_farm_ydczfl_7000",
                                "def": true,
                                "desc": "农场·农场全民礼包一 (Farm30BuChangGift)"
                            },
                            {
                                "key": "farm_buchanggift",
                                "def": true,
                                "desc": "农场·农场全民礼包二 (Farm30BuChangGift2)"
                            },
                            {
                                "key": "farm_buchanggift2",
                                "def": true,
                                "desc": "农场·农场捕鱼补领 (Farm30BuyuBuLing)"
                            },
                            {
                                "key": "farm_buyubuling",
                                "def": true,
                                "desc": "农场·农场等级礼包 (Farm30DengJiLiBao)"
                            },
                            {
                                "key": "farm_dengjilibao",
                                "def": true,
                                "desc": "农场·农场放天灯 (Farm30FangTianDeng)"
                            },
                            {
                                "key": "farm_fangtiandeng",
                                "def": true,
                                "desc": "farm_fangtiandeng"
                            },
                            {
                                "key": "farm_fangtiandeng_exchange",
                                "def": true,
                                "desc": "农场·农场放烟花 (Farm30FangYanHua)"
                            },
                            {
                                "key": "farm_fangyanhua",
                                "def": true,
                                "desc": "farm_fangyanhua"
                            },
                            {
                                "key": "farm_fangyanhua_exchange",
                                "def": true,
                                "desc": "农场·农场放烟花 (Farm30FengShouHaoLi)"
                            },
                            {
                                "key": "farm_fengshouhaoli",
                                "def": true,
                                "desc": "farm_fengshouhaoli"
                            },
                            {
                                "key": "farm_fengshouhaoli_exchange",
                                "def": true,
                                "desc": "农场·农场欢乐福袋 (Farm30HuanLeFuDai)"
                            },
                            {
                                "key": "farm_huanlefudai",
                                "def": true,
                                "desc": "farm_huanlefudai"
                            },
                            {
                                "key": "farm_huanlefudai_exchange",
                                "def": true,
                                "desc": "农场·农场活跃大礼包 (Farm30HuoYueLiBao)"
                            },
                            {
                                "key": "farm_huoyuelibao",
                                "def": true,
                                "desc": "农场·农场奖励补领 (Farm30JiangLiBuLing)"
                            },
                            {
                                "key": "farm_jianglibuling",
                                "def": true,
                                "desc": "农场·农场晶钻月卡 (Farm30JingZuanYueKa)"
                            },
                            {
                                "key": "farm_jingzuanyueka",
                                "def": true,
                                "desc": "农场·农场元旦腊梅香 (Farm30LaMeiXiang)"
                            },
                            {
                                "key": "farm_lameixiang",
                                "def": true,
                                "desc": "farm_lameixiang"
                            },
                            {
                                "key": "farm_lameixiang_exchange",
                                "def": true,
                                "desc": "农场·农场摩天轮 (Farm30MoTianLun)"
                            },
                            {
                                "key": "farm_motianlun",
                                "def": true,
                                "desc": "农场·农场月度签到 (Farm30MonthSignin)"
                            },
                            {
                                "key": "farm_month_signin",
                                "def": true,
                                "desc": "农场·农场通行证 (Farm30Passport)"
                            },
                            {
                                "key": "farm_passport_master",
                                "def": true,
                                "desc": "farm_passport_master"
                            },
                            {
                                "key": "farm_passport_master_final",
                                "def": true,
                                "desc": "farm_passport_master_final"
                            },
                            {
                                "key": "farm_passport_normal",
                                "def": true,
                                "desc": "farm_passport_normal"
                            },
                            {
                                "key": "farm_passport_normal_final",
                                "def": true,
                                "desc": "农场·农场神兵现世 (Farm30ShenBingXianShi)"
                            },
                            {
                                "key": "farm_shenbingxianshi",
                                "def": true,
                                "desc": "农场·农场深海转转乐 (Farm30ShenHaiZhuanZhuanLe)"
                            },
                            {
                                "key": "farm_zhuanzhuanle",
                                "def": true,
                                "desc": "farm_zhuanzhuanle"
                            },
                            {
                                "key": "farm_zhuanzhuanle_exchange",
                                "def": true,
                                "desc": "farm_zhuanzhuanle_exchange"
                            },
                            {
                                "key": "farm_zhuanzhuanle_exchangeon20",
                                "def": true,
                                "desc": "农场·农场守卫进阶一 (Farm30ShouWeiJinJie)"
                            },
                            {
                                "key": "farm_showweijinjie",
                                "def": true,
                                "desc": "农场·农场守卫进阶二 (Farm30ShouWeiJinJie2)"
                            },
                            {
                                "key": "farm_showweijinjie2",
                                "def": true,
                                "desc": "farm_showweijinjie2"
                            },
                            {
                                "key": "farm_showweijinjie2_exchange",
                                "def": true,
                                "desc": "农场·农场山海洪荒 (Farm30ShouWeiJinJie3)"
                            },
                            {
                                "key": "farm_showweijinjie3",
                                "def": true,
                                "desc": "farm_showweijinjie3"
                            },
                            {
                                "key": "farm_showweijinjie3_exchange",
                                "def": true,
                                "desc": "农场·农场守卫培养 (Farm30ShouWeiPeiYang)"
                            },
                            {
                                "key": "farm_shouweipeiyang",
                                "def": true,
                                "desc": "农场·农场探索桃花源 (Farm30TanSuoTaoHuaYuan)"
                            },
                            {
                                "key": "farm_tansuotaohuayuan",
                                "def": true,
                                "desc": "farm_tansuotaohuayuan"
                            },
                            {
                                "key": "farm_tansuotaohuayuan_exchange",
                                "def": true,
                                "desc": "农场·农场童年记忆 (Farm30TongNianJiYi)"
                            },
                            {
                                "key": "farm_tongnianjiyi",
                                "def": true,
                                "desc": "farm_tongnianjiyi"
                            },
                            {
                                "key": "farm_tongnianjiyi_exchange",
                                "def": true,
                                "desc": "农场·农场VIP每日礼包 (Farm30VipDayGift)"
                            },
                            {
                                "key": "farm_vipdaygift",
                                "def": true,
                                "desc": "农场·农场VIP礼包 (Farm30VipGift)"
                            },
                            {
                                "key": "farm_vipgift",
                                "def": true,
                                "desc": "农场·农场新微端礼包 (Farm30WeiDuanGift)"
                            },
                            {
                                "key": "farm_weiduan_week_gift",
                                "def": true,
                                "desc": "农场·农场仙皇点将 (Farm30XianHuangDianJiang)"
                            },
                            {
                                "key": "farm_xianhuangdianjiang",
                                "def": true,
                                "desc": "farm_xianhuangdianjiang"
                            },
                            {
                                "key": "farm_xianhuangdianjiang_bet",
                                "def": true,
                                "desc": "farm_xianhuangdianjiang_bet"
                            },
                            {
                                "key": "farm_xianhuangdianjiang_exchange",
                                "def": true,
                                "desc": "农场·农场新春红包 (Farm30XinCunHongBao)"
                            },
                            {
                                "key": "farm_xincunhongbao",
                                "def": true,
                                "desc": "farm_xincunhongbao"
                            },
                            {
                                "key": "farm_xincunhongbao_exchange",
                                "def": true,
                                "desc": "农场·农场新想饰成 (Farm30XinXiangShiCheng)"
                            },
                            {
                                "key": "farm_xinxiangshicheng",
                                "def": true,
                                "desc": "farm_xinxiangshicheng"
                            },
                            {
                                "key": "farm_xinxiangshicheng_exchange",
                                "def": true,
                                "desc": "农场·农场黄钻礼包 (Farm30YellowGift)"
                            },
                            {
                                "key": "farm_yellow_gift",
                                "def": true,
                                "desc": "农场·农场月度礼包 (Farm30YueDuLiBao)"
                            },
                            {
                                "key": "farm_yuedulibao",
                                "def": true,
                                "desc": "农场·农场招财猫 (Farm30ZhaoCaiMao)"
                            },
                            {
                                "key": "farm_zhaocaimao",
                                "def": true,
                                "desc": "农场·周口令 (Farm30ZhouKouLing)"
                            },
                            {
                                "key": "farm_zhoukouling",
                                "def": true,
                                "desc": "农场·农场周一翻牌 (Farm30ZhouYiFanPai)"
                            },
                            {
                                "key": "farm_zhouyifanpai",
                                "def": true,
                                "desc": "农场·农场七日签到 (Farm7QianDao)"
                            },
                            {
                                "key": "farm_sevenqiandao",
                                "def": true,
                                "desc": "农场·农场唤友重聚 (FarmFriend)"
                            },
                            {
                                "key": "farm_friend",
                                "def": true,
                                "desc": "farm_friend"
                            },
                            {
                                "key": "farm_friend_no",
                                "def": true,
                                "desc": "农场·农场晶池聚韵 (FarmJingZuanMiJing)"
                            },
                            {
                                "key": "farm_jingzuanmijing",
                                "def": true,
                                "desc": "农场·农场喜迎周年 (FarmLingShi)"
                            },
                            {
                                "key": "farm_lingshi",
                                "def": true,
                                "desc": "农场·农场暮光传记 (FarmMuGuang)"
                            },
                            {
                                "key": "farm_muguang",
                                "def": true,
                                "desc": "farm_muguang"
                            },
                            {
                                "key": "farm_muguang_exchange",
                                "def": true,
                                "desc": "农场·矿山工具转换器 (FarmPartConversion)"
                            },
                            {
                                "key": "app_farm_partConversion",
                                "def": false,
                                "desc": "app_farm_partConversion"
                            },
                            {
                                "key": "app_farm_partConversion_exTime",
                                "def": "21:30",
                                "desc": "app_farm_partConversion_exTime"
                            },
                            {
                                "key": "app_farm_partConversion_order_xsmpy",
                                "def": "3,2,6,1,4,5",
                                "desc": "app_farm_partConversion_order_xsmpy"
                            },
                            {
                                "key": "app_farm_partConversion_order_gjsp",
                                "def": "1,4,2,3,5,6",
                                "desc": "app_farm_partConversion_order_gjsp"
                            },
                            {
                                "key": "app_farm_partConversion_order_cjjj",
                                "def": "1,4,2,3,5,6",
                                "desc": "app_farm_partConversion_order_cjjj"
                            },
                            {
                                "key": "app_farm_partConversion_tools_xsmpy",
                                "def": [
                                    "红色招聘券",
                                    "绿色招聘券",
                                    "小勇气瓶",
                                    "小生命瓶"
                                ],
                                "desc": "app_farm_partConversion_tools_xsmpy"
                            },
                            {
                                "key": "app_farm_partConversion_tools_gjsp",
                                "def": [
                                    "工具碎片",
                                    "钉子",
                                    "木板",
                                    "钉锤"
                                ],
                                "desc": "app_farm_partConversion_tools_gjsp"
                            },
                            {
                                "key": "app_farm_partConversion_tools_cjjj",
                                "def": [
                                    "炼金石",
                                    "钛矿山碎片1级",
                                    "财宝山碎片",
                                    "赤晶结晶"
                                ],
                                "desc": "app_farm_partConversion_tools_cjjj"
                            },
                            {
                                "key": "farm_spring",
                                "def": true,
                                "desc": "农场·农场物华弥新 (FarmWuHuaMiXin)"
                            },
                            {
                                "key": "farm_wuhuamixin",
                                "def": true,
                                "desc": "farm_wuhuamixin"
                            },
                            {
                                "key": "farm_wuhuamixin_exchange",
                                "def": true,
                                "desc": "农场·农场言灵抽卡 (FarmYanLingChouKa)"
                            },
                            {
                                "key": "farm_yanlingchouka",
                                "def": true,
                                "desc": "farm_yanlingchouka"
                            },
                            {
                                "key": "farm_yanlingchouka_exchange",
                                "def": true,
                                "desc": "farm_yanlingchouka_exchange"
                            },
                            {
                                "key": "farm_yanlingchouka_free",
                                "def": true,
                                "desc": "农场·农场言灵签到 (FarmYanLingSign)"
                            },
                            {
                                "key": "farm_yanling",
                                "def": true,
                                "desc": "农场·矿山限时分享礼 (MineActivitymineunearth)"
                            },
                            {
                                "key": "app_farm_activitymineunearth",
                                "def": true,
                                "desc": "app_farm_activitymineunearth"
                            },
                            {
                                "key": "app_farm_activitymineunearthChange",
                                "def": true,
                                "desc": "农场·矿山幸运彩币 (MineCaiBi)"
                            },
                            {
                                "key": "app_farm_caibi",
                                "def": true,
                                "desc": "农场·矿山考古时代 (MineKaoGuShiDai)"
                            },
                            {
                                "key": "app_farm_kaogushidai",
                                "def": true,
                                "desc": "农场·矿山矿工糖果 (MineTangGuo)"
                            },
                            {
                                "key": "app_farm_tangguo",
                                "def": true,
                                "desc": "农场·矿山宝石抽奖 (MineBaoShiChouJiang)"
                            },
                            {
                                "key": "kaikaile_enable",
                                "def": false,
                                "desc": "开启抽奖（活动 activitygemgamble）"
                            },
                            {
                                "key": "kaikaile_method",
                                "def": "1,1",
                                "desc": "kaikaile_method"
                            },
                            {
                                "key": "kaikaile_open_count",
                                "def": "",
                                "desc": "目标总抽数（空=不抽）"
                            },
                            {
                                "key": "kaikaile_exchange_list",
                                "def": "",
                                "desc": "兑换奖品序号1-6，逗号分隔（1~5=15券/次限5次，6=10券/次不限）"
                            },
                            {
                                "key": "kaikaile_ticket_target",
                                "def": "",
                                "desc": "奖券达到该数量停止抽奖（0/空=不启用）"
                            },
                            {
                                "key": "kaikaile_reserve_baoshi",
                                "def": "",
                                "desc": "保留宝石下限（低于即停，0/空=不保留）"
                            },
                            {
                                "key": "kaikaile_the_last_day",
                                "def": false,
                                "desc": "仅活动最后一天兑换奖券"
                            },
                            {
                                "key": "pasture_baohuhuanjing",
                                "def": true,
                                "desc": "pasture_baohuhuanjing"
                            },
                            {
                                "key": "pasture_baohuhuanjing_exchange",
                                "def": true,
                                "desc": "牧场·牧场冰雪钓鱼 (PastureBingXueDiaoYu)"
                            },
                            {
                                "key": "pasture_bingxuediaoyu",
                                "def": true,
                                "desc": "pasture_bingxuediaoyu"
                            },
                            {
                                "key": "pasture_bingxuediaoyu_exchange",
                                "def": true,
                                "desc": "牧场·牧场全民礼包 (PastureBuChangGift)"
                            },
                            {
                                "key": "pasture_buchanggift",
                                "def": true,
                                "desc": "牧场·冰雪好运礼 (PastureChristmasLuckGift)"
                            },
                            {
                                "key": "pasture_christmas_luck_gift",
                                "def": true,
                                "desc": "pasture_christmas_luck_gift"
                            },
                            {
                                "key": "pasture_christmas_luck_gift_exchange",
                                "def": true,
                                "desc": "农场·牧场花灵秘境 (PastureHuaLingMiJing)"
                            },
                            {
                                "key": "farm_hualingmijing",
                                "def": true,
                                "desc": "牧场·牧场欢乐表演季 (PastureHuanLeBiaoYanJi)"
                            },
                            {
                                "key": "pasture_biaoyanentrance",
                                "def": true,
                                "desc": "牧场·牧场活跃大礼包 (PastureHuoYueLiBao)"
                            },
                            {
                                "key": "pasture_huoyuelibao",
                                "def": true,
                                "desc": "牧场·牧场精灵宝库 (PastureJingLingBaoKu)"
                            },
                            {
                                "key": "pasture_jinglingbaoku",
                                "def": true,
                                "desc": "牧场·牧场精灵秘宝 (PastureJingLingMiBao)"
                            },
                            {
                                "key": "pasture_jinglingmibao",
                                "def": true,
                                "desc": "pasture_jinglingmibao"
                            },
                            {
                                "key": "pasture_jinglingmibao_exchange",
                                "def": true,
                                "desc": "牧场·牧场精灵奇遇 (PastureJingLingQiYu)"
                            },
                            {
                                "key": "jing_ling_qi_yu_raffle",
                                "def": true,
                                "desc": "jing_ling_qi_yu_raffle"
                            },
                            {
                                "key": "pasture_jing_ling_qi_yu",
                                "def": true,
                                "desc": "pasture_jing_ling_qi_yu"
                            },
                            {
                                "key": "pasture_jing_ling_qi_yu_exchange",
                                "def": true,
                                "desc": "牧场·牧场幸运九宫格 (PastureJiuGongGe)"
                            },
                            {
                                "key": "pasture_jiugongge_signin",
                                "def": true,
                                "desc": "牧场·牧场聚宝盆 (PastureJuBaoPeng)"
                            },
                            {
                                "key": "pasture_jubaopeng",
                                "def": true,
                                "desc": "牧场·牧场口琴的魔力 (PastureKouQinDeMoLi)"
                            },
                            {
                                "key": "pasture_kuoqindemoli",
                                "def": true,
                                "desc": "pasture_kuoqindemoli"
                            },
                            {
                                "key": "pasture_kuoqindemoli_exchange",
                                "def": true,
                                "desc": "牧场·牧场狂欢礼 (PastureKuangHuanLi)"
                            },
                            {
                                "key": "pasture_kuanghuanli",
                                "def": true,
                                "desc": "牧场·牧场精灵联欢 (PastureLianHuan)"
                            },
                            {
                                "key": "pasture_lian_huan",
                                "def": true,
                                "desc": "牧场·牧场粮票月卡 (PastureLiangPiaoYueKa)"
                            },
                            {
                                "key": "pasture_liangpiaoyueka",
                                "def": true,
                                "desc": "牧场·牧场签到 (PastureMonthSignin)"
                            },
                            {
                                "key": "pasture_month_signin",
                                "def": true,
                                "desc": "牧场·牧场敲罐子 (PastureQiaoGuanZi)"
                            },
                            {
                                "key": "pasture_qiaoguanzi",
                                "def": true,
                                "desc": "牧场·牧场风云录 (PastureQinLaoMuChangZhu)"
                            },
                            {
                                "key": "pasture_qinlaomuchangzhu",
                                "def": true,
                                "desc": "牧场·牧场全额返利购 (PastureQuanEFanLi)"
                            },
                            {
                                "key": "pasture_quanefanli",
                                "def": true,
                                "desc": "牧场·牧场SS精灵 (PastureSSJingLing)"
                            },
                            {
                                "key": "pasture_yuedu",
                                "def": true,
                                "desc": "牧场·牧场神秘的陶罐 (PastureShenMiDeTaoGuan)"
                            },
                            {
                                "key": "pasture_shenmitaoguan",
                                "def": true,
                                "desc": "pasture_shenmitaoguan"
                            },
                            {
                                "key": "pasture_shenmitaoguan_exchange",
                                "def": true,
                                "desc": "牧场·牧场收获时光 (PastureShouHuoShiGuang)"
                            },
                            {
                                "key": "pasture_shouhuo_shiguang",
                                "def": true,
                                "desc": "pasture_shouhuo_shiguang"
                            },
                            {
                                "key": "pasture_shouhuo_shiguang_exchange",
                                "def": false,
                                "desc": "pasture_shouhuo_shiguang_exchange"
                            },
                            {
                                "key": "pasture_shouhuo_shiguang_list",
                                "def": "",
                                "desc": "pasture_shouhuo_shiguang_list"
                            },
                            {
                                "key": "pasture_shouhuo_shiguang_lp",
                                "def": false,
                                "desc": "牧场·牧场新春活动 (PastureSpringFestival)"
                            },
                            {
                                "key": "pasture_springfestival",
                                "def": true,
                                "desc": "pasture_springfestival"
                            },
                            {
                                "key": "pasture_springfestival_exchange",
                                "def": true,
                                "desc": "牧场·牧场超级比赛周 (PastureSuperRaceWeek)"
                            },
                            {
                                "key": "pasture_superraceweek",
                                "def": true,
                                "desc": "牧场·牧场天子围猎 (PastureTianZiWeiLie)"
                            },
                            {
                                "key": "pasture_tianziweilie",
                                "def": true,
                                "desc": "牧场·牧场VIP幸运礼 (PastureVIPXingYunLi)"
                            },
                            {
                                "key": "pasture_vipxingyunli",
                                "def": true,
                                "desc": "牧场·牧场每日VIP礼包 (PastureVipDayGift)"
                            },
                            {
                                "key": "pasture_vipdaygift",
                                "def": true,
                                "desc": "牧场·牧场VIP礼包 (PastureVipGift)"
                            },
                            {
                                "key": "pasture_vipgift",
                                "def": true,
                                "desc": "牧场·牧场微端礼包 (PastureWeiDuanGift)"
                            },
                            {
                                "key": "pasture_weiduan_gift",
                                "def": true,
                                "desc": "牧场·牧场集福送好礼 (PastureXinCunHongBao)"
                            },
                            {
                                "key": "pasture_xincunhongbao",
                                "def": true,
                                "desc": "pasture_xincunhongbao"
                            },
                            {
                                "key": "pasture_xincunhongbao_exchange",
                                "def": true,
                                "desc": "牧场·牧场幸运小海星 (PastureXingYunXiaoHaiXing)"
                            },
                            {
                                "key": "pasture_xingyunxiaohaixing",
                                "def": true,
                                "desc": "pasture_xingyunxiaohaixing"
                            },
                            {
                                "key": "pasture_xingyunxiaohaixing_exchange",
                                "def": true,
                                "desc": "牧场·牧场星座幸运珠 (PastureXingZuoXingYunZhu)"
                            },
                            {
                                "key": "pasture_xingzuoxingyunzhu",
                                "def": true,
                                "desc": "pasture_xingzuoxingyunzhu"
                            },
                            {
                                "key": "pasture_xingzuoxingyunzhu_exchange",
                                "def": true,
                                "desc": "牧场·牧场黄钻礼包 (PastureYellowGift)"
                            },
                            {
                                "key": "pasture_yellow_gift",
                                "def": true,
                                "desc": "牧场·牧场游园寻宝 (PastureYouYuanXunBao)"
                            },
                            {
                                "key": "pasture_youyuanxunbao",
                                "def": true,
                                "desc": "pasture_youyuanxunbao"
                            },
                            {
                                "key": "pasture_youyuanxunbao_exchange",
                                "def": true,
                                "desc": "牧场·牧场御灵领主 (PastureYuLinLingZhu)"
                            },
                            {
                                "key": "pasture_yulinglingzhu",
                                "def": true,
                                "desc": "牧场·牧场表演体力月卡 (PastureYueKa)"
                            },
                            {
                                "key": "pasture_biaoyanyueka",
                                "def": true,
                                "desc": "牧场·牧场周年庆典 (PastureZhouNianQingDian)"
                            },
                            {
                                "key": "pasture_zhounianqingdian",
                                "def": true,
                                "desc": "pasture_zhounianqingdian"
                            },
                            {
                                "key": "fsrm",
                                "def": {
                                    "enable": false,
                                    "auto_search": false,
                                    "agree_model": 0,
                                    "invite_qq_list": ""
                                },
                                "desc": "浮生若梦（每天早上10点后开始自动处理）"
                            },
                            {
                                "key": "yylm",
                                "def": {
                                    "enable": false,
                                    "auto_jump": false,
                                    "auto_get": false,
                                    "auto_get_rank_gift": false,
                                    "agree_model": 0,
                                    "invite_qq_list": ""
                                },
                                "desc": "鱼跃龙门（每天早上10点后开始自动处理）"
                            },
                            {
                                "key": "sjms",
                                "def": {
                                    "enable": false,
                                    "free": false,
                                    "cook": false,
                                    "cook_area": [],
                                    "map": false,
                                    "meishi": false,
                                    "xunzhang": false
                                },
                                "desc": "舌尖美食（活动最后一天20点后随缘提交刷新，有更高要求请提前手动）"
                            },
                            {
                                "key": "farm_backgift",
                                "def": true,
                                "desc": "感恩回馈 (FarmBackGift)"
                            },
                            {
                                "key": "farm_muguang_gongde",
                                "def": true,
                                "desc": "农场暮光传记-功德商店最后一天20点后兑换（消耗草还丹）"
                            },
                            {
                                "key": "farm_muguang_dianji",
                                "def": true,
                                "desc": "农场暮光传记-神仙典籍图鉴解锁"
                            },
                            {
                                "key": "acDrawer",
                                "def": false,
                                "desc": "acDrawer"
                            },
                            {
                                "key": "acOnlyActive",
                                "def": false,
                                "desc": "只看进行中"
                            },
                            {
                                "key": "acSearch",
                                "def": false,
                                "desc": "acSearch"
                            },
                            {
                                "key": "acSource",
                                "def": false,
                                "desc": "acSource"
                            },
                            {
                                "key": "actSearch",
                                "def": false,
                                "desc": "actSearch"
                            },
                            {
                                "key": "actTypeFilter",
                                "def": false,
                                "desc": "actTypeFilter"
                            },
                            {
                                "key": "ptcOrderVis",
                                "def": false,
                                "desc": "ptcOrderVis"
                            },
                            {
                                "key": "ptcToolVis",
                                "def": false,
                                "desc": "ptcToolVis"
                            },
                            {
                                "key": "shark.rule.app_farm_partConversion",
                                "def": false,
                                "desc": "shark.rule.app_farm_partConversion"
                            },
                            {
                                "key": "shark.rule.app_farm_partConversion_exTime",
                                "def": "21:30",
                                "desc": "shark.rule.app_farm_partConversion_exTime"
                            },
                            {
                                "key": "shark.rule.enable_activity",
                                "def": false,
                                "desc": "shark.rule.enable_activity"
                            },
                            {
                                "key": "shark.rule.fsrm.agree_model",
                                "def": false,
                                "desc": "shark.rule.fsrm.agree_model"
                            },
                            {
                                "key": "shark.rule.fsrm.auto_search",
                                "def": false,
                                "desc": "shark.rule.fsrm.auto_search"
                            },
                            {
                                "key": "shark.rule.fsrm.enable",
                                "def": false,
                                "desc": "shark.rule.fsrm.enable"
                            },
                            {
                                "key": "shark.rule.fsrm.invite_qq_list",
                                "def": false,
                                "desc": "shark.rule.fsrm.invite_qq_list"
                            },
                            {
                                "key": "shark.rule.kaikaile_enable",
                                "def": false,
                                "desc": "shark.rule.kaikaile_enable"
                            },
                            {
                                "key": "shark.rule.kaikaile_exchange_list",
                                "def": "",
                                "desc": "shark.rule.kaikaile_exchange_list"
                            },
                            {
                                "key": "shark.rule.kaikaile_method",
                                "def": "1,1",
                                "desc": "shark.rule.kaikaile_method"
                            },
                            {
                                "key": "shark.rule.kaikaile_open_count",
                                "def": "",
                                "desc": "shark.rule.kaikaile_open_count"
                            },
                            {
                                "key": "shark.rule.kaikaile_reserve_baoshi",
                                "def": "",
                                "desc": "shark.rule.kaikaile_reserve_baoshi"
                            },
                            {
                                "key": "shark.rule.kaikaile_the_last_day",
                                "def": false,
                                "desc": "shark.rule.kaikaile_the_last_day"
                            },
                            {
                                "key": "shark.rule.kaikaile_ticket_target",
                                "def": "",
                                "desc": "shark.rule.kaikaile_ticket_target"
                            },
                            {
                                "key": "shark.rule.sjms.cook",
                                "def": false,
                                "desc": "shark.rule.sjms.cook"
                            },
                            {
                                "key": "shark.rule.sjms.enable",
                                "def": false,
                                "desc": "shark.rule.sjms.enable"
                            },
                            {
                                "key": "shark.rule.sjms.free",
                                "def": false,
                                "desc": "shark.rule.sjms.free"
                            },
                            {
                                "key": "shark.rule.sjms.map",
                                "def": false,
                                "desc": "shark.rule.sjms.map"
                            },
                            {
                                "key": "shark.rule.sjms.meishi",
                                "def": false,
                                "desc": "shark.rule.sjms.meishi"
                            },
                            {
                                "key": "shark.rule.sjms.xunzhang",
                                "def": false,
                                "desc": "shark.rule.sjms.xunzhang"
                            },
                            {
                                "key": "shark.rule.yylm.agree_model",
                                "def": false,
                                "desc": "shark.rule.yylm.agree_model"
                            },
                            {
                                "key": "shark.rule.yylm.auto_get",
                                "def": false,
                                "desc": "shark.rule.yylm.auto_get"
                            },
                            {
                                "key": "shark.rule.yylm.auto_get_rank_gift",
                                "def": false,
                                "desc": "shark.rule.yylm.auto_get_rank_gift"
                            },
                            {
                                "key": "shark.rule.yylm.auto_jump",
                                "def": false,
                                "desc": "shark.rule.yylm.auto_jump"
                            },
                            {
                                "key": "shark.rule.yylm.enable",
                                "def": false,
                                "desc": "shark.rule.yylm.enable"
                            },
                            {
                                "key": "shark.rule.yylm.invite_qq_list",
                                "def": false,
                                "desc": "shark.rule.yylm.invite_qq_list"
                            }
                        ]
                    }
                ]
            }
        ],
        "dedupNotes": "111 个农场/牧场/矿山限时活动合集详细版，吸收「活动[戒]」通用活动项"
    },
    {
        "id": "农场仓库作物果实锁定_解锁_朝暮夕阳_5_0",
        "plugin": "农场仓库作物果实锁定、解锁",
        "dir": "农场仓库作物果实锁定、解锁[朝暮夕阳]@5.0",
        "author": "朝暮夕阳",
        "version": "5.0",
        "domain": "farm",
        "description": "农场仓库作物果实锁定、解锁。此插件正处于测试中，介意者请勿使用",
        "restart": "random&newday",
        "order": 0,
        "spz": "农场仓库作物果实锁定、解锁[朝暮夕阳]@5.0.spz",
        "sha256": "e7756b17ff703e203ea18b31960f2209e71ec30df19f008b70c4f69668534665",
        "cgiEndpoints": [
            "{!ncf}cgi_farm_set_lock",
            "{!ncf}cgi_fish_rep_lock",
            "{!ncf}cgi_fish_user_rep",
            "{!nc}cgi_farm_getusercrop",
            "{!nc}cgi_farm_seedhb"
        ],
        "defaultRule": {},
        "modules": [
            {
                "id": "mod_1",
                "name": "核心功能",
                "features": [
                    {
                        "id": "feat_1",
                        "name": "核心功能",
                        "desc": "农场仓库作物果实锁定、解锁[朝暮夕阳]@5.0 · 涉及 5 个官方 CGI 接口",
                        "canonical": true,
                        "merged": [],
                        "keys": [
                            {
                                "key": "shark.rule.isLock1",
                                "def": false,
                                "desc": "shark.rule.isLock1"
                            },
                            {
                                "key": "shark.rule.isLock2",
                                "def": false,
                                "desc": "shark.rule.isLock2"
                            },
                            {
                                "key": "shark.rule.isLock3",
                                "def": false,
                                "desc": "shark.rule.isLock3"
                            },
                            {
                                "key": "shark.rule.isLock4",
                                "def": false,
                                "desc": "shark.rule.isLock4"
                            },
                            {
                                "key": "shark.rule.isLock5",
                                "def": false,
                                "desc": "shark.rule.isLock5"
                            },
                            {
                                "key": "shark.rule.isLock6",
                                "def": false,
                                "desc": "shark.rule.isLock6"
                            },
                            {
                                "key": "shark.rule.isLock7",
                                "def": false,
                                "desc": "shark.rule.isLock7"
                            },
                            {
                                "key": "shark.rule.isLock8",
                                "def": false,
                                "desc": "shark.rule.isLock8"
                            },
                            {
                                "key": "shark.rule.isLock9",
                                "def": false,
                                "desc": "shark.rule.isLock9"
                            }
                        ]
                    }
                ]
            }
        ],
        "dedupNotes": ""
    },
    {
        "id": "农场助手_毛巴马_0_7_5",
        "plugin": "农场助手",
        "dir": "农场助手[毛巴马]@0.7.5",
        "author": "毛巴马",
        "version": "0.7.5",
        "domain": "farm",
        "description": "",
        "restart": "random",
        "order": 0,
        "spz": "农场助手[毛巴马]@0.7.5.spz",
        "sha256": "22bf02516a282f0f9f0fddaf694744b6146beaf19009d9d64a4980bb32379be9",
        "cgiEndpoints": [
            "{!ncf}cgi_farm_buy_tools",
            "{!ncf}cgi_farm_buyseed",
            "{!ncf}cgi_farm_gettools",
            "{!ncf}cgi_farm_getuserseed",
            "{!ncf}cgi_farm_reclaim",
            "{!ncf}cgi_farm_reclaimpay",
            "{!ncf}cgi_farm_set_lock",
            "{!ncf}cgi_farm_tool_vip",
            "{!ncf}cgi_farm_upgrade",
            "{!ncf}cgi_farm_upgrade_black",
            "{!ncf}cgi_farm_upgrade_gold_land",
            "{!ncf}cgi_farm_upgrade_lan",
            "{!ncf}cgi_farm_upgrade_newblack",
            "{!ncf}cgi_farm_upgrade_zi",
            "{!nc}cgi_farm_friend",
            "{!nc}cgi_farm_getFriendList",
            "{!nc}cgi_farm_get_virtualtools",
            "{!nc}cgi_farm_getstatus_filter",
            "{!nc}cgi_farm_getusercrop",
            "{!nc}cgi_farm_index",
            "{!nc}cgi_farm_judge_score_draw",
            "{!nc}cgi_farm_judge_score_index",
            "{!nc}cgi_farm_money_coupon_change",
            "{!nc}cgi_farm_opt",
            "{!nc}cgi_farm_plant",
            "{!nc}cgi_farm_qzuan_query",
            "{!nc}cgi_farm_sale",
            "{!nc}cgi_farm_seedhb",
            "{!nc}cgi_farm_steal_v2",
            "{!nc}cgi_farm_sx_dedicate",
            "{!nc}cgi_farm_sx_dedicate_list",
            "{!nc}cgi_farm_sx_get_money",
            "{!nc}cgi_farm_sx_list",
            "{!nc}cgi_farm_sx_ref",
            "{!nc}cgi_farm_time_space",
            "{!nc}cgi_farm_virtualtool_exchange",
            "{!nc}cgi_vip_land",
            "{!nc}exchange",
            "{!nc}query"
        ],
        "defaultRule": {
            "version": "0.7.5",
            "money_coupon_change": "",
            "keep_health": false,
            "seed_lock": "",
            "fruit_lock": "",
            "fruit_sale": "",
            "reclaim_upgrade_land": [],
            "harvest_delay": 0,
            "harvest_refuse": false,
            "scarify_refuse": false,
            "glove_use_plan": [],
            "farm_use_bronzeglove": false,
            "farm_use_goldglove": false,
            "farm_fertilize": [],
            "farm_preharvest_fertilize": [],
            "farm_plant": [],
            "farm_buy_seed": false,
            "farm_judge_score": false,
            "farm_yingyangye_task": false,
            "farm_yingyangye_freebuy": false,
            "vip_buy_fertilizer": false,
            "coupon_buy_fertilizer": 0,
            "farm_exp_mode": "off",
            "farm_enable": true,
            "friend_farm_enable": false,
            "friend_farm_scan_modes": [],
            "friend_farm_friends": "",
            "friend_farm_interval": 1800,
            "friend_farm_show_all": false,
            "garden_enable": true,
            "garden_lands": [
                1,
                2,
                3,
                4,
                5,
                6,
                7,
                8,
                9,
                10
            ],
            "garden_old_lands": [],
            "garden_left_day_use_time_tool": 1,
            "garden_use_time_tool_until_ml": 500,
            "garden_auto_calculate": true,
            "garden_max_count": 50,
            "garden_use_land_tool": true,
            "garden_land_tool_id": -1,
            "garden_use_speed_tool": false,
            "garden_use_leaf_tool": true,
            "garden_use_cd_tool": false,
            "garden_leaf_tool_id": 24,
            "garden_auto_show": false,
            "garden_auto_sale": true,
            "garden_save_amount": 0,
            "garden_sale_max_ml": 500,
            "garden_auto_upgrade": true,
            "garden_upgrade_level_max": 100,
            "garden_save_vcoin_amount": 140000,
            "garden_debug": false,
            "vip_plant": [],
            "vip_fertilize": [],
            "vip_preharvest_fertilize": [],
            "jieqi_enable": false,
            "seed_daily": false,
            "score_reward": false,
            "steal_seed": false,
            "steal_way": 1,
            "steal_fallback_hour": 22,
            "steal_list": {
                "seed1": 0,
                "seed2": 0,
                "seed3": 0,
                "seed4": 0
            },
            "steal_friend": "",
            "tool_exchange": [],
            "tool_exchange_when": "1",
            "skill_upgrade": [],
            "weekset": {
                "week1": {
                    "score_limit": 0,
                    "special_order": "",
                    "normal_order": "",
                    "order_submit_limit": "",
                    "order_abandon_when": "",
                    "steal_way": 1,
                    "steal_list": {
                        "seed1": 0,
                        "seed2": 0,
                        "seed3": 0,
                        "seed4": 0
                    }
                },
                "week2": {
                    "score_limit": 0,
                    "special_order": "",
                    "normal_order": "",
                    "order_submit_limit": "",
                    "order_abandon_when": "",
                    "steal_way": 1,
                    "steal_list": {
                        "seed1": 0,
                        "seed2": 0,
                        "seed3": 0,
                        "seed4": 0
                    }
                },
                "week3": {
                    "score_limit": 0,
                    "special_order": "",
                    "normal_order": "",
                    "order_submit_limit": "",
                    "order_abandon_when": "",
                    "steal_way": 1,
                    "steal_list": {
                        "seed1": 0,
                        "seed2": 0,
                        "seed3": 0,
                        "seed4": 0
                    }
                },
                "week4": {
                    "score_limit": 0,
                    "special_order": "",
                    "normal_order": "",
                    "order_submit_limit": "",
                    "order_abandon_when": "",
                    "steal_way": 1,
                    "steal_list": {
                        "seed1": 0,
                        "seed2": 0,
                        "seed3": 0,
                        "seed4": 0
                    }
                }
            },
            "xiaoxian_enable": false,
            "xiaoxian_modules": [],
            "xiaoxian_dedicate": [],
            "xiaoxian_add_friends": [],
            "xiaoxian_delete_friend": false,
            "xiaoxian_interval": 1800
        },
        "modules": [
            {
                "id": "mod_1",
                "name": "智能策略",
                "features": [
                    {
                        "id": "feat_1",
                        "name": "智能策略",
                        "desc": "农场助手[毛巴马]@0.7.5 · 涉及 39 个官方 CGI 接口",
                        "canonical": false,
                        "merged": [],
                        "keys": [
                            {
                                "key": "version",
                                "def": "0.7.5",
                                "desc": "version"
                            },
                            {
                                "key": "money_coupon_change",
                                "def": "",
                                "desc": "money_coupon_change"
                            },
                            {
                                "key": "keep_health",
                                "def": false,
                                "desc": "keep_health"
                            },
                            {
                                "key": "seed_lock",
                                "def": "",
                                "desc": "seed_lock"
                            },
                            {
                                "key": "fruit_lock",
                                "def": "",
                                "desc": "fruit_lock"
                            },
                            {
                                "key": "fruit_sale",
                                "def": "",
                                "desc": "fruit_sale"
                            },
                            {
                                "key": "reclaim_upgrade_land",
                                "def": [],
                                "desc": "reclaim_upgrade_land"
                            },
                            {
                                "key": "harvest_delay",
                                "def": 0,
                                "desc": "harvest_delay"
                            },
                            {
                                "key": "harvest_refuse",
                                "def": false,
                                "desc": "harvest_refuse"
                            },
                            {
                                "key": "scarify_refuse",
                                "def": false,
                                "desc": "scarify_refuse"
                            },
                            {
                                "key": "glove_use_plan",
                                "def": [],
                                "desc": "glove_use_plan"
                            },
                            {
                                "key": "farm_use_bronzeglove",
                                "def": false,
                                "desc": "farm_use_bronzeglove"
                            },
                            {
                                "key": "farm_use_goldglove",
                                "def": false,
                                "desc": "farm_use_goldglove"
                            },
                            {
                                "key": "farm_fertilize",
                                "def": [],
                                "desc": "farm_fertilize"
                            },
                            {
                                "key": "farm_preharvest_fertilize",
                                "def": [],
                                "desc": "farm_preharvest_fertilize"
                            },
                            {
                                "key": "farm_plant",
                                "def": [],
                                "desc": "farm_plant"
                            },
                            {
                                "key": "farm_buy_seed",
                                "def": false,
                                "desc": "farm_buy_seed"
                            },
                            {
                                "key": "farm_judge_score",
                                "def": false,
                                "desc": "farm_judge_score"
                            },
                            {
                                "key": "farm_yingyangye_task",
                                "def": false,
                                "desc": "farm_yingyangye_task"
                            },
                            {
                                "key": "farm_yingyangye_freebuy",
                                "def": false,
                                "desc": "farm_yingyangye_freebuy"
                            },
                            {
                                "key": "vip_buy_fertilizer",
                                "def": false,
                                "desc": "vip_buy_fertilizer"
                            },
                            {
                                "key": "coupon_buy_fertilizer",
                                "def": 0,
                                "desc": "coupon_buy_fertilizer"
                            },
                            {
                                "key": "farm_exp_mode",
                                "def": "off",
                                "desc": "farm_exp_mode"
                            },
                            {
                                "key": "farm_enable",
                                "def": true,
                                "desc": "farm_enable"
                            },
                            {
                                "key": "friend_farm_enable",
                                "def": false,
                                "desc": "friend_farm_enable"
                            },
                            {
                                "key": "friend_farm_scan_modes",
                                "def": [],
                                "desc": "friend_farm_scan_modes"
                            },
                            {
                                "key": "friend_farm_friends",
                                "def": "",
                                "desc": "friend_farm_friends"
                            },
                            {
                                "key": "friend_farm_interval",
                                "def": 1800,
                                "desc": "friend_farm_interval"
                            },
                            {
                                "key": "friend_farm_show_all",
                                "def": false,
                                "desc": "friend_farm_show_all"
                            },
                            {
                                "key": "garden_enable",
                                "def": true,
                                "desc": "garden_enable"
                            },
                            {
                                "key": "garden_lands",
                                "def": [
                                    1,
                                    2,
                                    3,
                                    4,
                                    5,
                                    6,
                                    7,
                                    8,
                                    9,
                                    10
                                ],
                                "desc": "garden_lands"
                            },
                            {
                                "key": "garden_old_lands",
                                "def": [],
                                "desc": "garden_old_lands"
                            },
                            {
                                "key": "garden_left_day_use_time_tool",
                                "def": 1,
                                "desc": "garden_left_day_use_time_tool"
                            },
                            {
                                "key": "garden_use_time_tool_until_ml",
                                "def": 500,
                                "desc": "garden_use_time_tool_until_ml"
                            },
                            {
                                "key": "garden_auto_calculate",
                                "def": true,
                                "desc": "garden_auto_calculate"
                            },
                            {
                                "key": "garden_max_count",
                                "def": 50,
                                "desc": "garden_max_count"
                            },
                            {
                                "key": "garden_use_land_tool",
                                "def": true,
                                "desc": "garden_use_land_tool"
                            },
                            {
                                "key": "garden_land_tool_id",
                                "def": -1,
                                "desc": "garden_land_tool_id"
                            },
                            {
                                "key": "garden_use_speed_tool",
                                "def": false,
                                "desc": "garden_use_speed_tool"
                            },
                            {
                                "key": "garden_use_leaf_tool",
                                "def": true,
                                "desc": "garden_use_leaf_tool"
                            },
                            {
                                "key": "garden_use_cd_tool",
                                "def": false,
                                "desc": "garden_use_cd_tool"
                            },
                            {
                                "key": "garden_leaf_tool_id",
                                "def": 24,
                                "desc": "garden_leaf_tool_id"
                            },
                            {
                                "key": "garden_auto_show",
                                "def": false,
                                "desc": "garden_auto_show"
                            },
                            {
                                "key": "garden_auto_sale",
                                "def": true,
                                "desc": "garden_auto_sale"
                            },
                            {
                                "key": "garden_save_amount",
                                "def": 0,
                                "desc": "garden_save_amount"
                            },
                            {
                                "key": "garden_sale_max_ml",
                                "def": 500,
                                "desc": "garden_sale_max_ml"
                            },
                            {
                                "key": "garden_auto_upgrade",
                                "def": true,
                                "desc": "garden_auto_upgrade"
                            },
                            {
                                "key": "garden_upgrade_level_max",
                                "def": 100,
                                "desc": "garden_upgrade_level_max"
                            },
                            {
                                "key": "garden_save_vcoin_amount",
                                "def": 140000,
                                "desc": "garden_save_vcoin_amount"
                            },
                            {
                                "key": "garden_debug",
                                "def": false,
                                "desc": "garden_debug"
                            },
                            {
                                "key": "vip_plant",
                                "def": [],
                                "desc": "vip_plant"
                            },
                            {
                                "key": "vip_fertilize",
                                "def": [],
                                "desc": "vip_fertilize"
                            },
                            {
                                "key": "vip_preharvest_fertilize",
                                "def": [],
                                "desc": "vip_preharvest_fertilize"
                            },
                            {
                                "key": "jieqi_enable",
                                "def": false,
                                "desc": "jieqi_enable"
                            },
                            {
                                "key": "seed_daily",
                                "def": false,
                                "desc": "seed_daily"
                            },
                            {
                                "key": "score_reward",
                                "def": false,
                                "desc": "score_reward"
                            },
                            {
                                "key": "steal_seed",
                                "def": false,
                                "desc": "steal_seed"
                            },
                            {
                                "key": "steal_way",
                                "def": 1,
                                "desc": "steal_way"
                            },
                            {
                                "key": "steal_fallback_hour",
                                "def": 22,
                                "desc": "steal_fallback_hour"
                            },
                            {
                                "key": "steal_list",
                                "def": {
                                    "seed1": 0,
                                    "seed2": 0,
                                    "seed3": 0,
                                    "seed4": 0
                                },
                                "desc": "steal_list"
                            },
                            {
                                "key": "steal_friend",
                                "def": "",
                                "desc": "steal_friend"
                            },
                            {
                                "key": "tool_exchange",
                                "def": [],
                                "desc": "tool_exchange"
                            },
                            {
                                "key": "tool_exchange_when",
                                "def": "1",
                                "desc": "tool_exchange_when"
                            },
                            {
                                "key": "skill_upgrade",
                                "def": [],
                                "desc": "skill_upgrade"
                            },
                            {
                                "key": "weekset",
                                "def": {
                                    "week1": {
                                        "score_limit": 0,
                                        "special_order": "",
                                        "normal_order": "",
                                        "order_submit_limit": "",
                                        "order_abandon_when": "",
                                        "steal_way": 1,
                                        "steal_list": {
                                            "seed1": 0,
                                            "seed2": 0,
                                            "seed3": 0,
                                            "seed4": 0
                                        }
                                    },
                                    "week2": {
                                        "score_limit": 0,
                                        "special_order": "",
                                        "normal_order": "",
                                        "order_submit_limit": "",
                                        "order_abandon_when": "",
                                        "steal_way": 1,
                                        "steal_list": {
                                            "seed1": 0,
                                            "seed2": 0,
                                            "seed3": 0,
                                            "seed4": 0
                                        }
                                    },
                                    "week3": {
                                        "score_limit": 0,
                                        "special_order": "",
                                        "normal_order": "",
                                        "order_submit_limit": "",
                                        "order_abandon_when": "",
                                        "steal_way": 1,
                                        "steal_list": {
                                            "seed1": 0,
                                            "seed2": 0,
                                            "seed3": 0,
                                            "seed4": 0
                                        }
                                    },
                                    "week4": {
                                        "score_limit": 0,
                                        "special_order": "",
                                        "normal_order": "",
                                        "order_submit_limit": "",
                                        "order_abandon_when": "",
                                        "steal_way": 1,
                                        "steal_list": {
                                            "seed1": 0,
                                            "seed2": 0,
                                            "seed3": 0,
                                            "seed4": 0
                                        }
                                    }
                                },
                                "desc": "weekset"
                            },
                            {
                                "key": "xiaoxian_enable",
                                "def": false,
                                "desc": "xiaoxian_enable"
                            },
                            {
                                "key": "xiaoxian_modules",
                                "def": [],
                                "desc": "xiaoxian_modules"
                            },
                            {
                                "key": "xiaoxian_dedicate",
                                "def": [],
                                "desc": "xiaoxian_dedicate"
                            },
                            {
                                "key": "xiaoxian_add_friends",
                                "def": [],
                                "desc": "xiaoxian_add_friends"
                            },
                            {
                                "key": "xiaoxian_delete_friend",
                                "def": false,
                                "desc": "xiaoxian_delete_friend"
                            },
                            {
                                "key": "xiaoxian_interval",
                                "def": 1800,
                                "desc": "xiaoxian_interval"
                            },
                            {
                                "key": "confirmDialogVisible",
                                "def": false,
                                "desc": "confirmDialogVisible"
                            },
                            {
                                "key": "gardenViewName",
                                "def": false,
                                "desc": "gardenViewName"
                            },
                            {
                                "key": "input_kw",
                                "def": false,
                                "desc": "input_kw"
                            },
                            {
                                "key": "jieqiViewName",
                                "def": false,
                                "desc": "jieqiViewName"
                            },
                            {
                                "key": "landEnd",
                                "def": false,
                                "desc": "landEnd"
                            },
                            {
                                "key": "landStart",
                                "def": false,
                                "desc": "landStart"
                            },
                            {
                                "key": "refreshXiaoxianTarget",
                                "def": false,
                                "desc": "refreshXiaoxianTarget"
                            }
                        ]
                    }
                ]
            },
            {
                "id": "mod_2",
                "name": "自选种子",
                "features": [
                    {
                        "id": "feat_2",
                        "name": "自选种子",
                        "desc": "农场助手[毛巴马]@0.7.5 — 自选种子 自动化模块",
                        "canonical": false,
                        "merged": [],
                        "keys": [
                            {
                                "key": "fertilizerId",
                                "def": false,
                                "desc": "fertilizerId"
                            },
                            {
                                "key": "seasonEnd",
                                "def": false,
                                "desc": "seasonEnd"
                            },
                            {
                                "key": "seasonStart",
                                "def": false,
                                "desc": "seasonStart"
                            },
                            {
                                "key": "stageEnd",
                                "def": false,
                                "desc": "stageEnd"
                            },
                            {
                                "key": "stageStart",
                                "def": false,
                                "desc": "stageStart"
                            },
                            {
                                "key": "type",
                                "def": false,
                                "desc": "type"
                            },
                            {
                                "key": "ruleDialogVisible",
                                "def": false,
                                "desc": "ruleDialogVisible"
                            },
                            {
                                "key": "ruleFormConditions.amount",
                                "def": false,
                                "desc": "ruleFormConditions.amount"
                            },
                            {
                                "key": "ruleFormConditions.lastDigit",
                                "def": false,
                                "desc": "ruleFormConditions.lastDigit"
                            },
                            {
                                "key": "ruleFormConditions.sunshine",
                                "def": false,
                                "desc": "ruleFormConditions.sunshine"
                            },
                            {
                                "key": "ruleFormDays",
                                "def": false,
                                "desc": "ruleFormDays"
                            },
                            {
                                "key": "ruleFormHour",
                                "def": false,
                                "desc": "ruleFormHour"
                            },
                            {
                                "key": "ruleFormLimit",
                                "def": false,
                                "desc": "ruleFormLimit"
                            },
                            {
                                "key": "ruleFormTypes",
                                "def": false,
                                "desc": "ruleFormTypes"
                            },
                            {
                                "key": "seedFilterCategory",
                                "def": false,
                                "desc": "seedFilterCategory"
                            },
                            {
                                "key": "seedSearchText",
                                "def": false,
                                "desc": "seedSearchText"
                            },
                            {
                                "key": "seedSelectorVisible",
                                "def": false,
                                "desc": "seedSelectorVisible"
                            },
                            {
                                "key": "shark.rule.farm_buy_seed",
                                "def": false,
                                "desc": "shark.rule.farm_buy_seed"
                            },
                            {
                                "key": "shark.rule.farm_enable",
                                "def": true,
                                "desc": "shark.rule.farm_enable"
                            },
                            {
                                "key": "shark.rule.farm_exp_mode",
                                "def": "off",
                                "desc": "shark.rule.farm_exp_mode"
                            },
                            {
                                "key": "shark.rule.farm_judge_score",
                                "def": false,
                                "desc": "shark.rule.farm_judge_score"
                            },
                            {
                                "key": "shark.rule.farm_use_bronzeglove",
                                "def": false,
                                "desc": "shark.rule.farm_use_bronzeglove"
                            },
                            {
                                "key": "shark.rule.farm_use_goldglove",
                                "def": false,
                                "desc": "shark.rule.farm_use_goldglove"
                            },
                            {
                                "key": "shark.rule.farm_yingyangye_freebuy",
                                "def": false,
                                "desc": "shark.rule.farm_yingyangye_freebuy"
                            },
                            {
                                "key": "shark.rule.farm_yingyangye_task",
                                "def": false,
                                "desc": "shark.rule.farm_yingyangye_task"
                            },
                            {
                                "key": "shark.rule.friend_farm_enable",
                                "def": false,
                                "desc": "shark.rule.friend_farm_enable"
                            },
                            {
                                "key": "shark.rule.friend_farm_friends",
                                "def": "",
                                "desc": "shark.rule.friend_farm_friends"
                            },
                            {
                                "key": "shark.rule.friend_farm_interval",
                                "def": 1800,
                                "desc": "shark.rule.friend_farm_interval"
                            },
                            {
                                "key": "shark.rule.friend_farm_scan_modes",
                                "def": [],
                                "desc": "shark.rule.friend_farm_scan_modes"
                            },
                            {
                                "key": "shark.rule.friend_farm_show_all",
                                "def": false,
                                "desc": "shark.rule.friend_farm_show_all"
                            },
                            {
                                "key": "shark.rule.fruit_lock",
                                "def": "",
                                "desc": "shark.rule.fruit_lock"
                            },
                            {
                                "key": "shark.rule.fruit_sale",
                                "def": "",
                                "desc": "shark.rule.fruit_sale"
                            },
                            {
                                "key": "shark.rule.garden_auto_calculate",
                                "def": true,
                                "desc": "shark.rule.garden_auto_calculate"
                            },
                            {
                                "key": "shark.rule.garden_auto_sale",
                                "def": true,
                                "desc": "shark.rule.garden_auto_sale"
                            },
                            {
                                "key": "shark.rule.garden_auto_show",
                                "def": false,
                                "desc": "shark.rule.garden_auto_show"
                            },
                            {
                                "key": "shark.rule.garden_auto_upgrade",
                                "def": true,
                                "desc": "shark.rule.garden_auto_upgrade"
                            },
                            {
                                "key": "shark.rule.garden_debug",
                                "def": false,
                                "desc": "shark.rule.garden_debug"
                            },
                            {
                                "key": "shark.rule.garden_enable",
                                "def": true,
                                "desc": "shark.rule.garden_enable"
                            },
                            {
                                "key": "shark.rule.garden_land_tool_id",
                                "def": -1,
                                "desc": "shark.rule.garden_land_tool_id"
                            },
                            {
                                "key": "shark.rule.garden_lands",
                                "def": [
                                    1,
                                    2,
                                    3,
                                    4,
                                    5,
                                    6,
                                    7,
                                    8,
                                    9,
                                    10
                                ],
                                "desc": "shark.rule.garden_lands"
                            },
                            {
                                "key": "shark.rule.garden_leaf_tool_id",
                                "def": 24,
                                "desc": "shark.rule.garden_leaf_tool_id"
                            },
                            {
                                "key": "shark.rule.garden_left_day_use_time_tool",
                                "def": 1,
                                "desc": "shark.rule.garden_left_day_use_time_tool"
                            },
                            {
                                "key": "shark.rule.garden_max_count",
                                "def": 50,
                                "desc": "shark.rule.garden_max_count"
                            },
                            {
                                "key": "shark.rule.garden_old_lands",
                                "def": [],
                                "desc": "shark.rule.garden_old_lands"
                            },
                            {
                                "key": "shark.rule.garden_sale_max_ml",
                                "def": 500,
                                "desc": "shark.rule.garden_sale_max_ml"
                            },
                            {
                                "key": "shark.rule.garden_save_amount",
                                "def": 0,
                                "desc": "shark.rule.garden_save_amount"
                            },
                            {
                                "key": "shark.rule.garden_save_vcoin_amount",
                                "def": 140000,
                                "desc": "shark.rule.garden_save_vcoin_amount"
                            },
                            {
                                "key": "shark.rule.garden_upgrade_level_max",
                                "def": 100,
                                "desc": "shark.rule.garden_upgrade_level_max"
                            },
                            {
                                "key": "shark.rule.garden_use_cd_tool",
                                "def": false,
                                "desc": "shark.rule.garden_use_cd_tool"
                            },
                            {
                                "key": "shark.rule.garden_use_land_tool",
                                "def": true,
                                "desc": "shark.rule.garden_use_land_tool"
                            },
                            {
                                "key": "shark.rule.garden_use_leaf_tool",
                                "def": true,
                                "desc": "shark.rule.garden_use_leaf_tool"
                            },
                            {
                                "key": "shark.rule.garden_use_speed_tool",
                                "def": false,
                                "desc": "shark.rule.garden_use_speed_tool"
                            },
                            {
                                "key": "shark.rule.garden_use_time_tool_until_ml",
                                "def": 500,
                                "desc": "shark.rule.garden_use_time_tool_until_ml"
                            },
                            {
                                "key": "shark.rule.glove_use_plan",
                                "def": [],
                                "desc": "shark.rule.glove_use_plan"
                            },
                            {
                                "key": "shark.rule.harvest_delay",
                                "def": 0,
                                "desc": "shark.rule.harvest_delay"
                            },
                            {
                                "key": "shark.rule.harvest_refuse",
                                "def": false,
                                "desc": "shark.rule.harvest_refuse"
                            },
                            {
                                "key": "shark.rule.jieqi_enable",
                                "def": false,
                                "desc": "shark.rule.jieqi_enable"
                            },
                            {
                                "key": "shark.rule.keep_health",
                                "def": false,
                                "desc": "shark.rule.keep_health"
                            },
                            {
                                "key": "shark.rule.money_coupon_change",
                                "def": "",
                                "desc": "shark.rule.money_coupon_change"
                            },
                            {
                                "key": "shark.rule.reclaim_upgrade_land",
                                "def": [],
                                "desc": "shark.rule.reclaim_upgrade_land"
                            },
                            {
                                "key": "shark.rule.scarify_refuse",
                                "def": false,
                                "desc": "shark.rule.scarify_refuse"
                            },
                            {
                                "key": "shark.rule.score_reward",
                                "def": false,
                                "desc": "shark.rule.score_reward"
                            },
                            {
                                "key": "shark.rule.seed_daily",
                                "def": false,
                                "desc": "shark.rule.seed_daily"
                            },
                            {
                                "key": "shark.rule.seed_lock",
                                "def": "",
                                "desc": "shark.rule.seed_lock"
                            },
                            {
                                "key": "shark.rule.skill_upgrade",
                                "def": [],
                                "desc": "shark.rule.skill_upgrade"
                            },
                            {
                                "key": "shark.rule.steal_fallback_hour",
                                "def": 22,
                                "desc": "shark.rule.steal_fallback_hour"
                            },
                            {
                                "key": "shark.rule.steal_friend",
                                "def": "",
                                "desc": "shark.rule.steal_friend"
                            },
                            {
                                "key": "shark.rule.steal_seed",
                                "def": false,
                                "desc": "shark.rule.steal_seed"
                            },
                            {
                                "key": "shark.rule.tool_exchange",
                                "def": [],
                                "desc": "shark.rule.tool_exchange"
                            },
                            {
                                "key": "shark.rule.tool_exchange_when",
                                "def": "1",
                                "desc": "shark.rule.tool_exchange_when"
                            },
                            {
                                "key": "shark.rule.vip_buy_fertilizer",
                                "def": false,
                                "desc": "shark.rule.vip_buy_fertilizer"
                            },
                            {
                                "key": "shark.rule.xiaoxian_add_friends",
                                "def": [],
                                "desc": "shark.rule.xiaoxian_add_friends"
                            },
                            {
                                "key": "shark.rule.xiaoxian_dedicate",
                                "def": [],
                                "desc": "shark.rule.xiaoxian_dedicate"
                            },
                            {
                                "key": "shark.rule.xiaoxian_delete_friend",
                                "def": false,
                                "desc": "shark.rule.xiaoxian_delete_friend"
                            },
                            {
                                "key": "shark.rule.xiaoxian_enable",
                                "def": false,
                                "desc": "shark.rule.xiaoxian_enable"
                            },
                            {
                                "key": "shark.rule.xiaoxian_interval",
                                "def": 1800,
                                "desc": "shark.rule.xiaoxian_interval"
                            },
                            {
                                "key": "shark.rule.xiaoxian_modules",
                                "def": [],
                                "desc": "shark.rule.xiaoxian_modules"
                            },
                            {
                                "key": "showJieqiOrderInput",
                                "def": false,
                                "desc": "好友农场显示全量好友:"
                            }
                        ]
                    }
                ]
            }
        ],
        "dedupNotes": "基础功能并入「农•功能[番茄]」，保留智能策略/自选种子/VIP土地规则"
    },
    {
        "id": "农场土地种植_戒_1_6_3",
        "plugin": "农场土地种植",
        "dir": "农场土地种植[戒]@1.6.3",
        "author": "戒",
        "version": "1.6.3",
        "domain": "farm",
        "description": "全新版本",
        "restart": "newday",
        "order": 1,
        "spz": "农场土地种植[戒]@1.6.3.spz",
        "sha256": "22d17e06c975e4b7f22bed1e4494b2656f63ddc6482792779d81738147208c55",
        "cgiEndpoints": [
            "cgi_farm_reclaimpay",
            "cgi_farm_upgrade",
            "cgi_farm_upgrade_black",
            "cgi_farm_upgrade_gold_land",
            "cgi_farm_upgrade_lan",
            "cgi_farm_upgrade_newblack",
            "cgi_farm_upgrade_zi",
            "{!ncf}cgi_farm_buyseed",
            "{!ncf}cgi_farm_getuserseed",
            "{!ncf}cgi_farm_reclaimpay",
            "{!nc}act_ios_dingdan",
            "{!nc}cgi_farm_get_virtualtools",
            "{!nc}cgi_farm_getusercrop",
            "{!nc}cgi_farm_index",
            "{!nc}cgi_farm_opt",
            "{!nc}cgi_farm_order_index",
            "{!nc}cgi_farm_plant",
            "{!nc}cgi_farm_qzuan_query",
            "{!nc}cgi_farm_seedhb",
            "{!nc}cgi_farm_time_space",
            "{!nc}cgi_farm_virtualtool_exchange"
        ],
        "defaultRule": {
            "enable": false,
            "delayHarvest": 0,
            "purchaseJieQiLimit": 1,
            "visible": true,
            "autoBuySeeds": true
        },
        "modules": [
            {
                "id": "mod_1",
                "name": "\"tips-title\">请点击=》重要提示",
                "features": [
                    {
                        "id": "feat_1",
                        "name": "\"tips-title\">请点击=》重要提示",
                        "desc": "全新版本 · 涉及 21 个官方 CGI 接口",
                        "canonical": false,
                        "merged": [],
                        "keys": [
                            {
                                "key": "enable",
                                "def": false,
                                "desc": "enable"
                            },
                            {
                                "key": "delayHarvest",
                                "def": 0,
                                "desc": "delayHarvest"
                            },
                            {
                                "key": "purchaseJieQiLimit",
                                "def": 1,
                                "desc": "purchaseJieQiLimit"
                            },
                            {
                                "key": "autoBuySeeds",
                                "def": true,
                                "desc": "autoBuySeeds"
                            },
                            {
                                "key": "cropName",
                                "def": false,
                                "desc": "查找作物ID:"
                            },
                            {
                                "key": "selectedVersion",
                                "def": false,
                                "desc": "selectedVersion"
                            },
                            {
                                "key": "shark.rule.autoBuySeeds",
                                "def": true,
                                "desc": "shark.rule.autoBuySeeds"
                            },
                            {
                                "key": "shark.rule.delayHarvest",
                                "def": 0,
                                "desc": "shark.rule.delayHarvest"
                            },
                            {
                                "key": "shark.rule.eradicate",
                                "def": false,
                                "desc": "shark.rule.eradicate"
                            },
                            {
                                "key": "shark.rule.fertilizeInterval",
                                "def": false,
                                "desc": "shark.rule.fertilizeInterval"
                            },
                            {
                                "key": "shark.rule.fertilizeMode",
                                "def": false,
                                "desc": "shark.rule.fertilizeMode"
                            },
                            {
                                "key": "shark.rule.fertilizeToolId",
                                "def": false,
                                "desc": "shark.rule.fertilizeToolId"
                            },
                            {
                                "key": "shark.rule.getJieQiSeed",
                                "def": false,
                                "desc": "shark.rule.getJieQiSeed"
                            }
                        ]
                    }
                ]
            },
            {
                "id": "mod_2",
                "name": "如果您觉得这个插件不错，欢迎打赏支持开发者",
                "features": [
                    {
                        "id": "feat_2",
                        "name": "如果您觉得这个插件不错，欢迎打赏支持开发者",
                        "desc": "农场土地种植[戒]@1.6.3 — 如果您觉得这个插件不错，欢迎打赏支持开发者 自动化模块",
                        "canonical": false,
                        "merged": [],
                        "keys": [
                            {
                                "key": "shark.rule.gloveHarvest",
                                "def": false,
                                "desc": "shark.rule.gloveHarvest"
                            },
                            {
                                "key": "shark.rule.gloveHarvestDate",
                                "def": false,
                                "desc": "shark.rule.gloveHarvestDate"
                            },
                            {
                                "key": "shark.rule.gloveHarvestJie",
                                "def": false,
                                "desc": "shark.rule.gloveHarvestJie"
                            },
                            {
                                "key": "shark.rule.instantCooked",
                                "def": false,
                                "desc": "shark.rule.instantCooked"
                            },
                            {
                                "key": "shark.rule.instantCookedTwo",
                                "def": false,
                                "desc": "shark.rule.instantCookedTwo"
                            },
                            {
                                "key": "shark.rule.instantCookedTwoDate",
                                "def": false,
                                "desc": "shark.rule.instantCookedTwoDate"
                            },
                            {
                                "key": "shark.rule.operateLand",
                                "def": false,
                                "desc": "shark.rule.operateLand"
                            },
                            {
                                "key": "shark.rule.planting",
                                "def": false,
                                "desc": "shark.rule.planting"
                            },
                            {
                                "key": "shark.rule.planting_rules",
                                "def": false,
                                "desc": "shark.rule.planting_rules"
                            },
                            {
                                "key": "shark.rule.priorityMissingFruit",
                                "def": false,
                                "desc": "shark.rule.priorityMissingFruit"
                            },
                            {
                                "key": "shark.rule.priorityPlanting",
                                "def": false,
                                "desc": "shark.rule.priorityPlanting"
                            },
                            {
                                "key": "shark.rule.purchaseJieQi",
                                "def": false,
                                "desc": "shark.rule.purchaseJieQi"
                            },
                            {
                                "key": "shark.rule.purchaseJieQiLimit",
                                "def": 1,
                                "desc": "shark.rule.purchaseJieQiLimit"
                            }
                        ]
                    }
                ]
            },
            {
                "id": "mod_3",
                "name": "如需催更，定制需求请备注QQ",
                "features": [
                    {
                        "id": "feat_3",
                        "name": "如需催更，定制需求请备注QQ",
                        "desc": "农场土地种植[戒]@1.6.3 — 如需催更，定制需求请备注QQ 自动化模块",
                        "canonical": false,
                        "merged": [],
                        "keys": [
                            {
                                "key": "shark.rule.toolId",
                                "def": false,
                                "desc": "shark.rule.toolId"
                            },
                            {
                                "key": "shark.rule.toolId_0_0",
                                "def": false,
                                "desc": "shark.rule.toolId_0_0"
                            },
                            {
                                "key": "shark.rule.toolId_0_1",
                                "def": false,
                                "desc": "shark.rule.toolId_0_1"
                            },
                            {
                                "key": "shark.rule.toolId_0_2",
                                "def": false,
                                "desc": "shark.rule.toolId_0_2"
                            },
                            {
                                "key": "shark.rule.toolId_0_3",
                                "def": false,
                                "desc": "shark.rule.toolId_0_3"
                            },
                            {
                                "key": "shark.rule.toolId_0_4",
                                "def": false,
                                "desc": "shark.rule.toolId_0_4"
                            },
                            {
                                "key": "shark.rule.toolId_1_0",
                                "def": false,
                                "desc": "shark.rule.toolId_1_0"
                            },
                            {
                                "key": "shark.rule.toolId_1_1",
                                "def": false,
                                "desc": "shark.rule.toolId_1_1"
                            },
                            {
                                "key": "shark.rule.toolId_1_2",
                                "def": false,
                                "desc": "shark.rule.toolId_1_2"
                            },
                            {
                                "key": "shark.rule.toolId_1_3",
                                "def": false,
                                "desc": "shark.rule.toolId_1_3"
                            },
                            {
                                "key": "shark.rule.toolId_1_4",
                                "def": false,
                                "desc": "shark.rule.toolId_1_4"
                            },
                            {
                                "key": "shark.rule.upgradeTheLand",
                                "def": false,
                                "desc": "shark.rule.upgradeTheLand"
                            },
                            {
                                "key": "shark.rule.visible",
                                "def": true,
                                "desc": "shark.rule.visible"
                            }
                        ]
                    }
                ]
            }
        ],
        "dedupNotes": "并入「农•功能[番茄]」，保留精细土地分配与播种策略"
    },
    {
        "id": "守卫装备管理_佚名_1_0_0",
        "plugin": "守卫装备管理",
        "dir": "守卫装备管理[佚名]@1.0.0",
        "author": "佚名",
        "version": "1.0.0",
        "domain": "farm",
        "description": "自动获取守卫与装备数据（magicquery?act=2010058），按装备heroIndex归属分组显示每个守卫穿戴的装备 面板支持品质/部位筛选、品质星级等级排序、按守卫名称搜索 支持单件卸下与一键卸下全部装备 规则页支持按品质排除装备参与穿戴",
        "restart": "random",
        "order": 3,
        "spz": "守卫装备管理[佚名]@1.0.0.spz",
        "sha256": "cce8cec524f5cfe8d247dfb9a3be0694462365b3483b2562051f88e3441dd274",
        "cgiEndpoints": [
            "{!nc}magicexchange",
            "{!nc}magicquery"
        ],
        "defaultRule": {
            "enable": false,
            "pluginVersion": "1.0.0",
            "excludeQualities": []
        },
        "modules": [
            {
                "id": "mod_1",
                "name": "规则",
                "features": [
                    {
                        "id": "feat_1",
                        "name": "规则",
                        "desc": "守卫装备管理[佚名]@1.0.0 · 涉及 2 个官方 CGI 接口",
                        "canonical": true,
                        "merged": [],
                        "keys": [
                            {
                                "key": "enable",
                                "def": false,
                                "desc": "enable"
                            },
                            {
                                "key": "pluginVersion",
                                "def": "1.0.0",
                                "desc": "pluginVersion"
                            },
                            {
                                "key": "excludeQualities",
                                "def": [],
                                "desc": "excludeQualities"
                            }
                        ]
                    }
                ]
            },
            {
                "id": "mod_2",
                "name": "更新日志",
                "features": [
                    {
                        "id": "feat_2",
                        "name": "更新日志",
                        "desc": "守卫装备管理[佚名]@1.0.0 — 更新日志 自动化模块",
                        "canonical": true,
                        "merged": [],
                        "keys": [
                            {
                                "key": "ruleQualities",
                                "def": false,
                                "desc": "排除装备品质"
                            },
                            {
                                "key": "selectedVersion",
                                "def": false,
                                "desc": "selectedVersion"
                            },
                            {
                                "key": "sortBy",
                                "def": false,
                                "desc": "sortBy"
                            }
                        ]
                    }
                ]
            }
        ],
        "dedupNotes": ""
    },
    {
        "id": "宝石合成_佚名_1_1_0",
        "plugin": "宝石合成",
        "dir": "宝石合成[佚名]@1.1.0",
        "author": "佚名",
        "version": "1.1.0",
        "domain": "farm",
        "description": "自动合成宝石, 规则页选择类型和目标等级, 面板页手动合成/一键合成/自动合成",
        "restart": "manual",
        "order": 3,
        "spz": "宝石合成[佚名]@1.1.0.spz",
        "sha256": "654ba5b9b3b6110f9e870b78a8459c8c3b094eaba5cb45c480526178d1040b5a",
        "cgiEndpoints": [
            "{!nc}magicexchange?act=2010072",
            "{!nc}magicexchange?act=2010074",
            "{!nc}magicexchange?act=2010076",
            "{!nc}magicquery?act=2010039",
            "{!nc}magicquery?act=2010058"
        ],
        "defaultRule": {
            "gemTypes": [],
            "gemTargetLv": "",
            "roundGap": "6"
        },
        "modules": [
            {
                "id": "mod_1",
                "name": "规则",
                "features": [
                    {
                        "id": "feat_1",
                        "name": "规则",
                        "desc": "宝石合成[佚名]@1.1.0 · 涉及 5 个官方 CGI 接口",
                        "canonical": true,
                        "merged": [],
                        "keys": [
                            {
                                "key": "gemTypes",
                                "def": [],
                                "desc": "后台合成类型，留空跳过该轮"
                            },
                            {
                                "key": "gemTargetLv",
                                "def": "",
                                "desc": "目标 1 至 9 级，留空取 8"
                            },
                            {
                                "key": "roundGap",
                                "def": "6",
                                "desc": "轮间隔小时，无效取 12，最大 24"
                            },
                            {
                                "key": "embedOn",
                                "def": true,
                                "desc": "合成后给指定守卫镶嵌"
                            },
                            {
                                "key": "embedLv",
                                "def": 7,
                                "desc": "后台镶嵌最低等级"
                            },
                            {
                                "key": "ungemThreshold",
                                "def": 7,
                                "desc": "卸载保护等级，手动卸载不限"
                            },
                            {
                                "key": "priorityHeroes",
                                "def": "",
                                "desc": "按英文逗号分隔，保留顺序"
                            },
                            {
                                "key": "ignoreNames",
                                "def": "",
                                "desc": "后台镶嵌忽略的装备名称关键词"
                            },
                            {
                                "key": "fallbackToLowLv",
                                "def": false,
                                "desc": "高级宝石耗尽时回退到低级"
                            }
                        ]
                    }
                ]
            },
            {
                "id": "mod_2",
                "name": "更新日志",
                "features": [
                    {
                        "id": "feat_2",
                        "name": "更新日志",
                        "desc": "查看 1.1.0 或 1.0.0 的更新说明",
                        "canonical": true,
                        "merged": [],
                        "keys": []
                    }
                ]
            }
        ],
        "dedupNotes": ""
    },
    {
        "id": "家族科技升级_佚名_1_0_0",
        "plugin": "家族科技升级",
        "dir": "家族科技升级[佚名]@1.0.0",
        "author": "佚名",
        "version": "1.0.0",
        "domain": "farm",
        "description": "输入科技中文名自动升级，满级跳过，保留科技点",
        "restart": "random",
        "order": 1,
        "spz": "家族科技升级[佚名]@1.0.0.spz",
        "sha256": "d58ad99c4074c447b5b08c085623b79526231c55a66a25edc7e1b86d119c3a57",
        "cgiEndpoints": [
            "{!nc}cgi_farm_family",
            "{!nc}cgi_farm_xiaotan_index"
        ],
        "defaultRule": {
            "techName": "",
            "reservePoint": 30000
        },
        "modules": [
            {
                "id": "mod_1",
                "name": "运行状态",
                "features": [
                    {
                        "id": "feat_1",
                        "name": "运行状态",
                        "desc": "家族科技升级[佚名]@1.0.0 · 涉及 2 个官方 CGI 接口",
                        "canonical": true,
                        "merged": [],
                        "keys": [
                            {
                                "key": "techName",
                                "def": "",
                                "desc": "科技名"
                            },
                            {
                                "key": "reservePoint",
                                "def": 30000,
                                "desc": "保留科技点"
                            }
                        ]
                    }
                ]
            },
            {
                "id": "mod_2",
                "name": "规则设置",
                "features": [
                    {
                        "id": "feat_2",
                        "name": "规则设置",
                        "desc": "家族科技升级[佚名]@1.0.0 — 规则设置 自动化模块",
                        "canonical": true,
                        "merged": [],
                        "keys": [
                            {
                                "key": "shark.rule.reservePoint",
                                "def": 30000,
                                "desc": "shark.rule.reservePoint"
                            },
                            {
                                "key": "shark.rule.techName",
                                "def": "",
                                "desc": "shark.rule.techName"
                            }
                        ]
                    }
                ]
            }
        ],
        "dedupNotes": ""
    },
    {
        "id": "梦幻竞技场_戒_1_3_2",
        "plugin": "梦幻竞技场",
        "dir": "梦幻竞技场[戒]@1.3.2",
        "author": "戒",
        "version": "1.3.2",
        "domain": "farm",
        "description": "挖矿时间计算+竞技场指定PK",
        "restart": "newday",
        "order": 1,
        "spz": "梦幻竞技场[戒]@1.3.2.spz",
        "sha256": "7bbbb5e7e026ae20471c2b51aacd24ec8912f5b4ece76f757f1ddb87ba9a9d36",
        "cgiEndpoints": [
            "{!nc}cgi_dreamy_arena",
            "{!nc}cgi_ios_mine",
            "{!nc}cgi_ios_mine?act=qh&eid=218&id=81"
        ],
        "defaultRule": {
            "enable": false,
            "pkPower": 0,
            "pkQQPower": 0,
            "startTime": "12:00:00",
            "endTime": "22:00:00",
            "monthReward": true
        },
        "modules": [
            {
                "id": "rules",
                "name": "启用与授权",
                "features": [
                    {
                        "id": "license",
                        "name": "插件授权与作者赞赏",
                        "desc": "激活码通过原包校验，赞赏由用户操作。",
                        "canonical": true,
                        "merged": [],
                        "keys": [
                            {
                                "key": "enable",
                                "def": false,
                                "desc": "清单启用标志"
                            },
                            {
                                "key": "encrypted",
                                "def": null,
                                "desc": "激活码"
                            }
                        ]
                    },
                    {
                        "id": "special",
                        "name": "特殊次数回放",
                        "desc": "仅本地计数。",
                        "canonical": true,
                        "merged": [],
                        "keys": [
                            {
                                "key": "pk_num",
                                "def": null,
                                "desc": "重复次数"
                            }
                        ]
                    }
                ]
            },
            {
                "id": "arena",
                "name": "挑战与监视",
                "features": [
                    {
                        "id": "timed",
                        "name": "定点消耗剩余次数",
                        "desc": "按服务器时间、战力和排除名单选人。",
                        "canonical": true,
                        "merged": [],
                        "keys": [
                            {
                                "key": "is_time",
                                "def": null,
                                "desc": "开启定点挑战"
                            },
                            {
                                "key": "time",
                                "def": null,
                                "desc": "定点时间"
                            },
                            {
                                "key": "power",
                                "def": null,
                                "desc": "定点战力上限"
                            },
                            {
                                "key": "excludeQQs",
                                "def": null,
                                "desc": "排除名单"
                            }
                        ]
                    },
                    {
                        "id": "rank",
                        "name": "查榜与排名变化",
                        "desc": "两项独立查询，默认刷新间隔均为一小时。",
                        "canonical": true,
                        "merged": [],
                        "keys": [
                            {
                                "key": "specify_qq",
                                "def": null,
                                "desc": "前 200 查找 QQ"
                            },
                            {
                                "key": "refreshTime",
                                "def": null,
                                "desc": "查榜秒数"
                            },
                            {
                                "key": "is_rank",
                                "def": null,
                                "desc": "自身排名监视"
                            },
                            {
                                "key": "rank_refreshTime",
                                "def": null,
                                "desc": "排名刷新秒数"
                            }
                        ]
                    },
                    {
                        "id": "target",
                        "name": "非定时指定目标",
                        "desc": "限定时段，核对对手、月排名和战力。",
                        "canonical": true,
                        "merged": [],
                        "keys": [
                            {
                                "key": "is_one",
                                "def": null,
                                "desc": "开启指定目标"
                            },
                            {
                                "key": "startTime",
                                "def": "12:00:00",
                                "desc": "开始时间"
                            },
                            {
                                "key": "endTime",
                                "def": "22:00:00",
                                "desc": "结束时间"
                            },
                            {
                                "key": "pkIndex",
                                "def": null,
                                "desc": "目标名次"
                            },
                            {
                                "key": "pkPower",
                                "def": 0,
                                "desc": "名次目标战力上限"
                            },
                            {
                                "key": "pkQQNumber",
                                "def": null,
                                "desc": "目标 QQ"
                            },
                            {
                                "key": "pkQQPower",
                                "def": 0,
                                "desc": "QQ 目标战力上限"
                            },
                            {
                                "key": "is_pk_qq",
                                "def": null,
                                "desc": "进入前 200 才刷新"
                            },
                            {
                                "key": "monthReward",
                                "def": true,
                                "desc": "月榜已第一跳过名次目标"
                            },
                            {
                                "key": "pkTime",
                                "def": null,
                                "desc": "完成后等待分钟"
                            },
                            {
                                "key": "attack",
                                "def": null,
                                "desc": "自身排名门槛"
                            },
                            {
                                "key": "scope",
                                "def": null,
                                "desc": "目标附近名次"
                            },
                            {
                                "key": "scopePower",
                                "def": null,
                                "desc": "附近战力上限"
                            },
                            {
                                "key": "approaching",
                                "def": null,
                                "desc": "逐渐逼近"
                            }
                        ]
                    }
                ]
            },
            {
                "id": "teams",
                "name": "阵容与防守",
                "features": [
                    {
                        "id": "lineup",
                        "name": "加载与手动上下阵",
                        "desc": "队伍编号 1 至 4，每队有三个阵容串。",
                        "canonical": true,
                        "merged": [],
                        "keys": [
                            {
                                "key": "group1",
                                "def": null,
                                "desc": "阵容一"
                            },
                            {
                                "key": "group2",
                                "def": null,
                                "desc": "阵容二"
                            },
                            {
                                "key": "group3",
                                "def": null,
                                "desc": "阵容三"
                            }
                        ]
                    },
                    {
                        "id": "defense",
                        "name": "定时防守",
                        "desc": "按时调整第四队。",
                        "canonical": true,
                        "merged": [],
                        "keys": [
                            {
                                "key": "auto_team",
                                "def": null,
                                "desc": "启用上阵"
                            },
                            {
                                "key": "autoTime",
                                "def": null,
                                "desc": "上阵时间"
                            },
                            {
                                "key": "up_team",
                                "def": null,
                                "desc": "启用下阵"
                            },
                            {
                                "key": "upTime",
                                "def": null,
                                "desc": "下阵时间"
                            }
                        ]
                    }
                ]
            },
            {
                "id": "mine",
                "name": "矿工与装备",
                "features": [
                    {
                        "id": "export",
                        "name": "基础、限时及常驻导出",
                        "desc": "临时面板输入为矿工和装备 ID。默认导出 CSV，关闭后只写日志。",
                        "canonical": true,
                        "merged": [],
                        "keys": []
                    }
                ]
            }
        ],
        "dedupNotes": ""
    },
    {
        "id": "活动_戒_2_7_1",
        "plugin": "活动",
        "dir": "活动[戒]@2.7.1",
        "author": "戒",
        "version": "2.7.1",
        "domain": "farm",
        "description": "各种花里胡哨的活动 持续增加中...",
        "restart": "random",
        "order": 10,
        "spz": "活动[戒]@2.7.1.spz",
        "sha256": "2acfef8eefd120d303c83ea9ed32426f5eca174bcc024c025da9de2c8d16c750",
        "cgiEndpoints": [
            "{!mc}cgi_accept_gift",
            "{!mc}cgi_common_activity",
            "{!mc}cgi_pasture_kingdoms_activity",
            "{!mc}cgi_pasture_login_click",
            "{!mc}cgi_pasture_signin_new",
            "{!mc}cgi_pasture_sprite_garden",
            "{!mc}cgi_pasture_vip",
            "{!mc}cgi_pasture_vip_score",
            "{!ncf}cgi_farm_getpackage",
            "{!nc}act_ios_12",
            "{!nc}act_ios_121",
            "{!nc}act_ios_50",
            "{!nc}act_ios_aersi",
            "{!nc}act_ios_allmoneyback",
            "{!nc}act_ios_babytiger",
            "{!nc}act_ios_kgsd",
            "{!nc}act_ios_kgtg",
            "{!nc}act_ios_monday",
            "{!nc}act_ios_passport",
            "{!nc}act_ios_paygift",
            "{!nc}act_ios_tt",
            "{!nc}act_ios_weekshop",
            "{!nc}act_ios_xyb",
            "{!nc}cgi_common_activity",
            "{!nc}cgi_equip_mine",
            "{!nc}cgi_farm_buling",
            "{!nc}cgi_farm_friend",
            "{!nc}cgi_farm_index",
            "{!nc}cgi_farm_ios_zhuanpan_gift",
            "{!nc}cgi_farm_ios_zhuanpan_index",
            "{!nc}cgi_farm_mobile_vip",
            "{!nc}cgi_farm_month_signin_day",
            "{!nc}cgi_farm_month_signin_draw",
            "{!nc}cgi_farm_month_signin_home",
            "{!nc}cgi_ios_mine",
            "{!nc}cgi_multipkg",
            "{!nc}cgi_pasture_month_signin_day",
            "{!nc}cgi_pasture_month_signin_draw",
            "{!nc}cgi_pasture_month_signin_home",
            "{!nc}exchange",
            "{!nc}magicexchange",
            "{!nc}magicquery",
            "{!nc}query"
        ],
        "defaultRule": {
            "farm_sevenqiandao": false,
            "app_farm_dafuweng": false,
            "app_farm_dafuweng_exchange": false,
            "farm_weiduan_week_gift": false,
            "farm_passport_normal": false,
            "farm_passport_master": false,
            "farm_passport_normal_final": false,
            "farm_passport_master_final": false,
            "farm_month_signin": false,
            "farm_zhoukouling": false,
            "farm_jingzuanyueka": false,
            "farm_jianglibuling": false,
            "farm_huoyuelibao": false,
            "farm_buchanggift": false,
            "farm_buchanggift2": false,
            "farm_buyubuling": false,
            "farm_dengjilibao": false,
            "farm_yellow_gift": false,
            "farm_yuedulibao": false,
            "farm_zhaocaimao": false,
            "farm_fangtiandeng": false,
            "farm_fangtiandeng_exchange": false,
            "farm_fangyanhua": false,
            "farm_fangyanhua_exchange": false,
            "farm_fengshouhaoli": false,
            "farm_fengshouhaoli_exchange": false,
            "farm_huanlefudai": false,
            "farm_huanlefudai_exchange": false,
            "farm_lameixiang": false,
            "farm_lameixiang_exchange": false,
            "farm_shenbingxianshi": false,
            "farm_zhuanzhuanle": false,
            "farm_zhuanzhuanle_exchange": false,
            "farm_zhuanzhuanle_exchangeon20": false,
            "farm_showweijinjie": false,
            "farm_showweijinjie2": false,
            "farm_showweijinjie2_exchange": false,
            "farm_showweijinjie3": false,
            "farm_showweijinjie3_exchange": false,
            "farm_shouweipeiyang": false,
            "farm_tansuotaohuayuan": false,
            "farm_tansuotaohuayuan_exchange": false,
            "farm_tongnianjiyi": false,
            "farm_tongnianjiyi_exchange": false,
            "farm_vipdaygift": false,
            "farm_vipgift": false,
            "farm_xianhuangdianjiang": false,
            "farm_xianhuangdianjiang_bet": false,
            "farm_xianhuangdianjiang_exchange": false,
            "farm_xincunhongbao": false,
            "farm_xincunhongbao_exchange": false,
            "farm_xinxiangshicheng": false,
            "farm_xinxiangshicheng_exchange": false,
            "app_farm_fanligou": false,
            "app_farm_jingjichang_gift": false,
            "app_farm_kuanggonghecheng": false,
            "app_farm_libaotemai": false,
            "app_farm_passport_normal": false,
            "app_farm_passport_master": false,
            "app_farm_passport_normal_final": false,
            "app_farm_passport_master_final": false,
            "app_farm_qiriqiyuanli": false,
            "app_farm_update_gift": false,
            "app_farm_xingjue": false,
            "app_farm_xingkongqiyuan": false,
            "app_farm_xingkongqiyuan_exchange": false,
            "app_farm_xinniankuanggong": false,
            "app_farm_xinniankuanggong_get": false,
            "app_farm_xinniankuanggong_time_get": false,
            "app_farm_zhoulibao": false,
            "app_farm_activitymineunearth": false,
            "pasture_vipdaygift": false,
            "pasture_qiaoguanzi": false,
            "pasture_yellow_gift": false,
            "pasture_month_signin": false,
            "pasture_jiugongge_signin": false,
            "pasture_liangpiaoyueka": false,
            "pasture_yueduhuodong": false,
            "pasture_buchanggift": false,
            "pasture_bingxuediaoyu": false,
            "pasture_bingxuediaoyu_exchange": false,
            "pasture_xingzuoxingyunzhu": false,
            "pasture_xingzuoxingyunzhu_exchange": false,
            "pasture_sanridenglu": false,
            "pasture_huoyuelibao": false,
            "pasture_richman": false,
            "pasture_richman_exchange": false,
            "pasture_qinlaomuchangzhu": false,
            "pasture_kuoqindemoli": false,
            "pasture_kuoqindemoli_exchange": false,
            "pasture_youyuanxunbao": false,
            "pasture_youyuanxunbao_exchange": false,
            "pasture_baohuhuanjing": false,
            "pasture_baohuhuanjing_exchange": false,
            "pasture_mofaxuetang": false,
            "pasture_mofaxuetang_exchange": false,
            "pasture_shenmitaoguan": false,
            "pasture_shenmitaoguan_exchange": false,
            "pasture_vipxingyunli": false,
            "pasture_labazhou": false,
            "pasture_labazhou_exchange": false,
            "pasture_jinglingchoujiang": false,
            "pasture_zhounianqingdian": false,
            "pasture_xincunhongbao": false,
            "pasture_xincunhongbao_exchange": false,
            "pasture_jiyoupiao": false,
            "pasture_jiyoupiao_exchange": false,
            "pasture_kanchainahaoli": false,
            "pasture_kanchainahaoli_exchange": false,
            "pasture_xingyunxiaohaixing": false,
            "pasture_xingyunxiaohaixing_exchange": false,
            "pasture_jinglingmibao": false,
            "pasture_jinglingmibao_exchange": false,
            "pasture_vipgift": false,
            "pasture_huanlefudai": false,
            "pasture_huanlefudai_exchange": false,
            "pasture_kuanghuanli": false,
            "pasture_christmas_luck_gift": false,
            "pasture_christmas_luck_gift_exchange": false,
            "pasture_shouhuo_shiguang": false,
            "pasture_shouhuo_shiguang_exchange": false,
            "pasture_lian_huan": false,
            "pasture_jing_ling_qi_yu": false,
            "pasture_jing_ling_qi_yu_exchange": false,
            "pasture_biaoyanyueka": false,
            "pasture_tianziweilie": false,
            "pasture_quanefanli": false,
            "pasture_yulinglingzhu": false,
            "app_farm_kaogushidai": false,
            "pasture_jinglingbaoku": false,
            "farm_xingjubianliang": false,
            "farm_xingjubianliang_exchange": false,
            "pasture_weiduan_gift": false,
            "pasture_biaoyanentrance": false,
            "app_farm_tangguo": false,
            "pasture_shouhuo_shiguang_lp": false,
            "farm_motianlun": false,
            "farm_zhouyifanpai": false,
            "app_farm_caibi": false,
            "pasture_jubaopeng": false,
            "pasture_yuedu": false,
            "earlyWarningTips": false,
            "app_farm_newyear": false,
            "app_farm_fourteenqiandao": false,
            "farm_wuhuamixin": false,
            "farm_wuhuamixin_exchange": false,
            "pasture_springfestival": false,
            "farm_yanlingchouka": false,
            "farm_friend": false,
            "pasture_springfestival_exchange": false,
            "farm_friend_no": false,
            "farm_yanlingchouka_free": false,
            "farm_yanlingchouka_exchange": false,
            "farm_spring": false,
            "app_farm_activitymineunearthChange": false,
            "farm_jingzuanmijing": false,
            "farm_jingzuanmijing_exchange": false,
            "farm_lingshi": false,
            "farm_muguang": false,
            "farm_muguang_exchange": false,
            "farm_xingjubianliang_exchange_500": false,
            "app_farm_jingding": false,
            "app_farm_xfshl": false,
            "app_farm_ydczfl": false,
            "app_farm_ydczfl_7000": false,
            "jing_ling_qi_yu_raffle": false,
            "farm_yanling": false,
            "app_farm_goldvein": false,
            "farm_mofachi": false,
            "farm_hualingmijing": false,
            "pasture_superraceweek": false,
            "fsrm": {
                "enable": false,
                "auto_search": false,
                "invite_qq_list": "",
                "agree_model": 0
            },
            "sjms": {
                "enable": false,
                "free": false,
                "cook": false,
                "xunzhang": false,
                "meishi": false,
                "map": false,
                "cook_area": [
                    1,
                    2
                ]
            },
            "yylm": {
                "enable": false,
                "auto_get": false,
                "auto_get_rank_gift": false,
                "auto_jump": false,
                "invite_qq_list": "",
                "agree_model": 0
            }
        },
        "modules": [
            {
                "id": "mod_1",
                "name": "预警",
                "features": [
                    {
                        "id": "feat_1",
                        "name": "预警",
                        "desc": "各种花里胡哨的活动\\n持续增加中... · 涉及 43 个官方 CGI 接口",
                        "canonical": false,
                        "merged": [],
                        "keys": [
                            {
                                "key": "farm_sevenqiandao",
                                "def": false,
                                "desc": "farm_sevenqiandao"
                            },
                            {
                                "key": "app_farm_dafuweng",
                                "def": false,
                                "desc": "app_farm_dafuweng"
                            },
                            {
                                "key": "app_farm_dafuweng_exchange",
                                "def": false,
                                "desc": "app_farm_dafuweng_exchange"
                            },
                            {
                                "key": "farm_weiduan_week_gift",
                                "def": false,
                                "desc": "farm_weiduan_week_gift"
                            },
                            {
                                "key": "farm_passport_normal",
                                "def": false,
                                "desc": "farm_passport_normal"
                            },
                            {
                                "key": "farm_passport_master",
                                "def": false,
                                "desc": "farm_passport_master"
                            },
                            {
                                "key": "farm_passport_normal_final",
                                "def": false,
                                "desc": "farm_passport_normal_final"
                            },
                            {
                                "key": "farm_passport_master_final",
                                "def": false,
                                "desc": "farm_passport_master_final"
                            },
                            {
                                "key": "farm_month_signin",
                                "def": false,
                                "desc": "farm_month_signin"
                            },
                            {
                                "key": "farm_zhoukouling",
                                "def": false,
                                "desc": "farm_zhoukouling"
                            },
                            {
                                "key": "farm_jingzuanyueka",
                                "def": false,
                                "desc": "farm_jingzuanyueka"
                            },
                            {
                                "key": "farm_jianglibuling",
                                "def": false,
                                "desc": "farm_jianglibuling"
                            },
                            {
                                "key": "farm_huoyuelibao",
                                "def": false,
                                "desc": "farm_huoyuelibao"
                            },
                            {
                                "key": "farm_buchanggift",
                                "def": false,
                                "desc": "farm_buchanggift"
                            },
                            {
                                "key": "farm_buchanggift2",
                                "def": false,
                                "desc": "farm_buchanggift2"
                            },
                            {
                                "key": "farm_buyubuling",
                                "def": false,
                                "desc": "farm_buyubuling"
                            },
                            {
                                "key": "farm_dengjilibao",
                                "def": false,
                                "desc": "farm_dengjilibao"
                            },
                            {
                                "key": "farm_yellow_gift",
                                "def": false,
                                "desc": "farm_yellow_gift"
                            },
                            {
                                "key": "farm_yuedulibao",
                                "def": false,
                                "desc": "farm_yuedulibao"
                            },
                            {
                                "key": "farm_zhaocaimao",
                                "def": false,
                                "desc": "farm_zhaocaimao"
                            },
                            {
                                "key": "farm_fangtiandeng",
                                "def": false,
                                "desc": "farm_fangtiandeng"
                            },
                            {
                                "key": "farm_fangtiandeng_exchange",
                                "def": false,
                                "desc": "farm_fangtiandeng_exchange"
                            },
                            {
                                "key": "farm_fangyanhua",
                                "def": false,
                                "desc": "farm_fangyanhua"
                            },
                            {
                                "key": "farm_fangyanhua_exchange",
                                "def": false,
                                "desc": "farm_fangyanhua_exchange"
                            },
                            {
                                "key": "farm_fengshouhaoli",
                                "def": false,
                                "desc": "farm_fengshouhaoli"
                            },
                            {
                                "key": "farm_fengshouhaoli_exchange",
                                "def": false,
                                "desc": "farm_fengshouhaoli_exchange"
                            },
                            {
                                "key": "farm_huanlefudai",
                                "def": false,
                                "desc": "farm_huanlefudai"
                            },
                            {
                                "key": "farm_huanlefudai_exchange",
                                "def": false,
                                "desc": "farm_huanlefudai_exchange"
                            },
                            {
                                "key": "farm_lameixiang",
                                "def": false,
                                "desc": "farm_lameixiang"
                            },
                            {
                                "key": "farm_lameixiang_exchange",
                                "def": false,
                                "desc": "farm_lameixiang_exchange"
                            },
                            {
                                "key": "farm_shenbingxianshi",
                                "def": false,
                                "desc": "farm_shenbingxianshi"
                            },
                            {
                                "key": "farm_zhuanzhuanle",
                                "def": false,
                                "desc": "farm_zhuanzhuanle"
                            },
                            {
                                "key": "farm_zhuanzhuanle_exchange",
                                "def": false,
                                "desc": "farm_zhuanzhuanle_exchange"
                            },
                            {
                                "key": "farm_zhuanzhuanle_exchangeon20",
                                "def": false,
                                "desc": "farm_zhuanzhuanle_exchangeon20"
                            },
                            {
                                "key": "farm_showweijinjie",
                                "def": false,
                                "desc": "farm_showweijinjie"
                            },
                            {
                                "key": "farm_showweijinjie2",
                                "def": false,
                                "desc": "farm_showweijinjie2"
                            },
                            {
                                "key": "farm_showweijinjie2_exchange",
                                "def": false,
                                "desc": "farm_showweijinjie2_exchange"
                            },
                            {
                                "key": "farm_showweijinjie3",
                                "def": false,
                                "desc": "farm_showweijinjie3"
                            },
                            {
                                "key": "farm_showweijinjie3_exchange",
                                "def": false,
                                "desc": "farm_showweijinjie3_exchange"
                            },
                            {
                                "key": "farm_shouweipeiyang",
                                "def": false,
                                "desc": "farm_shouweipeiyang"
                            },
                            {
                                "key": "farm_tansuotaohuayuan",
                                "def": false,
                                "desc": "farm_tansuotaohuayuan"
                            }
                        ]
                    }
                ]
            },
            {
                "id": "mod_2",
                "name": "矿山",
                "features": [
                    {
                        "id": "feat_2",
                        "name": "矿山",
                        "desc": "活动[戒]@2.7.1 — 矿山 自动化模块",
                        "canonical": false,
                        "merged": [],
                        "keys": [
                            {
                                "key": "farm_tansuotaohuayuan_exchange",
                                "def": false,
                                "desc": "farm_tansuotaohuayuan_exchange"
                            },
                            {
                                "key": "farm_tongnianjiyi",
                                "def": false,
                                "desc": "farm_tongnianjiyi"
                            },
                            {
                                "key": "farm_tongnianjiyi_exchange",
                                "def": false,
                                "desc": "farm_tongnianjiyi_exchange"
                            },
                            {
                                "key": "farm_vipdaygift",
                                "def": false,
                                "desc": "farm_vipdaygift"
                            },
                            {
                                "key": "farm_vipgift",
                                "def": false,
                                "desc": "farm_vipgift"
                            },
                            {
                                "key": "farm_xianhuangdianjiang",
                                "def": false,
                                "desc": "farm_xianhuangdianjiang"
                            },
                            {
                                "key": "farm_xianhuangdianjiang_bet",
                                "def": false,
                                "desc": "farm_xianhuangdianjiang_bet"
                            },
                            {
                                "key": "farm_xianhuangdianjiang_exchange",
                                "def": false,
                                "desc": "farm_xianhuangdianjiang_exchange"
                            },
                            {
                                "key": "farm_xincunhongbao",
                                "def": false,
                                "desc": "farm_xincunhongbao"
                            },
                            {
                                "key": "farm_xincunhongbao_exchange",
                                "def": false,
                                "desc": "farm_xincunhongbao_exchange"
                            },
                            {
                                "key": "farm_xinxiangshicheng",
                                "def": false,
                                "desc": "farm_xinxiangshicheng"
                            },
                            {
                                "key": "farm_xinxiangshicheng_exchange",
                                "def": false,
                                "desc": "farm_xinxiangshicheng_exchange"
                            },
                            {
                                "key": "app_farm_fanligou",
                                "def": false,
                                "desc": "app_farm_fanligou"
                            },
                            {
                                "key": "app_farm_jingjichang_gift",
                                "def": false,
                                "desc": "app_farm_jingjichang_gift"
                            },
                            {
                                "key": "app_farm_kuanggonghecheng",
                                "def": false,
                                "desc": "app_farm_kuanggonghecheng"
                            },
                            {
                                "key": "app_farm_libaotemai",
                                "def": false,
                                "desc": "app_farm_libaotemai"
                            },
                            {
                                "key": "app_farm_passport_normal",
                                "def": false,
                                "desc": "app_farm_passport_normal"
                            },
                            {
                                "key": "app_farm_passport_master",
                                "def": false,
                                "desc": "app_farm_passport_master"
                            },
                            {
                                "key": "app_farm_passport_normal_final",
                                "def": false,
                                "desc": "app_farm_passport_normal_final"
                            },
                            {
                                "key": "app_farm_passport_master_final",
                                "def": false,
                                "desc": "app_farm_passport_master_final"
                            },
                            {
                                "key": "app_farm_qiriqiyuanli",
                                "def": false,
                                "desc": "app_farm_qiriqiyuanli"
                            },
                            {
                                "key": "app_farm_update_gift",
                                "def": false,
                                "desc": "app_farm_update_gift"
                            },
                            {
                                "key": "app_farm_xingjue",
                                "def": false,
                                "desc": "app_farm_xingjue"
                            },
                            {
                                "key": "app_farm_xingkongqiyuan",
                                "def": false,
                                "desc": "app_farm_xingkongqiyuan"
                            },
                            {
                                "key": "app_farm_xingkongqiyuan_exchange",
                                "def": false,
                                "desc": "app_farm_xingkongqiyuan_exchange"
                            },
                            {
                                "key": "app_farm_xinniankuanggong",
                                "def": false,
                                "desc": "app_farm_xinniankuanggong"
                            },
                            {
                                "key": "app_farm_xinniankuanggong_get",
                                "def": false,
                                "desc": "app_farm_xinniankuanggong_get"
                            },
                            {
                                "key": "app_farm_xinniankuanggong_time_get",
                                "def": false,
                                "desc": "app_farm_xinniankuanggong_time_get"
                            },
                            {
                                "key": "app_farm_zhoulibao",
                                "def": false,
                                "desc": "app_farm_zhoulibao"
                            },
                            {
                                "key": "app_farm_activitymineunearth",
                                "def": false,
                                "desc": "app_farm_activitymineunearth"
                            },
                            {
                                "key": "pasture_vipdaygift",
                                "def": false,
                                "desc": "pasture_vipdaygift"
                            },
                            {
                                "key": "pasture_qiaoguanzi",
                                "def": false,
                                "desc": "pasture_qiaoguanzi"
                            },
                            {
                                "key": "pasture_yellow_gift",
                                "def": false,
                                "desc": "pasture_yellow_gift"
                            },
                            {
                                "key": "pasture_month_signin",
                                "def": false,
                                "desc": "pasture_month_signin"
                            },
                            {
                                "key": "pasture_jiugongge_signin",
                                "def": false,
                                "desc": "pasture_jiugongge_signin"
                            },
                            {
                                "key": "pasture_liangpiaoyueka",
                                "def": false,
                                "desc": "pasture_liangpiaoyueka"
                            },
                            {
                                "key": "pasture_yueduhuodong",
                                "def": false,
                                "desc": "pasture_yueduhuodong"
                            },
                            {
                                "key": "pasture_buchanggift",
                                "def": false,
                                "desc": "pasture_buchanggift"
                            },
                            {
                                "key": "pasture_bingxuediaoyu",
                                "def": false,
                                "desc": "pasture_bingxuediaoyu"
                            },
                            {
                                "key": "pasture_bingxuediaoyu_exchange",
                                "def": false,
                                "desc": "pasture_bingxuediaoyu_exchange"
                            },
                            {
                                "key": "pasture_xingzuoxingyunzhu",
                                "def": false,
                                "desc": "pasture_xingzuoxingyunzhu"
                            }
                        ]
                    }
                ]
            },
            {
                "id": "mod_3",
                "name": "农场",
                "features": [
                    {
                        "id": "feat_3",
                        "name": "农场",
                        "desc": "活动[戒]@2.7.1 — 农场 自动化模块",
                        "canonical": false,
                        "merged": [],
                        "keys": [
                            {
                                "key": "pasture_xingzuoxingyunzhu_exchange",
                                "def": false,
                                "desc": "pasture_xingzuoxingyunzhu_exchange"
                            },
                            {
                                "key": "pasture_sanridenglu",
                                "def": false,
                                "desc": "pasture_sanridenglu"
                            },
                            {
                                "key": "pasture_huoyuelibao",
                                "def": false,
                                "desc": "pasture_huoyuelibao"
                            },
                            {
                                "key": "pasture_richman",
                                "def": false,
                                "desc": "pasture_richman"
                            },
                            {
                                "key": "pasture_richman_exchange",
                                "def": false,
                                "desc": "pasture_richman_exchange"
                            },
                            {
                                "key": "pasture_qinlaomuchangzhu",
                                "def": false,
                                "desc": "pasture_qinlaomuchangzhu"
                            },
                            {
                                "key": "pasture_kuoqindemoli",
                                "def": false,
                                "desc": "pasture_kuoqindemoli"
                            },
                            {
                                "key": "pasture_kuoqindemoli_exchange",
                                "def": false,
                                "desc": "pasture_kuoqindemoli_exchange"
                            },
                            {
                                "key": "pasture_youyuanxunbao",
                                "def": false,
                                "desc": "pasture_youyuanxunbao"
                            },
                            {
                                "key": "pasture_youyuanxunbao_exchange",
                                "def": false,
                                "desc": "pasture_youyuanxunbao_exchange"
                            },
                            {
                                "key": "pasture_baohuhuanjing",
                                "def": false,
                                "desc": "pasture_baohuhuanjing"
                            },
                            {
                                "key": "pasture_baohuhuanjing_exchange",
                                "def": false,
                                "desc": "pasture_baohuhuanjing_exchange"
                            },
                            {
                                "key": "pasture_mofaxuetang",
                                "def": false,
                                "desc": "pasture_mofaxuetang"
                            },
                            {
                                "key": "pasture_mofaxuetang_exchange",
                                "def": false,
                                "desc": "pasture_mofaxuetang_exchange"
                            },
                            {
                                "key": "pasture_shenmitaoguan",
                                "def": false,
                                "desc": "pasture_shenmitaoguan"
                            },
                            {
                                "key": "pasture_shenmitaoguan_exchange",
                                "def": false,
                                "desc": "pasture_shenmitaoguan_exchange"
                            },
                            {
                                "key": "pasture_vipxingyunli",
                                "def": false,
                                "desc": "pasture_vipxingyunli"
                            },
                            {
                                "key": "pasture_labazhou",
                                "def": false,
                                "desc": "pasture_labazhou"
                            },
                            {
                                "key": "pasture_labazhou_exchange",
                                "def": false,
                                "desc": "pasture_labazhou_exchange"
                            },
                            {
                                "key": "pasture_jinglingchoujiang",
                                "def": false,
                                "desc": "pasture_jinglingchoujiang"
                            },
                            {
                                "key": "pasture_zhounianqingdian",
                                "def": false,
                                "desc": "pasture_zhounianqingdian"
                            },
                            {
                                "key": "pasture_xincunhongbao",
                                "def": false,
                                "desc": "pasture_xincunhongbao"
                            },
                            {
                                "key": "pasture_xincunhongbao_exchange",
                                "def": false,
                                "desc": "pasture_xincunhongbao_exchange"
                            },
                            {
                                "key": "pasture_jiyoupiao",
                                "def": false,
                                "desc": "pasture_jiyoupiao"
                            },
                            {
                                "key": "pasture_jiyoupiao_exchange",
                                "def": false,
                                "desc": "pasture_jiyoupiao_exchange"
                            },
                            {
                                "key": "pasture_kanchainahaoli",
                                "def": false,
                                "desc": "pasture_kanchainahaoli"
                            },
                            {
                                "key": "pasture_kanchainahaoli_exchange",
                                "def": false,
                                "desc": "pasture_kanchainahaoli_exchange"
                            },
                            {
                                "key": "pasture_xingyunxiaohaixing",
                                "def": false,
                                "desc": "pasture_xingyunxiaohaixing"
                            },
                            {
                                "key": "pasture_xingyunxiaohaixing_exchange",
                                "def": false,
                                "desc": "pasture_xingyunxiaohaixing_exchange"
                            },
                            {
                                "key": "pasture_jinglingmibao",
                                "def": false,
                                "desc": "pasture_jinglingmibao"
                            },
                            {
                                "key": "pasture_jinglingmibao_exchange",
                                "def": false,
                                "desc": "pasture_jinglingmibao_exchange"
                            },
                            {
                                "key": "pasture_vipgift",
                                "def": false,
                                "desc": "pasture_vipgift"
                            },
                            {
                                "key": "pasture_huanlefudai",
                                "def": false,
                                "desc": "pasture_huanlefudai"
                            },
                            {
                                "key": "pasture_huanlefudai_exchange",
                                "def": false,
                                "desc": "pasture_huanlefudai_exchange"
                            },
                            {
                                "key": "pasture_kuanghuanli",
                                "def": false,
                                "desc": "pasture_kuanghuanli"
                            },
                            {
                                "key": "pasture_christmas_luck_gift",
                                "def": false,
                                "desc": "pasture_christmas_luck_gift"
                            },
                            {
                                "key": "pasture_christmas_luck_gift_exchange",
                                "def": false,
                                "desc": "pasture_christmas_luck_gift_exchange"
                            },
                            {
                                "key": "pasture_shouhuo_shiguang",
                                "def": false,
                                "desc": "pasture_shouhuo_shiguang"
                            },
                            {
                                "key": "pasture_shouhuo_shiguang_exchange",
                                "def": false,
                                "desc": "pasture_shouhuo_shiguang_exchange"
                            },
                            {
                                "key": "pasture_lian_huan",
                                "def": false,
                                "desc": "pasture_lian_huan"
                            },
                            {
                                "key": "pasture_jing_ling_qi_yu",
                                "def": false,
                                "desc": "pasture_jing_ling_qi_yu"
                            }
                        ]
                    }
                ]
            },
            {
                "id": "mod_4",
                "name": "牧场",
                "features": [
                    {
                        "id": "feat_4",
                        "name": "牧场",
                        "desc": "活动[戒]@2.7.1 — 牧场 自动化模块",
                        "canonical": false,
                        "merged": [],
                        "keys": [
                            {
                                "key": "pasture_jing_ling_qi_yu_exchange",
                                "def": false,
                                "desc": "pasture_jing_ling_qi_yu_exchange"
                            },
                            {
                                "key": "pasture_biaoyanyueka",
                                "def": false,
                                "desc": "pasture_biaoyanyueka"
                            },
                            {
                                "key": "pasture_tianziweilie",
                                "def": false,
                                "desc": "pasture_tianziweilie"
                            },
                            {
                                "key": "pasture_quanefanli",
                                "def": false,
                                "desc": "pasture_quanefanli"
                            },
                            {
                                "key": "pasture_yulinglingzhu",
                                "def": false,
                                "desc": "pasture_yulinglingzhu"
                            },
                            {
                                "key": "app_farm_kaogushidai",
                                "def": false,
                                "desc": "app_farm_kaogushidai"
                            },
                            {
                                "key": "pasture_jinglingbaoku",
                                "def": false,
                                "desc": "pasture_jinglingbaoku"
                            },
                            {
                                "key": "farm_xingjubianliang",
                                "def": false,
                                "desc": "farm_xingjubianliang"
                            },
                            {
                                "key": "farm_xingjubianliang_exchange",
                                "def": false,
                                "desc": "farm_xingjubianliang_exchange"
                            },
                            {
                                "key": "pasture_weiduan_gift",
                                "def": false,
                                "desc": "pasture_weiduan_gift"
                            },
                            {
                                "key": "pasture_biaoyanentrance",
                                "def": false,
                                "desc": "pasture_biaoyanentrance"
                            },
                            {
                                "key": "app_farm_tangguo",
                                "def": false,
                                "desc": "app_farm_tangguo"
                            },
                            {
                                "key": "pasture_shouhuo_shiguang_lp",
                                "def": false,
                                "desc": "pasture_shouhuo_shiguang_lp"
                            },
                            {
                                "key": "farm_motianlun",
                                "def": false,
                                "desc": "farm_motianlun"
                            },
                            {
                                "key": "farm_zhouyifanpai",
                                "def": false,
                                "desc": "farm_zhouyifanpai"
                            },
                            {
                                "key": "app_farm_caibi",
                                "def": false,
                                "desc": "app_farm_caibi"
                            },
                            {
                                "key": "pasture_jubaopeng",
                                "def": false,
                                "desc": "pasture_jubaopeng"
                            },
                            {
                                "key": "pasture_yuedu",
                                "def": false,
                                "desc": "pasture_yuedu"
                            },
                            {
                                "key": "earlyWarningTips",
                                "def": false,
                                "desc": "earlyWarningTips"
                            },
                            {
                                "key": "app_farm_newyear",
                                "def": false,
                                "desc": "app_farm_newyear"
                            },
                            {
                                "key": "app_farm_fourteenqiandao",
                                "def": false,
                                "desc": "app_farm_fourteenqiandao"
                            },
                            {
                                "key": "farm_wuhuamixin",
                                "def": false,
                                "desc": "farm_wuhuamixin"
                            },
                            {
                                "key": "farm_wuhuamixin_exchange",
                                "def": false,
                                "desc": "farm_wuhuamixin_exchange"
                            },
                            {
                                "key": "pasture_springfestival",
                                "def": false,
                                "desc": "pasture_springfestival"
                            },
                            {
                                "key": "farm_yanlingchouka",
                                "def": false,
                                "desc": "farm_yanlingchouka"
                            },
                            {
                                "key": "farm_friend",
                                "def": false,
                                "desc": "farm_friend"
                            },
                            {
                                "key": "pasture_springfestival_exchange",
                                "def": false,
                                "desc": "pasture_springfestival_exchange"
                            },
                            {
                                "key": "farm_friend_no",
                                "def": false,
                                "desc": "farm_friend_no"
                            },
                            {
                                "key": "farm_yanlingchouka_free",
                                "def": false,
                                "desc": "farm_yanlingchouka_free"
                            },
                            {
                                "key": "farm_yanlingchouka_exchange",
                                "def": false,
                                "desc": "farm_yanlingchouka_exchange"
                            },
                            {
                                "key": "farm_spring",
                                "def": false,
                                "desc": "farm_spring"
                            },
                            {
                                "key": "app_farm_activitymineunearthChange",
                                "def": false,
                                "desc": "app_farm_activitymineunearthChange"
                            },
                            {
                                "key": "farm_jingzuanmijing",
                                "def": false,
                                "desc": "farm_jingzuanmijing"
                            },
                            {
                                "key": "farm_jingzuanmijing_exchange",
                                "def": false,
                                "desc": "farm_jingzuanmijing_exchange"
                            },
                            {
                                "key": "farm_lingshi",
                                "def": false,
                                "desc": "farm_lingshi"
                            },
                            {
                                "key": "farm_muguang",
                                "def": false,
                                "desc": "farm_muguang"
                            },
                            {
                                "key": "farm_muguang_exchange",
                                "def": false,
                                "desc": "farm_muguang_exchange"
                            },
                            {
                                "key": "farm_xingjubianliang_exchange_500",
                                "def": false,
                                "desc": "farm_xingjubianliang_exchange_500"
                            },
                            {
                                "key": "app_farm_jingding",
                                "def": false,
                                "desc": "app_farm_jingding"
                            },
                            {
                                "key": "app_farm_xfshl",
                                "def": false,
                                "desc": "app_farm_xfshl"
                            },
                            {
                                "key": "app_farm_ydczfl",
                                "def": false,
                                "desc": "app_farm_ydczfl"
                            }
                        ]
                    }
                ]
            },
            {
                "id": "mod_5",
                "name": "浮生若梦",
                "features": [
                    {
                        "id": "feat_5",
                        "name": "浮生若梦",
                        "desc": "活动[戒]@2.7.1 — 浮生若梦 自动化模块",
                        "canonical": false,
                        "merged": [],
                        "keys": [
                            {
                                "key": "app_farm_ydczfl_7000",
                                "def": false,
                                "desc": "app_farm_ydczfl_7000"
                            },
                            {
                                "key": "jing_ling_qi_yu_raffle",
                                "def": false,
                                "desc": "jing_ling_qi_yu_raffle"
                            },
                            {
                                "key": "farm_yanling",
                                "def": false,
                                "desc": "farm_yanling"
                            },
                            {
                                "key": "app_farm_goldvein",
                                "def": false,
                                "desc": "app_farm_goldvein"
                            },
                            {
                                "key": "farm_mofachi",
                                "def": false,
                                "desc": "farm_mofachi"
                            },
                            {
                                "key": "farm_hualingmijing",
                                "def": false,
                                "desc": "farm_hualingmijing"
                            },
                            {
                                "key": "pasture_superraceweek",
                                "def": false,
                                "desc": "pasture_superraceweek"
                            },
                            {
                                "key": "fsrm",
                                "def": {
                                    "enable": false,
                                    "auto_search": false,
                                    "invite_qq_list": "",
                                    "agree_model": 0
                                },
                                "desc": "fsrm"
                            },
                            {
                                "key": "sjms",
                                "def": {
                                    "enable": false,
                                    "free": false,
                                    "cook": false,
                                    "xunzhang": false,
                                    "meishi": false,
                                    "map": false,
                                    "cook_area": [
                                        1,
                                        2
                                    ]
                                },
                                "desc": "sjms"
                            },
                            {
                                "key": "yylm",
                                "def": {
                                    "enable": false,
                                    "auto_get": false,
                                    "auto_get_rank_gift": false,
                                    "auto_jump": false,
                                    "invite_qq_list": "",
                                    "agree_model": 0
                                },
                                "desc": "yylm"
                            },
                            {
                                "key": "selectedVersion",
                                "def": false,
                                "desc": "selectedVersion"
                            },
                            {
                                "key": "shark.rule.app_farm_activitymineunearth",
                                "def": false,
                                "desc": "shark.rule.app_farm_activitymineunearth"
                            },
                            {
                                "key": "shark.rule.app_farm_activitymineunearthChange",
                                "def": false,
                                "desc": "shark.rule.app_farm_activitymineunearthChange"
                            },
                            {
                                "key": "shark.rule.app_farm_bojinmine",
                                "def": false,
                                "desc": "shark.rule.app_farm_bojinmine"
                            },
                            {
                                "key": "shark.rule.app_farm_caibi",
                                "def": false,
                                "desc": "shark.rule.app_farm_caibi"
                            },
                            {
                                "key": "shark.rule.app_farm_dafuweng",
                                "def": false,
                                "desc": "shark.rule.app_farm_dafuweng"
                            },
                            {
                                "key": "shark.rule.app_farm_dafuweng_exchange",
                                "def": false,
                                "desc": "shark.rule.app_farm_dafuweng_exchange"
                            },
                            {
                                "key": "shark.rule.app_farm_fanligou",
                                "def": false,
                                "desc": "shark.rule.app_farm_fanligou"
                            },
                            {
                                "key": "shark.rule.app_farm_fourteenqiandao",
                                "def": false,
                                "desc": "shark.rule.app_farm_fourteenqiandao"
                            },
                            {
                                "key": "shark.rule.app_farm_goldvein",
                                "def": false,
                                "desc": "shark.rule.app_farm_goldvein"
                            },
                            {
                                "key": "shark.rule.app_farm_jingding",
                                "def": false,
                                "desc": "shark.rule.app_farm_jingding"
                            },
                            {
                                "key": "shark.rule.app_farm_jingjichang_gift",
                                "def": false,
                                "desc": "shark.rule.app_farm_jingjichang_gift"
                            },
                            {
                                "key": "shark.rule.app_farm_kaogushidai",
                                "def": false,
                                "desc": "shark.rule.app_farm_kaogushidai"
                            },
                            {
                                "key": "shark.rule.app_farm_kuanggonghecheng",
                                "def": false,
                                "desc": "shark.rule.app_farm_kuanggonghecheng"
                            },
                            {
                                "key": "shark.rule.app_farm_libaotemai",
                                "def": false,
                                "desc": "shark.rule.app_farm_libaotemai"
                            },
                            {
                                "key": "shark.rule.app_farm_newyear",
                                "def": false,
                                "desc": "shark.rule.app_farm_newyear"
                            },
                            {
                                "key": "shark.rule.app_farm_partConversion",
                                "def": false,
                                "desc": "shark.rule.app_farm_partConversion"
                            },
                            {
                                "key": "shark.rule.app_farm_partConversionExchange",
                                "def": false,
                                "desc": "shark.rule.app_farm_partConversionExchange"
                            },
                            {
                                "key": "shark.rule.app_farm_passport_master",
                                "def": false,
                                "desc": "shark.rule.app_farm_passport_master"
                            },
                            {
                                "key": "shark.rule.app_farm_passport_master_final",
                                "def": false,
                                "desc": "shark.rule.app_farm_passport_master_final"
                            },
                            {
                                "key": "shark.rule.app_farm_passport_normal",
                                "def": false,
                                "desc": "shark.rule.app_farm_passport_normal"
                            },
                            {
                                "key": "shark.rule.app_farm_passport_normal_final",
                                "def": false,
                                "desc": "shark.rule.app_farm_passport_normal_final"
                            },
                            {
                                "key": "shark.rule.app_farm_qiriqiyuanli",
                                "def": false,
                                "desc": "shark.rule.app_farm_qiriqiyuanli"
                            },
                            {
                                "key": "shark.rule.app_farm_tangguo",
                                "def": false,
                                "desc": "shark.rule.app_farm_tangguo"
                            },
                            {
                                "key": "shark.rule.app_farm_update_gift",
                                "def": false,
                                "desc": "shark.rule.app_farm_update_gift"
                            },
                            {
                                "key": "shark.rule.app_farm_xfshl",
                                "def": false,
                                "desc": "shark.rule.app_farm_xfshl"
                            },
                            {
                                "key": "shark.rule.app_farm_xingjue",
                                "def": false,
                                "desc": "shark.rule.app_farm_xingjue"
                            },
                            {
                                "key": "shark.rule.app_farm_xingkongqiyuan",
                                "def": false,
                                "desc": "shark.rule.app_farm_xingkongqiyuan"
                            },
                            {
                                "key": "shark.rule.app_farm_xingkongqiyuan_exchange",
                                "def": false,
                                "desc": "shark.rule.app_farm_xingkongqiyuan_exchange"
                            },
                            {
                                "key": "shark.rule.app_farm_xinniankuanggong",
                                "def": false,
                                "desc": "shark.rule.app_farm_xinniankuanggong"
                            },
                            {
                                "key": "shark.rule.app_farm_xinniankuanggong_get",
                                "def": false,
                                "desc": "shark.rule.app_farm_xinniankuanggong_get"
                            }
                        ]
                    }
                ]
            },
            {
                "id": "mod_6",
                "name": "鱼跃龙门",
                "features": [
                    {
                        "id": "feat_6",
                        "name": "鱼跃龙门",
                        "desc": "活动[戒]@2.7.1 — 鱼跃龙门 自动化模块",
                        "canonical": false,
                        "merged": [],
                        "keys": [
                            {
                                "key": "shark.rule.app_farm_xinniankuanggong_time_get",
                                "def": false,
                                "desc": "shark.rule.app_farm_xinniankuanggong_time_get"
                            },
                            {
                                "key": "shark.rule.app_farm_ydczfl",
                                "def": false,
                                "desc": "shark.rule.app_farm_ydczfl"
                            },
                            {
                                "key": "shark.rule.app_farm_ydczfl_7000",
                                "def": false,
                                "desc": "shark.rule.app_farm_ydczfl_7000"
                            },
                            {
                                "key": "shark.rule.app_farm_zhoulibao",
                                "def": false,
                                "desc": "shark.rule.app_farm_zhoulibao"
                            },
                            {
                                "key": "shark.rule.earlyWarningTips",
                                "def": false,
                                "desc": "shark.rule.earlyWarningTips"
                            },
                            {
                                "key": "shark.rule.farm_buchanggift",
                                "def": false,
                                "desc": "shark.rule.farm_buchanggift"
                            },
                            {
                                "key": "shark.rule.farm_buchanggift2",
                                "def": false,
                                "desc": "shark.rule.farm_buchanggift2"
                            },
                            {
                                "key": "shark.rule.farm_buyubuling",
                                "def": false,
                                "desc": "shark.rule.farm_buyubuling"
                            },
                            {
                                "key": "shark.rule.farm_dengjilibao",
                                "def": false,
                                "desc": "shark.rule.farm_dengjilibao"
                            },
                            {
                                "key": "shark.rule.farm_fangtiandeng",
                                "def": false,
                                "desc": "shark.rule.farm_fangtiandeng"
                            },
                            {
                                "key": "shark.rule.farm_fangtiandeng_exchange",
                                "def": false,
                                "desc": "shark.rule.farm_fangtiandeng_exchange"
                            },
                            {
                                "key": "shark.rule.farm_fangyanhua",
                                "def": false,
                                "desc": "shark.rule.farm_fangyanhua"
                            },
                            {
                                "key": "shark.rule.farm_fangyanhua_exchange",
                                "def": false,
                                "desc": "shark.rule.farm_fangyanhua_exchange"
                            },
                            {
                                "key": "shark.rule.farm_fengshouhaoli",
                                "def": false,
                                "desc": "shark.rule.farm_fengshouhaoli"
                            },
                            {
                                "key": "shark.rule.farm_fengshouhaoli_exchange",
                                "def": false,
                                "desc": "shark.rule.farm_fengshouhaoli_exchange"
                            },
                            {
                                "key": "shark.rule.farm_friend",
                                "def": false,
                                "desc": "shark.rule.farm_friend"
                            },
                            {
                                "key": "shark.rule.farm_friend_no",
                                "def": false,
                                "desc": "shark.rule.farm_friend_no"
                            },
                            {
                                "key": "shark.rule.farm_hualingmijing",
                                "def": false,
                                "desc": "shark.rule.farm_hualingmijing"
                            },
                            {
                                "key": "shark.rule.farm_huanlefudai",
                                "def": false,
                                "desc": "shark.rule.farm_huanlefudai"
                            },
                            {
                                "key": "shark.rule.farm_huanlefudai_exchange",
                                "def": false,
                                "desc": "shark.rule.farm_huanlefudai_exchange"
                            },
                            {
                                "key": "shark.rule.farm_huoyuelibao",
                                "def": false,
                                "desc": "shark.rule.farm_huoyuelibao"
                            },
                            {
                                "key": "shark.rule.farm_jianglibuling",
                                "def": false,
                                "desc": "shark.rule.farm_jianglibuling"
                            },
                            {
                                "key": "shark.rule.farm_jingzuanmijing",
                                "def": false,
                                "desc": "shark.rule.farm_jingzuanmijing"
                            },
                            {
                                "key": "shark.rule.farm_jingzuanmijing_exchange",
                                "def": false,
                                "desc": "shark.rule.farm_jingzuanmijing_exchange"
                            },
                            {
                                "key": "shark.rule.farm_jingzuanyueka",
                                "def": false,
                                "desc": "shark.rule.farm_jingzuanyueka"
                            },
                            {
                                "key": "shark.rule.farm_lameixiang",
                                "def": false,
                                "desc": "shark.rule.farm_lameixiang"
                            },
                            {
                                "key": "shark.rule.farm_lameixiang_exchange",
                                "def": false,
                                "desc": "shark.rule.farm_lameixiang_exchange"
                            },
                            {
                                "key": "shark.rule.farm_lingshi",
                                "def": false,
                                "desc": "shark.rule.farm_lingshi"
                            },
                            {
                                "key": "shark.rule.farm_mofachi",
                                "def": false,
                                "desc": "shark.rule.farm_mofachi"
                            },
                            {
                                "key": "shark.rule.farm_month_signin",
                                "def": false,
                                "desc": "shark.rule.farm_month_signin"
                            },
                            {
                                "key": "shark.rule.farm_motianlun",
                                "def": false,
                                "desc": "shark.rule.farm_motianlun"
                            },
                            {
                                "key": "shark.rule.farm_muguang",
                                "def": false,
                                "desc": "shark.rule.farm_muguang"
                            },
                            {
                                "key": "shark.rule.farm_muguang_exchange",
                                "def": false,
                                "desc": "shark.rule.farm_muguang_exchange"
                            },
                            {
                                "key": "shark.rule.farm_passport_master",
                                "def": false,
                                "desc": "shark.rule.farm_passport_master"
                            },
                            {
                                "key": "shark.rule.farm_passport_master_final",
                                "def": false,
                                "desc": "shark.rule.farm_passport_master_final"
                            },
                            {
                                "key": "shark.rule.farm_passport_normal",
                                "def": false,
                                "desc": "shark.rule.farm_passport_normal"
                            },
                            {
                                "key": "shark.rule.farm_passport_normal_final",
                                "def": false,
                                "desc": "shark.rule.farm_passport_normal_final"
                            },
                            {
                                "key": "shark.rule.farm_sevenqiandao",
                                "def": false,
                                "desc": "shark.rule.farm_sevenqiandao"
                            },
                            {
                                "key": "shark.rule.farm_shenbingxianshi",
                                "def": false,
                                "desc": "shark.rule.farm_shenbingxianshi"
                            },
                            {
                                "key": "shark.rule.farm_shouweipeiyang",
                                "def": false,
                                "desc": "shark.rule.farm_shouweipeiyang"
                            },
                            {
                                "key": "shark.rule.farm_showweijinjie",
                                "def": false,
                                "desc": "shark.rule.farm_showweijinjie"
                            }
                        ]
                    }
                ]
            },
            {
                "id": "mod_7",
                "name": "舌尖美食",
                "features": [
                    {
                        "id": "feat_7",
                        "name": "舌尖美食",
                        "desc": "活动[戒]@2.7.1 — 舌尖美食 自动化模块",
                        "canonical": false,
                        "merged": [],
                        "keys": [
                            {
                                "key": "shark.rule.farm_showweijinjie2",
                                "def": false,
                                "desc": "shark.rule.farm_showweijinjie2"
                            },
                            {
                                "key": "shark.rule.farm_showweijinjie2_exchange",
                                "def": false,
                                "desc": "shark.rule.farm_showweijinjie2_exchange"
                            },
                            {
                                "key": "shark.rule.farm_showweijinjie3",
                                "def": false,
                                "desc": "shark.rule.farm_showweijinjie3"
                            },
                            {
                                "key": "shark.rule.farm_showweijinjie3_exchange",
                                "def": false,
                                "desc": "shark.rule.farm_showweijinjie3_exchange"
                            },
                            {
                                "key": "shark.rule.farm_spring",
                                "def": false,
                                "desc": "shark.rule.farm_spring"
                            },
                            {
                                "key": "shark.rule.farm_tansuotaohuayuan",
                                "def": false,
                                "desc": "shark.rule.farm_tansuotaohuayuan"
                            },
                            {
                                "key": "shark.rule.farm_tansuotaohuayuan_exchange",
                                "def": false,
                                "desc": "shark.rule.farm_tansuotaohuayuan_exchange"
                            },
                            {
                                "key": "shark.rule.farm_tongnianjiyi",
                                "def": false,
                                "desc": "shark.rule.farm_tongnianjiyi"
                            },
                            {
                                "key": "shark.rule.farm_tongnianjiyi_exchange",
                                "def": false,
                                "desc": "shark.rule.farm_tongnianjiyi_exchange"
                            },
                            {
                                "key": "shark.rule.farm_vipdaygift",
                                "def": false,
                                "desc": "shark.rule.farm_vipdaygift"
                            },
                            {
                                "key": "shark.rule.farm_vipgift",
                                "def": false,
                                "desc": "shark.rule.farm_vipgift"
                            },
                            {
                                "key": "shark.rule.farm_weiduan_week_gift",
                                "def": false,
                                "desc": "shark.rule.farm_weiduan_week_gift"
                            },
                            {
                                "key": "shark.rule.farm_wuhuamixin",
                                "def": false,
                                "desc": "shark.rule.farm_wuhuamixin"
                            },
                            {
                                "key": "shark.rule.farm_wuhuamixin_exchange",
                                "def": false,
                                "desc": "shark.rule.farm_wuhuamixin_exchange"
                            },
                            {
                                "key": "shark.rule.farm_xianhuangdianjiang",
                                "def": false,
                                "desc": "shark.rule.farm_xianhuangdianjiang"
                            },
                            {
                                "key": "shark.rule.farm_xianhuangdianjiang_bet",
                                "def": false,
                                "desc": "shark.rule.farm_xianhuangdianjiang_bet"
                            },
                            {
                                "key": "shark.rule.farm_xianhuangdianjiang_exchange",
                                "def": false,
                                "desc": "shark.rule.farm_xianhuangdianjiang_exchange"
                            },
                            {
                                "key": "shark.rule.farm_xincunhongbao",
                                "def": false,
                                "desc": "shark.rule.farm_xincunhongbao"
                            },
                            {
                                "key": "shark.rule.farm_xincunhongbao_exchange",
                                "def": false,
                                "desc": "shark.rule.farm_xincunhongbao_exchange"
                            },
                            {
                                "key": "shark.rule.farm_xingjubianliang",
                                "def": false,
                                "desc": "shark.rule.farm_xingjubianliang"
                            },
                            {
                                "key": "shark.rule.farm_xingjubianliang_exchange",
                                "def": false,
                                "desc": "shark.rule.farm_xingjubianliang_exchange"
                            },
                            {
                                "key": "shark.rule.farm_xingjubianliang_exchange_500",
                                "def": false,
                                "desc": "shark.rule.farm_xingjubianliang_exchange_500"
                            },
                            {
                                "key": "shark.rule.farm_xinxiangshicheng",
                                "def": false,
                                "desc": "shark.rule.farm_xinxiangshicheng"
                            },
                            {
                                "key": "shark.rule.farm_xinxiangshicheng_exchange",
                                "def": false,
                                "desc": "shark.rule.farm_xinxiangshicheng_exchange"
                            },
                            {
                                "key": "shark.rule.farm_yanling",
                                "def": false,
                                "desc": "shark.rule.farm_yanling"
                            },
                            {
                                "key": "shark.rule.farm_yanlingchouka",
                                "def": false,
                                "desc": "shark.rule.farm_yanlingchouka"
                            },
                            {
                                "key": "shark.rule.farm_yanlingchouka_exchange",
                                "def": false,
                                "desc": "shark.rule.farm_yanlingchouka_exchange"
                            },
                            {
                                "key": "shark.rule.farm_yanlingchouka_free",
                                "def": false,
                                "desc": "shark.rule.farm_yanlingchouka_free"
                            },
                            {
                                "key": "shark.rule.farm_yellow_gift",
                                "def": false,
                                "desc": "shark.rule.farm_yellow_gift"
                            },
                            {
                                "key": "shark.rule.farm_yuedulibao",
                                "def": false,
                                "desc": "shark.rule.farm_yuedulibao"
                            },
                            {
                                "key": "shark.rule.farm_zhaocaimao",
                                "def": false,
                                "desc": "shark.rule.farm_zhaocaimao"
                            },
                            {
                                "key": "shark.rule.farm_zhoukouling",
                                "def": false,
                                "desc": "shark.rule.farm_zhoukouling"
                            },
                            {
                                "key": "shark.rule.farm_zhouyifanpai",
                                "def": false,
                                "desc": "shark.rule.farm_zhouyifanpai"
                            },
                            {
                                "key": "shark.rule.farm_zhuanzhuanle",
                                "def": false,
                                "desc": "shark.rule.farm_zhuanzhuanle"
                            },
                            {
                                "key": "shark.rule.farm_zhuanzhuanle_exchange",
                                "def": false,
                                "desc": "shark.rule.farm_zhuanzhuanle_exchange"
                            },
                            {
                                "key": "shark.rule.farm_zhuanzhuanle_exchangeon20",
                                "def": false,
                                "desc": "shark.rule.farm_zhuanzhuanle_exchangeon20"
                            },
                            {
                                "key": "shark.rule.fsrm.agree_model",
                                "def": false,
                                "desc": "shark.rule.fsrm.agree_model"
                            },
                            {
                                "key": "shark.rule.fsrm.auto_search",
                                "def": false,
                                "desc": "shark.rule.fsrm.auto_search"
                            },
                            {
                                "key": "shark.rule.fsrm.enable",
                                "def": false,
                                "desc": "shark.rule.fsrm.enable"
                            },
                            {
                                "key": "shark.rule.fsrm.invite_qq_list",
                                "def": false,
                                "desc": "shark.rule.fsrm.invite_qq_list"
                            },
                            {
                                "key": "shark.rule.jing_ling_qi_yu_raffle",
                                "def": false,
                                "desc": "shark.rule.jing_ling_qi_yu_raffle"
                            }
                        ]
                    }
                ]
            },
            {
                "id": "mod_8",
                "name": "更新日志",
                "features": [
                    {
                        "id": "feat_8",
                        "name": "更新日志",
                        "desc": "活动[戒]@2.7.1 — 更新日志 自动化模块",
                        "canonical": false,
                        "merged": [],
                        "keys": [
                            {
                                "key": "shark.rule.pasture_baohuhuanjing",
                                "def": false,
                                "desc": "shark.rule.pasture_baohuhuanjing"
                            },
                            {
                                "key": "shark.rule.pasture_baohuhuanjing_exchange",
                                "def": false,
                                "desc": "shark.rule.pasture_baohuhuanjing_exchange"
                            },
                            {
                                "key": "shark.rule.pasture_biaoyanentrance",
                                "def": false,
                                "desc": "shark.rule.pasture_biaoyanentrance"
                            },
                            {
                                "key": "shark.rule.pasture_biaoyanyueka",
                                "def": false,
                                "desc": "shark.rule.pasture_biaoyanyueka"
                            },
                            {
                                "key": "shark.rule.pasture_bingxuediaoyu",
                                "def": false,
                                "desc": "shark.rule.pasture_bingxuediaoyu"
                            },
                            {
                                "key": "shark.rule.pasture_bingxuediaoyu_exchange",
                                "def": false,
                                "desc": "shark.rule.pasture_bingxuediaoyu_exchange"
                            },
                            {
                                "key": "shark.rule.pasture_buchanggift",
                                "def": false,
                                "desc": "shark.rule.pasture_buchanggift"
                            },
                            {
                                "key": "shark.rule.pasture_christmas_luck_gift",
                                "def": false,
                                "desc": "shark.rule.pasture_christmas_luck_gift"
                            },
                            {
                                "key": "shark.rule.pasture_christmas_luck_gift_exchange",
                                "def": false,
                                "desc": "shark.rule.pasture_christmas_luck_gift_exchange"
                            },
                            {
                                "key": "shark.rule.pasture_huanlefudai",
                                "def": false,
                                "desc": "shark.rule.pasture_huanlefudai"
                            },
                            {
                                "key": "shark.rule.pasture_huanlefudai_exchange",
                                "def": false,
                                "desc": "shark.rule.pasture_huanlefudai_exchange"
                            },
                            {
                                "key": "shark.rule.pasture_huoyuelibao",
                                "def": false,
                                "desc": "shark.rule.pasture_huoyuelibao"
                            },
                            {
                                "key": "shark.rule.pasture_jing_ling_qi_yu",
                                "def": false,
                                "desc": "shark.rule.pasture_jing_ling_qi_yu"
                            },
                            {
                                "key": "shark.rule.pasture_jing_ling_qi_yu_exchange",
                                "def": false,
                                "desc": "shark.rule.pasture_jing_ling_qi_yu_exchange"
                            },
                            {
                                "key": "shark.rule.pasture_jinglingbaoku",
                                "def": false,
                                "desc": "shark.rule.pasture_jinglingbaoku"
                            },
                            {
                                "key": "shark.rule.pasture_jinglingchoujiang",
                                "def": false,
                                "desc": "shark.rule.pasture_jinglingchoujiang"
                            },
                            {
                                "key": "shark.rule.pasture_jinglingmibao",
                                "def": false,
                                "desc": "shark.rule.pasture_jinglingmibao"
                            },
                            {
                                "key": "shark.rule.pasture_jinglingmibao_exchange",
                                "def": false,
                                "desc": "shark.rule.pasture_jinglingmibao_exchange"
                            },
                            {
                                "key": "shark.rule.pasture_jiugongge_signin",
                                "def": false,
                                "desc": "shark.rule.pasture_jiugongge_signin"
                            },
                            {
                                "key": "shark.rule.pasture_jiyoupiao",
                                "def": false,
                                "desc": "shark.rule.pasture_jiyoupiao"
                            },
                            {
                                "key": "shark.rule.pasture_jiyoupiao_exchange",
                                "def": false,
                                "desc": "shark.rule.pasture_jiyoupiao_exchange"
                            },
                            {
                                "key": "shark.rule.pasture_jubaopeng",
                                "def": false,
                                "desc": "shark.rule.pasture_jubaopeng"
                            },
                            {
                                "key": "shark.rule.pasture_kanchainahaoli",
                                "def": false,
                                "desc": "shark.rule.pasture_kanchainahaoli"
                            },
                            {
                                "key": "shark.rule.pasture_kanchainahaoli_exchange",
                                "def": false,
                                "desc": "shark.rule.pasture_kanchainahaoli_exchange"
                            },
                            {
                                "key": "shark.rule.pasture_kuanghuanli",
                                "def": false,
                                "desc": "shark.rule.pasture_kuanghuanli"
                            },
                            {
                                "key": "shark.rule.pasture_kuoqindemoli",
                                "def": false,
                                "desc": "shark.rule.pasture_kuoqindemoli"
                            },
                            {
                                "key": "shark.rule.pasture_kuoqindemoli_exchange",
                                "def": false,
                                "desc": "shark.rule.pasture_kuoqindemoli_exchange"
                            },
                            {
                                "key": "shark.rule.pasture_labazhou",
                                "def": false,
                                "desc": "shark.rule.pasture_labazhou"
                            },
                            {
                                "key": "shark.rule.pasture_labazhou_exchange",
                                "def": false,
                                "desc": "shark.rule.pasture_labazhou_exchange"
                            },
                            {
                                "key": "shark.rule.pasture_lian_huan",
                                "def": false,
                                "desc": "shark.rule.pasture_lian_huan"
                            },
                            {
                                "key": "shark.rule.pasture_liangpiaoyueka",
                                "def": false,
                                "desc": "shark.rule.pasture_liangpiaoyueka"
                            },
                            {
                                "key": "shark.rule.pasture_mofaxuetang",
                                "def": false,
                                "desc": "shark.rule.pasture_mofaxuetang"
                            },
                            {
                                "key": "shark.rule.pasture_mofaxuetang_exchange",
                                "def": false,
                                "desc": "shark.rule.pasture_mofaxuetang_exchange"
                            },
                            {
                                "key": "shark.rule.pasture_month_signin",
                                "def": false,
                                "desc": "shark.rule.pasture_month_signin"
                            },
                            {
                                "key": "shark.rule.pasture_qiaoguanzi",
                                "def": false,
                                "desc": "shark.rule.pasture_qiaoguanzi"
                            },
                            {
                                "key": "shark.rule.pasture_qinlaomuchangzhu",
                                "def": false,
                                "desc": "shark.rule.pasture_qinlaomuchangzhu"
                            },
                            {
                                "key": "shark.rule.pasture_quanefanli",
                                "def": false,
                                "desc": "shark.rule.pasture_quanefanli"
                            },
                            {
                                "key": "shark.rule.pasture_richman",
                                "def": false,
                                "desc": "shark.rule.pasture_richman"
                            },
                            {
                                "key": "shark.rule.pasture_richman_exchange",
                                "def": false,
                                "desc": "shark.rule.pasture_richman_exchange"
                            },
                            {
                                "key": "shark.rule.pasture_sanridenglu",
                                "def": false,
                                "desc": "shark.rule.pasture_sanridenglu"
                            },
                            {
                                "key": "shark.rule.pasture_shenmitaoguan",
                                "def": false,
                                "desc": "shark.rule.pasture_shenmitaoguan"
                            }
                        ]
                    }
                ]
            },
            {
                "id": "mod_9",
                "name": "赞赏",
                "features": [
                    {
                        "id": "feat_9",
                        "name": "赞赏",
                        "desc": "活动[戒]@2.7.1 — 赞赏 自动化模块",
                        "canonical": false,
                        "merged": [],
                        "keys": [
                            {
                                "key": "shark.rule.pasture_shenmitaoguan_exchange",
                                "def": false,
                                "desc": "shark.rule.pasture_shenmitaoguan_exchange"
                            },
                            {
                                "key": "shark.rule.pasture_shouhuo_shiguang",
                                "def": false,
                                "desc": "shark.rule.pasture_shouhuo_shiguang"
                            },
                            {
                                "key": "shark.rule.pasture_shouhuo_shiguang_exchange",
                                "def": false,
                                "desc": "shark.rule.pasture_shouhuo_shiguang_exchange"
                            },
                            {
                                "key": "shark.rule.pasture_shouhuo_shiguang_list",
                                "def": false,
                                "desc": "shark.rule.pasture_shouhuo_shiguang_list"
                            },
                            {
                                "key": "shark.rule.pasture_shouhuo_shiguang_lp",
                                "def": false,
                                "desc": "shark.rule.pasture_shouhuo_shiguang_lp"
                            },
                            {
                                "key": "shark.rule.pasture_springfestival",
                                "def": false,
                                "desc": "shark.rule.pasture_springfestival"
                            },
                            {
                                "key": "shark.rule.pasture_springfestival_exchange",
                                "def": false,
                                "desc": "shark.rule.pasture_springfestival_exchange"
                            },
                            {
                                "key": "shark.rule.pasture_superraceweek",
                                "def": false,
                                "desc": "shark.rule.pasture_superraceweek"
                            },
                            {
                                "key": "shark.rule.pasture_tianziweilie",
                                "def": false,
                                "desc": "shark.rule.pasture_tianziweilie"
                            },
                            {
                                "key": "shark.rule.pasture_vipdaygift",
                                "def": false,
                                "desc": "shark.rule.pasture_vipdaygift"
                            },
                            {
                                "key": "shark.rule.pasture_vipgift",
                                "def": false,
                                "desc": "shark.rule.pasture_vipgift"
                            },
                            {
                                "key": "shark.rule.pasture_vipxingyunli",
                                "def": false,
                                "desc": "shark.rule.pasture_vipxingyunli"
                            },
                            {
                                "key": "shark.rule.pasture_weiduan_gift",
                                "def": false,
                                "desc": "shark.rule.pasture_weiduan_gift"
                            },
                            {
                                "key": "shark.rule.pasture_xincunhongbao",
                                "def": false,
                                "desc": "shark.rule.pasture_xincunhongbao"
                            },
                            {
                                "key": "shark.rule.pasture_xincunhongbao_exchange",
                                "def": false,
                                "desc": "shark.rule.pasture_xincunhongbao_exchange"
                            },
                            {
                                "key": "shark.rule.pasture_xingyunxiaohaixing",
                                "def": false,
                                "desc": "shark.rule.pasture_xingyunxiaohaixing"
                            },
                            {
                                "key": "shark.rule.pasture_xingyunxiaohaixing_exchange",
                                "def": false,
                                "desc": "shark.rule.pasture_xingyunxiaohaixing_exchange"
                            },
                            {
                                "key": "shark.rule.pasture_xingzuoxingyunzhu",
                                "def": false,
                                "desc": "shark.rule.pasture_xingzuoxingyunzhu"
                            },
                            {
                                "key": "shark.rule.pasture_xingzuoxingyunzhu_exchange",
                                "def": false,
                                "desc": "shark.rule.pasture_xingzuoxingyunzhu_exchange"
                            },
                            {
                                "key": "shark.rule.pasture_yellow_gift",
                                "def": false,
                                "desc": "shark.rule.pasture_yellow_gift"
                            },
                            {
                                "key": "shark.rule.pasture_youyuanxunbao",
                                "def": false,
                                "desc": "shark.rule.pasture_youyuanxunbao"
                            },
                            {
                                "key": "shark.rule.pasture_youyuanxunbao_exchange",
                                "def": false,
                                "desc": "shark.rule.pasture_youyuanxunbao_exchange"
                            },
                            {
                                "key": "shark.rule.pasture_yuedu",
                                "def": false,
                                "desc": "shark.rule.pasture_yuedu"
                            },
                            {
                                "key": "shark.rule.pasture_yueduhuodong",
                                "def": false,
                                "desc": "shark.rule.pasture_yueduhuodong"
                            },
                            {
                                "key": "shark.rule.pasture_yulinglingzhu",
                                "def": false,
                                "desc": "shark.rule.pasture_yulinglingzhu"
                            },
                            {
                                "key": "shark.rule.pasture_zhounianqingdian",
                                "def": false,
                                "desc": "shark.rule.pasture_zhounianqingdian"
                            },
                            {
                                "key": "shark.rule.sjms.cook",
                                "def": false,
                                "desc": "shark.rule.sjms.cook"
                            },
                            {
                                "key": "shark.rule.sjms.cook_area",
                                "def": false,
                                "desc": "shark.rule.sjms.cook_area"
                            },
                            {
                                "key": "shark.rule.sjms.enable",
                                "def": false,
                                "desc": "shark.rule.sjms.enable"
                            },
                            {
                                "key": "shark.rule.sjms.free",
                                "def": false,
                                "desc": "shark.rule.sjms.free"
                            },
                            {
                                "key": "shark.rule.sjms.map",
                                "def": false,
                                "desc": "shark.rule.sjms.map"
                            },
                            {
                                "key": "shark.rule.sjms.meishi",
                                "def": false,
                                "desc": "shark.rule.sjms.meishi"
                            },
                            {
                                "key": "shark.rule.sjms.xunzhang",
                                "def": false,
                                "desc": "shark.rule.sjms.xunzhang"
                            },
                            {
                                "key": "shark.rule.yylm.agree_model",
                                "def": false,
                                "desc": "shark.rule.yylm.agree_model"
                            },
                            {
                                "key": "shark.rule.yylm.auto_get",
                                "def": false,
                                "desc": "shark.rule.yylm.auto_get"
                            },
                            {
                                "key": "shark.rule.yylm.auto_get_rank_gift",
                                "def": false,
                                "desc": "shark.rule.yylm.auto_get_rank_gift"
                            },
                            {
                                "key": "shark.rule.yylm.auto_jump",
                                "def": false,
                                "desc": "shark.rule.yylm.auto_jump"
                            },
                            {
                                "key": "shark.rule.yylm.enable",
                                "def": false,
                                "desc": "shark.rule.yylm.enable"
                            },
                            {
                                "key": "shark.rule.yylm.invite_qq_list",
                                "def": false,
                                "desc": "shark.rule.yylm.invite_qq_list"
                            },
                            {
                                "key": "viewName",
                                "def": false,
                                "desc": "viewName"
                            }
                        ]
                    }
                ]
            }
        ],
        "dedupNotes": "通用活动项并入「农•活动[番茄]」，独立保留预警/浮生若梦等扩展开关"
    },
    {
        "id": "潜艇自动化_柠檬_1_0_8",
        "plugin": "潜艇自动化",
        "dir": "潜艇自动化[柠檬]@1.0.8",
        "author": "柠檬",
        "version": "1.0.8",
        "domain": "farm",
        "description": "推荐自动派遣模式!",
        "restart": "random",
        "order": null,
        "spz": "潜艇自动化[柠檬]@1.0.8.spz",
        "sha256": "4fc08f8763ce00ae326b0d13c8cda86432ba4caf0a0034f8691db4499491fe06",
        "cgiEndpoints": [
            "{!nc}exchange",
            "{!nc}query"
        ],
        "defaultRule": {
            "mainSwitch": 1,
            "runMode": 2,
            "oilSwitch": [],
            "keepPaidWrench": "",
            "oresLength": 0,
            "orderMinCoin": "",
            "orderMinExp": "",
            "orderMinOre": "",
            "autoUnlockShip": 0,
            "autoUnlockOrder": 0,
            "keepCoin": "",
            "autoResetShip": 0,
            "autoSkill": 0,
            "autoInstallSkill": 0,
            "autoUnlockArea": 0,
            "goodsIdArr": [],
            "minShipDepth": "",
            "autoSelectShip": 0,
            "shipIdArr": [],
            "autoSelectArea": 0,
            "areaIdArr": [],
            "upgradeShipId": 0,
            "depth": ""
        },
        "modules": [
            {
                "id": "mod_1",
                "name": "核心功能",
                "features": [
                    {
                        "id": "feat_1",
                        "name": "核心功能",
                        "desc": "推荐自动派遣模式! · 涉及 2 个官方 CGI 接口",
                        "canonical": true,
                        "merged": [],
                        "keys": [
                            {
                                "key": "mainSwitch",
                                "def": 1,
                                "desc": "主开关(默认开启)"
                            },
                            {
                                "key": "runMode",
                                "def": 2,
                                "desc": "运行模式(默认手动设置)"
                            },
                            {
                                "key": "oilSwitch",
                                "def": [],
                                "desc": "扳手开关"
                            },
                            {
                                "key": "keepPaidWrench",
                                "def": "",
                                "desc": "保留收费扳手数量"
                            },
                            {
                                "key": "oresLength",
                                "def": 0,
                                "desc": "订单提交"
                            },
                            {
                                "key": "orderMinCoin",
                                "def": "",
                                "desc": "订单金币至少"
                            },
                            {
                                "key": "orderMinExp",
                                "def": "",
                                "desc": "订单经验至少"
                            },
                            {
                                "key": "orderMinOre",
                                "def": "",
                                "desc": "订单矿石至少"
                            },
                            {
                                "key": "autoUnlockShip",
                                "def": 0,
                                "desc": "自动解锁潜艇"
                            },
                            {
                                "key": "autoUnlockOrder",
                                "def": 0,
                                "desc": "自动解锁订单"
                            },
                            {
                                "key": "keepCoin",
                                "def": "",
                                "desc": "保留金币数量"
                            },
                            {
                                "key": "autoResetShip",
                                "def": 0,
                                "desc": "自动重置潜艇"
                            },
                            {
                                "key": "autoSkill",
                                "def": 0,
                                "desc": "自动合成升级技能"
                            },
                            {
                                "key": "autoInstallSkill",
                                "def": 0,
                                "desc": "自动装卸技能"
                            },
                            {
                                "key": "autoUnlockArea",
                                "def": 0,
                                "desc": "自动解锁海域"
                            },
                            {
                                "key": "goodsIdArr",
                                "def": [],
                                "desc": "购买商品"
                            },
                            {
                                "key": "minShipDepth",
                                "def": "",
                                "desc": "最低深度要求"
                            },
                            {
                                "key": "autoSelectShip",
                                "def": 0,
                                "desc": "自动选择潜艇(勾选后指定派出潜艇无效)"
                            },
                            {
                                "key": "shipIdArr",
                                "def": [],
                                "desc": "指定派出潜艇"
                            },
                            {
                                "key": "autoSelectArea",
                                "def": 0,
                                "desc": "自动选择海域(1能派遣的最高海域 2能挖全矿石的最高海域 3所需矿石的海域; 非0时指定探险海域无效)"
                            },
                            {
                                "key": "areaIdArr",
                                "def": [],
                                "desc": "指定探险海域"
                            },
                            {
                                "key": "upgradeShipId",
                                "def": 0,
                                "desc": "选择升级潜艇"
                            },
                            {
                                "key": "depth",
                                "def": "",
                                "desc": "潜艇探险深度"
                            },
                            {
                                "key": "installForm.bit",
                                "def": false,
                                "desc": "installForm.bit"
                            },
                            {
                                "key": "installForm.shipIndex",
                                "def": false,
                                "desc": "installForm.shipIndex"
                            },
                            {
                                "key": "installVisible",
                                "def": false,
                                "desc": "installVisible"
                            },
                            {
                                "key": "selectedVersion",
                                "def": false,
                                "desc": "selectedVersion"
                            },
                            {
                                "key": "viewName",
                                "def": false,
                                "desc": "viewName"
                            }
                        ]
                    }
                ]
            }
        ],
        "dedupNotes": ""
    },
    {
        "id": "灵宝自动处理_王叔_1_6_1",
        "plugin": "灵宝自动处理",
        "dir": "灵宝自动处理[王叔]@1.6.1",
        "author": "王叔",
        "version": "1.6.1",
        "domain": "farm",
        "description": "",
        "restart": "random",
        "order": 1,
        "spz": "灵宝自动处理[王叔]@1.6.1.spz",
        "sha256": "349a19c5133c782188d807f25d77f20d33fb86b9da9b249baec76a3631d54ae5",
        "cgiEndpoints": [
            "{!nc}exchange",
            "{!nc}magicexchange",
            "{!nc}magicquery",
            "{!nc}query"
        ],
        "defaultRule": {},
        "modules": [
            {
                "id": "mod_1",
                "name": "\"section-header\">抽奖设置",
                "features": [
                    {
                        "id": "feat_1",
                        "name": "\"section-header\">抽奖设置",
                        "desc": "灵宝自动处理[王叔]@1.6.1 · 涉及 4 个官方 CGI 接口",
                        "canonical": true,
                        "merged": [],
                        "keys": [
                            {
                                "key": "shark.rule.forbid_1level",
                                "def": false,
                                "desc": "shark.rule.forbid_1level"
                            },
                            {
                                "key": "shark.rule.forbid_1star",
                                "def": false,
                                "desc": "shark.rule.forbid_1star"
                            }
                        ]
                    }
                ]
            },
            {
                "id": "mod_2",
                "name": "\"section-header\">特选设置",
                "features": [
                    {
                        "id": "feat_2",
                        "name": "\"section-header\">特选设置",
                        "desc": "灵宝自动处理[王叔]@1.6.1 — \"section-header\">特选设置 自动化模块",
                        "canonical": true,
                        "merged": [],
                        "keys": [
                            {
                                "key": "shark.rule.forbid_locked",
                                "def": false,
                                "desc": "shark.rule.forbid_locked"
                            },
                            {
                                "key": "shark.rule.forbid_same_quality",
                                "def": false,
                                "desc": "shark.rule.forbid_same_quality"
                            }
                        ]
                    }
                ]
            },
            {
                "id": "mod_3",
                "name": "\"section-header\">替换设置",
                "features": [
                    {
                        "id": "feat_3",
                        "name": "\"section-header\">替换设置",
                        "desc": "灵宝自动处理[王叔]@1.6.1 — \"section-header\">替换设置 自动化模块",
                        "canonical": true,
                        "merged": [],
                        "keys": [
                            {
                                "key": "shark.rule.setindex",
                                "def": false,
                                "desc": "shark.rule.setindex"
                            },
                            {
                                "key": "shark.rule.setorder",
                                "def": false,
                                "desc": "shark.rule.setorder"
                            }
                        ]
                    }
                ]
            },
            {
                "id": "mod_4",
                "name": "\"tags-title\">已设置序号",
                "features": [
                    {
                        "id": "feat_4",
                        "name": "\"tags-title\">已设置序号",
                        "desc": "灵宝自动处理[王叔]@1.6.1 — \"tags-title\">已设置序号 自动化模块",
                        "canonical": true,
                        "merged": [],
                        "keys": [
                            {
                                "key": "shark.rule.time_interval",
                                "def": false,
                                "desc": "shark.rule.time_interval"
                            },
                            {
                                "key": "shark.rule.tx_szlb_pool",
                                "def": false,
                                "desc": "shark.rule.tx_szlb_pool"
                            }
                        ]
                    }
                ]
            },
            {
                "id": "mod_5",
                "name": "\"section-header\">禁止替换",
                "features": [
                    {
                        "id": "feat_5",
                        "name": "\"section-header\">禁止替换",
                        "desc": "灵宝自动处理[王叔]@1.6.1 — \"section-header\">禁止替换 自动化模块",
                        "canonical": true,
                        "merged": [],
                        "keys": [
                            {
                                "key": "shark.rule.txlb_cj",
                                "def": false,
                                "desc": "shark.rule.txlb_cj"
                            },
                            {
                                "key": "shark.rule.xzlb_cj",
                                "def": false,
                                "desc": "shark.rule.xzlb_cj"
                            }
                        ]
                    }
                ]
            },
            {
                "id": "mod_6",
                "name": "\"help-subtitle\">🔮 神铸灵宝",
                "features": [
                    {
                        "id": "feat_6",
                        "name": "\"help-subtitle\">🔮 神铸灵宝",
                        "desc": "灵宝自动处理[王叔]@1.6.1 — \"help-subtitle\">🔮 神铸灵宝 自动化模块",
                        "canonical": true,
                        "merged": [],
                        "keys": [
                            {
                                "key": "shark.rule.xzlb_lingcui_choice",
                                "def": false,
                                "desc": "shark.rule.xzlb_lingcui_choice"
                            },
                            {
                                "key": "timeIntervalOption",
                                "def": false,
                                "desc": "timeIntervalOption"
                            }
                        ]
                    }
                ]
            },
            {
                "id": "mod_7",
                "name": "\"help-subtitle\">⚔️ 自动穿戴",
                "features": [
                    {
                        "id": "feat_7",
                        "name": "\"help-subtitle\">⚔️ 自动穿戴",
                        "desc": "灵宝自动处理[王叔]@1.6.1 — \"help-subtitle\">⚔️ 自动穿戴 自动化模块",
                        "canonical": true,
                        "merged": [],
                        "keys": []
                    }
                ]
            },
            {
                "id": "mod_8",
                "name": "\"tips-title\">💡 使用技巧",
                "features": [
                    {
                        "id": "feat_8",
                        "name": "\"tips-title\">💡 使用技巧",
                        "desc": "灵宝自动处理[王叔]@1.6.1 — \"tips-title\">💡 使用技巧 自动化模块",
                        "canonical": true,
                        "merged": [],
                        "keys": []
                    }
                ]
            }
        ],
        "dedupNotes": ""
    },
    {
        "id": "牧_功能_番茄_0_0_1",
        "plugin": "牧•功能",
        "dir": "牧•功能[番茄]@0.0.1",
        "author": "番茄",
        "version": "0.0.1",
        "domain": "ranch",
        "description": "牧•功能（单版块插件）：养殖/饲养大厅/栖息大树/表演场/偷好友产物，各模块独立开关（含图鉴兑换、窝棚科研与建筑升级、黄金卡秒熟、表演场外派等）",
        "restart": "newday",
        "order": 61,
        "spz": "牧•功能[番茄]@0.0.1.spz",
        "sha256": "5288ede90d3492a4092ebab2614ec6c744ab177bf36ebfe48eb50acb26c58713",
        "cgiEndpoints": [
            "cgi_bird_index",
            "cgi_buy_animal",
            "cgi_buy_food",
            "cgi_enter",
            "cgi_farm_getFriendList",
            "cgi_farm_getstatus_filter",
            "cgi_feed_food",
            "cgi_feedcan",
            "cgi_get_Exp",
            "cgi_get_animals",
            "cgi_get_package",
            "cgi_get_rep_history",
            "cgi_harvest_product",
            "cgi_help_pasture",
            "cgi_new_handbox",
            "cgi_pasture_altas_fudai",
            "cgi_pasture_high_animal_buy",
            "cgi_pasture_high_animal_feed",
            "cgi_pasture_high_animal_harvest",
            "cgi_pasture_high_animal_help",
            "cgi_pasture_high_animal_index",
            "cgi_pasture_high_animal_sale",
            "cgi_pasture_high_animal_use",
            "cgi_pasture_multiperforme",
            "cgi_pasture_performe",
            "cgi_pasture_research",
            "cgi_pasture_sprite",
            "cgi_pasture_sprite_garden",
            "cgi_post_product",
            "cgi_raise_cub",
            "cgi_steal_product",
            "cgi_up_animalhouse",
            "{!mc}cgi_enter",
            "{!mc}cgi_pasture_high_animal_index",
            "{!nc}cgi_farm_get_virtualtools",
            "{!nc}cgi_farm_virtualtool_exchange",
            "{!nc}exchange"
        ],
        "defaultRule": {
            "enable": false,
            "enable_aqua": false,
            "aq_interval": 10,
            "aq_food_min": 500,
            "aq_food_buy": false,
            "aq_clean": true,
            "aq_upgrade_house": false,
            "aq_upgrade_shed": false,
            "aq_house_research": [],
            "aq_shed_research": [],
            "aq_canned": false,
            "aq_canned_id": 0,
            "aq_canned_threshold": 0,
            "aq_canned_book_only": false,
            "aq_canned_ids": "",
            "aq_release": false,
            "aq_animals": 0,
            "aq_house_id": "",
            "aq_shed_id": "",
            "aq_release_ids": "",
            "aq_happy_penguin": false,
            "aq_animal_priority": [],
            "aq_book_house": "",
            "aq_book_shed": "",
            "aq_green_mn": false,
            "aq_claim_book": false,
            "aq_gold_animal": false,
            "aq_jingzuan": [],
            "aq_lucky_bag": "",
            "aq_props": [],
            "aq_gold_card": false,
            "aq_gold_card_min": 0,
            "aq_gold_card_mature": false,
            "aq_gold_card_book_only": false,
            "enable_hall": false,
            "hf_interval": 15,
            "hf_feed": true,
            "hf_feed_ids": "",
            "hf_food_buy": 0,
            "hf_harvest": true,
            "hf_magic": false,
            "hf_magic_ids": "",
            "hf_sale": false,
            "hf_help": false,
            "enable_bird": false,
            "bd_interval": 20,
            "bd_work_time": 14400,
            "bd_dispatch": [],
            "bd_dispatch_ids": [],
            "bd_uplv": false,
            "bd_uplv_max": 410,
            "bd_tree_uplv": false,
            "bd_sale_fruit": false,
            "bd_help": false,
            "bd_help_types": [],
            "enable_show": false,
            "pf_interval": 15,
            "pf_tili_free_only": true,
            "pf_sprite_home": "",
            "pf_sprite_away": "",
            "pf_kick_id": "",
            "pf_keep_last": false,
            "pf_pk": false,
            "pf_pk_max": 2,
            "pf_warehouse_uplv": 0,
            "pf_secret_box": false,
            "pf_secret_six": false,
            "pf_sell": "",
            "pf_sell_keep": 0,
            "enable_steal": false,
            "st_interval": 30,
            "st_help_produce": true
        },
        "modules": [
            {
                "id": "mod_1",
                "name": "核心功能",
                "features": [
                    {
                        "id": "feat_1",
                        "name": "核心功能",
                        "desc": "牧•功能（单版块插件）：养殖/饲养大厅/栖息大树/表演场/偷好友产物，各模块独立开关（含图鉴兑换、窝棚科研与建筑升级、黄金卡秒熟、表演场外派等） · 涉及 37 个官方 CGI 接口",
                        "canonical": true,
                        "merged": [],
                        "keys": [
                            {
                                "key": "enable",
                                "def": false,
                                "desc": "插件总开关"
                            },
                            {
                                "key": "enable_aqua",
                                "def": false,
                                "desc": "养殖子项总开关"
                            },
                            {
                                "key": "aq_interval",
                                "def": 10,
                                "desc": "扫描间隔（分钟；成熟/科研到期会自动提前执行）"
                            },
                            {
                                "key": "aq_food_min",
                                "def": 500,
                                "desc": "牧草低于该值自动补（0=不补牧草）"
                            },
                            {
                                "key": "aq_food_buy",
                                "def": false,
                                "desc": "牧草不足时自动购买（消耗金币）"
                            },
                            {
                                "key": "aq_clean",
                                "def": true,
                                "desc": "自动拍蚊子/扫便便（无消耗）"
                            },
                            {
                                "key": "aq_upgrade_house",
                                "def": false,
                                "desc": "自动升级窝建筑（每轮最多1级，需牧场等级+金币）"
                            },
                            {
                                "key": "aq_upgrade_shed",
                                "def": false,
                                "desc": "自动升级棚建筑（每轮最多1级，需牧场等级+金币）"
                            },
                            {
                                "key": "aq_house_research",
                                "def": [],
                                "desc": "窝科研动物cId列表（按位置循环开科研，消耗金币）"
                            },
                            {
                                "key": "aq_shed_research",
                                "def": [],
                                "desc": "棚科研动物cId列表（按位置循环开科研，消耗金币）"
                            },
                            {
                                "key": "aq_canned",
                                "def": false,
                                "desc": "罐头自动加速（每阶段一次，对成长中的动物使用背包罐头）"
                            },
                            {
                                "key": "aq_canned_id",
                                "def": 0,
                                "desc": "指定罐头tId（0=自动挑浪费最小的罐头）"
                            },
                            {
                                "key": "aq_canned_threshold",
                                "def": 0,
                                "desc": "只对剩余≤该秒数的动物喂（0=不限制）"
                            },
                            {
                                "key": "aq_canned_book_only",
                                "def": false,
                                "desc": "只对金钻图鉴动物使用罐头"
                            },
                            {
                                "key": "aq_canned_ids",
                                "def": "",
                                "desc": "只对指定动物使用罐头（动物cId逗号分隔，空=不限）"
                            },
                            {
                                "key": "aq_release",
                                "def": false,
                                "desc": "自动放养补空位（从背包投放动物）"
                            },
                            {
                                "key": "aq_animals",
                                "def": 0,
                                "desc": "放养模式 0=背包顺序 1=库存多优先 2=指定购买 3=库存少优先 4=等级高优先 5=等级低优先"
                            },
                            {
                                "key": "aq_house_id",
                                "def": "",
                                "desc": "模式2：指定窝动物tId（不足自动购买，消耗金币）"
                            },
                            {
                                "key": "aq_shed_id",
                                "def": "",
                                "desc": "模式2：指定棚动物tId（不足自动购买，消耗金币）"
                            },
                            {
                                "key": "aq_release_ids",
                                "def": "",
                                "desc": "背包顺序模式下的优先放养tId（逗号分隔，空=按背包顺序）"
                            },
                            {
                                "key": "aq_happy_penguin",
                                "def": false,
                                "desc": "优先放养欢心企鹅（tId 2439）"
                            },
                            {
                                "key": "aq_animal_priority",
                                "def": [],
                                "desc": "放养优先级（1=欢心企鹅 2=图鉴兑换 3=普通动物；空=默认1,2,3）"
                            },
                            {
                                "key": "aq_book_house",
                                "def": "",
                                "desc": "窝图鉴放养：1点亮 2全三星 3-6指定章节三星 7背包图鉴动物直接放（空=关）"
                            },
                            {
                                "key": "aq_book_shed",
                                "def": "",
                                "desc": "棚图鉴放养：同上七种模式（空=关）"
                            },
                            {
                                "key": "aq_green_mn",
                                "def": false,
                                "desc": "图鉴兑换时绿色玛瑙不足自动兑换（消耗金钻）"
                            },
                            {
                                "key": "aq_claim_book",
                                "def": false,
                                "desc": "自动领取图鉴点亮/星级奖励"
                            },
                            {
                                "key": "aq_gold_animal",
                                "def": false,
                                "desc": "金钻窝/棚自动补金动物（2001=棚 2002=窝，消耗金钻购买）"
                            },
                            {
                                "key": "aq_jingzuan",
                                "def": [],
                                "desc": "金钻兑换列表（type：1招财猫/2蝴蝶/3金蟾/4富贵竹/5蘑菇/6招财树/7金钱龟/8貔貅）"
                            },
                            {
                                "key": "aq_lucky_bag",
                                "def": "",
                                "desc": "自动开启的福袋道具id（350简单/351一般/352挑战/353随机，逗号分隔）"
                            },
                            {
                                "key": "aq_props",
                                "def": [],
                                "desc": "自动使用的道具id（248双倍经验/250中级幼崽/251高级幼崽卡等）"
                            },
                            {
                                "key": "aq_gold_card",
                                "def": false,
                                "desc": "自动使用黄金动物卡（249，数量超过阈值才用）"
                            },
                            {
                                "key": "aq_gold_card_min",
                                "def": 0,
                                "desc": "黄金卡数量超过该值才使用"
                            },
                            {
                                "key": "aq_gold_card_mature",
                                "def": false,
                                "desc": "黄金卡生效期间罐头贪心秒熟全部动物"
                            },
                            {
                                "key": "aq_gold_card_book_only",
                                "def": false,
                                "desc": "秒熟只处理金钻图鉴动物"
                            },
                            {
                                "key": "enable_hall",
                                "def": false,
                                "desc": "饲养大厅子项总开关"
                            },
                            {
                                "key": "hf_interval",
                                "def": 15,
                                "desc": "扫描间隔（分钟）"
                            },
                            {
                                "key": "hf_feed",
                                "def": true,
                                "desc": "自动投喂（空位喂养，食物不足时按 hf_food_buy 购买）"
                            },
                            {
                                "key": "hf_feed_ids",
                                "def": "",
                                "desc": "只投喂指定动物（aid逗号分隔，空=全部）"
                            },
                            {
                                "key": "hf_food_buy",
                                "def": 0,
                                "desc": "食物不足时购买 0=不买 1=金币 2=点券"
                            },
                            {
                                "key": "hf_harvest",
                                "def": true,
                                "desc": "自动收获产品"
                            },
                            {
                                "key": "hf_magic",
                                "def": false,
                                "desc": "魔力棒自动加速（消耗魔力棒，缩短生产剩余时间）"
                            },
                            {
                                "key": "hf_magic_ids",
                                "def": "",
                                "desc": "只对指定动物用魔力棒（aid逗号分隔，空=全部）"
                            },
                            {
                                "key": "hf_sale",
                                "def": false,
                                "desc": "自动售出产品（换金钻）"
                            },
                            {
                                "key": "hf_help",
                                "def": false,
                                "desc": "自动抚摸好友动物（上限按牧场VIP表，无VIP每日5次）"
                            },
                            {
                                "key": "enable_bird",
                                "def": false,
                                "desc": "栖息大树子项总开关"
                            },
                            {
                                "key": "bd_interval",
                                "def": 20,
                                "desc": "扫描间隔（分钟）"
                            },
                            {
                                "key": "bd_work_time",
                                "def": 14400,
                                "desc": "飞鸟单次工作时长（秒，如与游戏不符在此校准）"
                            },
                            {
                                "key": "bd_dispatch",
                                "def": [],
                                "desc": "派遣的飞鸟类型（sale_type 数组；空=不派遣）"
                            },
                            {
                                "key": "bd_dispatch_ids",
                                "def": [],
                                "desc": "指定派遣的飞鸟id（优先于按类型派遣；来自「已拥有飞鸟」下拉）"
                            },
                            {
                                "key": "bd_uplv",
                                "def": false,
                                "desc": "自动升级飞鸟（按品种表校准神羽+羽毛碎片，足够才升）"
                            },
                            {
                                "key": "bd_uplv_max",
                                "def": 410,
                                "desc": "rank+lv 复合上限（410=4阶10级封顶）"
                            },
                            {
                                "key": "bd_tree_uplv",
                                "def": false,
                                "desc": "自动升级大树（精力点足够时，按 flybirdtree 表校准）"
                            },
                            {
                                "key": "bd_sale_fruit",
                                "def": false,
                                "desc": "自动出售仓库果实"
                            },
                            {
                                "key": "bd_help",
                                "def": false,
                                "desc": "自动请求好友飞鸟帮助（消耗金钻10/次；上限按VIP表）"
                            },
                            {
                                "key": "bd_help_types",
                                "def": [],
                                "desc": "帮助飞鸟的品种过滤（sale_type 数组；空=选最高级的）"
                            },
                            {
                                "key": "enable_show",
                                "def": false,
                                "desc": "表演场子项总开关"
                            },
                            {
                                "key": "pf_interval",
                                "def": 15,
                                "desc": "扫描间隔（分钟）"
                            },
                            {
                                "key": "pf_tili_free_only",
                                "def": true,
                                "desc": "true=只消耗免费体力 false=免费用完后可消耗道具体力"
                            },
                            {
                                "key": "pf_sprite_home",
                                "def": "",
                                "desc": "留家精灵opt_id列表（逗号分隔，按顺序上舞台0；空=按战力自动补位）"
                            },
                            {
                                "key": "pf_sprite_away",
                                "def": "",
                                "desc": "外派精灵opt_id列表（逗号分隔，自动找好友家空闲舞台）"
                            },
                            {
                                "key": "pf_kick_id",
                                "def": "",
                                "desc": "踢台精灵opt_id（上阵后立即下阵，空=不踢）"
                            },
                            {
                                "key": "pf_keep_last",
                                "def": false,
                                "desc": "留家精灵演满3次保留最后一次收获（保证连续派遣）"
                            },
                            {
                                "key": "pf_pk",
                                "def": false,
                                "desc": "自动PK（选表演值差>100且舞台等级最低的目标）"
                            },
                            {
                                "key": "pf_pk_max",
                                "def": 2,
                                "desc": "每日PK次数上限"
                            },
                            {
                                "key": "pf_warehouse_uplv",
                                "def": 0,
                                "desc": "仓库扩容目标等级（0=不扩容，按配置表校准资源）"
                            },
                            {
                                "key": "pf_secret_box",
                                "def": false,
                                "desc": "自动开仓库神秘礼盒"
                            },
                            {
                                "key": "pf_secret_six",
                                "def": false,
                                "desc": "仅6连开（不足6盒+5券不开）"
                            },
                            {
                                "key": "pf_sell",
                                "def": "",
                                "desc": "自动出售的仓库道具tcId（逗号分隔，空=不出售）"
                            },
                            {
                                "key": "pf_sell_keep",
                                "def": 0,
                                "desc": "每种道具保留数量（超出部分售出）"
                            },
                            {
                                "key": "enable_steal",
                                "def": false,
                                "desc": "偷好友产物子项总开关"
                            },
                            {
                                "key": "st_interval",
                                "def": 30,
                                "desc": "扫描间隔（分钟）"
                            },
                            {
                                "key": "st_help_produce",
                                "def": true,
                                "desc": "帮好友抓动物去生产（帮抓后产物落地时间可预知，到点精准回偷）"
                            },
                            {
                                "key": "animalName",
                                "def": false,
                                "desc": "animalName"
                            },
                            {
                                "key": "bookCount",
                                "def": false,
                                "desc": "bookCount"
                            },
                            {
                                "key": "shark.rule.aq_animal_priority",
                                "def": [],
                                "desc": "shark.rule.aq_animal_priority"
                            },
                            {
                                "key": "shark.rule.aq_animals",
                                "def": 0,
                                "desc": "shark.rule.aq_animals"
                            },
                            {
                                "key": "shark.rule.aq_book_house",
                                "def": "",
                                "desc": "shark.rule.aq_book_house"
                            },
                            {
                                "key": "shark.rule.aq_book_shed",
                                "def": "",
                                "desc": "shark.rule.aq_book_shed"
                            },
                            {
                                "key": "shark.rule.aq_canned",
                                "def": false,
                                "desc": "shark.rule.aq_canned"
                            },
                            {
                                "key": "shark.rule.aq_canned_book_only",
                                "def": false,
                                "desc": "shark.rule.aq_canned_book_only"
                            },
                            {
                                "key": "shark.rule.aq_canned_id",
                                "def": 0,
                                "desc": "shark.rule.aq_canned_id"
                            },
                            {
                                "key": "shark.rule.aq_canned_ids",
                                "def": "",
                                "desc": "shark.rule.aq_canned_ids"
                            },
                            {
                                "key": "shark.rule.aq_canned_threshold",
                                "def": 0,
                                "desc": "shark.rule.aq_canned_threshold"
                            },
                            {
                                "key": "shark.rule.aq_claim_book",
                                "def": false,
                                "desc": "shark.rule.aq_claim_book"
                            },
                            {
                                "key": "shark.rule.aq_clean",
                                "def": true,
                                "desc": "shark.rule.aq_clean"
                            },
                            {
                                "key": "shark.rule.aq_food_buy",
                                "def": false,
                                "desc": "shark.rule.aq_food_buy"
                            },
                            {
                                "key": "shark.rule.aq_food_min",
                                "def": 500,
                                "desc": "shark.rule.aq_food_min"
                            },
                            {
                                "key": "shark.rule.aq_gold_animal",
                                "def": false,
                                "desc": "shark.rule.aq_gold_animal"
                            },
                            {
                                "key": "shark.rule.aq_gold_card",
                                "def": false,
                                "desc": "shark.rule.aq_gold_card"
                            },
                            {
                                "key": "shark.rule.aq_gold_card_book_only",
                                "def": false,
                                "desc": "shark.rule.aq_gold_card_book_only"
                            },
                            {
                                "key": "shark.rule.aq_gold_card_mature",
                                "def": false,
                                "desc": "shark.rule.aq_gold_card_mature"
                            },
                            {
                                "key": "shark.rule.aq_gold_card_min",
                                "def": 0,
                                "desc": "shark.rule.aq_gold_card_min"
                            },
                            {
                                "key": "shark.rule.aq_green_mn",
                                "def": false,
                                "desc": "shark.rule.aq_green_mn"
                            },
                            {
                                "key": "shark.rule.aq_happy_penguin",
                                "def": false,
                                "desc": "shark.rule.aq_happy_penguin"
                            },
                            {
                                "key": "shark.rule.aq_house_id",
                                "def": "",
                                "desc": "shark.rule.aq_house_id"
                            },
                            {
                                "key": "shark.rule.aq_house_research",
                                "def": [],
                                "desc": "shark.rule.aq_house_research"
                            },
                            {
                                "key": "shark.rule.aq_interval",
                                "def": 10,
                                "desc": "shark.rule.aq_interval"
                            },
                            {
                                "key": "shark.rule.aq_jingzuan",
                                "def": [],
                                "desc": "shark.rule.aq_jingzuan"
                            },
                            {
                                "key": "shark.rule.aq_lucky_bag",
                                "def": "",
                                "desc": "shark.rule.aq_lucky_bag"
                            },
                            {
                                "key": "shark.rule.aq_props",
                                "def": [],
                                "desc": "shark.rule.aq_props"
                            },
                            {
                                "key": "shark.rule.aq_release",
                                "def": false,
                                "desc": "shark.rule.aq_release"
                            },
                            {
                                "key": "shark.rule.aq_release_ids",
                                "def": "",
                                "desc": "shark.rule.aq_release_ids"
                            },
                            {
                                "key": "shark.rule.aq_shed_id",
                                "def": "",
                                "desc": "shark.rule.aq_shed_id"
                            },
                            {
                                "key": "shark.rule.aq_shed_research",
                                "def": [],
                                "desc": "shark.rule.aq_shed_research"
                            },
                            {
                                "key": "shark.rule.aq_upgrade_house",
                                "def": false,
                                "desc": "shark.rule.aq_upgrade_house"
                            },
                            {
                                "key": "shark.rule.aq_upgrade_shed",
                                "def": false,
                                "desc": "shark.rule.aq_upgrade_shed"
                            },
                            {
                                "key": "shark.rule.bd_dispatch",
                                "def": [],
                                "desc": "shark.rule.bd_dispatch"
                            },
                            {
                                "key": "shark.rule.bd_dispatch_ids",
                                "def": [],
                                "desc": "shark.rule.bd_dispatch_ids"
                            },
                            {
                                "key": "shark.rule.bd_help",
                                "def": false,
                                "desc": "shark.rule.bd_help"
                            },
                            {
                                "key": "shark.rule.bd_help_types",
                                "def": [],
                                "desc": "shark.rule.bd_help_types"
                            },
                            {
                                "key": "shark.rule.bd_interval",
                                "def": 20,
                                "desc": "shark.rule.bd_interval"
                            },
                            {
                                "key": "shark.rule.bd_sale_fruit",
                                "def": false,
                                "desc": "shark.rule.bd_sale_fruit"
                            },
                            {
                                "key": "shark.rule.bd_tree_uplv",
                                "def": false,
                                "desc": "shark.rule.bd_tree_uplv"
                            },
                            {
                                "key": "shark.rule.bd_uplv",
                                "def": false,
                                "desc": "shark.rule.bd_uplv"
                            },
                            {
                                "key": "shark.rule.bd_uplv_max",
                                "def": 410,
                                "desc": "shark.rule.bd_uplv_max"
                            },
                            {
                                "key": "shark.rule.bd_work_time",
                                "def": 14400,
                                "desc": "shark.rule.bd_work_time"
                            },
                            {
                                "key": "shark.rule.enable_aqua",
                                "def": false,
                                "desc": "shark.rule.enable_aqua"
                            },
                            {
                                "key": "shark.rule.enable_bird",
                                "def": false,
                                "desc": "shark.rule.enable_bird"
                            },
                            {
                                "key": "shark.rule.enable_hall",
                                "def": false,
                                "desc": "shark.rule.enable_hall"
                            },
                            {
                                "key": "shark.rule.enable_show",
                                "def": false,
                                "desc": "shark.rule.enable_show"
                            },
                            {
                                "key": "shark.rule.enable_steal",
                                "def": false,
                                "desc": "shark.rule.enable_steal"
                            },
                            {
                                "key": "shark.rule.hf_feed",
                                "def": true,
                                "desc": "shark.rule.hf_feed"
                            },
                            {
                                "key": "shark.rule.hf_feed_ids",
                                "def": "",
                                "desc": "shark.rule.hf_feed_ids"
                            },
                            {
                                "key": "shark.rule.hf_food_buy",
                                "def": 0,
                                "desc": "shark.rule.hf_food_buy"
                            },
                            {
                                "key": "shark.rule.hf_harvest",
                                "def": true,
                                "desc": "shark.rule.hf_harvest"
                            },
                            {
                                "key": "shark.rule.hf_help",
                                "def": false,
                                "desc": "shark.rule.hf_help"
                            },
                            {
                                "key": "shark.rule.hf_interval",
                                "def": 15,
                                "desc": "shark.rule.hf_interval"
                            },
                            {
                                "key": "shark.rule.hf_magic",
                                "def": false,
                                "desc": "shark.rule.hf_magic"
                            },
                            {
                                "key": "shark.rule.hf_magic_ids",
                                "def": "",
                                "desc": "shark.rule.hf_magic_ids"
                            },
                            {
                                "key": "shark.rule.hf_sale",
                                "def": false,
                                "desc": "shark.rule.hf_sale"
                            },
                            {
                                "key": "shark.rule.pf_interval",
                                "def": 15,
                                "desc": "shark.rule.pf_interval"
                            },
                            {
                                "key": "shark.rule.pf_keep_last",
                                "def": false,
                                "desc": "shark.rule.pf_keep_last"
                            },
                            {
                                "key": "shark.rule.pf_kick_id",
                                "def": "",
                                "desc": "shark.rule.pf_kick_id"
                            },
                            {
                                "key": "shark.rule.pf_pk",
                                "def": false,
                                "desc": "shark.rule.pf_pk"
                            },
                            {
                                "key": "shark.rule.pf_pk_max",
                                "def": 2,
                                "desc": "shark.rule.pf_pk_max"
                            },
                            {
                                "key": "shark.rule.pf_secret_box",
                                "def": false,
                                "desc": "shark.rule.pf_secret_box"
                            },
                            {
                                "key": "shark.rule.pf_secret_six",
                                "def": false,
                                "desc": "shark.rule.pf_secret_six"
                            },
                            {
                                "key": "shark.rule.pf_sell",
                                "def": "",
                                "desc": "shark.rule.pf_sell"
                            },
                            {
                                "key": "shark.rule.pf_sell_keep",
                                "def": 0,
                                "desc": "shark.rule.pf_sell_keep"
                            },
                            {
                                "key": "shark.rule.pf_sprite_away",
                                "def": "",
                                "desc": "shark.rule.pf_sprite_away"
                            },
                            {
                                "key": "shark.rule.pf_sprite_home",
                                "def": "",
                                "desc": "shark.rule.pf_sprite_home"
                            },
                            {
                                "key": "shark.rule.pf_tili_free_only",
                                "def": true,
                                "desc": "shark.rule.pf_tili_free_only"
                            },
                            {
                                "key": "shark.rule.pf_warehouse_uplv",
                                "def": 0,
                                "desc": "shark.rule.pf_warehouse_uplv"
                            },
                            {
                                "key": "shark.rule.st_help_produce",
                                "def": true,
                                "desc": "shark.rule.st_help_produce"
                            },
                            {
                                "key": "shark.rule.st_interval",
                                "def": 30,
                                "desc": "shark.rule.st_interval"
                            }
                        ]
                    }
                ]
            }
        ],
        "dedupNotes": "牧场全功能核心版（养殖/饲养大厅/栖息大树/表演场/偷好友产物）"
    },
    {
        "id": "牧场家族任务与商店_朝暮夕阳_6_5",
        "plugin": "牧场家族任务与商店",
        "dir": "牧场家族任务与商店[朝暮夕阳]@6.5",
        "author": "朝暮夕阳",
        "version": "6.5",
        "domain": "ranch",
        "description": "需加入牧场家族才能使用该插件。仅当牧场家族出现对应任务时才会自动做任务。需关闭其他辅助或插件的相关功能设置，以免影响任务完成。",
        "restart": "newday",
        "order": 0,
        "spz": "牧场家族任务与商店[朝暮夕阳]@6.5.spz",
        "sha256": "b166e6677d66c9d8f44f04c3d8eb854c342245a019bb2a143ed29e9032052e8c",
        "cgiEndpoints": [
            "{!mc}cgi_enter",
            "{!mc}cgi_feedcan",
            "{!mc}cgi_get_package",
            "{!mc}cgi_pasture_altas_fudai",
            "{!mc}cgi_pasture_family",
            "{!mc}cgi_pasture_kingdoms",
            "{!mc}cgi_pasture_kingdoms_activity",
            "{!mc}cgi_pasture_multiperforme",
            "{!mc}cgi_pasture_performe",
            "{!mc}cgi_pasture_sprite",
            "{!mc}cgi_pasture_sprite_battle",
            "{!mc}cgi_pasture_sprite_garden",
            "{!nc}act_ios_weekshop",
            "{!nc}cgi_farm_family",
            "{!nc}cgi_farm_get_virtualtools",
            "{!nc}exchange",
            "{!nc}query"
        ],
        "defaultRule": {
            "goldtree": [],
            "baokuchou": [],
            "qihuanchou": [],
            "jingling_release": [],
            "jingling_shop": [],
            "month_taskexc": [],
            "jlqy_chou": [],
            "jlqy_qyexc": [],
            "jlqy_hyexc": []
        },
        "modules": [
            {
                "id": "mod_1",
                "name": "核心功能",
                "features": [
                    {
                        "id": "feat_1",
                        "name": "核心功能",
                        "desc": "牧场家族任务与商店[朝暮夕阳]@6.5 · 涉及 17 个官方 CGI 接口",
                        "canonical": true,
                        "merged": [],
                        "keys": [
                            {
                                "key": "work_hour",
                                "def": "",
                                "desc": "几点以后开始执行(默认12点)"
                            },
                            {
                                "key": "linshi",
                                "def": 0,
                                "desc": "[临时]自动处理农场摇钱树/手农周礼包/老农罐头工坊"
                            },
                            {
                                "key": "openfudai",
                                "def": 0,
                                "desc": "自动打开牧场福袋"
                            },
                            {
                                "key": "family_sign",
                                "def": 0,
                                "desc": "牧场家族自动签到"
                            },
                            {
                                "key": "task_get",
                                "def": 0,
                                "desc": "自动领取牧场家族任务奖励"
                            },
                            {
                                "key": "shop_exc",
                                "def": "",
                                "desc": "牧场家族商店兑换"
                            },
                            {
                                "key": "lingzhugift_get",
                                "def": 0,
                                "desc": "自动领取精灵花园0级领主每日礼包"
                            },
                            {
                                "key": "goldtree",
                                "def": [],
                                "desc": "自动处理精灵花园金钻树"
                            },
                            {
                                "key": "sponsorbox_get",
                                "def": 0,
                                "desc": "自动收取精灵表演场赞助箱"
                            },
                            {
                                "key": "dailygift_get",
                                "def": 0,
                                "desc": "自动领取精灵表演场每日任务和累计活跃点奖励"
                            },
                            {
                                "key": "baokuchou",
                                "def": [],
                                "desc": "精灵宝库自动抽奖"
                            },
                            {
                                "key": "qihuanchou",
                                "def": [],
                                "desc": "奇幻商店自动抽奖"
                            },
                            {
                                "key": "jingling_release",
                                "def": [],
                                "desc": "放生精灵仓库低品质精灵"
                            },
                            {
                                "key": "jingling_shop",
                                "def": [],
                                "desc": "精灵商店购买"
                            },
                            {
                                "key": "all_play_do",
                                "def": 0,
                                "desc": "自动全部精灵玩耍"
                            },
                            {
                                "key": "feed_do",
                                "def": 0,
                                "desc": "自动完成投喂罐头任务"
                            },
                            {
                                "key": "uplv_do",
                                "def": 0,
                                "desc": "自动完成精灵升级任务"
                            },
                            {
                                "key": "train_do",
                                "def": 0,
                                "desc": "自动完成精灵训练任务"
                            },
                            {
                                "key": "play_do",
                                "def": 0,
                                "desc": "自动完成精灵玩耍任务"
                            },
                            {
                                "key": "culture_do",
                                "def": 0,
                                "desc": "自动完成精灵培训任务"
                            },
                            {
                                "key": "hysprite_list",
                                "def": "",
                                "desc": "指定花园场上的精灵"
                            },
                            {
                                "key": "upbility_do",
                                "def": 0,
                                "desc": "自动完成精灵能力提升任务"
                            },
                            {
                                "key": "bycsprite_list",
                                "def": "",
                                "desc": "指定表演场里的精灵"
                            },
                            {
                                "key": "qytask_do",
                                "def": 0,
                                "desc": "兼做精灵奇遇以上任务"
                            },
                            {
                                "key": "shiguang_do",
                                "def": 0,
                                "desc": "兼做收获时光以上任务及领取奖励"
                            },
                            {
                                "key": "shiguang_exc",
                                "def": "",
                                "desc": "收获时光商店兑换"
                            },
                            {
                                "key": "lianhuan_do",
                                "def": 0,
                                "desc": "兼做精灵联欢以上任务及领取奖励"
                            },
                            {
                                "key": "pk_do",
                                "def": 0,
                                "desc": "自动完成精灵每日比赛"
                            },
                            {
                                "key": "pk_jl1",
                                "def": "",
                                "desc": "指定表演赛场比赛精灵"
                            },
                            {
                                "key": "pk_jl2",
                                "def": "",
                                "desc": "指定运动赛场比赛精灵"
                            },
                            {
                                "key": "pk_jl3",
                                "def": "",
                                "desc": "指定外形赛场比赛精灵"
                            },
                            {
                                "key": "battle_do",
                                "def": 0,
                                "desc": "自动完成精灵竞技排位赛"
                            },
                            {
                                "key": "bt_jl1",
                                "def": "",
                                "desc": "指定排位赛编队1精灵"
                            },
                            {
                                "key": "bt_jl2",
                                "def": "",
                                "desc": "指定排位赛编队2精灵"
                            },
                            {
                                "key": "bt_jl3",
                                "def": "",
                                "desc": "指定排位赛编队3精灵"
                            },
                            {
                                "key": "battle_reward",
                                "def": 0,
                                "desc": "自动领取排位赛奖励"
                            },
                            {
                                "key": "battle_like",
                                "def": 0,
                                "desc": "精灵竞技排位赛荣耀殿堂自动点赞"
                            },
                            {
                                "key": "month_taskdraw",
                                "def": 0,
                                "desc": "自动领取月度福利任务奖励"
                            },
                            {
                                "key": "month_taskexc",
                                "def": [],
                                "desc": "自动兑换月度福利积分奖励"
                            },
                            {
                                "key": "jlqy_do",
                                "def": 0,
                                "desc": "精灵奇遇"
                            },
                            {
                                "key": "jlqy_chou",
                                "def": [],
                                "desc": "精灵奇遇抽奖和领取累计奖励"
                            },
                            {
                                "key": "jlqy_qyexc",
                                "def": [],
                                "desc": "精灵奇遇奇遇商店兑换"
                            },
                            {
                                "key": "jlqy_hyexc",
                                "def": [],
                                "desc": "精灵奇遇活跃商店兑换"
                            },
                            {
                                "key": "jlqy_gift",
                                "def": 0,
                                "desc": "精灵奇遇领取活跃任务奖励"
                            }
                        ]
                    }
                ]
            }
        ],
        "dedupNotes": "牧场家族任务、商店兑换、表演场与福袋自动化"
    },
    {
        "id": "牧野争霸_柠檬_1_0_1",
        "plugin": "牧野争霸",
        "dir": "牧野争霸[柠檬]@1.0.1",
        "author": "柠檬",
        "version": "1.0.1",
        "domain": "ranch",
        "description": "牧野争霸：自动报名、领取战斗/积分/成就奖励、商店兑换（3队×13人）",
        "restart": "newday",
        "order": 50,
        "spz": "牧野争霸[柠檬]@1.0.1.spz",
        "sha256": "195fe83725fa3c743d9ff6f9ba88507b02dfd804d675050ffe3ef481b45f00c8",
        "cgiEndpoints": [
            "{!nc}exchange",
            "{!nc}magicexchange",
            "{!nc}magicquery",
            "{!nc}query"
        ],
        "defaultRule": {
            "share_gift": 0,
            "team_up": 0,
            "team1": "0",
            "team2": "0",
            "team3": "0",
            "yanling1": 0,
            "yanling2": 0,
            "yanling3": 0,
            "team_join": 0,
            "jifen_gift": 0,
            "chengjiu_gift": 0,
            "zxtc_exc": [],
            "xgmg_exc": [],
            "qmbz_exc": []
        },
        "modules": [
            {
                "id": "mod_1",
                "name": "核心功能",
                "features": [
                    {
                        "id": "feat_1",
                        "name": "核心功能",
                        "desc": "牧野争霸：自动报名、领取战斗/积分/成就奖励、商店兑换（3队×13人） · 涉及 4 个官方 CGI 接口",
                        "canonical": true,
                        "merged": [],
                        "keys": [
                            {
                                "key": "share_gift",
                                "def": 0,
                                "desc": "参赛组队方式 0=无（默认） 1=按守卫战力自动组队 5=手动配置守卫组队"
                            },
                            {
                                "key": "team_up",
                                "def": 0,
                                "desc": "手动配置队伍（守卫 index 序号，逗号分隔；'0' 表示空）"
                            },
                            {
                                "key": "team1",
                                "def": "0",
                                "desc": "team1"
                            },
                            {
                                "key": "team2",
                                "def": "0",
                                "desc": "team2"
                            },
                            {
                                "key": "team3",
                                "def": "0",
                                "desc": "★ 每队言灵配置（0=无；101应龙 102凤凰 103鲲鹏 104诸怀 105涂山）"
                            },
                            {
                                "key": "yanling1",
                                "def": 0,
                                "desc": "yanling1"
                            },
                            {
                                "key": "yanling2",
                                "def": 0,
                                "desc": "yanling2"
                            },
                            {
                                "key": "yanling3",
                                "def": 0,
                                "desc": "12点后自动报名 0=否 1=是"
                            },
                            {
                                "key": "team_join",
                                "def": 0,
                                "desc": "8点后自动领战斗/积分/结算奖励 0=否 1=是"
                            },
                            {
                                "key": "jifen_gift",
                                "def": 0,
                                "desc": "自动领取成就奖励 0=否 1=是"
                            },
                            {
                                "key": "chengjiu_gift",
                                "def": 0,
                                "desc": "商店兑换勾选项（value 数组）"
                            },
                            {
                                "key": "zxtc_exc",
                                "def": [],
                                "desc": "zxtc_exc"
                            },
                            {
                                "key": "xgmg_exc",
                                "def": [],
                                "desc": "xgmg_exc"
                            },
                            {
                                "key": "qmbz_exc",
                                "def": [],
                                "desc": "qmbz_exc"
                            },
                            {
                                "key": "shark.rule.chengjiu_gift",
                                "def": 0,
                                "desc": "shark.rule.chengjiu_gift"
                            },
                            {
                                "key": "shark.rule.jifen_gift",
                                "def": 0,
                                "desc": "shark.rule.jifen_gift"
                            },
                            {
                                "key": "shark.rule.share_gift",
                                "def": 0,
                                "desc": "shark.rule.share_gift"
                            },
                            {
                                "key": "shark.rule.team_join",
                                "def": 0,
                                "desc": "shark.rule.team_join"
                            },
                            {
                                "key": "shark.rule.team_up",
                                "def": 0,
                                "desc": "shark.rule.team_up"
                            }
                        ]
                    }
                ]
            }
        ],
        "dedupNotes": "牧野争霸自动报名、领奖与商店兑换（3队×13人）"
    },
    {
        "id": "矿山_养鲨鱼的高哥_0_27_1",
        "plugin": "矿山",
        "dir": "矿山[养鲨鱼的高哥]@0.27.1",
        "author": "养鲨鱼的高哥",
        "version": "0.27.1",
        "domain": "farm",
        "description": "矿山脱手神器",
        "restart": "random&newday",
        "order": 2,
        "spz": "矿山[养鲨鱼的高哥]@0.27.1.spz",
        "sha256": "814fc79ade63d57e72dedb7054c843d631bf05ffba1fd9f6973cf820698144cb",
        "cgiEndpoints": [
            "{!nc}act_ios_kgsd",
            "{!nc}act_ios_kgtg",
            "{!nc}act_ios_mine",
            "{!nc}act_ios_xyb",
            "{!nc}cgi_common_activity",
            "{!nc}cgi_distant_mine",
            "{!nc}cgi_dreamy_arena",
            "{!nc}cgi_equip_mine",
            "{!nc}cgi_farm_mobile_vip",
            "{!nc}cgi_farm_qzuan_query",
            "{!nc}cgi_ios_mine",
            "{!nc}cgi_mine_activity",
            "{!nc}cgi_mine_cooperation"
        ],
        "defaultRule": {
            "enable": false,
            "harvest_enable": true,
            "harvest_menghuang_enable": true,
            "work_model": 1,
            "home_miners": [],
            "home_miner_sort": false,
            "disable_miners": [],
            "disable_on_no_activity": false,
            "add_hp_on_capacity_not_enough": false,
            "speed_tool_model": 1,
            "save_speed_tool_amount": 0,
            "force_dispatch_once": false,
            "force_menghuang_outside_once": false,
            "outside_batch": false,
            "outside_enable": true,
            "homework_enable": true,
            "pk_enable": true,
            "dynamic_homework_enable": false,
            "dynamic_speed_card": false,
            "dynamic_homework_hours": 22,
            "dynamic_all_miners": false,
            "dynamic_home_miners": [],
            "menghuang_enable": false,
            "menghuang_save_search": 0,
            "menghuang_search_on_workover": false,
            "menghuang_auto_up_common": false,
            "menghuang_auto_up_common_save_boshi": 0,
            "menghuang_save_up2_search": 0,
            "menghuang_add_hp_model": 0,
            "menghuang_outside_hours": 0,
            "menghuang_search_delta": 60,
            "menghuang_search_max_delta": 180,
            "menghuang_refresh_delta": 300,
            "menghuang_search_model": 0,
            "menghuang_outside_balance_enable": false,
            "menghuang_auto_set_model": 4,
            "menghuang_miner_muti_team": false,
            "menghuang_compound_enable": false,
            "menghuang_compound_mines": [],
            "menghuang_synthetic_enable": false,
            "menghuang_synthetic_mine1": [],
            "menghuang_synthetic_mine2": [],
            "menghuang_synthetic_hours": 12,
            "menghuang_teams": [
                {
                    "enable": false,
                    "miner1": null,
                    "miner1_hp_percent": 1,
                    "miner2": null,
                    "miner2_hp_percent": 1,
                    "miner3": null,
                    "miner3_hp_percent": 1,
                    "miner4": null,
                    "miner4_hp_percent": 1,
                    "auto_set_miner": false,
                    "auto_set_miner_zy": false,
                    "mines": [],
                    "sup1": null,
                    "sup2": null,
                    "sup3": null,
                    "hp_lose_percent_max": 0,
                    "work_percent_min": 100,
                    "wait_time_max": 60,
                    "mine_onwer": 0,
                    "outside_limits": [
                        999,
                        999,
                        999,
                        999,
                        999
                    ],
                    "outside_on_no_chance": true,
                    "time_not_enough_is_no_chance": false,
                    "save_miner_work_count": 0,
                    "harvest_on_no_protect": false,
                    "midway_add_hp": false,
                    "dispath_preferential": false,
                    "no_chance_on_activity": false
                }
            ],
            "outside_hours": 1,
            "outside_settings": [
                {
                    "choose_model": 0,
                    "dispatch_model": 0,
                    "search_model": 2,
                    "mine_level_min": 51,
                    "mine_level_max": 130,
                    "pit_level_max": 3,
                    "pit_level_min": 0,
                    "qq_list": [],
                    "search_cd": false,
                    "miner_ids": [],
                    "miner_star_min": 1,
                    "miner_star_max": 5,
                    "use_safe_card": false,
                    "save_safe_card_count": 0
                }
            ],
            "pk_choose_model": 1,
            "pk_save_pk_count": 0,
            "pk_on_work_over": false,
            "pk_self_miners": [],
            "pk_dispatch_model": 0,
            "pk_search_model": 2,
            "pk_mine_level_min": 51,
            "pk_mine_level_max": 130,
            "pk_pit_level_min": 0,
            "pk_pit_level_max": 3,
            "pk_qq_list": [],
            "pk_fixed_miner": false,
            "pk_other_miners": [],
            "pk_fixed_item_type": false,
            "pk_other_item_types": [],
            "pk_use_tool": true,
            "pk_after_counter_use_tool": 25,
            "pk_outside_hours": 0,
            "pk_win_rate_min": 70,
            "pk_must_win_once": true,
            "pk_use_safe_card": false,
            "pk_save_safe_card_count": 0,
            "study_enable": true,
            "study_model": 1,
            "home_miner_studys": [
                "职级",
                "寻宝",
                "效率",
                "负重"
            ],
            "outside_miner_studys": [
                "负重",
                "职级",
                "寻宝",
                "效率",
                "体力"
            ],
            "force_study_once": true,
            "speed_study": false,
            "study_need_baoshi": 0,
            "forbid_study_miners": [
                25
            ],
            "forbid_miner_studys": [
                "职级"
            ],
            "miner_study_configs": [
                {
                    "miner_ids": [],
                    "miner_studys": []
                }
            ],
            "book_synthetic_enable": false,
            "book_synthetic_model": 1,
            "book_synthetic": {},
            "book_use_enable": false,
            "book_use_model": 1,
            "miner_use_configs": [
                {
                    "miner_id": 1,
                    "miner_uses": []
                }
            ],
            "stay_to_next_day": false,
            "stay_on_no_activity": false,
            "stay_on_which_days": [
                4
            ],
            "rep_sale_enable": true,
            "rep_sale_configs": [
                {
                    "choose_model": 0,
                    "item_ids": [],
                    "item_id_min": 1,
                    "item_id_max": 7,
                    "save_model": 0,
                    "every_save_count": 0,
                    "total_save_count": 0,
                    "sale_priority": 0
                },
                {
                    "choose_model": 1,
                    "item_ids": [
                        109
                    ],
                    "item_id_min": 1,
                    "item_id_max": 7,
                    "save_model": 0,
                    "every_save_count": 10,
                    "total_save_count": 0,
                    "sale_priority": 0
                }
            ],
            "month_card_sign": false,
            "rep_auto_upgrade": false,
            "rep_auto_upgrade_max": 7000,
            "rep_upgrade_buy_model": 0,
            "mine_auto_upgrade": false,
            "mine_upgrade_save_baoshi": 0,
            "ronglu_auto_upgrade": false,
            "ronglu_upgrade_lv": 1,
            "pit_auto_unlock": false,
            "pit_up_model": 1,
            "box_auto_recv": true,
            "task_auto_recv": true,
            "tiechui_auto_get": true,
            "zadan_model": 1,
            "ronglu_auto_open": false,
            "ronglu_tongyaoshi_open": false,
            "ronglu_yingyaoshi_open": false,
            "ronglu_lingli_open": false,
            "equip_wear_model": 0,
            "equip_star1_skip": false,
            "equip_auto_decompose_lv": false,
            "equip_auto_decompose_lan": false,
            "equip_skip_miners": [],
            "daibi_exchange_count": 0,
            "hongquan_exchange_count": 0,
            "lvquan_exchange_count": 0,
            "ronglian_enable": true,
            "ronglian_count_model": 0,
            "ronglian_save_configs": [
                {
                    "choose_model": 0,
                    "item_ids": [],
                    "item_id_min": 11,
                    "item_id_max": 46,
                    "save_model": 0,
                    "every_save_count": 0,
                    "total_save_count": 0
                }
            ],
            "miner_unlock_enable": false,
            "miner_free_unlock_enable": false,
            "miner_unlock_count": 4,
            "miner_auto_recycle": false,
            "miner_auto_release": false,
            "miner_baoshi_hire_model": 0,
            "miner_baoshi_hire_miners": [],
            "miner_zuan_hire_model": 0,
            "miner_zuan_hire_miners": [],
            "miner_daibi_hire_model": 0,
            "miner_daibi_hire_miners": [],
            "miner_daibi_hire_percent": 100,
            "miner_hongquan_hire_model": 0,
            "miner_hongquan_hire_miners": [],
            "miner_lvquan_hire_model": 0,
            "miner_lvquan_hire_miners": [],
            "miner_refresh": false,
            "miner_dismissal_model": 0,
            "miner_dismissal_on_activity": false,
            "miner_dismissal_miners": [],
            "dreamy_arena_jg_model": 4,
            "dreamy_arena_fs_model": 0,
            "dreamy_arena_auto_pk": true,
            "dreamy_arena_auto_reward": true,
            "dreamy_arena_pk_hours": 6,
            "dreamy_arena_pk_save_count": 0,
            "dreamy_arena_pk_consume_all_after_23": false,
            "free_miner_enable": false,
            "free_miner_gift": false,
            "common_task_enable": false,
            "cooperation_enable": false,
            "cooperation_auto_join": false,
            "cooperation_auto_dispatch": false,
            "cooperation_dispatch_after22": false,
            "cooperation_auto_work": false,
            "cooperation_work_miner_id": 0,
            "cooperation_auto_sale_self": false,
            "cooperation_auto_sale_team": false,
            "cooperation_auto_buy_items": [],
            "shop_enable": false,
            "shop_buy_item_once": false,
            "shop_buy_start_hours": 1,
            "shop_buy_item_count": [],
            "shop_buy_item_id": [],
            "shop_buy_item_weight": [],
            "mine_shop_enable": false,
            "mine_shop_buy_item": [],
            "chijing_reward": false,
            "zywjn_enable": false,
            "zywjn_least_shuijing": 0,
            "zywjn_least_baoshi": 10000,
            "zywjn_least_caibao": 0,
            "zywjn_upgrade": [],
            "zywjn_upgrade_config": []
        },
        "modules": [
            {
                "id": "mod_1",
                "name": "派遣列表",
                "features": [
                    {
                        "id": "feat_1",
                        "name": "派遣列表",
                        "desc": "矿山脱手神器 · 涉及 13 个官方 CGI 接口",
                        "canonical": true,
                        "merged": [],
                        "keys": [
                            {
                                "key": "enable",
                                "def": false,
                                "desc": "enable"
                            },
                            {
                                "key": "harvest_enable",
                                "def": true,
                                "desc": "harvest_enable"
                            },
                            {
                                "key": "harvest_menghuang_enable",
                                "def": true,
                                "desc": "harvest_menghuang_enable"
                            },
                            {
                                "key": "work_model",
                                "def": 1,
                                "desc": "work_model"
                            },
                            {
                                "key": "home_miners",
                                "def": [],
                                "desc": "home_miners"
                            },
                            {
                                "key": "home_miner_sort",
                                "def": false,
                                "desc": "home_miner_sort"
                            },
                            {
                                "key": "disable_miners",
                                "def": [],
                                "desc": "disable_miners"
                            },
                            {
                                "key": "disable_on_no_activity",
                                "def": false,
                                "desc": "disable_on_no_activity"
                            },
                            {
                                "key": "add_hp_on_capacity_not_enough",
                                "def": false,
                                "desc": "add_hp_on_capacity_not_enough"
                            },
                            {
                                "key": "speed_tool_model",
                                "def": 1,
                                "desc": "speed_tool_model"
                            },
                            {
                                "key": "save_speed_tool_amount",
                                "def": 0,
                                "desc": "save_speed_tool_amount"
                            },
                            {
                                "key": "force_dispatch_once",
                                "def": false,
                                "desc": "force_dispatch_once"
                            },
                            {
                                "key": "force_menghuang_outside_once",
                                "def": false,
                                "desc": "force_menghuang_outside_once"
                            },
                            {
                                "key": "outside_batch",
                                "def": false,
                                "desc": "outside_batch"
                            },
                            {
                                "key": "outside_enable",
                                "def": true,
                                "desc": "outside_enable"
                            },
                            {
                                "key": "homework_enable",
                                "def": true,
                                "desc": "homework_enable"
                            },
                            {
                                "key": "pk_enable",
                                "def": true,
                                "desc": "pk_enable"
                            },
                            {
                                "key": "dynamic_homework_enable",
                                "def": false,
                                "desc": "dynamic_homework_enable"
                            },
                            {
                                "key": "dynamic_speed_card",
                                "def": false,
                                "desc": "dynamic_speed_card"
                            },
                            {
                                "key": "dynamic_homework_hours",
                                "def": 22,
                                "desc": "dynamic_homework_hours"
                            },
                            {
                                "key": "dynamic_all_miners",
                                "def": false,
                                "desc": "dynamic_all_miners"
                            },
                            {
                                "key": "dynamic_home_miners",
                                "def": [],
                                "desc": "dynamic_home_miners"
                            },
                            {
                                "key": "menghuang_enable",
                                "def": false,
                                "desc": "menghuang_enable"
                            },
                            {
                                "key": "menghuang_save_search",
                                "def": 0,
                                "desc": "menghuang_save_search"
                            },
                            {
                                "key": "menghuang_search_on_workover",
                                "def": false,
                                "desc": "menghuang_search_on_workover"
                            },
                            {
                                "key": "menghuang_auto_up_common",
                                "def": false,
                                "desc": "menghuang_auto_up_common"
                            },
                            {
                                "key": "menghuang_auto_up_common_save_boshi",
                                "def": 0,
                                "desc": "menghuang_auto_up_common_save_boshi"
                            },
                            {
                                "key": "menghuang_save_up2_search",
                                "def": 0,
                                "desc": "menghuang_save_up2_search"
                            },
                            {
                                "key": "menghuang_add_hp_model",
                                "def": 0,
                                "desc": "menghuang_add_hp_model"
                            },
                            {
                                "key": "menghuang_outside_hours",
                                "def": 0,
                                "desc": "menghuang_outside_hours"
                            },
                            {
                                "key": "menghuang_search_delta",
                                "def": 60,
                                "desc": "menghuang_search_delta"
                            },
                            {
                                "key": "menghuang_search_max_delta",
                                "def": 180,
                                "desc": "menghuang_search_max_delta"
                            },
                            {
                                "key": "menghuang_refresh_delta",
                                "def": 300,
                                "desc": "menghuang_refresh_delta"
                            },
                            {
                                "key": "menghuang_search_model",
                                "def": 0,
                                "desc": "menghuang_search_model"
                            },
                            {
                                "key": "menghuang_outside_balance_enable",
                                "def": false,
                                "desc": "menghuang_outside_balance_enable"
                            },
                            {
                                "key": "menghuang_auto_set_model",
                                "def": 4,
                                "desc": "menghuang_auto_set_model"
                            },
                            {
                                "key": "menghuang_miner_muti_team",
                                "def": false,
                                "desc": "menghuang_miner_muti_team"
                            },
                            {
                                "key": "menghuang_compound_enable",
                                "def": false,
                                "desc": "menghuang_compound_enable"
                            },
                            {
                                "key": "menghuang_compound_mines",
                                "def": [],
                                "desc": "menghuang_compound_mines"
                            },
                            {
                                "key": "menghuang_synthetic_enable",
                                "def": false,
                                "desc": "menghuang_synthetic_enable"
                            },
                            {
                                "key": "menghuang_synthetic_mine1",
                                "def": [],
                                "desc": "menghuang_synthetic_mine1"
                            },
                            {
                                "key": "menghuang_synthetic_mine2",
                                "def": [],
                                "desc": "menghuang_synthetic_mine2"
                            },
                            {
                                "key": "menghuang_synthetic_hours",
                                "def": 12,
                                "desc": "menghuang_synthetic_hours"
                            },
                            {
                                "key": "menghuang_teams",
                                "def": [
                                    {
                                        "enable": false,
                                        "miner1": null,
                                        "miner1_hp_percent": 1,
                                        "miner2": null,
                                        "miner2_hp_percent": 1,
                                        "miner3": null,
                                        "miner3_hp_percent": 1,
                                        "miner4": null,
                                        "miner4_hp_percent": 1,
                                        "auto_set_miner": false,
                                        "auto_set_miner_zy": false,
                                        "mines": [],
                                        "sup1": null,
                                        "sup2": null,
                                        "sup3": null,
                                        "hp_lose_percent_max": 0,
                                        "work_percent_min": 100,
                                        "wait_time_max": 60,
                                        "mine_onwer": 0,
                                        "outside_limits": [
                                            999,
                                            999,
                                            999,
                                            999,
                                            999
                                        ],
                                        "outside_on_no_chance": true,
                                        "time_not_enough_is_no_chance": false,
                                        "save_miner_work_count": 0,
                                        "harvest_on_no_protect": false,
                                        "midway_add_hp": false,
                                        "dispath_preferential": false,
                                        "no_chance_on_activity": false
                                    }
                                ],
                                "desc": "menghuang_teams"
                            },
                            {
                                "key": "outside_hours",
                                "def": 1,
                                "desc": "outside_hours"
                            },
                            {
                                "key": "outside_settings",
                                "def": [
                                    {
                                        "choose_model": 0,
                                        "dispatch_model": 0,
                                        "search_model": 2,
                                        "mine_level_min": 51,
                                        "mine_level_max": 130,
                                        "pit_level_max": 3,
                                        "pit_level_min": 0,
                                        "qq_list": [],
                                        "search_cd": false,
                                        "miner_ids": [],
                                        "miner_star_min": 1,
                                        "miner_star_max": 5,
                                        "use_safe_card": false,
                                        "save_safe_card_count": 0
                                    }
                                ],
                                "desc": "outside_settings"
                            },
                            {
                                "key": "pk_choose_model",
                                "def": 1,
                                "desc": "pk_choose_model"
                            },
                            {
                                "key": "pk_save_pk_count",
                                "def": 0,
                                "desc": "pk_save_pk_count"
                            },
                            {
                                "key": "pk_on_work_over",
                                "def": false,
                                "desc": "pk_on_work_over"
                            },
                            {
                                "key": "pk_self_miners",
                                "def": [],
                                "desc": "pk_self_miners"
                            },
                            {
                                "key": "pk_dispatch_model",
                                "def": 0,
                                "desc": "pk_dispatch_model"
                            },
                            {
                                "key": "pk_search_model",
                                "def": 2,
                                "desc": "pk_search_model"
                            },
                            {
                                "key": "pk_mine_level_min",
                                "def": 51,
                                "desc": "pk_mine_level_min"
                            },
                            {
                                "key": "pk_mine_level_max",
                                "def": 130,
                                "desc": "pk_mine_level_max"
                            },
                            {
                                "key": "pk_pit_level_min",
                                "def": 0,
                                "desc": "pk_pit_level_min"
                            },
                            {
                                "key": "pk_pit_level_max",
                                "def": 3,
                                "desc": "pk_pit_level_max"
                            },
                            {
                                "key": "pk_qq_list",
                                "def": [],
                                "desc": "pk_qq_list"
                            },
                            {
                                "key": "pk_fixed_miner",
                                "def": false,
                                "desc": "pk_fixed_miner"
                            },
                            {
                                "key": "pk_other_miners",
                                "def": [],
                                "desc": "pk_other_miners"
                            },
                            {
                                "key": "pk_fixed_item_type",
                                "def": false,
                                "desc": "pk_fixed_item_type"
                            },
                            {
                                "key": "pk_other_item_types",
                                "def": [],
                                "desc": "pk_other_item_types"
                            },
                            {
                                "key": "pk_use_tool",
                                "def": true,
                                "desc": "pk_use_tool"
                            },
                            {
                                "key": "pk_after_counter_use_tool",
                                "def": 25,
                                "desc": "pk_after_counter_use_tool"
                            },
                            {
                                "key": "pk_outside_hours",
                                "def": 0,
                                "desc": "pk_outside_hours"
                            },
                            {
                                "key": "pk_win_rate_min",
                                "def": 70,
                                "desc": "pk_win_rate_min"
                            },
                            {
                                "key": "pk_must_win_once",
                                "def": true,
                                "desc": "pk_must_win_once"
                            },
                            {
                                "key": "pk_use_safe_card",
                                "def": false,
                                "desc": "pk_use_safe_card"
                            },
                            {
                                "key": "pk_save_safe_card_count",
                                "def": 0,
                                "desc": "pk_save_safe_card_count"
                            },
                            {
                                "key": "study_enable",
                                "def": true,
                                "desc": "study_enable"
                            },
                            {
                                "key": "study_model",
                                "def": 1,
                                "desc": "study_model"
                            },
                            {
                                "key": "home_miner_studys",
                                "def": [
                                    "职级",
                                    "寻宝",
                                    "效率",
                                    "负重"
                                ],
                                "desc": "home_miner_studys"
                            },
                            {
                                "key": "outside_miner_studys",
                                "def": [
                                    "负重",
                                    "职级",
                                    "寻宝",
                                    "效率",
                                    "体力"
                                ],
                                "desc": "outside_miner_studys"
                            },
                            {
                                "key": "force_study_once",
                                "def": true,
                                "desc": "force_study_once"
                            },
                            {
                                "key": "speed_study",
                                "def": false,
                                "desc": "speed_study"
                            },
                            {
                                "key": "study_need_baoshi",
                                "def": 0,
                                "desc": "study_need_baoshi"
                            },
                            {
                                "key": "forbid_study_miners",
                                "def": [
                                    25
                                ],
                                "desc": "forbid_study_miners"
                            },
                            {
                                "key": "forbid_miner_studys",
                                "def": [
                                    "职级"
                                ],
                                "desc": "forbid_miner_studys"
                            },
                            {
                                "key": "miner_study_configs",
                                "def": [
                                    {
                                        "miner_ids": [],
                                        "miner_studys": []
                                    }
                                ],
                                "desc": "miner_study_configs"
                            },
                            {
                                "key": "book_synthetic_enable",
                                "def": false,
                                "desc": "book_synthetic_enable"
                            },
                            {
                                "key": "book_synthetic_model",
                                "def": 1,
                                "desc": "book_synthetic_model"
                            },
                            {
                                "key": "book_synthetic",
                                "def": {},
                                "desc": "book_synthetic"
                            },
                            {
                                "key": "book_use_enable",
                                "def": false,
                                "desc": "book_use_enable"
                            },
                            {
                                "key": "book_use_model",
                                "def": 1,
                                "desc": "book_use_model"
                            },
                            {
                                "key": "miner_use_configs",
                                "def": [
                                    {
                                        "miner_id": 1,
                                        "miner_uses": []
                                    }
                                ],
                                "desc": "miner_use_configs"
                            },
                            {
                                "key": "stay_to_next_day",
                                "def": false,
                                "desc": "stay_to_next_day"
                            },
                            {
                                "key": "stay_on_no_activity",
                                "def": false,
                                "desc": "stay_on_no_activity"
                            },
                            {
                                "key": "stay_on_which_days",
                                "def": [
                                    4
                                ],
                                "desc": "stay_on_which_days"
                            },
                            {
                                "key": "rep_sale_enable",
                                "def": true,
                                "desc": "rep_sale_enable"
                            },
                            {
                                "key": "rep_sale_configs",
                                "def": [
                                    {
                                        "choose_model": 0,
                                        "item_ids": [],
                                        "item_id_min": 1,
                                        "item_id_max": 7,
                                        "save_model": 0,
                                        "every_save_count": 0,
                                        "total_save_count": 0,
                                        "sale_priority": 0
                                    },
                                    {
                                        "choose_model": 1,
                                        "item_ids": [
                                            109
                                        ],
                                        "item_id_min": 1,
                                        "item_id_max": 7,
                                        "save_model": 0,
                                        "every_save_count": 10,
                                        "total_save_count": 0,
                                        "sale_priority": 0
                                    }
                                ],
                                "desc": "rep_sale_configs"
                            },
                            {
                                "key": "month_card_sign",
                                "def": false,
                                "desc": "month_card_sign"
                            },
                            {
                                "key": "rep_auto_upgrade",
                                "def": false,
                                "desc": "rep_auto_upgrade"
                            },
                            {
                                "key": "rep_auto_upgrade_max",
                                "def": 7000,
                                "desc": "rep_auto_upgrade_max"
                            },
                            {
                                "key": "rep_upgrade_buy_model",
                                "def": 0,
                                "desc": "rep_upgrade_buy_model"
                            },
                            {
                                "key": "mine_auto_upgrade",
                                "def": false,
                                "desc": "mine_auto_upgrade"
                            },
                            {
                                "key": "mine_upgrade_save_baoshi",
                                "def": 0,
                                "desc": "mine_upgrade_save_baoshi"
                            },
                            {
                                "key": "ronglu_auto_upgrade",
                                "def": false,
                                "desc": "ronglu_auto_upgrade"
                            },
                            {
                                "key": "ronglu_upgrade_lv",
                                "def": 1,
                                "desc": "ronglu_upgrade_lv"
                            },
                            {
                                "key": "pit_auto_unlock",
                                "def": false,
                                "desc": "pit_auto_unlock"
                            },
                            {
                                "key": "pit_up_model",
                                "def": 1,
                                "desc": "pit_up_model"
                            },
                            {
                                "key": "box_auto_recv",
                                "def": true,
                                "desc": "box_auto_recv"
                            },
                            {
                                "key": "task_auto_recv",
                                "def": true,
                                "desc": "task_auto_recv"
                            },
                            {
                                "key": "tiechui_auto_get",
                                "def": true,
                                "desc": "tiechui_auto_get"
                            },
                            {
                                "key": "zadan_model",
                                "def": 1,
                                "desc": "zadan_model"
                            },
                            {
                                "key": "ronglu_auto_open",
                                "def": false,
                                "desc": "ronglu_auto_open"
                            },
                            {
                                "key": "ronglu_tongyaoshi_open",
                                "def": false,
                                "desc": "ronglu_tongyaoshi_open"
                            },
                            {
                                "key": "ronglu_yingyaoshi_open",
                                "def": false,
                                "desc": "ronglu_yingyaoshi_open"
                            },
                            {
                                "key": "ronglu_lingli_open",
                                "def": false,
                                "desc": "ronglu_lingli_open"
                            },
                            {
                                "key": "equip_wear_model",
                                "def": 0,
                                "desc": "equip_wear_model"
                            },
                            {
                                "key": "equip_star1_skip",
                                "def": false,
                                "desc": "equip_star1_skip"
                            },
                            {
                                "key": "equip_auto_decompose_lv",
                                "def": false,
                                "desc": "equip_auto_decompose_lv"
                            },
                            {
                                "key": "equip_auto_decompose_lan",
                                "def": false,
                                "desc": "equip_auto_decompose_lan"
                            },
                            {
                                "key": "equip_skip_miners",
                                "def": [],
                                "desc": "equip_skip_miners"
                            },
                            {
                                "key": "daibi_exchange_count",
                                "def": 0,
                                "desc": "daibi_exchange_count"
                            },
                            {
                                "key": "hongquan_exchange_count",
                                "def": 0,
                                "desc": "hongquan_exchange_count"
                            },
                            {
                                "key": "lvquan_exchange_count",
                                "def": 0,
                                "desc": "lvquan_exchange_count"
                            },
                            {
                                "key": "ronglian_enable",
                                "def": true,
                                "desc": "ronglian_enable"
                            },
                            {
                                "key": "ronglian_count_model",
                                "def": 0,
                                "desc": "ronglian_count_model"
                            },
                            {
                                "key": "ronglian_save_configs",
                                "def": [
                                    {
                                        "choose_model": 0,
                                        "item_ids": [],
                                        "item_id_min": 11,
                                        "item_id_max": 46,
                                        "save_model": 0,
                                        "every_save_count": 0,
                                        "total_save_count": 0
                                    }
                                ],
                                "desc": "ronglian_save_configs"
                            },
                            {
                                "key": "miner_unlock_enable",
                                "def": false,
                                "desc": "miner_unlock_enable"
                            },
                            {
                                "key": "miner_free_unlock_enable",
                                "def": false,
                                "desc": "miner_free_unlock_enable"
                            },
                            {
                                "key": "miner_unlock_count",
                                "def": 4,
                                "desc": "miner_unlock_count"
                            },
                            {
                                "key": "miner_auto_recycle",
                                "def": false,
                                "desc": "miner_auto_recycle"
                            },
                            {
                                "key": "miner_auto_release",
                                "def": false,
                                "desc": "miner_auto_release"
                            },
                            {
                                "key": "miner_baoshi_hire_model",
                                "def": 0,
                                "desc": "miner_baoshi_hire_model"
                            },
                            {
                                "key": "miner_baoshi_hire_miners",
                                "def": [],
                                "desc": "miner_baoshi_hire_miners"
                            },
                            {
                                "key": "miner_zuan_hire_model",
                                "def": 0,
                                "desc": "miner_zuan_hire_model"
                            },
                            {
                                "key": "miner_zuan_hire_miners",
                                "def": [],
                                "desc": "miner_zuan_hire_miners"
                            },
                            {
                                "key": "miner_daibi_hire_model",
                                "def": 0,
                                "desc": "miner_daibi_hire_model"
                            },
                            {
                                "key": "miner_daibi_hire_miners",
                                "def": [],
                                "desc": "miner_daibi_hire_miners"
                            },
                            {
                                "key": "miner_daibi_hire_percent",
                                "def": 100,
                                "desc": "miner_daibi_hire_percent"
                            },
                            {
                                "key": "miner_hongquan_hire_model",
                                "def": 0,
                                "desc": "miner_hongquan_hire_model"
                            },
                            {
                                "key": "miner_hongquan_hire_miners",
                                "def": [],
                                "desc": "miner_hongquan_hire_miners"
                            },
                            {
                                "key": "miner_lvquan_hire_model",
                                "def": 0,
                                "desc": "miner_lvquan_hire_model"
                            },
                            {
                                "key": "miner_lvquan_hire_miners",
                                "def": [],
                                "desc": "miner_lvquan_hire_miners"
                            },
                            {
                                "key": "miner_refresh",
                                "def": false,
                                "desc": "miner_refresh"
                            },
                            {
                                "key": "miner_dismissal_model",
                                "def": 0,
                                "desc": "miner_dismissal_model"
                            },
                            {
                                "key": "miner_dismissal_on_activity",
                                "def": false,
                                "desc": "miner_dismissal_on_activity"
                            },
                            {
                                "key": "miner_dismissal_miners",
                                "def": [],
                                "desc": "miner_dismissal_miners"
                            },
                            {
                                "key": "dreamy_arena_jg_model",
                                "def": 4,
                                "desc": "dreamy_arena_jg_model"
                            },
                            {
                                "key": "dreamy_arena_fs_model",
                                "def": 0,
                                "desc": "dreamy_arena_fs_model"
                            },
                            {
                                "key": "dreamy_arena_auto_pk",
                                "def": true,
                                "desc": "dreamy_arena_auto_pk"
                            },
                            {
                                "key": "dreamy_arena_auto_reward",
                                "def": true,
                                "desc": "dreamy_arena_auto_reward"
                            },
                            {
                                "key": "dreamy_arena_pk_hours",
                                "def": 6,
                                "desc": "dreamy_arena_pk_hours"
                            },
                            {
                                "key": "dreamy_arena_pk_save_count",
                                "def": 0,
                                "desc": "dreamy_arena_pk_save_count"
                            },
                            {
                                "key": "dreamy_arena_pk_consume_all_after_23",
                                "def": false,
                                "desc": "dreamy_arena_pk_consume_all_after_23"
                            },
                            {
                                "key": "free_miner_enable",
                                "def": false,
                                "desc": "free_miner_enable"
                            },
                            {
                                "key": "free_miner_gift",
                                "def": false,
                                "desc": "free_miner_gift"
                            },
                            {
                                "key": "common_task_enable",
                                "def": false,
                                "desc": "common_task_enable"
                            },
                            {
                                "key": "cooperation_enable",
                                "def": false,
                                "desc": "cooperation_enable"
                            },
                            {
                                "key": "cooperation_auto_join",
                                "def": false,
                                "desc": "cooperation_auto_join"
                            },
                            {
                                "key": "cooperation_auto_dispatch",
                                "def": false,
                                "desc": "cooperation_auto_dispatch"
                            },
                            {
                                "key": "cooperation_dispatch_after22",
                                "def": false,
                                "desc": "cooperation_dispatch_after22"
                            },
                            {
                                "key": "cooperation_auto_work",
                                "def": false,
                                "desc": "cooperation_auto_work"
                            },
                            {
                                "key": "cooperation_work_miner_id",
                                "def": 0,
                                "desc": "cooperation_work_miner_id"
                            },
                            {
                                "key": "cooperation_auto_sale_self",
                                "def": false,
                                "desc": "cooperation_auto_sale_self"
                            },
                            {
                                "key": "cooperation_auto_sale_team",
                                "def": false,
                                "desc": "cooperation_auto_sale_team"
                            },
                            {
                                "key": "cooperation_auto_buy_items",
                                "def": [],
                                "desc": "cooperation_auto_buy_items"
                            },
                            {
                                "key": "shop_enable",
                                "def": false,
                                "desc": "shop_enable"
                            },
                            {
                                "key": "shop_buy_item_once",
                                "def": false,
                                "desc": "shop_buy_item_once"
                            },
                            {
                                "key": "shop_buy_start_hours",
                                "def": 1,
                                "desc": "shop_buy_start_hours"
                            },
                            {
                                "key": "shop_buy_item_count",
                                "def": [],
                                "desc": "shop_buy_item_count"
                            },
                            {
                                "key": "shop_buy_item_id",
                                "def": [],
                                "desc": "shop_buy_item_id"
                            },
                            {
                                "key": "shop_buy_item_weight",
                                "def": [],
                                "desc": "shop_buy_item_weight"
                            },
                            {
                                "key": "mine_shop_enable",
                                "def": false,
                                "desc": "mine_shop_enable"
                            },
                            {
                                "key": "mine_shop_buy_item",
                                "def": [],
                                "desc": "mine_shop_buy_item"
                            },
                            {
                                "key": "chijing_reward",
                                "def": false,
                                "desc": "chijing_reward"
                            },
                            {
                                "key": "zywjn_enable",
                                "def": false,
                                "desc": "zywjn_enable"
                            },
                            {
                                "key": "zywjn_least_shuijing",
                                "def": 0,
                                "desc": "zywjn_least_shuijing"
                            },
                            {
                                "key": "zywjn_least_baoshi",
                                "def": 10000,
                                "desc": "zywjn_least_baoshi"
                            },
                            {
                                "key": "zywjn_least_caibao",
                                "def": 0,
                                "desc": "旧配置, 若干个版本后删除"
                            },
                            {
                                "key": "zywjn_upgrade",
                                "def": [],
                                "desc": "zywjn_upgrade"
                            },
                            {
                                "key": "zywjn_upgrade_config",
                                "def": [],
                                "desc": "zywjn_upgrade_config"
                            },
                            {
                                "key": "choose_model",
                                "def": false,
                                "desc": "挑选模式:"
                            },
                            {
                                "key": "every_save_count",
                                "def": false,
                                "desc": "每项最多保留数量:"
                            },
                            {
                                "key": "level",
                                "def": false,
                                "desc": "(index+1)+'号支援位：'"
                            },
                            {
                                "key": "miner_id",
                                "def": false,
                                "desc": "强化矿工:"
                            },
                            {
                                "key": "miner_ids",
                                "def": false,
                                "desc": "培训矿工:"
                            },
                            {
                                "key": "miner_studys",
                                "def": false,
                                "desc": "培训项目:"
                            },
                            {
                                "key": "miner_uses",
                                "def": false,
                                "desc": "强化项目:"
                            },
                            {
                                "key": "sale_priority",
                                "def": false,
                                "desc": "出售优先级:"
                            },
                            {
                                "key": "save_model",
                                "def": false,
                                "desc": "保留模式:"
                            },
                            {
                                "key": "total_save_count",
                                "def": false,
                                "desc": "每项至少保留数量:"
                            },
                            {
                                "key": "weight",
                                "def": false,
                                "desc": "weight"
                            }
                        ]
                    }
                ]
            },
            {
                "id": "mod_2",
                "name": "矿山列表",
                "features": [
                    {
                        "id": "feat_2",
                        "name": "矿山列表",
                        "desc": "矿山[养鲨鱼的高哥]@0.27.1 — 矿山列表 自动化模块",
                        "canonical": true,
                        "merged": [],
                        "keys": [
                            {
                                "key": "exchangeCount",
                                "def": false,
                                "desc": "exchangeCount"
                            },
                            {
                                "key": "mainViewMode",
                                "def": false,
                                "desc": "mainViewMode"
                            },
                            {
                                "key": "menghuanBatchSettingData.midway_add_hp",
                                "def": false,
                                "desc": "menghuanBatchSettingData.midway_add_hp"
                            },
                            {
                                "key": "menghuanBatchSettingData.mine_onwer",
                                "def": false,
                                "desc": "menghuanBatchSettingData.mine_onwer"
                            },
                            {
                                "key": "menghuanBatchSettingData.mines",
                                "def": false,
                                "desc": "menghuanBatchSettingData.mines"
                            },
                            {
                                "key": "menghuanBatchSettingData.no_chance_on_activity",
                                "def": false,
                                "desc": "menghuanBatchSettingData.no_chance_on_activity"
                            },
                            {
                                "key": "menghuanBatchSettingData.outside_on_no_chance",
                                "def": false,
                                "desc": "menghuanBatchSettingData.outside_on_no_chance"
                            },
                            {
                                "key": "menghuanBatchSettingData.save_miner_work_count",
                                "def": false,
                                "desc": "menghuanBatchSettingData.save_miner_work_count"
                            },
                            {
                                "key": "menghuanBatchSettingData.time_not_enough_is_no_chance",
                                "def": false,
                                "desc": "menghuanBatchSettingData.time_not_enough_is_no_chance"
                            },
                            {
                                "key": "menghuanBatchSettingData.wait_time_max",
                                "def": false,
                                "desc": "menghuanBatchSettingData.wait_time_max"
                            },
                            {
                                "key": "menghuanBatchSettingData.work_percent_min",
                                "def": false,
                                "desc": "menghuanBatchSettingData.work_percent_min"
                            },
                            {
                                "key": "menghuanBatchSettingDialogVisible",
                                "def": false,
                                "desc": "menghuanBatchSettingDialogVisible"
                            },
                            {
                                "key": "menghuanBatchSettingTeams",
                                "def": false,
                                "desc": "应用队伍:"
                            },
                            {
                                "key": "mineShopVisible",
                                "def": false,
                                "desc": "mineShopVisible"
                            },
                            {
                                "key": "outsideLevelMaxDisplayLevel",
                                "def": false,
                                "desc": "outsideLevelMaxDisplayLevel"
                            },
                            {
                                "key": "outsideLevelMaxName",
                                "def": false,
                                "desc": "最高矿山等级:"
                            },
                            {
                                "key": "outsideLevelMinDisplayLevel",
                                "def": false,
                                "desc": "outsideLevelMinDisplayLevel"
                            },
                            {
                                "key": "outsideLevelMinName",
                                "def": false,
                                "desc": "最低矿山等级:"
                            },
                            {
                                "key": "pkLevelMaxDisplayLevel",
                                "def": false,
                                "desc": "pkLevelMaxDisplayLevel"
                            },
                            {
                                "key": "pkLevelMaxName",
                                "def": false,
                                "desc": "最高矿山等级:"
                            },
                            {
                                "key": "pkLevelMinDisplayLevel",
                                "def": false,
                                "desc": "pkLevelMinDisplayLevel"
                            },
                            {
                                "key": "pkLevelMinName",
                                "def": false,
                                "desc": "最低矿山等级:"
                            },
                            {
                                "key": "selectedItems",
                                "def": false,
                                "desc": "选择道具"
                            },
                            {
                                "key": "sellItemCount",
                                "def": false,
                                "desc": "sellItemCount"
                            },
                            {
                                "key": "sellItemVisible",
                                "def": false,
                                "desc": "sellItemVisible"
                            },
                            {
                                "key": "shark.rule.add_hp_on_capacity_not_enough",
                                "def": false,
                                "desc": "shark.rule.add_hp_on_capacity_not_enough"
                            },
                            {
                                "key": "shark.rule.book_synthetic_enable",
                                "def": false,
                                "desc": "shark.rule.book_synthetic_enable"
                            },
                            {
                                "key": "shark.rule.book_synthetic_model",
                                "def": 1,
                                "desc": "shark.rule.book_synthetic_model"
                            },
                            {
                                "key": "shark.rule.book_use_enable",
                                "def": false,
                                "desc": "shark.rule.book_use_enable"
                            },
                            {
                                "key": "shark.rule.book_use_model",
                                "def": 1,
                                "desc": "shark.rule.book_use_model"
                            },
                            {
                                "key": "shark.rule.box_auto_recv",
                                "def": true,
                                "desc": "shark.rule.box_auto_recv"
                            },
                            {
                                "key": "shark.rule.chijing_reward",
                                "def": false,
                                "desc": "shark.rule.chijing_reward"
                            },
                            {
                                "key": "shark.rule.common_task_enable",
                                "def": false,
                                "desc": "shark.rule.common_task_enable"
                            },
                            {
                                "key": "shark.rule.cooperation_auto_buy_items",
                                "def": [],
                                "desc": "shark.rule.cooperation_auto_buy_items"
                            },
                            {
                                "key": "shark.rule.cooperation_auto_dispatch",
                                "def": false,
                                "desc": "shark.rule.cooperation_auto_dispatch"
                            },
                            {
                                "key": "shark.rule.cooperation_auto_join",
                                "def": false,
                                "desc": "shark.rule.cooperation_auto_join"
                            },
                            {
                                "key": "shark.rule.cooperation_auto_sale_self",
                                "def": false,
                                "desc": "shark.rule.cooperation_auto_sale_self"
                            },
                            {
                                "key": "shark.rule.cooperation_auto_sale_team",
                                "def": false,
                                "desc": "shark.rule.cooperation_auto_sale_team"
                            },
                            {
                                "key": "shark.rule.cooperation_auto_work",
                                "def": false,
                                "desc": "shark.rule.cooperation_auto_work"
                            },
                            {
                                "key": "shark.rule.cooperation_dispatch_after22",
                                "def": false,
                                "desc": "shark.rule.cooperation_dispatch_after22"
                            },
                            {
                                "key": "shark.rule.cooperation_enable",
                                "def": false,
                                "desc": "shark.rule.cooperation_enable"
                            },
                            {
                                "key": "shark.rule.cooperation_work_miner_id",
                                "def": 0,
                                "desc": "shark.rule.cooperation_work_miner_id"
                            },
                            {
                                "key": "shark.rule.daibi_exchange_count",
                                "def": 0,
                                "desc": "shark.rule.daibi_exchange_count"
                            },
                            {
                                "key": "shark.rule.disable_miners",
                                "def": [],
                                "desc": "shark.rule.disable_miners"
                            },
                            {
                                "key": "shark.rule.disable_on_no_activity",
                                "def": false,
                                "desc": "shark.rule.disable_on_no_activity"
                            },
                            {
                                "key": "shark.rule.dreamy_arena_auto_pk",
                                "def": true,
                                "desc": "shark.rule.dreamy_arena_auto_pk"
                            },
                            {
                                "key": "shark.rule.dreamy_arena_auto_reward",
                                "def": true,
                                "desc": "shark.rule.dreamy_arena_auto_reward"
                            },
                            {
                                "key": "shark.rule.dreamy_arena_fs_model",
                                "def": 0,
                                "desc": "shark.rule.dreamy_arena_fs_model"
                            },
                            {
                                "key": "shark.rule.dreamy_arena_jg_model",
                                "def": 4,
                                "desc": "shark.rule.dreamy_arena_jg_model"
                            },
                            {
                                "key": "shark.rule.dreamy_arena_pk_consume_all_after_23",
                                "def": false,
                                "desc": "shark.rule.dreamy_arena_pk_consume_all_after_23"
                            },
                            {
                                "key": "shark.rule.dreamy_arena_pk_hours",
                                "def": 6,
                                "desc": "shark.rule.dreamy_arena_pk_hours"
                            },
                            {
                                "key": "shark.rule.dreamy_arena_pk_save_count",
                                "def": 0,
                                "desc": "shark.rule.dreamy_arena_pk_save_count"
                            },
                            {
                                "key": "shark.rule.dynamic_all_miners",
                                "def": false,
                                "desc": "shark.rule.dynamic_all_miners"
                            },
                            {
                                "key": "shark.rule.dynamic_home_miners",
                                "def": [],
                                "desc": "shark.rule.dynamic_home_miners"
                            },
                            {
                                "key": "shark.rule.dynamic_homework_enable",
                                "def": false,
                                "desc": "shark.rule.dynamic_homework_enable"
                            },
                            {
                                "key": "shark.rule.dynamic_homework_hours",
                                "def": 22,
                                "desc": "shark.rule.dynamic_homework_hours"
                            },
                            {
                                "key": "shark.rule.dynamic_speed_card",
                                "def": false,
                                "desc": "shark.rule.dynamic_speed_card"
                            },
                            {
                                "key": "shark.rule.equip_auto_decompose_lan",
                                "def": false,
                                "desc": "shark.rule.equip_auto_decompose_lan"
                            },
                            {
                                "key": "shark.rule.equip_auto_decompose_lv",
                                "def": false,
                                "desc": "shark.rule.equip_auto_decompose_lv"
                            },
                            {
                                "key": "shark.rule.equip_skip_miners",
                                "def": [],
                                "desc": "shark.rule.equip_skip_miners"
                            },
                            {
                                "key": "shark.rule.equip_star1_skip",
                                "def": false,
                                "desc": "shark.rule.equip_star1_skip"
                            },
                            {
                                "key": "shark.rule.equip_wear_model",
                                "def": 0,
                                "desc": "shark.rule.equip_wear_model"
                            },
                            {
                                "key": "shark.rule.forbid_miner_studys",
                                "def": [
                                    "职级"
                                ],
                                "desc": "shark.rule.forbid_miner_studys"
                            },
                            {
                                "key": "shark.rule.forbid_study_miners",
                                "def": [
                                    25
                                ],
                                "desc": "shark.rule.forbid_study_miners"
                            },
                            {
                                "key": "shark.rule.force_dispatch_once",
                                "def": false,
                                "desc": "shark.rule.force_dispatch_once"
                            },
                            {
                                "key": "shark.rule.force_menghuang_outside_once",
                                "def": false,
                                "desc": "shark.rule.force_menghuang_outside_once"
                            },
                            {
                                "key": "shark.rule.force_study_once",
                                "def": true,
                                "desc": "shark.rule.force_study_once"
                            },
                            {
                                "key": "shark.rule.free_miner_enable",
                                "def": false,
                                "desc": "shark.rule.free_miner_enable"
                            },
                            {
                                "key": "shark.rule.free_miner_gift",
                                "def": false,
                                "desc": "shark.rule.free_miner_gift"
                            },
                            {
                                "key": "shark.rule.harvest_enable",
                                "def": true,
                                "desc": "shark.rule.harvest_enable"
                            },
                            {
                                "key": "shark.rule.harvest_menghuang_enable",
                                "def": true,
                                "desc": "shark.rule.harvest_menghuang_enable"
                            },
                            {
                                "key": "shark.rule.home_miner_sort",
                                "def": false,
                                "desc": "shark.rule.home_miner_sort"
                            },
                            {
                                "key": "shark.rule.home_miner_studys",
                                "def": [
                                    "职级",
                                    "寻宝",
                                    "效率",
                                    "负重"
                                ],
                                "desc": "shark.rule.home_miner_studys"
                            },
                            {
                                "key": "shark.rule.home_miners",
                                "def": [],
                                "desc": "shark.rule.home_miners"
                            },
                            {
                                "key": "shark.rule.homework_enable",
                                "def": true,
                                "desc": "shark.rule.homework_enable"
                            },
                            {
                                "key": "shark.rule.hongquan_exchange_count",
                                "def": 0,
                                "desc": "shark.rule.hongquan_exchange_count"
                            },
                            {
                                "key": "shark.rule.lvquan_exchange_count",
                                "def": 0,
                                "desc": "shark.rule.lvquan_exchange_count"
                            },
                            {
                                "key": "shark.rule.menghuang_add_hp_model",
                                "def": 0,
                                "desc": "shark.rule.menghuang_add_hp_model"
                            },
                            {
                                "key": "shark.rule.menghuang_auto_set_model",
                                "def": 4,
                                "desc": "shark.rule.menghuang_auto_set_model"
                            },
                            {
                                "key": "shark.rule.menghuang_auto_up_common",
                                "def": false,
                                "desc": "shark.rule.menghuang_auto_up_common"
                            },
                            {
                                "key": "shark.rule.menghuang_auto_up_common_save_boshi",
                                "def": 0,
                                "desc": "shark.rule.menghuang_auto_up_common_save_boshi"
                            },
                            {
                                "key": "shark.rule.menghuang_compound_enable",
                                "def": false,
                                "desc": "shark.rule.menghuang_compound_enable"
                            },
                            {
                                "key": "shark.rule.menghuang_compound_mines",
                                "def": [],
                                "desc": "shark.rule.menghuang_compound_mines"
                            },
                            {
                                "key": "shark.rule.menghuang_enable",
                                "def": false,
                                "desc": "shark.rule.menghuang_enable"
                            },
                            {
                                "key": "shark.rule.menghuang_miner_muti_team",
                                "def": false,
                                "desc": "shark.rule.menghuang_miner_muti_team"
                            },
                            {
                                "key": "shark.rule.menghuang_outside_balance_enable",
                                "def": false,
                                "desc": "shark.rule.menghuang_outside_balance_enable"
                            },
                            {
                                "key": "shark.rule.menghuang_outside_hours",
                                "def": 0,
                                "desc": "shark.rule.menghuang_outside_hours"
                            },
                            {
                                "key": "shark.rule.menghuang_refresh_delta",
                                "def": 300,
                                "desc": "shark.rule.menghuang_refresh_delta"
                            },
                            {
                                "key": "shark.rule.menghuang_save_search",
                                "def": 0,
                                "desc": "shark.rule.menghuang_save_search"
                            },
                            {
                                "key": "shark.rule.menghuang_save_up2_search",
                                "def": 0,
                                "desc": "shark.rule.menghuang_save_up2_search"
                            },
                            {
                                "key": "shark.rule.menghuang_search_delta",
                                "def": 60,
                                "desc": "shark.rule.menghuang_search_delta"
                            },
                            {
                                "key": "shark.rule.menghuang_search_max_delta",
                                "def": 180,
                                "desc": "shark.rule.menghuang_search_max_delta"
                            },
                            {
                                "key": "shark.rule.menghuang_search_model",
                                "def": 0,
                                "desc": "shark.rule.menghuang_search_model"
                            },
                            {
                                "key": "shark.rule.menghuang_search_on_workover",
                                "def": false,
                                "desc": "shark.rule.menghuang_search_on_workover"
                            },
                            {
                                "key": "shark.rule.menghuang_synthetic_enable",
                                "def": false,
                                "desc": "shark.rule.menghuang_synthetic_enable"
                            },
                            {
                                "key": "shark.rule.menghuang_synthetic_hours",
                                "def": 12,
                                "desc": "shark.rule.menghuang_synthetic_hours"
                            },
                            {
                                "key": "shark.rule.menghuang_synthetic_mine1",
                                "def": [],
                                "desc": "shark.rule.menghuang_synthetic_mine1"
                            },
                            {
                                "key": "shark.rule.menghuang_synthetic_mine2",
                                "def": [],
                                "desc": "shark.rule.menghuang_synthetic_mine2"
                            },
                            {
                                "key": "shark.rule.mine_auto_upgrade",
                                "def": false,
                                "desc": "shark.rule.mine_auto_upgrade"
                            },
                            {
                                "key": "shark.rule.mine_shop_enable",
                                "def": false,
                                "desc": "shark.rule.mine_shop_enable"
                            },
                            {
                                "key": "shark.rule.mine_upgrade_save_baoshi",
                                "def": 0,
                                "desc": "shark.rule.mine_upgrade_save_baoshi"
                            },
                            {
                                "key": "shark.rule.miner_auto_recycle",
                                "def": false,
                                "desc": "shark.rule.miner_auto_recycle"
                            },
                            {
                                "key": "shark.rule.miner_auto_release",
                                "def": false,
                                "desc": "shark.rule.miner_auto_release"
                            },
                            {
                                "key": "shark.rule.miner_baoshi_hire_miners",
                                "def": [],
                                "desc": "shark.rule.miner_baoshi_hire_miners"
                            },
                            {
                                "key": "shark.rule.miner_baoshi_hire_model",
                                "def": 0,
                                "desc": "shark.rule.miner_baoshi_hire_model"
                            },
                            {
                                "key": "shark.rule.miner_daibi_hire_miners",
                                "def": [],
                                "desc": "shark.rule.miner_daibi_hire_miners"
                            },
                            {
                                "key": "shark.rule.miner_daibi_hire_model",
                                "def": 0,
                                "desc": "shark.rule.miner_daibi_hire_model"
                            },
                            {
                                "key": "shark.rule.miner_daibi_hire_percent",
                                "def": 100,
                                "desc": "shark.rule.miner_daibi_hire_percent"
                            },
                            {
                                "key": "shark.rule.miner_free_unlock_enable",
                                "def": false,
                                "desc": "shark.rule.miner_free_unlock_enable"
                            },
                            {
                                "key": "shark.rule.miner_hongquan_hire_miners",
                                "def": [],
                                "desc": "shark.rule.miner_hongquan_hire_miners"
                            },
                            {
                                "key": "shark.rule.miner_hongquan_hire_model",
                                "def": 0,
                                "desc": "shark.rule.miner_hongquan_hire_model"
                            },
                            {
                                "key": "shark.rule.miner_lvquan_hire_miners",
                                "def": [],
                                "desc": "shark.rule.miner_lvquan_hire_miners"
                            },
                            {
                                "key": "shark.rule.miner_lvquan_hire_model",
                                "def": 0,
                                "desc": "shark.rule.miner_lvquan_hire_model"
                            },
                            {
                                "key": "shark.rule.miner_refresh",
                                "def": false,
                                "desc": "shark.rule.miner_refresh"
                            },
                            {
                                "key": "shark.rule.miner_unlock_count",
                                "def": 4,
                                "desc": "shark.rule.miner_unlock_count"
                            },
                            {
                                "key": "shark.rule.miner_unlock_enable",
                                "def": false,
                                "desc": "shark.rule.miner_unlock_enable"
                            },
                            {
                                "key": "shark.rule.miner_zuan_hire_miners",
                                "def": [],
                                "desc": "shark.rule.miner_zuan_hire_miners"
                            },
                            {
                                "key": "shark.rule.miner_zuan_hire_model",
                                "def": 0,
                                "desc": "shark.rule.miner_zuan_hire_model"
                            },
                            {
                                "key": "shark.rule.month_card_sign",
                                "def": false,
                                "desc": "shark.rule.month_card_sign"
                            },
                            {
                                "key": "shark.rule.outside_enable",
                                "def": true,
                                "desc": "shark.rule.outside_enable"
                            },
                            {
                                "key": "shark.rule.outside_hours",
                                "def": 1,
                                "desc": "shark.rule.outside_hours"
                            },
                            {
                                "key": "shark.rule.outside_miner_studys",
                                "def": [
                                    "负重",
                                    "职级",
                                    "寻宝",
                                    "效率",
                                    "体力"
                                ],
                                "desc": "shark.rule.outside_miner_studys"
                            },
                            {
                                "key": "shark.rule.pit_auto_unlock",
                                "def": false,
                                "desc": "shark.rule.pit_auto_unlock"
                            },
                            {
                                "key": "shark.rule.pit_up_model",
                                "def": 1,
                                "desc": "shark.rule.pit_up_model"
                            },
                            {
                                "key": "shark.rule.pk_after_counter_use_tool",
                                "def": 25,
                                "desc": "shark.rule.pk_after_counter_use_tool"
                            },
                            {
                                "key": "shark.rule.pk_choose_model",
                                "def": 1,
                                "desc": "shark.rule.pk_choose_model"
                            },
                            {
                                "key": "shark.rule.pk_dispatch_model",
                                "def": 0,
                                "desc": "shark.rule.pk_dispatch_model"
                            },
                            {
                                "key": "shark.rule.pk_enable",
                                "def": true,
                                "desc": "shark.rule.pk_enable"
                            },
                            {
                                "key": "shark.rule.pk_fixed_item_type",
                                "def": false,
                                "desc": "shark.rule.pk_fixed_item_type"
                            },
                            {
                                "key": "shark.rule.pk_fixed_miner",
                                "def": false,
                                "desc": "shark.rule.pk_fixed_miner"
                            },
                            {
                                "key": "shark.rule.pk_must_win_once",
                                "def": true,
                                "desc": "shark.rule.pk_must_win_once"
                            },
                            {
                                "key": "shark.rule.pk_on_work_over",
                                "def": false,
                                "desc": "shark.rule.pk_on_work_over"
                            },
                            {
                                "key": "shark.rule.pk_other_item_types",
                                "def": [],
                                "desc": "shark.rule.pk_other_item_types"
                            },
                            {
                                "key": "shark.rule.pk_other_miners",
                                "def": [],
                                "desc": "shark.rule.pk_other_miners"
                            },
                            {
                                "key": "shark.rule.pk_outside_hours",
                                "def": 0,
                                "desc": "shark.rule.pk_outside_hours"
                            },
                            {
                                "key": "shark.rule.pk_pit_level_max",
                                "def": 3,
                                "desc": "shark.rule.pk_pit_level_max"
                            },
                            {
                                "key": "shark.rule.pk_pit_level_min",
                                "def": 0,
                                "desc": "shark.rule.pk_pit_level_min"
                            },
                            {
                                "key": "shark.rule.pk_qq_list",
                                "def": [],
                                "desc": "shark.rule.pk_qq_list"
                            },
                            {
                                "key": "shark.rule.pk_save_pk_count",
                                "def": 0,
                                "desc": "shark.rule.pk_save_pk_count"
                            },
                            {
                                "key": "shark.rule.pk_save_safe_card_count",
                                "def": 0,
                                "desc": "shark.rule.pk_save_safe_card_count"
                            },
                            {
                                "key": "shark.rule.pk_search_model",
                                "def": 2,
                                "desc": "shark.rule.pk_search_model"
                            },
                            {
                                "key": "shark.rule.pk_self_miners",
                                "def": [],
                                "desc": "shark.rule.pk_self_miners"
                            },
                            {
                                "key": "shark.rule.pk_use_safe_card",
                                "def": false,
                                "desc": "shark.rule.pk_use_safe_card"
                            },
                            {
                                "key": "shark.rule.pk_use_tool",
                                "def": true,
                                "desc": "shark.rule.pk_use_tool"
                            },
                            {
                                "key": "shark.rule.pk_win_rate_min",
                                "def": 70,
                                "desc": "shark.rule.pk_win_rate_min"
                            },
                            {
                                "key": "shark.rule.rep_auto_upgrade",
                                "def": false,
                                "desc": "shark.rule.rep_auto_upgrade"
                            },
                            {
                                "key": "shark.rule.rep_auto_upgrade_max",
                                "def": 7000,
                                "desc": "shark.rule.rep_auto_upgrade_max"
                            },
                            {
                                "key": "shark.rule.rep_sale_enable",
                                "def": true,
                                "desc": "shark.rule.rep_sale_enable"
                            },
                            {
                                "key": "shark.rule.rep_upgrade_buy_model",
                                "def": 0,
                                "desc": "shark.rule.rep_upgrade_buy_model"
                            },
                            {
                                "key": "shark.rule.ronglian_count_model",
                                "def": 0,
                                "desc": "shark.rule.ronglian_count_model"
                            },
                            {
                                "key": "shark.rule.ronglian_enable",
                                "def": true,
                                "desc": "shark.rule.ronglian_enable"
                            },
                            {
                                "key": "shark.rule.ronglu_auto_open",
                                "def": false,
                                "desc": "shark.rule.ronglu_auto_open"
                            },
                            {
                                "key": "shark.rule.ronglu_auto_upgrade",
                                "def": false,
                                "desc": "shark.rule.ronglu_auto_upgrade"
                            },
                            {
                                "key": "shark.rule.ronglu_lingli_open",
                                "def": false,
                                "desc": "shark.rule.ronglu_lingli_open"
                            },
                            {
                                "key": "shark.rule.ronglu_tongyaoshi_open",
                                "def": false,
                                "desc": "shark.rule.ronglu_tongyaoshi_open"
                            },
                            {
                                "key": "shark.rule.ronglu_upgrade_lv",
                                "def": 1,
                                "desc": "shark.rule.ronglu_upgrade_lv"
                            },
                            {
                                "key": "shark.rule.ronglu_yingyaoshi_open",
                                "def": false,
                                "desc": "shark.rule.ronglu_yingyaoshi_open"
                            },
                            {
                                "key": "shark.rule.save_speed_tool_amount",
                                "def": 0,
                                "desc": "shark.rule.save_speed_tool_amount"
                            },
                            {
                                "key": "shark.rule.shop_buy_item_once",
                                "def": false,
                                "desc": "shark.rule.shop_buy_item_once"
                            },
                            {
                                "key": "shark.rule.shop_buy_start_hours",
                                "def": 1,
                                "desc": "shark.rule.shop_buy_start_hours"
                            },
                            {
                                "key": "shark.rule.shop_enable",
                                "def": false,
                                "desc": "shark.rule.shop_enable"
                            },
                            {
                                "key": "shark.rule.speed_study",
                                "def": false,
                                "desc": "shark.rule.speed_study"
                            },
                            {
                                "key": "shark.rule.speed_tool_model",
                                "def": 1,
                                "desc": "shark.rule.speed_tool_model"
                            },
                            {
                                "key": "shark.rule.stay_on_no_activity",
                                "def": false,
                                "desc": "shark.rule.stay_on_no_activity"
                            },
                            {
                                "key": "shark.rule.stay_on_which_days",
                                "def": [
                                    4
                                ],
                                "desc": "shark.rule.stay_on_which_days"
                            },
                            {
                                "key": "shark.rule.stay_to_next_day",
                                "def": false,
                                "desc": "shark.rule.stay_to_next_day"
                            },
                            {
                                "key": "shark.rule.study_enable",
                                "def": true,
                                "desc": "shark.rule.study_enable"
                            },
                            {
                                "key": "shark.rule.study_model",
                                "def": 1,
                                "desc": "shark.rule.study_model"
                            },
                            {
                                "key": "shark.rule.study_need_baoshi",
                                "def": 0,
                                "desc": "shark.rule.study_need_baoshi"
                            },
                            {
                                "key": "shark.rule.task_auto_recv",
                                "def": true,
                                "desc": "shark.rule.task_auto_recv"
                            },
                            {
                                "key": "shark.rule.tiechui_auto_get",
                                "def": true,
                                "desc": "shark.rule.tiechui_auto_get"
                            },
                            {
                                "key": "shark.rule.work_model",
                                "def": 1,
                                "desc": "shark.rule.work_model"
                            },
                            {
                                "key": "shark.rule.zadan_model",
                                "def": 1,
                                "desc": "shark.rule.zadan_model"
                            },
                            {
                                "key": "shark.rule.zywjn_enable",
                                "def": false,
                                "desc": "shark.rule.zywjn_enable"
                            },
                            {
                                "key": "shark.rule.zywjn_least_baoshi",
                                "def": 10000,
                                "desc": "shark.rule.zywjn_least_baoshi"
                            },
                            {
                                "key": "shark.rule.zywjn_least_caibao",
                                "def": 0,
                                "desc": "shark.rule.zywjn_least_caibao"
                            },
                            {
                                "key": "shark.rule.zywjn_least_shuijing",
                                "def": 0,
                                "desc": "shark.rule.zywjn_least_shuijing"
                            },
                            {
                                "key": "shopItem.count",
                                "def": false,
                                "desc": "shopItem.count"
                            },
                            {
                                "key": "shopItem.ids",
                                "def": false,
                                "desc": "shopItem.ids"
                            },
                            {
                                "key": "shopItem.weight",
                                "def": false,
                                "desc": "shopItem.weight"
                            },
                            {
                                "key": "statisticsDays",
                                "def": false,
                                "desc": "对比天数"
                            },
                            {
                                "key": "viewName",
                                "def": false,
                                "desc": "viewName"
                            },
                            {
                                "key": "yAxisType",
                                "def": false,
                                "desc": "Y轴类型"
                            }
                        ]
                    }
                ]
            }
        ],
        "dedupNotes": ""
    },
    {
        "id": "矿工装备组套_佚名_1_0_0",
        "plugin": "矿工装备组套",
        "dir": "矿工装备组套[佚名]@1.0.0",
        "author": "佚名",
        "version": "1.0.0",
        "domain": "farm",
        "description": "自动获取全部装备数据（cgi_ios_mine?act=index），按 阶段>星级>等级 优先级自动组套 套数留空=不限制，有多少装备组多少套；填数字=固定套数 支持忽略指定装备不参与组套（填实例号idx，逗号分隔） 面板输出套装编号串（每套固定8位idx，空位-1，套内逗号分隔，多套分号分隔） 支持一键复制编号串",
        "restart": "random",
        "order": 2,
        "spz": "矿工装备组套[佚名]@1.0.0.spz",
        "sha256": "f7f34523cf9f0f43b38f7b50f68268c0bedb78b36025024c24f1f6f33138896e",
        "cgiEndpoints": [
            "cgi_ios_mine?act=index",
            "{!nc}cgi_ios_mine"
        ],
        "defaultRule": {
            "enable": false,
            "pluginVersion": "1.0.0",
            "setCount": "",
            "ignoreIdx": ""
        },
        "modules": [
            {
                "id": "mod_1",
                "name": "规则",
                "features": [
                    {
                        "id": "feat_1",
                        "name": "规则",
                        "desc": "矿工装备组套[佚名]@1.0.0 · 涉及 2 个官方 CGI 接口",
                        "canonical": true,
                        "merged": [],
                        "keys": [
                            {
                                "key": "enable",
                                "def": false,
                                "desc": "enable"
                            },
                            {
                                "key": "pluginVersion",
                                "def": "1.0.0",
                                "desc": "pluginVersion"
                            },
                            {
                                "key": "setCount",
                                "def": "",
                                "desc": "setCount"
                            },
                            {
                                "key": "ignoreIdx",
                                "def": "",
                                "desc": "ignoreIdx"
                            }
                        ]
                    }
                ]
            },
            {
                "id": "mod_2",
                "name": "更新日志",
                "features": [
                    {
                        "id": "feat_2",
                        "name": "更新日志",
                        "desc": "矿工装备组套[佚名]@1.0.0 — 更新日志 自动化模块",
                        "canonical": true,
                        "merged": [],
                        "keys": [
                            {
                                "key": "selectedVersion",
                                "def": false,
                                "desc": "selectedVersion"
                            },
                            {
                                "key": "setCountInput",
                                "def": false,
                                "desc": "setCountInput"
                            },
                            {
                                "key": "shark.rule.excludeQualities",
                                "def": false,
                                "desc": "shark.rule.excludeQualities"
                            }
                        ]
                    }
                ]
            }
        ],
        "dedupNotes": ""
    },
    {
        "id": "神兽材料供奉_佚名_1_3_0",
        "plugin": "神兽材料供奉",
        "dir": "神兽材料供奉[佚名]@1.3.0",
        "author": "佚名",
        "version": "1.3.0",
        "domain": "farm",
        "description": "自动供奉神兽材料（朱雀/青龙/白虎/玄武） 常驻运行, 每轮间隔默认12小时 支持按神兽/材料设置供奉次数(每次消耗10个材料) 支持保留材料数量(单材料/总材料取十位) 总材料-总保留达到门槛(默认100)才开始供奉",
        "restart": "random",
        "order": 1,
        "spz": "神兽材料供奉[佚名]@1.3.0.spz",
        "sha256": "cf868481b5bbd2929365b896eec009e7429f8c22e5b3cb799f599cad826a8d4e",
        "cgiEndpoints": [
            "{!nc}cgi_farm_family",
            "{!nc}query"
        ],
        "defaultRule": {
            "enable": false,
            "pluginVersion": "1.3.0",
            "donateLimit": "-1",
            "keepTotal": "",
            "startThreshold": "100",
            "zhuqueCounts": "",
            "qinglongCounts": "",
            "baihuCounts": "",
            "xuanwuCounts": "",
            "zhuqueKeep": "",
            "qinglongKeep": "",
            "baihuKeep": "",
            "xuanwuKeep": "",
            "zhenlingStop": "0",
            "roundGap": "12"
        },
        "modules": [
            {
                "id": "mod_1",
                "name": "核心功能",
                "features": [
                    {
                        "id": "feat_1",
                        "name": "核心功能",
                        "desc": "神兽材料供奉[佚名]@1.3.0 · 涉及 2 个官方 CGI 接口",
                        "canonical": true,
                        "merged": [],
                        "keys": [
                            {
                                "key": "enable",
                                "def": false,
                                "desc": "enable"
                            },
                            {
                                "key": "pluginVersion",
                                "def": "1.3.0",
                                "desc": "pluginVersion"
                            },
                            {
                                "key": "donateLimit",
                                "def": "-1",
                                "desc": "donateLimit"
                            },
                            {
                                "key": "keepTotal",
                                "def": "",
                                "desc": "keepTotal"
                            },
                            {
                                "key": "startThreshold",
                                "def": "100",
                                "desc": "startThreshold"
                            },
                            {
                                "key": "zhuqueCounts",
                                "def": "",
                                "desc": "zhuqueCounts"
                            },
                            {
                                "key": "qinglongCounts",
                                "def": "",
                                "desc": "qinglongCounts"
                            },
                            {
                                "key": "baihuCounts",
                                "def": "",
                                "desc": "baihuCounts"
                            },
                            {
                                "key": "xuanwuCounts",
                                "def": "",
                                "desc": "xuanwuCounts"
                            },
                            {
                                "key": "zhuqueKeep",
                                "def": "",
                                "desc": "zhuqueKeep"
                            },
                            {
                                "key": "qinglongKeep",
                                "def": "",
                                "desc": "qinglongKeep"
                            },
                            {
                                "key": "baihuKeep",
                                "def": "",
                                "desc": "baihuKeep"
                            },
                            {
                                "key": "xuanwuKeep",
                                "def": "",
                                "desc": "xuanwuKeep"
                            },
                            {
                                "key": "zhenlingStop",
                                "def": "0",
                                "desc": "zhenlingStop"
                            },
                            {
                                "key": "roundGap",
                                "def": "12",
                                "desc": "roundGap"
                            },
                            {
                                "key": "shark.rule.baihuCounts",
                                "def": "",
                                "desc": "shark.rule.baihuCounts"
                            },
                            {
                                "key": "shark.rule.baihuKeep",
                                "def": "",
                                "desc": "shark.rule.baihuKeep"
                            },
                            {
                                "key": "shark.rule.donateLimit",
                                "def": "-1",
                                "desc": "shark.rule.donateLimit"
                            },
                            {
                                "key": "shark.rule.keepTotal",
                                "def": "",
                                "desc": "shark.rule.keepTotal"
                            },
                            {
                                "key": "shark.rule.qinglongCounts",
                                "def": "",
                                "desc": "shark.rule.qinglongCounts"
                            },
                            {
                                "key": "shark.rule.qinglongKeep",
                                "def": "",
                                "desc": "shark.rule.qinglongKeep"
                            },
                            {
                                "key": "shark.rule.roundGap",
                                "def": "12",
                                "desc": "shark.rule.roundGap"
                            },
                            {
                                "key": "shark.rule.startThreshold",
                                "def": "100",
                                "desc": "shark.rule.startThreshold"
                            },
                            {
                                "key": "shark.rule.xuanwuCounts",
                                "def": "",
                                "desc": "shark.rule.xuanwuCounts"
                            },
                            {
                                "key": "shark.rule.xuanwuKeep",
                                "def": "",
                                "desc": "shark.rule.xuanwuKeep"
                            },
                            {
                                "key": "shark.rule.zhenlingStop",
                                "def": "0",
                                "desc": "shark.rule.zhenlingStop"
                            },
                            {
                                "key": "shark.rule.zhuqueCounts",
                                "def": "",
                                "desc": "shark.rule.zhuqueCounts"
                            },
                            {
                                "key": "shark.rule.zhuqueKeep",
                                "def": "",
                                "desc": "shark.rule.zhuqueKeep"
                            }
                        ]
                    }
                ]
            }
        ],
        "dedupNotes": ""
    },
    {
        "id": "精灵功能合集_我不会玩的_0_0_28",
        "plugin": "精灵功能合集",
        "dir": "精灵功能合集[我不会玩的]@0.0.28",
        "author": "我不会玩的",
        "version": "0.0.28",
        "domain": "ranch",
        "description": "精灵合集",
        "restart": "random",
        "order": 10,
        "spz": "精灵功能合集[我不会玩的]@0.0.28.spz",
        "sha256": "50b933168405e893d3ed4d8e63233b56265b978e895381a7ed7c40a74e1fc151",
        "cgiEndpoints": [
            "{!mc}cgi_farm_get_virtualtools",
            "{!mc}cgi_pasture_family",
            "{!mc}cgi_pasture_kingdoms",
            "{!mc}cgi_pasture_kingdoms_activity",
            "{!mc}cgi_pasture_multiperforme",
            "{!mc}cgi_pasture_performe",
            "{!mc}cgi_pasture_sprite",
            "{!mc}cgi_pasture_sprite_battle",
            "{!mc}cgi_pasture_sprite_garden",
            "{!nc}cgi_ios_checklogin?platform=4",
            "{!nc}exchange"
        ],
        "defaultRule": {
            "autoUpgradeGarden": false,
            "autoReceiveLorLevelGift": false,
            "autoReceiveLordDailyGift": false,
            "autoReceiveMonthTaskReward": false,
            "autoUpgradeSpriteSchool": false,
            "autoTrainOnce": false,
            "useAdvancedBook": "0",
            "autoUseToy": false,
            "autoUpgradeGoldTree": false,
            "autoCollectGoldTree": false,
            "autoReceiveMonthCard": false,
            "autoExtractSpriteBakery": "1",
            "spriteBakeryRemain": 0,
            "autoExtractSpriteClothes": "1",
            "spriteClothesCoinRemain": 0,
            "autoDailyMatch": false,
            "battle": false,
            "autoLike": false,
            "jinzuanBuy": [],
            "qyBuy": [],
            "otherBuy": [],
            "upgradePerforme": false,
            "upgradeSponorShip": false,
            "collectSponorShip": false,
            "expandRepository": false,
            "performWarehouseSell": [],
            "performAtHome": false,
            "collectPerforme": false,
            "openLuckyBox": false,
            "keepLuckyNum": 1000,
            "performAway": false,
            "performAwayCondition": 0,
            "collectDailyTask": false,
            "autoCompleteDailyTask": false,
            "autoApplyFamily": false,
            "minFamilyLevel": 5,
            "minFamilyMember": 30,
            "applySpriteFamilyBattle": false,
            "collectSpriteFamilyBattle": false,
            "autoNameSprite": false,
            "releaseSSprite": false,
            "repeatNameSprite": false,
            "performAtHomeNum": 1,
            "performAwayNum": 9,
            "enableCustomWarehouseSell": false,
            "warehouseSpaceReserve": 200,
            "customWarehouseSellItems": [],
            "sprite_custom_fontSize": 12,
            "sprite_custom_color": "#fff",
            "sprite_custom_font": "Microsoft YaHei",
            "sprite_custom_backgroundColor": "#fff",
            "sprite_custom_backgroundImage": "https://bizhi.likew.net/picture/66ba48f212bd4b06f4c63f6437239cbd.jpg",
            "sprite_custom_backgroundFilter": [],
            "sprite_custom_labelWidth": 110,
            "sprite_enableNature": false,
            "sprite_natureProjects": [],
            "replaceGardenSprite": false,
            "replaceGardenSpriteLevel": 110,
            "sprite_custom_disableTime": [
                "2026-03-20T16:00:00.000Z",
                "2026-03-21T04:00:00.000Z"
            ],
            "autoSellFruit": []
        },
        "modules": [
            {
                "id": "mod_1",
                "name": "精灵列表",
                "features": [
                    {
                        "id": "feat_1",
                        "name": "精灵列表",
                        "desc": "精灵功能合集[我不会玩的]@0.0.28 · 涉及 11 个官方 CGI 接口",
                        "canonical": true,
                        "merged": [],
                        "keys": [
                            {
                                "key": "autoUpgradeGarden",
                                "def": false,
                                "desc": "autoUpgradeGarden"
                            },
                            {
                                "key": "autoReceiveLorLevelGift",
                                "def": false,
                                "desc": "autoReceiveLorLevelGift"
                            },
                            {
                                "key": "autoReceiveLordDailyGift",
                                "def": false,
                                "desc": "autoReceiveLordDailyGift"
                            },
                            {
                                "key": "autoReceiveMonthTaskReward",
                                "def": false,
                                "desc": "autoReceiveMonthTaskReward"
                            },
                            {
                                "key": "autoUpgradeSpriteSchool",
                                "def": false,
                                "desc": "autoUpgradeSpriteSchool"
                            },
                            {
                                "key": "autoTrainOnce",
                                "def": false,
                                "desc": "autoTrainOnce"
                            },
                            {
                                "key": "useAdvancedBook",
                                "def": "0",
                                "desc": "useAdvancedBook"
                            },
                            {
                                "key": "autoUseToy",
                                "def": false,
                                "desc": "autoUseToy"
                            },
                            {
                                "key": "autoUpgradeGoldTree",
                                "def": false,
                                "desc": "autoUpgradeGoldTree"
                            },
                            {
                                "key": "autoCollectGoldTree",
                                "def": false,
                                "desc": "autoCollectGoldTree"
                            },
                            {
                                "key": "autoReceiveMonthCard",
                                "def": false,
                                "desc": "autoReceiveMonthCard"
                            },
                            {
                                "key": "autoExtractSpriteBakery",
                                "def": "1",
                                "desc": "autoExtractSpriteBakery"
                            },
                            {
                                "key": "spriteBakeryRemain",
                                "def": 0,
                                "desc": "spriteBakeryRemain"
                            }
                        ]
                    }
                ]
            },
            {
                "id": "mod_2",
                "name": "表演场仓库",
                "features": [
                    {
                        "id": "feat_2",
                        "name": "表演场仓库",
                        "desc": "精灵功能合集[我不会玩的]@0.0.28 — 表演场仓库 自动化模块",
                        "canonical": true,
                        "merged": [],
                        "keys": [
                            {
                                "key": "autoExtractSpriteClothes",
                                "def": "1",
                                "desc": "autoExtractSpriteClothes"
                            },
                            {
                                "key": "spriteClothesCoinRemain",
                                "def": 0,
                                "desc": "spriteClothesCoinRemain"
                            },
                            {
                                "key": "autoDailyMatch",
                                "def": false,
                                "desc": "autoDailyMatch"
                            },
                            {
                                "key": "battle",
                                "def": false,
                                "desc": "battle"
                            },
                            {
                                "key": "autoLike",
                                "def": false,
                                "desc": "autoLike"
                            },
                            {
                                "key": "jinzuanBuy",
                                "def": [],
                                "desc": "jinzuanBuy"
                            },
                            {
                                "key": "qyBuy",
                                "def": [],
                                "desc": "qyBuy"
                            },
                            {
                                "key": "otherBuy",
                                "def": [],
                                "desc": "otherBuy"
                            },
                            {
                                "key": "upgradePerforme",
                                "def": false,
                                "desc": "upgradePerforme"
                            },
                            {
                                "key": "upgradeSponorShip",
                                "def": false,
                                "desc": "upgradeSponorShip"
                            },
                            {
                                "key": "collectSponorShip",
                                "def": false,
                                "desc": "collectSponorShip"
                            },
                            {
                                "key": "expandRepository",
                                "def": false,
                                "desc": "expandRepository"
                            },
                            {
                                "key": "performWarehouseSell",
                                "def": [],
                                "desc": "performWarehouseSell"
                            }
                        ]
                    }
                ]
            },
            {
                "id": "mod_3",
                "name": "精灵花园",
                "features": [
                    {
                        "id": "feat_3",
                        "name": "精灵花园",
                        "desc": "精灵功能合集[我不会玩的]@0.0.28 — 精灵花园 自动化模块",
                        "canonical": true,
                        "merged": [],
                        "keys": [
                            {
                                "key": "performAtHome",
                                "def": false,
                                "desc": "performAtHome"
                            },
                            {
                                "key": "collectPerforme",
                                "def": false,
                                "desc": "collectPerforme"
                            },
                            {
                                "key": "openLuckyBox",
                                "def": false,
                                "desc": "openLuckyBox"
                            },
                            {
                                "key": "keepLuckyNum",
                                "def": 1000,
                                "desc": "keepLuckyNum"
                            },
                            {
                                "key": "performAway",
                                "def": false,
                                "desc": "performAway"
                            },
                            {
                                "key": "performAwayCondition",
                                "def": 0,
                                "desc": "performAwayCondition"
                            },
                            {
                                "key": "collectDailyTask",
                                "def": false,
                                "desc": "collectDailyTask"
                            },
                            {
                                "key": "autoCompleteDailyTask",
                                "def": false,
                                "desc": "autoCompleteDailyTask"
                            },
                            {
                                "key": "autoApplyFamily",
                                "def": false,
                                "desc": "autoApplyFamily"
                            },
                            {
                                "key": "minFamilyLevel",
                                "def": 5,
                                "desc": "minFamilyLevel"
                            },
                            {
                                "key": "minFamilyMember",
                                "def": 30,
                                "desc": "minFamilyMember"
                            },
                            {
                                "key": "applySpriteFamilyBattle",
                                "def": false,
                                "desc": "applySpriteFamilyBattle"
                            },
                            {
                                "key": "collectSpriteFamilyBattle",
                                "def": false,
                                "desc": "collectSpriteFamilyBattle"
                            }
                        ]
                    }
                ]
            },
            {
                "id": "mod_4",
                "name": "常驻活动",
                "features": [
                    {
                        "id": "feat_4",
                        "name": "常驻活动",
                        "desc": "精灵功能合集[我不会玩的]@0.0.28 — 常驻活动 自动化模块",
                        "canonical": true,
                        "merged": [],
                        "keys": [
                            {
                                "key": "autoNameSprite",
                                "def": false,
                                "desc": "autoNameSprite"
                            },
                            {
                                "key": "releaseSSprite",
                                "def": false,
                                "desc": "releaseSSprite"
                            },
                            {
                                "key": "repeatNameSprite",
                                "def": false,
                                "desc": "repeatNameSprite"
                            },
                            {
                                "key": "performAtHomeNum",
                                "def": 1,
                                "desc": "performAtHomeNum"
                            },
                            {
                                "key": "performAwayNum",
                                "def": 9,
                                "desc": "performAwayNum"
                            },
                            {
                                "key": "enableCustomWarehouseSell",
                                "def": false,
                                "desc": "enableCustomWarehouseSell"
                            },
                            {
                                "key": "warehouseSpaceReserve",
                                "def": 200,
                                "desc": "warehouseSpaceReserve"
                            },
                            {
                                "key": "customWarehouseSellItems",
                                "def": [],
                                "desc": "customWarehouseSellItems"
                            },
                            {
                                "key": "sprite_custom_fontSize",
                                "def": 12,
                                "desc": "sprite_custom_fontSize"
                            },
                            {
                                "key": "sprite_custom_color",
                                "def": "#fff",
                                "desc": "sprite_custom_color"
                            },
                            {
                                "key": "sprite_custom_font",
                                "def": "Microsoft YaHei",
                                "desc": "sprite_custom_font"
                            },
                            {
                                "key": "sprite_custom_backgroundColor",
                                "def": "#fff",
                                "desc": "sprite_custom_backgroundColor"
                            },
                            {
                                "key": "sprite_custom_backgroundImage",
                                "def": "https://bizhi.likew.net/picture/66ba48f212bd4b06f4c63f6437239cbd.jpg",
                                "desc": "bizhi.likew.net/picture/66ba48f212bd4b06f4c63f6437239cbd.jpg"
                            }
                        ]
                    }
                ]
            },
            {
                "id": "mod_5",
                "name": "精灵养成",
                "features": [
                    {
                        "id": "feat_5",
                        "name": "精灵养成",
                        "desc": "精灵功能合集[我不会玩的]@0.0.28 — 精灵养成 自动化模块",
                        "canonical": true,
                        "merged": [],
                        "keys": [
                            {
                                "key": "sprite_custom_backgroundFilter",
                                "def": [],
                                "desc": "sprite_custom_backgroundFilter"
                            },
                            {
                                "key": "sprite_custom_labelWidth",
                                "def": 110,
                                "desc": "sprite_custom_labelWidth"
                            },
                            {
                                "key": "sprite_enableNature",
                                "def": false,
                                "desc": "sprite_enableNature"
                            },
                            {
                                "key": "sprite_natureProjects",
                                "def": [],
                                "desc": "sprite_natureProjects"
                            },
                            {
                                "key": "replaceGardenSprite",
                                "def": false,
                                "desc": "replaceGardenSprite"
                            },
                            {
                                "key": "replaceGardenSpriteLevel",
                                "def": 110,
                                "desc": "replaceGardenSpriteLevel"
                            },
                            {
                                "key": "sprite_custom_disableTime",
                                "def": [
                                    "2026-03-20T16:00:00.000Z",
                                    "2026-03-21T04:00:00.000Z"
                                ],
                                "desc": "sprite_custom_disableTime"
                            },
                            {
                                "key": "autoSellFruit",
                                "def": [],
                                "desc": "autoSellFruit"
                            },
                            {
                                "key": "activateCode",
                                "def": false,
                                "desc": "剩余时间"
                            },
                            {
                                "key": "bgfilter.filter",
                                "def": false,
                                "desc": "bgfilter.filter"
                            },
                            {
                                "key": "bgfilter.param",
                                "def": false,
                                "desc": "bgfilter.param"
                            },
                            {
                                "key": "shark.rule.applyFamilyId",
                                "def": false,
                                "desc": "shark.rule.applyFamilyId"
                            },
                            {
                                "key": "shark.rule.applySpriteFamilyBattle",
                                "def": false,
                                "desc": "shark.rule.applySpriteFamilyBattle"
                            }
                        ]
                    }
                ]
            },
            {
                "id": "mod_6",
                "name": "精灵家族",
                "features": [
                    {
                        "id": "feat_6",
                        "name": "精灵家族",
                        "desc": "精灵功能合集[我不会玩的]@0.0.28 — 精灵家族 自动化模块",
                        "canonical": true,
                        "merged": [],
                        "keys": [
                            {
                                "key": "shark.rule.autoApplyFamily",
                                "def": false,
                                "desc": "shark.rule.autoApplyFamily"
                            },
                            {
                                "key": "shark.rule.autoCollectGoldTree",
                                "def": false,
                                "desc": "shark.rule.autoCollectGoldTree"
                            },
                            {
                                "key": "shark.rule.autoCompleteDailyTask",
                                "def": false,
                                "desc": "shark.rule.autoCompleteDailyTask"
                            },
                            {
                                "key": "shark.rule.autoDailyMatch",
                                "def": false,
                                "desc": "shark.rule.autoDailyMatch"
                            },
                            {
                                "key": "shark.rule.autoExtractSpriteBakery",
                                "def": "1",
                                "desc": "shark.rule.autoExtractSpriteBakery"
                            },
                            {
                                "key": "shark.rule.autoExtractSpriteClothes",
                                "def": "1",
                                "desc": "shark.rule.autoExtractSpriteClothes"
                            },
                            {
                                "key": "shark.rule.autoForm",
                                "def": false,
                                "desc": "shark.rule.autoForm"
                            },
                            {
                                "key": "shark.rule.autoLike",
                                "def": false,
                                "desc": "shark.rule.autoLike"
                            },
                            {
                                "key": "shark.rule.autoNameSprite",
                                "def": false,
                                "desc": "shark.rule.autoNameSprite"
                            },
                            {
                                "key": "shark.rule.autoReceiveLorLevelGift",
                                "def": false,
                                "desc": "shark.rule.autoReceiveLorLevelGift"
                            },
                            {
                                "key": "shark.rule.autoReceiveLordDailyGift",
                                "def": false,
                                "desc": "shark.rule.autoReceiveLordDailyGift"
                            },
                            {
                                "key": "shark.rule.autoReceiveMonthCard",
                                "def": false,
                                "desc": "shark.rule.autoReceiveMonthCard"
                            },
                            {
                                "key": "shark.rule.autoReceiveMonthTaskReward",
                                "def": false,
                                "desc": "shark.rule.autoReceiveMonthTaskReward"
                            }
                        ]
                    }
                ]
            },
            {
                "id": "mod_7",
                "name": "表演场",
                "features": [
                    {
                        "id": "feat_7",
                        "name": "表演场",
                        "desc": "精灵功能合集[我不会玩的]@0.0.28 — 表演场 自动化模块",
                        "canonical": true,
                        "merged": [],
                        "keys": [
                            {
                                "key": "shark.rule.autoReleaseSprite",
                                "def": false,
                                "desc": "shark.rule.autoReleaseSprite"
                            },
                            {
                                "key": "shark.rule.autoSellFruit",
                                "def": [],
                                "desc": "shark.rule.autoSellFruit"
                            },
                            {
                                "key": "shark.rule.autoTrainOnce",
                                "def": false,
                                "desc": "shark.rule.autoTrainOnce"
                            },
                            {
                                "key": "shark.rule.autoUpgradeGarden",
                                "def": false,
                                "desc": "shark.rule.autoUpgradeGarden"
                            },
                            {
                                "key": "shark.rule.autoUpgradeGoldTree",
                                "def": false,
                                "desc": "shark.rule.autoUpgradeGoldTree"
                            },
                            {
                                "key": "shark.rule.autoUpgradeSpriteSchool",
                                "def": false,
                                "desc": "shark.rule.autoUpgradeSpriteSchool"
                            },
                            {
                                "key": "shark.rule.autoUseToy",
                                "def": false,
                                "desc": "shark.rule.autoUseToy"
                            },
                            {
                                "key": "shark.rule.battle",
                                "def": false,
                                "desc": "shark.rule.battle"
                            },
                            {
                                "key": "shark.rule.battleCoinBuy",
                                "def": false,
                                "desc": "shark.rule.battleCoinBuy"
                            },
                            {
                                "key": "shark.rule.collectDailyTask",
                                "def": false,
                                "desc": "shark.rule.collectDailyTask"
                            },
                            {
                                "key": "shark.rule.collectPerforme",
                                "def": false,
                                "desc": "shark.rule.collectPerforme"
                            },
                            {
                                "key": "shark.rule.collectSponorShip",
                                "def": false,
                                "desc": "shark.rule.collectSponorShip"
                            },
                            {
                                "key": "shark.rule.collectSpriteFamilyBattle",
                                "def": false,
                                "desc": "shark.rule.collectSpriteFamilyBattle"
                            }
                        ]
                    }
                ]
            },
            {
                "id": "mod_8",
                "name": "精灵商店",
                "features": [
                    {
                        "id": "feat_8",
                        "name": "精灵商店",
                        "desc": "精灵功能合集[我不会玩的]@0.0.28 — 精灵商店 自动化模块",
                        "canonical": true,
                        "merged": [],
                        "keys": [
                            {
                                "key": "shark.rule.disallowedSpecialties",
                                "def": false,
                                "desc": "shark.rule.disallowedSpecialties"
                            },
                            {
                                "key": "shark.rule.enableCustomWarehouseSell",
                                "def": false,
                                "desc": "shark.rule.enableCustomWarehouseSell"
                            },
                            {
                                "key": "shark.rule.exchangeMonthTaskReward",
                                "def": false,
                                "desc": "shark.rule.exchangeMonthTaskReward"
                            },
                            {
                                "key": "shark.rule.expandRepository",
                                "def": false,
                                "desc": "shark.rule.expandRepository"
                            },
                            {
                                "key": "shark.rule.jinzuanBuy",
                                "def": [],
                                "desc": "shark.rule.jinzuanBuy"
                            },
                            {
                                "key": "shark.rule.keepLuckyNum",
                                "def": 1000,
                                "desc": "shark.rule.keepLuckyNum"
                            },
                            {
                                "key": "shark.rule.minFamilyLevel",
                                "def": 5,
                                "desc": "shark.rule.minFamilyLevel"
                            },
                            {
                                "key": "shark.rule.minFamilyMember",
                                "def": 30,
                                "desc": "shark.rule.minFamilyMember"
                            },
                            {
                                "key": "shark.rule.openLuckyBox",
                                "def": false,
                                "desc": "shark.rule.openLuckyBox"
                            },
                            {
                                "key": "shark.rule.otherBuy",
                                "def": [],
                                "desc": "shark.rule.otherBuy"
                            },
                            {
                                "key": "shark.rule.performAtHome",
                                "def": false,
                                "desc": "shark.rule.performAtHome"
                            },
                            {
                                "key": "shark.rule.performAtHomeNum",
                                "def": 1,
                                "desc": "shark.rule.performAtHomeNum"
                            },
                            {
                                "key": "shark.rule.performAway",
                                "def": false,
                                "desc": "shark.rule.performAway"
                            }
                        ]
                    }
                ]
            },
            {
                "id": "mod_9",
                "name": "插件设置",
                "features": [
                    {
                        "id": "feat_9",
                        "name": "插件设置",
                        "desc": "精灵功能合集[我不会玩的]@0.0.28 — 插件设置 自动化模块",
                        "canonical": true,
                        "merged": [],
                        "keys": [
                            {
                                "key": "shark.rule.performAwayCondition",
                                "def": 0,
                                "desc": "shark.rule.performAwayCondition"
                            },
                            {
                                "key": "shark.rule.performAwayNum",
                                "def": 9,
                                "desc": "shark.rule.performAwayNum"
                            },
                            {
                                "key": "shark.rule.performWarehouseSell",
                                "def": [],
                                "desc": "shark.rule.performWarehouseSell"
                            },
                            {
                                "key": "shark.rule.qyBuy",
                                "def": [],
                                "desc": "shark.rule.qyBuy"
                            },
                            {
                                "key": "shark.rule.releaseSSprite",
                                "def": false,
                                "desc": "shark.rule.releaseSSprite"
                            },
                            {
                                "key": "shark.rule.repeatNameSprite",
                                "def": false,
                                "desc": "shark.rule.repeatNameSprite"
                            },
                            {
                                "key": "shark.rule.replaceGardenSprite",
                                "def": false,
                                "desc": "shark.rule.replaceGardenSprite"
                            },
                            {
                                "key": "shark.rule.replaceGardenSpriteLevel",
                                "def": 110,
                                "desc": "shark.rule.replaceGardenSpriteLevel"
                            },
                            {
                                "key": "shark.rule.spriteBakeryRemain",
                                "def": 0,
                                "desc": "shark.rule.spriteBakeryRemain"
                            },
                            {
                                "key": "shark.rule.spriteClothesCoinRemain",
                                "def": 0,
                                "desc": "shark.rule.spriteClothesCoinRemain"
                            },
                            {
                                "key": "shark.rule.sprite_custom_backgroundColor",
                                "def": "#fff",
                                "desc": "shark.rule.sprite_custom_backgroundColor"
                            },
                            {
                                "key": "shark.rule.sprite_custom_backgroundImage",
                                "def": "https://bizhi.likew.net/picture/66ba48f212bd4b06f4c63f6437239cbd.jpg",
                                "desc": "shark.rule.sprite_custom_backgroundImage"
                            },
                            {
                                "key": "shark.rule.sprite_custom_color",
                                "def": "#fff",
                                "desc": "shark.rule.sprite_custom_color"
                            }
                        ]
                    }
                ]
            },
            {
                "id": "mod_10",
                "name": "赞助催更",
                "features": [
                    {
                        "id": "feat_10",
                        "name": "赞助催更",
                        "desc": "精灵功能合集[我不会玩的]@0.0.28 — 赞助催更 自动化模块",
                        "canonical": true,
                        "merged": [],
                        "keys": [
                            {
                                "key": "shark.rule.sprite_custom_disableTime",
                                "def": [
                                    "2026-03-20T16:00:00.000Z",
                                    "2026-03-21T04:00:00.000Z"
                                ],
                                "desc": "shark.rule.sprite_custom_disableTime"
                            },
                            {
                                "key": "shark.rule.sprite_custom_font",
                                "def": "Microsoft YaHei",
                                "desc": "shark.rule.sprite_custom_font"
                            },
                            {
                                "key": "shark.rule.sprite_custom_fontSize",
                                "def": 12,
                                "desc": "shark.rule.sprite_custom_fontSize"
                            },
                            {
                                "key": "shark.rule.sprite_custom_labelWidth",
                                "def": 110,
                                "desc": "shark.rule.sprite_custom_labelWidth"
                            },
                            {
                                "key": "shark.rule.sprite_enableNature",
                                "def": false,
                                "desc": "shark.rule.sprite_enableNature"
                            },
                            {
                                "key": "shark.rule.uniBuy",
                                "def": false,
                                "desc": "shark.rule.uniBuy"
                            },
                            {
                                "key": "shark.rule.upgradePerforme",
                                "def": false,
                                "desc": "shark.rule.upgradePerforme"
                            },
                            {
                                "key": "shark.rule.upgradeSponorShip",
                                "def": false,
                                "desc": "shark.rule.upgradeSponorShip"
                            },
                            {
                                "key": "shark.rule.useAdvancedBook",
                                "def": "0",
                                "desc": "shark.rule.useAdvancedBook"
                            },
                            {
                                "key": "shark.rule.warehouseSpaceReserve",
                                "def": 200,
                                "desc": "shark.rule.warehouseSpaceReserve"
                            }
                        ]
                    }
                ]
            }
        ],
        "dedupNotes": "精灵列表/表演场仓库/精灵花园/常驻活动/精灵养成 10 页签全功能"
    },
    {
        "id": "老农梦境_婷婷_9_8_0",
        "plugin": "老农梦境",
        "dir": "老农梦境[婷婷]@9.8.0",
        "author": "婷婷",
        "version": "9.8.0",
        "domain": "ranch",
        "description": "20260323.1 原作者叁以及q佬、朝暮夕阳等第三方作者，插件免费使用。 自动完成日常任务，自动领取 丰收好礼、双倍首领、联军挑战、森林奇遇 等奖励 新增学府进阶学习",
        "restart": "newday",
        "order": 0,
        "spz": "老农梦境[婷婷]@9.8.0.spz",
        "sha256": "942fab0c98bba894e37e9a0f1faa32f44aaa1d78af427f0f84d4092697512126",
        "cgiEndpoints": [
            "{!mc}cgi_pasture_family",
            "{!mc}cgi_pasture_family?act=fbindex",
            "{!mc}cgi_pasture_family?act=index",
            "{!mc}cgi_pasture_family?act=shop&shop_type=exchange",
            "{!mc}cgi_pasture_family?act=shop&shop_type=query",
            "{!mc}cgi_pasture_family?act=sign",
            "{!mc}cgi_pasture_family?act=task&task_type=exchange",
            "{!mc}cgi_pasture_family?act=task&task_type=query",
            "{!mc}cgi_pasture_kingdoms",
            "{!mc}cgi_pasture_kingdoms?act=",
            "{!mc}cgi_pasture_kingdoms?act=dreamland",
            "{!mc}cgi_pasture_kingdoms?act=enter",
            "{!mc}cgi_pasture_kingdoms?act=fight",
            "{!mc}cgi_pasture_kingdoms?act=gift",
            "{!mc}cgi_pasture_kingdoms?act=index",
            "{!mc}cgi_pasture_kingdoms?act=modart",
            "{!mc}cgi_pasture_kingdoms?act=modcamp",
            "{!mc}cgi_pasture_kingdoms?act=modcourse",
            "{!mc}cgi_pasture_kingdoms?act=moddata",
            "{!mc}cgi_pasture_kingdoms?act=modfeed",
            "{!mc}cgi_pasture_kingdoms?act=modfield",
            "{!mc}cgi_pasture_kingdoms?act=modhall",
            "{!mc}cgi_pasture_kingdoms?act=modhero",
            "{!mc}cgi_pasture_kingdoms?act=modmultifunc",
            "{!mc}cgi_pasture_kingdoms?act=modpet",
            "{!mc}cgi_pasture_kingdoms?act=modschool",
            "{!mc}cgi_pasture_kingdoms?act=modtask",
            "{!mc}cgi_pasture_kingdoms?act=modteam",
            "{!mc}cgi_pasture_kingdoms?act=modvip",
            "{!mc}cgi_pasture_kingdoms?act=play",
            "{!mc}cgi_pasture_kingdoms?act=randevent",
            "{!mc}cgi_pasture_kingdoms?act=weekboss",
            "{!mc}cgi_pasture_kingdoms_activity",
            "{!mc}cgi_pasture_kingdoms_activity?act=a10draw",
            "{!mc}cgi_pasture_kingdoms_activity?act=a10index",
            "{!mc}cgi_pasture_kingdoms_activity?act=a13drawcum",
            "{!mc}cgi_pasture_kingdoms_activity?act=a13drawtask",
            "{!mc}cgi_pasture_kingdoms_activity?act=a13index",
            "{!mc}cgi_pasture_kingdoms_activity?act=a13rank",
            "{!mc}cgi_pasture_kingdoms_activity?act=a14buy",
            "{!mc}cgi_pasture_kingdoms_activity?act=a14draw",
            "{!mc}cgi_pasture_kingdoms_activity?act=a14drawtask",
            "{!mc}cgi_pasture_kingdoms_activity?act=a14ex",
            "{!mc}cgi_pasture_kingdoms_activity?act=a14index",
            "{!mc}cgi_pasture_kingdoms_activity?act=a15drawcum",
            "{!mc}cgi_pasture_kingdoms_activity?act=a15drawtask",
            "{!mc}cgi_pasture_kingdoms_activity?act=a15index",
            "{!mc}cgi_pasture_kingdoms_activity?act=a15rank",
            "{!mc}cgi_pasture_kingdoms_activity?act=a2draw",
            "{!mc}cgi_pasture_kingdoms_activity?act=a2index",
            "{!mc}cgi_pasture_kingdoms_activity?act=a4buy",
            "{!mc}cgi_pasture_kingdoms_activity?act=a4draw",
            "{!mc}cgi_pasture_kingdoms_activity?act=a4index",
            "{!mc}cgi_pasture_kingdoms_activity?act=a4task",
            "{!mc}cgi_pasture_kingdoms_activity?act=a5draw",
            "{!mc}cgi_pasture_kingdoms_activity?act=a5index",
            "{!mc}cgi_pasture_kingdoms_activity?act=a5task",
            "{!mc}cgi_pasture_kingdoms_activity?act=a6index",
            "{!mc}cgi_pasture_kingdoms_activity?act=a6qy",
            "{!mc}cgi_pasture_kingdoms_activity?act=a7drawcum",
            "{!mc}cgi_pasture_kingdoms_activity?act=a7drawtask",
            "{!mc}cgi_pasture_kingdoms_activity?act=a7index",
            "{!mc}cgi_pasture_kingdoms_activity?act=a8index",
            "{!mc}cgi_pasture_kingdoms_activity?act=draw",
            "{!mc}cgi_pasture_kingdoms_activity?act=index",
            "{!mc}cgi_pasture_kingdoms_arena",
            "{!mc}cgi_pasture_kingdoms_arena?act=index",
            "{!mc}cgi_pasture_kingdoms_arena?act=match",
            "{!mc}cgi_pasture_kingdoms_arena?act=opt"
        ],
        "defaultRule": {
            "shang_dian1": [],
            "update_switch": [],
            "open_beibao": [],
            "za_huo_pu": [],
            "tan_xian": [],
            "tan_xian2": [],
            "zht_chou": [],
            "zht_chou_hero": [],
            "sheng_ji": [],
            "ji_neng_sheng_ji": [],
            "checkHero": [],
            "noUseHero": [],
            "warartModartOrder": [],
            "modpetTreasureSpiritInscription": [],
            "getEquip": [],
            "equip_wear": [],
            "equip_decompose": [],
            "main_team": [],
            "petlist": [],
            "shouling_1": [],
            "shouling_2": [],
            "shouling_3": [],
            "shouling_4": [],
            "yan_wu1": [],
            "m_fenshou_selects": [],
            "m_senlin_selects": [],
            "m_senlinchou": [],
            "jhhs_sell": [],
            "jhhs_buy": [],
            "team1": [],
            "team2": [],
            "team3": []
        },
        "modules": [
            {
                "id": "mod_1",
                "name": "核心功能",
                "features": [
                    {
                        "id": "feat_1",
                        "name": "核心功能",
                        "desc": "老农梦境[婷婷]@9.8.0 · 涉及 69 个官方 CGI 接口",
                        "canonical": true,
                        "merged": [],
                        "keys": [
                            {
                                "key": "shang_dian1",
                                "def": [],
                                "desc": "shang_dian1"
                            },
                            {
                                "key": "update_switch",
                                "def": [],
                                "desc": "update_switch"
                            },
                            {
                                "key": "open_beibao",
                                "def": [],
                                "desc": "open_beibao"
                            },
                            {
                                "key": "za_huo_pu",
                                "def": [],
                                "desc": "za_huo_pu"
                            },
                            {
                                "key": "tan_xian",
                                "def": [],
                                "desc": "tan_xian"
                            },
                            {
                                "key": "tan_xian2",
                                "def": [],
                                "desc": "tan_xian2"
                            },
                            {
                                "key": "zht_chou",
                                "def": [],
                                "desc": "zht_chou"
                            },
                            {
                                "key": "zht_chou_hero",
                                "def": [],
                                "desc": "zht_chou_hero"
                            },
                            {
                                "key": "sheng_ji",
                                "def": [],
                                "desc": "sheng_ji"
                            },
                            {
                                "key": "ji_neng_sheng_ji",
                                "def": [],
                                "desc": "ji_neng_sheng_ji"
                            },
                            {
                                "key": "checkHero",
                                "def": [],
                                "desc": "checkHero"
                            },
                            {
                                "key": "noUseHero",
                                "def": [],
                                "desc": "noUseHero"
                            },
                            {
                                "key": "warartModartOrder",
                                "def": [],
                                "desc": "warartModartOrder"
                            },
                            {
                                "key": "modpetTreasureSpiritInscription",
                                "def": [],
                                "desc": "modpetTreasureSpiritInscription"
                            },
                            {
                                "key": "getEquip",
                                "def": [],
                                "desc": "getEquip"
                            },
                            {
                                "key": "equip_wear",
                                "def": [],
                                "desc": "equip_wear"
                            },
                            {
                                "key": "equip_decompose",
                                "def": [],
                                "desc": "equip_decompose"
                            },
                            {
                                "key": "main_team",
                                "def": [],
                                "desc": "main_team"
                            },
                            {
                                "key": "petlist",
                                "def": [],
                                "desc": "petlist"
                            },
                            {
                                "key": "shouling_1",
                                "def": [],
                                "desc": "shouling_1"
                            },
                            {
                                "key": "shouling_2",
                                "def": [],
                                "desc": "shouling_2"
                            },
                            {
                                "key": "shouling_3",
                                "def": [],
                                "desc": "shouling_3"
                            },
                            {
                                "key": "shouling_4",
                                "def": [],
                                "desc": "shouling_4"
                            },
                            {
                                "key": "yan_wu1",
                                "def": [],
                                "desc": "yan_wu1"
                            },
                            {
                                "key": "m_fenshou_selects",
                                "def": [],
                                "desc": "m_fenshou_selects"
                            },
                            {
                                "key": "m_senlin_selects",
                                "def": [],
                                "desc": "m_senlin_selects"
                            },
                            {
                                "key": "m_senlinchou",
                                "def": [],
                                "desc": "m_senlinchou"
                            },
                            {
                                "key": "jhhs_sell",
                                "def": [],
                                "desc": "jhhs_sell"
                            },
                            {
                                "key": "jhhs_buy",
                                "def": [],
                                "desc": "jhhs_buy"
                            },
                            {
                                "key": "team1",
                                "def": [],
                                "desc": "team1"
                            },
                            {
                                "key": "team2",
                                "def": [],
                                "desc": "team2"
                            },
                            {
                                "key": "team3",
                                "def": [],
                                "desc": "team3"
                            },
                            {
                                "key": "shark.rule.addtroops",
                                "def": false,
                                "desc": "shark.rule.addtroops"
                            },
                            {
                                "key": "shark.rule.bing",
                                "def": false,
                                "desc": "shark.rule.bing"
                            },
                            {
                                "key": "shark.rule.bing_fa",
                                "def": false,
                                "desc": "shark.rule.bing_fa"
                            },
                            {
                                "key": "shark.rule.bing_level",
                                "def": false,
                                "desc": "shark.rule.bing_level"
                            },
                            {
                                "key": "shark.rule.bing_num",
                                "def": false,
                                "desc": "shark.rule.bing_num"
                            },
                            {
                                "key": "shark.rule.checkHero",
                                "def": [],
                                "desc": "shark.rule.checkHero"
                            },
                            {
                                "key": "shark.rule.compose_hero",
                                "def": false,
                                "desc": "shark.rule.compose_hero"
                            },
                            {
                                "key": "shark.rule.dreamprayer",
                                "def": false,
                                "desc": "shark.rule.dreamprayer"
                            },
                            {
                                "key": "shark.rule.equip_decompose",
                                "def": [],
                                "desc": "shark.rule.equip_decompose"
                            },
                            {
                                "key": "shark.rule.equip_wear",
                                "def": [],
                                "desc": "shark.rule.equip_wear"
                            },
                            {
                                "key": "shark.rule.getEquip",
                                "def": [],
                                "desc": "shark.rule.getEquip"
                            },
                            {
                                "key": "shark.rule.hasten",
                                "def": false,
                                "desc": "shark.rule.hasten"
                            },
                            {
                                "key": "shark.rule.ironstone_num",
                                "def": false,
                                "desc": "shark.rule.ironstone_num"
                            },
                            {
                                "key": "shark.rule.isOpenWarart",
                                "def": false,
                                "desc": "shark.rule.isOpenWarart"
                            },
                            {
                                "key": "shark.rule.isOperation",
                                "def": false,
                                "desc": "shark.rule.isOperation"
                            },
                            {
                                "key": "shark.rule.jhhs_buy",
                                "def": [],
                                "desc": "shark.rule.jhhs_buy"
                            },
                            {
                                "key": "shark.rule.jhhs_sell",
                                "def": [],
                                "desc": "shark.rule.jhhs_sell"
                            },
                            {
                                "key": "shark.rule.ji_neng_sheng_ji",
                                "def": [],
                                "desc": "shark.rule.ji_neng_sheng_ji"
                            },
                            {
                                "key": "shark.rule.join",
                                "def": false,
                                "desc": "shark.rule.join"
                            },
                            {
                                "key": "shark.rule.kai_qi",
                                "def": false,
                                "desc": "shark.rule.kai_qi"
                            },
                            {
                                "key": "shark.rule.m_fenshou",
                                "def": false,
                                "desc": "shark.rule.m_fenshou"
                            },
                            {
                                "key": "shark.rule.m_fenshou_selects",
                                "def": [],
                                "desc": "shark.rule.m_fenshou_selects"
                            },
                            {
                                "key": "shark.rule.m_senlin",
                                "def": false,
                                "desc": "shark.rule.m_senlin"
                            },
                            {
                                "key": "shark.rule.m_senlin_selects",
                                "def": [],
                                "desc": "shark.rule.m_senlin_selects"
                            },
                            {
                                "key": "shark.rule.m_senlinchou",
                                "def": [],
                                "desc": "shark.rule.m_senlinchou"
                            },
                            {
                                "key": "shark.rule.main_team",
                                "def": [],
                                "desc": "shark.rule.main_team"
                            },
                            {
                                "key": "shark.rule.main_team_troops",
                                "def": false,
                                "desc": "shark.rule.main_team_troops"
                            },
                            {
                                "key": "shark.rule.modpetAdvancedTreasure",
                                "def": false,
                                "desc": "shark.rule.modpetAdvancedTreasure"
                            },
                            {
                                "key": "shark.rule.modpetAwakening",
                                "def": false,
                                "desc": "shark.rule.modpetAwakening"
                            },
                            {
                                "key": "shark.rule.modpetTreasureSpiritInscription",
                                "def": [],
                                "desc": "shark.rule.modpetTreasureSpiritInscription"
                            },
                            {
                                "key": "shark.rule.noUseHero",
                                "def": [],
                                "desc": "shark.rule.noUseHero"
                            },
                            {
                                "key": "shark.rule.open_beibao",
                                "def": [],
                                "desc": "shark.rule.open_beibao"
                            },
                            {
                                "key": "shark.rule.petlist",
                                "def": [],
                                "desc": "shark.rule.petlist"
                            },
                            {
                                "key": "shark.rule.qian_dao",
                                "def": false,
                                "desc": "shark.rule.qian_dao"
                            },
                            {
                                "key": "shark.rule.reward",
                                "def": false,
                                "desc": "shark.rule.reward"
                            },
                            {
                                "key": "shark.rule.school",
                                "def": false,
                                "desc": "shark.rule.school"
                            },
                            {
                                "key": "shark.rule.shan_zhai",
                                "def": false,
                                "desc": "shark.rule.shan_zhai"
                            },
                            {
                                "key": "shark.rule.shan_zhai_num",
                                "def": false,
                                "desc": "shark.rule.shan_zhai_num"
                            },
                            {
                                "key": "shark.rule.shang_dian1",
                                "def": [],
                                "desc": "shark.rule.shang_dian1"
                            },
                            {
                                "key": "shark.rule.sheng_ji",
                                "def": [],
                                "desc": "shark.rule.sheng_ji"
                            },
                            {
                                "key": "shark.rule.sheng_xing",
                                "def": false,
                                "desc": "shark.rule.sheng_xing"
                            },
                            {
                                "key": "shark.rule.shou_ling",
                                "def": false,
                                "desc": "shark.rule.shou_ling"
                            },
                            {
                                "key": "shark.rule.shou_ling_individual_soldier",
                                "def": false,
                                "desc": "shark.rule.shou_ling_individual_soldier"
                            },
                            {
                                "key": "shark.rule.shouling_1",
                                "def": [],
                                "desc": "shark.rule.shouling_1"
                            },
                            {
                                "key": "shark.rule.shouling_2",
                                "def": [],
                                "desc": "shark.rule.shouling_2"
                            },
                            {
                                "key": "shark.rule.shouling_3",
                                "def": [],
                                "desc": "shark.rule.shouling_3"
                            },
                            {
                                "key": "shark.rule.shouling_4",
                                "def": [],
                                "desc": "shark.rule.shouling_4"
                            },
                            {
                                "key": "shark.rule.soldiers_speed",
                                "def": false,
                                "desc": "shark.rule.soldiers_speed"
                            },
                            {
                                "key": "shark.rule.soldiertype",
                                "def": false,
                                "desc": "shark.rule.soldiertype"
                            },
                            {
                                "key": "shark.rule.sort",
                                "def": false,
                                "desc": "shark.rule.sort"
                            },
                            {
                                "key": "shark.rule.tan_xian",
                                "def": [],
                                "desc": "shark.rule.tan_xian"
                            },
                            {
                                "key": "shark.rule.tan_xian2",
                                "def": [],
                                "desc": "shark.rule.tan_xian2"
                            },
                            {
                                "key": "shark.rule.team1",
                                "def": [],
                                "desc": "shark.rule.team1"
                            },
                            {
                                "key": "shark.rule.team2",
                                "def": [],
                                "desc": "shark.rule.team2"
                            },
                            {
                                "key": "shark.rule.team3",
                                "def": [],
                                "desc": "shark.rule.team3"
                            },
                            {
                                "key": "shark.rule.teamcount",
                                "def": false,
                                "desc": "shark.rule.teamcount"
                            },
                            {
                                "key": "shark.rule.teamway",
                                "def": false,
                                "desc": "shark.rule.teamway"
                            },
                            {
                                "key": "shark.rule.update_switch",
                                "def": [],
                                "desc": "shark.rule.update_switch"
                            },
                            {
                                "key": "shark.rule.update_switch_accelerate",
                                "def": false,
                                "desc": "shark.rule.update_switch_accelerate"
                            },
                            {
                                "key": "shark.rule.useHeroMethod",
                                "def": false,
                                "desc": "shark.rule.useHeroMethod"
                            },
                            {
                                "key": "shark.rule.useaddtoken",
                                "def": false,
                                "desc": "shark.rule.useaddtoken"
                            },
                            {
                                "key": "shark.rule.warartModartOrder",
                                "def": [],
                                "desc": "shark.rule.warartModartOrder"
                            },
                            {
                                "key": "shark.rule.warartOperationMethod",
                                "def": false,
                                "desc": "shark.rule.warartOperationMethod"
                            },
                            {
                                "key": "shark.rule.yan_wu1",
                                "def": [],
                                "desc": "shark.rule.yan_wu1"
                            },
                            {
                                "key": "shark.rule.yan_wu_bi",
                                "def": false,
                                "desc": "shark.rule.yan_wu_bi"
                            },
                            {
                                "key": "shark.rule.yan_wu_times",
                                "def": false,
                                "desc": "shark.rule.yan_wu_times"
                            },
                            {
                                "key": "shark.rule.yan_wu_type",
                                "def": false,
                                "desc": "shark.rule.yan_wu_type"
                            },
                            {
                                "key": "shark.rule.za_huo_pu",
                                "def": [],
                                "desc": "shark.rule.za_huo_pu"
                            },
                            {
                                "key": "shark.rule.zht_chou",
                                "def": [],
                                "desc": "shark.rule.zht_chou"
                            },
                            {
                                "key": "shark.rule.zht_chou_hero",
                                "def": [],
                                "desc": "shark.rule.zht_chou_hero"
                            }
                        ]
                    }
                ]
            }
        ],
        "dedupNotes": "牧场王国/老农梦境全自动探索、副本与竞技场（98 接口）"
    },
    {
        "id": "言灵升星升级_佚名_1_0_1",
        "plugin": "言灵升星升级",
        "dir": "言灵升星升级[佚名]@1.0.1",
        "author": "佚名",
        "version": "1.0.1",
        "domain": "farm",
        "description": "言灵升星升级",
        "restart": "random",
        "order": 1,
        "spz": "言灵升星升级[佚名]@1.0.1.spz",
        "sha256": "cc6db77592f488a67f2ef6cdeb86f09882d3b4585cc93c26be53ee83aec74f7f",
        "cgiEndpoints": [
            "{!nc}magicexchange?act=2010121",
            "{!nc}magicexchange?act=2010122",
            "{!nc}magicquery?act=2010118"
        ],
        "defaultRule": {},
        "modules": [
            {
                "id": "mod_1",
                "name": "核心功能",
                "features": [
                    {
                        "id": "feat_1",
                        "name": "核心功能",
                        "desc": "言灵升星升级[佚名]@1.0.1 · 涉及 3 个官方 CGI 接口",
                        "canonical": true,
                        "merged": [],
                        "keys": [
                            {
                                "key": "shark.rule.allMode",
                                "def": false,
                                "desc": "shark.rule.allMode"
                            },
                            {
                                "key": "shark.rule.allTarget",
                                "def": false,
                                "desc": "shark.rule.allTarget"
                            },
                            {
                                "key": "shark.rule.ignoreYanling",
                                "def": false,
                                "desc": "shark.rule.ignoreYanling"
                            },
                            {
                                "key": "shark.rule.roundGap",
                                "def": false,
                                "desc": "shark.rule.roundGap"
                            },
                            {
                                "key": "shark.rule.yanlingRules",
                                "def": false,
                                "desc": "shark.rule.yanlingRules"
                            }
                        ]
                    }
                ]
            }
        ],
        "dedupNotes": ""
    },
    {
        "id": "魔法池L_王叔_1_7_6",
        "plugin": "魔法池L",
        "dir": "魔法池L[王叔]@1.7.6",
        "author": "王叔",
        "version": "1.7.6",
        "domain": "farm",
        "description": "",
        "restart": "random",
        "order": 1,
        "spz": "魔法池L[王叔]@1.7.6.spz",
        "sha256": "f30df255a4b99c5215aa30b2be2a24056efb8cee510cc31de6ca4801fb01dd66",
        "cgiEndpoints": [
            "magicquery",
            "{!ncf}cgi_farm_getuserseed",
            "{!nc}cgi_common_activity",
            "{!nc}cgi_farm_family",
            "{!nc}cgi_farm_family?act=index",
            "{!nc}cgi_farm_family_battle",
            "{!nc}cgi_farm_family_battle?act=applycrop",
            "{!nc}cgi_farm_family_battle?act=autophy",
            "{!nc}cgi_farm_family_battle?act=getgift",
            "{!nc}cgi_farm_family_battle?act=getherolist",
            "{!nc}cgi_farm_family_battle?act=getrank",
            "{!nc}cgi_farm_family_battle?act=index",
            "{!nc}cgi_farm_family_xianzhen",
            "{!nc}cgi_farm_family_xianzhen?act=getgift",
            "{!nc}cgi_farm_family_xianzhen?act=open",
            "{!nc}cgi_farm_getusercrop",
            "{!nc}cgi_farm_index",
            "{!nc}cgi_farm_plant",
            "{!nc}cgi_farm_xiaotan_index",
            "{!nc}cgi_farm_xiaotan_salenpc",
            "{!nc}cgi_multipkg",
            "{!nc}exchange",
            "{!nc}exchange?act=2242002",
            "{!nc}exchange?act=2242003",
            "{!nc}exchange?act=2259002",
            "{!nc}exchange?act=2259003",
            "{!nc}magicexchange",
            "{!nc}magicexchange?act=2010057",
            "{!nc}magicexchange?act=2010105",
            "{!nc}magicexchange?act=2010106&presetid=",
            "{!nc}magicquery",
            "{!nc}query",
            "{!nc}query?act=2242001",
            "{!nc}query?act=2259001"
        ],
        "defaultRule": {
            "auto_switch": false,
            "reserve_days": 6,
            "jingjin_sleep": 60,
            "yz_auto_team": true,
            "yz_level_config": 0,
            "yz_level": 36,
            "zxz_onlyEquip": false,
            "zxz_noAttackTeam1": false,
            "zzzl_sleep": 60
        },
        "modules": [
            {
                "id": "mod_1",
                "name": "种植",
                "features": [
                    {
                        "id": "feat_1",
                        "name": "种植",
                        "desc": "魔法池L[王叔]@1.7.6 · 涉及 34 个官方 CGI 接口",
                        "canonical": false,
                        "merged": [],
                        "keys": [
                            {
                                "key": "auto_switch",
                                "def": false,
                                "desc": "auto_switch"
                            },
                            {
                                "key": "reserve_days",
                                "def": 6,
                                "desc": "reserve_days"
                            },
                            {
                                "key": "jingjin_sleep",
                                "def": 60,
                                "desc": "jingjin_sleep"
                            },
                            {
                                "key": "yz_auto_team",
                                "def": true,
                                "desc": "yz_auto_team"
                            },
                            {
                                "key": "yz_level_config",
                                "def": 0,
                                "desc": "yz_level_config"
                            },
                            {
                                "key": "yz_level",
                                "def": 36,
                                "desc": "yz_level"
                            },
                            {
                                "key": "zxz_onlyEquip",
                                "def": false,
                                "desc": "zxz_onlyEquip"
                            },
                            {
                                "key": "zxz_noAttackTeam1",
                                "def": false,
                                "desc": "zxz_noAttackTeam1"
                            },
                            {
                                "key": "zzzl_sleep",
                                "def": 60,
                                "desc": "zzzl_sleep"
                            },
                            {
                                "key": "blxj_activeTab",
                                "def": false,
                                "desc": "blxj_activeTab"
                            },
                            {
                                "key": "dhcls_activeTab",
                                "def": false,
                                "desc": "dhcls_activeTab"
                            },
                            {
                                "key": "innerTab",
                                "def": false,
                                "desc": "innerTab"
                            },
                            {
                                "key": "jingjin_activeTab",
                                "def": false,
                                "desc": "jingjin_activeTab"
                            },
                            {
                                "key": "jzz_activeTab",
                                "def": false,
                                "desc": "jzz_activeTab"
                            },
                            {
                                "key": "myzb_activeTab",
                                "def": false,
                                "desc": "myzb_activeTab"
                            },
                            {
                                "key": "otherQQInput",
                                "def": false,
                                "desc": "QQ白名单:"
                            },
                            {
                                "key": "other_activeTab",
                                "def": false,
                                "desc": "other_activeTab"
                            },
                            {
                                "key": "outerTab",
                                "def": false,
                                "desc": "outerTab"
                            },
                            {
                                "key": "selectedVersion",
                                "def": false,
                                "desc": "selectedVersion"
                            },
                            {
                                "key": "selfQQInput",
                                "def": false,
                                "desc": "QQ白名单:"
                            },
                            {
                                "key": "shark.rule.auto_change",
                                "def": false,
                                "desc": "shark.rule.auto_change"
                            },
                            {
                                "key": "shark.rule.auto_switch",
                                "def": false,
                                "desc": "shark.rule.auto_switch"
                            }
                        ]
                    }
                ]
            },
            {
                "id": "mod_2",
                "name": "家族",
                "features": [
                    {
                        "id": "feat_2",
                        "name": "家族",
                        "desc": "魔法池L[王叔]@1.7.6 — 家族 自动化模块",
                        "canonical": false,
                        "merged": [],
                        "keys": [
                            {
                                "key": "shark.rule.blxj_auto_buy_gift",
                                "def": false,
                                "desc": "shark.rule.blxj_auto_buy_gift"
                            },
                            {
                                "key": "shark.rule.blxj_auto_draw",
                                "def": false,
                                "desc": "shark.rule.blxj_auto_draw"
                            },
                            {
                                "key": "shark.rule.blxj_auto_exc",
                                "def": false,
                                "desc": "shark.rule.blxj_auto_exc"
                            },
                            {
                                "key": "shark.rule.blxj_auto_free_gift",
                                "def": false,
                                "desc": "shark.rule.blxj_auto_free_gift"
                            },
                            {
                                "key": "shark.rule.blxj_auto_reward",
                                "def": false,
                                "desc": "shark.rule.blxj_auto_reward"
                            },
                            {
                                "key": "shark.rule.blxj_enable",
                                "def": false,
                                "desc": "shark.rule.blxj_enable"
                            },
                            {
                                "key": "shark.rule.blxj_exc",
                                "def": false,
                                "desc": "shark.rule.blxj_exc"
                            },
                            {
                                "key": "shark.rule.blxj_sleep",
                                "def": false,
                                "desc": "shark.rule.blxj_sleep"
                            },
                            {
                                "key": "shark.rule.dfw_enable",
                                "def": false,
                                "desc": "shark.rule.dfw_enable"
                            },
                            {
                                "key": "shark.rule.dfw_exc",
                                "def": false,
                                "desc": "shark.rule.dfw_exc"
                            },
                            {
                                "key": "shark.rule.dfw_jzbuy",
                                "def": false,
                                "desc": "shark.rule.dfw_jzbuy"
                            },
                            {
                                "key": "shark.rule.dfw_playCnt",
                                "def": false,
                                "desc": "shark.rule.dfw_playCnt"
                            },
                            {
                                "key": "shark.rule.dfw_qybuy",
                                "def": false,
                                "desc": "shark.rule.dfw_qybuy"
                            },
                            {
                                "key": "shark.rule.dfw_sleep",
                                "def": false,
                                "desc": "shark.rule.dfw_sleep"
                            },
                            {
                                "key": "shark.rule.dhcls_auto_cylc",
                                "def": false,
                                "desc": "shark.rule.dhcls_auto_cylc"
                            },
                            {
                                "key": "shark.rule.dhcls_auto_dq",
                                "def": false,
                                "desc": "shark.rule.dhcls_auto_dq"
                            },
                            {
                                "key": "shark.rule.dhcls_auto_fsqy",
                                "def": false,
                                "desc": "shark.rule.dhcls_auto_fsqy"
                            },
                            {
                                "key": "shark.rule.dhcls_auto_jz",
                                "def": false,
                                "desc": "shark.rule.dhcls_auto_jz"
                            },
                            {
                                "key": "shark.rule.dhcls_auto_shlc",
                                "def": false,
                                "desc": "shark.rule.dhcls_auto_shlc"
                            },
                            {
                                "key": "shark.rule.dhcls_cylc_count",
                                "def": false,
                                "desc": "shark.rule.dhcls_cylc_count"
                            },
                            {
                                "key": "shark.rule.dhcls_dq_count",
                                "def": false,
                                "desc": "shark.rule.dhcls_dq_count"
                            },
                            {
                                "key": "shark.rule.dhcls_enable",
                                "def": false,
                                "desc": "shark.rule.dhcls_enable"
                            }
                        ]
                    }
                ]
            },
            {
                "id": "mod_3",
                "name": "活动",
                "features": [
                    {
                        "id": "feat_3",
                        "name": "活动",
                        "desc": "魔法池L[王叔]@1.7.6 — 活动 自动化模块",
                        "canonical": false,
                        "merged": [],
                        "keys": [
                            {
                                "key": "shark.rule.dhcls_fsqy_count",
                                "def": false,
                                "desc": "shark.rule.dhcls_fsqy_count"
                            },
                            {
                                "key": "shark.rule.dhcls_jz_count",
                                "def": false,
                                "desc": "shark.rule.dhcls_jz_count"
                            },
                            {
                                "key": "shark.rule.dhcls_shlc_count",
                                "def": false,
                                "desc": "shark.rule.dhcls_shlc_count"
                            },
                            {
                                "key": "shark.rule.dhcls_sleep",
                                "def": false,
                                "desc": "shark.rule.dhcls_sleep"
                            },
                            {
                                "key": "shark.rule.family_auto_shaketree",
                                "def": false,
                                "desc": "shark.rule.family_auto_shaketree"
                            },
                            {
                                "key": "shark.rule.family_auto_sign",
                                "def": false,
                                "desc": "shark.rule.family_auto_sign"
                            },
                            {
                                "key": "shark.rule.family_auto_task",
                                "def": false,
                                "desc": "shark.rule.family_auto_task"
                            },
                            {
                                "key": "shark.rule.family_enable",
                                "def": false,
                                "desc": "shark.rule.family_enable"
                            },
                            {
                                "key": "shark.rule.family_exchange_items",
                                "def": false,
                                "desc": "shark.rule.family_exchange_items"
                            },
                            {
                                "key": "shark.rule.family_exchange_itemsforxb",
                                "def": false,
                                "desc": "shark.rule.family_exchange_itemsforxb"
                            },
                            {
                                "key": "shark.rule.family_sleep",
                                "def": false,
                                "desc": "shark.rule.family_sleep"
                            },
                            {
                                "key": "shark.rule.forbid_1level",
                                "def": false,
                                "desc": "shark.rule.forbid_1level"
                            },
                            {
                                "key": "shark.rule.forbid_1star",
                                "def": false,
                                "desc": "shark.rule.forbid_1star"
                            },
                            {
                                "key": "shark.rule.forbid_locked",
                                "def": false,
                                "desc": "shark.rule.forbid_locked"
                            },
                            {
                                "key": "shark.rule.forbid_same_quality",
                                "def": false,
                                "desc": "shark.rule.forbid_same_quality"
                            },
                            {
                                "key": "shark.rule.jingjin_enable",
                                "def": false,
                                "desc": "shark.rule.jingjin_enable"
                            },
                            {
                                "key": "shark.rule.jingjin_jjexc",
                                "def": false,
                                "desc": "shark.rule.jingjin_jjexc"
                            },
                            {
                                "key": "shark.rule.jingjin_qy",
                                "def": false,
                                "desc": "shark.rule.jingjin_qy"
                            },
                            {
                                "key": "shark.rule.jingjin_qyexc",
                                "def": false,
                                "desc": "shark.rule.jingjin_qyexc"
                            },
                            {
                                "key": "shark.rule.jingjin_sleep",
                                "def": 60,
                                "desc": "shark.rule.jingjin_sleep"
                            },
                            {
                                "key": "shark.rule.jjc_SleepTime",
                                "def": false,
                                "desc": "shark.rule.jjc_SleepTime"
                            },
                            {
                                "key": "shark.rule.jjc_StartTime",
                                "def": false,
                                "desc": "shark.rule.jjc_StartTime"
                            }
                        ]
                    }
                ]
            },
            {
                "id": "mod_4",
                "name": "竞技场",
                "features": [
                    {
                        "id": "feat_4",
                        "name": "竞技场",
                        "desc": "魔法池L[王叔]@1.7.6 — 竞技场 自动化模块",
                        "canonical": false,
                        "merged": [],
                        "keys": [
                            {
                                "key": "shark.rule.jjc_auto_get_daily_gift",
                                "def": false,
                                "desc": "shark.rule.jjc_auto_get_daily_gift"
                            },
                            {
                                "key": "shark.rule.jjc_auto_get_monthly_gift",
                                "def": false,
                                "desc": "shark.rule.jjc_auto_get_monthly_gift"
                            },
                            {
                                "key": "shark.rule.jjc_backup_heroList",
                                "def": false,
                                "desc": "shark.rule.jjc_backup_heroList"
                            },
                            {
                                "key": "shark.rule.jjc_choice",
                                "def": false,
                                "desc": "shark.rule.jjc_choice"
                            },
                            {
                                "key": "shark.rule.jjc_dont_run_thursday",
                                "def": false,
                                "desc": "shark.rule.jjc_dont_run_thursday"
                            },
                            {
                                "key": "shark.rule.jjc_enable",
                                "def": false,
                                "desc": "shark.rule.jjc_enable"
                            },
                            {
                                "key": "shark.rule.jjc_free_refresh",
                                "def": false,
                                "desc": "shark.rule.jjc_free_refresh"
                            },
                            {
                                "key": "shark.rule.jjc_heroList",
                                "def": false,
                                "desc": "shark.rule.jjc_heroList"
                            },
                            {
                                "key": "shark.rule.jjc_opponent_power",
                                "def": false,
                                "desc": "shark.rule.jjc_opponent_power"
                            },
                            {
                                "key": "shark.rule.jzz_auto_blood_type",
                                "def": false,
                                "desc": "shark.rule.jzz_auto_blood_type"
                            },
                            {
                                "key": "shark.rule.jzz_auto_get",
                                "def": false,
                                "desc": "shark.rule.jzz_auto_get"
                            },
                            {
                                "key": "shark.rule.jzz_choice",
                                "def": false,
                                "desc": "shark.rule.jzz_choice"
                            },
                            {
                                "key": "shark.rule.jzz_enable",
                                "def": false,
                                "desc": "shark.rule.jzz_enable"
                            },
                            {
                                "key": "shark.rule.jzz_heroList",
                                "def": false,
                                "desc": "shark.rule.jzz_heroList"
                            },
                            {
                                "key": "shark.rule.jzz_print_not_join",
                                "def": false,
                                "desc": "shark.rule.jzz_print_not_join"
                            },
                            {
                                "key": "shark.rule.jzz_refill_potion",
                                "def": false,
                                "desc": "shark.rule.jzz_refill_potion"
                            },
                            {
                                "key": "shark.rule.jzz_showPreview",
                                "def": false,
                                "desc": "shark.rule.jzz_showPreview"
                            },
                            {
                                "key": "shark.rule.jzz_use_order",
                                "def": false,
                                "desc": "shark.rule.jzz_use_order"
                            },
                            {
                                "key": "shark.rule.jzz_use_potion",
                                "def": false,
                                "desc": "shark.rule.jzz_use_potion"
                            },
                            {
                                "key": "shark.rule.license",
                                "def": false,
                                "desc": "shark.rule.license"
                            },
                            {
                                "key": "shark.rule.myzb_auto_get",
                                "def": false,
                                "desc": "shark.rule.myzb_auto_get"
                            },
                            {
                                "key": "shark.rule.myzb_auto_get_not_get",
                                "def": false,
                                "desc": "shark.rule.myzb_auto_get_not_get"
                            }
                        ]
                    }
                ]
            },
            {
                "id": "mod_5",
                "name": "远征",
                "features": [
                    {
                        "id": "feat_5",
                        "name": "远征",
                        "desc": "魔法池L[王叔]@1.7.6 — 远征 自动化模块",
                        "canonical": false,
                        "merged": [],
                        "keys": [
                            {
                                "key": "shark.rule.myzb_auto_get_times",
                                "def": false,
                                "desc": "shark.rule.myzb_auto_get_times"
                            },
                            {
                                "key": "shark.rule.myzb_auto_sign",
                                "def": false,
                                "desc": "shark.rule.myzb_auto_sign"
                            },
                            {
                                "key": "shark.rule.myzb_auto_up",
                                "def": false,
                                "desc": "shark.rule.myzb_auto_up"
                            },
                            {
                                "key": "shark.rule.myzb_choice",
                                "def": false,
                                "desc": "shark.rule.myzb_choice"
                            },
                            {
                                "key": "shark.rule.myzb_enable",
                                "def": false,
                                "desc": "shark.rule.myzb_enable"
                            },
                            {
                                "key": "shark.rule.myzb_heroList",
                                "def": false,
                                "desc": "shark.rule.myzb_heroList"
                            },
                            {
                                "key": "shark.rule.myzb_qmbz_exc",
                                "def": false,
                                "desc": "shark.rule.myzb_qmbz_exc"
                            },
                            {
                                "key": "shark.rule.myzb_showPreview",
                                "def": false,
                                "desc": "shark.rule.myzb_showPreview"
                            },
                            {
                                "key": "shark.rule.myzb_sleep_set",
                                "def": false,
                                "desc": "shark.rule.myzb_sleep_set"
                            },
                            {
                                "key": "shark.rule.myzb_xgmg_exc",
                                "def": false,
                                "desc": "shark.rule.myzb_xgmg_exc"
                            },
                            {
                                "key": "shark.rule.myzb_zxtc_exc",
                                "def": false,
                                "desc": "shark.rule.myzb_zxtc_exc"
                            },
                            {
                                "key": "shark.rule.other_auto_7day_gift",
                                "def": false,
                                "desc": "shark.rule.other_auto_7day_gift"
                            },
                            {
                                "key": "shark.rule.other_auto_daily_gift",
                                "def": false,
                                "desc": "shark.rule.other_auto_daily_gift"
                            },
                            {
                                "key": "shark.rule.other_auto_daily_task",
                                "def": false,
                                "desc": "shark.rule.other_auto_daily_task"
                            },
                            {
                                "key": "shark.rule.other_auto_fsqy_gift",
                                "def": false,
                                "desc": "shark.rule.other_auto_fsqy_gift"
                            },
                            {
                                "key": "shark.rule.other_auto_get_1000_guard",
                                "def": false,
                                "desc": "shark.rule.other_auto_get_1000_guard"
                            },
                            {
                                "key": "shark.rule.other_auto_get_crystal",
                                "def": false,
                                "desc": "shark.rule.other_auto_get_crystal"
                            },
                            {
                                "key": "shark.rule.other_auto_get_daily_limitation",
                                "def": false,
                                "desc": "shark.rule.other_auto_get_daily_limitation"
                            },
                            {
                                "key": "shark.rule.other_auto_get_xyseed",
                                "def": false,
                                "desc": "shark.rule.other_auto_get_xyseed"
                            },
                            {
                                "key": "shark.rule.other_auto_open_random_gift",
                                "def": false,
                                "desc": "shark.rule.other_auto_open_random_gift"
                            },
                            {
                                "key": "shark.rule.other_auto_refresh_crystal",
                                "def": false,
                                "desc": "shark.rule.other_auto_refresh_crystal"
                            },
                            {
                                "key": "shark.rule.other_auto_star_gift",
                                "def": false,
                                "desc": "shark.rule.other_auto_star_gift"
                            }
                        ]
                    }
                ]
            },
            {
                "id": "mod_6",
                "name": "试炼塔",
                "features": [
                    {
                        "id": "feat_6",
                        "name": "试炼塔",
                        "desc": "魔法池L[王叔]@1.7.6 — 试炼塔 自动化模块",
                        "canonical": false,
                        "merged": [],
                        "keys": [
                            {
                                "key": "shark.rule.other_enable",
                                "def": false,
                                "desc": "shark.rule.other_enable"
                            },
                            {
                                "key": "shark.rule.other_sleep",
                                "def": false,
                                "desc": "shark.rule.other_sleep"
                            },
                            {
                                "key": "shark.rule.plant_add_gaoji_cnt",
                                "def": false,
                                "desc": "shark.rule.plant_add_gaoji_cnt"
                            },
                            {
                                "key": "shark.rule.plant_auto_harvest",
                                "def": false,
                                "desc": "shark.rule.plant_auto_harvest"
                            },
                            {
                                "key": "shark.rule.plant_auto_useLy",
                                "def": false,
                                "desc": "shark.rule.plant_auto_useLy"
                            },
                            {
                                "key": "shark.rule.plant_auto_useLy_time",
                                "def": false,
                                "desc": "shark.rule.plant_auto_useLy_time"
                            },
                            {
                                "key": "shark.rule.plant_auto_useLy_type",
                                "def": false,
                                "desc": "shark.rule.plant_auto_useLy_type"
                            },
                            {
                                "key": "shark.rule.plant_destiny",
                                "def": false,
                                "desc": "shark.rule.plant_destiny"
                            },
                            {
                                "key": "shark.rule.plant_destiny_count",
                                "def": false,
                                "desc": "shark.rule.plant_destiny_count"
                            },
                            {
                                "key": "shark.rule.plant_enable",
                                "def": false,
                                "desc": "shark.rule.plant_enable"
                            },
                            {
                                "key": "shark.rule.plant_exp",
                                "def": false,
                                "desc": "shark.rule.plant_exp"
                            },
                            {
                                "key": "shark.rule.plant_exp_buy",
                                "def": false,
                                "desc": "shark.rule.plant_exp_buy"
                            },
                            {
                                "key": "shark.rule.plant_exp_count",
                                "def": false,
                                "desc": "shark.rule.plant_exp_count"
                            },
                            {
                                "key": "shark.rule.plant_forbidSeed",
                                "def": false,
                                "desc": "shark.rule.plant_forbidSeed"
                            },
                            {
                                "key": "shark.rule.plant_mode",
                                "def": false,
                                "desc": "shark.rule.plant_mode"
                            },
                            {
                                "key": "shark.rule.plant_physical",
                                "def": false,
                                "desc": "shark.rule.plant_physical"
                            },
                            {
                                "key": "shark.rule.plant_physical_buy",
                                "def": false,
                                "desc": "shark.rule.plant_physical_buy"
                            },
                            {
                                "key": "shark.rule.plant_physical_count",
                                "def": false,
                                "desc": "shark.rule.plant_physical_count"
                            },
                            {
                                "key": "shark.rule.plant_refine",
                                "def": false,
                                "desc": "shark.rule.plant_refine"
                            },
                            {
                                "key": "shark.rule.plant_refine_buy",
                                "def": false,
                                "desc": "shark.rule.plant_refine_buy"
                            },
                            {
                                "key": "shark.rule.plant_refine_count",
                                "def": false,
                                "desc": "shark.rule.plant_refine_count"
                            },
                            {
                                "key": "shark.rule.plant_speed",
                                "def": false,
                                "desc": "shark.rule.plant_speed"
                            }
                        ]
                    }
                ]
            },
            {
                "id": "mod_7",
                "name": "通天塔",
                "features": [
                    {
                        "id": "feat_7",
                        "name": "通天塔",
                        "desc": "魔法池L[王叔]@1.7.6 — 通天塔 自动化模块",
                        "canonical": false,
                        "merged": [],
                        "keys": [
                            {
                                "key": "shark.rule.plant_speed_count",
                                "def": false,
                                "desc": "shark.rule.plant_speed_count"
                            },
                            {
                                "key": "shark.rule.plant_stop_buy",
                                "def": false,
                                "desc": "shark.rule.plant_stop_buy"
                            },
                            {
                                "key": "shark.rule.plant_xuanyuan",
                                "def": false,
                                "desc": "shark.rule.plant_xuanyuan"
                            },
                            {
                                "key": "shark.rule.plant_xuanyuan_count",
                                "def": false,
                                "desc": "shark.rule.plant_xuanyuan_count"
                            },
                            {
                                "key": "shark.rule.plant_xuanyuan_plant",
                                "def": false,
                                "desc": "shark.rule.plant_xuanyuan_plant"
                            },
                            {
                                "key": "shark.rule.plant_xuanyuan_plant1",
                                "def": false,
                                "desc": "shark.rule.plant_xuanyuan_plant1"
                            },
                            {
                                "key": "shark.rule.plant_xuanyuan_plant2",
                                "def": false,
                                "desc": "shark.rule.plant_xuanyuan_plant2"
                            },
                            {
                                "key": "shark.rule.reserve_days",
                                "def": 6,
                                "desc": "shark.rule.reserve_days"
                            },
                            {
                                "key": "shark.rule.setindex",
                                "def": false,
                                "desc": "shark.rule.setindex"
                            },
                            {
                                "key": "shark.rule.setorder",
                                "def": false,
                                "desc": "shark.rule.setorder"
                            },
                            {
                                "key": "shark.rule.shdj_auto_draw1",
                                "def": false,
                                "desc": "shark.rule.shdj_auto_draw1"
                            },
                            {
                                "key": "shark.rule.shdj_auto_draw5",
                                "def": false,
                                "desc": "shark.rule.shdj_auto_draw5"
                            },
                            {
                                "key": "shark.rule.shdj_auto_exc",
                                "def": false,
                                "desc": "shark.rule.shdj_auto_exc"
                            },
                            {
                                "key": "shark.rule.shdj_enable",
                                "def": false,
                                "desc": "shark.rule.shdj_enable"
                            },
                            {
                                "key": "shark.rule.shdj_exc",
                                "def": false,
                                "desc": "shark.rule.shdj_exc"
                            },
                            {
                                "key": "shark.rule.shdj_excTime",
                                "def": false,
                                "desc": "shark.rule.shdj_excTime"
                            },
                            {
                                "key": "shark.rule.shdj_sleep",
                                "def": false,
                                "desc": "shark.rule.shdj_sleep"
                            },
                            {
                                "key": "shark.rule.slt_arivelevel_set",
                                "def": false,
                                "desc": "shark.rule.slt_arivelevel_set"
                            },
                            {
                                "key": "shark.rule.slt_choice",
                                "def": false,
                                "desc": "shark.rule.slt_choice"
                            },
                            {
                                "key": "shark.rule.slt_enable",
                                "def": false,
                                "desc": "shark.rule.slt_enable"
                            },
                            {
                                "key": "shark.rule.slt_firstBuff",
                                "def": false,
                                "desc": "shark.rule.slt_firstBuff"
                            },
                            {
                                "key": "shark.rule.slt_firstGroup",
                                "def": false,
                                "desc": "shark.rule.slt_firstGroup"
                            }
                        ]
                    }
                ]
            },
            {
                "id": "mod_8",
                "name": "家族战",
                "features": [
                    {
                        "id": "feat_8",
                        "name": "家族战",
                        "desc": "魔法池L[王叔]@1.7.6 — 家族战 自动化模块",
                        "canonical": false,
                        "merged": [],
                        "keys": [
                            {
                                "key": "shark.rule.slt_hardlevel_set",
                                "def": false,
                                "desc": "shark.rule.slt_hardlevel_set"
                            },
                            {
                                "key": "shark.rule.slt_heroList",
                                "def": false,
                                "desc": "shark.rule.slt_heroList"
                            },
                            {
                                "key": "shark.rule.slt_heroList12",
                                "def": false,
                                "desc": "shark.rule.slt_heroList12"
                            },
                            {
                                "key": "shark.rule.slt_heroList15",
                                "def": false,
                                "desc": "shark.rule.slt_heroList15"
                            },
                            {
                                "key": "shark.rule.slt_heroList18",
                                "def": false,
                                "desc": "shark.rule.slt_heroList18"
                            },
                            {
                                "key": "shark.rule.slt_heroblood_add",
                                "def": false,
                                "desc": "shark.rule.slt_heroblood_add"
                            },
                            {
                                "key": "shark.rule.slt_losswin_set",
                                "def": false,
                                "desc": "shark.rule.slt_losswin_set"
                            },
                            {
                                "key": "shark.rule.slt_showPreview",
                                "def": false,
                                "desc": "shark.rule.slt_showPreview"
                            },
                            {
                                "key": "shark.rule.slt_sleep_set",
                                "def": false,
                                "desc": "shark.rule.slt_sleep_set"
                            },
                            {
                                "key": "shark.rule.szlb_complete_task",
                                "def": false,
                                "desc": "shark.rule.szlb_complete_task"
                            },
                            {
                                "key": "shark.rule.szlb_enable",
                                "def": false,
                                "desc": "shark.rule.szlb_enable"
                            },
                            {
                                "key": "shark.rule.tempLicense",
                                "def": false,
                                "desc": "shark.rule.tempLicense"
                            },
                            {
                                "key": "shark.rule.time_interval",
                                "def": false,
                                "desc": "shark.rule.time_interval"
                            },
                            {
                                "key": "shark.rule.tt_auto_buy_crystal",
                                "def": false,
                                "desc": "shark.rule.tt_auto_buy_crystal"
                            },
                            {
                                "key": "shark.rule.tt_choice",
                                "def": false,
                                "desc": "shark.rule.tt_choice"
                            },
                            {
                                "key": "shark.rule.tt_downblood",
                                "def": false,
                                "desc": "shark.rule.tt_downblood"
                            },
                            {
                                "key": "shark.rule.tt_downway",
                                "def": false,
                                "desc": "shark.rule.tt_downway"
                            },
                            {
                                "key": "shark.rule.tt_enable",
                                "def": false,
                                "desc": "shark.rule.tt_enable"
                            },
                            {
                                "key": "shark.rule.tt_heroList",
                                "def": false,
                                "desc": "shark.rule.tt_heroList"
                            },
                            {
                                "key": "shark.rule.tt_limit",
                                "def": false,
                                "desc": "shark.rule.tt_limit"
                            },
                            {
                                "key": "shark.rule.tt_minphy",
                                "def": false,
                                "desc": "shark.rule.tt_minphy"
                            },
                            {
                                "key": "shark.rule.tt_sleep",
                                "def": false,
                                "desc": "shark.rule.tt_sleep"
                            }
                        ]
                    }
                ]
            },
            {
                "id": "mod_9",
                "name": "诛仙阵",
                "features": [
                    {
                        "id": "feat_9",
                        "name": "诛仙阵",
                        "desc": "魔法池L[王叔]@1.7.6 — 诛仙阵 自动化模块",
                        "canonical": false,
                        "merged": [],
                        "keys": [
                            {
                                "key": "shark.rule.tt_upway",
                                "def": false,
                                "desc": "shark.rule.tt_upway"
                            },
                            {
                                "key": "shark.rule.ttt_showPreview",
                                "def": false,
                                "desc": "shark.rule.ttt_showPreview"
                            },
                            {
                                "key": "shark.rule.tx_szlb_pool",
                                "def": false,
                                "desc": "shark.rule.tx_szlb_pool"
                            },
                            {
                                "key": "shark.rule.txlb_cj",
                                "def": false,
                                "desc": "shark.rule.txlb_cj"
                            },
                            {
                                "key": "shark.rule.xbg_chouNum",
                                "def": false,
                                "desc": "shark.rule.xbg_chouNum"
                            },
                            {
                                "key": "shark.rule.xbg_enable",
                                "def": false,
                                "desc": "shark.rule.xbg_enable"
                            },
                            {
                                "key": "shark.rule.xbg_resetNum",
                                "def": false,
                                "desc": "shark.rule.xbg_resetNum"
                            },
                            {
                                "key": "shark.rule.xbg_sleep",
                                "def": false,
                                "desc": "shark.rule.xbg_sleep"
                            },
                            {
                                "key": "shark.rule.xfmz_auto_buy_gift",
                                "def": false,
                                "desc": "shark.rule.xfmz_auto_buy_gift"
                            },
                            {
                                "key": "shark.rule.xfmz_auto_draw",
                                "def": false,
                                "desc": "shark.rule.xfmz_auto_draw"
                            },
                            {
                                "key": "shark.rule.xfmz_auto_draw_reward",
                                "def": false,
                                "desc": "shark.rule.xfmz_auto_draw_reward"
                            },
                            {
                                "key": "shark.rule.xfmz_auto_free_gift",
                                "def": false,
                                "desc": "shark.rule.xfmz_auto_free_gift"
                            },
                            {
                                "key": "shark.rule.xfmz_auto_reward",
                                "def": false,
                                "desc": "shark.rule.xfmz_auto_reward"
                            },
                            {
                                "key": "shark.rule.xfmz_buyType",
                                "def": false,
                                "desc": "shark.rule.xfmz_buyType"
                            },
                            {
                                "key": "shark.rule.xfmz_enable",
                                "def": false,
                                "desc": "shark.rule.xfmz_enable"
                            },
                            {
                                "key": "shark.rule.xfmz_sleep",
                                "def": false,
                                "desc": "shark.rule.xfmz_sleep"
                            },
                            {
                                "key": "shark.rule.xzlb_cj",
                                "def": false,
                                "desc": "shark.rule.xzlb_cj"
                            },
                            {
                                "key": "shark.rule.xzlb_lingcui_choice",
                                "def": false,
                                "desc": "shark.rule.xzlb_lingcui_choice"
                            },
                            {
                                "key": "shark.rule.yyld_begin",
                                "def": false,
                                "desc": "shark.rule.yyld_begin"
                            },
                            {
                                "key": "shark.rule.yyld_enable",
                                "def": false,
                                "desc": "shark.rule.yyld_enable"
                            },
                            {
                                "key": "shark.rule.yyld_fertilizer",
                                "def": false,
                                "desc": "shark.rule.yyld_fertilizer"
                            },
                            {
                                "key": "shark.rule.yyld_invite_auto",
                                "def": false,
                                "desc": "shark.rule.yyld_invite_auto"
                            }
                        ]
                    }
                ]
            },
            {
                "id": "mod_10",
                "name": "牧野",
                "features": [
                    {
                        "id": "feat_10",
                        "name": "牧野",
                        "desc": "魔法池L[王叔]@1.7.6 — 牧野 自动化模块",
                        "canonical": false,
                        "merged": [],
                        "keys": [
                            {
                                "key": "shark.rule.yyld_jump_auto",
                                "def": false,
                                "desc": "shark.rule.yyld_jump_auto"
                            },
                            {
                                "key": "shark.rule.yyld_jump_end",
                                "def": false,
                                "desc": "shark.rule.yyld_jump_end"
                            },
                            {
                                "key": "shark.rule.yyld_land",
                                "def": false,
                                "desc": "shark.rule.yyld_land"
                            },
                            {
                                "key": "shark.rule.yyld_rank_gift",
                                "def": false,
                                "desc": "shark.rule.yyld_rank_gift"
                            },
                            {
                                "key": "shark.rule.yyld_receive_auto",
                                "def": false,
                                "desc": "shark.rule.yyld_receive_auto"
                            },
                            {
                                "key": "shark.rule.yyld_shifei",
                                "def": false,
                                "desc": "shark.rule.yyld_shifei"
                            },
                            {
                                "key": "shark.rule.yyld_sleep",
                                "def": false,
                                "desc": "shark.rule.yyld_sleep"
                            },
                            {
                                "key": "shark.rule.yyld_usecrop",
                                "def": false,
                                "desc": "shark.rule.yyld_usecrop"
                            },
                            {
                                "key": "shark.rule.yyld_xiaotan",
                                "def": false,
                                "desc": "shark.rule.yyld_xiaotan"
                            },
                            {
                                "key": "shark.rule.yz_auto_team",
                                "def": true,
                                "desc": "shark.rule.yz_auto_team"
                            },
                            {
                                "key": "shark.rule.yz_backup_heroList",
                                "def": false,
                                "desc": "shark.rule.yz_backup_heroList"
                            },
                            {
                                "key": "shark.rule.yz_choice",
                                "def": false,
                                "desc": "shark.rule.yz_choice"
                            },
                            {
                                "key": "shark.rule.yz_enable",
                                "def": false,
                                "desc": "shark.rule.yz_enable"
                            },
                            {
                                "key": "shark.rule.yz_heroList",
                                "def": false,
                                "desc": "shark.rule.yz_heroList"
                            },
                            {
                                "key": "shark.rule.yz_level",
                                "def": 36,
                                "desc": "shark.rule.yz_level"
                            },
                            {
                                "key": "shark.rule.yz_level_config",
                                "def": 0,
                                "desc": "shark.rule.yz_level_config"
                            },
                            {
                                "key": "shark.rule.yz_other_check",
                                "def": false,
                                "desc": "shark.rule.yz_other_check"
                            },
                            {
                                "key": "shark.rule.yz_other_force",
                                "def": false,
                                "desc": "shark.rule.yz_other_force"
                            },
                            {
                                "key": "shark.rule.yz_self_check",
                                "def": false,
                                "desc": "shark.rule.yz_self_check"
                            },
                            {
                                "key": "shark.rule.yz_self_force",
                                "def": false,
                                "desc": "shark.rule.yz_self_force"
                            },
                            {
                                "key": "shark.rule.yz_self_space",
                                "def": false,
                                "desc": "shark.rule.yz_self_space"
                            },
                            {
                                "key": "shark.rule.yz_show_qq",
                                "def": false,
                                "desc": "shark.rule.yz_show_qq"
                            }
                        ]
                    }
                ]
            },
            {
                "id": "mod_11",
                "name": "催更",
                "features": [
                    {
                        "id": "feat_11",
                        "name": "催更",
                        "desc": "魔法池L[王叔]@1.7.6 — 催更 自动化模块",
                        "canonical": false,
                        "merged": [],
                        "keys": [
                            {
                                "key": "shark.rule.yz_sleep",
                                "def": false,
                                "desc": "shark.rule.yz_sleep"
                            },
                            {
                                "key": "shark.rule.zxz_autoAttack",
                                "def": false,
                                "desc": "shark.rule.zxz_autoAttack"
                            },
                            {
                                "key": "shark.rule.zxz_auto_blood_type",
                                "def": false,
                                "desc": "shark.rule.zxz_auto_blood_type"
                            },
                            {
                                "key": "shark.rule.zxz_auto_get",
                                "def": false,
                                "desc": "shark.rule.zxz_auto_get"
                            },
                            {
                                "key": "shark.rule.zxz_choice",
                                "def": false,
                                "desc": "shark.rule.zxz_choice"
                            },
                            {
                                "key": "shark.rule.zxz_defaultOrder",
                                "def": false,
                                "desc": "shark.rule.zxz_defaultOrder"
                            },
                            {
                                "key": "shark.rule.zxz_down",
                                "def": false,
                                "desc": "shark.rule.zxz_down"
                            },
                            {
                                "key": "shark.rule.zxz_enable",
                                "def": false,
                                "desc": "shark.rule.zxz_enable"
                            },
                            {
                                "key": "shark.rule.zxz_enable_wait",
                                "def": false,
                                "desc": "shark.rule.zxz_enable_wait"
                            },
                            {
                                "key": "shark.rule.zxz_equipment1",
                                "def": false,
                                "desc": "shark.rule.zxz_equipment1"
                            },
                            {
                                "key": "shark.rule.zxz_equipment2",
                                "def": false,
                                "desc": "shark.rule.zxz_equipment2"
                            },
                            {
                                "key": "shark.rule.zxz_equipment3",
                                "def": false,
                                "desc": "shark.rule.zxz_equipment3"
                            },
                            {
                                "key": "shark.rule.zxz_heroList1",
                                "def": false,
                                "desc": "shark.rule.zxz_heroList1"
                            },
                            {
                                "key": "shark.rule.zxz_heroList2",
                                "def": false,
                                "desc": "shark.rule.zxz_heroList2"
                            },
                            {
                                "key": "shark.rule.zxz_heroList3",
                                "def": false,
                                "desc": "shark.rule.zxz_heroList3"
                            },
                            {
                                "key": "shark.rule.zxz_minHp",
                                "def": false,
                                "desc": "shark.rule.zxz_minHp"
                            },
                            {
                                "key": "shark.rule.zxz_noAttackTeam1",
                                "def": false,
                                "desc": "shark.rule.zxz_noAttackTeam1"
                            },
                            {
                                "key": "shark.rule.zxz_onlyEquip",
                                "def": false,
                                "desc": "shark.rule.zxz_onlyEquip"
                            },
                            {
                                "key": "shark.rule.zxz_qiyong",
                                "def": false,
                                "desc": "shark.rule.zxz_qiyong"
                            },
                            {
                                "key": "shark.rule.zxz_sleep",
                                "def": false,
                                "desc": "shark.rule.zxz_sleep"
                            },
                            {
                                "key": "shark.rule.zxz_zTime",
                                "def": false,
                                "desc": "shark.rule.zxz_zTime"
                            },
                            {
                                "key": "shark.rule.zzzl1_qq",
                                "def": false,
                                "desc": "shark.rule.zzzl1_qq"
                            }
                        ]
                    }
                ]
            },
            {
                "id": "mod_12",
                "name": "uLog",
                "features": [
                    {
                        "id": "feat_12",
                        "name": "uLog",
                        "desc": "魔法池L[王叔]@1.7.6 — uLog 自动化模块",
                        "canonical": false,
                        "merged": [],
                        "keys": [
                            {
                                "key": "shark.rule.zzzl2_qq",
                                "def": false,
                                "desc": "shark.rule.zzzl2_qq"
                            },
                            {
                                "key": "shark.rule.zzzl3_qq",
                                "def": false,
                                "desc": "shark.rule.zzzl3_qq"
                            },
                            {
                                "key": "shark.rule.zzzl4_qq",
                                "def": false,
                                "desc": "shark.rule.zzzl4_qq"
                            },
                            {
                                "key": "shark.rule.zzzl_enable",
                                "def": false,
                                "desc": "shark.rule.zzzl_enable"
                            },
                            {
                                "key": "shark.rule.zzzl_recv",
                                "def": false,
                                "desc": "shark.rule.zzzl_recv"
                            },
                            {
                                "key": "shark.rule.zzzl_send",
                                "def": false,
                                "desc": "shark.rule.zzzl_send"
                            },
                            {
                                "key": "shark.rule.zzzl_sleep",
                                "def": 60,
                                "desc": "shark.rule.zzzl_sleep"
                            },
                            {
                                "key": "shdj_activeTab",
                                "def": false,
                                "desc": "shdj_activeTab"
                            },
                            {
                                "key": "showImageDialog",
                                "def": false,
                                "desc": "showImageDialog"
                            },
                            {
                                "key": "slt_activeTab",
                                "def": false,
                                "desc": "slt_activeTab"
                            },
                            {
                                "key": "tt_activeTab",
                                "def": false,
                                "desc": "tt_activeTab"
                            },
                            {
                                "key": "xbg_activeTab",
                                "def": false,
                                "desc": "xbg_activeTab"
                            },
                            {
                                "key": "yyld_activeTab",
                                "def": false,
                                "desc": "yyld_activeTab"
                            },
                            {
                                "key": "yyld_qqInput",
                                "def": false,
                                "desc": "QQ列表:"
                            },
                            {
                                "key": "zxz_activeTab",
                                "def": false,
                                "desc": "zxz_activeTab"
                            },
                            {
                                "key": "zzzl_activeTab",
                                "def": false,
                                "desc": "zzzl_activeTab"
                            }
                        ]
                    }
                ]
            }
        ],
        "dedupNotes": "并入「魔法池[婷婷]」，仅保留独有协议字段并完全剥离原插件第三方授权外连"
    },
    {
        "id": "魔法池_婷婷_2_2_0",
        "plugin": "魔法池",
        "dir": "魔法池[婷婷]@2.2.0",
        "author": "婷婷",
        "version": "2.2.0",
        "domain": "farm",
        "description": "",
        "restart": "random&newday",
        "order": 1,
        "spz": "魔法池[婷婷]@2.2.0.spz",
        "sha256": "8e43b83c464f0fe03e22a0d422007eb4a750b7df59481f248ffc90cc4e9be87f",
        "cgiEndpoints": [
            "magicQuery",
            "{!nc}cgi_farm_family",
            "{!nc}cgi_farm_getusercrop",
            "{!nc}cgi_farm_getuserseed",
            "{!nc}magicexchange",
            "{!nc}query"
        ],
        "defaultRule": {
            "slt_skip_time": true,
            "auto_switch": false,
            "reserve_days": 6,
            "jingjin_sleep": 60,
            "yz_auto_team": true,
            "yz_level_config": 0,
            "yz_level": 36,
            "zxz_onlyEquip": false,
            "zxz_noAttackTeam1": false,
            "zzzl_sleep": 60,
            "jzz_yanling": "101",
            "zxz_yanling": "101",
            "myzb_yanling": "101",
            "tt_yanling": "101",
            "slt_yanling": "101",
            "jjc_yanling": "101",
            "jzz_use_yj": "0",
            "jzz_yjstr": "",
            "jjc_diamond_refresh": false,
            "jjc_diamond_max": 100,
            "other_auto_get_week1_gift": false,
            "other_auto_get_week2_gift": false,
            "tsmj_enable": false,
            "tsmj_choice": "1",
            "tsmj_heroList": "",
            "tsmj_yanling": "",
            "tsmj_auto_daily_reward1": false,
            "tsmj_auto_daily_reward2": false,
            "tsmj_auto_daily_gift1": false,
            "tsmj_auto_daily_gift2": false,
            "tsmj_sleep": 60
        },
        "modules": [
            {
                "id": "mod_1",
                "name": "种植",
                "features": [
                    {
                        "id": "feat_1",
                        "name": "种植",
                        "desc": "魔法池[婷婷]@2.2.0 · 涉及 6 个官方 CGI 接口",
                        "canonical": true,
                        "merged": [
                            "魔法池L[王叔]@1.7.6",
                            "魔法池种植[柠檬]@1.0.3"
                        ],
                        "keys": [
                            {
                                "key": "slt_skip_time",
                                "def": true,
                                "desc": "slt_skip_time"
                            },
                            {
                                "key": "auto_switch",
                                "def": false,
                                "desc": "auto_switch"
                            },
                            {
                                "key": "reserve_days",
                                "def": 6,
                                "desc": "reserve_days"
                            },
                            {
                                "key": "jingjin_sleep",
                                "def": 60,
                                "desc": "jingjin_sleep"
                            },
                            {
                                "key": "yz_auto_team",
                                "def": true,
                                "desc": "yz_auto_team"
                            },
                            {
                                "key": "yz_level_config",
                                "def": 0,
                                "desc": "yz_level_config"
                            },
                            {
                                "key": "yz_level",
                                "def": 36,
                                "desc": "yz_level"
                            },
                            {
                                "key": "zxz_onlyEquip",
                                "def": false,
                                "desc": "zxz_onlyEquip"
                            },
                            {
                                "key": "zxz_noAttackTeam1",
                                "def": false,
                                "desc": "zxz_noAttackTeam1"
                            },
                            {
                                "key": "zzzl_sleep",
                                "def": 60,
                                "desc": "zzzl_sleep"
                            },
                            {
                                "key": "jzz_yanling",
                                "def": "101",
                                "desc": "jzz_yanling"
                            },
                            {
                                "key": "zxz_yanling",
                                "def": "101",
                                "desc": "zxz_yanling"
                            },
                            {
                                "key": "myzb_yanling",
                                "def": "101",
                                "desc": "myzb_yanling"
                            },
                            {
                                "key": "tt_yanling",
                                "def": "101",
                                "desc": "tt_yanling"
                            },
                            {
                                "key": "slt_yanling",
                                "def": "101",
                                "desc": "slt_yanling"
                            },
                            {
                                "key": "jjc_yanling",
                                "def": "101",
                                "desc": "jjc_yanling"
                            },
                            {
                                "key": "jzz_use_yj",
                                "def": "0",
                                "desc": "jzz_use_yj"
                            },
                            {
                                "key": "jzz_yjstr",
                                "def": "",
                                "desc": "jzz_yjstr"
                            },
                            {
                                "key": "jjc_diamond_refresh",
                                "def": false,
                                "desc": "jjc_diamond_refresh"
                            },
                            {
                                "key": "jjc_diamond_max",
                                "def": 100,
                                "desc": "jjc_diamond_max"
                            },
                            {
                                "key": "other_auto_get_week1_gift",
                                "def": false,
                                "desc": "other_auto_get_week1_gift"
                            },
                            {
                                "key": "other_auto_get_week2_gift",
                                "def": false,
                                "desc": "other_auto_get_week2_gift"
                            },
                            {
                                "key": "tsmj_enable",
                                "def": false,
                                "desc": "tsmj_enable"
                            },
                            {
                                "key": "tsmj_choice",
                                "def": "1",
                                "desc": "tsmj_choice"
                            },
                            {
                                "key": "tsmj_heroList",
                                "def": "",
                                "desc": "tsmj_heroList"
                            },
                            {
                                "key": "tsmj_yanling",
                                "def": "",
                                "desc": "tsmj_yanling"
                            },
                            {
                                "key": "tsmj_auto_daily_reward1",
                                "def": false,
                                "desc": "tsmj_auto_daily_reward1"
                            },
                            {
                                "key": "tsmj_auto_daily_reward2",
                                "def": false,
                                "desc": "tsmj_auto_daily_reward2"
                            }
                        ]
                    }
                ]
            },
            {
                "id": "mod_2",
                "name": "家族",
                "features": [
                    {
                        "id": "feat_2",
                        "name": "家族",
                        "desc": "魔法池[婷婷]@2.2.0 — 家族 自动化模块",
                        "canonical": true,
                        "merged": [],
                        "keys": [
                            {
                                "key": "tsmj_auto_daily_gift1",
                                "def": false,
                                "desc": "tsmj_auto_daily_gift1"
                            },
                            {
                                "key": "tsmj_auto_daily_gift2",
                                "def": false,
                                "desc": "tsmj_auto_daily_gift2"
                            },
                            {
                                "key": "tsmj_sleep",
                                "def": 60,
                                "desc": "tsmj_sleep"
                            },
                            {
                                "key": "blxj_activeTab",
                                "def": false,
                                "desc": "blxj_activeTab"
                            },
                            {
                                "key": "card.name",
                                "def": false,
                                "desc": "card.name"
                            },
                            {
                                "key": "card.statusText",
                                "def": false,
                                "desc": "card.statusText"
                            },
                            {
                                "key": "card.team",
                                "def": false,
                                "desc": "card.team"
                            },
                            {
                                "key": "confirmVisible",
                                "def": false,
                                "desc": "confirmVisible"
                            },
                            {
                                "key": "dfw_activeTab",
                                "def": false,
                                "desc": "dfw_activeTab"
                            },
                            {
                                "key": "dhcls_activeTab",
                                "def": false,
                                "desc": "dhcls_activeTab"
                            },
                            {
                                "key": "jingjin_activeTab",
                                "def": false,
                                "desc": "jingjin_activeTab"
                            },
                            {
                                "key": "jzz_activeTab",
                                "def": false,
                                "desc": "jzz_activeTab"
                            },
                            {
                                "key": "myzb_activeTab",
                                "def": false,
                                "desc": "myzb_activeTab"
                            },
                            {
                                "key": "operationDialogVisible",
                                "def": false,
                                "desc": "operationDialogVisible"
                            },
                            {
                                "key": "otherQQInput",
                                "def": false,
                                "desc": "QQ白名单:"
                            },
                            {
                                "key": "other_activeTab",
                                "def": false,
                                "desc": "other_activeTab"
                            },
                            {
                                "key": "selfQQInput",
                                "def": false,
                                "desc": "QQ白名单:"
                            },
                            {
                                "key": "shark.rule.auto_change",
                                "def": false,
                                "desc": "shark.rule.auto_change"
                            },
                            {
                                "key": "shark.rule.auto_switch",
                                "def": false,
                                "desc": "shark.rule.auto_switch"
                            },
                            {
                                "key": "shark.rule.blxj_auto_buy_gift",
                                "def": false,
                                "desc": "shark.rule.blxj_auto_buy_gift"
                            },
                            {
                                "key": "shark.rule.blxj_auto_draw",
                                "def": false,
                                "desc": "shark.rule.blxj_auto_draw"
                            },
                            {
                                "key": "shark.rule.blxj_auto_exc",
                                "def": false,
                                "desc": "shark.rule.blxj_auto_exc"
                            },
                            {
                                "key": "shark.rule.blxj_auto_free_gift",
                                "def": false,
                                "desc": "shark.rule.blxj_auto_free_gift"
                            },
                            {
                                "key": "shark.rule.blxj_auto_reward",
                                "def": false,
                                "desc": "shark.rule.blxj_auto_reward"
                            },
                            {
                                "key": "shark.rule.blxj_enable",
                                "def": false,
                                "desc": "shark.rule.blxj_enable"
                            },
                            {
                                "key": "shark.rule.blxj_exc",
                                "def": false,
                                "desc": "shark.rule.blxj_exc"
                            },
                            {
                                "key": "shark.rule.blxj_sleep",
                                "def": false,
                                "desc": "shark.rule.blxj_sleep"
                            },
                            {
                                "key": "shark.rule.dfw_enable",
                                "def": false,
                                "desc": "shark.rule.dfw_enable"
                            }
                        ]
                    }
                ]
            },
            {
                "id": "mod_3",
                "name": "活动",
                "features": [
                    {
                        "id": "feat_3",
                        "name": "活动",
                        "desc": "魔法池[婷婷]@2.2.0 — 活动 自动化模块",
                        "canonical": true,
                        "merged": [],
                        "keys": [
                            {
                                "key": "shark.rule.dfw_exc",
                                "def": false,
                                "desc": "shark.rule.dfw_exc"
                            },
                            {
                                "key": "shark.rule.dfw_jzbuy",
                                "def": false,
                                "desc": "shark.rule.dfw_jzbuy"
                            },
                            {
                                "key": "shark.rule.dfw_playCnt",
                                "def": false,
                                "desc": "shark.rule.dfw_playCnt"
                            },
                            {
                                "key": "shark.rule.dfw_qybuy",
                                "def": false,
                                "desc": "shark.rule.dfw_qybuy"
                            },
                            {
                                "key": "shark.rule.dfw_sleep",
                                "def": false,
                                "desc": "shark.rule.dfw_sleep"
                            },
                            {
                                "key": "shark.rule.dhcls_auto_cylc",
                                "def": false,
                                "desc": "shark.rule.dhcls_auto_cylc"
                            },
                            {
                                "key": "shark.rule.dhcls_auto_dq",
                                "def": false,
                                "desc": "shark.rule.dhcls_auto_dq"
                            },
                            {
                                "key": "shark.rule.dhcls_auto_fsqy",
                                "def": false,
                                "desc": "shark.rule.dhcls_auto_fsqy"
                            },
                            {
                                "key": "shark.rule.dhcls_auto_jz",
                                "def": false,
                                "desc": "shark.rule.dhcls_auto_jz"
                            },
                            {
                                "key": "shark.rule.dhcls_auto_shlc",
                                "def": false,
                                "desc": "shark.rule.dhcls_auto_shlc"
                            },
                            {
                                "key": "shark.rule.dhcls_cylc_count",
                                "def": false,
                                "desc": "shark.rule.dhcls_cylc_count"
                            },
                            {
                                "key": "shark.rule.dhcls_dq_count",
                                "def": false,
                                "desc": "shark.rule.dhcls_dq_count"
                            },
                            {
                                "key": "shark.rule.dhcls_enable",
                                "def": false,
                                "desc": "shark.rule.dhcls_enable"
                            },
                            {
                                "key": "shark.rule.dhcls_fsqy_count",
                                "def": false,
                                "desc": "shark.rule.dhcls_fsqy_count"
                            },
                            {
                                "key": "shark.rule.dhcls_jz_count",
                                "def": false,
                                "desc": "shark.rule.dhcls_jz_count"
                            },
                            {
                                "key": "shark.rule.dhcls_shlc_count",
                                "def": false,
                                "desc": "shark.rule.dhcls_shlc_count"
                            },
                            {
                                "key": "shark.rule.dhcls_sleep",
                                "def": false,
                                "desc": "shark.rule.dhcls_sleep"
                            },
                            {
                                "key": "shark.rule.family_auto_shaketree",
                                "def": false,
                                "desc": "shark.rule.family_auto_shaketree"
                            },
                            {
                                "key": "shark.rule.family_auto_sign",
                                "def": false,
                                "desc": "shark.rule.family_auto_sign"
                            },
                            {
                                "key": "shark.rule.family_auto_task",
                                "def": false,
                                "desc": "shark.rule.family_auto_task"
                            },
                            {
                                "key": "shark.rule.family_enable",
                                "def": false,
                                "desc": "shark.rule.family_enable"
                            },
                            {
                                "key": "shark.rule.family_exchange_items",
                                "def": false,
                                "desc": "shark.rule.family_exchange_items"
                            },
                            {
                                "key": "shark.rule.family_exchange_itemsforxb",
                                "def": false,
                                "desc": "shark.rule.family_exchange_itemsforxb"
                            },
                            {
                                "key": "shark.rule.family_sleep",
                                "def": false,
                                "desc": "shark.rule.family_sleep"
                            },
                            {
                                "key": "shark.rule.forbid_1level",
                                "def": false,
                                "desc": "shark.rule.forbid_1level"
                            },
                            {
                                "key": "shark.rule.forbid_1star",
                                "def": false,
                                "desc": "shark.rule.forbid_1star"
                            },
                            {
                                "key": "shark.rule.forbid_locked",
                                "def": false,
                                "desc": "shark.rule.forbid_locked"
                            },
                            {
                                "key": "shark.rule.forbid_same_quality",
                                "def": false,
                                "desc": "shark.rule.forbid_same_quality"
                            }
                        ]
                    }
                ]
            },
            {
                "id": "mod_4",
                "name": "竞技场",
                "features": [
                    {
                        "id": "feat_4",
                        "name": "竞技场",
                        "desc": "魔法池[婷婷]@2.2.0 — 竞技场 自动化模块",
                        "canonical": true,
                        "merged": [],
                        "keys": [
                            {
                                "key": "shark.rule.jingjin_enable",
                                "def": false,
                                "desc": "shark.rule.jingjin_enable"
                            },
                            {
                                "key": "shark.rule.jingjin_jjexc",
                                "def": false,
                                "desc": "shark.rule.jingjin_jjexc"
                            },
                            {
                                "key": "shark.rule.jingjin_qy",
                                "def": false,
                                "desc": "shark.rule.jingjin_qy"
                            },
                            {
                                "key": "shark.rule.jingjin_qyexc",
                                "def": false,
                                "desc": "shark.rule.jingjin_qyexc"
                            },
                            {
                                "key": "shark.rule.jingjin_sleep",
                                "def": 60,
                                "desc": "shark.rule.jingjin_sleep"
                            },
                            {
                                "key": "shark.rule.jjc_SleepTime",
                                "def": false,
                                "desc": "shark.rule.jjc_SleepTime"
                            },
                            {
                                "key": "shark.rule.jjc_StartTime",
                                "def": false,
                                "desc": "shark.rule.jjc_StartTime"
                            },
                            {
                                "key": "shark.rule.jjc_auto_get_daily_gift",
                                "def": false,
                                "desc": "shark.rule.jjc_auto_get_daily_gift"
                            },
                            {
                                "key": "shark.rule.jjc_auto_get_monthly_gift",
                                "def": false,
                                "desc": "shark.rule.jjc_auto_get_monthly_gift"
                            },
                            {
                                "key": "shark.rule.jjc_backup_heroList",
                                "def": false,
                                "desc": "shark.rule.jjc_backup_heroList"
                            },
                            {
                                "key": "shark.rule.jjc_choice",
                                "def": false,
                                "desc": "shark.rule.jjc_choice"
                            },
                            {
                                "key": "shark.rule.jjc_diamond_max",
                                "def": 100,
                                "desc": "shark.rule.jjc_diamond_max"
                            },
                            {
                                "key": "shark.rule.jjc_diamond_refresh",
                                "def": false,
                                "desc": "shark.rule.jjc_diamond_refresh"
                            },
                            {
                                "key": "shark.rule.jjc_dont_run_thursday",
                                "def": false,
                                "desc": "shark.rule.jjc_dont_run_thursday"
                            },
                            {
                                "key": "shark.rule.jjc_enable",
                                "def": false,
                                "desc": "shark.rule.jjc_enable"
                            },
                            {
                                "key": "shark.rule.jjc_free_refresh",
                                "def": false,
                                "desc": "shark.rule.jjc_free_refresh"
                            },
                            {
                                "key": "shark.rule.jjc_heroList",
                                "def": false,
                                "desc": "shark.rule.jjc_heroList"
                            },
                            {
                                "key": "shark.rule.jjc_opponent_power",
                                "def": false,
                                "desc": "shark.rule.jjc_opponent_power"
                            },
                            {
                                "key": "shark.rule.jjc_yanling",
                                "def": "101",
                                "desc": "shark.rule.jjc_yanling"
                            },
                            {
                                "key": "shark.rule.jzz_auto_blood_type",
                                "def": false,
                                "desc": "shark.rule.jzz_auto_blood_type"
                            },
                            {
                                "key": "shark.rule.jzz_auto_get",
                                "def": false,
                                "desc": "shark.rule.jzz_auto_get"
                            },
                            {
                                "key": "shark.rule.jzz_choice",
                                "def": false,
                                "desc": "shark.rule.jzz_choice"
                            },
                            {
                                "key": "shark.rule.jzz_enable",
                                "def": false,
                                "desc": "shark.rule.jzz_enable"
                            },
                            {
                                "key": "shark.rule.jzz_heroList",
                                "def": false,
                                "desc": "shark.rule.jzz_heroList"
                            },
                            {
                                "key": "shark.rule.jzz_print_not_join",
                                "def": false,
                                "desc": "shark.rule.jzz_print_not_join"
                            },
                            {
                                "key": "shark.rule.jzz_refill_potion",
                                "def": false,
                                "desc": "shark.rule.jzz_refill_potion"
                            },
                            {
                                "key": "shark.rule.jzz_showPreview",
                                "def": false,
                                "desc": "shark.rule.jzz_showPreview"
                            },
                            {
                                "key": "shark.rule.jzz_use_order",
                                "def": false,
                                "desc": "shark.rule.jzz_use_order"
                            }
                        ]
                    }
                ]
            },
            {
                "id": "mod_5",
                "name": "远征",
                "features": [
                    {
                        "id": "feat_5",
                        "name": "远征",
                        "desc": "魔法池[婷婷]@2.2.0 — 远征 自动化模块",
                        "canonical": true,
                        "merged": [],
                        "keys": [
                            {
                                "key": "shark.rule.jzz_use_potion",
                                "def": false,
                                "desc": "shark.rule.jzz_use_potion"
                            },
                            {
                                "key": "shark.rule.jzz_use_yj",
                                "def": "0",
                                "desc": "shark.rule.jzz_use_yj"
                            },
                            {
                                "key": "shark.rule.jzz_yanling",
                                "def": "101",
                                "desc": "shark.rule.jzz_yanling"
                            },
                            {
                                "key": "shark.rule.jzz_yjstr",
                                "def": "",
                                "desc": "shark.rule.jzz_yjstr"
                            },
                            {
                                "key": "shark.rule.license",
                                "def": false,
                                "desc": "shark.rule.license"
                            },
                            {
                                "key": "shark.rule.myzb_auto_get",
                                "def": false,
                                "desc": "shark.rule.myzb_auto_get"
                            },
                            {
                                "key": "shark.rule.myzb_auto_sign",
                                "def": false,
                                "desc": "shark.rule.myzb_auto_sign"
                            },
                            {
                                "key": "shark.rule.myzb_auto_up",
                                "def": false,
                                "desc": "shark.rule.myzb_auto_up"
                            },
                            {
                                "key": "shark.rule.myzb_choice",
                                "def": false,
                                "desc": "shark.rule.myzb_choice"
                            },
                            {
                                "key": "shark.rule.myzb_enable",
                                "def": false,
                                "desc": "shark.rule.myzb_enable"
                            },
                            {
                                "key": "shark.rule.myzb_heroList",
                                "def": false,
                                "desc": "shark.rule.myzb_heroList"
                            },
                            {
                                "key": "shark.rule.myzb_qmbz_exc",
                                "def": false,
                                "desc": "shark.rule.myzb_qmbz_exc"
                            },
                            {
                                "key": "shark.rule.myzb_showPreview",
                                "def": false,
                                "desc": "shark.rule.myzb_showPreview"
                            },
                            {
                                "key": "shark.rule.myzb_sleep_set",
                                "def": false,
                                "desc": "shark.rule.myzb_sleep_set"
                            },
                            {
                                "key": "shark.rule.myzb_xgmg_exc",
                                "def": false,
                                "desc": "shark.rule.myzb_xgmg_exc"
                            },
                            {
                                "key": "shark.rule.myzb_yanling",
                                "def": "101",
                                "desc": "shark.rule.myzb_yanling"
                            },
                            {
                                "key": "shark.rule.myzb_zxtc_exc",
                                "def": false,
                                "desc": "shark.rule.myzb_zxtc_exc"
                            },
                            {
                                "key": "shark.rule.other_auto_7day_gift",
                                "def": false,
                                "desc": "shark.rule.other_auto_7day_gift"
                            },
                            {
                                "key": "shark.rule.other_auto_daily_gift",
                                "def": false,
                                "desc": "shark.rule.other_auto_daily_gift"
                            },
                            {
                                "key": "shark.rule.other_auto_daily_task",
                                "def": false,
                                "desc": "shark.rule.other_auto_daily_task"
                            },
                            {
                                "key": "shark.rule.other_auto_fsqy_gift",
                                "def": false,
                                "desc": "shark.rule.other_auto_fsqy_gift"
                            },
                            {
                                "key": "shark.rule.other_auto_get_1000_guard",
                                "def": false,
                                "desc": "shark.rule.other_auto_get_1000_guard"
                            },
                            {
                                "key": "shark.rule.other_auto_get_crystal",
                                "def": false,
                                "desc": "shark.rule.other_auto_get_crystal"
                            },
                            {
                                "key": "shark.rule.other_auto_get_daily_limitation",
                                "def": false,
                                "desc": "shark.rule.other_auto_get_daily_limitation"
                            },
                            {
                                "key": "shark.rule.other_auto_get_week1_gift",
                                "def": false,
                                "desc": "shark.rule.other_auto_get_week1_gift"
                            },
                            {
                                "key": "shark.rule.other_auto_get_week2_gift",
                                "def": false,
                                "desc": "shark.rule.other_auto_get_week2_gift"
                            },
                            {
                                "key": "shark.rule.other_auto_get_xyseed",
                                "def": false,
                                "desc": "shark.rule.other_auto_get_xyseed"
                            },
                            {
                                "key": "shark.rule.other_auto_open_random_gift",
                                "def": false,
                                "desc": "shark.rule.other_auto_open_random_gift"
                            }
                        ]
                    }
                ]
            },
            {
                "id": "mod_6",
                "name": "试炼塔",
                "features": [
                    {
                        "id": "feat_6",
                        "name": "试炼塔",
                        "desc": "魔法池[婷婷]@2.2.0 — 试炼塔 自动化模块",
                        "canonical": true,
                        "merged": [],
                        "keys": [
                            {
                                "key": "shark.rule.other_auto_refresh_crystal",
                                "def": false,
                                "desc": "shark.rule.other_auto_refresh_crystal"
                            },
                            {
                                "key": "shark.rule.other_auto_star_gift",
                                "def": false,
                                "desc": "shark.rule.other_auto_star_gift"
                            },
                            {
                                "key": "shark.rule.other_enable",
                                "def": false,
                                "desc": "shark.rule.other_enable"
                            },
                            {
                                "key": "shark.rule.other_sleep",
                                "def": false,
                                "desc": "shark.rule.other_sleep"
                            },
                            {
                                "key": "shark.rule.plant_add_gaoji_cnt",
                                "def": false,
                                "desc": "shark.rule.plant_add_gaoji_cnt"
                            },
                            {
                                "key": "shark.rule.plant_auto_harvest",
                                "def": false,
                                "desc": "shark.rule.plant_auto_harvest"
                            },
                            {
                                "key": "shark.rule.plant_auto_useLy",
                                "def": false,
                                "desc": "shark.rule.plant_auto_useLy"
                            },
                            {
                                "key": "shark.rule.plant_auto_useLy_time",
                                "def": false,
                                "desc": "shark.rule.plant_auto_useLy_time"
                            },
                            {
                                "key": "shark.rule.plant_auto_useLy_type",
                                "def": false,
                                "desc": "shark.rule.plant_auto_useLy_type"
                            },
                            {
                                "key": "shark.rule.plant_destiny",
                                "def": false,
                                "desc": "shark.rule.plant_destiny"
                            },
                            {
                                "key": "shark.rule.plant_destiny_count",
                                "def": false,
                                "desc": "shark.rule.plant_destiny_count"
                            },
                            {
                                "key": "shark.rule.plant_enable",
                                "def": false,
                                "desc": "shark.rule.plant_enable"
                            },
                            {
                                "key": "shark.rule.plant_exp",
                                "def": false,
                                "desc": "shark.rule.plant_exp"
                            },
                            {
                                "key": "shark.rule.plant_exp_buy",
                                "def": false,
                                "desc": "shark.rule.plant_exp_buy"
                            },
                            {
                                "key": "shark.rule.plant_exp_count",
                                "def": false,
                                "desc": "shark.rule.plant_exp_count"
                            },
                            {
                                "key": "shark.rule.plant_forbidSeed",
                                "def": false,
                                "desc": "shark.rule.plant_forbidSeed"
                            },
                            {
                                "key": "shark.rule.plant_mode",
                                "def": false,
                                "desc": "shark.rule.plant_mode"
                            },
                            {
                                "key": "shark.rule.plant_physical",
                                "def": false,
                                "desc": "shark.rule.plant_physical"
                            },
                            {
                                "key": "shark.rule.plant_physical_buy",
                                "def": false,
                                "desc": "shark.rule.plant_physical_buy"
                            },
                            {
                                "key": "shark.rule.plant_physical_count",
                                "def": false,
                                "desc": "shark.rule.plant_physical_count"
                            },
                            {
                                "key": "shark.rule.plant_refine",
                                "def": false,
                                "desc": "shark.rule.plant_refine"
                            },
                            {
                                "key": "shark.rule.plant_refine_buy",
                                "def": false,
                                "desc": "shark.rule.plant_refine_buy"
                            },
                            {
                                "key": "shark.rule.plant_refine_count",
                                "def": false,
                                "desc": "shark.rule.plant_refine_count"
                            },
                            {
                                "key": "shark.rule.plant_speed",
                                "def": false,
                                "desc": "shark.rule.plant_speed"
                            },
                            {
                                "key": "shark.rule.plant_speed_count",
                                "def": false,
                                "desc": "shark.rule.plant_speed_count"
                            },
                            {
                                "key": "shark.rule.plant_stop_buy",
                                "def": false,
                                "desc": "shark.rule.plant_stop_buy"
                            },
                            {
                                "key": "shark.rule.plant_xuanyuan",
                                "def": false,
                                "desc": "shark.rule.plant_xuanyuan"
                            },
                            {
                                "key": "shark.rule.plant_xuanyuan_count",
                                "def": false,
                                "desc": "shark.rule.plant_xuanyuan_count"
                            }
                        ]
                    }
                ]
            },
            {
                "id": "mod_7",
                "name": "通天塔",
                "features": [
                    {
                        "id": "feat_7",
                        "name": "通天塔",
                        "desc": "魔法池[婷婷]@2.2.0 — 通天塔 自动化模块",
                        "canonical": true,
                        "merged": [],
                        "keys": [
                            {
                                "key": "shark.rule.plant_xuanyuan_plant",
                                "def": false,
                                "desc": "shark.rule.plant_xuanyuan_plant"
                            },
                            {
                                "key": "shark.rule.plant_xuanyuan_plant1",
                                "def": false,
                                "desc": "shark.rule.plant_xuanyuan_plant1"
                            },
                            {
                                "key": "shark.rule.plant_xuanyuan_plant2",
                                "def": false,
                                "desc": "shark.rule.plant_xuanyuan_plant2"
                            },
                            {
                                "key": "shark.rule.reserve_days",
                                "def": 6,
                                "desc": "shark.rule.reserve_days"
                            },
                            {
                                "key": "shark.rule.setindex",
                                "def": false,
                                "desc": "shark.rule.setindex"
                            },
                            {
                                "key": "shark.rule.setorder",
                                "def": false,
                                "desc": "shark.rule.setorder"
                            },
                            {
                                "key": "shark.rule.shdj_auto_draw1",
                                "def": false,
                                "desc": "shark.rule.shdj_auto_draw1"
                            },
                            {
                                "key": "shark.rule.shdj_auto_draw5",
                                "def": false,
                                "desc": "shark.rule.shdj_auto_draw5"
                            },
                            {
                                "key": "shark.rule.shdj_auto_exc",
                                "def": false,
                                "desc": "shark.rule.shdj_auto_exc"
                            },
                            {
                                "key": "shark.rule.shdj_enable",
                                "def": false,
                                "desc": "shark.rule.shdj_enable"
                            },
                            {
                                "key": "shark.rule.shdj_exc",
                                "def": false,
                                "desc": "shark.rule.shdj_exc"
                            },
                            {
                                "key": "shark.rule.shdj_excTime",
                                "def": false,
                                "desc": "shark.rule.shdj_excTime"
                            },
                            {
                                "key": "shark.rule.shdj_sleep",
                                "def": false,
                                "desc": "shark.rule.shdj_sleep"
                            },
                            {
                                "key": "shark.rule.slt_arivelevel_set",
                                "def": false,
                                "desc": "shark.rule.slt_arivelevel_set"
                            },
                            {
                                "key": "shark.rule.slt_choice",
                                "def": false,
                                "desc": "shark.rule.slt_choice"
                            },
                            {
                                "key": "shark.rule.slt_enable",
                                "def": false,
                                "desc": "shark.rule.slt_enable"
                            },
                            {
                                "key": "shark.rule.slt_firstBuff",
                                "def": false,
                                "desc": "shark.rule.slt_firstBuff"
                            },
                            {
                                "key": "shark.rule.slt_firstGroup",
                                "def": false,
                                "desc": "shark.rule.slt_firstGroup"
                            },
                            {
                                "key": "shark.rule.slt_hardlevel_set",
                                "def": false,
                                "desc": "shark.rule.slt_hardlevel_set"
                            },
                            {
                                "key": "shark.rule.slt_heroList",
                                "def": false,
                                "desc": "shark.rule.slt_heroList"
                            },
                            {
                                "key": "shark.rule.slt_heroList12",
                                "def": false,
                                "desc": "shark.rule.slt_heroList12"
                            },
                            {
                                "key": "shark.rule.slt_heroList15",
                                "def": false,
                                "desc": "shark.rule.slt_heroList15"
                            },
                            {
                                "key": "shark.rule.slt_heroList18",
                                "def": false,
                                "desc": "shark.rule.slt_heroList18"
                            },
                            {
                                "key": "shark.rule.slt_heroblood_add",
                                "def": false,
                                "desc": "shark.rule.slt_heroblood_add"
                            },
                            {
                                "key": "shark.rule.slt_losswin_set",
                                "def": false,
                                "desc": "shark.rule.slt_losswin_set"
                            },
                            {
                                "key": "shark.rule.slt_showPreview",
                                "def": false,
                                "desc": "shark.rule.slt_showPreview"
                            },
                            {
                                "key": "shark.rule.slt_skip_time",
                                "def": true,
                                "desc": "shark.rule.slt_skip_time"
                            },
                            {
                                "key": "shark.rule.slt_sleep_set",
                                "def": false,
                                "desc": "shark.rule.slt_sleep_set"
                            }
                        ]
                    }
                ]
            },
            {
                "id": "mod_8",
                "name": "家族战",
                "features": [
                    {
                        "id": "feat_8",
                        "name": "家族战",
                        "desc": "魔法池[婷婷]@2.2.0 — 家族战 自动化模块",
                        "canonical": true,
                        "merged": [],
                        "keys": [
                            {
                                "key": "shark.rule.slt_yanling",
                                "def": "101",
                                "desc": "shark.rule.slt_yanling"
                            },
                            {
                                "key": "shark.rule.szlb_complete_task",
                                "def": false,
                                "desc": "shark.rule.szlb_complete_task"
                            },
                            {
                                "key": "shark.rule.szlb_enable",
                                "def": false,
                                "desc": "shark.rule.szlb_enable"
                            },
                            {
                                "key": "shark.rule.time_interval",
                                "def": false,
                                "desc": "shark.rule.time_interval"
                            },
                            {
                                "key": "shark.rule.tsmj_auto_daily_gift1",
                                "def": false,
                                "desc": "shark.rule.tsmj_auto_daily_gift1"
                            },
                            {
                                "key": "shark.rule.tsmj_auto_daily_gift2",
                                "def": false,
                                "desc": "shark.rule.tsmj_auto_daily_gift2"
                            },
                            {
                                "key": "shark.rule.tsmj_auto_daily_reward1",
                                "def": false,
                                "desc": "shark.rule.tsmj_auto_daily_reward1"
                            },
                            {
                                "key": "shark.rule.tsmj_auto_daily_reward2",
                                "def": false,
                                "desc": "shark.rule.tsmj_auto_daily_reward2"
                            },
                            {
                                "key": "shark.rule.tsmj_choice",
                                "def": "1",
                                "desc": "shark.rule.tsmj_choice"
                            },
                            {
                                "key": "shark.rule.tsmj_enable",
                                "def": false,
                                "desc": "shark.rule.tsmj_enable"
                            },
                            {
                                "key": "shark.rule.tsmj_heroList",
                                "def": "",
                                "desc": "shark.rule.tsmj_heroList"
                            },
                            {
                                "key": "shark.rule.tsmj_sleep",
                                "def": 60,
                                "desc": "shark.rule.tsmj_sleep"
                            },
                            {
                                "key": "shark.rule.tsmj_yanling",
                                "def": "",
                                "desc": "shark.rule.tsmj_yanling"
                            },
                            {
                                "key": "shark.rule.tt_auto_buy_crystal",
                                "def": false,
                                "desc": "shark.rule.tt_auto_buy_crystal"
                            },
                            {
                                "key": "shark.rule.tt_choice",
                                "def": false,
                                "desc": "shark.rule.tt_choice"
                            },
                            {
                                "key": "shark.rule.tt_downblood",
                                "def": false,
                                "desc": "shark.rule.tt_downblood"
                            },
                            {
                                "key": "shark.rule.tt_downway",
                                "def": false,
                                "desc": "shark.rule.tt_downway"
                            },
                            {
                                "key": "shark.rule.tt_enable",
                                "def": false,
                                "desc": "shark.rule.tt_enable"
                            },
                            {
                                "key": "shark.rule.tt_heroList",
                                "def": false,
                                "desc": "shark.rule.tt_heroList"
                            },
                            {
                                "key": "shark.rule.tt_limit",
                                "def": false,
                                "desc": "shark.rule.tt_limit"
                            },
                            {
                                "key": "shark.rule.tt_minphy",
                                "def": false,
                                "desc": "shark.rule.tt_minphy"
                            },
                            {
                                "key": "shark.rule.tt_sleep",
                                "def": false,
                                "desc": "shark.rule.tt_sleep"
                            },
                            {
                                "key": "shark.rule.tt_upway",
                                "def": false,
                                "desc": "shark.rule.tt_upway"
                            },
                            {
                                "key": "shark.rule.tt_yanling",
                                "def": "101",
                                "desc": "shark.rule.tt_yanling"
                            },
                            {
                                "key": "shark.rule.ttt_showPreview",
                                "def": false,
                                "desc": "shark.rule.ttt_showPreview"
                            },
                            {
                                "key": "shark.rule.tx_szlb_pool",
                                "def": false,
                                "desc": "shark.rule.tx_szlb_pool"
                            },
                            {
                                "key": "shark.rule.txlb_cj",
                                "def": false,
                                "desc": "shark.rule.txlb_cj"
                            },
                            {
                                "key": "shark.rule.xbg_chouNum",
                                "def": false,
                                "desc": "shark.rule.xbg_chouNum"
                            }
                        ]
                    }
                ]
            },
            {
                "id": "mod_9",
                "name": "诛仙阵",
                "features": [
                    {
                        "id": "feat_9",
                        "name": "诛仙阵",
                        "desc": "魔法池[婷婷]@2.2.0 — 诛仙阵 自动化模块",
                        "canonical": true,
                        "merged": [],
                        "keys": [
                            {
                                "key": "shark.rule.xbg_enable",
                                "def": false,
                                "desc": "shark.rule.xbg_enable"
                            },
                            {
                                "key": "shark.rule.xbg_resetNum",
                                "def": false,
                                "desc": "shark.rule.xbg_resetNum"
                            },
                            {
                                "key": "shark.rule.xbg_sleep",
                                "def": false,
                                "desc": "shark.rule.xbg_sleep"
                            },
                            {
                                "key": "shark.rule.xfmz_auto_buy_gift",
                                "def": false,
                                "desc": "shark.rule.xfmz_auto_buy_gift"
                            },
                            {
                                "key": "shark.rule.xfmz_auto_draw",
                                "def": false,
                                "desc": "shark.rule.xfmz_auto_draw"
                            },
                            {
                                "key": "shark.rule.xfmz_auto_draw_reward",
                                "def": false,
                                "desc": "shark.rule.xfmz_auto_draw_reward"
                            },
                            {
                                "key": "shark.rule.xfmz_auto_free_gift",
                                "def": false,
                                "desc": "shark.rule.xfmz_auto_free_gift"
                            },
                            {
                                "key": "shark.rule.xfmz_auto_reward",
                                "def": false,
                                "desc": "shark.rule.xfmz_auto_reward"
                            },
                            {
                                "key": "shark.rule.xfmz_buyType",
                                "def": false,
                                "desc": "shark.rule.xfmz_buyType"
                            },
                            {
                                "key": "shark.rule.xfmz_enable",
                                "def": false,
                                "desc": "shark.rule.xfmz_enable"
                            },
                            {
                                "key": "shark.rule.xfmz_sleep",
                                "def": false,
                                "desc": "shark.rule.xfmz_sleep"
                            },
                            {
                                "key": "shark.rule.xzlb_cj",
                                "def": false,
                                "desc": "shark.rule.xzlb_cj"
                            },
                            {
                                "key": "shark.rule.xzlb_lingcui_choice",
                                "def": false,
                                "desc": "shark.rule.xzlb_lingcui_choice"
                            },
                            {
                                "key": "shark.rule.yyld_begin",
                                "def": false,
                                "desc": "shark.rule.yyld_begin"
                            },
                            {
                                "key": "shark.rule.yyld_enable",
                                "def": false,
                                "desc": "shark.rule.yyld_enable"
                            },
                            {
                                "key": "shark.rule.yyld_fertilizer",
                                "def": false,
                                "desc": "shark.rule.yyld_fertilizer"
                            },
                            {
                                "key": "shark.rule.yyld_invite_auto",
                                "def": false,
                                "desc": "shark.rule.yyld_invite_auto"
                            },
                            {
                                "key": "shark.rule.yyld_jump_auto",
                                "def": false,
                                "desc": "shark.rule.yyld_jump_auto"
                            },
                            {
                                "key": "shark.rule.yyld_jump_end",
                                "def": false,
                                "desc": "shark.rule.yyld_jump_end"
                            },
                            {
                                "key": "shark.rule.yyld_land",
                                "def": false,
                                "desc": "shark.rule.yyld_land"
                            },
                            {
                                "key": "shark.rule.yyld_rank_gift",
                                "def": false,
                                "desc": "shark.rule.yyld_rank_gift"
                            },
                            {
                                "key": "shark.rule.yyld_receive_auto",
                                "def": false,
                                "desc": "shark.rule.yyld_receive_auto"
                            },
                            {
                                "key": "shark.rule.yyld_shifei",
                                "def": false,
                                "desc": "shark.rule.yyld_shifei"
                            },
                            {
                                "key": "shark.rule.yyld_sleep",
                                "def": false,
                                "desc": "shark.rule.yyld_sleep"
                            },
                            {
                                "key": "shark.rule.yyld_usecrop",
                                "def": false,
                                "desc": "shark.rule.yyld_usecrop"
                            },
                            {
                                "key": "shark.rule.yyld_xiaotan",
                                "def": false,
                                "desc": "shark.rule.yyld_xiaotan"
                            },
                            {
                                "key": "shark.rule.yz_auto_team",
                                "def": true,
                                "desc": "shark.rule.yz_auto_team"
                            },
                            {
                                "key": "shark.rule.yz_backup_heroList",
                                "def": false,
                                "desc": "shark.rule.yz_backup_heroList"
                            }
                        ]
                    }
                ]
            },
            {
                "id": "mod_10",
                "name": "牧野",
                "features": [
                    {
                        "id": "feat_10",
                        "name": "牧野",
                        "desc": "魔法池[婷婷]@2.2.0 — 牧野 自动化模块",
                        "canonical": true,
                        "merged": [],
                        "keys": [
                            {
                                "key": "shark.rule.yz_choice",
                                "def": false,
                                "desc": "shark.rule.yz_choice"
                            },
                            {
                                "key": "shark.rule.yz_enable",
                                "def": false,
                                "desc": "shark.rule.yz_enable"
                            },
                            {
                                "key": "shark.rule.yz_heroList",
                                "def": false,
                                "desc": "shark.rule.yz_heroList"
                            },
                            {
                                "key": "shark.rule.yz_level",
                                "def": 36,
                                "desc": "shark.rule.yz_level"
                            },
                            {
                                "key": "shark.rule.yz_level_config",
                                "def": 0,
                                "desc": "shark.rule.yz_level_config"
                            },
                            {
                                "key": "shark.rule.yz_other_check",
                                "def": false,
                                "desc": "shark.rule.yz_other_check"
                            },
                            {
                                "key": "shark.rule.yz_other_force",
                                "def": false,
                                "desc": "shark.rule.yz_other_force"
                            },
                            {
                                "key": "shark.rule.yz_self_check",
                                "def": false,
                                "desc": "shark.rule.yz_self_check"
                            },
                            {
                                "key": "shark.rule.yz_self_force",
                                "def": false,
                                "desc": "shark.rule.yz_self_force"
                            },
                            {
                                "key": "shark.rule.yz_self_space",
                                "def": false,
                                "desc": "shark.rule.yz_self_space"
                            },
                            {
                                "key": "shark.rule.yz_show_qq",
                                "def": false,
                                "desc": "shark.rule.yz_show_qq"
                            },
                            {
                                "key": "shark.rule.yz_sleep",
                                "def": false,
                                "desc": "shark.rule.yz_sleep"
                            },
                            {
                                "key": "shark.rule.zxz_autoAttack",
                                "def": false,
                                "desc": "shark.rule.zxz_autoAttack"
                            },
                            {
                                "key": "shark.rule.zxz_auto_blood_type",
                                "def": false,
                                "desc": "shark.rule.zxz_auto_blood_type"
                            },
                            {
                                "key": "shark.rule.zxz_auto_get",
                                "def": false,
                                "desc": "shark.rule.zxz_auto_get"
                            },
                            {
                                "key": "shark.rule.zxz_choice",
                                "def": false,
                                "desc": "shark.rule.zxz_choice"
                            },
                            {
                                "key": "shark.rule.zxz_concurrency",
                                "def": false,
                                "desc": "shark.rule.zxz_concurrency"
                            },
                            {
                                "key": "shark.rule.zxz_defaultOrder",
                                "def": false,
                                "desc": "shark.rule.zxz_defaultOrder"
                            },
                            {
                                "key": "shark.rule.zxz_down",
                                "def": false,
                                "desc": "shark.rule.zxz_down"
                            },
                            {
                                "key": "shark.rule.zxz_enable",
                                "def": false,
                                "desc": "shark.rule.zxz_enable"
                            },
                            {
                                "key": "shark.rule.zxz_enable_wait",
                                "def": false,
                                "desc": "shark.rule.zxz_enable_wait"
                            },
                            {
                                "key": "shark.rule.zxz_equip_mode",
                                "def": false,
                                "desc": "shark.rule.zxz_equip_mode"
                            },
                            {
                                "key": "shark.rule.zxz_heroList1",
                                "def": false,
                                "desc": "shark.rule.zxz_heroList1"
                            },
                            {
                                "key": "shark.rule.zxz_heroList2",
                                "def": false,
                                "desc": "shark.rule.zxz_heroList2"
                            },
                            {
                                "key": "shark.rule.zxz_heroList3",
                                "def": false,
                                "desc": "shark.rule.zxz_heroList3"
                            },
                            {
                                "key": "shark.rule.zxz_minHp",
                                "def": false,
                                "desc": "shark.rule.zxz_minHp"
                            },
                            {
                                "key": "shark.rule.zxz_noAttackTeam1",
                                "def": false,
                                "desc": "shark.rule.zxz_noAttackTeam1"
                            },
                            {
                                "key": "shark.rule.zxz_onlyEquip",
                                "def": false,
                                "desc": "shark.rule.zxz_onlyEquip"
                            }
                        ]
                    }
                ]
            },
            {
                "id": "mod_11",
                "name": "催更",
                "features": [
                    {
                        "id": "feat_11",
                        "name": "催更",
                        "desc": "魔法池[婷婷]@2.2.0 — 催更 自动化模块",
                        "canonical": true,
                        "merged": [],
                        "keys": [
                            {
                                "key": "shark.rule.zxz_qiyong",
                                "def": false,
                                "desc": "shark.rule.zxz_qiyong"
                            },
                            {
                                "key": "shark.rule.zxz_sleep",
                                "def": false,
                                "desc": "shark.rule.zxz_sleep"
                            },
                            {
                                "key": "shark.rule.zxz_yanling",
                                "def": "101",
                                "desc": "shark.rule.zxz_yanling"
                            },
                            {
                                "key": "shark.rule.zxz_zTime",
                                "def": false,
                                "desc": "shark.rule.zxz_zTime"
                            },
                            {
                                "key": "shark.rule.zzzl1_qq",
                                "def": false,
                                "desc": "shark.rule.zzzl1_qq"
                            },
                            {
                                "key": "shark.rule.zzzl2_qq",
                                "def": false,
                                "desc": "shark.rule.zzzl2_qq"
                            },
                            {
                                "key": "shark.rule.zzzl3_qq",
                                "def": false,
                                "desc": "shark.rule.zzzl3_qq"
                            },
                            {
                                "key": "shark.rule.zzzl4_qq",
                                "def": false,
                                "desc": "shark.rule.zzzl4_qq"
                            },
                            {
                                "key": "shark.rule.zzzl_enable",
                                "def": false,
                                "desc": "shark.rule.zzzl_enable"
                            },
                            {
                                "key": "shark.rule.zzzl_recv",
                                "def": false,
                                "desc": "shark.rule.zzzl_recv"
                            },
                            {
                                "key": "shark.rule.zzzl_send",
                                "def": false,
                                "desc": "shark.rule.zzzl_send"
                            },
                            {
                                "key": "shark.rule.zzzl_sleep",
                                "def": 60,
                                "desc": "shark.rule.zzzl_sleep"
                            },
                            {
                                "key": "shdj_activeTab",
                                "def": false,
                                "desc": "shdj_activeTab"
                            },
                            {
                                "key": "showImageDialog",
                                "def": false,
                                "desc": "showImageDialog"
                            },
                            {
                                "key": "slt_activeTab",
                                "def": false,
                                "desc": "slt_activeTab"
                            },
                            {
                                "key": "submenuDialogVisible",
                                "def": false,
                                "desc": "submenuDialogVisible"
                            },
                            {
                                "key": "tsmj_activeTab",
                                "def": false,
                                "desc": "tsmj_activeTab"
                            },
                            {
                                "key": "tt_activeTab",
                                "def": false,
                                "desc": "tt_activeTab"
                            },
                            {
                                "key": "xbg_activeTab",
                                "def": false,
                                "desc": "xbg_activeTab"
                            },
                            {
                                "key": "xfmz_activeTab",
                                "def": false,
                                "desc": "xfmz_activeTab"
                            },
                            {
                                "key": "yyld_activeTab",
                                "def": false,
                                "desc": "yyld_activeTab"
                            },
                            {
                                "key": "yyld_qqInput",
                                "def": false,
                                "desc": "QQ列表:"
                            },
                            {
                                "key": "zxz_activeTab",
                                "def": false,
                                "desc": "zxz_activeTab"
                            },
                            {
                                "key": "zzzl_activeTab",
                                "def": false,
                                "desc": "zzzl_activeTab"
                            }
                        ]
                    }
                ]
            }
        ],
        "dedupNotes": "魔法池全功能详细版（11页签/286配置），吸收「魔法池L[王叔]」与「魔法池种植[柠檬]」（已剥离非官方授权外连）"
    },
    {
        "id": "魔法池种植_柠檬_1_0_3",
        "plugin": "魔法池种植",
        "dir": "魔法池种植[柠檬]@1.0.3",
        "author": "柠檬",
        "version": "1.0.3",
        "domain": "farm",
        "description": "魔法池种植：支持播种优先级、土地分配、禁用列表、玄元自动/手动两种种植模式",
        "restart": "random",
        "order": 1,
        "spz": "魔法池种植[柠檬]@1.0.3.spz",
        "sha256": "c917597e641e43780a076b130014c3fc156152c0e7c8d0fe1e0a1e0b581fa0d4",
        "cgiEndpoints": [
            "{!nc}magicexchange",
            "{!nc}magicexchange?act=2010009",
            "{!nc}magicexchange?act=2309002",
            "{!nc}magicexchange?act=2309004",
            "{!nc}magicquery",
            "{!nc}magicquery?act=2309001",
            "{!nc}query?act=2250001"
        ],
        "defaultRule": {
            "harvest_delay_seconds": 0,
            "disabled_seeds": [],
            "xuanyuan_mode": 0,
            "xuanyuan_instant_harvest": true,
            "xuanyuan_require_green_tea": true,
            "green_tea_per_seed": 1,
            "auto_get_rewards": false,
            "xuanyuan_activity_start": "",
            "score_target": 0,
            "use_advanced_seed": false,
            "seed_from_task": true,
            "seed_from_vip": false,
            "seed_from_value_pack": false,
            "adv_seed_weekly": 10,
            "target_buffer": 1.1,
            "plan_week1": "",
            "plan_week2": "",
            "plan_week3": "",
            "plan_week4": "",
            "plan_score_target": "",
            "adv_seed_threshold": 21,
            "adv_seed_days": [],
            "skip_periods": 0,
            "period_seed_threshold": 0,
            "week_seed_threshold": 0,
            "planting_count_unlimited": true,
            "planting_priority": [],
            "exp_mid_count": 0,
            "exp_high_count": 0,
            "exp_super_count": 0,
            "stamina_mid_count": 0,
            "stamina_high_count": 0,
            "stamina_super_count": 0,
            "refine_mid_count": 0,
            "refine_high_count": 0,
            "speed_seed_count": 0,
            "destiny_seed_count": 0,
            "exp_normal_buy": false,
            "stamina_normal_buy": false,
            "refine_normal_buy": false,
            "land_alloc_exp_normal": 0,
            "land_alloc_stamina_normal": 0,
            "land_alloc_refine_normal": 0,
            "mature_remain_ratio": 0,
            "mature_specify_crop": []
        },
        "modules": [
            {
                "id": "mod_1",
                "name": "\"group-title\">各类种子数量",
                "features": [
                    {
                        "id": "feat_1",
                        "name": "\"group-title\">各类种子数量",
                        "desc": "魔法池种植：支持播种优先级、土地分配、禁用列表、玄元自动/手动两种种植模式 · 涉及 7 个官方 CGI 接口",
                        "canonical": false,
                        "merged": [],
                        "keys": [
                            {
                                "key": "harvest_delay_seconds",
                                "def": 0,
                                "desc": "================================================"
                            },
                            {
                                "key": "disabled_seeds",
                                "def": [],
                                "desc": "================================================"
                            },
                            {
                                "key": "xuanyuan_mode",
                                "def": 0,
                                "desc": "----- 3.1 通用（两种模式共用） -----"
                            },
                            {
                                "key": "xuanyuan_instant_harvest",
                                "def": true,
                                "desc": "要求有绿液才种"
                            },
                            {
                                "key": "xuanyuan_require_green_tea",
                                "def": true,
                                "desc": "每颗玄元消耗绿液数"
                            },
                            {
                                "key": "green_tea_per_seed",
                                "def": 1,
                                "desc": "自动领取玄元奖励"
                            },
                            {
                                "key": "auto_get_rewards",
                                "def": false,
                                "desc": "活动开始日期（YYYY-MM-DD，用于计算期数；留空则从接口读）"
                            },
                            {
                                "key": "xuanyuan_activity_start",
                                "def": "",
                                "desc": "----- 3.2 自动模式（mode=1） -----"
                            },
                            {
                                "key": "score_target",
                                "def": 0,
                                "desc": "使用高级玄元种子"
                            },
                            {
                                "key": "use_advanced_seed",
                                "def": false,
                                "desc": "每日种子来源估算"
                            },
                            {
                                "key": "seed_from_task",
                                "def": true,
                                "desc": "seed_from_task"
                            },
                            {
                                "key": "seed_from_vip",
                                "def": false,
                                "desc": "seed_from_vip"
                            },
                            {
                                "key": "seed_from_value_pack",
                                "def": false,
                                "desc": "每周活动高级种子数"
                            },
                            {
                                "key": "adv_seed_weekly",
                                "def": 10,
                                "desc": "达标余量系数（1.0=不留余量，1.1=留10%）"
                            },
                            {
                                "key": "target_buffer",
                                "def": 1.1,
                                "desc": "----- 3.3 手动模式（mode=2） -----"
                            },
                            {
                                "key": "plan_week1",
                                "def": "",
                                "desc": "plan_week1"
                            },
                            {
                                "key": "plan_week2",
                                "def": "",
                                "desc": "plan_week2"
                            },
                            {
                                "key": "plan_week3",
                                "def": "",
                                "desc": "plan_week3"
                            },
                            {
                                "key": "plan_week4",
                                "def": "",
                                "desc": "4 周积分目标（4 个数字，逗号分隔；空=默认 1000）"
                            },
                            {
                                "key": "plan_score_target",
                                "def": "",
                                "desc": "当天普通计划数 > 阈值时，补高级玄元"
                            },
                            {
                                "key": "adv_seed_threshold",
                                "def": 21,
                                "desc": "高级种子种植日（周一~周日，空=每天），值域 0-6"
                            },
                            {
                                "key": "adv_seed_days",
                                "def": [],
                                "desc": "隔期种植：0=每期都种 1=隔1期 2=隔2期"
                            },
                            {
                                "key": "skip_periods",
                                "def": 0,
                                "desc": "当期种子数 ≥ N 才启动（0=不限制）"
                            },
                            {
                                "key": "period_seed_threshold",
                                "def": 0,
                                "desc": "当周种子数 ≥ N 才启动（0=不限制）"
                            },
                            {
                                "key": "week_seed_threshold",
                                "def": 0,
                                "desc": "================================================"
                            },
                            {
                                "key": "planting_count_unlimited",
                                "def": true,
                                "desc": "播种优先级（去掉 5 项后剩余 10 项）"
                            },
                            {
                                "key": "planting_priority",
                                "def": [],
                                "desc": "传统数量模式下的各类上限（unlimited=true 时忽略）"
                            },
                            {
                                "key": "exp_mid_count",
                                "def": 0,
                                "desc": "exp_mid_count"
                            },
                            {
                                "key": "exp_high_count",
                                "def": 0,
                                "desc": "exp_high_count"
                            },
                            {
                                "key": "exp_super_count",
                                "def": 0,
                                "desc": "exp_super_count"
                            },
                            {
                                "key": "stamina_mid_count",
                                "def": 0,
                                "desc": "stamina_mid_count"
                            },
                            {
                                "key": "stamina_high_count",
                                "def": 0,
                                "desc": "stamina_high_count"
                            },
                            {
                                "key": "stamina_super_count",
                                "def": 0,
                                "desc": "stamina_super_count"
                            },
                            {
                                "key": "refine_mid_count",
                                "def": 0,
                                "desc": "refine_mid_count"
                            },
                            {
                                "key": "refine_high_count",
                                "def": 0,
                                "desc": "refine_high_count"
                            },
                            {
                                "key": "speed_seed_count",
                                "def": 0,
                                "desc": "speed_seed_count"
                            },
                            {
                                "key": "destiny_seed_count",
                                "def": 0,
                                "desc": "自动购买（保留原有逻辑）"
                            },
                            {
                                "key": "exp_normal_buy",
                                "def": false,
                                "desc": "exp_normal_buy"
                            },
                            {
                                "key": "stamina_normal_buy",
                                "def": false,
                                "desc": "stamina_normal_buy"
                            },
                            {
                                "key": "refine_normal_buy",
                                "def": false,
                                "desc": "================================================"
                            },
                            {
                                "key": "land_alloc_exp_normal",
                                "def": 0,
                                "desc": "用几块地种普通体力果实"
                            },
                            {
                                "key": "land_alloc_stamina_normal",
                                "def": 0,
                                "desc": "用几块地种普通洗练果实"
                            },
                            {
                                "key": "land_alloc_refine_normal",
                                "def": 0,
                                "desc": "================================================"
                            },
                            {
                                "key": "mature_remain_ratio",
                                "def": 0,
                                "desc": "秒熟指定作物（多选）"
                            },
                            {
                                "key": "mature_specify_crop",
                                "def": [],
                                "desc": "mature_specify_crop"
                            },
                            {
                                "key": "shark.rule.adv_seed_days",
                                "def": [],
                                "desc": "shark.rule.adv_seed_days"
                            },
                            {
                                "key": "shark.rule.adv_seed_threshold",
                                "def": 21,
                                "desc": "shark.rule.adv_seed_threshold"
                            },
                            {
                                "key": "shark.rule.adv_seed_weekly",
                                "def": 10,
                                "desc": "shark.rule.adv_seed_weekly"
                            },
                            {
                                "key": "shark.rule.auto_get_rewards",
                                "def": false,
                                "desc": "shark.rule.auto_get_rewards"
                            },
                            {
                                "key": "shark.rule.destiny_seed_count",
                                "def": 0,
                                "desc": "shark.rule.destiny_seed_count"
                            },
                            {
                                "key": "shark.rule.disabled_seeds",
                                "def": [],
                                "desc": "shark.rule.disabled_seeds"
                            },
                            {
                                "key": "shark.rule.exp_high_count",
                                "def": 0,
                                "desc": "shark.rule.exp_high_count"
                            },
                            {
                                "key": "shark.rule.exp_mid_count",
                                "def": 0,
                                "desc": "shark.rule.exp_mid_count"
                            },
                            {
                                "key": "shark.rule.exp_normal_buy",
                                "def": false,
                                "desc": "shark.rule.exp_normal_buy"
                            },
                            {
                                "key": "shark.rule.exp_super_count",
                                "def": 0,
                                "desc": "shark.rule.exp_super_count"
                            },
                            {
                                "key": "shark.rule.harvest_delay_seconds",
                                "def": 0,
                                "desc": "shark.rule.harvest_delay_seconds"
                            },
                            {
                                "key": "shark.rule.land_alloc_exp_normal",
                                "def": 0,
                                "desc": "shark.rule.land_alloc_exp_normal"
                            },
                            {
                                "key": "shark.rule.land_alloc_refine_normal",
                                "def": 0,
                                "desc": "shark.rule.land_alloc_refine_normal"
                            },
                            {
                                "key": "shark.rule.land_alloc_stamina_normal",
                                "def": 0,
                                "desc": "shark.rule.land_alloc_stamina_normal"
                            },
                            {
                                "key": "shark.rule.mature_remain_ratio",
                                "def": 0,
                                "desc": "shark.rule.mature_remain_ratio"
                            },
                            {
                                "key": "shark.rule.mature_specify_crop",
                                "def": [],
                                "desc": "shark.rule.mature_specify_crop"
                            },
                            {
                                "key": "shark.rule.period_seed_threshold",
                                "def": 0,
                                "desc": "shark.rule.period_seed_threshold"
                            },
                            {
                                "key": "shark.rule.plan_score_target",
                                "def": "",
                                "desc": "shark.rule.plan_score_target"
                            },
                            {
                                "key": "shark.rule.plan_week1",
                                "def": "",
                                "desc": "shark.rule.plan_week1"
                            },
                            {
                                "key": "shark.rule.plan_week2",
                                "def": "",
                                "desc": "shark.rule.plan_week2"
                            },
                            {
                                "key": "shark.rule.plan_week3",
                                "def": "",
                                "desc": "shark.rule.plan_week3"
                            },
                            {
                                "key": "shark.rule.plan_week4",
                                "def": "",
                                "desc": "shark.rule.plan_week4"
                            },
                            {
                                "key": "shark.rule.planting_count_unlimited",
                                "def": true,
                                "desc": "shark.rule.planting_count_unlimited"
                            },
                            {
                                "key": "shark.rule.planting_priority",
                                "def": [],
                                "desc": "shark.rule.planting_priority"
                            },
                            {
                                "key": "shark.rule.refine_high_count",
                                "def": 0,
                                "desc": "shark.rule.refine_high_count"
                            },
                            {
                                "key": "shark.rule.refine_mid_count",
                                "def": 0,
                                "desc": "shark.rule.refine_mid_count"
                            },
                            {
                                "key": "shark.rule.refine_normal_buy",
                                "def": false,
                                "desc": "shark.rule.refine_normal_buy"
                            },
                            {
                                "key": "shark.rule.score_target",
                                "def": 0,
                                "desc": "shark.rule.score_target"
                            },
                            {
                                "key": "shark.rule.seed_from_task",
                                "def": true,
                                "desc": "shark.rule.seed_from_task"
                            },
                            {
                                "key": "shark.rule.seed_from_value_pack",
                                "def": false,
                                "desc": "shark.rule.seed_from_value_pack"
                            },
                            {
                                "key": "shark.rule.seed_from_vip",
                                "def": false,
                                "desc": "shark.rule.seed_from_vip"
                            },
                            {
                                "key": "shark.rule.skip_periods",
                                "def": 0,
                                "desc": "shark.rule.skip_periods"
                            },
                            {
                                "key": "shark.rule.speed_seed_count",
                                "def": 0,
                                "desc": "shark.rule.speed_seed_count"
                            },
                            {
                                "key": "shark.rule.stamina_high_count",
                                "def": 0,
                                "desc": "shark.rule.stamina_high_count"
                            },
                            {
                                "key": "shark.rule.stamina_mid_count",
                                "def": 0,
                                "desc": "shark.rule.stamina_mid_count"
                            },
                            {
                                "key": "shark.rule.stamina_normal_buy",
                                "def": false,
                                "desc": "shark.rule.stamina_normal_buy"
                            },
                            {
                                "key": "shark.rule.stamina_super_count",
                                "def": 0,
                                "desc": "shark.rule.stamina_super_count"
                            },
                            {
                                "key": "shark.rule.target_buffer",
                                "def": 1.1,
                                "desc": "shark.rule.target_buffer"
                            },
                            {
                                "key": "shark.rule.use_advanced_seed",
                                "def": false,
                                "desc": "shark.rule.use_advanced_seed"
                            },
                            {
                                "key": "shark.rule.week_seed_threshold",
                                "def": 0,
                                "desc": "shark.rule.week_seed_threshold"
                            },
                            {
                                "key": "shark.rule.xuanyuan_instant_harvest",
                                "def": true,
                                "desc": "shark.rule.xuanyuan_instant_harvest"
                            },
                            {
                                "key": "shark.rule.xuanyuan_mode",
                                "def": 0,
                                "desc": "shark.rule.xuanyuan_mode"
                            },
                            {
                                "key": "shark.rule.xuanyuan_require_green_tea",
                                "def": true,
                                "desc": "shark.rule.xuanyuan_require_green_tea"
                            }
                        ]
                    }
                ]
            }
        ],
        "dedupNotes": "并入「魔法池[婷婷]」，保留玄元自动/手动双模式种植策略"
    }
];
export function sharkPluginsOf(domain) {
    return SHARK_PLUGINS.filter((p) => p.domain === domain);
}
export function sharkPluginById(idOrDir) {
    return SHARK_PLUGINS.find((p) => p.id === idOrDir || p.dir === idOrDir || p.plugin === idOrDir);
}
function domainStats(domain) {
    const plugins = sharkPluginsOf(domain);
    const modules = plugins.flatMap((plugin) => plugin.modules);
    const features = modules.flatMap((module) => module.features);
    return {
        plugins: plugins.length,
        modules: modules.length,
        features: features.length,
        canonical: features.filter((feature) => feature.canonical).length,
        mergedSources: features.reduce((total, feature) => total + feature.merged.length, 0),
        keys: features.reduce((total, feature) => total + feature.keys.length, 0),
    };
}
export function sharkStats() {
    return {
        plugins: SHARK_PLUGINS.length,
        farm: domainStats('farm'),
        ranch: domainStats('ranch'),
        mergedPlugins: SHARK_PLUGINS.filter((plugin) => plugin.modules.some((module) => module.features.some((feature) => !feature.canonical))).map((plugin) => plugin.dir),
    };
}
