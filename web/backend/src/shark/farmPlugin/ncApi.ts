// @ts-nocheck
// 原包 ncApi.jsc 的函数文本与模块初始化常量。每个账号独立创建状态。
export function ncApiModule(modules) {
    const { player } = modules.shark;
    const { bizUtils } = modules.utils;
    function authParams() {
        return { uinY: player.uin, uIdx: player.uid };
    }
    let ncApi = { async farmIndex(maxRetry = 3) {
            return await bizUtils.actpost(0, '种植-农场主界面', '{!nc}cgi_farm_index', {
                act: 'run',
                mod: 'user',
                v_client: 1,
            }, maxRetry);
        },
        async getUserSeed() {
            return await bizUtils.actpost(0, '种植-查看背包', '{!ncf}cgi_farm_getuserseed', {
                act: 'getUserSeed',
                mod: 'repertory',
            }, 3);
        },
        async getUserCrop(buyway = 0) {
            const params = { f: '1' };
            if (buyway)
                params.buyway = buyway; // buyway=1 过滤点券购买的果实
            return await bizUtils.actpost(0, buyway ? '查看背包点券果实' : '查看背包果实', '{!nc}cgi_farm_getusercrop', params, 2);
        },
        async multipkgIndex() {
            return await bizUtils.actpost(0, '查询包裹数量', '{!nc}cgi_multipkg', { act: 'index', showtype: 1 }, 2);
        },
        async multipkgUse(itemid, num) {
            return await bizUtils.actpost(0, `打开包裹${itemid}x${num}`, '{!nc}cgi_multipkg', { act: 'use', itemid, num }, 2);
        },
        async seedhb(act, extra = {}) {
            return await bizUtils.actpost(0, `节气种子-act${act}`, '{!nc}cgi_farm_seedhb', {
                act,
                ...authParams(),
                ...extra,
            }, 2);
        },
        async timeShopQuery() {
            return await bizUtils.actpost(0, '查询时光商店', '{!nc}query', { act: 2280001, shopid: 1 }, 2);
        },
        async friendList(uinlist) {
            const data = uinlist ? { uinlist } : { mod: 'friend' };
            return await bizUtils.actpost(0, uinlist ? `查询好友[${uinlist}]` : '好友列表', '{!nc}cgi_farm_getFriendList', data, 2);
        } };
    return { ncApi };
}
