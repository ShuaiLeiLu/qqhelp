// Shark 6.5 named function records; module initialization and host I/O are kept separate.
import tables from './tables.json' with { type: 'json' };
const { jlshopdata, dayCfdata, duanCfdata, dayConfrontJSON, duanConfrontJSON, rankConfrontJSON, goldtreeConfig, speedtoolConfig, spritedata, confdata, tcdata, ydflrwexc, qualities, features, belong, moods, natures, CultivateArr, MainAttr } = tables;
export async function familyRound({ player, time, cache, logger, utils, delay, request, animaldata, vtooldata, MC_ShsgModule, jlqy_expire_time, Date, withTreasury, activities, state, operation = "full" }) {
    const { sgactTime, sgtaskconf, sgshopconf, jllhconf, jlqyConfig } = activities;
    let sleep, mysprite = [], mytool = {}, btrewardinfo, battlesprite, seasonrecord, jlqyinfo;
    let battleinfo = state.battleinfo;
    if (operation === "open_fudai") {
        await openLuckyBags();
        return 0;
    }
    if (operation === "sponsor_and_daily") {
        await getsponsorbox();
        await getdailytask();
        return 0;
    }
    await familyMissionAndStore();
    return sleep[0];
    async function openLuckyBags() {
        let vtool = await actpost("获取牧场仓库福袋信息", "", "{!nc}cgi_farm_get_virtualtools", { appid: 358 });
        if (vtool?.ecode == 0) {
            let fudai = [];
            let fd_show = [];
            for (let item of vtool["virtualtool"]) {
                if (/福袋$/.test(item["name"])) {
                    fudai.push(item);
                    fd_show.push(item["name"] + "x" + item["num"]);
                }
            }
            logger.log("获取成功" + (fd_show.length > 0 ? "[" + fd_show.join(" ") + "]" : ""));
            for (let item of fudai) {
                let fdnum = item["num"];
                while (fdnum >= 10) {
                    if ((await toopenfd(item, 10)).isok) {
                        fdnum -= 10;
                    }
                    else {
                        break;
                    }
                }
                if (fdnum > 0) {
                    await toopenfd(item, fdnum);
                }
            }
        }
        else {
            if ("direction" in vtool) {
                logger.error("获取失败[" + vtool.direction + "]");
            }
            else {
                logger.error("获取失败");
            }
        }
    }
    async function familyMissionAndStore() {
        sleep = [3600];
        let wh = 12;
        let w4 = -1;
        if (player.rule.work_hour) {
            if (/^[！!]?([1-9]|1\d|2[0-2])(\|四=([1-9]|1\d|2[0-2]))?$/.test(player.rule.work_hour)) {
                if (!/^[！!]/.test(player.rule.work_hour)) {
                    let arr = player.rule.work_hour.split("|");
                    if (arr.length == 2) {
                        w4 = Number(arr[1].split("=")[1]);
                    }
                    wh = Number(arr[0]);
                }
            }
            else {
                logger.error("执行时间输入有误[" + player.rule.work_hour + "]");
                return;
            }
        }
        let begin_hour = wh;
        let now = new Date(time.getString());
        let week = now.getDay() || 7;
        let hour = now.getHours();
        let today = fmtdt(now).split(/\s/)[0];
        if (week == 4 && w4 > -1) {
            begin_hour = w4;
        }
        if (hour < begin_hour) {
            let next_t = new Date(time.getString());
            next_t.setHours(hour, 0, 0, 0);
            next_t.setTime(next_t.getTime() + 3630 * 1000);
            let t_sleep = Math.trunc((next_t.getTime() - now.getTime()) / 1000);
            sleep.push(t_sleep);
            logger.log("未到设定时间[" + begin_hour + "点]");
            return;
        }
        let jlgoods = [];
        if (Array.isArray(player.rule.jingling_shop)) {
            jlgoods = player.rule.jingling_shop;
        }
        let mychoice1 = [];
        if (player.rule.hysprite_list) {
            if (/^[！!]?\d+([.,;，；]\d+)*$/.test(player.rule.hysprite_list)) {
                if (!/^[！!]/.test(player.rule.hysprite_list)) {
                    let arr = player.rule.hysprite_list.split(/[.,;，；]+/).map(Number);
                    for (let i = 0; i < arr.length; i++) {
                        if (mychoice1.indexOf(arr[i]) == -1) {
                            mychoice1.push(arr[i]);
                        }
                    }
                }
            }
            else {
                logger.error("输入有误[" + player.rule.hysprite_list + "]");
                return;
            }
        }
        let mychoice2 = [];
        if (player.rule.bycsprite_list) {
            if (/^[！!]?\d+([.,;，；]\d+)*$/.test(player.rule.bycsprite_list)) {
                if (!/^[！!]/.test(player.rule.bycsprite_list)) {
                    let arr = player.rule.bycsprite_list.split(/[.,;，；]+/).map(Number);
                    for (let i = 0; i < arr.length; i++) {
                        if (mychoice2.indexOf(arr[i]) == -1) {
                            mychoice2.push(arr[i]);
                        }
                    }
                }
            }
            else {
                logger.error("输入有误[" + player.rule.bycsprite_list + "]");
                return;
            }
        }
        let jzgoods = [];
        if (player.rule.shop_exc) {
            if (!/^[！!]/.test(player.rule.shop_exc)) {
                let arr = player.rule.shop_exc.split(/[.,;，；]+/);
                for (let i = 0; i < arr.length; i++) {
                    if (jzgoods.indexOf(arr[i]) == -1) {
                        jzgoods.push(arr[i]);
                    }
                }
            }
        }
        let sgshopchoice = [];
        if (player.rule.shiguang_exc) {
            if (/^[！!]?\d+([.,;，；]\d+)*$/.test(player.rule.shiguang_exc)) {
                if (!/^[！!]/.test(player.rule.shiguang_exc)) {
                    let arr = player.rule.shiguang_exc.split(/[.,;，；]+/).map(Number);
                    for (let i = 0; i < arr.length; i++) {
                        if (arr[i] >= 1 && arr[i] <= sgshopconf.length + 1) {
                            if (sgshopchoice.indexOf(arr[i]) == -1) {
                                sgshopchoice.push(arr[i]);
                            }
                        }
                        else {
                            logger.error("输入有误[" + player.rule.shiguang_exc + "]");
                            return;
                        }
                    }
                }
            }
            else {
                logger.error("输入有误[" + player.rule.shiguang_exc + "]");
                return;
            }
        }
        let pkjl = [[0, 0, 0, 0, 0, 0], [0, 0, 0, 0, 0, 0], [0, 0, 0, 0, 0, 0]];
        if (player.rule.pk_jl1) {
            if (/^[！!]?\d+([.,;，；]\d+)*$/.test(player.rule.pk_jl1)) {
                if (!/^[！!]/.test(player.rule.pk_jl1)) {
                    let arr = player.rule.pk_jl1.split(/[.,;，；]+/).map(Number);
                    let n = 0;
                    for (let i = 0; i < arr.length; i++) {
                        if (n < pkjl[0].length && !pkjl[0].includes(arr[i])) {
                            pkjl[0][n] = arr[i];
                            n += 1;
                        }
                    }
                }
            }
            else {
                logger.error("输入有误[" + player.rule.pk_jl1 + "]");
                return;
            }
        }
        if (player.rule.pk_jl2) {
            if (/^[！!]?\d+([.,;，；]\d+)*$/.test(player.rule.pk_jl2)) {
                if (!/^[！!]/.test(player.rule.pk_jl2)) {
                    let arr = player.rule.pk_jl2.split(/[.,;，；]+/).map(Number);
                    let n = 0;
                    for (let i = 0; i < arr.length; i++) {
                        if (n < pkjl[1].length && !pkjl[1].includes(arr[i])) {
                            pkjl[1][n] = arr[i];
                            n += 1;
                        }
                    }
                }
            }
            else {
                logger.error("输入有误[" + player.rule.pk_jl2 + "]");
                return;
            }
        }
        if (player.rule.pk_jl3) {
            if (/^[！!]?\d+([.,;，；]\d+)*$/.test(player.rule.pk_jl3)) {
                if (!/^[！!]/.test(player.rule.pk_jl3)) {
                    let arr = player.rule.pk_jl3.split(/[.,;，；]+/).map(Number);
                    let n = 0;
                    for (let i = 0; i < arr.length; i++) {
                        if (n < pkjl[2].length && !pkjl[2].includes(arr[i])) {
                            pkjl[2][n] = arr[i];
                            n += 1;
                        }
                    }
                }
            }
            else {
                logger.error("输入有误[" + player.rule.pk_jl3 + "]");
                return;
            }
        }
        let btjl_check = [];
        let btjl = [[0, 0, 0, 0, 0, 0], [0, 0, 0, 0, 0, 0], [0, 0, 0, 0, 0, 0]];
        if (player.rule.bt_jl1) {
            if (/^[！!]?\d+([.,;，；]\d+)*$/.test(player.rule.bt_jl1)) {
                if (!/^[！!]/.test(player.rule.bt_jl1)) {
                    let arr = player.rule.bt_jl1.split(/[.,;，；]+/).map(Number);
                    let n = 0;
                    for (let i = 0; i < arr.length; i++) {
                        if (n < btjl[0].length && !btjl_check.includes(arr[i])) {
                            btjl[0][n] = arr[i];
                            btjl_check.push(arr[i]);
                            n += 1;
                        }
                        else {
                            logger.error("不能上阵相同精灵[" + player.rule.bt_jl1 + "]");
                            return;
                        }
                    }
                }
            }
            else {
                logger.error("输入有误[" + player.rule.bt_jl1 + "]");
                return;
            }
        }
        if (player.rule.bt_jl2) {
            if (/^[！!]?\d+([.,;，；]\d+)*$/.test(player.rule.bt_jl2)) {
                if (!/^[！!]/.test(player.rule.bt_jl2)) {
                    let arr = player.rule.bt_jl2.split(/[.,;，；]+/).map(Number);
                    let n = 0;
                    for (let i = 0; i < arr.length; i++) {
                        if (n < btjl[1].length && !btjl_check.includes(arr[i])) {
                            btjl[1][n] = arr[i];
                            btjl_check.push(arr[i]);
                            n += 1;
                        }
                        else {
                            logger.error("不能上阵相同精灵[" + player.rule.bt_jl2 + "]");
                            return;
                        }
                    }
                }
            }
            else {
                logger.error("输入有误[" + player.rule.bt_jl2 + "]");
                return;
            }
        }
        if (player.rule.bt_jl3) {
            if (/^[！!]?\d+([.,;，；]\d+)*$/.test(player.rule.bt_jl3)) {
                if (!/^[！!]/.test(player.rule.bt_jl3)) {
                    let arr = player.rule.bt_jl3.split(/[.,;，；]+/).map(Number);
                    let n = 0;
                    for (let i = 0; i < arr.length; i++) {
                        if (n < btjl[2].length && !btjl_check.includes(arr[i])) {
                            btjl[2][n] = arr[i];
                            btjl_check.push(arr[i]);
                            n += 1;
                        }
                        else {
                            logger.error("不能上阵相同精灵[" + player.rule.bt_jl3 + "]");
                            return;
                        }
                    }
                }
            }
            else {
                logger.error("输入有误[" + player.rule.bt_jl3 + "]");
                return;
            }
        }
        let taskkey = {
            "升级": [0],
            "训练": [0],
            "玩耍": [0],
            "提升": [0],
            "罐头": [0],
            "培训": [0]
        };
        mytool = {
            395: { name: "精灵升级药水(小)", num: 0 },
            396: { name: "精灵升级药水(中)", num: 0 },
            397: { name: "精灵升级药水(大)", num: 0 },
            398: { name: "普通训练糖果", num: 0 },
            399: { name: "高级训练糖果", num: 0 },
            400: { name: "普通精灵玩具", num: 0 },
            401: { name: "中级精灵玩具", num: 0 },
            402: { name: "精致精灵玩具", num: 0 },
            403: { name: "精灵升级药水(小)x10", num: 0 },
            404: { name: "精灵升级药水(中)x10", num: 0 },
            405: { name: "精灵升级药水(大)x10", num: 0 },
            426: { name: "花园雨露(小)", num: 0 },
            427: { name: "花园雨露(中)", num: 0 },
            428: { name: "花园雨露(大)", num: 0 },
            472: { name: "精灵初级技能书", num: 0 },
            473: { name: "精灵中级技能书", num: 0 },
            474: { name: "精灵高级技能书", num: 0 },
            475: { name: "精灵超级技能书", num: 0 },
            476: { name: "精灵技能遗忘书", num: 0 },
            2031: { name: "初级进修辅导书", num: 0 },
            2032: { name: "高级进修辅导书", num: 0 },
            2271: { name: "普通能力药水", num: 0 },
            2272: { name: "高级能力药水", num: 0 },
            2276: { name: "应援棒", num: 0 },
            2277: { name: "灯牌", num: 0 },
            2281: { name: "幸运礼券", num: 0 },
            2274: { name: "普通天赋书", num: 0 },
            2286: { name: "高级天赋书", num: 0 },
            828: { name: "免费对抗次数", num: 0 },
            829: { name: "对战次数", num: 0 },
            830: { name: "阵法刷新卡", num: 0 },
            831: { name: "对抗令牌(小)", num: 0 },
            832: { name: "对抗令牌(大)", num: 0 },
            833: { name: "鼓舞药水(小)", num: 0 },
            834: { name: "鼓舞药水(大)", num: 0 },
            835: { name: "持久药水(小)", num: 0 },
            836: { name: "持久药水(大)", num: 0 },
            837: { name: "积分保护药剂(小)", num: 0 },
            838: { name: "积分保护药剂(大)", num: 0 },
            839: { name: "火阵", desc: "主动挑战时对抗分数增加20%，被挑战时对抗分数减少20%", num: 0 },
            840: { name: "冰阵", desc: "主动挑战时对抗分数减少20%，被挑战时对抗分数增加20%", num: 0 },
            841: { name: "风阵", desc: "主动挑战时对抗分数增加10%，被挑战时对抗分数减少10%", num: 0 },
            842: { name: "雷阵", desc: "主动挑战时对抗分数减少10%，被挑战时对抗分数增加10%", num: 0 },
            2820: { name: "花园精华", num: 0 },
            2959: { name: "小鱼苗", num: 0 },
            2960: { name: "宠物时代", num: 0 },
            2963: { name: "星辉硬币", num: 0 },
            2964: { name: "命运硬币", num: 0 },
            2982: { name: "竞技币", num: 0 },
            2983: { name: "万能币", num: 0 }
        };
        if (player.rule.linshi) {
            await actpost("摇一摇农场摇钱树", "", "{!nc}cgi_farm_family", { act: "shaketree", shake_type: "exchange" });
            await actpost("领取手农周礼包", "", "{!nc}act_ios_weekshop", {
                act: "weekgift_get",
                platform: player.platform,
                version: player.version
            });
            await actpost("一键收取老农罐头工坊", "", "{!mc}cgi_pasture_kingdoms", { act: "modmultifunc", opt: 6 });
        }
        if (player.rule.openfudai)
            await openLuckyBags();
        let contribution = 0;
        let shop_draw_limit = 20;
        let memberMax = 0;
        let fw_conf = {
            "1": 5,
            "2": 5,
            "3": 5,
            "4": 5,
            "5": 10
        };
        let family = await actpost("获取", "家族信息", "{!mc}cgi_pasture_family", { act: "index" });
        if (("family" in family) && "family_id" in family["family"]) {
            contribution = family["my"]["contribution"];
            switch (family["family"]["shop_lv"]) {
                case 1:
                    shop_draw_limit = 3;
                    break;
                case 2:
                    shop_draw_limit = 5;
                    break;
                case 3:
                    shop_draw_limit = 8;
                    break;
                case 4:
                    shop_draw_limit = 12;
                    break;
                case 5:
                    shop_draw_limit = 16;
                    break;
                case 6:
                    shop_draw_limit = 20;
                    break;
            }
            let effect = 0;
            for (let i = 1; i <= family["family"]["rep_lv"]; i++) {
                effect += fw_conf[i];
            }
            memberMax = 30 + (family["family"]["lv"] - 1) * 5 + effect;
            logger.log("获取成功[个人贡献:" + contribution + ",商店等级:" + family["family"]["shop_lv"] + "]");
        }
        else {
            if ("direction" in family) {
                logger.error("获取失败[" + family.direction + "]");
            }
            else {
                logger.error("获取失败[未加入牧场家族]");
            }
            return;
        }
        let tmp_t = new Date(time.getString());
        tmp_t.setHours(0, 0, 0, 0);
        if (family["my"]["sign_ts"] * 1000 < tmp_t.getTime()) {
            let sign_id = player.rule.family_sign;
            if (sign_id == 1 || sign_id == 2) {
                let sign = await actpost("签到", "-" + (sign_id == 1 ? "普通" : "粮票"), "{!mc}cgi_pasture_family", {
                    act: "sign",
                    id: sign_id
                });
                if (("ecode" in sign) && sign["ecode"] == 0) {
                    logger.log("签到成功");
                }
                else {
                    if ("direction" in sign) {
                        logger.error("签到失败[" + sign.direction + "]");
                    }
                    else {
                        logger.error("签到失败");
                    }
                }
            }
        }
        if (player.rule.sponsorbox_get) {
            let sponsor = await getsponsorbox();
            if (player.rule.sponsorbox_get == 2) {
                for (let item in sponsor) {
                    await sellsponsorbox(item, sponsor[item]);
                }
            }
        }
        if (player.rule.dailygift_get) {
            await getdailytask();
        }
        if (player.rule.jingling_release?.length > 0) {
            let ck_sprite = await actpost("获取", "精灵仓库信息", "{!mc}cgi_pasture_sprite_garden", {
                act: "rep",
                id: 2
            });
            if (ck_sprite?.ecode == 0) {
                logger.log("获取成功");
                for (let item of ck_sprite?.repSpriteData) {
                    let sp = {
                        opt_id: item["opt_id"],
                        name: spritedata[item["spriteId"]]["name"],
                        sid: item["spriteId"],
                        quality: item["quality"],
                        quality_desc: qualities[9010 - item["quality"]],
                        lv: item["spriteLV"],
                        sex: item["sex"],
                        sex_desc: item["sex"] == 1 ? "公" : "母"
                    };
                    if (player.rule.jingling_release.includes(item["quality"])) {
                        let getgift = await actpost("获取放生奖励", "", "{!mc}cgi_pasture_sprite", {
                            act: "play",
                            id: 2,
                            spId: item["opt_id"]
                        });
                        if (getgift?.ecode == 0) {
                            let p_desc = ["精灵升级药水(小)", "普通训练糖果", "普通精灵玩具", "灵果-" + sp["name"], "小鱼苗", "萌宠时代", "金钻"];
                            let rw = [0, 0, 0, 0, 0, 0, 0];
                            if ("expTool" in getgift) {
                                rw[0] = getgift["expTool"];
                            }
                            if ("playTool" in getgift) {
                                rw[1] = getgift["playTool"];
                            }
                            if ("practiseTool" in getgift) {
                                rw[2] = getgift["practiseTool"];
                            }
                            if ("suipian" in getgift) {
                                rw[3] = getgift["suipian"];
                            }
                            for (let ret of getgift.ret_items) {
                                if (ret["id"] == 2959) {
                                    rw[4] = ret["num"];
                                }
                                if (ret["id"] == 2960) {
                                    rw[5] = ret["num"];
                                }
                            }
                            if ("ret_gold" in getgift) {
                                rw[6] = getgift["ret_gold"];
                            }
                            let pkg = rw.map((a, b) => p_desc[b] + "x" + a);
                            let jlrelease = await actpost("放生-" + sp["name"] + "(id:" + sp["opt_id"] + ",品质:" + sp["quality_desc"] + ",LV:" + sp["lv"] + ")", "", "{!mc}cgi_pasture_sprite", {
                                act: "play",
                                tips: 1,
                                id: 2,
                                spId: item["opt_id"]
                            });
                            if (jlrelease?.ecode == 0) {
                                logger.log("放生成功[" + pkg.join(",") + "]");
                                if (player.rule.jingling_release.includes(0) && rw[3] > 0) {
                                    let getbag = await actpost("获取精灵背包信息", "", "{!mc}cgi_pasture_sprite", {
                                        act: "func",
                                        opt: 4
                                    });
                                    if (getbag?.ecode == 0 && Array.isArray(getbag?.baglist)) {
                                        let baglist = [];
                                        for (let bg of getbag?.baglist) {
                                            if (bg["id"] > 10000) {
                                                baglist.push("灵果-" + spritedata[bg["id"] - 10000]["name"] + "(" + bg["id"] + ")x" + bg["num"]);
                                            }
                                        }
                                        if (baglist.length > 0) {
                                            logger.log("获取成功[" + baglist.join(",") + "]");
                                        }
                                        let suipian = getbag?.baglist.find(a => a["id"] == 10000 + sp["sid"]);
                                        if (suipian != void (0)) {
                                            let lgsell = await actpost("售出[灵果-" + sp["name"] + "x" + suipian["num"] + "]", "", "{!mc}cgi_pasture_sprite", {
                                                act: "sell",
                                                suipianID: 10000 + sp["sid"],
                                                num: suipian["num"]
                                            });
                                            if (lgsell?.ecode == 0) {
                                                logger.log("售出成功[金钻+" + lgsell["ret_goldzuan"] + "]");
                                            }
                                            else {
                                                if ("direction" in lgsell) {
                                                    logger.error("售出失败[" + lgsell.direction + "]");
                                                }
                                                else {
                                                    logger.error("售出失败");
                                                }
                                            }
                                        }
                                    }
                                    else {
                                        if ("direction" in getbag) {
                                            logger.error("获取失败[" + getbag.direction + "]");
                                        }
                                        else {
                                            logger.error("获取失败");
                                        }
                                    }
                                }
                            }
                            else {
                                if ("direction" in jlrelease) {
                                    logger.error("放生失败[" + jlrelease.direction + "]");
                                }
                                else {
                                    logger.error("放生失败");
                                }
                            }
                        }
                    }
                }
            }
            else {
                if ("direction" in ck_sprite) {
                    logger.error("获取失败[" + ck_sprite.direction + "]");
                }
                else {
                    logger.error("获取失败");
                }
            }
        }
        if (player.rule.lingzhugift_get) {
            let lzgift = await actpost("领取精灵花园0级领主每日礼包", "", "{!mc}cgi_pasture_sprite_garden", {
                act: "mod_vip",
                opt: 3
            });
            if (lzgift?.ecode == 0) {
                logger.log("领取成功[" + lzgift.s.replace(/\s*$/, "") + "]");
            }
            else {
                if ("direction" in lzgift) {
                    logger.error("领取失败[" + lzgift.direction + "]");
                }
                else {
                    logger.error("领取失败");
                }
            }
        }
        if (player.rule.goldtree?.length > 0) {
            let hy_info = await actpost("获取精灵花园金钻树信息", "", "{!mc}cgi_pasture_sprite_garden", { act: "index" });
            if (hy_info?.ecode == 0) {
                if (player.rule.goldtree.includes(1)) {
                    await collectgoldtree();
                }
                let maxitem = goldtreeConfig[goldtreeConfig.length - 1];
                if (player.rule.goldtree.includes(2) || player.rule.goldtree.includes(3)) {
                    for (let gt of hy_info["goldfields"]) {
                        let previousTree;
                        while (1) {
                            const treeState = JSON.stringify([gt.lv, gt.bt, gt.et]);
                            if (treeState === previousTree)
                                break;
                            previousTree = treeState;
                            if (gt["lv"] < maxitem["lv"]) {
                                let st = 0;
                                if (gt["bt"] == 0 && gt["et"] == 0) {
                                    let upact = await upgoldtree(gt["id"]);
                                    if (upact.isok) {
                                        st = upact["goldtree"]["et"] - upact["goldtree"]["bt"];
                                        gt["bt"] = upact["goldtree"]["bt"];
                                        gt["et"] = upact["goldtree"]["et"];
                                    }
                                    else {
                                        break;
                                    }
                                }
                                else {
                                    st = gt["et"] - time.getTime();
                                    if (st < 0) {
                                        st = 0;
                                    }
                                }
                                if (st > 0) {
                                    if (player.rule.goldtree.includes(3)) {
                                        let speedtool = [];
                                        let lnrep = await actpost("获取加速道具信息", "", "{!mc}cgi_pasture_kingdoms", {
                                            act: "moddata",
                                            opt: 1
                                        });
                                        if (lnrep?.ecode == 0) {
                                            for (let item of lnrep?.rep) {
                                                let sit = speedtoolConfig.find(a => a["id"] == item["id"] && item["num"] > 0 && /^[13]$/.test(a["type"]));
                                                if (sit != void (0)) {
                                                    speedtool.push({
                                                        id: sit["id"],
                                                        name: sit["name"],
                                                        st: sit["param"],
                                                        num: item["num"]
                                                    });
                                                }
                                            }
                                            speedtool.sort((a, b) => b["st"] - a["st"]);
                                        }
                                        let needtool = {};
                                        let needst = st;
                                        for (let i = 0; i < speedtool.length; i++) {
                                            let sit = speedtool[i];
                                            if (sit["num"] > 0) {
                                                for (let j = 1; j <= sit["num"]; j++) {
                                                    if (needst >= sit["st"]) {
                                                        if (!(sit["id"] in needtool)) {
                                                            needtool[sit["id"]] = { name: sit["name"], num: 0 };
                                                        }
                                                        needtool[sit["id"]]["num"] += 1;
                                                        needst -= sit["st"];
                                                    }
                                                    else {
                                                        break;
                                                    }
                                                }
                                            }
                                        }
                                        if (needst > 0) {
                                            for (let i = speedtool.length - 1; i >= 0; i--) {
                                                let sit = speedtool[i];
                                                let spnum = sit["num"] - (sit["id"] in needtool ? needtool[sit["id"]] : 0);
                                                if (spnum > 0) {
                                                    for (let j = 1; j <= spnum; j++) {
                                                        if (!(sit["id"] in needtool)) {
                                                            needtool[sit["id"]] = { name: sit["name"], num: 0 };
                                                        }
                                                        needtool[sit["id"]]["num"] += 1;
                                                        needst -= sit["st"];
                                                        if (needst <= 0) {
                                                            break;
                                                        }
                                                    }
                                                }
                                                if (needst <= 0) {
                                                    break;
                                                }
                                            }
                                        }
                                        if (Object.keys(needtool).length > 0) {
                                            let isfailed = false;
                                            for (let nt in needtool) {
                                                let speedact = await actpost("加速升级" + gt["id"] + "号金钻树[" + needtool[nt]["name"] + "x" + needtool[nt]["num"] + "]", "", "{!mc}cgi_pasture_sprite", {
                                                    act: "goldfield",
                                                    opt: 4,
                                                    id: gt["id"],
                                                    accid: nt,
                                                    accnum: needtool[nt]["num"]
                                                });
                                                if (speedact?.ecode == 0) {
                                                    for (let sit of speedtool) {
                                                        if (sit["id"] == nt) {
                                                            sit["num"] -= needtool[nt]["num"];
                                                        }
                                                    }
                                                    let gf = speedact?.goldfields.find(a => a["id"] == gt["id"]);
                                                    if (gf != void (0)) {
                                                        gt["bt"] = gf["bt"];
                                                        gt["et"] = gf["et"];
                                                        gt["lv"] = gf["lv"];
                                                        st = gt["et"] - time.getTime();
                                                        if (st < 0) {
                                                            st = 0;
                                                        }
                                                    }
                                                    logger.log("加速成功");
                                                }
                                                else {
                                                    isfailed = true;
                                                    if ("direction" in speedact) {
                                                        logger.error("加速失败[" + speedact.direction + "]");
                                                    }
                                                    else {
                                                        logger.error("加速失败");
                                                    }
                                                    break;
                                                }
                                            }
                                            if (isfailed) {
                                                sleep.push(st);
                                                break;
                                            }
                                        }
                                        else {
                                            sleep.push(st);
                                            break;
                                        }
                                    }
                                    else {
                                        sleep.push(st);
                                        break;
                                    }
                                }
                            }
                            else {
                                break;
                            }
                        }
                    }
                }
            }
        }
        let taskfin1 = [];
        let jztask = await actpost("获取家族任务信息", "", "{!mc}cgi_pasture_family", {
            act: "task",
            task_type: "query"
        });
        if (("ecode" in jztask) && jztask["ecode"] == 0) {
            let tasks = jztask["task"];
            let pkg = [];
            for (let i = 0; i < tasks.length; i++) {
                let jiazu_top = 0;
                switch (tasks[i]["taskLv"]) {
                    case 1:
                        jiazu_top = memberMax * 0.2;
                        break;
                    case 2:
                        jiazu_top = memberMax * 0.4;
                        break;
                    case 3:
                        jiazu_top = memberMax * 0.6;
                        break;
                }
                let finflag = "未";
                if (tasks[i]["bit"] == 0) {
                    if (tasks[i]["compeleted_num"] >= tasks[i]["needNum"]) {
                        finflag = "领";
                        taskfin1.push(i + 1);
                    }
                    else {
                        if (player.rule.uplv_do == 1 && tasks[i]["taskName"].indexOf("精灵升级") > -1) {
                            taskkey["升级"].push(tasks[i]["needNum"] - tasks[i]["compeleted_num"]);
                        }
                        if (player.rule.train_do == 1 && tasks[i]["taskName"].indexOf("精灵训练") > -1) {
                            taskkey["训练"].push(tasks[i]["needNum"] - tasks[i]["compeleted_num"]);
                        }
                        if (player.rule.play_do == 1 && tasks[i]["taskName"].indexOf("精灵玩耍") > -1) {
                            taskkey["玩耍"].push(tasks[i]["needNum"] - tasks[i]["compeleted_num"]);
                        }
                        if (player.rule.feed_do == 1 && tasks[i]["taskName"].indexOf("任意罐头") > -1) {
                            taskkey["罐头"].push(tasks[i]["needNum"] - tasks[i]["compeleted_num"]);
                        }
                    }
                }
                else {
                    finflag = "完";
                }
                pkg.push(finflag + ":" + tasks[i]["taskName"] + "[" + tasks[i]["compeleted_num"] + "/" + tasks[i]["needNum"] + "," + jztask["process" + (i + 1)] + "/" + Math.trunc(jiazu_top) + "]");
            }
            logger.log("获取成功\n" + pkg.join("\n"));
        }
        else {
            if ("direction" in jztask) {
                logger.error("获取失败[" + jztask.direction + "]");
            }
            else {
                logger.error("获取失败");
            }
            return;
        }
        if (player.rule.task_get == 1) {
            for (let i = 0; i < taskfin1.length; i++) {
                let check = await getjztask(taskfin1[i]);
            }
        }
        if (jzgoods.length > 0 && contribution > 0) {
            let in_jzgoods = false;
            let shop_draw = shop_draw_limit;
            let goods = [];
            let shop = await actpost("获取", "家族商店信息", "{!mc}cgi_pasture_family", {
                act: "shop",
                shop_type: "query"
            });
            if (("ecode" in shop) && shop["ecode"] == 0) {
                shop_draw = shop["daily_shop_draw"];
                goods = shop["gifts"];
                let pkg = [];
                for (let i = 0; i < shop["conf"].length; i++) {
                    goods[i]["price"] = shop["conf"][i];
                    goods[i]["drawid"] = i + 1;
                    pkg.push(goods[i]["name"] + "x" + goods[i]["num"] + "[" + goods[i]["price"] + "]");
                    if (jzgoods.indexOf(goods[i]["name"]) > -1) {
                        in_jzgoods = true;
                    }
                }
                logger.log("获取成功[" + shop_draw + "/" + shop_draw_limit + "]" + pkg.join(", "));
            }
            else {
                if ("direction" in shop) {
                    logger.error("获取失败[" + shop.direction + "]");
                }
                else {
                    logger.error("获取失败");
                }
                return;
            }
            if (shop_draw < shop_draw_limit && in_jzgoods) {
                goods.sort((a, b) => {
                    return b["price"] - a["price"];
                });
                for (let i = 0; i < jzgoods.length; i++) {
                    for (let j = 0; j < goods.length; j++) {
                        if (jzgoods[i] == goods[j]["name"]) {
                            for (let k = 0; k < shop_draw_limit; k++) {
                                if (goods[j]["price"] > contribution || contribution <= 0 || shop_draw >= shop_draw_limit) {
                                    break;
                                }
                                let tobuy = await actpost("兑换", "-" + goods[j]["name"] + "x" + goods[j]["num"], "{!mc}cgi_pasture_family", {
                                    act: "shop",
                                    shop_type: "exchange",
                                    draw_id: goods[j]["drawid"]
                                });
                                if (("ecode" in tobuy) && tobuy["ecode"] == 0) {
                                    contribution -= goods[j]["price"];
                                    shop_draw += 1;
                                    logger.log("兑换成功[" + shop_draw + "," + contribution + "]");
                                }
                                else {
                                    if ("direction" in tobuy) {
                                        logger.error("兑换失败[" + tobuy.direction + "]");
                                    }
                                    else {
                                        logger.error("兑换失败");
                                    }
                                    break;
                                }
                            }
                        }
                    }
                }
            }
        }
        if ((player.rule.shiguang_do || sgshopchoice.length > 0) && activities.available.harvest) {
            let st = getendtime(MC_ShsgModule["start_time"]);
            let et = getendtime(MC_ShsgModule["expire_time"]);
            let now = new Date(time.getString());
            let today = fmtdt(now).split(/\s/)[0];
            if (await utils.isActivityInPogress("pasture", "MC_ShsgModule") || (today >= st && today <= et)) {
                let sgact = await actpost("获取", "收获时光信息(" + sgactTime + ")", "{!mc}cgi_pasture_kingdoms_activity", { act: "a16index" });
                if (sgact?.ecode == 0) {
                    logger.log("获取成功[累登" + sgact["l_day"] + "天]");
                    if (player.rule.shiguang_do) {
                        let taskfin2 = [];
                        let daydraw = [];
                        let taskdraw = [];
                        daydraw = ("0000000" + sgact["l_daydraw"].toString()).slice(-7).split("").reverse();
                        taskdraw = ("0000000000" + sgact["l_taskdraw"].toString()).slice(-10).split("").reverse();
                        let pkg = [];
                        for (let i = 0; i < sgtaskconf.length; i++) {
                            let item = sgtaskconf[i];
                            let finflag = "未";
                            if (taskdraw[i] == 0) {
                                if (sgact[item["tasktype"]] >= item["tasklimit"]) {
                                    finflag = "领";
                                    taskfin2.push(i + 1);
                                }
                                else {
                                    if (sgact[item["tasktype"]] >= 0) {
                                        if (player.rule.uplv_do == 1 && item["taskdesc"].indexOf("精灵升级") > -1) {
                                            taskkey["升级"].push(item["tasklimit"] - sgact[item["tasktype"]]);
                                        }
                                        if (player.rule.train_do == 1 && item["taskdesc"].indexOf("精灵训练") > -1) {
                                            taskkey["训练"].push(item["tasklimit"] - sgact[item["tasktype"]]);
                                        }
                                        if (player.rule.play_do == 1 && item["taskdesc"].indexOf("精灵玩耍") > -1) {
                                            taskkey["玩耍"].push(item["tasklimit"] - sgact[item["tasktype"]]);
                                        }
                                        if (player.rule.upbility_do == 1 && item["taskdesc"].indexOf("能力药水") > -1) {
                                            taskkey["提升"].push(item["tasklimit"] - sgact[item["tasktype"]]);
                                        }
                                    }
                                }
                            }
                            else {
                                finflag = "完";
                            }
                            pkg.push(finflag + ":" + item["taskdesc"] + "[" + sgact[item["tasktype"]] + "/" + item["tasklimit"] + "]");
                        }
                        logger.log("收获时光任务如下\n" + pkg.join("\n"));
                        for (let i = 0; i < sgact["l_day"]; i++) {
                            if (daydraw[i] == 0) {
                                let check = await getsgsign(i + 1);
                            }
                        }
                        for (let i = 0; i < taskfin2.length; i++) {
                            let check = await getsgtask(taskfin2[i]);
                        }
                    }
                    if (sgshopchoice.length > 0) {
                        let pkg = [];
                        for (let i = 0; i < sgshopconf.length; i++) {
                            let excnum = sgact["l_shop" + (i + 1)];
                            let excmax = sgshopconf[i]["limit"];
                            let pit = "金钻";
                            if (/liangpiao/.test(sgshopconf[i]?.type)) {
                                pit = "粮票";
                            }
                            else {
                                if (i < 6) {
                                    pit = "粮票";
                                }
                            }
                            pkg.push("" + (i + 1) + ".[" + excnum + "/" + excmax + "]" + sgshopconf[i]["shopdesc"] + "(" + pit + "x" + sgshopconf[i]["price"] + ")");
                        }
                        logger.log("收获时光商店如下\n" + pkg.join("\n"));
                        for (let item of sgshopchoice) {
                            let excnum = sgact["l_shop" + item];
                            if (!sgshopconf[item - 1])
                                throw new Error("收获时光商店缺少商品 " + item);
                            let excmax = sgshopconf[item - 1]["limit"];
                            for (let i = excnum; i < excmax; i++) {
                                let excact = await actpost("兑换", "时光商品" + item + "(" + (i + 1) + "/" + excmax + ")", "{!mc}cgi_pasture_kingdoms_activity", {
                                    act: "a16buy",
                                    id: item
                                });
                                if (excact?.ecode == 0) {
                                    logger.log("兑换成功" + ("s" in excact ? "[" + excact["s"].replace(/\s+$/, "") + "]" : ""));
                                }
                                else {
                                    if ("direction" in excact) {
                                        logger.error("兑换失败[" + excact.direction + "]");
                                    }
                                    else {
                                        logger.error("兑换失败");
                                    }
                                    break;
                                }
                            }
                        }
                    }
                }
                else {
                    if ("direction" in sgact) {
                        logger.error("获取失败[" + sgact.direction + "]");
                    }
                    else {
                        logger.error("获取失败");
                    }
                    //break;
                }
            }
        }
        if (player.rule.lianhuan_do && activities.available.party) {
            let tabDesc = {
                1: { desc: "累计登录", item: [] },
                2: { desc: "动物饲养", item: [] },
                3: { desc: "日积月累", item: [] },
                4: { desc: "精灵表演", item: [] },
                5: { desc: "携手比拼", item: [] },
                6: { desc: "联合对抗", item: [] },
                7: { desc: "精灵联欢", item: [] }
            };
            let taskDesc = {
                1: { desc: "累计登录多少天", item: [] },
                16: { desc: "家族所有成员在精灵每日比赛总得分达到多少", item: [] },
                17: { desc: "家族所有成员累计参与多少次精灵对抗赛", item: [] },
                18: { desc: "家族所有成员累计收取多少次精灵表演成果", item: [] },
                47: { desc: "收获多少次动物", item: [] },
                49: { desc: "收获多少次飞鸟果实", item: [] },
                66: { desc: "任意精灵玩耍多少次", item: [] },
                67: { desc: "任意精灵训练多少次", item: [] },
                68: { desc: "参与多少次精灵每日比赛", item: [] },
                72: { desc: "使用多少次任意精灵升级药水", item: [] },
                74: { desc: "参与多少次精灵对抗赛", item: [] },
                102: { desc: "收取多少次精灵表演成果", item: [] },
                109: { desc: "使用多少次任意能力药水", item: [] }
            };
            if (await utils.isActivityInPogress("pasture", "MC_SpritelianhuanModule")) {
                let jllh = await actpost("获取", "精灵联欢任务信息(" + jllhconf["actTime"] + ")", "{!mc}cgi_pasture_kingdoms_activity", { act: "a15index" });
                if (("ecode" in jllh) && jllh["ecode"] == 0) {
                    let l_task = jllh["l_task"];
                    let l_task1 = jllh["l_task1"];
                    let l_task_bin = ("000000000000000000000000000000" + l_task.toString(2)).slice(-30);
                    let l_task1_bin = ("000000000000000000000000000000" + l_task1.toString(2)).slice(-30);
                    let task_bin = (l_task1_bin + l_task_bin).split("").reverse();
                    let taskdata = {};
                    for (let i = 0; i < jllhconf["task"].length; i++) {
                        let arr = jllhconf["task"][i].split(",");
                        let t_item = {
                            id: Number(arr[0]),
                            type: Number(arr[1]),
                            needNum: Number(arr[2]),
                            tab: Number(arr[3]),
                            isget: 0
                        };
                        if (task_bin[i] == 1) {
                            t_item["isget"] = 1;
                        }
                        taskdata[t_item["id"]] = t_item;
                        if (tabDesc[t_item["tab"]]["item"].indexOf(t_item["type"]) == -1) {
                            tabDesc[t_item["tab"]]["item"].push(t_item["type"]);
                        }
                        if (taskDesc[t_item["type"]]["item"].indexOf(t_item["id"]) == -1) {
                            taskDesc[t_item["type"]]["item"].push(t_item["id"]);
                        }
                    }
                    let taskshow = [];
                    let taskfin3 = [];
                    for (let item1 in tabDesc) {
                        let t1 = tabDesc[item1];
                        for (let i = 0; i < t1["item"].length; i++) {
                            let t2 = taskDesc[t1["item"][i]];
                            taskshow.push("▶" + t2["desc"] + "[" + bigNum(jllh["l_type" + t1["item"][i]]) + "]");
                            let arr = [];
                            for (let j = 0; j < t2["item"].length; j++) {
                                let tid = t2["item"][j];
                                let sf = "未";
                                if (taskdata[tid]["isget"] == 1) {
                                    sf = "完";
                                }
                                else {
                                    if (taskdata[tid]["needNum"] <= jllh["l_type" + t1["item"][i]]) {
                                        sf = "领";
                                        taskfin3.push(tid);
                                    }
                                }
                                if (sf == "未") {
                                    if (player.rule.uplv_do == 1 && t2["desc"].indexOf("精灵升级") > -1) {
                                        taskkey["升级"].push(taskdata[tid]["needNum"] - jllh["l_type" + t1["item"][i]]);
                                    }
                                    if (player.rule.train_do == 1 && t2["desc"].indexOf("精灵训练") > -1) {
                                        taskkey["训练"].push(taskdata[tid]["needNum"] - jllh["l_type" + t1["item"][i]]);
                                    }
                                    if (player.rule.play_do == 1 && t2["desc"].indexOf("精灵玩耍") > -1) {
                                        taskkey["玩耍"].push(taskdata[tid]["needNum"] - jllh["l_type" + t1["item"][i]]);
                                    }
                                    if (player.rule.upbility_do == 1 && t2["desc"].indexOf("能力药水") > -1) {
                                        taskkey["提升"].push(taskdata[tid]["needNum"] - jllh["l_type" + t1["item"][i]]);
                                    }
                                }
                                let tasktip = bigNum(taskdata[tid]["needNum"]) + "(" + sf + ")";
                                arr.push(tasktip);
                            }
                            taskshow.push(arr.join(" "));
                        }
                    }
                    logger.log("获取成功\n" + taskshow.join("\n"));
                    for (let i = 0; i < taskfin3.length; i++) {
                        let check = await getlhtask(taskfin3[i]);
                        if (check) {
                            jllh["score"] += 1;
                        }
                    }
                    let getgift = { 1: 0, 2: 0, 3: 0, 4: 0, r2: 0, r4: 0 };
                    let getcheck = cache.get("jllh");
                    if (getcheck != null) {
                        getgift = JSON.parse(getcheck);
                    }
                    for (let i = 0; i < jllhconf["score"].length; i++) {
                        let jid = i + 1;
                        if (getgift[jid] == 0) {
                            let check = await getscoregift(jid);
                            if (!check) {
                                getgift[jid] = 1;
                            }
                        }
                    }
                    for (let rid of [2, 4]) {
                        //if(getgift["r" +rid] ==0){
                        let check = await getrankgift(rid);
                        if (!check) {
                            getgift["r" + rid] = 1;
                        }
                        //}
                        break;
                    }
                    cache.set("jllh", JSON.stringify(getgift), 'tomorrow');
                }
                else {
                    if ("direction" in jllh) {
                        logger.error("获取失败[" + jllh.direction + "]");
                    }
                    else {
                        logger.error("获取失败");
                    }
                    //break;
                }
            }
        }
        if (player.rule.jlqy_do && activities.available.ventures) {
            if ((await getjlqy()).isok) {
                let et = getendtime(jlqy_expire_time);
                if (activities.freeGift && (jlqyinfo["b1"] == 0 || fmtdt(jlqyinfo["b1"]).split(/\s/)[0] < fmtdt(now).split(/\s/)[0])) {
                    await jlqylibao(1);
                }
                if (activities.giftTwoAt500 && player.rule.jlqy_paid_gift === true && jlqyinfo["b2"] == 0) {
                    await jlqylibao(2);
                }
                if (Array.isArray(player.rule.jlqy_chou) && player.rule.jlqy_chou?.length > 0) {
                    if (player.rule.jlqy_chou.includes(1)) {
                        while (jlqyinfo["tool"] >= 1) {
                            const before = Number(jlqyinfo.tool);
                            if (!(await jlqychou(1)).isok || !(Number(jlqyinfo.tool) < before))
                                break;
                        }
                    }
                    if (player.rule.jlqy_chou.includes(2)) {
                        while (jlqyinfo["tool"] >= 10) {
                            const before = Number(jlqyinfo.tool);
                            if (!(await jlqychou(2)).isok || !(Number(jlqyinfo.tool) < before))
                                break;
                        }
                    }
                    if (player.rule.jlqy_chou.includes(3)) {
                        let choucalc = ("000000000000" + jlqyinfo["totallimit"].toString(2)).slice(-jlqyConfig["reward"].length).split("").reverse();
                        for (let i = 0; i < jlqyConfig["reward"].length; i++) {
                            if (jlqyinfo["total"] >= jlqyConfig["reward"][i]) {
                                await jlqycalc(i);
                            }
                        }
                    }
                }
                let fz = "000000000000000000000000000000";
                let taskdraw = ((fz + jlqyinfo["tl2"].toString(2)).slice(-30) + (fz + jlqyinfo["tl1"].toString(2)).toString(2).slice(-30)).split("").reverse();
                let taskshow = [];
                let t_candraw = [];
                for (let i = 0; i < jlqyConfig["task"]["index"].length; i++) {
                    let tid = jlqyConfig["task"]["index"][i];
                    taskshow.push(jlqyConfig["task"]["list"][tid]["desc"] + "[" + bigNum(jlqyinfo["t" + tid]) + "]");
                    let arr = [];
                    let last_it = jlqyConfig["task"]["list"][tid]["list"].slice(-1)[0];
                    if (player.rule.qytask_do) {
                        if (player.rule.uplv_do == 1 && jlqyConfig["task"]["list"][tid]["desc"].indexOf("升级药水") > -1) {
                            taskkey["升级"].push(last_it["limit"] - jlqyinfo["t" + tid]);
                        }
                        if (player.rule.train_do == 1 && jlqyConfig["task"]["list"][tid]["desc"].indexOf("训练糖果") > -1) {
                            taskkey["训练"].push(last_it["limit"] - jlqyinfo["t" + tid]);
                        }
                    }
                    for (let j = 0; j < jlqyConfig["task"]["list"][tid]["list"].length; j++) {
                        let t_it = jlqyConfig["task"]["list"][tid]["list"][j];
                        let f = "未";
                        if (taskdraw[t_it["index"] - 1] == 0) {
                            if (jlqyinfo["t" + tid] >= t_it["limit"]) {
                                f = "领";
                                t_candraw.push(t_it["index"]);
                            }
                        }
                        else {
                            f = "完";
                        }
                        arr.push(bigNum(t_it["limit"]) + "(" + f + ")");
                    }
                    taskshow.push(arr.join(" "));
                }
                logger.log("精灵奇遇活跃任务如下\n" + taskshow.join("\n"));
                if (player.rule.jlqy_gift && t_candraw.length > 0) {
                    for (let item of t_candraw) {
                        if ((await jlqysign(item)).isok) {
                            sleep.push(0);
                        }
                    }
                }
                if (today == et && hour >= 19) {
                    if (Array.isArray(player.rule.jlqy_qyexc) && player.rule.jlqy_qyexc?.length > 0) {
                        for (let item of player.rule.jlqy_qyexc) {
                            let it = jlqyConfig["goods"].find(a => a["value"] == item);
                            if (!it)
                                throw new Error("精灵奇遇商店找不到已选商品 #" + item);
                            let en = it["limit"] - jlqyinfo["s" + it["value"]];
                            for (let i = 1; i <= en; i++) {
                                if (jlqyinfo["tool1"] >= it["price"]) {
                                    if (!(await jlqyexc(it)).isok) {
                                        break;
                                    }
                                }
                            }
                        }
                    }
                    if (Array.isArray(player.rule.jlqy_hyexc) && player.rule.jlqy_hyexc?.length > 0) {
                        for (let item of player.rule.jlqy_hyexc) {
                            let it = jlqyConfig["goods"].find(a => a["value"] == item);
                            if (!it)
                                throw new Error("精灵活跃商店找不到已选商品 #" + item);
                            let en = it["limit"] - jlqyinfo["s" + it["value"]];
                            for (let i = 1; i <= en; i++) {
                                if (jlqyinfo["tool2"] >= it["price"]) {
                                    if (!(await jlqyexc(it)).isok) {
                                        break;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        if (player.rule.month_taskdraw || player.rule.month_taskexc?.length > 0) {
            let YUEDUFULITASK = [
                ["", 0, 0],
                ["每日比赛参与2次", 20, 2],
                ["竞技场比赛参与2次", 20, 2],
                ["充值任意金额粮票", 30, 1],
                ["成功使用1次精灵药水", 10, 1],
                ["成功使用1次精灵玩具", 10, 1],
                ["任意精灵成功训练1次", 10, 1],
                ["任意精灵培训1次", 10, 1],
                ["金钻树收获1次", 10, 1],
                ["精灵宝库1次", 10, 1],
                ["精灵商店购买1次任意道具", 10, 1]
            ];
            let ydflrw = await actpost("获取月度福利任务信息", "", "{!mc}cgi_pasture_sprite_garden", { act: "taskindex" });
            if (ydflrw?.ecode == 0) {
                logger.log("获取成功[积分:" + ydflrw?.score + "]");
                let taskdraw = ("00000000" + ydflrw["draw"].toString()).slice(-4).split("").reverse();
                let drawid = [];
                let taskshow = [];
                for (let i = 0; i < 4; i++) {
                    let tid = ydflrw["tid" + (i + 1)];
                    let tnum = ydflrw["tnum" + (i + 1)];
                    let taskit = YUEDUFULITASK[tid];
                    let finflag = "未";
                    if (taskdraw[i] == 0) {
                        if (tnum >= taskit[2]) {
                            finflag = "领";
                            drawid.push([i + 1, taskit[1]]);
                        }
                        else {
                            if (tnum >= 0) {
                                if (player.rule.uplv_do == 1 && taskit[0].indexOf("药水") > -1) {
                                    taskkey["升级"].push(taskit[2] - tnum);
                                }
                                if (player.rule.train_do == 1 && taskit[0].indexOf("训练") > -1) {
                                    taskkey["训练"].push(taskit[2] - tnum);
                                }
                                if (player.rule.play_do == 1 && taskit[0].indexOf("玩具") > -1) {
                                    taskkey["玩耍"].push(taskit[2] - tnum);
                                }
                                if (player.rule.culture_do == 1 && taskit[0].indexOf("培训") > -1) {
                                    taskkey["培训"].push(taskit[2] - tnum);
                                }
                            }
                        }
                    }
                    else {
                        finflag = "完";
                    }
                    taskshow.push(finflag + ":" + taskit[0] + "[" + tnum + "/" + taskit[2] + "]");
                }
                logger.log("月度福利任务如下\n" + taskshow.join("\n"));
                if (player.rule.month_taskdraw) {
                    for (let i = 0; i < drawid.length; i++) {
                        await ydflrwdraw(drawid[i][0], drawid[i][1]);
                    }
                }
                if (player.rule.month_taskexc?.length > 0) {
                    let now_year = now.getFullYear();
                    let now_month = now.getMonth();
                    let lastdate = new Date(now_year, now_month + 1, 0);
                    let d1 = now.getDate();
                    let d2 = lastdate.getDate();
                    if (d1 == d2 && hour >= 20) {
                        let exclist = player.rule.month_taskexc || [];
                        for (let i = 0; i < exclist.length; i++) {
                            let eid = exclist[i] - 1;
                            let sc = ydflrw["score"];
                            for (let j = 1; j <= Math.trunc(sc / ydflrwexc[eid]["price"]); j++) {
                                if ((await ydflrwexchange(eid + 1)).isok) {
                                    ydflrw["score"] -= ydflrwexc[eid]["price"];
                                }
                                else {
                                    break;
                                }
                            }
                        }
                    }
                    else {
                        logger.error("未到月度福利积分兑换时间[本月" + d2 + "日20点]");
                    }
                }
            }
            else {
                // The packaged error branch exits the round via mainLoop's ten-minute retry.
                throw new Error("获取月度福利失败" + (ydflrw.direction ? "[" + ydflrw.direction + "]" : ""));
            }
        }
        if (player.rule.baokuchou?.length || player.rule.qihuanchou?.length) {
            await withTreasury(runTreasury);
        }
        if (jlgoods.length > 0 && hour >= 1) {
            let shopbuy = {
                "523": 0,
                "524": 0,
                "535": 0,
                "525": 0,
                "536": 0,
                "528": 0,
                "526": 0,
                "527": 0,
                "529": 0,
                "530": 0,
                "531": 0,
                "532": 0,
                "533": 0,
                "534": 0
            };
            let jlcache = cache.get("shopbuy");
            if (jlcache != null) {
                shopbuy = JSON.parse(jlcache);
            }
            const costtype = ["金币", "金钻", "粮票", "人气值", "奇遇币", "竞技币", "万能币"];
            for (let i = 0; i < jlgoods.length; i++) {
                if (jlgoods[i] in jlshopdata) {
                    if ((jlgoods[i] in shopbuy) && shopbuy[jlgoods[i]] == 1) {
                        continue;
                    }
                    let git = jlshopdata[jlgoods[i]];
                    for (let j = 1; j <= git["buy_time"]; j++) {
                        let buytool = await actpost("购买", "-" + git["name"] + "(" + jlgoods[i] + ")[" + costtype[git["type"] - 1] + "]", "{!mc}cgi_pasture_kingdoms", {
                            act: "modshop",
                            opt: 2,
                            shopid: 5,
                            num: 1,
                            index: jlgoods[i]
                        });
                        if (("ecode" in buytool) && buytool["ecode"] == 0) {
                            if (player.rule.shiguang_do) {
                                sleep.push(0);
                            }
                            logger.log("购买成功");
                        }
                        else {
                            if ("direction" in buytool) {
                                logger.error("购买失败[" + buytool.direction + "]");
                            }
                            else {
                                logger.error("购买失败");
                            }
                            break;
                        }
                    }
                }
            }
            cache.set("shopbuy", JSON.stringify(shopbuy), 'tomorrow');
        }
        await getvtool();
        let hyLv = 0;
        let vipLv = 0;
        let vipStatus = 0;
        let pkTime = [0, 0, 0];
        let pkStamp = 0;
        mysprite = [];
        let opt_id_list = [];
        let hy_info = await actpost("获取", "精灵花园信息", "{!mc}cgi_pasture_sprite_garden", { act: "index" });
        if (hy_info && ("ecode" in hy_info) && hy_info["ecode"] == 0) {
            hyLv = hy_info["level"];
            vipLv = hy_info["vipLv"];
            vipStatus = hy_info["vipStatus"];
            pkTime[0] = hy_info["pkTime"];
            pkTime[1] = hy_info["pkTime2"];
            pkTime[2] = hy_info["pkTime3"];
            pkStamp = hy_info["pkStamp"];
            if (hy_info["spriteData"]) {
                for (let item of hy_info["spriteData"]) {
                    item["belong"] = 1;
                    mysprite.push(item);
                    if (!opt_id_list.includes(item["opt_id"])) {
                        opt_id_list.push(item["opt_id"]);
                    }
                }
            }
            //logger.log("获取成功");
        }
        else {
            if ("direction" in hy_info) {
                logger.error("获取失败[" + hy_info.direction + "]");
            }
            else {
                logger.error("获取失败");
            }
        }
        let byc_info = await actpost("获取", "精灵表演场信息", "{!mc}cgi_pasture_performe", {
            act: "index",
            fuin: player.uin
        });
        if (("ecode" in byc_info) && byc_info["ecode"] == 0) {
            for (let item of byc_info["spriteData"]) {
                item["belong"] = 3;
                mysprite.push(item);
                if (!opt_id_list.includes(item["opt_id"])) {
                    opt_id_list.push(item["opt_id"]);
                }
            }
            //logger.log("获取成功");
        }
        else {
            if ("direction" in byc_info) {
                logger.error("获取失败[" + byc_info.direction + "]");
            }
            else {
                logger.error("获取失败");
            }
        }
        let ck_sprite = await actpost("获取", "精灵仓库信息", "{!mc}cgi_pasture_sprite_garden", {
            act: "rep",
            id: 2
        });
        if (("ecode" in ck_sprite) && ck_sprite["ecode"] == 0) {
            for (let item of ck_sprite["repSpriteData"]) {
                if (!opt_id_list.includes(item["opt_id"])) {
                    item["belong"] = 2;
                    mysprite.push(item);
                }
            }
            //logger.log("获取成功");
        }
        else {
            if ("direction" in ck_sprite) {
                logger.error("获取失败[" + ck_sprite.direction + "]");
            }
            else {
                logger.error("获取失败");
            }
        }
        if (mysprite.length > 0) {
            for (let item of mysprite) {
                item["expMax"] = getElfinMaxExp(item["spriteLV"]);
                item["lvMax"] = getMaxElfinLv(hyLv);
                item["natureDesc"] = natures[item["natureId"] - 2001];
                item["moodDesc"] = getNameByMood(item["mood"]);
                item["qualityDesc"] = qualities[9010 - item["quality"]];
                item["sexDesc"] = item["sex"] == 1 ? "公" : "母";
                item["name"] = "unKnow";
                item["spriteMainAttr"] = 0;
                item["MainAttrDesc"] = "";
                if (item["spriteId"] in spritedata) {
                    item["name"] = spritedata[item["spriteId"]]["name"];
                    item["spriteMainAttr"] = spritedata[item["spriteId"]]["spriteMainAttr"];
                    item["MainAttrDesc"] = item["spriteMainAttr"] in MainAttr ? MainAttr[item["spriteMainAttr"]][0] : "unKnow";
                }
                if ("tcList" in item) {
                    let tcList = item["tcList"];
                    for (let i = 0; i < tcList.length; i++) {
                        let tcname = tcdata[tcList[i]["tcId"]]["tcName"].slice(0, 2);
                        let tcdesc = "(" + features[Number(tcdata[tcList[i]["tcId"]]["yiji"]) - 1] + ")";
                        tcList[i]["tcName"] = tcname;
                        tcList[i]["tcDesc"] = tcdesc;
                        tcList[i]["tcType"] = Number(tcdata[tcList[i]["tcId"]]["tcType"]);
                        tcList[i]["tcIndex"] = i + 1;
                    }
                }
                if ("skillList" in item) {
                    let skillList = item["skillList"];
                    for (let i = 0; i < skillList.length; i++) {
                        let skname = tcdata[skillList[i]["skId"]]["tcName"];
                        skillList[i]["skName"] = skname;
                        skillList[i]["skIndex"] = i + 1;
                    }
                }
                item["Bility"] = SpriteBility(item);
                item["Bysj"] = SpriteBysj(item);
                item["Shxl"] = SpriteShxl(item);
                item["Xysj"] = SpriteXysj(item);
            }
        }
        //logger.log(taskkey);
        // 自动全部精灵玩耍
        if (player.rule.all_play_do && player.rule.all_play_do == 1) {
            logger.log("自动全部精灵玩耍");
            let jllist = mysprite.filter(a => a["belong"] == 1);
            if (jllist.length > 0) {
                let tn = [400, 401, 402];
                for (let i = 0; i < jllist.length; i++) {
                    logger.log(jllist[i]["name"] + "：" + jllist[i]["mood"]);
                    if (jllist[i]["mood"] >= 400) {
                        continue;
                    }
                    let f1 = false;
                    let t_num = 0;
                    for (let j = 1; j <= tn.length; j++) {
                        logger.log(mytool[tn[j - 1]]["name"] + "：" + mytool[tn[j - 1]]["num"]);
                        if (mytool[tn[j - 1]]["num"] <= 0) {
                            t_num += 1;
                            continue;
                        }
                        let f2 = false;
                        let pt = jllist[i]["mood"];
                        if (pt >= 400) {
                            f2 = true;
                        }
                        while (pt < 400 && mytool[tn[j - 1]].num > 0) {
                            let tl_name = mytool[tn[j - 1]]["name"];
                            let sp_name = jllist[i]["name"];
                            let sp_id = jllist[i]["opt_id"];
                            let act = await actpost("使用", "-" + tl_name + " => " + sp_name + "(" + sp_id + ")", "{!mc}cgi_pasture_sprite", {
                                act: "play",
                                spId: sp_id,
                                toolid: j,
                                id: "1",
                                num: "1"
                            });
                            if (("ecode" in act) && act["ecode"] == 0) {
                                let s = [];
                                if (act["add_exp"] && act["add_exp"] != 0) {
                                    s.push("精灵经验x" + act["add_exp"]);
                                }
                                else if (act["add_coin"] && act["add_coin"] != 0) {
                                    s.push("金币x" + act["add_coin"]);
                                }
                                else if (act["add_gold"] && act["add_gold"] != 0) {
                                    s.push("金钻x" + act["add_gold"]);
                                }
                                else if (act["add_mcExp"] && act["add_mcExp"] != 0) {
                                    s.push("牧场经验x" + act["add_mcExp"]);
                                }
                                mytool[tn[j - 1]]["num"] -= 1;
                                pt = act["mood"];
                                if (pt >= 400) {
                                    f2 = true;
                                }
                                logger.log("玩耍成功[活力值x" + pt + "、" + s.join(",") + "]");
                            }
                            else {
                                if ("direction" in act) {
                                    if (/等级|场|达|最|满/.test(act.direction)) {
                                        f2 = true;
                                    }
                                    if (/不[足够]/.test(act.direction)) {
                                        t_num += 1;
                                    }
                                    logger.error("玩耍失败信息1：" + act);
                                }
                                else {
                                    logger.error("玩耍失败信息2：" + act);
                                }
                                break;
                            }
                        }
                        if (f2) {
                            break;
                        }
                    }
                    if (f1 || t_num >= tn.length) {
                        break;
                    }
                }
            }
            else {
                logger.error("花园未配置精灵");
            }
        }
        let taskcheck = { shengji: 0, xunlian: 0, wanshua: 0, tisheng: 0, guantou: 0, peixun: 0 };
        let task_gc = cache.get("taskcheck");
        if (task_gc != null) {
            taskcheck = JSON.parse(task_gc);
        }
        for (let tk in taskkey) {
            let cishu = taskkey[tk].sort((a, b) => {
                return b - a;
            });
            if (cishu[0] > 0) {
                if (/升级|训练|玩耍|罐头|培训/.test(tk)) {
                    let hyjl = mysprite.filter(a => a["belong"] == 1);
                    if (hyjl.length > 0) {
                        let jllist = [];
                        for (let item1 of mychoice1) {
                            for (let item2 of hyjl) {
                                if (item1 == item2["opt_id"]) {
                                    jllist.push(item2);
                                    break;
                                }
                            }
                        }
                        if (jllist.length == 0) {
                            jllist = hyjl;
                            jllist.sort((a, b) => {
                                if (a["spriteLV"] == b["spriteLV"]) {
                                    return a["exp"] - b["exp"];
                                }
                                else {
                                    return a["spriteLV"] - b["spriteLV"];
                                }
                            });
                        }
                        if (tk == "升级" && taskcheck["shengji"] < 15) {
                            let cs = 0;
                            let tn = [395, 396, 397];
                            for (let i = 0; i < jllist.length; i++) {
                                if (jllist[i]["spriteLV"] >= jllist[i]["lvMax"]) {
                                    continue;
                                }
                                let f1 = false;
                                let t_num = 0;
                                for (let j = 1; j <= tn.length; j++) {
                                    if (mytool[tn[j - 1]]["num"] <= 0) {
                                        t_num += 1;
                                        continue;
                                    }
                                    let f2 = false;
                                    for (let k = 1; k <= cishu[0]; k++) {
                                        let tl_name = mytool[tn[j - 1]]["name"];
                                        let sp_name = jllist[i]["name"];
                                        let sp_id = jllist[i]["opt_id"];
                                        let sp_lv = jllist[i]["spriteLV"];
                                        let act = await actpost("使用", "-" + tl_name + " => " + sp_name + "(" + sp_id + ")[lv" + sp_lv + "]", "{!mc}cgi_pasture_sprite", {
                                            act: "upgrade",
                                            id: 1,
                                            spId: sp_id,
                                            tid: j,
                                            num: 1
                                        });
                                        if (("ecode" in act) && act["ecode"] == 0) {
                                            taskcheck["shengji"] += 1;
                                            mytool[tn[j - 1]]["num"] -= 1;
                                            sleep.push(0);
                                            logger.log("升级成功[精灵经验+" + act["addExp"] + "]");
                                            cs += 1;
                                            if (cs >= cishu[0]) {
                                                f1 = true;
                                                f2 = true;
                                                break;
                                            }
                                        }
                                        else {
                                            if ("direction" in act) {
                                                if (/等级|场|达|最|满/.test(act.direction)) {
                                                    f2 = true;
                                                }
                                                if (/不[足够]/.test(act.direction)) {
                                                    t_num += 1;
                                                }
                                                logger.error("升级失败[" + act.direction + "]");
                                            }
                                            else {
                                                logger.error("升级失败");
                                            }
                                            break;
                                        }
                                    }
                                    if (f2) {
                                        break;
                                    }
                                }
                                if (f1 || t_num >= tn.length) {
                                    break;
                                }
                            }
                        }
                        if (tk == "训练" && taskcheck["xunlian"] < 15) {
                            let cs = 0;
                            let tn = [398, 399];
                            for (let i = 0; i < jllist.length; i++) {
                                let f1 = false;
                                let t_num = 0;
                                let tclist = jllist[i]["tcList"];
                                tclist.sort((a, b) => {
                                    return a["tcValue"] - b["tcValue"];
                                });
                                for (let j = 0; j < tclist.length; j++) {
                                    let f2 = false;
                                    for (let k = 1; k <= tn.length; k++) {
                                        if (mytool[tn[k - 1]]["num"] < 10) {
                                            t_num += 1;
                                            continue;
                                        }
                                        let f3 = false;
                                        for (let c = 1; c <= cishu[0]; c++) {
                                            let tc_name = tclist[j]["tcName"] + tclist[j]["tcDesc"];
                                            let tc_type = "";
                                            if (tclist[j]["tcType"] == 0) {
                                                tc_type = "%";
                                            }
                                            let tc_tip = tc_name + tclist[j]["tcValue"] + tc_type;
                                            let tc_index = tclist[j]["tcIndex"];
                                            let tl_name = mytool[tn[k - 1]]["name"];
                                            let sp_name = jllist[i]["name"];
                                            let sp_id = jllist[i]["opt_id"];
                                            let act = await actpost("使用", "-" + tl_name + " => " + sp_name + "(" + sp_id + ")[" + tc_tip + "]", "{!mc}cgi_pasture_sprite", {
                                                act: "upgrade",
                                                id: 2,
                                                spId: sp_id,
                                                tcid: tc_index,
                                                candyId: k
                                            });
                                            if (("ecode" in act) && act["ecode"] == 0) {
                                                taskcheck["xunlian"] += 1;
                                                let xlstatus = "→";
                                                if ("status" in act) {
                                                    if (act["status"] == "failed") {
                                                        xlstatus = ("currValue" in act ? act["currValue"] + tc_type : "") + "↓";
                                                    }
                                                    else {
                                                        xlstatus = ("currValue" in act ? act["currValue"] + tc_type : "") + "↑";
                                                    }
                                                }
                                                mytool[tn[k - 1]]["num"] -= 10;
                                                sleep.push(0);
                                                logger.log("使用成功[" + xlstatus + "]");
                                                cs += 1;
                                                if (cs >= cishu[0]) {
                                                    f1 = true;
                                                    f2 = true;
                                                    f3 = true;
                                                    break;
                                                }
                                            }
                                            else {
                                                if ("direction" in act) {
                                                    if (/等级|场|达|最|满/.test(act.direction)) {
                                                        f3 = true;
                                                    }
                                                    if (/不[足够]/.test(act.direction)) {
                                                        t_num += 1;
                                                    }
                                                    logger.error("使用失败[" + act.direction + "]");
                                                }
                                                else {
                                                    logger.error("使用失败");
                                                }
                                                break;
                                            }
                                        }
                                        if (f3) {
                                            break;
                                        }
                                    }
                                    if (f2 || t_num >= tn.length) {
                                        break;
                                    }
                                }
                                if (f1 || t_num >= tn.length) {
                                    break;
                                }
                            }
                        }
                        if (tk == "玩耍" && taskcheck["wanshua"] < 15) {
                            let cs = 0;
                            let tn = [400, 401, 402];
                            for (let i = 0; i < jllist.length; i++) {
                                if (jllist[i]["playTime"] >= 5) {
                                    continue;
                                }
                                let f1 = false;
                                let t_num = 0;
                                for (let j = 1; j <= tn.length; j++) {
                                    if (mytool[tn[j - 1]]["num"] <= 0) {
                                        t_num += 1;
                                        continue;
                                    }
                                    let f2 = false;
                                    let pt = jllist[i]["playTime"];
                                    if (pt >= 5) {
                                        f2 = true;
                                    }
                                    for (let k = pt + 1; k <= 5; k++) {
                                        let tl_name = mytool[tn[j - 1]]["name"];
                                        let sp_name = jllist[i]["name"];
                                        let sp_id = jllist[i]["opt_id"];
                                        let act = await actpost("使用", "-" + tl_name + " => " + sp_name + "(" + sp_id + ")[" + k + "/5]", "{!mc}cgi_pasture_sprite", {
                                            act: "play",
                                            spId: sp_id,
                                            toolid: j,
                                            id: "1",
                                            num: "1"
                                        });
                                        if (("ecode" in act) && act["ecode"] == 0) {
                                            taskcheck["wanshua"] += 1;
                                            let s = [];
                                            if ("add_exp" in act) {
                                                s.push("精灵经验x" + act["add_exp"]);
                                            }
                                            else if ("add_coin" in act) {
                                                s.push("金币x" + act["add_coin"]);
                                            }
                                            else if ("add_gold" in act) {
                                                s.push("金钻x" + act["add_gold"]);
                                            }
                                            else if ("add_mcExp" in act) {
                                                s.push("牧场经验x" + act["add_mcExp"]);
                                            }
                                            mytool[tn[j - 1]]["num"] -= 1;
                                            sleep.push(0);
                                            logger.log("玩耍成功[" + s.join(",") + "]");
                                            if (k == 5) {
                                                f2 = true;
                                            }
                                            cs += 1;
                                            if (cs >= cishu[0]) {
                                                f1 = true;
                                                f2 = true;
                                                break;
                                            }
                                        }
                                        else {
                                            if ("direction" in act) {
                                                if (/等级|场|达|最|满/.test(act.direction)) {
                                                    f2 = true;
                                                }
                                                if (/不[足够]/.test(act.direction)) {
                                                    t_num += 1;
                                                }
                                                logger.error("玩耍失败信息3：" + act);
                                            }
                                            else {
                                                logger.error("玩耍失败信息4：" + act);
                                            }
                                            break;
                                        }
                                    }
                                    if (f2) {
                                        break;
                                    }
                                }
                                if (f1 || t_num >= tn.length) {
                                    break;
                                }
                            }
                        }
                    }
                    else {
                        logger.error("花园未配置精灵");
                    }
                }
                if (tk == "提升" && taskcheck["tisheng"] < 15) {
                    let bycjl = mysprite.filter(a => a["belong"] == 3);
                    if (bycjl.length > 0) {
                        let jllist = [];
                        for (let item1 of mychoice2) {
                            for (let item2 of bycjl) {
                                if (item1 == item2["opt_id"]) {
                                    jllist.push(item2);
                                    break;
                                }
                            }
                        }
                        if (jllist.length == 0) {
                            jllist = bycjl;
                            jllist.sort((a, b) => {
                                return a["Bility"] - b["Bility"];
                            });
                        }
                        let cs = 0;
                        let tn = [2271, 2272];
                        for (let i = 0; i < jllist.length; i++) {
                            let f1 = false;
                            let t_num = 0;
                            for (let j = 1; j <= tn.length; j++) {
                                if (mytool[tn[j - 1]]["num"] <= 0) {
                                    t_num += 1;
                                    continue;
                                }
                                let f2 = false;
                                for (let k = 1; k <= cishu[0]; k++) {
                                    let tl_name = mytool[tn[j - 1]]["name"];
                                    let sp_name = jllist[i]["name"];
                                    let sp_id = jllist[i]["opt_id"];
                                    let sp_bility = jllist[i]["Bility"];
                                    let act = await actpost("使用", "-" + tl_name + " => " + sp_name + "(" + sp_id + ")[" + sp_bility + "]", "{!mc}cgi_pasture_performe", {
                                        act: "bilityUp",
                                        spId: sp_id,
                                        Id: j
                                    });
                                    if (("ecode" in act) && act["ecode"] == 0) {
                                        taskcheck["tisheng"] += 1;
                                        let xlstatus = "→";
                                        let ref_bility;
                                        if ("attr" in act) {
                                            if (act["attr"] < jllist[i]["SpriteBility"][0]["bilityAttr"]) {
                                                xlstatus = "↓";
                                            }
                                            if (act["attr"] > jllist[i]["SpriteBility"][0]["bilityAttr"]) {
                                                xlstatus = "↑";
                                            }
                                            jllist[i]["SpriteBility"][0]["bilityAttr"] = act["attr"];
                                            jllist[i]["Bility"] = SpriteBility(jllist[i]);
                                            xlstatus = jllist[i]["Bility"] + xlstatus;
                                        }
                                        mytool[tn[j - 1]]["num"] -= 1;
                                        sleep.push(0);
                                        logger.log("使用成功[" + xlstatus + "]");
                                        cs += 1;
                                        if (cs >= cishu[0]) {
                                            f1 = true;
                                            f2 = true;
                                            break;
                                        }
                                    }
                                    else {
                                        if ("direction" in act) {
                                            if (/等级|场|达|最|满/.test(act.direction)) {
                                                f2 = true;
                                            }
                                            if (/不[足够]/.test(act.direction)) {
                                                t_num += 1;
                                            }
                                            logger.error("使用失败[" + act.direction + "]");
                                        }
                                        else {
                                            logger.error("使用失败");
                                        }
                                        break;
                                    }
                                }
                                if (f2) {
                                    break;
                                }
                            }
                            if (f1 || t_num >= tn.length) {
                                break;
                            }
                        }
                    }
                    else {
                        logger.error("表演场未配置精灵");
                    }
                }
                if (tk == "罐头" && taskcheck["guantou"] < 15) {
                    let getguantou = await actpost("获取工坊有机罐头信息", "", "{!mc}cgi_get_package", { act: "index" });
                    if (Array.isArray(getguantou) && getguantou.length > 1) {
                        let gtlist = [];
                        for (let item of getguantou) {
                            if (item["tName"] == "工坊有机罐头") {
                                gtlist.push(item);
                            }
                        }
                        if (gtlist.length > 0) {
                            let getanimal = await actpost("获取牧场饲养动物信息", "", "{!mc}cgi_enter", {
                                newitem: 2,
                                wd: 3
                            });
                            if (Array.isArray(getanimal?.animal) && getanimal?.animal.length > 1) {
                                let cs = 0;
                                getanimal["animal"].sort((a, b) => a["serial"] - b["serial"]);
                                for (let i = 0; i < getanimal["animal"].length; i++) {
                                    let animal = getanimal["animal"][i];
                                    if (animal["status"] < 6) {
                                        if (gtlist[0]["amount"] > 0 && cs < cishu[0]) {
                                            let feedcan = await actpost("投喂" + animal["serial"] + "号位" + animaldata[animal["cId"]] + " => " + gtlist[0]["tName"], "", "{!mc}cgi_feedcan", {
                                                serial: animal["serial"],
                                                tid: gtlist[0]["tId"],
                                                num: 1
                                            });
                                            if (feedcan?.ecode == 0 && ("animal" in feedcan)) {
                                                taskcheck["guantou"] += 1;
                                                cs += 1;
                                                gtlist[0]["amount"] -= 1;
                                            }
                                        }
                                        else {
                                            break;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
                if (tk == "培训" && taskcheck["peixun"] < 3) {
                    let hyjl = mysprite.filter(a => a["belong"] == 1 || a["belong"] == 2);
                    if (hyjl.length > 0) {
                        let jllist = [];
                        for (let item1 of mychoice1) {
                            for (let item2 of hyjl) {
                                if (item1 == item2["opt_id"]) {
                                    jllist.push(item2);
                                    break;
                                }
                            }
                        }
                        if (jllist.length == 0) {
                            jllist = hyjl;
                            jllist.sort((a, b) => {
                                return a["qzlv"] - b["qzlv"];
                            });
                        }
                        let cs = 0;
                        for (let i = 0; i < jllist.length; i++) {
                            let isend = false;
                            let sp_name = jllist[i]["name"];
                            let sp_id = jllist[i]["opt_id"];
                            let sp_qzlv = jllist[i]["qzlv"];
                            if (sp_qzlv >= 10) {
                                continue;
                            }
                            for (let j = 1; j <= 10 - sp_qzlv; j++) {
                                let act = await actpost("培训" + sp_name + "(" + sp_id + ")一次[qzlv:" + sp_qzlv + "]", "", "{!mc}cgi_pasture_sprite", {
                                    act: "upqz",
                                    spId: sp_id
                                });
                                if (("ecode" in act) && act["ecode"] == 0) {
                                    taskcheck["peixun"] += 1;
                                    sleep.push(0);
                                    logger.log("培训成功");
                                    cs += 1;
                                    if (cs >= cishu[0]) {
                                        isend = true;
                                        break;
                                    }
                                }
                                else {
                                    if ("direction" in act) {
                                        if (/等级|场|达|最|满/.test(act.direction)) {
                                        }
                                        if (/不[足够]/.test(act.direction)) {
                                            isend = true;
                                        }
                                        logger.error("培训失败[" + act.direction + "]");
                                    }
                                    else {
                                        logger.error("培训失败");
                                    }
                                    break;
                                }
                            }
                            if (isend) {
                                break;
                            }
                        }
                    }
                }
            }
        }
        cache.set("taskcheck", JSON.stringify(taskcheck), 'tomorrow');
        if (player.rule.battle_do) {
            await getbattlesprite();
            if (battlesprite.length > 0) {
                battlesprite.sort((a, b) => {
                    if (b["spriteLV"] == a["spriteLV"]) {
                        return a["quality"] - b["quality"];
                    }
                    else {
                        return b["spriteLV"] - a["spriteLV"];
                    }
                });
                await getbtindex();
                if (battleinfo?.ecode == 0) {
                    if (battleinfo["pktimes"] > 0) {
                        let lastone = [0, 0, 0];
                        for (let team of (battleinfo?.arena_teamlist || [])) {
                            for (let i = 0; i < team["teammember"].length; i++) {
                                if (team["teammember"][i].opt_id > 0) {
                                    lastone[0] = team.team_index;
                                    lastone[1] = i;
                                    lastone[2] = team["teammember"][i].opt_id;
                                }
                            }
                        }
                        for (let i = 0; i <= 2; i++) {
                            if (i == lastone[0]) {
                                let sp = [0, 0, 0, 0, 0, 0];
                                sp[lastone[1]] = lastone[2];
                                await setbattleteam(0, i, sp.join("|"));
                            }
                            else {
                                await setbattleteam(0, i, "0|0|0|0|0|0");
                            }
                        }
                        await getbtindex();
                        if (battleinfo?.ecode == 0) {
                            let stayone = [0, 0, 0];
                            for (let team of (battleinfo?.arena_teamlist || [])) {
                                for (let i = 0; i < team["teammember"].length; i++) {
                                    if (team["teammember"][i].opt_id > 0) {
                                        stayone[0] = team.team_index;
                                        stayone[1] = i;
                                        stayone[2] = team["teammember"][i].opt_id;
                                    }
                                }
                            }
                            if (btjl_check.length == 0) {
                                let x = 0;
                                let y = 0;
                                for (let i = 0; i < battlesprite.length; i++) {
                                    btjl[x][y] = battlesprite[i]["opt_id"];
                                    btjl_check.push(battlesprite[i]["opt_id"]);
                                    y += 1;
                                    if (y >= btjl[x].length) {
                                        x += 1;
                                        y = 0;
                                        if (x >= btjl.length) {
                                            break;
                                        }
                                    }
                                }
                            }
                            if (stayone[2] > 0 && btjl_check.includes(stayone[2]) && btjl[stayone[0]][stayone[1]] != stayone[2]) {
                                for (let i = 0; i < btjl.length; i++) {
                                    let isend = false;
                                    for (let j = 0; j < btjl[i].length; j++) {
                                        if (btjl[i][j] == stayone[2]) {
                                            btjl[i][j] = btjl[stayone[0]][stayone[1]];
                                            btjl[stayone[0]][stayone[1]] = stayone[2];
                                            isend = true;
                                            break;
                                        }
                                    }
                                    if (isend) {
                                        break;
                                    }
                                }
                            }
                            for (let i = 0; i < btjl.length; i++) {
                                await setbattleteam(1, i, btjl[i].join("|"));
                            }
                            let previousMatch;
                            while (1) {
                                if (!(await getbtindex()).isok)
                                    break;
                                const matchState = JSON.stringify([battleinfo.pktimes, battleinfo.match]);
                                if (matchState === previousMatch || !battleinfo.match?.length)
                                    break;
                                previousMatch = matchState;
                                if (battleinfo?.ecode == 0) {
                                    logger.log("今日剩余挑战次数:" + battleinfo["pktimes"] + "/10");
                                    let isend = false;
                                    battleinfo["match"].sort((a, b) => b["score"] - a["score"]);
                                    for (let i = battleinfo["match"].length - 1; i >= 0; i--) {
                                        if (battleinfo["pktimes"] <= 0) {
                                            isend = true;
                                            break;
                                        }
                                        let mit = battleinfo["match"][i];
                                        if (!(mit["pkts"] > 0)) {
                                            let btcheck = await tobattle(mit);
                                            if (btcheck.isok) {
                                                battleinfo["pktimes"] -= 1;
                                                break;
                                            }
                                            else {
                                                isend = true;
                                            }
                                        }
                                    }
                                    if (isend) {
                                        break;
                                    }
                                }
                            }
                        }
                    }
                }
            }
            else {
                logger.error("没有足够的精灵参与竞技排位赛");
            }
        }
        if (player.rule.battle_reward) {
            if ((await getbtreward()).isok) {
                let maxscore_l = ("000000000000000000000000000000" + btrewardinfo["maxscore_l"].toString(2)).slice(-duanConfrontJSON.length).split("").reverse();
                let pktimes_l = ("000000000000000000000000000000" + btrewardinfo["pktimes_l"].toString(2)).slice(-dayConfrontJSON.length).split("").reverse();
                for (let i = 0; i < pktimes_l.length; i++) {
                    if (btrewardinfo["pktimes"] >= dayCfdata[i + 1]["num"] && pktimes_l[i] == 0) {
                        await tobtreward(i + 1, 1);
                    }
                }
                for (let i = 0; i < maxscore_l.length; i++) {
                    if (btrewardinfo["maxscore"] >= duanCfdata[i + 1]["score"] && maxscore_l[i] == 0) {
                        await tobtreward(i + 1, 2);
                    }
                }
            }
            if ((await getseasonrecord()).isok) {
                for (let i = seasonrecord.length - 1; i >= 0; i--) {
                    let sr = seasonrecord[i];
                    if (sr?.gift_t == 0) {
                        await getseasonreward(sr.season);
                    }
                }
            }
        }
        if (player.rule.battle_like) {
            if (battleinfo?.seasonrank?.length > 0) {
                let n = 0;
                for (let i = 1; i <= battleinfo["liketimes"]; i++) {
                    let fit = battleinfo["seasonrank"][n];
                    if (!fit)
                        throw new Error("荣耀殿堂缺少第 " + (n + 1) + " 名点赞对象");
                    await tolike(fit);
                    n = n + 1;
                    if (n >= 3) {
                        n = 0;
                    }
                }
            }
        }
        if (player.rule.pk_do) {
            let pksprite = [], sl = [];
            for (let item of mysprite) {
                if (!sl.includes(item["opt_id"])) {
                    pksprite.push(item);
                    sl.push(item["opt_id"]);
                }
            }
            let dailyRule = [];
            let act = await actpost("获取每日比赛信息", "", "{!mc}cgi_pasture_sprite", { act: "newpk" });
            if (("ecode" in act) && act["ecode"] == 0) {
                dailyRule = act["dailyRule"];
                logger.log("获取成功");
            }
            else {
                if ("direction" in act) {
                    logger.error("获取失败[" + act.direction + "]");
                }
                else {
                    logger.error("获取失败");
                }
            }
            let pkcs = 5;
            if (vipStatus > 0) {
                pkcs = pkcs + (vipLv > 6 ? 2 : 1);
            }
            pksprite.sort((a, b) => b["spriteLV"] - a["spriteLV"]);
            for (let i = 0; i < pkjl.length; i++) {
                for (let j = 0; j < pkjl[i].length; j++) {
                    if (pkjl[i][j] > 0) {
                        let sit = pksprite.find(a => a["opt_id"] == pkjl[i][j]);
                        if (sit == void (0)) {
                            pkjl[i][j] = 0;
                        }
                    }
                }
            }
            if (dailyRule.length > 0) {
                for (let p = 0; p < pkTime.length; p++) {
                    let hyjl = pksprite.filter(a => a["spriteLV"] > 60 && a["spriteMainAttr"] == p + 1);
                    hyjl.sort((a, b) => b[MainAttr[p + 1][1]] - a[MainAttr[p + 1][1]]);
                    let sl = hyjl.map(a => a["opt_id"]);
                    for (let i = 0; i < pksprite.length; i++) {
                        let sit = pksprite[i];
                        if (!sl.includes(sit["opt_id"])) {
                            hyjl.push(sit);
                            sl.push(sit["opt_id"]);
                        }
                    }
                    if (hyjl.length > 0) {
                        if (pkTime[p] < pkcs) {
                            let pk_jl = [0, 0, 0, 0, 0, 0];
                            for (let i = 0; i < hyjl.length; i++) {
                                if (i < pk_jl.length) {
                                    pk_jl[i] = hyjl[i]["opt_id"];
                                }
                                else {
                                    break;
                                }
                            }
                            let todayjl = pkjl[p].join("|");
                            if (pkjl[p].join("|") == "0|0|0|0|0|0") {
                                todayjl = pk_jl.join("|");
                            }
                            for (let i = pkTime[p] + 1; i <= pkcs; i++) {
                                let pk_st = pkStamp + 5 - time.getTime();
                                if (pk_st > 0) {
                                    logger.log("倒计时" + fmtsec(pk_st) + "后继续比赛");
                                    await delay(pk_st);
                                }
                                let topk = await actpost("开始" + MainAttr[p + 1][0] + "赛场比赛", "(" + i + "/" + pkcs + ")[" + todayjl + "]", "{!mc}cgi_pasture_sprite", {
                                    act: "newpk",
                                    team: todayjl,
                                    type: 1,
                                    stage: p + 1
                                });
                                if (("ecode" in topk) && topk["ecode"] == 0) {
                                    let pkg = [];
                                    if (("pk_fish" in topk) && topk["pk_fish"] > 0) {
                                        pkg.push("小鱼苗x" + topk["pk_fish"]);
                                    }
                                    if (("pk_addCoin" in topk) && topk["pk_addCoin"] > 0) {
                                        pkg.push("金币x" + topk["pk_addCoin"]);
                                    }
                                    if (("pk_addGold" in topk) && topk["pk_addGold"] > 0) {
                                        pkg.push("金钻x" + topk["pk_addGold"]);
                                    }
                                    if (("pk_addHouseExp" in topk) && topk["pk_addHouseExp"] > 0) {
                                        pkg.push("精灵花园经验x" + topk["pk_addHouseExp"]);
                                    }
                                    if (("pk_littleExp" in topk) && topk["pk_littleExp"] > 0) {
                                        pkg.push("小瓶精灵升级药水x" + topk["pk_littleExp"]);
                                    }
                                    if (("pk_addToy" in topk) && topk["pk_addToy"] > 0) {
                                        pkg.push("普通精灵玩具x" + topk["pk_addToy"]);
                                    }
                                    if (("pk_extraTool" in topk) && topk["pk_extraTool"] > 0) {
                                        pkg.push("花园精华x" + topk["pk_extraTool"]);
                                    }
                                    if (player.rule.shiguang_do) {
                                        sleep.push(0);
                                    }
                                    pkStamp = time.getTime();
                                    logger.log("比赛完成(" + topk["score"] + ")[" + pkg.join(",") + "]");
                                }
                                else {
                                    if ("direction" in topk) {
                                        logger.error("操作失败[" + topk.direction + "]");
                                    }
                                    else {
                                        logger.error("操作失败");
                                    }
                                    break;
                                }
                            }
                        }
                    }
                    else {
                        logger.log("花园场上没有精灵可供" + MainAttr[p + 1][0] + "赛场比赛");
                    }
                }
            }
            if (hy_info && hy_info["l_draw"]) {
                let pkstar = [9, 18, 27, 36, 45];
                let giftflag = ("00000" + hy_info["l_draw"].toString(2)).split("").slice(-pkstar.length).reverse();
                for (let i = 0; i < pkstar.length; i++) {
                    if (hy_info["l_star"] >= pkstar[i] && giftflag[i] == 0) {
                        let pkgift = await actpost("领取每日比赛" + pkstar[i] + "星达标奖励", "", "{!mc}cgi_pasture_sprite", {
                            act: "pkgift",
                            id: i + 1,
                            stage: 0
                        });
                        if (("ecode" in pkgift) && pkgift["ecode"] == 0) {
                            let pkg = "";
                            if ("s" in pkgift) {
                                pkg = pkgift["s"].replace(/\s*$/, "");
                            }
                            logger.log("领取成功" + (pkg == "" ? "" : "[" + pkg + "]"));
                        }
                        else {
                            if ("direction" in pkgift) {
                                logger.error("领取失败[" + pkgift.direction + "]");
                            }
                            else {
                                logger.error("领取失败");
                            }
                        }
                    }
                }
            }
        }
        let now_t = new Date(time.getString());
        let hour_t = now_t.getHours();
        let next_t = new Date(time.getString());
        next_t.setHours(hour_t, 0, 0, 0);
        next_t.setTime(next_t.getTime() + 3660 * 1000);
        let t_sleep = Math.trunc((next_t.getTime() - now_t.getTime()) / 1000);
        if (t_sleep <= 0) {
            t_sleep = 0;
        }
        sleep.push(t_sleep);
        sleep.sort((a, b) => {
            return a - b;
        });
        logger.log("暂停" + sleep[0] + "秒后继续");
    }
    async function runTreasury() {
        if (player.rule.baokuchou?.length > 0) {
            let baoku = await actpost("获取精灵宝库信息", "", "{!mc}cgi_pasture_kingdoms_activity", { act: "a17index" });
            if (baoku?.ecode == 0) {
                logger.log("获取成功[累抽:" + baoku["total"] + ",积分:" + baoku["score"] + ",星辉币:" + baoku["toolnum"] + "]");
                if (baoku["free"] == 0 && player.rule.baokuchou.includes(1)) {
                    await bkchou("精灵宝库每日免费单抽", 1);
                }
                if (player.rule.baokuchou.includes(3)) {
                    while (baoku["toolnum"] >= 10) {
                        if ((await bkchou("精灵宝库星辉币十连抽", 2)).isok) {
                            baoku["toolnum"] -= 10;
                        }
                        else {
                            break;
                        }
                    }
                }
                if (player.rule.baokuchou.includes(2)) {
                    while (baoku["toolnum"] >= 1) {
                        if ((await bkchou("精灵宝库星辉币单抽", 1)).isok) {
                            baoku["toolnum"] -= 1;
                        }
                        else {
                            break;
                        }
                    }
                }
            }
            else {
                if ("direction" in baoku) {
                    logger.error("获取失败[" + baoku.direction + "]");
                }
                else {
                    logger.error("获取失败");
                }
            }
        }
        if (player.rule.qihuanchou?.length > 0) {
            let qihuan = await actpost("获取奇幻商店信息", "", "{!mc}cgi_pasture_kingdoms_activity", { act: "a22index" });
            if (qihuan?.ecode == 0) {
                logger.log("获取成功[累抽:" + qihuan["total"] + ",积分:" + qihuan["score"] + ",服饰币:" + qihuan["toolnum"] + "]");
                if (qihuan["free"] == 0 && player.rule.qihuanchou.includes(1)) {
                    await qhchou("奇幻商店每日免费单抽", 1);
                }
                if (player.rule.qihuanchou.includes(3)) {
                    while (qihuan["toolnum"] >= 10) {
                        if ((await qhchou("奇幻商店服饰币十连抽", 2)).isok) {
                            qihuan["toolnum"] -= 10;
                        }
                        else {
                            break;
                        }
                    }
                }
                if (player.rule.qihuanchou.includes(2)) {
                    while (qihuan["toolnum"] >= 1) {
                        if ((await qhchou("奇幻商店服饰币单抽", 1)).isok) {
                            qihuan["toolnum"] -= 1;
                        }
                        else {
                            break;
                        }
                    }
                }
            }
            else {
                if ("direction" in qihuan) {
                    logger.error("获取失败[" + qihuan.direction + "]");
                }
                else {
                    logger.error("获取失败");
                }
            }
        }
    }
    async function jlqyexc(git) {
        let ck = { isok: false, direction: "" };
        let act = await actpost("兑换精灵奇遇商店物品[" + git["name"] + "(" + (jlqyinfo["s" + git["value"]] + 1) + "/" + git["limit"] + ")]", "", "{!mc}cgi_pasture_kingdoms_activity", {
            act: "a20ex",
            id: git["value"]
        });
        if (act?.ecode == 0) {
            ck.isok = true;
            for (let item in act) {
                if (item in jlqyinfo) {
                    jlqyinfo[item] = act[item];
                }
            }
            let rw = showreward(act);
            logger.log("兑换成功" + (rw == "" ? "" : "[" + rw + "]"));
        }
        else {
            if ("direction" in act) {
                ck.direction = act.direction;
                logger.error("兑换失败[" + act.direction + "]");
            }
            else {
                logger.error("兑换失败");
            }
        }
        return ck;
    }
    async function jlqycalc(dn) {
        let ck = { isok: false, direction: "" };
        let act = await actpost("领取精灵奇遇累计抽奖" + jlqyConfig["reward"][dn] + "次达成奖励", "", "{!mc}cgi_pasture_kingdoms_activity", {
            act: "a20cal",
            type: dn + 1
        });
        if (act?.ecode == 0) {
            ck.isok = true;
            for (let item in act) {
                if (item in jlqyinfo) {
                    jlqyinfo[item] = act[item];
                }
            }
            let rw = showreward(act);
            logger.log("领取成功" + (rw == "" ? "" : "[" + rw + "]"));
        }
        else {
            if ("direction" in act) {
                ck.direction = act.direction;
                logger.error("领取失败[" + act.direction + "]");
            }
            else {
                logger.error("领取失败");
            }
        }
        return ck;
    }
    async function jlqychou(dn) {
        let ck = { isok: false, direction: "" };
        let act = await actpost("森林精灵抽奖" + (dn == 1 ? "一" : "十") + "次", "", "{!mc}cgi_pasture_kingdoms_activity", {
            act: "a20draw",
            type: dn
        });
        if (act?.ecode == 0) {
            ck.isok = true;
            for (let item in act) {
                if (item in jlqyinfo) {
                    jlqyinfo[item] = act[item];
                }
            }
            let rw = showreward(act);
            logger.log("抽奖成功" + (rw == "" ? "" : "[" + rw + "]"));
        }
        else {
            if ("direction" in act) {
                ck.direction = act.direction;
                logger.error("抽奖失败[" + act.direction + "]");
            }
            else {
                logger.error("抽奖失败");
            }
        }
        return ck;
    }
    async function jlqylibao(dn) {
        let ck = { isok: false, direction: "" };
        let act = await actpost("购买精灵奇遇返利礼包" + dn, "", "{!mc}cgi_pasture_kingdoms_activity", {
            act: "a20buy",
            id: dn
        });
        if (act?.ecode == 0) {
            ck.isok = true;
            for (let item in act) {
                if (item in jlqyinfo) {
                    jlqyinfo[item] = act[item];
                }
            }
            let rw = showreward(act);
            logger.log("购买成功" + (rw == "" ? "" : "[" + rw + "]"));
        }
        else {
            if ("direction" in act) {
                ck.direction = act.direction;
                logger.error("购买失败[" + act.direction + "]");
            }
            else {
                logger.error("购买失败");
            }
        }
        return ck;
    }
    async function jlqysign(dn) {
        let ck = { isok: false, direction: "" };
        let act = await actpost("领取精灵奇遇活跃任务" + dn + "奖励", "", "{!mc}cgi_pasture_kingdoms_activity", {
            act: "a20drawtask",
            id: dn
        });
        if (act?.ecode == 0) {
            ck.isok = true;
            for (let item in act) {
                if (item in jlqyinfo) {
                    jlqyinfo[item] = act[item];
                }
            }
            let rw = showreward(act);
            logger.log("领取成功" + (rw == "" ? "" : "[" + rw + "]"));
        }
        else {
            if ("direction" in act) {
                ck.direction = act.direction;
                logger.error("领取失败[" + act.direction + "]");
            }
            else {
                logger.error("领取失败");
            }
        }
        return ck;
    }
    async function getjlqy() {
        let ck = { isok: false, direction: "" };
        jlqyinfo = {};
        let act = await actpost("获取精灵奇遇信息(" + jlqyConfig["acttime"] + ")", "", "{!mc}cgi_pasture_kingdoms_activity", { act: "a20index" });
        if (act?.ecode == 0) {
            ck.isok = true;
            jlqyinfo = act;
            logger.log("获取成功[累抽" + act["total"] + ",奇遇券:" + act["tool"] + ",奇遇积分:" + act["tool1"] + ",活跃积分:" + act["tool2"] + "]");
        }
        else {
            if ("direction" in act) {
                ck.direction = act.direction;
                logger.error("获取失败[" + act.direction + "]");
            }
            else {
                logger.error("获取失败");
            }
        }
        return ck;
    }
    async function getseasonreward(id) {
        let ck = { isok: false, direction: "" };
        let act = await actpost("领取赛季" + id + "奖励", "", "{!mc}cgi_pasture_sprite_battle", {
            act: "arena_reward",
            id: id,
            opt: 3
        });
        if (act?.ecode == 0) {
            ck.isok = true;
            logger.log("领取成功" + ("s" in act ? "[" + act.s + "]" : ""));
        }
        else {
            if ("direction" in act) {
                ck.direction = act.direction;
                logger.error("领取失败[" + act.direction + "]");
            }
            else {
                logger.error("领取失败");
            }
        }
        return ck;
    }
    async function getseasonrecord() {
        let ck = { isok: false, direction: "" };
        seasonrecord = [];
        let act = await actpost("获取赛季回顾信息", "", "{!mc}cgi_pasture_sprite_battle", {
            act: "arena_opt",
            season_b: -1,
            opt: 6
        });
        if (act?.ecode == 0) {
            ck.isok = true;
            seasonrecord = act?.history || [];
            logger.log("获取成功");
        }
        else {
            if ("direction" in act) {
                ck.direction = act.direction;
                logger.error("获取失败[" + act.direction + "]");
            }
            else {
                logger.error("获取失败");
            }
        }
        return ck;
    }
    async function ydflrwdraw(id, jf) {
        let ck = { isok: false, direction: "" };
        let act = await actpost("领取月度福利任务奖励" + id, "", "{!mc}cgi_pasture_sprite_garden", {
            act: "taskdraw",
            id: id
        });
        if (act?.ecode == 0) {
            ck.isok = true;
            logger.log("领取成功[积分+" + jf + "]");
        }
        else {
            if ("direction" in act) {
                ck.direction = act.direction;
                logger.error("领取失败[" + act.direction + "]");
            }
            else {
                logger.error("领取失败");
            }
        }
        return ck;
    }
    async function ydflrwexchange(id) {
        let ck = { isok: false, direction: "" };
        let act = await actpost("兑换月度福利积分奖励" + id, "", "{!mc}cgi_pasture_sprite_garden", { act: "taskex", id: id });
        if (act?.ecode == 0) {
            ck.isok = true;
            logger.log("兑换成功" + ("s" in act ? "[" + act?.s + "]" : ""));
        }
        else {
            if ("direction" in act) {
                ck.direction = act.direction;
                logger.error("兑换失败[" + act.direction + "]");
            }
            else {
                logger.error("兑换失败");
            }
        }
        return ck;
    }
    async function tolike(fit) {
        let ck = { isok: false, direction: "" };
        let act = await actpost("点赞-" + fit["nick"] + "[" + fit["QQ"] + "]", "", "{!mc}cgi_pasture_sprite_battle", {
            act: "arena_opt",
            fuin: fit["QQ"],
            opt: 8
        });
        if (act?.ecode == 0) {
            ck.isok = true;
            logger.log("点赞完成");
        }
        else {
            if ("direction" in act) {
                ck.direction = act.direction;
                logger.error("点赞失败[" + act.direction + "]");
            }
            else {
                logger.error("点赞失败");
            }
        }
        return ck;
    }
    async function tobattle(fit) {
        let ck = { isok: false, direction: "" };
        let act = await actpost("挑战-" + fit["name"] + "(" + fit["id"] + ")", "", "{!mc}cgi_pasture_sprite_battle", {
            act: "arena_pk",
            teamindex: "0,1,2",
            fuin: fit["id"]
        });
        if (act?.ecode == 0) {
            ck.isok = true;
            logger.log("挑战完成[" + ("add_score" in act ? "胜,积分+" + act["add_score"] : "败") + "]");
        }
        else {
            if ("direction" in act) {
                ck.direction = act.direction;
                logger.error("挑战失败[" + act.direction + "]");
            }
            else {
                logger.error("挑战失败");
            }
        }
        return ck;
    }
    async function setbattleteam(set, tindex, team) {
        let ck = { isok: false, direction: "" };
        let act_des = "下阵";
        if (set == 1) {
            act_des = "上阵";
        }
        let arr = team.split("|");
        for (let i = 0; i < arr.length; i++) {
            let sit = battlesprite.find(a => a["opt_id"] == arr[i]);
            if (sit != void (0)) {
                arr[i] = spritedata[sit["spriteId"]]["name"] + "(" + arr[i] + ")";
            }
        }
        let act = await actpost(act_des + "竞技排位赛编队" + (tindex + 1), "", "{!mc}cgi_pasture_sprite_battle", {
            act: "arena_opt",
            opt: 1,
            tindex: tindex,
            team: team
        });
        if (act?.ecode == 0) {
            ck.isok = true;
            logger.log(act_des + "成功" + (set == 1 ? "[" + arr.join("|") + "]" : ""));
        }
        else {
            if ("direction" in act) {
                ck.direction = act.direction;
                logger.error(act_des + "失败[" + act.direction + "]");
            }
            else {
                logger.error(act_des + "失败");
            }
        }
        return ck;
    }
    async function getbtindex() {
        let ck = { isok: false, direction: "" };
        battleinfo = state.battleinfo = {};
        let act = await actpost("获取精灵竞技排位赛信息", "", "{!mc}cgi_pasture_sprite_battle", { act: "arena_index" });
        if (act?.ecode == 0) {
            ck.isok = true;
            battleinfo = state.battleinfo = act;
            battleinfo["rankself"] = 0;
            battleinfo["seasonrank"] = [];
            let act2 = await actpost("获取精灵竞技排位赛排名", "", "{!mc}cgi_pasture_sprite_battle", {
                act: "arena_opt",
                opt: 5
            });
            if (act2?.ecode == 0) {
                battleinfo["rankself"] = act2?.self || 0;
            }
            logger.log("获取成功[赛季:" + battleinfo["season"] + ",排名:" + battleinfo["rankself"] + ",段位积分:" + getBattleDuanDesc(battleinfo["score"]) + "(" + battleinfo["score"] + "/" + getBattleNextScore(battleinfo["score"]) + "),点赞:" + (10 - battleinfo["liketimes"]) + "/10" + "]");
            let likeact = await actpost("获取精灵竞技排位赛荣耀殿堂赛季信息", "", "{!mc}cgi_pasture_sprite_battle", {
                act: "arena_opt",
                season_honor: battleinfo["season"],
                opt: 7
            });
            if (likeact?.ecode == 0) {
                battleinfo["seasonrank"] = likeact?.rank || [];
                logger.log("获取成功");
            }
            else {
                if ("direction" in likeact) {
                    logger.error("获取失败[" + likeact.direction + "]");
                }
                else {
                    logger.error("获取失败");
                }
            }
        }
        else {
            if ("direction" in act) {
                ck.direction = act.direction;
                logger.error("获取失败[" + act.direction + "]");
            }
            else {
                logger.error("获取失败");
            }
        }
        return ck;
    }
    async function getbattlesprite() {
        let ck = { isok: false, direction: "" };
        battlesprite = [];
        let act = await actpost("获取可编队精灵信息", "", "{!mc}cgi_pasture_sprite", { act: "func", opt: 2 });
        if (act?.ecode == 0) {
            ck.isok = true;
            battlesprite = act?.spritelist || [];
            logger.log("获取成功");
        }
        else {
            if ("direction" in act) {
                ck.direction = act.direction;
                logger.error("获取失败[" + act.direction + "]");
            }
            else {
                logger.error("获取失败");
            }
        }
        return ck;
    }
    async function getbtreward() {
        let ck = { isok: false, direction: "" };
        btrewardinfo = {};
        let act = await actpost("获取精灵竞技排位赛奖励信息", "", "{!mc}cgi_pasture_sprite_battle", {
            act: "arena_reward",
            opt: 5
        });
        if (act?.ecode == 0) {
            ck.isok = true;
            btrewardinfo = act;
            logger.log("获取成功");
        }
        else {
            if ("direction" in act) {
                ck.direction = act.direction;
                logger.error("获取失败[" + act.direction + "]");
            }
            else {
                logger.error("获取失败");
            }
        }
        return ck;
    }
    async function tobtreward(id, opt) {
        let ck = { isok: false, direction: "" };
        let act = await actpost("领取精灵竞技排位赛" + (opt == 1 ? "每日" : "段位") + "奖励" + id + "[" + (opt == 1 ? dayCfdata[id]["des"] : duanCfdata[id]["des"]) + "]", "", "{!mc}cgi_pasture_sprite_battle", {
            act: "arena_reward",
            id: id,
            opt: opt
        });
        if (act?.ecode == 0) {
            ck.isok = true;
            logger.log("领取成功[" + act?.s + "]");
        }
        else {
            if ("direction" in act) {
                ck.direction = act.direction;
                logger.error("领取失败[" + act.direction + "]");
            }
            else {
                logger.error("领取失败");
            }
        }
        return ck;
    }
    async function upgoldtree(fid) {
        let ck = { isok: false, goldtree: null, direction: "" };
        let act = await actpost("升级" + fid + "号金钻树", "", "{!mc}cgi_pasture_sprite", {
            act: "goldfield",
            opt: 2,
            id: fid
        });
        if (act?.ecode == 0) {
            ck.isok = true;
            let gf = act?.goldfields.find(a => a["id"] == fid);
            if (gf != void (0)) {
                ck.goldtree = gf;
                logger.log("升级中[lv" + gf["lv"] + " => lv" + (gf["lv"] + 1) + "," + fmtsec(gf["et"] - gf["bt"]) + "]");
            }
        }
        else {
            if ("direction" in act) {
                ck.direction = act.direction;
                logger.error("升级失败[" + act.direction + "]");
            }
            else {
                logger.error("升级失败");
            }
        }
        return ck;
    }
    async function collectgoldtree() {
        let ck = { isok: false, direction: "" };
        let act = await actpost("一键收取金钻树", "", "{!mc}cgi_pasture_sprite", { act: "goldfield", opt: 6 });
        if (act?.ecode == 0) {
            ck.isok = true;
            logger.log("收取成功[金钻+" + act["additem"] + "]");
        }
        else {
            if ("direction" in act) {
                ck.direction = act.direction;
                logger.error("收取失败[" + act.direction + "]");
            }
            else {
                logger.error("收取失败");
            }
        }
        return ck;
    }
    async function toopenfd(fit, fnum) {
        let ck = { isok: false, direction: "" };
        let act = await actpost("打开" + fit["name"] + "(" + fit["id"] + ")x" + fnum, "", "{!mc}cgi_pasture_altas_fudai", {
            type: String(fit["id"]).slice(-1),
            num: fnum
        });
        if (act?.ecode == 0) {
            ck.isok = true;
            let pkg = [];
            if ("reward_id" in act) {
                for (let item of act["reward_id"]) {
                    let tn = "未知(" + item["id"] + ")x1";
                    if (item["id"] in animaldata) {
                        tn = animaldata[item["id"]] + "(" + item["id"] + ")x1";
                    }
                    pkg.push(tn);
                }
            }
            logger.log("打开成功" + (pkg.length > 0 ? "[" + pkg.join(" ") + "]" : ""));
        }
        else {
            if ("direction" in act) {
                ck.direction = act.direction;
                logger.error("打开失败[" + act.direction + "]");
            }
            else {
                logger.error("打开失败");
            }
        }
        return ck;
    }
    async function bkchou(tip, tid) {
        let ck = { isok: false, direction: "" };
        let act = await actpost(tip, "", "{!mc}cgi_pasture_kingdoms_activity", { act: "a17draw", opt: 1, type: tid });
        if (act?.ecode == 0) {
            ck.isok = true;
            let pkg = "";
            if ("s" in act) {
                pkg = act["s"].replace(/\s*$/, "");
            }
            logger.log("抽奖成功" + (pkg == "" ? "" : "[" + pkg + "]"));
        }
        else {
            if ("direction" in act) {
                ck.direction = act.direction;
                logger.error("抽奖失败[" + act.direction + "]");
            }
            else {
                logger.error("抽奖失败");
            }
        }
        return ck;
    }
    async function qhchou(tip, tid) {
        let ck = { isok: false, direction: "" };
        let act = await actpost(tip, "", "{!mc}cgi_pasture_kingdoms_activity", { act: "a22draw", opt: 1, type: tid });
        if (act?.ecode == 0) {
            ck.isok = true;
            let pkg = "";
            if ("s" in act) {
                pkg = act["s"].replace(/\s*$/, "");
            }
            logger.log("抽奖成功" + (pkg == "" ? "" : "[" + pkg + "]"));
        }
        else {
            if ("direction" in act) {
                ck.direction = act.direction;
                logger.error("抽奖失败[" + act.direction + "]");
            }
            else {
                logger.error("抽奖失败");
            }
        }
        return ck;
    }
    async function getrankgift(rn) {
        let isok = false;
        let act = await actpost("领取", "联欢排行榜奖励", "{!mc}cgi_pasture_kingdoms_activity", { act: "a15rank", type: rn });
        if (("ecode" in act) && act["ecode"] == 0) {
            isok = true;
            let pkg = [];
            if ("s" in act) {
                pkg.push(act["s"].replace(/\s+$/, ""));
            }
            if ("pkg" in act) {
                for (let item of act["pkg"]) {
                    pkg.push(item["name"] + "x" + item["num"]);
                }
            }
            logger.log("领取成功" + (pkg.length > 0 ? "[" + pkg.join(" ") + "]" : ""));
        }
        else {
            if ("direction" in act) {
                logger.error("领取失败[" + act.direction + "]");
            }
            else {
                logger.error("领取失败");
            }
        }
        return isok;
    }
    async function getscoregift(jn) {
        let isok = false;
        let act = await actpost("领取", "联欢积分礼包" + (jn), "{!mc}cgi_pasture_kingdoms_activity", {
            act: "a15drawcum",
            id: jn
        });
        if (("ecode" in act) && act["ecode"] == 0) {
            isok = true;
            logger.log("领取成功" + ("s" in act ? "[" + act["s"].replace(/\s+$/, "") + "]" : ""));
        }
        else {
            if ("direction" in act) {
                if (/不(满|够|足)/.test(act.direction)) {
                    isok = true;
                }
                logger.error("领取失败[" + act.direction + "]");
            }
            else {
                logger.error("领取失败");
            }
        }
        return isok;
    }
    async function getlhtask(tn) {
        let isok = false;
        let act = await actpost("领取", "联欢任务" + (tn) + "奖励", "{!mc}cgi_pasture_kingdoms_activity", {
            act: "a15drawtask",
            id: tn
        });
        if (("ecode" in act) && act["ecode"] == 0) {
            isok = true;
            logger.log("领取成功" + ("s" in act ? "[" + act["s"].replace(/\s+$/, "") + "]" : ""));
        }
        else {
            if ("direction" in act) {
                logger.error("领取失败[" + act.direction + "]");
            }
            else {
                logger.error("领取失败");
            }
        }
        return isok;
    }
    async function getnick(nick_arr) {
        let uin_nick = {};
        let act = await actpost("获取", "昵称", "{!nc}query", {
            act: 2010029,
            type: 1,
            hide: 0,
            uinlist: nick_arr.join(",")
        });
        if (("ecode" in act) && act["ecode"] == 0) {
            for (let item of act["name"]) {
                uin_nick[item["uin"]] = item["nick"].replace(/^\s+$/, "");
            }
        }
        return uin_nick;
    }
    async function getdailytask() {
        let missiondesc = [
            "自家表演|1|2",
            "去人家表演|1|2",
            "能力提升|1|3",
            "踢台胜利|1|3",
            "打开幸运礼盒|1|3"
        ];
        let limit_info = [20, 80, 120, 160, 200];
        let act1 = await actpost("获取精灵表演场每日任务信息", "", "{!mc}cgi_pasture_multiperforme", { act: "dailyMission" });
        if (act1.ecode == 0) {
            let mission = [];
            let mshow = [];
            for (let i = 0; i < act1["missionList"].length; i++) {
                let item = act1["missionList"][i];
                let mdesc = missiondesc[i].split("|");
                let sta = "未";
                if (item["state"] == 0 && item["count"] >= Number(mdesc[1])) {
                    sta = "领";
                    mission.push([i + 1, item["id"], Number(mdesc[2])]);
                }
                if (item["state"] > 0) {
                    sta = "完";
                }
                let mit = sta + ":" + mdesc[0] + mdesc[1] + "次(" + item["count"] + "/" + mdesc[1] + ")";
                mshow.push(mit);
            }
            logger.log("获取成功[活跃点" + act1["activityNum"] + "]\n" + mshow.join("\n"));
            for (let item of mission) {
                let act2 = await actpost("领取精灵表演场任务" + item[0] + "奖励", "", "{!mc}cgi_pasture_multiperforme", {
                    act: "dailyMission",
                    missionId: item[1]
                });
                if (act2.ecode == 0) {
                    let pkg = [];
                    if ("pkg" in act2) {
                        for (let gitem of act2["pkg"]) {
                            pkg.push(gitem["name"] + "x" + gitem["num"]);
                        }
                    }
                    act1["activityNum"] += item[2];
                    logger.log("领取成功" + (pkg.length > 0 ? "[" + pkg.join(",") + "]" : ""));
                }
                else {
                    if ("direction" in act2) {
                        logger.error("领取失败[" + act2.direction + "]");
                    }
                    else {
                        logger.error("领取失败");
                    }
                }
            }
            let lj_bin = ("00000" + act1["activityLimit"].toString(2)).slice(-5).split("").reverse();
            for (let i = 0; i < limit_info.length; i++) {
                if (lj_bin[i] == 0 && act1["activityNum"] >= limit_info[i]) {
                    let act3 = await actpost("领取精灵表演场累计活跃点" + limit_info[i] + "达成奖励", "", "{!nc}exchange", {
                        act: 2179002,
                        id: i + 1
                    });
                    if (act3.ecode == 0) {
                        let pkg = [];
                        if ("pkg" in act3) {
                            for (let gitem of act3["pkg"]) {
                                pkg.push(gitem["name"] + "x" + gitem["num"]);
                            }
                        }
                        logger.log("领取成功" + (pkg.length > 0 ? "[" + pkg.join(",") + "]" : ""));
                    }
                    else {
                        if ("direction" in act3) {
                            logger.error("领取失败[" + act3.direction + "]");
                        }
                        else {
                            logger.error("领取失败");
                        }
                    }
                }
            }
        }
        else {
            if ("direction" in act1) {
                logger.error("获取失败[" + act1.direction + "]");
            }
            else {
                logger.error("获取失败");
            }
        }
    }
    async function getsponsorbox() {
        let iscollect = false;
        let ssb = {};
        let act1 = await actpost("获取", "精灵表演场赞助箱信息", "{!mc}cgi_pasture_multiperforme", {
            act: "sponorShip",
            Id: 1
        });
        if (("ecode" in act1) && act1["ecode"] == 0) {
            let s1 = [];
            if ("sponorShipData" in act1) {
                for (let item1 of act1["sponorShipData"]) {
                    let s2 = [];
                    for (let item2 of item1["moneyList"]) {
                        s2.push((item2["tcId"] in vtooldata ? vtooldata[item2["tcId"]] : "未知") + "x" + item2["tcValue"]);
                    }
                    let line = fmtdt(new Date(1000 * item1["time"])) + "," + item1["nickName"] + "[" + item1["uin"] + "]在" + item1["stageId"] + "号舞台留下[" + s2.join(",") + "]";
                    s1.push(line);
                }
            }
            if (s1.length > 0) {
                iscollect = true;
                logger.log("获取成功\n" + s1.join("\n"));
            }
            else {
                logger.log("获取成功[暂时没有可收取内容]");
            }
        }
        else {
            if ("direction" in act1) {
                logger.error("获取失败[" + act1.direction + "]");
            }
            else {
                logger.error("获取失败");
            }
        }
        if (iscollect) {
            let act2 = await actpost("收取", "精灵表演场赞助箱", "{!mc}cgi_pasture_multiperforme", {
                act: "sponorShip",
                Id: 3
            });
            if (("ecode" in act2) && act2["ecode"] == 0) {
                if ("pkg" in act2) {
                    for (let item of act2["pkg"]) {
                        if (!(item["tcId"] in ssb)) {
                            ssb[item["tcId"]] = item["tcValue"];
                        }
                        else {
                            ssb[item["tcId"]] += item["tcValue"];
                        }
                    }
                }
                let s = [];
                for (let item in ssb) {
                    s.push((item in vtooldata ? vtooldata[item] : "未知") + "x" + ssb[item]);
                }
                logger.log("收取成功[" + s.join(",") + "]");
            }
            else {
                if ("direction" in act2) {
                    logger.error("收取失败[" + act2.direction + "]");
                }
                else {
                    logger.error("收取失败");
                }
            }
        }
        return ssb;
    }
    async function sellsponsorbox(tid, tnum) {
        let isok = false;
        let act = await actpost("卖出", "-" + (tid in vtooldata ? vtooldata[tid] : "未知") + "x" + tnum, "{!mc}cgi_pasture_performe", {
            act: "wareHouse",
            Id: 3,
            tooId: tid,
            num: tnum
        });
        if (("ecode" in act) && act["ecode"] == 0) {
            isok = true;
            logger.log("卖出成功");
        }
        else {
            if ("direction" in act) {
                logger.error("卖出失败[" + act.direction + "]");
            }
            else {
                logger.error("卖出失败");
            }
        }
        return isok;
    }
    async function getsgsign(dn) {
        let isok = false;
        let act = await actpost("领取", "时光累登" + (dn) + "天奖励", "{!mc}cgi_pasture_kingdoms_activity", {
            act: "a16draw",
            id: dn
        });
        if (("ecode" in act) && act["ecode"] == 0) {
            isok = true;
            logger.log("领取成功" + ("s" in act ? "[" + act["s"].replace(/\s+$/, "") + "]" : ""));
        }
        else {
            if ("direction" in act) {
                logger.error("领取失败[" + act.direction + "]");
            }
            else {
                logger.error("领取失败");
            }
        }
        return isok;
    }
    async function getsgtask(tn) {
        let isok = false;
        let act = await actpost("领取", "时光任务" + (tn) + "奖励", "{!mc}cgi_pasture_kingdoms_activity", {
            act: "a16task",
            id: tn
        });
        if (("ecode" in act) && act["ecode"] == 0) {
            isok = true;
            logger.log("领取成功" + ("s" in act ? "[" + act["s"].replace(/\s+$/, "") + "]" : ""));
        }
        else {
            if ("direction" in act) {
                logger.error("领取失败[" + act.direction + "]");
            }
            else {
                logger.error("领取失败");
            }
        }
        return isok;
    }
    async function getjztask(tn) {
        let isok = false;
        let act = await actpost("领取", "家族任务" + (tn) + "奖励", "{!mc}cgi_pasture_family", {
            act: "task",
            task_type: "exchange",
            draw_id: tn
        });
        if (("ecode" in act) && act["ecode"] == 0) {
            isok = true;
            logger.log("领取成功");
        }
        else {
            if ("direction" in act) {
                logger.error("领取失败[" + act.direction + "]");
            }
            else {
                logger.error("领取失败");
            }
        }
        return isok;
    }
    async function getvtool() {
        let vtool = await actpost("获取", "精灵道具信息", "{!nc}cgi_farm_get_virtualtools", { appid: 358 });
        if (("ecode" in vtool) && vtool["ecode"] == 0) {
            for (let item of vtool["virtualtool"]) {
                if (item["id"] in mytool) {
                    mytool[item["id"]]["num"] = item["num"];
                }
            }
            //logger.log("获取成功");
        }
        else {
            if ("direction" in vtool) {
                logger.error("获取失败[" + vtool.direction + "]");
            }
            else {
                logger.error("获取失败");
            }
        }
    }
    async function actpost(action, tip, posturl, postdata) {
        let get_back = {};
        let set_call = {
            name: action + tip,
            url: posturl,
            data: postdata
        };
        for (let i = 0; i <= 4; i++) {
            let direction = "";
            let call_back = await request(set_call);
            await delay(1);
            if ("direction" in call_back) {
                direction = call_back["direction"];
            }
            if (("__status__" in call_back) && /^50\d$/.test(call_back["__status__"])) {
                direction = "服务器状态异常";
            }
            if (!/频繁|繁忙|异常/.test(direction)) {
                get_back = call_back;
                if (i == 0) {
                    await delay(2);
                }
                break;
            }
            await delay(2 + i * 5);
        }
        return get_back;
    }
    function getBattleDuanDesc(score) {
        let lastindex = rankConfrontJSON.length - 1;
        let r_des = rankConfrontJSON[0]["duanDes"] + rankConfrontJSON[0]["star"];
        for (let i = 0; i < rankConfrontJSON.length; i++) {
            let rit = rankConfrontJSON[i];
            if (score < rit["score"]) {
                break;
            }
            r_des = rit["duanDes"] + rit["star"];
        }
        if (score > rankConfrontJSON[lastindex]["score"]) {
            r_des = rankConfrontJSON[lastindex]["duanDes"] + rankConfrontJSON[lastindex]["star"];
        }
        return (r_des + "星");
    }
    function getBattleNextScore(score) {
        let lastindex = rankConfrontJSON.length - 1;
        let s = rankConfrontJSON[0]["score"];
        for (let i = 0; i < rankConfrontJSON.length; i++) {
            if (score < rankConfrontJSON[i]["score"]) {
                break;
            }
            if (i < lastindex) {
                s = rankConfrontJSON[i + 1]["score"];
            }
        }
        if (score > rankConfrontJSON[lastindex]["score"]) {
            s = rankConfrontJSON[lastindex]["score"];
        }
        return s;
    }
    function getMaxElfinLv(level) {
        let maxlv = 0;
        let lid = 10000 + level;
        if ((lid in confdata) && ("spriteMaxLevel" in confdata[lid])) {
            maxlv = confdata[lid]["spriteMaxLevel"];
        }
        return maxlv;
    }
    function getNameByMood(mood) {
        let result = "";
        if (mood <= 0) {
            result = moods[0];
        }
        else if (mood < 21) {
            result = moods[1];
        }
        else if (mood < 41) {
            result = moods[2];
        }
        else if (mood < 61) {
            result = moods[3];
        }
        else if (mood < 81) {
            result = moods[4];
        }
        else {
            result = moods[5];
        }
        return result;
    }
    function SpriteBility(sp) {
        let bility = 0;
        let bilityAttr = "SpriteBility" in sp ? Math.trunc(sp["SpriteBility"][0]["bilityAttr"]) : 0;
        return Math.trunc((sp["performace"] + sp["sport"] + sp["outlook"]) * 0.3 + bility + bilityAttr);
    }
    function SpriteBysj(sp) {
        let Bysj = "SpriteAttrData" in sp ? Number(SpriteCultivate(sp)[0]) : 0;
        return sp["performace"] * 3 + Bysj;
    }
    function SpriteShxl(sp) {
        let Shxl = "SpriteAttrData" in sp ? Number(SpriteCultivate(sp)[1]) : 0;
        let a = sp["sport"] * 0.1 + Shxl;
        return Number(a.toFixed(2));
    }
    function SpriteXysj(sp) {
        let Xysj = "SpriteAttrData" in sp ? Number(SpriteCultivate(sp)[2]) : 0;
        let a = sp["outlook"] * 0.02 + Xysj;
        return Math.round(a * 10) / 10;
    }
    function SpriteCultivate(sp) {
        let k = 0;
        let Bysj = 0;
        let Shxl = 0;
        let Xysj = 0;
        for (let i = 0; i < sp["SpriteAttrData"].length; i++) {
            if (sp["SpriteAttrData"][i].tcId_Lv > 0) {
                for (k = 0; k < 3; k++) {
                    if (CultivateArr[i].info.length - 1 >= k) {
                        if (CultivateArr[i].info[k].info == "表演时长") {
                            Bysj += CultivateArr[i].info[k].num * sp["SpriteAttrData"][i].tcId_Lv;
                        }
                        else if (CultivateArr[i].info[k].info == "单位收获") {
                            Shxl += CultivateArr[i].info[k].num * sp["SpriteAttrData"][i].tcId_Lv;
                        }
                        else {
                            Xysj += CultivateArr[i].info[k].num * sp["SpriteAttrData"][i].tcId_Lv;
                        }
                    }
                }
            }
        }
        return [Bysj, Shxl, Xysj];
    }
    function getElfinMaxExp(level) {
        let result = 0;
        let eid = 20000 + level;
        if ((eid in confdata) && ("maxSpriteExp" in confdata[eid])) {
            result = Number(confdata[eid]["maxSpriteExp"]);
        }
        return result;
    }
    function bigNum(t) {
        let bn = t.toString();
        let utip = [[17, "京"], [13, "兆"], [9, "亿"], [5, "万"]];
        for (let i = 0; i < utip.length; i++) {
            if (bn.length >= utip[i][0]) {
                let reg = new RegExp(".{" + (utip[i][0] - 2) + "}$");
                bn = bn.replace(reg, "").replace(/(?=.$)/, ".").replace(/\.0$/, "") + utip[i][1];
                break;
            }
        }
        return bn;
    }
    function showreward(gl) {
        let pkg = [];
        if (("pkg" in gl) && gl["pkg"].length > 0) {
            for (let item of gl["pkg"]) {
                pkg.push(item["name"] + "x" + item["num"]);
            }
        }
        if (("s" in gl) && gl["s"] != "") {
            pkg = gl["s"].replace(/\s+$/, "").split(/\n+/);
        }
        return (pkg.length > 0 ? pkg.join(" ") : "");
    }
    function getendtime(t) {
        if (t == "") {
            return "";
        }
        let arr = t.split(/\s/);
        let brr = arr[0].split(/-/);
        return brr[0] + "-" + addzero(brr[1]) + "-" + addzero(brr[2]);
    }
    function fmtsec(t) {
        let hh = Math.floor(t / 3600);
        let mm = Math.floor((t % 3600) / 60);
        let ss = t % 60;
        return addzero(hh) + ":" + addzero(mm) + ":" + addzero(ss);
    }
    function fmtdt(t) {
        let tt = Object.prototype.toString.call(t) == "[object Date]" ? t : new Date(t.toString().length == 10 ? Number(t) * 1000 : Number(t));
        let year = tt.getFullYear();
        let month = tt.getMonth() + 1;
        let day = tt.getDate();
        let hh = tt.getHours();
        let mm = tt.getMinutes();
        let ss = tt.getSeconds();
        return year + "-" + addzero(month) + "-" + addzero(day) + " " + addzero(hh) + ":" + addzero(mm) + ":" + addzero(ss);
    }
    function addzero(t) {
        return Number(t) < 10 ? "0" + Number(t) : t.toString();
    }
}
