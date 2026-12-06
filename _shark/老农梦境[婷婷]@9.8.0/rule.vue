<script setup>
import {inject, onMounted, ref} from "vue";

const shark = inject("shark");

/*获取数据开始*/
let jhhsConf = {goods: []};
const slqyConf = ref({goods: []});

let heroData = {};
let heroConf = [];

const bagJson = ref([]);

const jhhs_jianghun = ref([{label: '所有满星级满兵法的英雄', value: 99999}]);

const jhhs_goods = ref([]);

let equipData = {};
let equipJSON = [];

let equipAttr = {};
let equipAttrJSON = [];

const wear_hero = ref([{label: '不指定顺序，按英雄战力高低顺序', value: 99999}]);

const herotosoldierJSON = ref([]);

const herotosoldierJSON2 = ref([]);

const za_huo_pu_Json = ref([]); // 杂货铺

const tan_xian_Json = ref([]); // 探险商人
const tan_xian_Json2 = ref([]); // 探险商人(选的全买,别乱填)

// const petlistData = ref([{label: '不操作', value: 0},]); // 灵宠上阵

// 老农家族战
const familyWarHeroSelect = ref([]);

onMounted(async () => {
  // 森林奇遇
  let MC_ForestVenturesModule = await shark.invoke('@getJsonConfigElement', 'MCActivity', 'activity_list', {activity_module: 'MC_ForestVenturesModule'});
  if (MC_ForestVenturesModule) {
    let goods = MC_ForestVenturesModule['config']['goods'];
    if (goods != void (0)) {
      let arr = goods["value"].split("|");
      for (let i = 0; i < arr.length; i++) {
        let brr = arr[i].split(",");
        let it = {
          label: brr[7] + "x" + brr[8],
          value: Number(brr[0]),
          limit: Number(brr[4]),
          price: Number(brr[3]),
          type: Number(brr[10])
        }
        slqyConf.value["goods"].push(it);
      }
    }
  }

  // 将魂回收
  let MC_JiangHunHuiShouModule = await shark.invoke('@getJsonConfigElement', 'MCActivity', 'activity_list', {activity_module: 'MC_JiangHunHuiShouModule'});
  if (MC_JiangHunHuiShouModule) {
    let price = MC_JiangHunHuiShouModule['config']['price'];
    let limit = MC_JiangHunHuiShouModule['config']['limit'];
    let goodsid = MC_JiangHunHuiShouModule['config']['goodsid'];

    let goods = MC_JiangHunHuiShouModule['config']['goodstitle'];
    if (goods != void (0) && price != void (0) && limit != void (0) && goodsid != void (0)) {
      let arr = goods.split('|');
      let brr = price.split('|');
      let crr = limit.split('|');
      let drr = goodsid.split('|');
      for (let i = 0; i < arr.length; i++) {
        let err = drr[i].split(',');
        let it = {
          name: arr[i],
          label: arr[i],
          value: i + 1,
          id: Number(err[1]),
          type: Number(err[0]),
          limit: Number(crr[i]),
          price: Number(brr[i]),
        }
        jhhsConf['goods'].push(it);
      }
    }
  }

  // 英雄
  heroConf = JSON.parse((await shark.invoke('@getJsonConfigElement', 'MCiniQZoneConfig', 'herotosoldierJSON')));
  for (let item of heroConf) {
    heroData[item['id']] = item
  }

  // 背包
  bagJson.value = JSON.parse((await shark.invoke('@getJsonConfigElement', 'MCiniQZoneConfig', 'bag'))).filter(a => a.bag == 4 && !/测试|征兵令/.test(a.name)).map((b) => {
    return {
      label: `${b.id}${b.name}`,
      value: b.id
    }
  })
  bagJson.value.unshift({label: '打开全部包', value: 99999})


  for (let item of heroConf) {
    jhhs_jianghun.value.push({
      label: (item['id'] + item['name'] + '[' + heroType(item.type) + '][' + heroRarity(item.rarity) + ']' + '[' + heroCountry(item.country) + ']'),
      value: item['id']
    })
  }


  for (let item of jhhsConf.goods) {
    jhhs_goods.value.push({label: item['value'] + '-' + item['name'] + '[' + item['price'] + ']', value: item['value']})
  }

  // 装备
  equipJSON = JSON.parse((await shark.invoke('@getJsonConfigElement', 'MCiniQZoneConfig', 'equipJSON')));
  for (let item of equipJSON) {
    equipData[item["id"]] = item
  }

  // 技能
  equipAttrJSON = JSON.parse((await shark.invoke('@getJsonConfigElement', 'MCiniQZoneConfig', 'equipAttrJSON')));
  for (let item of equipAttrJSON) {
    equipAttr[item["id"]] = item
  }


  for (let item of heroConf) {
    wear_hero.value.push({
      label: (item['id'] + item['name'] + '[' + heroType(item.type) + '][' + heroRarity(item.rarity) + ']' + '[' + heroCountry(item.country) + ']'),
      value: item['id']
    })
  }

  // 杂货铺
  za_huo_pu_Json.value = JSON.parse((await shark.invoke('@getJsonConfigElement', 'MCiniQZoneConfig', 'groceryStoreJSON'))).map((c) => {
    let gcm =
        c.limit_week != 0
            ? '周限制购买次数:' + c.limit_week
            : '每日限制购买次数:' + c.limit_day;
    return {
      label: `${c.ID}${c.name}[${c.ptype + ':' + c.pcount + '  ' + gcm}]`,
      value: c.ID,
    }
  })

  // 探险商人
  let adventureStoreJSON = JSON.parse((await shark.invoke('@getJsonConfigElement', 'MCiniQZoneConfig', 'adventureStoreJSON')));
  if (adventureStoreJSON.find(a => a.ID == 224) == void (0)) {
    adventureStoreJSON.push({
      "ID": 224,
      "name": "技能精粹",
      "count": 50,
      "type": 118,
      "pid": 76,
      "ptype": "奇遇币",
      "ptype1": 4,
      "pcount": 100,
      "limit_day": 0,
      "limit_week": 7,
      "icon": "virtual_118_114.png",
      "tips": "技能升星必须的精粹"
    });
  }
  tan_xian_Json.value = adventureStoreJSON.map((d) => {
    let gm =
        d.limit_week != 0
            ? '周限制购买次数:' + d.limit_week
            : '每日限制购买次数:' + d.limit_day;
    return {
      label: `${d.ID}${d.name}[${d.ptype + ':' + d.pcount + '  ' + gm}]`,
      value: d.ID,
    }
  })
  tan_xian_Json2.value = adventureStoreJSON.map((wd) => {
    let z_m =
        wd.limit_week != 0
            ? '周限制购买次数:' + wd.limit_week
            : '每日限制购买次数:' + wd.limit_day;
    let cishu = wd.limit_week != 0 ? wd.limit_week : wd.limit_day;
    return {
      label: `${wd.ID}${wd.name}[${wd.ptype + ':' + wd.pcount + '  ' + z_m}]`,
      value: `${wd.ID + ',' + cishu}`,
    }
  })


  herotosoldierJSON.value = heroConf.map((a) => {
    let zy = heroType(a.type); //职业
    let pz = heroRarity(a.rarity); //品质
    let gj = heroCountry(a.country); //国家
    return {
      label: `${a.id}${a.name}[${zy}][${pz}][${gj}]`,
      value: a.id,
    }
  })


  herotosoldierJSON2.value = heroConf.map((bb) => {
    let cy = heroType(bb.type); //职业
    let cz = heroRarity(bb.rarity); //品质
    let gj = heroCountry(bb.country); //国家
    return {
      label: `${bb.id}${bb.name}[${cy}][${cz}][${gj}]`,
      value: bb.name,
    }
  })
  herotosoldierJSON2.value.unshift({label: '不操作', value: '0'})

  // 老农家族战
  let heroCfg = heroConf.slice();
  heroCfg.sort((a, b) => {
    if (a.type == b.type) {
      if (a.rarity == b.rarity) {
        return a.id - b.id;
      } else {
        return b.rarity - a.rarity;
      }
    } else {
      return a.type - b.type;
    }
  });
  for (const item of heroCfg) {
    const raritydes = heroRarity(item.rarity);
    item.type += 1;
    const typedes = item.type == 1 ? "近" : item.type == 1001 ? "骑" : "远";
    item.raritydes = raritydes;
    item.typedes = typedes;
    const country = heroCountry(item.country);
    item.country = country;
    familyWarHeroSelect.value.push({
      name: "[" + item.id + "," + typedes + "," + raritydes + "," + country + "]" + item.name,
      label: "[" + item.id + "," + typedes + "," + raritydes + "," + country + "]" + item.name,
      value: item.id
    });
  }

  // // 获取灵宠信息
  // // 调用handle的方法获取数据
  // const petlist = await shark.invoke('getMCData', {functionName: 'getPetList'});
  // if (petlist && petlist.length > 0) {
  //   for (let pet of petlist) {
  //     let pet_name = "";
  //     if (pet.pet_id == 1) {
  //       pet_name = "岩爪玄豹";
  //     } else if (pet.pet_id == 2) {
  //       pet_name = "赤尾云鹿";
  //     } else if (pet.pet_id == 3) {
  //       pet_name = "独角灵犀";
  //     } else if (pet.pet_id == 4) {
  //       pet_name = "破阵铜牛";
  //     }
  //     petlistData.value.push({
  //       label: pet_name,
  //       value: pet.pet_id,
  //     });
  //   }
  // }

});

