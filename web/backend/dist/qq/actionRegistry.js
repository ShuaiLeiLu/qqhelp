/**
 * QQHelper_1547.exe 动作注册表（Delphi RTTI 0x6cb358 / 0x6cc06c，表单 0x6cffe8 / 0x6e0d04）
 * - TNCActionType：267 项农场/鱼塘/时光/2.0/家族/魔法池/深海/活动动作
 * - TMCActionType：95 项牧场/大厅/大树/精灵/科研/活动动作
 * 保留全部 362 项编号。端点为 null 表示尚未确认该编号在原版的请求地址。
 * 已停用的动作保留原版注册地址和字段供核对。
 */
export const NC_ACTIONS = {
    "GetMyFarm": {
        "id": 0,
        "name": "GetMyFarm",
        "url": "https://nc.%s.qq.com/cgi-bin/cgi_farm_index?mod=user&act=run",
        "channel": "nc",
        "params": [
            "0",
            "uIdx",
            "uinY",
            "uIdx=",
            "uinY=",
            "flag",
            "1",
            "ownerId"
        ]
    },
    "BuySeed": {
        "id": 1,
        "name": "BuySeed",
        "url": "https://farm.qzone.qq.com/cgi-bin/cgi_farm_buyseed?mod=repertory&act=buySeed",
        "channel": "farm",
        "params": [
            "cId",
            "number"
        ]
    },
    "Planting": {
        "id": 2,
        "name": "Planting",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_plant?mod=farmlandstatus&act=planting",
        "channel": "nc",
        "params": [
            "cId",
            "ownerId",
            "fName",
            "tName",
            "__gact",
            "1007002"
        ]
    },
    "Scarify": {
        "id": 3,
        "name": "Scarify",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_plant?mod=farmlandstatus&act=scarify",
        "channel": "nc",
        "params": [
            "cropStatus",
            "ownerId",
            "fName",
            "tName"
        ]
    },
    "Harvest": {
        "id": 4,
        "name": "Harvest",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_plant?mod=farmlandstatus&act=harvest",
        "channel": "nc",
        "params": [
            "ownerId",
            "fName",
            "tName"
        ]
    },
    "GetFriend": {
        "id": 5,
        "name": "GetFriend",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_getFriendList?mod=friend",
        "channel": "nc",
        "params": []
    },
    "SetOutPut": {
        "id": 6,
        "name": "SetOutPut",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_plant?mod=farmlandstatus&act=getOutput",
        "channel": "nc",
        "params": []
    },
    "PlantingVIP": {
        "id": 7,
        "name": "PlantingVIP",
        "url": "https://nc.qzone.qq.com/cgi-bin/exchange?act=2033002",
        "channel": "nc",
        "params": [
            "crop_id",
            "place",
            "landid"
        ]
    },
    "OpenVIPLand": {
        "id": 8,
        "name": "OpenVIPLand",
        "url": "https://nc.qzone.qq.com/cgi-bin/exchange?act=2033003",
        "channel": "nc",
        "params": [
            "id"
        ]
    },
    "HarvestVIP": {
        "id": 9,
        "name": "HarvestVIP",
        "url": "https://nc.qzone.qq.com/cgi-bin/exchange?act=2033004",
        "channel": "nc",
        "params": []
    },
    "ScarifyVIP": {
        "id": 10,
        "name": "ScarifyVIP",
        "url": "https://nc.qzone.qq.com/cgi-bin/exchange?act=2033005",
        "channel": "nc",
        "params": [
            "place",
            "id"
        ]
    },
    "SetVIPOutPut": {
        "id": 11,
        "name": "SetVIPOutPut",
        "url": "https://nc.qzone.qq.com/cgi-bin/query?act=2033006",
        "channel": "nc",
        "params": []
    },
    "GetHelp": {
        "id": 12,
        "name": "GetHelp",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_getstatus_filter",
        "channel": "nc",
        "params": [
            "friend_uids",
            "friend_uins",
            "cmd",
            "1",
            "op"
        ]
    },
    "GetStorage": {
        "id": 13,
        "name": "GetStorage",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_getusercrop?f=1",
        "channel": "nc",
        "params": [
            "1",
            "buyway"
        ]
    },
    "GetYTool": {
        "id": 14,
        "name": "GetYTool",
        "url": "https://farm.qzone.qq.com/cgi-bin/cgi_farm_tool_vip",
        "channel": "farm",
        "params": [
            "buytype",
            "itemId",
            "1",
            "pays",
            "3",
            "itemNum"
        ]
    },
    "NCCheckSG": {
        "id": 15,
        "name": "NCCheckSG",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_sx_dedicate_list",
        "channel": "nc",
        "params": [
            "f",
            "2"
        ]
    },
    "NCDoSG": {
        "id": 16,
        "name": "NCDoSG",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_sx_dedicate",
        "channel": "nc",
        "params": []
    },
    "NCGetSXMoney": {
        "id": 17,
        "name": "NCGetSXMoney",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_sx_get_money",
        "channel": "nc",
        "params": []
    },
    "LockCrop": {
        "id": 18,
        "name": "LockCrop",
        "url": "https://farm.qzone.qq.com/cgi-bin/cgi_farm_set_lock",
        "channel": "farm",
        "params": [
            "place",
            "crop",
            "locktype",
            "1"
        ]
    },
    "NCMussleTool": {
        "id": 19,
        "name": "NCMussleTool",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_get_virtualtools",
        "channel": "nc",
        "params": []
    },
    "NCMussleGift": {
        "id": 20,
        "name": "NCMussleGift",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_fish_piece?act=exchange",
        "channel": "nc",
        "params": [
            "id"
        ]
    },
    "NCMussleRef": {
        "id": 21,
        "name": "NCMussleRef",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_fish_piece?act=ref",
        "channel": "nc",
        "params": []
    },
    "GetBag": {
        "id": 22,
        "name": "GetBag",
        "url": "https://farm.qzone.qq.com/cgi-bin/cgi_farm_seed_list",
        "channel": "farm",
        "params": []
    },
    "GetDQSeed": {
        "id": 23,
        "name": "GetDQSeed",
        "url": null,
        "channel": "farm",
        "params": []
    },
    "Scrounge": {
        "id": 24,
        "name": "Scrounge",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_steal_v2?mod=farmlandstatus&act=scrounge",
        "channel": "nc",
        "params": []
    },
    "ClearWeed": {
        "id": 25,
        "name": "ClearWeed",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_opt?mod=farmlandstatus&act=clearWeed",
        "channel": "nc",
        "params": []
    },
    "Spraying": {
        "id": 26,
        "name": "Spraying",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_opt?mod=farmlandstatus&act=spraying",
        "channel": "nc",
        "params": []
    },
    "Water": {
        "id": 27,
        "name": "Water",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_opt?mod=farmlandstatus&act=water",
        "channel": "nc",
        "params": []
    },
    "VIP": {
        "id": 28,
        "name": "VIP",
        "url": "https://farm.qzone.qq.com/cgi-bin/cgi_farm_getpackage",
        "channel": "farm",
        "params": [
            "uinX="
        ]
    },
    "NewVIP": {
        "id": 29,
        "name": "NewVIP",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_vip?act=get",
        "channel": "nc",
        "params": [
            "uinX=",
            "id"
        ]
    },
    "SaleSeed": {
        "id": 30,
        "name": "SaleSeed",
        "url": "https://farm.qzone.qq.com/cgi-bin/cgi_farm_seed_sell",
        "channel": "farm",
        "params": [
            "number",
            "cId",
            "onlineTime",
            "0",
            "place",
            "cIds"
        ]
    },
    "SaleCrop": {
        "id": 31,
        "name": "SaleCrop",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_sale?mod=repertory&act=sale",
        "channel": "nc",
        "params": [
            "number",
            "cId",
            "onlineTime",
            "0",
            "buyway",
            "1"
        ]
    },
    "NCFishHistory": {
        "id": 32,
        "name": "NCFishHistory",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_fish_history_list?type=2",
        "channel": "nc",
        "params": []
    },
    "NCFishGetBookGift": {
        "id": 33,
        "name": "NCFishGetBookGift",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_fish_piece",
        "channel": "nc",
        "params": [
            "series",
            "type",
            "id"
        ]
    },
    "NCAcceptTask": {
        "id": 34,
        "name": "NCAcceptTask",
        "url": "https://farm.qzone.qq.com/cgi-bin/cgi_farm_task_accept?mod=task&act=accept",
        "channel": "farm",
        "params": []
    },
    "NCUpdateTask": {
        "id": 35,
        "name": "NCUpdateTask",
        "url": "https://farm.qzone.qq.com/cgi-bin/cgi_farm_task_update?mod=task&act=update",
        "channel": "farm",
        "params": []
    },
    "SaleAll": {
        "id": 36,
        "name": "SaleAll",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_saleall?mod=repertory&act=saleAll",
        "channel": "nc",
        "params": [
            "place",
            "cIds",
            "onelineTime",
            "0"
        ]
    },
    "OpenLand": {
        "id": 37,
        "name": "OpenLand",
        "url": "https://farm.qzone.qq.com/cgi-bin/cgi_farm_reclaim?mod=user&act=reclaim",
        "channel": "farm",
        "params": []
    },
    "CheckNewLand": {
        "id": 38,
        "name": "CheckNewLand",
        "url": "https://farm.qzone.qq.com/cgi-bin/cgi_farm_reclaimpay?mod=user&act=reclaimPay",
        "channel": "farm",
        "params": []
    },
    "CheckNewRedLand": {
        "id": 39,
        "name": "CheckNewRedLand",
        "url": "https://farm.qzone.qq.com/cgi-bin/cgi_farm_upgrade",
        "channel": "farm",
        "params": []
    },
    "OpenRedLand": {
        "id": 40,
        "name": "OpenRedLand",
        "url": "https://farm.qzone.qq.com/cgi-bin/cgi_farm_upgrade",
        "channel": "farm",
        "params": [
            "confirm",
            "1"
        ]
    },
    "NCItems": {
        "id": 41,
        "name": "NCItems",
        "url": "https://farm.qzone.qq.com/cgi-bin/cgi_farm_shop?mod=item&act=shop",
        "channel": "farm",
        "params": []
    },
    "MyItems": {
        "id": 42,
        "name": "MyItems",
        "url": "https://farm.qzone.qq.com/cgi-bin/cgi_farm_show_useritems?mod=item&act=getUserItems",
        "channel": "farm",
        "params": []
    },
    "NCBuyItem": {
        "id": 43,
        "name": "NCBuyItem",
        "url": "https://farm.qzone.qq.com/cgi-bin/cgi_farm_buyitem",
        "channel": "farm",
        "params": [
            "itemId"
        ]
    },
    "LockFish": {
        "id": 44,
        "name": "LockFish",
        "url": "https://farm.qzone.qq.com/cgi-bin/cgi_fish_rep_lock",
        "channel": "farm",
        "params": [
            "place",
            "flag",
            "fId"
        ]
    },
    "NCSendGifts": {
        "id": 45,
        "name": "NCSendGifts",
        "url": "https://hydra.qzone.qq.com/cgi-bin/freegift/freegift_send",
        "channel": "hydra",
        "params": [
            "appid",
            "353",
            "freegift_id",
            "uinX",
            "friends",
            "uin",
            "cb",
            "1"
        ]
    },
    "NCScore": {
        "id": 46,
        "name": "NCScore",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_judge_score_index",
        "channel": "nc",
        "params": []
    },
    "NCScoreDraw": {
        "id": 47,
        "name": "NCScoreDraw",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_judge_score_draw",
        "channel": "nc",
        "params": []
    },
    "NCGetBooksGift": {
        "id": 48,
        "name": "NCGetBooksGift",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_bookgift_accept",
        "channel": "nc",
        "params": [
            "platform",
            "1",
            "id",
            "g_tk"
        ]
    },
    "NCCheckBooksList": {
        "id": 49,
        "name": "NCCheckBooksList",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_bookgift_list",
        "channel": "nc",
        "params": []
    },
    "NCComeBack": {
        "id": 50,
        "name": "NCComeBack",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_comeback_gift",
        "channel": "nc",
        "params": []
    },
    "NCTaskCommit": {
        "id": 51,
        "name": "NCTaskCommit",
        "url": null,
        "channel": "nc",
        "params": [
            "params",
            "1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20"
        ]
    },
    "NCNewAndroid": {
        "id": 52,
        "name": "NCNewAndroid",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_ios_zhuanpan_gift",
        "channel": "nc",
        "params": [
            "market",
            "1",
            "appid",
            "353",
            "version",
            "3.0.0",
            "platform",
            "14"
        ]
    },
    "NCNewAndroidHome": {
        "id": 53,
        "name": "NCNewAndroidHome",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_ios_zhuanpan_index",
        "channel": "nc",
        "params": [
            "market",
            "1",
            "appid",
            "353",
            "version",
            "3.0.0",
            "platform",
            "14"
        ]
    },
    "BeforeSign": {
        "id": 54,
        "name": "BeforeSign",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_login_home",
        "channel": "nc",
        "params": [
            "v",
            "1"
        ]
    },
    "NCMyHistory": {
        "id": 55,
        "name": "NCMyHistory",
        "url": "https://farm.qzone.qq.com/cgi-bin/cgi_farm_getallinfo?mod=chat&act=getAllInfo",
        "channel": "farm",
        "params": [
            "platform",
            "1",
            "flag",
            "8",
            "g_tk",
            "uId"
        ]
    },
    "NCBag": {
        "id": 56,
        "name": "NCBag",
        "url": "https://farm.qzone.qq.com/cgi-bin/cgi_farm_getuserseed?mod=repertory&act=getUserSeed",
        "channel": "farm",
        "params": []
    },
    "NCFullBag": {
        "id": 57,
        "name": "NCFullBag",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_virtualtool_usage",
        "channel": "nc",
        "params": [
            "id"
        ]
    },
    "NCRecvNewGifts": {
        "id": 58,
        "name": "NCRecvNewGifts",
        "url": "https://hydra.qzone.qq.com/cgi-bin/freegift/freegift_take",
        "disabled": true,
        "channel": "hydra",
        "params": [
            "uin",
            "appid",
            "353",
            "action",
            "id_list",
            "cb",
            "1"
        ]
    },
    "NCBuLing": {
        "id": 59,
        "name": "NCBuLing",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_buling?act=get",
        "channel": "nc",
        "params": [
            "id"
        ]
    },
    "NCBuLingExchangeHome": {
        "id": 60,
        "name": "NCBuLingExchangeHome",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_buling?act=shopIndex",
        "channel": "nc",
        "params": []
    },
    "NCBuLingExchange": {
        "id": 61,
        "name": "NCBuLingExchange",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_buling?act=shopEx",
        "channel": "nc",
        "params": [
            "id"
        ]
    },
    "NCTimeTaskCancel": {
        "id": 62,
        "name": "NCTimeTaskCancel",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_time_yard?act=giveup",
        "channel": "nc",
        "params": [
            "npcid",
            "roomid"
        ]
    },
    "NCTimeTaskCommit": {
        "id": 63,
        "name": "NCTimeTaskCommit",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_time_yard?act=accept",
        "channel": "nc",
        "params": [
            "npcid",
            "roomid"
        ]
    },
    "NCTimeYardHome": {
        "id": 64,
        "name": "NCTimeYardHome",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_time_yard?act=index",
        "channel": "nc",
        "params": []
    },
    "NCTimeYardTaskHome": {
        "id": 65,
        "name": "NCTimeYardTaskHome",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_time_yard?act=taskindex",
        "channel": "nc",
        "params": []
    },
    "NCTimeRoomMoney": {
        "id": 66,
        "name": "NCTimeRoomMoney",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_time_yard?act=roommoney",
        "channel": "nc",
        "params": [
            "roomid"
        ]
    },
    "NCTimeExCrop": {
        "id": 67,
        "name": "NCTimeExCrop",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_time_yard?act=excrop",
        "channel": "nc",
        "params": [
            "itemid"
        ]
    },
    "NCTimeTalk": {
        "id": 68,
        "name": "NCTimeTalk",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_time_yard?act=talk",
        "channel": "nc",
        "params": [
            "npcid",
            "roomid"
        ]
    },
    "NCTimeXTUp": {
        "id": 69,
        "name": "NCTimeXTUp",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_time_yard?act=xiaotan",
        "channel": "nc",
        "params": [
            "xtid",
            "itemid",
            "itemnum",
            "needtype",
            "type",
            "1"
        ]
    },
    "NCTimeXTDown": {
        "id": 70,
        "name": "NCTimeXTDown",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_time_yard?act=xiaotan",
        "channel": "nc",
        "params": [
            "xtid",
            "type",
            "2"
        ]
    },
    "NCTimeNPCGift": {
        "id": 71,
        "name": "NCTimeNPCGift",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_time_yard?act=gift",
        "channel": "nc",
        "params": [
            "npcid",
            "itemid"
        ]
    },
    "NCTimeNPCFavorGift": {
        "id": 72,
        "name": "NCTimeNPCFavorGift",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_time_yard?act=drawfavor",
        "channel": "nc",
        "params": [
            "npcid",
            "giftid"
        ]
    },
    "NCTimeFreeSilver": {
        "id": 73,
        "name": "NCTimeFreeSilver",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_time_yard?act=drawsilver",
        "channel": "nc",
        "params": [
            "type",
            "2"
        ]
    },
    "NCTimeOnceDraw": {
        "id": 74,
        "name": "NCTimeOnceDraw",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_time_yard?act=drawonce",
        "channel": "nc",
        "params": []
    },
    "NCWeeklyGift": {
        "id": 75,
        "name": "NCWeeklyGift",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_multipkg?act=ex",
        "channel": "nc",
        "params": [
            "place",
            "key"
        ]
    },
    "NCFreeZhuZao": {
        "id": 76,
        "name": "NCFreeZhuZao",
        "url": "https://nc.qzone.qq.com/cgi-bin/exchange?act=2291003",
        "channel": "nc",
        "params": [
            "num"
        ]
    },
    "NCGetTimeFarm": {
        "id": 77,
        "name": "NCGetTimeFarm",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_time_space?act=index",
        "channel": "nc",
        "params": []
    },
    "NCCheckTimeSeed": {
        "id": 78,
        "name": "NCCheckTimeSeed",
        "url": "https://nc.qzone.qq.com/cgi-bin/query?act=2280001",
        "channel": "nc",
        "params": [
            "shopid"
        ]
    },
    "NCTimeHarvest": {
        "id": 79,
        "name": "NCTimeHarvest",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_time_space?act=batchharvest",
        "channel": "nc",
        "params": []
    },
    "NCTimeDig": {
        "id": 80,
        "name": "NCTimeDig",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_time_space?act=dig",
        "channel": "nc",
        "params": [
            "landid"
        ]
    },
    "NCTimeDigAll": {
        "id": 81,
        "name": "NCTimeDigAll",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_time_space?act=batchdig",
        "channel": "nc",
        "params": []
    },
    "NCTimePlant": {
        "id": 82,
        "name": "NCTimePlant",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_time_space?act=plant",
        "channel": "nc",
        "params": [
            "landid",
            "cropid"
        ]
    },
    "NCTimeOpenLand": {
        "id": 83,
        "name": "NCTimeOpenLand",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_time_space?act=newland",
        "channel": "nc",
        "params": [
            "appid",
            "353"
        ]
    },
    "NCTimeSellCrop": {
        "id": 84,
        "name": "NCTimeSellCrop",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_time_space?act=sell",
        "channel": "nc",
        "params": [
            "appid",
            "353",
            "cropid",
            "type",
            "num"
        ]
    },
    "NCTimeBuySeed": {
        "id": 85,
        "name": "NCTimeBuySeed",
        "url": "https://nc.qzone.qq.com/cgi-bin/exchange?act=2280002",
        "channel": "nc",
        "params": [
            "appid",
            "353",
            "shopid",
            "buyid",
            "buycount"
        ]
    },
    "NCTimeGetTaskGift": {
        "id": 86,
        "name": "NCTimeGetTaskGift",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_time_space?act=gettaskaward",
        "channel": "nc",
        "params": [
            "appid",
            "353",
            "taskid"
        ]
    },
    "NCTimeUseTool": {
        "id": 87,
        "name": "NCTimeUseTool",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_time_space?act=fertilize",
        "channel": "nc",
        "params": [
            "appid",
            "353",
            "toolid",
            "landid"
        ]
    },
    "NCTimeAnswerNPC": {
        "id": 88,
        "name": "NCTimeAnswerNPC",
        "url": "https://nc.qzone.qq.com/cgi-bin/exchange?act=2268002",
        "channel": "nc",
        "params": [
            "appid",
            "353",
            "opt"
        ]
    },
    "NCTimeAskNPC": {
        "id": 89,
        "name": "NCTimeAskNPC",
        "url": "https://nc.qzone.qq.com/cgi-bin/query?act=2268001",
        "channel": "nc",
        "params": [
            "appid",
            "353"
        ]
    },
    "NCTimeUpgradeCheck": {
        "id": 90,
        "name": "NCTimeUpgradeCheck",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_time_space?act=landupcond",
        "channel": "nc",
        "params": []
    },
    "NCTimeUpgrade": {
        "id": 91,
        "name": "NCTimeUpgrade",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_time_space?act=landup",
        "channel": "nc",
        "params": [
            "target"
        ]
    },
    "NCInvitList": {
        "id": 92,
        "name": "NCInvitList",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_friend?act=invitlist",
        "channel": "nc",
        "params": []
    },
    "NCAcceptFri": {
        "id": 93,
        "name": "NCAcceptFri",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_friend?act=accept&id=2",
        "channel": "nc",
        "params": [
            "fuin",
            "t"
        ]
    },
    "NCDelFri": {
        "id": 94,
        "name": "NCDelFri",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_friend?act=del",
        "channel": "nc",
        "params": [
            "fuin"
        ]
    },
    "NCAddFri": {
        "id": 95,
        "name": "NCAddFri",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_friend?act=invit",
        "channel": "nc",
        "params": [
            "fuin"
        ]
    },
    "NCQTHome": {
        "id": 96,
        "name": "NCQTHome",
        "url": "https://nc.qzone.qq.com/cgi-bin/query?act=2110001",
        "channel": "nc",
        "params": [
            "id",
            "uin"
        ]
    },
    "NCQTGetOil": {
        "id": 97,
        "name": "NCQTGetOil",
        "url": "https://nc.qzone.qq.com/cgi-bin/exchange?act=2110007&cmd=draw",
        "channel": "nc",
        "params": [
            "id"
        ]
    },
    "NCQTCallBack": {
        "id": 98,
        "name": "NCQTCallBack",
        "url": "https://nc.qzone.qq.com/cgi-bin/exchange?act=2110009&cmd=end",
        "channel": "nc",
        "params": [
            "index"
        ]
    },
    "NCQTHarvest": {
        "id": 99,
        "name": "NCQTHarvest",
        "url": "https://nc.qzone.qq.com/cgi-bin/exchange?act=2110009&cmd=draw",
        "channel": "nc",
        "params": [
            "index"
        ]
    },
    "NCQTGo": {
        "id": 100,
        "name": "NCQTGo",
        "url": "https://nc.qzone.qq.com/cgi-bin/exchange?act=2110009&cmd=go",
        "channel": "nc",
        "params": [
            "index",
            "areaid"
        ]
    },
    "NCQTOilRef": {
        "id": 101,
        "name": "NCQTOilRef",
        "url": "https://nc.qzone.qq.com/cgi-bin/exchange?act=2110007&cmd=ref",
        "channel": "nc",
        "params": []
    },
    "NCQTOrderHome": {
        "id": 102,
        "name": "NCQTOrderHome",
        "url": "https://nc.qzone.qq.com/cgi-bin/exchange?act=2110008&cmd=index",
        "channel": "nc",
        "params": []
    },
    "NCQTOrderCommit": {
        "id": 103,
        "name": "NCQTOrderCommit",
        "url": "https://nc.qzone.qq.com/cgi-bin/exchange?act=2110008&cmd=draw",
        "channel": "nc",
        "params": [
            "id"
        ]
    },
    "NCQTOrderRefresh": {
        "id": 104,
        "name": "NCQTOrderRefresh",
        "url": "https://nc.qzone.qq.com/cgi-bin/exchange?act=2110008&cmd=ref",
        "channel": "nc",
        "params": [
            "id"
        ]
    },
    "NCQTUnlockArea": {
        "id": 105,
        "name": "NCQTUnlockArea",
        "url": null,
        "channel": "nc",
        "params": []
    },
    "NCQTUnlockQT": {
        "id": 106,
        "name": "NCQTUnlockQT",
        "url": "https://nc.qzone.qq.com/cgi-bin/exchange?act=2110002",
        "channel": "nc",
        "params": []
    },
    "NCQTUnlockOrder": {
        "id": 107,
        "name": "NCQTUnlockOrder",
        "url": "https://nc.qzone.qq.com/cgi-bin/exchange?act=2110008&cmd=unlock",
        "channel": "nc",
        "params": []
    },
    "NCQTShopHome": {
        "id": 108,
        "name": "NCQTShopHome",
        "url": "https://nc.qzone.qq.com/cgi-bin/query?act=2110010",
        "channel": "nc",
        "params": []
    },
    "NCQTShopBuy": {
        "id": 109,
        "name": "NCQTShopBuy",
        "url": "https://nc.qzone.qq.com/cgi-bin/exchange?act=2110012",
        "channel": "nc",
        "params": [
            "id"
        ]
    },
    "NCQTLevelUpQT": {
        "id": 110,
        "name": "NCQTLevelUpQT",
        "url": "https://nc.qzone.qq.com/cgi-bin/exchange?act=2110003",
        "channel": "nc",
        "params": [
            "num",
            "1",
            "index",
            "id"
        ]
    },
    "NCQTPlusDeep": {
        "id": 111,
        "name": "NCQTPlusDeep",
        "url": "https://nc.qzone.qq.com/cgi-bin/exchange?act=2110014",
        "channel": "nc",
        "params": [
            "type",
            "5",
            "index"
        ]
    },
    "NCMPHome": {
        "id": 112,
        "name": "NCMPHome",
        "url": "https://nc.qzone.qq.com/cgi-bin/magicquery?act=2010048",
        "channel": "nc",
        "params": []
    },
    "NCMPHarvest": {
        "id": 113,
        "name": "NCMPHarvest",
        "url": "https://nc.qzone.qq.com/cgi-bin/magicexchange?act=2010003",
        "channel": "nc",
        "params": []
    },
    "NCMPPickUp": {
        "id": 114,
        "name": "NCMPPickUp",
        "url": "https://nc.qzone.qq.com/cgi-bin/magicexchange?act=2010010",
        "channel": "nc",
        "params": [
            "key",
            "ty"
        ]
    },
    "NCMPPlant": {
        "id": 115,
        "name": "NCMPPlant",
        "url": "https://nc.qzone.qq.com/cgi-bin/magicexchange?act=2010002",
        "channel": "nc",
        "params": [
            "type",
            "1",
            "2",
            "landid",
            "crop_id"
        ]
    },
    "NCMPAddFood": {
        "id": 116,
        "name": "NCMPAddFood",
        "url": "https://nc.qzone.qq.com/cgi-bin/magicexchange?act=2010007",
        "channel": "nc",
        "params": [
            "index",
            "id",
            "num"
        ]
    },
    "NCMPOpenLand": {
        "id": 117,
        "name": "NCMPOpenLand",
        "url": "https://nc.qzone.qq.com/cgi-bin/magicexchange?act=2010004",
        "channel": "nc",
        "params": [
            "id",
            "type",
            "1"
        ]
    },
    "NCMPBuySeed": {
        "id": 118,
        "name": "NCMPBuySeed",
        "url": "https://nc.qzone.qq.com/cgi-bin/magicexchange?act=2010012",
        "channel": "nc",
        "params": [
            "id",
            "num"
        ]
    },
    "NCMPPKHome": {
        "id": 119,
        "name": "NCMPPKHome",
        "url": "https://nc.qzone.qq.com/cgi-bin/magicquery?act=2010026",
        "channel": "nc",
        "params": []
    },
    "NCMPPKDayGift": {
        "id": 120,
        "name": "NCMPPKDayGift",
        "url": "https://nc.qzone.qq.com/cgi-bin/magicexchange?act=2010025&id=1",
        "channel": "nc",
        "params": []
    },
    "NCMPPKMonthGift": {
        "id": 121,
        "name": "NCMPPKMonthGift",
        "url": "https://nc.qzone.qq.com/cgi-bin/magicexchange?act=2010025&id=2",
        "channel": "nc",
        "params": []
    },
    "NCMPPKPutOnHeros": {
        "id": 122,
        "name": "NCMPPKPutOnHeros",
        "url": "https://nc.qzone.qq.com/cgi-bin/magicexchange?act=2010027",
        "channel": "nc",
        "params": [
            "index",
            "cmd",
            "up"
        ]
    },
    "NCMPPKMatchPK": {
        "id": 123,
        "name": "NCMPPKMatchPK",
        "url": "https://nc.qzone.qq.com/cgi-bin/magicexchange?act=2010019",
        "channel": "nc",
        "params": [
            "id"
        ]
    },
    "NCMPPKDoPK": {
        "id": 124,
        "name": "NCMPPKDoPK",
        "url": "https://nc.qzone.qq.com/cgi-bin/magicexchange?act=2010020",
        "channel": "nc",
        "params": []
    },
    "NCMPPKExchange": {
        "id": 125,
        "name": "NCMPPKExchange",
        "url": "https://nc.qzone.qq.com/cgi-bin/magicexchange?act=2010024",
        "channel": "nc",
        "params": [
            "id"
        ]
    },
    "NCMPPKExchangeHome": {
        "id": 126,
        "name": "NCMPPKExchangeHome",
        "url": "https://nc.qzone.qq.com/cgi-bin/magicquery?act=2010022",
        "channel": "nc",
        "params": []
    },
    "NCMPHistory": {
        "id": 127,
        "name": "NCMPHistory",
        "url": "https://nc.qzone.qq.com/cgi-bin/magicquery?act=2010045",
        "channel": "nc",
        "params": []
    },
    "NCMPCrop": {
        "id": 128,
        "name": "NCMPCrop",
        "url": "https://nc.qzone.qq.com/cgi-bin/magicquery?act=2010044",
        "channel": "nc",
        "params": []
    },
    "NCMPHero": {
        "id": 129,
        "name": "NCMPHero",
        "url": "https://nc.qzone.qq.com/cgi-bin/magicquery?act=2010047",
        "channel": "nc",
        "params": []
    },
    "NCPMUpgradeLand": {
        "id": 130,
        "name": "NCPMUpgradeLand",
        "url": "https://nc.qzone.qq.com/cgi-bin/magicexchange?act=2010052",
        "channel": "nc",
        "params": [
            "type"
        ]
    },
    "NCMPUseTool": {
        "id": 131,
        "name": "NCMPUseTool",
        "url": "https://nc.qzone.qq.com/cgi-bin/magicexchange?act=2010009",
        "channel": "nc",
        "params": [
            "landid",
            "type",
            "2",
            "landtype",
            "1"
        ]
    },
    "NCMPMissionHome": {
        "id": 132,
        "name": "NCMPMissionHome",
        "url": "https://nc.qzone.qq.com/cgi-bin/query?act=2245001",
        "channel": "nc",
        "params": []
    },
    "NCMPMissionGift": {
        "id": 133,
        "name": "NCMPMissionGift",
        "url": "https://nc.qzone.qq.com/cgi-bin/exchange?act=2245002",
        "channel": "nc",
        "params": [
            "id"
        ]
    },
    "NCMPMissionBox": {
        "id": 134,
        "name": "NCMPMissionBox",
        "url": "https://nc.qzone.qq.com/cgi-bin/exchange?act=2245003",
        "channel": "nc",
        "params": [
            "id"
        ]
    },
    "NCMPVIPHome": {
        "id": 135,
        "name": "NCMPVIPHome",
        "url": "https://nc.qzone.qq.com/cgi-bin/query?act=2302001",
        "channel": "nc",
        "params": []
    },
    "NCMPVIPDayGift": {
        "id": 136,
        "name": "NCMPVIPDayGift",
        "url": "https://nc.qzone.qq.com/cgi-bin/exchange?act=2302002",
        "channel": "nc",
        "params": []
    },
    "NCMPXYHome": {
        "id": 137,
        "name": "NCMPXYHome",
        "url": "https://nc.qzone.qq.com/cgi-bin/magicquery?act=2309001",
        "channel": "nc",
        "params": []
    },
    "NCMPXYGetDailyGift": {
        "id": 138,
        "name": "NCMPXYGetDailyGift",
        "url": "https://nc.qzone.qq.com/cgi-bin/magicexchange?act=2309004",
        "channel": "nc",
        "params": [
            "id"
        ]
    },
    "NCMPXYGetWeeklyGift": {
        "id": 139,
        "name": "NCMPXYGetWeeklyGift",
        "url": "https://nc.qzone.qq.com/cgi-bin/magicexchange?act=2309002",
        "channel": "nc",
        "params": [
            "id"
        ]
    },
    "NCMPXYGetDailyLastGift": {
        "id": 140,
        "name": "NCMPXYGetDailyLastGift",
        "url": "https://nc.qzone.qq.com/cgi-bin/magicexchange?act=2309003",
        "channel": "nc",
        "params": [
            "id"
        ]
    },
    "NCHBHome": {
        "id": 141,
        "name": "NCHBHome",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_seedhb?act=9",
        "channel": "nc",
        "params": []
    },
    "NCHBGetSeeds": {
        "id": 142,
        "name": "NCHBGetSeeds",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_seedhb?act=10",
        "channel": "nc",
        "params": []
    },
    "NCHBOrderHome": {
        "id": 143,
        "name": "NCHBOrderHome",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_seedhb?act=1",
        "channel": "nc",
        "params": [
            "type"
        ]
    },
    "NCHBOrderCommit": {
        "id": 144,
        "name": "NCHBOrderCommit",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_seedhb?act=2",
        "channel": "nc",
        "params": [
            "task"
        ]
    },
    "NCHBOrderRefresh": {
        "id": 145,
        "name": "NCHBOrderRefresh",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_seedhb?act=3",
        "channel": "nc",
        "params": [
            "task"
        ]
    },
    "NCHBShopHome": {
        "id": 146,
        "name": "NCHBShopHome",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_seedhb?act=4",
        "channel": "nc",
        "params": [
            "type"
        ]
    },
    "NCHBShopBuy": {
        "id": 147,
        "name": "NCHBShopBuy",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_seedhb?act=5",
        "channel": "nc",
        "params": [
            "type",
            "id"
        ]
    },
    "NCHBSunGift": {
        "id": 148,
        "name": "NCHBSunGift",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_seedhb?act=18",
        "channel": "nc",
        "params": [
            "id"
        ]
    },
    "NCHBSkillHome": {
        "id": 149,
        "name": "NCHBSkillHome",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_seedhb?act=6",
        "channel": "nc",
        "params": []
    },
    "NCHBSkillLevelUp": {
        "id": 150,
        "name": "NCHBSkillLevelUp",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_seedhb?act=7",
        "channel": "nc",
        "params": [
            "skillid"
        ]
    },
    "NCJZHome": {
        "id": 151,
        "name": "NCJZHome",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_family?act=index",
        "channel": "nc",
        "params": []
    },
    "NCJZSign": {
        "id": 152,
        "name": "NCJZSign",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_family?act=sign&id=1",
        "channel": "nc",
        "params": []
    },
    "NCJZTaskList": {
        "id": 153,
        "name": "NCJZTaskList",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_family?act=task&task_type=query",
        "channel": "nc",
        "params": []
    },
    "NCJZTaskGift": {
        "id": 154,
        "name": "NCJZTaskGift",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_family?act=task&task_type=exchange",
        "channel": "nc",
        "params": [
            "draw_id"
        ]
    },
    "NCJZShopList": {
        "id": 155,
        "name": "NCJZShopList",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_family?act=shop&shop_type=query",
        "channel": "nc",
        "params": []
    },
    "NCJZShopGift": {
        "id": 156,
        "name": "NCJZShopGift",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_family?act=shop&shop_type=exchange",
        "channel": "nc",
        "params": [
            "draw_id"
        ]
    },
    "NCJZJoin": {
        "id": 157,
        "name": "NCJZJoin",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_family?act=apply",
        "channel": "nc",
        "params": [
            "id"
        ]
    },
    "NCJZCancelJoin": {
        "id": 158,
        "name": "NCJZCancelJoin",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_family?act=applycancel",
        "channel": "nc",
        "params": [
            "id"
        ]
    },
    "NCJZNOJoin": {
        "id": 159,
        "name": "NCJZNOJoin",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_family?act=applyconfirm",
        "channel": "nc",
        "params": [
            "id"
        ]
    },
    "NCJZMyJoin": {
        "id": 160,
        "name": "NCJZMyJoin",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_family?act=myapply",
        "channel": "nc",
        "params": []
    },
    "NCJZAccept": {
        "id": 161,
        "name": "NCJZAccept",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_family?act=check",
        "channel": "nc",
        "params": [
            "user",
            "id",
            "1"
        ]
    },
    "NCJZAcceptList": {
        "id": 162,
        "name": "NCJZAcceptList",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_family?act=familyapply",
        "channel": "nc",
        "params": []
    },
    "NCJZMemberList": {
        "id": 163,
        "name": "NCJZMemberList",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_family?act=manager&manager_type=look",
        "channel": "nc",
        "params": []
    },
    "NCJZMemberOut": {
        "id": 164,
        "name": "NCJZMemberOut",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_family?act=manager&manager_type=modify",
        "channel": "nc",
        "params": [
            "member",
            "id",
            "6"
        ]
    },
    "NCJZTreeHome": {
        "id": 165,
        "name": "NCJZTreeHome",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_family?act=shaketree&shake_type=query",
        "channel": "nc",
        "params": []
    },
    "NCJZTreeGift": {
        "id": 166,
        "name": "NCJZTreeGift",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_family?act=shaketree&shake_type=exchange",
        "channel": "nc",
        "params": []
    },
    "NCJZXBHome": {
        "id": 167,
        "name": "NCJZXBHome",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_family_battle?act=shopindex",
        "channel": "nc",
        "params": []
    },
    "NCJZXBExchange": {
        "id": 168,
        "name": "NCJZXBExchange",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_family_battle?act=shopbuy",
        "channel": "nc",
        "params": [
            "id"
        ]
    },
    "NCMPTowerHome": {
        "id": 169,
        "name": "NCMPTowerHome",
        "url": "https://nc.qzone.qq.com/cgi-bin/magicquery?act=2010030",
        "channel": "nc",
        "params": []
    },
    "NCMPTowerDig": {
        "id": 170,
        "name": "NCMPTowerDig",
        "url": "https://nc.qzone.qq.com/cgi-bin/magicexchange?act=2010033",
        "channel": "nc",
        "params": [
            "from",
            "index"
        ]
    },
    "NCMPTowerUD": {
        "id": 171,
        "name": "NCMPTowerUD",
        "url": "https://nc.qzone.qq.com/cgi-bin/magicexchange?act=2010031",
        "channel": "nc",
        "params": [
            "index",
            "place",
            "cmd"
        ]
    },
    "NCMPUD": {
        "id": 172,
        "name": "NCMPUD",
        "url": "https://nc.qzone.qq.com/cgi-bin/magicexchange?act=2010008",
        "channel": "nc",
        "params": [
            "index",
            "place",
            "cmd"
        ]
    },
    "NCMPTowerUP": {
        "id": 173,
        "name": "NCMPTowerUP",
        "url": "https://nc.qzone.qq.com/cgi-bin/magicexchange?act=2010034",
        "channel": "nc",
        "params": []
    },
    "NCMPTowerDown": {
        "id": 174,
        "name": "NCMPTowerDown",
        "url": "https://nc.qzone.qq.com/cgi-bin/magicexchange?act=2010035",
        "channel": "nc",
        "params": []
    },
    "NCMPTowerUnlock": {
        "id": 175,
        "name": "NCMPTowerUnlock",
        "url": "https://nc.qzone.qq.com/cgi-bin/magicexchange?act=2010032",
        "channel": "nc",
        "params": []
    },
    "NCXTHome": {
        "id": 176,
        "name": "NCXTHome",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_xiaotan_index",
        "channel": "nc",
        "params": [
            "from",
            "0",
            "1",
            "uin"
        ]
    },
    "NCXTSaleNPC": {
        "id": 177,
        "name": "NCXTSaleNPC",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_xiaotan_salenpc",
        "channel": "nc",
        "params": [
            "itemid",
            "num",
            "A",
            "type",
            "1",
            "0",
            "index"
        ]
    },
    "NCXTNPCGift": {
        "id": 178,
        "name": "NCXTNPCGift",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_xiaotan_draw",
        "channel": "nc",
        "params": []
    },
    "NCXTShowGoods": {
        "id": 179,
        "name": "NCXTShowGoods",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_xiaotan_showgoods",
        "channel": "nc",
        "params": [
            "num",
            "itemid",
            "shelf",
            "price",
            "type"
        ]
    },
    "NCXTOffGoods": {
        "id": 180,
        "name": "NCXTOffGoods",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_xiaotan_offgoods",
        "channel": "nc",
        "params": [
            "shelf"
        ]
    },
    "NCXTADGoods": {
        "id": 181,
        "name": "NCXTADGoods",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_xiaotan_onadvs",
        "channel": "nc",
        "params": [
            "shelf"
        ]
    },
    "NCXTHarvest": {
        "id": 182,
        "name": "NCXTHarvest",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_xiaotan_harvest",
        "channel": "nc",
        "params": [
            "shelf"
        ]
    },
    "NCXTLevelUpShelf": {
        "id": 183,
        "name": "NCXTLevelUpShelf",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_xiaotan_upshelf",
        "channel": "nc",
        "params": [
            "shelf",
            "uppin"
        ]
    },
    "NCXTLevelUp": {
        "id": 184,
        "name": "NCXTLevelUp",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_xiaotan_upgrade",
        "channel": "nc",
        "params": []
    },
    "NCXTBuyGoods": {
        "id": 185,
        "name": "NCXTBuyGoods",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_xiaotan_buygoods",
        "channel": "nc",
        "params": [
            "shelf",
            "uinX",
            "uin"
        ]
    },
    "NCXTGetADs": {
        "id": 186,
        "name": "NCXTGetADs",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_xiaotan_getadvs",
        "channel": "nc",
        "params": []
    },
    "NCNewLandHome": {
        "id": 187,
        "name": "NCNewLandHome",
        "url": "https://nc.qzone.qq.com/cgi-bin/query?act=1067001",
        "channel": "nc",
        "params": []
    },
    "NCNewLandTask": {
        "id": 188,
        "name": "NCNewLandTask",
        "url": "https://nc.qzone.qq.com/cgi-bin/exchange?act=1067002",
        "channel": "nc",
        "params": [
            "type",
            "id"
        ]
    },
    "NCNewLandBuy": {
        "id": 189,
        "name": "NCNewLandBuy",
        "url": "https://nc.qzone.qq.com/cgi-bin/exchange?act=1067003",
        "channel": "nc",
        "params": []
    },
    "NCOpenPool": {
        "id": 190,
        "name": "NCOpenPool",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_fish_pearl_gift?act=xs",
        "channel": "nc",
        "params": []
    },
    "NCLevelUpPool": {
        "id": 191,
        "name": "NCLevelUpPool",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_fish_lvup",
        "channel": "nc",
        "params": []
    },
    "NCFishPutIn": {
        "id": 192,
        "name": "NCFishPutIn",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_fish_pair?act=putin",
        "channel": "nc",
        "params": [
            "type",
            "index",
            "box"
        ]
    },
    "NCFishGet": {
        "id": 193,
        "name": "NCFishGet",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_fish_pair?act=get",
        "channel": "nc",
        "params": [
            "id",
            "type",
            "box"
        ]
    },
    "NCFishMaker": {
        "id": 194,
        "name": "NCFishMaker",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_fish_piece?act=compose",
        "channel": "nc",
        "params": [
            "id"
        ]
    },
    "NCFishUsePearl": {
        "id": 195,
        "name": "NCFishUsePearl",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_fish_pearl_gift?type=1",
        "channel": "nc",
        "params": [
            "free",
            "1"
        ]
    },
    "NCFishPDHome": {
        "id": 196,
        "name": "NCFishPDHome",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_fish_pair?act=index",
        "channel": "nc",
        "params": []
    },
    "NCFishPiece": {
        "id": 197,
        "name": "NCFishPiece",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_fish_piece?act=index",
        "channel": "nc",
        "params": []
    },
    "NCMussleHome": {
        "id": 198,
        "name": "NCMussleHome",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_pearl_mussles?act=index",
        "channel": "nc",
        "params": []
    },
    "NCMussleHarvest": {
        "id": 199,
        "name": "NCMussleHarvest",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_pearl_mussles?act=harvest",
        "channel": "nc",
        "params": []
    },
    "NCMussleBuy": {
        "id": 200,
        "name": "NCMussleBuy",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_pearl_mussles?act=buy",
        "channel": "nc",
        "params": [
            "id",
            "285",
            "num",
            "1"
        ]
    },
    "NCMussleFeed": {
        "id": 201,
        "name": "NCMussleFeed",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_pearl_mussles?act=feed",
        "channel": "nc",
        "params": [
            "id"
        ]
    },
    "NCMussleSick": {
        "id": 202,
        "name": "NCMussleSick",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_pearl_mussles?act=sick",
        "channel": "nc",
        "params": [
            "id"
        ]
    },
    "NCFuseHome": {
        "id": 203,
        "name": "NCFuseHome",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_essence?act=index",
        "channel": "nc",
        "params": []
    },
    "NCFusePlant": {
        "id": 204,
        "name": "NCFusePlant",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_essence",
        "channel": "nc",
        "params": [
            "act",
            "box",
            "cid"
        ]
    },
    "NCFuseHarvest": {
        "id": 205,
        "name": "NCFuseHarvest",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_essence?act=harvest",
        "channel": "nc",
        "params": [
            "box"
        ]
    },
    "NCFuseExchange": {
        "id": 206,
        "name": "NCFuseExchange",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_essence",
        "channel": "nc",
        "params": [
            "act",
            "cid"
        ]
    },
    "NCFuseReFresh": {
        "id": 207,
        "name": "NCFuseReFresh",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_essence?act=refresh",
        "channel": "nc",
        "params": []
    },
    "NCFuseSale": {
        "id": 208,
        "name": "NCFuseSale",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_essence?act=sale",
        "channel": "nc",
        "params": [
            "num"
        ]
    },
    "UseFishTool": {
        "id": 209,
        "name": "UseFishTool",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_fish_fertilize",
        "channel": "nc",
        "params": [
            "tid",
            "index"
        ]
    },
    "NCTool": {
        "id": 210,
        "name": "NCTool",
        "url": "https://farm.qzone.qq.com/cgi-bin/cgi_farm_gettools?mod=usertool&act=getTools",
        "channel": "farm",
        "params": []
    },
    "NCGetGift": {
        "id": 211,
        "name": "NCGetGift",
        "url": null,
        "channel": "hydra",
        "params": [
            "id"
        ]
    },
    "NCBooksGift": {
        "id": 212,
        "name": "NCBooksGift",
        "url": null,
        "channel": "nc",
        "params": []
    },
    "NCSeedsMix": {
        "id": 213,
        "name": "NCSeedsMix",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_judge_score_mix",
        "channel": "nc",
        "params": [
            "cropid",
            "num"
        ]
    },
    "NCBuyDQ": {
        "id": 214,
        "name": "NCBuyDQ",
        "url": "https://farm.qzone.qq.com/cgi-bin/cgi_farm_buy_tools",
        "channel": "farm",
        "params": [
            "number",
            "tId",
            "type"
        ]
    },
    "NCPlantWish": {
        "id": 215,
        "name": "NCPlantWish",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_wish_plant",
        "channel": "nc",
        "params": [
            "id",
            "idlist"
        ]
    },
    "NCHelpWish": {
        "id": 216,
        "name": "NCHelpWish",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_wish_help",
        "channel": "nc",
        "params": []
    },
    "NCTreeStar": {
        "id": 217,
        "name": "NCTreeStar",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_wish_star",
        "channel": "nc",
        "params": [
            "type",
            "id"
        ]
    },
    "NCGetWish": {
        "id": 218,
        "name": "NCGetWish",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_wish_index",
        "channel": "nc",
        "params": [
            "reg"
        ]
    },
    "NCHarvWish": {
        "id": 219,
        "name": "NCHarvWish",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_wish_harvest",
        "channel": "nc",
        "params": []
    },
    "NCWishPool": {
        "id": 220,
        "name": "NCWishPool",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_wish_star?act=random",
        "channel": "nc",
        "params": [
            "id"
        ]
    },
    "NCOpenWishPool": {
        "id": 221,
        "name": "NCOpenWishPool",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_wish_star?act=upgrade",
        "channel": "nc",
        "params": [
            "num"
        ]
    },
    "NCExchangeDQ": {
        "id": 222,
        "name": "NCExchangeDQ",
        "url": "https://farm.qzone.qq.com/cgi-bin/cgi_farm_money_coupon_change",
        "channel": "farm",
        "params": [
            "chgid"
        ]
    },
    "NCHiveHome": {
        "id": 223,
        "name": "NCHiveHome",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_hive_index",
        "channel": "nc",
        "params": [
            "step"
        ]
    },
    "NCHiveWork": {
        "id": 224,
        "name": "NCHiveWork",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_hive_work",
        "channel": "nc",
        "params": []
    },
    "NCHiveUpgrade": {
        "id": 225,
        "name": "NCHiveUpgrade",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_hive_upgrade",
        "channel": "nc",
        "params": [
            "step"
        ]
    },
    "NCBeeUpgrade": {
        "id": 226,
        "name": "NCBeeUpgrade",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_hive_upgrade?act=bee",
        "channel": "nc",
        "params": [
            "id"
        ]
    },
    "NCHiveFeed": {
        "id": 227,
        "name": "NCHiveFeed",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_hive_restend",
        "channel": "nc",
        "params": [
            "free"
        ]
    },
    "NCHiveSale": {
        "id": 228,
        "name": "NCHiveSale",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_hive_sale",
        "channel": "nc",
        "params": [
            "num",
            "step"
        ]
    },
    "NCHiveHarvest": {
        "id": 229,
        "name": "NCHiveHarvest",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_hive_harvest",
        "channel": "nc",
        "params": []
    },
    "NCWorkHome": {
        "id": 230,
        "name": "NCWorkHome",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_work_index",
        "channel": "nc",
        "params": [
            "uid"
        ]
    },
    "NCWorkPlant": {
        "id": 231,
        "name": "NCWorkPlant",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_work_do",
        "channel": "nc",
        "params": [
            "recipe",
            "num"
        ]
    },
    "NCWorkHarvest": {
        "id": 232,
        "name": "NCWorkHarvest",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_work_harvest",
        "channel": "nc",
        "params": []
    },
    "NCWorkUpgrade": {
        "id": 233,
        "name": "NCWorkUpgrade",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_work_upgrade",
        "channel": "nc",
        "params": []
    },
    "NCWorkBuy": {
        "id": 234,
        "name": "NCWorkBuy",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_work_buy",
        "channel": "nc",
        "params": [
            "recipeid"
        ]
    },
    "NCWorkSendTimes": {
        "id": 235,
        "name": "NCWorkSendTimes",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_work_present",
        "channel": "nc",
        "params": [
            "appid",
            "353",
            "uins"
        ]
    },
    "NCWorkGetTimes": {
        "id": 236,
        "name": "NCWorkGetTimes",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_work_recieve",
        "channel": "nc",
        "params": [
            "index",
            "cmd",
            "uin"
        ]
    },
    "NCMyWorkList": {
        "id": 237,
        "name": "NCMyWorkList",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_work_productList",
        "channel": "nc",
        "params": []
    },
    "NCWorkSale": {
        "id": 238,
        "name": "NCWorkSale",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_work_sale",
        "channel": "nc",
        "params": [
            "id",
            "num"
        ]
    },
    "NCWorkFreeCD": {
        "id": 239,
        "name": "NCWorkFreeCD",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_work_freecd",
        "channel": "nc",
        "params": [
            "num"
        ]
    },
    "NCOrderHome": {
        "id": 240,
        "name": "NCOrderHome",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_order_index",
        "channel": "nc",
        "params": []
    },
    "NCOrderCancel": {
        "id": 241,
        "name": "NCOrderCancel",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_order_refresh",
        "channel": "nc",
        "params": [
            "level"
        ]
    },
    "NCOrderCommit": {
        "id": 242,
        "name": "NCOrderCommit",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_order_commit",
        "channel": "nc",
        "params": [
            "level"
        ]
    },
    "NCOrderFreeCD": {
        "id": 243,
        "name": "NCOrderFreeCD",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_order_freecd",
        "channel": "nc",
        "params": [
            "level",
            "num"
        ]
    },
    "NCUseTool": {
        "id": 244,
        "name": "NCUseTool",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_plant?mod=farmlandstatus&act=fertilize",
        "channel": "nc",
        "params": [
            "place",
            "tId",
            "__gact"
        ]
    },
    "FishHarvest": {
        "id": 245,
        "name": "FishHarvest",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_fish_harvest",
        "channel": "nc",
        "params": [
            "place",
            "index",
            "flag"
        ]
    },
    "GetFishList": {
        "id": 246,
        "name": "GetFishList",
        "url": null,
        "channel": "nc",
        "params": []
    },
    "BuyFish": {
        "id": 247,
        "name": "BuyFish",
        "url": "https://farm.qzone.qq.com/cgi-bin/cgi_fish_buy",
        "channel": "farm",
        "params": [
            "fid",
            "num"
        ]
    },
    "Unlock": {
        "id": 248,
        "name": "Unlock",
        "url": "https://farm.qzone.qq.com/cgi-bin/cgi_fish_unlock",
        "channel": "farm",
        "params": [
            "fid"
        ]
    },
    "MyFish": {
        "id": 249,
        "name": "MyFish",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_fish_index",
        "channel": "nc",
        "params": []
    },
    "FishSteal": {
        "id": 250,
        "name": "FishSteal",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_fish_steal",
        "channel": "nc",
        "params": [
            "place",
            "index",
            "flag",
            "2"
        ]
    },
    "NCDoBad": {
        "id": 251,
        "name": "NCDoBad",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_opt?mod=farmlandstatus&act=scatterSeed",
        "channel": "nc",
        "params": []
    },
    "SignHome": {
        "id": 252,
        "name": "SignHome",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_month_signin_home",
        "channel": "nc",
        "params": []
    },
    "SignDay": {
        "id": 253,
        "name": "SignDay",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_month_signin_day",
        "channel": "nc",
        "params": []
    },
    "SignDraw": {
        "id": 254,
        "name": "SignDraw",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_month_signin_draw",
        "channel": "nc",
        "params": [
            "id"
        ]
    },
    "FishRaise": {
        "id": 255,
        "name": "FishRaise",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_fish_plant",
        "channel": "nc",
        "params": [
            "fid"
        ]
    },
    "FishOpen": {
        "id": 256,
        "name": "FishOpen",
        "url": "https://farm.qzone.qq.com/cgi-bin/cgi_fish_register",
        "channel": "farm",
        "params": []
    },
    "FishStore": {
        "id": 257,
        "name": "FishStore",
        "url": "https://farm.qzone.qq.com/cgi-bin/cgi_fish_user_rep",
        "channel": "farm",
        "params": [
            "1",
            "buyway"
        ]
    },
    "OpenBlackLand": {
        "id": 258,
        "name": "OpenBlackLand",
        "url": "https://farm.qzone.qq.com/cgi-bin/cgi_farm_upgrade_black",
        "channel": "farm",
        "params": [
            "op"
        ]
    },
    "OpenGoldLand": {
        "id": 259,
        "name": "OpenGoldLand",
        "url": "https://farm.qzone.qq.com/cgi-bin/cgi_farm_upgrade_gold_land",
        "channel": "farm",
        "params": [
            "op"
        ]
    },
    "OpenPurpleLand": {
        "id": 260,
        "name": "OpenPurpleLand",
        "url": "https://farm.qzone.qq.com/cgi-bin/cgi_farm_upgrade_zi",
        "channel": "farm",
        "params": [
            "op"
        ]
    },
    "OpenBlueLand": {
        "id": 261,
        "name": "OpenBlueLand",
        "url": "https://farm.qzone.qq.com/cgi-bin/cgi_farm_upgrade_lan",
        "channel": "farm",
        "params": [
            "op"
        ]
    },
    "OpenBlackGoldLand": {
        "id": 262,
        "name": "OpenBlackGoldLand",
        "url": "https://farm.qzone.qq.com/cgi-bin/cgi_farm_upgrade_newblack",
        "channel": "farm",
        "params": [
            "op"
        ]
    },
    "NCGetBound": {
        "id": 263,
        "name": "NCGetBound",
        "url": null,
        "channel": "nc",
        "params": []
    },
    "NCSendBound": {
        "id": 264,
        "name": "NCSendBound",
        "url": null,
        "channel": "nc",
        "params": [
            "ids",
            "op"
        ]
    },
    "NCOpenBound": {
        "id": 265,
        "name": "NCOpenBound",
        "url": null,
        "channel": "nc",
        "params": [
            "ids",
            "op"
        ]
    },
    "FishSale": {
        "id": 266,
        "name": "FishSale",
        "url": "https://farm.qzone.qq.com/cgi-bin/cgi_fish_sale",
        "channel": "farm",
        "params": [
            "place",
            "fIds",
            "num",
            "flag",
            "single",
            "buyway",
            "1"
        ]
    }
};
export const MC_ACTIONS = {
    "GetMyPasture": {
        "id": 0,
        "name": "GetMyPasture",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_enter",
        "channel": "mc",
        "params": [
            "flag",
            "1",
            "newitem",
            "2"
        ]
    },
    "BuyAnimal": {
        "id": 1,
        "name": "BuyAnimal",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_buy_animal",
        "channel": "mc",
        "params": [
            "cId",
            "number",
            "cType"
        ]
    },
    "HarvestA": {
        "id": 2,
        "name": "HarvestA",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_harvest_product",
        "channel": "mc",
        "params": [
            "serial",
            "-1",
            "serialIndex",
            "1",
            "harvesttype",
            "2",
            "version"
        ]
    },
    "HarvestP": {
        "id": 3,
        "name": "HarvestP",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_harvest_product",
        "channel": "mc",
        "params": [
            "type",
            "-1",
            "harvesttype",
            "1",
            "version"
        ]
    },
    "MCVIPGift": {
        "id": 4,
        "name": "MCVIPGift",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_pasture_vip?act=daygift",
        "channel": "mc",
        "params": [
            "pays",
            "3"
        ]
    },
    "MCGetSprite": {
        "id": 5,
        "name": "MCGetSprite",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_pasture_sprite_garden?act=index",
        "channel": "mc",
        "params": [
            "0",
            "step",
            "id"
        ]
    },
    "MCSpriteRank": {
        "id": 6,
        "name": "MCSpriteRank",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_pasture_sprite_garden?act=rank",
        "channel": "mc",
        "params": []
    },
    "MCSpritePlay": {
        "id": 7,
        "name": "MCSpritePlay",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_pasture_sprite?act=play",
        "channel": "mc",
        "params": [
            "id",
            "1",
            "toolid",
            "spId"
        ]
    },
    "MCSpriteUseTool": {
        "id": 8,
        "name": "MCSpriteUseTool",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_pasture_sprite?act=upgrade",
        "channel": "mc",
        "params": [
            "id",
            "1",
            "tid",
            "num",
            "spId"
        ]
    },
    "MCSpritePK": {
        "id": 9,
        "name": "MCSpritePK",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_pasture_sprite?act=newpk",
        "channel": "mc",
        "params": [
            "type",
            "1",
            "team",
            "stage"
        ]
    },
    "MCSpriteBag": {
        "id": 10,
        "name": "MCSpriteBag",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_farm_get_virtualtools",
        "channel": "mc",
        "params": [
            "appid",
            "358"
        ]
    },
    "MCSpriteBuyTool": {
        "id": 11,
        "name": "MCSpriteBuyTool",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_pasture_sprite?act=shop",
        "channel": "mc",
        "params": [
            "toolid",
            "payid"
        ]
    },
    "MCGetSpritePKHome": {
        "id": 12,
        "name": "MCGetSpritePKHome",
        "url": null,
        "channel": "mc",
        "params": []
    },
    "MCSpritePKRank": {
        "id": 13,
        "name": "MCSpritePKRank",
        "url": null,
        "channel": "mc",
        "params": []
    },
    "MCDoSpritePKHome": {
        "id": 14,
        "name": "MCDoSpritePKHome",
        "url": null,
        "channel": "mc",
        "params": [
            "fuin"
        ]
    },
    "MCGetPKGift": {
        "id": 15,
        "name": "MCGetPKGift",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_pasture_sprite?act=pkgift",
        "channel": "mc",
        "params": [
            "id"
        ]
    },
    "MCHitCan": {
        "id": 16,
        "name": "MCHitCan",
        "url": "https://nc.qzone.qq.com/cgi-bin/exchange?act=2219002",
        "channel": "mc",
        "params": [
            "type",
            "1"
        ]
    },
    "MCHitCanHome": {
        "id": 17,
        "name": "MCHitCanHome",
        "url": "https://nc.qzone.qq.com/cgi-bin/query?act=2219001",
        "channel": "mc",
        "params": []
    },
    "MCFreeSPHome": {
        "id": 18,
        "name": "MCFreeSPHome",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_pasture_kingdoms_activity?act=a17index",
        "channel": "mc",
        "params": []
    },
    "MCFreeSPGet": {
        "id": 19,
        "name": "MCFreeSPGet",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_pasture_kingdoms_activity?act=a17draw",
        "channel": "mc",
        "params": [
            "opt",
            "1"
        ]
    },
    "GetMCFriend": {
        "id": 20,
        "name": "GetMCFriend",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_farm_getFriendList?mod=friend",
        "channel": "mc",
        "params": [
            "user",
            "true",
            "mc"
        ]
    },
    "GetMyHigh": {
        "id": 21,
        "name": "GetMyHigh",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_pasture_high_animal_index",
        "channel": "mc",
        "params": [
            "uId",
            "regist",
            "uin"
        ]
    },
    "BuyHighFeed": {
        "id": 22,
        "name": "BuyHighFeed",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_pasture_high_animal_buy",
        "channel": "mc",
        "params": [
            "id",
            "num",
            "type"
        ]
    },
    "HarvestHigh": {
        "id": 23,
        "name": "HarvestHigh",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_pasture_high_animal_harvest",
        "channel": "mc",
        "params": [
            "aid",
            "index"
        ]
    },
    "FeedHigh": {
        "id": 24,
        "name": "FeedHigh",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_pasture_high_animal_feed",
        "channel": "mc",
        "params": [
            "aid",
            "index"
        ]
    },
    "SaleHigh": {
        "id": 25,
        "name": "SaleHigh",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_pasture_high_animal_sale",
        "channel": "mc",
        "params": [
            "id",
            "num"
        ]
    },
    "HelpHigh": {
        "id": 26,
        "name": "HelpHigh",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_pasture_high_animal_help",
        "channel": "mc",
        "params": [
            "uId",
            "aid",
            "index",
            "uin"
        ]
    },
    "HighUseTool": {
        "id": 27,
        "name": "HighUseTool",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_pasture_high_animal_use",
        "channel": "mc",
        "params": [
            "aid",
            "index",
            "num"
        ]
    },
    "GetMCXunBaoHome": {
        "id": 28,
        "name": "GetMCXunBaoHome",
        "url": "https://nc.qzone.qq.com/cgi-bin/query?act=2020001",
        "channel": "mc",
        "params": []
    },
    "MCXunBaoDig": {
        "id": 29,
        "name": "MCXunBaoDig",
        "url": "https://nc.qzone.qq.com/cgi-bin/exchange?act=2020002",
        "channel": "mc",
        "params": [
            "index"
        ]
    },
    "MCXunBaoHarvest": {
        "id": 30,
        "name": "MCXunBaoHarvest",
        "url": "https://nc.qzone.qq.com/cgi-bin/exchange?act=2020003",
        "channel": "mc",
        "params": [
            "index"
        ]
    },
    "SignHomeMC": {
        "id": 31,
        "name": "SignHomeMC",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_pasture_month_signin_home?act=2064001",
        "channel": "mc",
        "params": []
    },
    "SignDayMC": {
        "id": 32,
        "name": "SignDayMC",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_pasture_month_signin_day?act=2064002",
        "channel": "mc",
        "params": []
    },
    "SignDrawMC": {
        "id": 33,
        "name": "SignDrawMC",
        "url": "https://nc.qzone.qq.com/cgi-bin/cgi_pasture_month_signin_draw?act=2064003",
        "channel": "mc",
        "params": [
            "id"
        ]
    },
    "GetTreeHome": {
        "id": 34,
        "name": "GetTreeHome",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_bird_index?act=index",
        "channel": "mc",
        "params": [
            "ownerId"
        ]
    },
    "GetTreeGift": {
        "id": 35,
        "name": "GetTreeGift",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_bird_index?act=xs",
        "channel": "mc",
        "params": []
    },
    "BirdLevelUp": {
        "id": 36,
        "name": "BirdLevelUp",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_bird_index?act=lvup",
        "channel": "mc",
        "params": [
            "id"
        ]
    },
    "TreeLevelUp": {
        "id": 37,
        "name": "TreeLevelUp",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_bird_index?act=treelv",
        "channel": "mc",
        "params": []
    },
    "BirdHarvest": {
        "id": 38,
        "name": "BirdHarvest",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_bird_index?act=harvest",
        "channel": "mc",
        "params": [
            "id"
        ]
    },
    "BirdSale": {
        "id": 39,
        "name": "BirdSale",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_bird_index?act=sale",
        "channel": "mc",
        "params": [
            "id",
            "num"
        ]
    },
    "BirdWork": {
        "id": 40,
        "name": "BirdWork",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_bird_index?act=work",
        "channel": "mc",
        "params": [
            "id"
        ]
    },
    "BirdBuy": {
        "id": 41,
        "name": "BirdBuy",
        "url": null,
        "channel": "mc",
        "params": []
    },
    "BirdBuyPiece": {
        "id": 42,
        "name": "BirdBuyPiece",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_bird_index?act=buypiece",
        "channel": "mc",
        "params": [
            "num"
        ]
    },
    "HelpBirdHarvest": {
        "id": 43,
        "name": "HelpBirdHarvest",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_bird_index?act=fget",
        "channel": "mc",
        "params": []
    },
    "HelpBirdWork": {
        "id": 44,
        "name": "HelpBirdWork",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_bird_index?act=fput",
        "channel": "mc",
        "params": [
            "fuin"
        ]
    },
    "BirdBag": {
        "id": 45,
        "name": "BirdBag",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_bird_index?act=rep",
        "channel": "mc",
        "params": []
    },
    "BirdHelpList": {
        "id": 46,
        "name": "BirdHelpList",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_farm_getstatus_filter",
        "channel": "mc",
        "params": [
            "friend_uids",
            "friend_uins",
            "op"
        ]
    },
    "GetMCHelp": {
        "id": 47,
        "name": "GetMCHelp",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_get_Exp",
        "channel": "mc",
        "params": [
            "uidlist",
            "optflag",
            "expflag",
            "0"
        ]
    },
    "Steal": {
        "id": 48,
        "name": "Steal",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_steal_product",
        "channel": "mc",
        "params": [
            "type",
            "-1",
            "version",
            "1"
        ]
    },
    "ClearDejecta": {
        "id": 49,
        "name": "ClearDejecta",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_help_pasture",
        "channel": "mc",
        "params": [
            "type",
            "2",
            "pos",
            "num"
        ]
    },
    "KillMosquito": {
        "id": 50,
        "name": "KillMosquito",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_help_pasture",
        "channel": "mc",
        "params": [
            "type",
            "1",
            "pos",
            "num"
        ]
    },
    "MCMyHistory": {
        "id": 51,
        "name": "MCMyHistory",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_get_rep_history",
        "channel": "mc",
        "params": []
    },
    "GetAnimals": {
        "id": 52,
        "name": "GetAnimals",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_get_animals",
        "channel": "mc",
        "params": []
    },
    "Post": {
        "id": 53,
        "name": "Post",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_post_product",
        "channel": "mc",
        "params": [
            "serial",
            "-1",
            "uId",
            "nick"
        ]
    },
    "MCGetBag": {
        "id": 54,
        "name": "MCGetBag",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_get_package",
        "channel": "mc",
        "params": []
    },
    "MCGetStorage": {
        "id": 55,
        "name": "MCGetStorage",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_get_repertory?target=animal",
        "channel": "mc",
        "params": []
    },
    "SaleAnimal": {
        "id": 56,
        "name": "SaleAnimal",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_sale_product",
        "channel": "mc",
        "params": [
            "cId",
            "num"
        ]
    },
    "SaleAllAnimal": {
        "id": 57,
        "name": "SaleAllAnimal",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_sale_product",
        "channel": "mc",
        "params": [
            "saleAll",
            "1"
        ]
    },
    "MCCheckGifts": {
        "id": 58,
        "name": "MCCheckGifts",
        "url": null,
        "channel": "hydra",
        "params": []
    },
    "MCRecvNewGifts": {
        "id": 59,
        "name": "MCRecvNewGifts",
        "url": "https://hydra.qzone.qq.com/cgi-bin/freegift/freegift_take",
        "disabled": true,
        "channel": "hydra",
        "params": [
            "uin",
            "appid",
            "358",
            "action",
            "id_list",
            "cb",
            "1"
        ]
    },
    "MCFullBag": {
        "id": 60,
        "name": "MCFullBag",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_pasture_altas_fudai",
        "channel": "mc",
        "params": [
            "type"
        ]
    },
    "MCSendGifts": {
        "id": 61,
        "name": "MCSendGifts",
        "url": "https://hydra.qzone.qq.com/cgi-bin/freegift/freegift_send",
        "disabled": true,
        "channel": "hydra",
        "params": [
            "appid",
            "358",
            "freegift_id",
            "friends",
            "uin",
            "cb",
            "1"
        ]
    },
    "MCAcceptTask": {
        "id": 62,
        "name": "MCAcceptTask",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_up_task",
        "channel": "mc",
        "params": ["act"]
    },
    "MCUpdateTask": {
        "id": 63,
        "name": "MCUpdateTask",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_up_task",
        "channel": "mc",
        "params": ["act"]
    },
    "AddFood": {
        "id": 64,
        "name": "AddFood",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_feed_food",
        "channel": "mc",
        "params": [
            "foodnum",
            "type",
            "0"
        ]
    },
    "MCVIP": {
        "id": 65,
        "name": "MCVIP",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_accept_gift",
        "channel": "mc",
        "params": []
    },
    "LockAnimal": {
        "id": 66,
        "name": "LockAnimal",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_get_repertory",
        "channel": "mc",
        "params": [
            "target",
            "cId",
            "locktype",
            "1"
        ]
    },
    "MCGetBooksGift": {
        "id": 67,
        "name": "MCGetBooksGift",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_pasture_bookgift_accept",
        "channel": "mc",
        "params": [
            "sid",
            "g_tk",
            "platform",
            "1"
        ]
    },
    "MCCheckBooksList": {
        "id": 68,
        "name": "MCCheckBooksList",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_pasture_bookgift_list",
        "channel": "mc",
        "params": []
    },
    "RaiseCub": {
        "id": 69,
        "name": "RaiseCub",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_raise_cub",
        "channel": "mc",
        "params": [
            "number",
            "type"
        ]
    },
    "SaleCub": {
        "id": 70,
        "name": "SaleCub",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_sale_cub",
        "channel": "mc",
        "params": [
            "id",
            "num",
            "type",
            "1"
        ]
    },
    "SaleAllCub": {
        "id": 71,
        "name": "SaleAllCub",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_sale_cub",
        "channel": "mc",
        "params": [
            "type",
            "0"
        ]
    },
    "CheckWoPe": {
        "id": 72,
        "name": "CheckWoPe",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_up_animalhouse",
        "channel": "mc",
        "params": [
            "type",
            "act",
            "level"
        ]
    },
    "OpenWoPe": {
        "id": 73,
        "name": "OpenWoPe",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_up_animalhouse",
        "channel": "mc",
        "params": [
            "type"
        ]
    },
    "BuyFood": {
        "id": 74,
        "name": "BuyFood",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_buy_food",
        "channel": "mc",
        "params": [
            "tId",
            "1",
            "foodnum"
        ]
    },
    "AddFriendFood": {
        "id": 75,
        "name": "AddFriendFood",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_feed_food",
        "channel": "mc",
        "params": [
            "foodnum",
            "type",
            "0",
            "nick",
            "uId"
        ]
    },
    "MCItems": {
        "id": 76,
        "name": "MCItems",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_get_items",
        "channel": "mc",
        "params": []
    },
    "MyMCItems": {
        "id": 77,
        "name": "MyMCItems",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_get_useritem",
        "channel": "mc",
        "params": []
    },
    "MCBuyItem": {
        "id": 78,
        "name": "MCBuyItem",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_buy_item",
        "channel": "mc",
        "params": [
            "yellow",
            "0",
            "skinBool",
            "itemId",
            "msgBool"
        ]
    },
    "MCBooksShare": {
        "id": 79,
        "name": "MCBooksShare",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_pasture_bookgift_share",
        "channel": "mc",
        "params": [
            "act",
            "id"
        ]
    },
    "MCBeforeSign": {
        "id": 80,
        "name": "MCBeforeSign",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_pasture_login_click",
        "channel": "mc",
        "params": [
            "v",
            "1"
        ]
    },
    "MCSign": {
        "id": 81,
        "name": "MCSign",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_pasture_signin_new",
        "channel": "mc",
        "params": [
            "flag",
            "2",
            "pid",
            "0",
            "yellow",
            "1",
            "v",
            "days"
        ]
    },
    "MCHBookHome": {
        "id": 82,
        "name": "MCHBookHome",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_new_handbox",
        "channel": "mc",
        "params": [
            "act",
            "uin"
        ]
    },
    "MCHBookExchange": {
        "id": 83,
        "name": "MCHBookExchange",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_new_handbox",
        "channel": "mc",
        "params": [
            "act",
            "type",
            "zj_index",
            "tj_index",
            "level",
            "id"
        ]
    },
    "MCHBookOpenPai": {
        "id": 84,
        "name": "MCHBookOpenPai",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_new_handbox",
        "channel": "mc",
        "params": [
            "act",
            "type"
        ]
    },
    "MCHBookOpenBox": {
        "id": 85,
        "name": "MCHBookOpenBox",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_new_handbox",
        "channel": "mc",
        "params": [
            "act",
            "type",
            "zj_index",
            "tj_index",
            "gift_type",
            "id"
        ]
    },
    "MCHBookBuy": {
        "id": 86,
        "name": "MCHBookBuy",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_new_handbox",
        "channel": "mc",
        "params": [
            "act",
            "num"
        ]
    },
    "MCHBookDian": {
        "id": 87,
        "name": "MCHBookDian",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_new_handbox",
        "channel": "mc",
        "params": [
            "act",
            "zj_index",
            "tj_index",
            "type"
        ]
    },
    "MCListen": {
        "id": 88,
        "name": "MCListen",
        "url": null,
        "channel": "mc",
        "params": []
    },
    "MCBlogToday": {
        "id": 89,
        "name": "MCBlogToday",
        "url": null,
        "channel": "mc",
        "params": [
            "src",
            "358",
            "op"
        ]
    },
    "MCGetGift": {
        "id": 90,
        "name": "MCGetGift",
        "url": null,
        "channel": "mc",
        "params": [
            "id"
        ]
    },
    "MCReSearch": {
        "id": 91,
        "name": "MCReSearch",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_pasture_research",
        "channel": "mc",
        "params": [
            "aid",
            "target",
            "action",
            "index"
        ]
    },
    "MCAnimalDonate": {
        "id": 92,
        "name": "MCAnimalDonate",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_donate_animal",
        "channel": "mc",
        "params": [
            "serial"
        ]
    },
    "MCTool": {
        "id": 93,
        "name": "MCTool",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_get_toollist",
        "channel": "mc",
        "params": []
    },
    "MCUseTool": {
        "id": 94,
        "name": "MCUseTool",
        "url": "https://mc.qzone.qq.com/cgi-bin/cgi_feedcan",
        "channel": "mc",
        "params": [
            "tid",
            "serial"
        ]
    }
};
export const ACTION_REGISTRY_STATS = {
    ncCount: Object.keys(NC_ACTIONS).length,
    mcCount: Object.keys(MC_ACTIONS).length,
    total: Object.keys(NC_ACTIONS).length + Object.keys(MC_ACTIONS).length,
};