// 处理英雄
// 职业
function heroType(type) {
  if (type == 0) {
    // 0
    return '近';
  } else if (type == 1000) {
    // 1000
    return '骑';
  } else {
    // 2000
    return '远';
  }
}

// 品质
function heroRarity(rarity) {
  if (rarity == 1) {
    return '紫';
  } else {
    return '橙';
  }
}

// 国家
function heroCountry(country) {
  if (country == 1) {
    return '魏';
  } else if (country == 2) {
    return '蜀';
  } else if (country == 3) {
    return '吴';
  } else {
    return '群';
  }
}

/*获取数据结束*/

/*页面内容开始*/
// 牧场家族签到
const qian_dao_Options = [
  {label: '不签到', value: 0},
  {label: '普通签到', value: 1},
  {label: '粮票签到', value: 2}
]

// 牧场家族商店
const shang_dian1_Options = [
  {label: '普通训练糖果', value: '普通训练糖果'},
  {label: '玄铁石', value: '玄铁石'},
  {label: '结义帖', value: '结义帖'}
]

// 周四14点后工作
const kai_qi_Options = [
  {label: '是', value: 1},
  {label: '否', value: 2}
]

// 升级建筑/学府/训练营
const update_switch_Options = [
  {label: '大厅', value: 1},
  {label: '学府', value: 2},
  {label: '训练营', value: 3},
  {label: '田地', value: 4},
  {label: '饲养场', value: 5},
  {label: '罐头工坊', value: 6}
]

// 升级建筑/学府/训练营 是否加速
const update_switch_accelerate_Options = [
  {label: '否', value: 0},
  {label: '是', value: 1}
]

// 是否自动学习课程
const school_Options = [
  {label: '都不学', value: 0},
  {label: '辅助', value: 1},
  {label: '战斗', value: 2},
  {label: '进阶', value: 3}
]

// 进阶学习方式
const sort_Options = [
  {label: '顺序', value: 0},
  {label: '平均', value: 1}
]

// 学府学习是否加速
const hasten_Options = [
  {label: '否', value: 0},
  {label: '是', value: 1}
]

// 打开背包物品
const open_beibao_Options = bagJson;

// 杂货铺
const za_huo_pu_Options = za_huo_pu_Json;

// 探险商人
const tan_xian_Options = tan_xian_Json;

// 探险商人(选的全买,别乱填)
const tan_xian2_Options = tan_xian_Json2;

// 召唤抽贴
const zht_chou_Options = [
  {label: '单抽英雄帖', value: '3,1'},
  {label: '五连抽英雄帖', value: '3,2'},
  {label: '单抽结义帖', value: '4,1'},
  {label: '五连抽结义帖', value: '4,2'},
  {label: '森林奇遇抽15个抽结义帖', value: '5'}
]

// 召唤抽贴-名将现世英雄
const zht_chou_hero_Options = [
  {label: '1许禇[骑][橙][魏]', value: 1},
  {label: '11黄盖[近][橙][吴]', value: 11},
  {label: '13陆逊[远][橙][吴]', value: 13},
  {label: '27祝融[骑][橙][蜀]', value: 27}
]

// 是否自动合成新英雄
const compose_hero_Options = [
  {label: '否', value: 0},
  {label: '是', value: 1}
]

// 英雄等级十连升级
const sheng_ji_Options = herotosoldierJSON

// 英雄技能升级
const ji_neng_sheng_ji_Options = herotosoldierJSON

// 英雄升星
const sheng_xing_Options = [
  {label: '星期日', value: 0},
  {label: '星期一', value: 1},
  {label: '星期二', value: 2},
  {label: '星期三', value: 3},
  {label: '星期四', value: 4},
  {label: '星期五', value: 5},
  {label: '星期六', value: 6},
  {label: '不升级', value: 10}
]

// 兵法升级
const bing_fa_Options = [
  {label: '星期日', value: 0},
  {label: '星期一', value: 1},
  {label: '星期二', value: 2},
  {label: '星期三', value: 3},
  {label: '星期四', value: 4},
  {label: '星期五', value: 5},
  {label: '星期六', value: 6},
  {label: '不升级', value: 10}
]

// 兵法升级-使用英雄方式
const useHeroMethod_Options = [
  {label: '使用自定义选择英雄', value: 1},
  {label: '使用已解锁兵法的英雄', value: 2},
  {label: '使用全部英雄', value: 3}
]

// 兵法升级-选择英雄
const checkHero_Options = herotosoldierJSON

// 兵法升级-禁用英雄
const noUseHero_Options = herotosoldierJSON

// 兵法升级-是否自动解锁兵法
const isOpenWarart_Options = [
  {label: '不自动解锁', value: 1},
  {label: '自动解锁', value: 2}
]

// 兵法升级-是否自动更换或领悟兵法
const isOperation_Options = [
  {label: '不自动更换或领悟', value: 1},
  {label: '自动更换或领悟', value: 2}
]

// 兵法升级-兵法操作方式
const warartOperationMethod_Options = [
  {label: '先更换兵法为同职业，再领悟同职业兵法', value: 1},
  {label: '先领悟同职业兵法，再更换兵法为同职业', value: 2},
  {label: '只更换兵法为同职业', value: 3},
  {label: '只领悟同职业兵法', value: 4}
]

// 兵法升级-兵法领悟顺序
const warartModartOrder_Options = [
  {label: '带兵量', value: '16384|带兵量'},
  {label: '攻击', value: '16|攻击'},
  {label: '速度', value: '4|速度'},
  {label: '生命', value: '64|生命'},
  {label: '防御', value: '32|防御'}
]

// 是否自动灵宠觉醒
const modpetAwakening_Options = [
  {label: '否', value: 0},
  {label: '是', value: 1}
]

// 是否自动灵宠宝物进阶
const modpetAdvancedTreasure_Options = [
  {label: '否', value: 0},
  {label: '是', value: 1}
]

// 是否自动灵宠宝物注灵
const modpetTreasureSpiritInscription_Options = [
  {label: '平均注灵', value: 10},
  {label: '岩爪玄豹（魏）', value: 1},
  {label: '赤尾云鹿（蜀）', value: 2},
  {label: '独角灵犀（吴）', value: 3},
  {label: '破阵铜牛（群）', value: 4}
]

// 装备锻造
const getEquip_Options = [
  {label: '(1) 每天免费锻造1次', value: 1},
  {label: '(2) 森林奇遇抽满15次 最后一天抽8次', value: 2},
  {label: '(3) 保留指定数量玄铁石', value: 3}
]

// 玄铁石保留数量
// 上一项选择(3)才会生效

// 指定穿戴装备的英雄顺序
const equip_wear_Options = wear_hero

// 分解多余装备
const equip_decompose_Options = [
  {label: '绿', value: 2},
  {label: '蓝', value: 3},
  {label: '紫', value: 4},
  {label: '橙', value: 5}
]

// 循环练兵到兵营总预备兵90%
const bing_Options = [
  {label: '是', value: 1},
  {label: '否', value: 2}
]

// 当次练兵量为最大练兵量的n%
// 1~100，默认50

// 使用训练加速卡
const soldiers_speed_Options = [
  {label: '(0) 不使用', value: 0},
  {label: '(1) 联军活动期间加速60小时', value: 1},
  {label: '(2) 少于兵量最大占比一半使用', value: 2},
  {label: '(3) 可用即用', value: 3}
]

// 使用2级兵(需大厅和学府都升到9级)
const bing_level_Options = [
  {label: '否', value: 0},
  {label: '是', value: 1}
]

// 手动配置主场上阵编队
const main_team_Options = herotosoldierJSON2

// 手动配置灵宠上阵编队
const petlist_Options = [
  {label: '不操作', value: 0},
  {label: '岩爪玄豹（魏）', value: 1},
  {label: '赤尾云鹿（蜀）', value: 2},
  {label: '独角灵犀（吴）', value: 3},
  {label: '破阵铜牛（群）', value: 4}
]

// 主场上阵编队-上阵带兵量
const main_team_troops_Options = [
  {label: '1队100%其他队100%', value: 1},
  {label: '1队100%其他队0', value: 2}
]

// 勇闯山寨
const shan_zhai_Options = [
  {label: '都不打', value: 0},
  {label: '每天向上只打一层', value: 1},
  {label: '每天向上只打五层', value: 5},
  {label: '打到指定层数,下面必填', value: 10}
]

// 勇闯山寨最高层限制
// 上面不选指定层数,这里可不填

// 首领模块
const shou_ling_Options = [
  {label: '不打首领', value: 0},
  {label: '自动上阵!!!单兵打首领', value: 1},
  {label: '自动上阵!!!满兵打首领', value: 2},
  {label: '自动上阵!!!只双倍满兵打首领', value: 3},
  {label: '自动上阵!!!只双倍和联军挑战和森林奇遇满兵打首领]', value: 4},
  {label: '指定上阵!!!满兵打首领', value: 11},
  {label: '指定上阵!!!只双倍满兵打首领', value: 12},
  {label: '指定上阵!!!只双倍和联军挑战和森林奇遇满兵打首领]', value: 13}
]

// 森林奇遇、联军挑战 首领挑战中累计造成2000万伤害后单兵打
const shou_ling_individual_soldier_Options = [
  {label: '否', value: 0},
  {label: '是', value: 1}
]

// 周一周四首领队伍(指定上阵必填!自动不填)
const shouling_1_Options = herotosoldierJSON2

// 周二周五首领队伍(指定上阵必填!自动不填)
const shouling_2_Options = herotosoldierJSON2

// 周三周六首领队伍(指定上阵必填!自动不填)
const shouling_3_Options = herotosoldierJSON2

// 周日混合首领队伍(指定上阵必填!自动不填)
const shouling_4_Options = herotosoldierJSON2

// 演武挑战时间
// 0~23其中一个正整数,可不填(没设置定时,慎填)

// 演武用兵类型
const yan_wu_bi_Options = [
  {label: '不打演武', value: 1},
  {label: '系统兵!!!敌我战力相当(免费兵)', value: 100},
  {label: '演武兵!!!敌我战力比小于90%', value: 90},
  {label: '演武兵!!!敌我战力比小于80%', value: 80},
  {label: '演武兵!!!敌我战力比小于70%', value: 70},
  {label: '演武兵!!!敌我战力比小于60%', value: 60},
  {label: '演武兵!!!敌我战力比小于50%', value: 50},
  {label: '演武兵!!!敌我战力比小于40%', value: 40}
]

// 演武武将上阵类型
const yan_wu_type_Options = [
  {label: '等级排序', value: 1},
  {label: '战力排序', value: 2},
  {label: '自定义排序', value: 3},
  {label: '不自动上阵', value: 4}
]

// 演武武将自定义排序(自定义排序上阵必填!)
const yan_wu1_Options = herotosoldierJSON2

// 丰收好礼兑换
// 例:星期+礼包ID   [[4,[3]],[3,[3]]]

// 丰收好礼下拉选择兑换
const m_fenshou_selects_Options = [
  {label: '孟获或邢道荣（将魂）X2、鸡腿X30、高粱酒X20', value: 3},
  {label: '桥瑁（将魂)X4、粮食X200000、中级加速包X6', value: 4},
  {label: '初·近战速度X10、高粱酒X10', value: 5},
  {label: '结义帖X1、英雄帖X3', value: 6},
  {label: '牛奶X20、鸡腿X50、鸡蛋X100', value: 7},
  {label: '状元红X10、高粱酒X20、米酒X40', value: 8},
  {label: '粮食X1000000、木材X10000', value: 9},
  {label: '8小时加速X1、1小时加速X10、初级加速包X35', value: 10}
]

// 森林活动兑换
// 例:星期+礼包ID   [[4,[22]],[3,[22,21,20,18,19,23,24]]]

// 森林活动下拉选择兑换
const m_senlin_selects_Options = slqyConf.value['goods'];

// 森林活动抽奖
const m_senlinchou_Options = [
  {label: '不抽', value: 0},
  {label: '森林奇遇单抽', value: 1},
  {label: '森林奇遇10抽', value: 2},
  {label: '桃园结义30抽', value: 3},
  {label: '名将现世30抽', value: 4}
]

// 指定回收将魂
const jhhs_sell_Options = jhhs_jianghun

// 指定魂晶兑换物品
const jhhs_buy_Options = jhhs_goods

// 梦境祈愿
const dreamprayer_Options = [
  {label: '手动', value: 0},
  {label: '自动祈愿1次', value: 1}
]

// 家族战-自动报名(限族长)
const join_Options = [
  {label: '否', value: 0},
  {label: '是', value: 1}
]

// 家族战-参战队伍数量
const teamcount_Options = [
  {label: "1", value: 1},
  {label: "2", value: 2},
  {label: "3", value: 3}
]

// 家族战-配置队伍方式
const teamway_Options = [
  {label: "手动", value: 0},
  {label: "自动", value: 1}
]

// 家族战-手动配置队伍1
const team1_Options = familyWarHeroSelect

// 家族战-手动配置队伍2
const team2_Options = familyWarHeroSelect

// 家族战-手动配置队伍3
const team3_Options = familyWarHeroSelect

// 家族战-使用2级兵
const soldiertype_Options = [
  {label: "否", value: 0},
  {label: "是", value: 1}
]

// 家族战-自动补兵
const addtroops_Options = [
  {label: "否", value: 0},
  {label: "是", value: 1}
]

// 家族战-预备兵低于多少使用征兵令补充到多少
// 50000|100000

// 家族战-自动领取奖励
const reward_Options = [
  {label: "否", value: 0},
  {label: "是", value: 1}
]
/*页面内容结束*/

</script>

<template>
  <el-form>
    <!--  牧场家族签到  -->
    <div>
      <el-text>牧场家族签到</el-text>
      <el-select v-model="shark.rule.qian_dao" placeholder="三选一" style="width: 240px">
        <el-option
            v-for="item in qian_dao_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  牧场家族商店  -->
    <div>
      <el-text>牧场家族商店</el-text>
      <el-select v-model="shark.rule.shang_dian1" multiple placeholder="多选" style="width: 240px">
        <el-option
            v-for="item in shang_dian1_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  周四14点后工作  -->
    <div>
      <el-text>周四14点后工作</el-text>
      <el-select v-model="shark.rule.kai_qi" placeholder="建议选是" style="width: 240px">
        <el-option
            v-for="item in kai_qi_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  升级建筑/学府/训练营  -->
    <div>
      <el-text>升级建筑/学府/训练营</el-text>
      <el-select v-model="shark.rule.update_switch" multiple placeholder="无" style="width: 240px">
        <el-option
            v-for="item in update_switch_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  升级建筑/学府/训练营 是否加速  -->
    <div>
      <el-text>升级建筑/学府/训练营 是否加速</el-text>
      <el-select v-model="shark.rule.update_switch_accelerate" placeholder="默认否" style="width: 240px">
        <el-option
            v-for="item in update_switch_accelerate_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  是否自动学习课程  -->
    <div>
      <el-text>是否自动学习课程</el-text>
      <el-select v-model="shark.rule.school" placeholder="默认都不学" style="width: 240px">
        <el-option
            v-for="item in school_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  进阶学习方式  -->
    <div>
      <el-text>进阶学习方式</el-text>
      <el-select v-model="shark.rule.sort" placeholder="默认按顺序学习" style="width: 240px">
        <el-option
            v-for="item in sort_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  学府学习是否加速  -->
    <div>
      <el-text>学府学习是否加速</el-text>
      <el-select v-model="shark.rule.hasten" placeholder="默认否" style="width: 240px">
        <el-option
            v-for="item in hasten_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  打开背包物品  -->
    <div>
      <el-text>打开背包物品</el-text>
      <el-select v-model="shark.rule.open_beibao" multiple placeholder="选择一些能开的物品会自动使用完"
                 style="width: 240px">
        <el-option
            v-for="item in open_beibao_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  杂货铺  -->
    <div>
      <el-text>杂货铺</el-text>
      <el-select v-model="shark.rule.za_huo_pu" multiple placeholder="插件每运行一次购买一次" style="width: 240px">
        <el-option
            v-for="item in za_huo_pu_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
      <el-tooltip effect="dark" content="插件每运行一次购买一次 ,23点以后执行，周日时全部购买" placement="top">
        <el-button circle>?</el-button>
      </el-tooltip>
    </div>
    <br/>

    <!--  探险商人  -->
    <div>
      <el-text>探险商人</el-text>
      <el-select v-model="shark.rule.tan_xian" multiple placeholder="插件每运行一次购买一次" style="width: 240px">
        <el-option
            v-for="item in tan_xian_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
      <el-tooltip effect="dark" content="插件每运行一次购买一次，23点以后执行" placement="top">
        <el-button circle>?</el-button>
      </el-tooltip>
    </div>
    <br/>

    <!--  探险商人(选的全买,别乱填)  -->
    <div>
      <el-text>探险商人(选的全买,别乱填)</el-text>
      <el-select v-model="shark.rule.tan_xian2" multiple placeholder="有足够的奇遇币会买完下面选的,别乱填"
                 style="width: 240px">
        <el-option
            v-for="item in tan_xian2_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  召唤抽贴  -->
    <div>
      <el-text>召唤抽贴</el-text>
      <el-select v-model="shark.rule.zht_chou" multiple placeholder="无" style="width: 240px">
        <el-option
            v-for="item in zht_chou_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
      <el-tooltip effect="dark" content="平时每天23点后插件每运行一次抽一次英雄帖，有名将现世活动则18点后会执行选项，森林奇遇15抽在最后一天抽"
                  placement="top">
        <el-button circle>?</el-button>
      </el-tooltip>
    </div>
    <br/>

    <!--  召唤抽贴-名将现世英雄  -->
    <div>
      <el-text>召唤抽贴-名将现世英雄</el-text>
      <el-select v-model="shark.rule.zht_chou_hero" multiple placeholder="无-不限制" style="width: 240px">
        <el-option
            v-for="item in zht_chou_hero_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
      <el-tooltip effect="dark" content="如果选择了指定英雄，则当名将现世出现对应的英雄时才会抽贴" placement="top">
        <el-button circle>?</el-button>
      </el-tooltip>
    </div>
    <br/>

    <!--  是否自动合成新英雄  -->
    <div>
      <el-text>是否自动合成新英雄</el-text>
      <el-select v-model="shark.rule.compose_hero" placeholder="否" style="width: 240px">
        <el-option
            v-for="item in compose_hero_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  英雄等级十连升级  -->
    <div>
      <el-text>英雄等级十连升级</el-text>
      <el-select v-model="shark.rule.sheng_ji" multiple filterable placeholder="选几个要升级等级的英雄"
                 style="width: 240px">
        <el-option
            v-for="item in sheng_ji_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  英雄技能升级  -->
    <div>
      <el-text>英雄技能升级</el-text>
      <el-select v-model="shark.rule.ji_neng_sheng_ji" multiple filterable placeholder="选几个要升级技能的英雄"
                 style="width: 240px">
        <el-option
            v-for="item in ji_neng_sheng_ji_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  英雄升星  -->
    <div>
      <el-text>英雄升星</el-text>
      <el-select v-model="shark.rule.sheng_xing" placeholder="八选一" style="width: 240px">
        <el-option
            v-for="item in sheng_xing_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  兵法升级  -->
    <div>
      <el-text>兵法升级</el-text>
      <el-select v-model="shark.rule.bing_fa" placeholder="八选一" style="width: 240px">
        <el-option
            v-for="item in bing_fa_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  兵法升级-使用英雄方式  -->
    <div>
      <el-text>兵法升级-使用英雄方式</el-text>
      <el-select v-model="shark.rule.useHeroMethod" placeholder="使用英雄方式" style="width: 240px">
        <el-option
            v-for="item in useHeroMethod_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  兵法升级-选择英雄  -->
    <div>
      <el-text>兵法升级-选择英雄</el-text>
      <el-select v-model="shark.rule.checkHero" multiple filterable placeholder="选择英雄" style="width: 240px">
        <el-option
            v-for="item in checkHero_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  兵法升级-禁用英雄  -->
    <div>
      <el-text>兵法升级-禁用英雄</el-text>
      <el-select v-model="shark.rule.noUseHero" multiple filterable placeholder="禁用英雄" style="width: 240px">
        <el-option
            v-for="item in noUseHero_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  兵法升级-是否自动解锁兵法  -->
    <div>
      <el-text>兵法升级-是否自动解锁兵法</el-text>
      <el-select v-model="shark.rule.isOpenWarart" placeholder="是否自动解锁兵法" style="width: 240px">
        <el-option
            v-for="item in isOpenWarart_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  兵法升级-是否自动更换或领悟兵法  -->
    <div>
      <el-text>兵法升级-是否自动更换或领悟兵法</el-text>
      <el-select v-model="shark.rule.isOperation" placeholder="是否自动更换或领悟兵法" style="width: 240px">
        <el-option
            v-for="item in isOperation_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  兵法升级-兵法操作方式  -->
    <div>
      <el-text>兵法升级-兵法操作方式</el-text>
      <el-select v-model="shark.rule.warartOperationMethod" placeholder="兵法操作方式" style="width: 240px">
        <el-option
            v-for="item in warartOperationMethod_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  兵法升级-兵法领悟顺序  -->
    <div>
      <el-text>兵法升级-兵法领悟顺序</el-text>
      <el-select v-model="shark.rule.warartModartOrder" multiple placeholder="默认顺序：带兵量,攻击,速度,生命,防御"
                 style="width: 240px">
        <el-option
            v-for="item in warartModartOrder_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  是否自动灵宠觉醒  -->
    <div>
      <el-text>是否自动灵宠觉醒</el-text>
      <el-select v-model="shark.rule.modpetAwakening" placeholder="否" style="width: 240px">
        <el-option
            v-for="item in modpetAwakening_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  是否自动灵宠宝物进阶  -->
    <div>
      <el-text>是否自动灵宠宝物进阶</el-text>
      <el-select v-model="shark.rule.modpetAdvancedTreasure" placeholder="否" style="width: 240px">
        <el-option
            v-for="item in modpetAdvancedTreasure_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  是否自动灵宠宝物注灵  -->
    <div>
      <el-text>是否自动灵宠宝物注灵</el-text>
      <el-select v-model="shark.rule.modpetTreasureSpiritInscription" multiple placeholder="否" style="width: 240px">
        <el-option
            v-for="item in modpetTreasureSpiritInscription_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  装备锻造  -->
    <div>
      <el-text>装备锻造</el-text>
      <el-select v-model="shark.rule.getEquip" multiple placeholder="默认不选,不选不处理,多选" style="width: 240px">
        <el-option
            v-for="item in getEquip_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  玄铁石保留数量  -->
    <div>
      <el-text>玄铁石保留数量</el-text>
      <el-input v-model="shark.rule.ironstone_num" style="width: 240px" placeholder="上一项选择(3)才会生效" clearable/>
    </div>
    <br/>

    <!--  指定穿戴装备的英雄顺序  -->
    <div>
      <el-text>指定穿戴装备的英雄顺序</el-text>
      <el-select v-model="shark.rule.equip_wear" multiple filterable placeholder="无" style="width: 240px">
        <el-option
            v-for="item in equip_wear_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
      <el-tooltip effect="dark" content="选择靠前的英雄优先穿戴品质高的装备" placement="top">
        <el-button circle>?</el-button>
      </el-tooltip>
    </div>
    <br/>

    <!--  分解多余装备  -->
    <div>
      <el-text>分解多余装备</el-text>
      <el-select v-model="shark.rule.equip_decompose" multiple placeholder="无" style="width: 240px">
        <el-option
            v-for="item in equip_decompose_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  循环练兵到兵营总预备兵90%  -->
    <div>
      <el-text>循环练兵到兵营总预备兵90%</el-text>
      <el-select v-model="shark.rule.bing" placeholder="建议选是" style="width: 240px">
        <el-option
            v-for="item in bing_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  当次练兵量为最大练兵量的n%  -->
    <div>
      <el-text>当次练兵量为最大练兵量的n%</el-text>
      <el-input v-model="shark.rule.bing_num" style="width: 240px" placeholder="1~100，默认50" clearable/>
    </div>
    <br/>

    <!--  使用训练加速卡  -->
    <div>
      <el-text>使用训练加速卡</el-text>
      <el-select v-model="shark.rule.soldiers_speed" multiple placeholder="默认不使用" style="width: 240px">
        <el-option
            v-for="item in soldiers_speed_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  使用2级兵(需大厅和学府都升到9级)  -->
    <div>
      <el-text>使用2级兵(需大厅和学府都升到9级)</el-text>
      <el-select v-model="shark.rule.bing_level" placeholder="否" style="width: 240px">
        <el-option
            v-for="item in bing_level_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  手动配置主场上阵编队  -->
    <div>
      <el-text>手动配置主场上阵编队</el-text>
      <el-select v-model="shark.rule.main_team" multiple filterable placeholder="未选则自动上阵" style="width: 240px">
        <el-option
            v-for="item in main_team_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  手动配置灵宠上阵编队  -->
    <div>
      <el-text>手动配置灵宠上阵编队</el-text>
      <el-select v-model="shark.rule.petlist" multiple placeholder="未选则自动上阵" style="width: 240px">
        <el-option
            v-for="item in petlist_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  主场上阵编队-上阵带兵量  -->
    <div>
      <el-text>主场上阵编队-上阵带兵量</el-text>
      <el-select v-model="shark.rule.main_team_troops" placeholder="默认1队100%其他队100%" style="width: 240px">
        <el-option
            v-for="item in main_team_troops_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  勇闯山寨  -->
    <div>
      <el-text>勇闯山寨</el-text>
      <el-select v-model="shark.rule.shan_zhai" placeholder="下面四选一" style="width: 240px">
        <el-option
            v-for="item in shan_zhai_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  勇闯山寨最高层限制,可不填  -->
    <div>
      <el-text>勇闯山寨最高层限制,可不填</el-text>
      <el-input v-model="shark.rule.shan_zhai_num" style="width: 240px" placeholder="上面不选指定层数,这里可不填"
                clearable/>
    </div>
    <br/>

    <!--  首领模块  -->
    <div>
      <el-text>首领模块</el-text>
      <el-select v-model="shark.rule.shou_ling" placeholder="单选(选指定,下面必填)" style="width: 240px">
        <el-option
            v-for="item in shou_ling_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
      <el-tooltip effect="dark" content="如果手动配置主场上阵编队选择不自动上阵，那首领模块编队会不自动上阵和不指定上阵"
                  placement="top">
        <el-button circle>?</el-button>
      </el-tooltip>
    </div>
    <br/>

    <!--  森林奇遇、联军挑战 首领挑战中累计造成2000万伤害后单兵打  -->
    <div>
      <el-text>森林奇遇、联军挑战 首领挑战中累计造成2000万伤害后单兵打</el-text>
      <el-select v-model="shark.rule.shou_ling_individual_soldier" placeholder="否" style="width: 240px">
        <el-option
            v-for="item in shou_ling_individual_soldier_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  周一周四首领队伍(指定上阵必填!自动不填)  -->
    <div>
      <el-text>周一周四首领队伍(指定上阵必填!自动不填)</el-text>
      <el-select v-model="shark.rule.shouling_1" multiple filterable placeholder="近战首领,推荐远程"
                 style="width: 240px">
        <el-option
            v-for="item in shouling_1_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  周二周五首领队伍(指定上阵必填!自动不填)  -->
    <div>
      <el-text>周二周五首领队伍(指定上阵必填!自动不填)</el-text>
      <el-select v-model="shark.rule.shouling_2" multiple filterable placeholder="骑士首领,推荐近战"
                 style="width: 240px">
        <el-option
            v-for="item in shouling_2_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  周三周六首领队伍(指定上阵必填!自动不填)  -->
    <div>
      <el-text>周三周六首领队伍(指定上阵必填!自动不填)</el-text>
      <el-select v-model="shark.rule.shouling_3" multiple filterable placeholder="远程首领,推荐骑士"
                 style="width: 240px">
        <el-option
            v-for="item in shouling_3_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  周日混合首领队伍(指定上阵必填!自动不填)  -->
    <div>
      <el-text>周日混合首领队伍(指定上阵必填!自动不填)</el-text>
      <el-select v-model="shark.rule.shouling_4" multiple filterable placeholder="打远骑近,推荐骑近远"
                 style="width: 240px">
        <el-option
            v-for="item in shouling_4_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  演武挑战时间  -->
    <div>
      <el-text>演武挑战时间</el-text>
      <el-input v-model="shark.rule.yan_wu_times" style="width: 240px"
                placeholder="0~23其中一个正整数,可不填(没设置定时,慎填)" clearable/>
    </div>
    <br/>

    <!--  演武用兵类型  -->
    <div>
      <el-text>演武用兵类型</el-text>
      <el-select v-model="shark.rule.yan_wu_bi" placeholder="选一个" style="width: 240px">
        <el-option
            v-for="item in yan_wu_bi_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  演武武将上阵类型  -->
    <div>
      <el-text>演武武将上阵类型</el-text>
      <el-select v-model="shark.rule.yan_wu_type" placeholder="三选一,默认战力排序" style="width: 240px">
        <el-option
            v-for="item in yan_wu_type_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  演武武将自定义排序(自定义排序上阵必填!)  -->
    <div>
      <el-text>演武武将自定义排序(自定义排序上阵必填!)</el-text>
      <el-select v-model="shark.rule.yan_wu1" multiple filterable placeholder="打远骑近,推荐骑近远"
                 style="width: 240px">
        <el-option
            v-for="item in yan_wu1_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  丰收好礼兑换  -->
    <div>
      <el-text>丰收好礼兑换</el-text>
      <el-input v-model="shark.rule.m_fenshou" style="width: 240px" placeholder="例:星期+礼包ID   [[4,[3]],[3,[3]]]  "
                clearable/>
    </div>
    <br/>

    <!--  丰收好礼下拉选择兑换  -->
    <div>
      <el-text>丰收好礼下拉选择兑换</el-text>
      <el-select v-model="shark.rule.m_fenshou_selects" multiple placeholder="最后一天12点兑换" style="width: 240px">
        <el-option
            v-for="item in m_fenshou_selects_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  森林活动兑换  -->
    <div>
      <el-text>森林活动兑换</el-text>
      <el-input v-model="shark.rule.m_senlin" style="width: 240px"
                placeholder="例:星期+礼包ID   [[4,[22]],[3,[22,21,20,18,19,23,24]]]  " clearable/>
    </div>
    <br/>

    <!--  森林活动下拉选择兑换  -->
    <div>
      <el-text>森林活动下拉选择兑换</el-text>
      <el-select v-model="shark.rule.m_senlin_selects" multiple placeholder="最后一天12点兑换" style="width: 240px">
        <el-option
            v-for="item in m_senlin_selects_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  森林活动抽奖  -->
    <div>
      <el-text>森林活动抽奖</el-text>
      <el-select v-model="shark.rule.m_senlinchou" multiple placeholder="自己选，氪佬建议自己抽" style="width: 240px">
        <el-option
            v-for="item in m_senlinchou_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  指定回收将魂  -->
    <div>
      <el-text>指定回收将魂</el-text>
      <el-select v-model="shark.rule.jhhs_sell" multiple filterable placeholder="无" style="width: 240px">
        <el-option
            v-for="item in jhhs_sell_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
      <el-tooltip effect="dark" content="仅自动回收满星级满兵法的指定英雄将魂" placement="top">
        <el-button circle>?</el-button>
      </el-tooltip>
    </div>
    <br/>

    <!--  指定魂晶兑换物品  -->
    <div>
      <el-text>指定魂晶兑换物品</el-text>
      <el-select v-model="shark.rule.jhhs_buy" multiple placeholder="无" style="width: 240px">
        <el-option
            v-for="item in jhhs_buy_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
      <el-tooltip effect="dark" content="活动最后一天兑换" placement="top">
        <el-button circle>?</el-button>
      </el-tooltip>
    </div>
    <br/>

    <!--  梦境祈愿  -->
    <div>
      <el-text>梦境祈愿</el-text>
      <el-select v-model="shark.rule.dreamprayer" placeholder="手动" style="width: 240px">
        <el-option
            v-for="item in dreamprayer_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  家族战-自动报名(限族长)  -->
    <div>
      <el-text>家族战-自动报名(限族长)</el-text>
      <el-select v-model="shark.rule.join" placeholder="否" style="width: 240px">
        <el-option
            v-for="item in join_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  家族战-参战队伍数量  -->
    <div>
      <el-text>家族战-参战队伍数量</el-text>
      <el-select v-model="shark.rule.teamcount" placeholder="1" style="width: 240px">
        <el-option
            v-for="item in teamcount_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  家族战-配置队伍方式  -->
    <div>
      <el-text>家族战-配置队伍方式</el-text>
      <el-select v-model="shark.rule.teamway" placeholder="手动" style="width: 240px">
        <el-option
            v-for="item in teamway_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  家族战-手动配置队伍1  -->
    <div>
      <el-text>家族战-手动配置队伍1</el-text>
      <el-select v-model="shark.rule.team1" multiple filterable placeholder="无" style="width: 240px">
        <el-option
            v-for="item in team1_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  家族战-手动配置队伍2  -->
    <div>
      <el-text>家族战-手动配置队伍2</el-text>
      <el-select v-model="shark.rule.team2" multiple filterable placeholder="无" style="width: 240px">
        <el-option
            v-for="item in team2_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  家族战-手动配置队伍3  -->
    <div>
      <el-text>家族战-手动配置队伍3</el-text>
      <el-select v-model="shark.rule.team3" multiple filterable placeholder="无" style="width: 240px">
        <el-option
            v-for="item in team3_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  家族战-使用2级兵  -->
    <div>
      <el-text>家族战-使用2级兵</el-text>
      <el-select v-model="shark.rule.soldiertype" placeholder="否" style="width: 240px">
        <el-option
            v-for="item in soldiertype_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>

    <!--  家族战-自动补兵  -->
    <div>
      <el-text>家族战-自动补兵</el-text>
      <el-select v-model="shark.rule.addtroops" placeholder="否" style="width: 240px">
        <el-option
            v-for="item in addtroops_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
      <el-tooltip effect="dark" content="7点~11点和16点以后执行" placement="top">
        <el-button circle>?</el-button>
      </el-tooltip>
    </div>
    <br/>

    <!--  家族战-预备兵低于多少使用征兵令补充到多少  -->
    <div>
      <el-text>家族战-预备兵低于多少使用征兵令补充到多少</el-text>
      <el-input v-model="shark.rule.useaddtoken" style="width: 240px" placeholder="50000|100000" clearable/>
    </div>
    <br/>

    <!--  家族战-自动领取奖励  -->
    <div>
      <el-text>家族战-自动领取奖励</el-text>
      <el-select v-model="shark.rule.reward" placeholder="否" style="width: 240px">
        <el-option
            v-for="item in reward_Options"
            :key="item.value"
            :label="item.label"
            :value="item.value"
        />
      </el-select>
    </div>
    <br/>
  </el-form>
</template>
<style scoped></style>
