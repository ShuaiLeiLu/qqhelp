<script setup>
import {computed, inject, onMounted, ref} from 'vue';
import {ElMessage} from 'element-plus';

const shark = inject('shark');
const viewName = ref('矿山');

const minerStudyList = ['职级', '寻宝', '体力', '效率', '负重'];
const ronglianLevelConfigs = ref([]);
const minerMaxNumConfigs = ref([]);
const daibiExchangeConfig = ref([]);
const hongquanDaibiPrice = ref(0);
const lvquanDaibiPrice = ref(0);

const minerList = ref([]);
const baoshiMinerList = ref([]);
const baoshiStar1MinerList = ref([]);
const zuanMinerList = ref([]);
const daibiMinerList = ref([]);
const hongquanMinerList = ref([]);
const lvquanMinerList = ref([]);
const mineRepItemList = ref([]);
const mineOutputItemList = ref([]);
const mineXiyouItemList = ref([]);
// 三星职级书
const mineStart3List = ref([]);
// 四星职级书
const mineStart4List = ref([]);
// 五星职级书
const mineStart5List = ref([]);
// 技能书
const mineJinengList = ref([]);

const allMenghMines = ref([]);

// 合成矿山下拉选项(扁平化)
const allSyntheticMineOptions = computed(() => {
  const options = [];
  for (const conf of allMenghMines.value) {
    for (const mine of conf.mines) {
      options.push({
        label: `${conf.mineName}${mine.name.replace(conf.mineName, '')}`,
        value: Number(mine.toolId),
      });
    }
  }
  return options;
});

const shop1BuyConfig = ref([]);
const shop2BuyConfig = ref([]);

const cooperationShopItems = ref([]);

const mineLevelList = ref([]);
const mineNameList = ref([]);

// 加成配置
// [
//   {
//     "index": "1",
//     "target": "职级",
//     "addDsc": "职级合计加成"
//   },
// ]
// 支援位技能配置
const zywJnConfig = ref([]);

onMounted(async () => {
  // vue中可以在插件没有运行时, 使用@调用utils模块下的所有方法
  const mineCfg = await shark.invoke('@getXmlConfigElement', 'config_addon_m', 'data', 'mineCfg');
  // 熔炉升级配置
  ronglianLevelConfigs.value = mineCfg.elements
      .find((element) => element.name == 'mine_ronglian')
      .elements.map((element) => element.attributes);

  // 扩编配置
  minerMaxNumConfigs.value = mineCfg.elements
      .find((element) => element.name == 'minerMaxNum')
      .elements.map((element) => element.attributes);

  // 矿工配置
  minerList.value = mineCfg.elements
      .find((element) => element.name == 'minerlist')
      .elements.map((element) => element.attributes)
      // .sort((a, b) => Number(a.star) - Number(b.star));
      .sort((a, b) => Number(a.id) - Number(b.id));
  baoshiMinerList.value = minerList.value.filter(
      (v) => Number(v.show) && Number(v.p_baoshi) > 0 && Number(v.p_daibi) <= 0,
  );
  baoshiStar1MinerList.value = baoshiMinerList.value.filter((v) => Number(v.star) == 1);
  zuanMinerList.value = minerList.value.filter(
      (v) => Number(v.show) && Number(v.p_zuan) > 0 && Number(v.p_daibi) <= 0,
  );
  hongquanMinerList.value = minerList.value.filter(
      (v) => Number(v.show) && Number(v.p_a) > 0 && Number(v.p_daibi) <= 0,
  );
  lvquanMinerList.value = minerList.value.filter(
      (v) => Number(v.show) && Number(v.p_b) > 0 && Number(v.p_daibi) <= 0,
  );
  daibiMinerList.value = minerList.value.filter((v) => Number(v.show) && Number(v.p_daibi) > 0);

  // 矿山升级配置
  mineLevelList.value = mineCfg.elements
      .find((element) => element.name == 'mineUpgrade')
      .elements.map((element) => element.attributes);
  mineNameList.value = [...new Set(mineLevelList.value.map((element) => element.name))];

  const toolList = await shark.invoke(
      '@getXmlConfigElement',
      'config_addon_m',
      'data',
      'recyle_smelterlist',
      'recyle_smelter',
      'toolList',
  );
  let totoalCount = 0;
  let totalBaoshi = 0;
  let totalDaibi = 0;
  const toolCosts = toolList.attributes.cost.split('_');
  const toolGiftSplit = toolList.attributes.gift.split('_');
  for (const cost of toolCosts) {
    totoalCount++;
    totalBaoshi += Number(cost);
    totalDaibi += Number(toolGiftSplit[3]);
    daibiExchangeConfig.value.push({count: totoalCount, baoshi: totalBaoshi, daibi: totalDaibi});
  }

  // 道具
  mineRepItemList.value = mineCfg.elements
      .find((element) => element.name == 'items')
      .elements.map((element) => element.attributes)
      .filter((element) => {
        const id = Number(element.id);
        if (id == 8) {
          return false;
        }
        if (id >= 1500) {
          return false;
        }
        return true;
      });
  mineOutputItemList.value = mineRepItemList.value.filter((element) => Number(element.id) <= 7);
  mineXiyouItemList.value = mineRepItemList.value.filter(
      (element) => Number(element.id) >= 10 && Number(element.id) < 100,
  );
  mineStart3List.value = mineRepItemList.value.filter((element) => /^(3星).*书$/.test(element.name));
  mineStart4List.value = mineRepItemList.value.filter((element) => /^(4星).*书$/.test(element.name));
  mineStart5List.value = mineRepItemList.value.filter((element) => /^(5星).*书$/.test(element.name));
  mineJinengList.value = mineRepItemList.value.filter((element) => /.*碎片$/.test(element.name) && Number(element.id) >= 1401 && Number(element.id) <= 1450);

  const pg2 = await shark.invoke(
      '@getXmlConfigElement',
      'config_addon_m',
      'data',
      'mineShop',
      'pg2',
  );
  let mineShopBuyConfigName = function (id) {
    if (id === '11111') {
      return '红色招聘券';
    }
    if (id === '22222') {
      return '绿色招聘券';
    }
    if (id === '33333') {
      return '赤晶石';
    }
    const name = mineRepItemList.value.find((element) => element.id === id)?.name || id;
    return name;
  }
  let pg2Index = 0;
  for (const item of pg2.elements) {
    if (item.attributes.id == '11111') {
      hongquanDaibiPrice.value = Number(item.attributes.price);
    } else if (item.attributes.id == '22222') {
      lvquanDaibiPrice.value = Number(item.attributes.price);
    }

    // 剔除掉 铜矿山碎片1级
    if (item.attributes.id !== '1300') {
      const idx = pg2Index;

      if (!shark.rule.mine_shop_buy_item.find(i => i.idx === idx)) {
        const max = Number(item.attributes.limitNum);
        let ids = [];
        let type = 0;
        let name = '';

        if (pg2Index === 3) {
          type = 1;
          name = '三星矿书';
        } else if (pg2Index === 4) {
          type = 2;
          name = '四星矿书';
        } else if (pg2Index === 5) {
          type = 3;
          name = '五星矿书';
        } else if (pg2Index === 6) {
          type = 4;
          name = '技能碎片';
        } else {
          ids = [item.attributes.id];
          name = mineShopBuyConfigName(item.attributes.id);
        }

        shark.rule.mine_shop_buy_item.push({
          idx: idx,
          ids: ids,
          max: max > 0 ? max : 999,
          need: item.attributes.daibi,
          name: name,
          type: type,
          count: max > 0 ? max : 999,
          weight: 0
        });
      }
    }

    pg2Index++;
  }
  shark.rule.mine_shop_buy_item.sort((i1, i2) => i1.idx - i2.idx)

  const distantMineConfiglist = await shark.invoke(
      '@getXmlConfigElement',
      'config_cooperative',
      'data',
      'distant_mine_configlist',
  );
  const menghuanMines = distantMineConfiglist.elements.map((element) => element.attributes);
  for (const mineName of ['铜矿山', '银矿山', '金矿山', '钛矿山', '财宝山']) {
    allMenghMines.value.push({
      mineName: mineName,
      mines: menghuanMines
          .filter((conf) => conf.name.toString().indexOf(mineName) == 0)
          .sort((a, b) => Number(a.toolId) - Number(b.toolId)),
    });
  }

  const systemList = await shark.invoke(
      '@getJsonConfigElement',
      'UnityCommonConfig',
      'SystemConfig',
      'SystemList',
  );
  const shopConfig = systemList.find((v) => v.module == 'remotemineshop');
  if (shopConfig) {
    for (const itemstr of shopConfig.shopItem1) {
      const info = itemstr.split('_');
      const idx = Number(info[7]);
      shop1BuyConfig.value.push({
        idx: idx,
        id: Number(info[0]),
        max: Number(info[5]) || 1,
        need: info[3],
        name: `${info[4]}x${info[2]}:`,
      });
      if (Number(info[0]) != shark.rule.shop_buy_item_id[idx]) {
        shark.rule.shop_buy_item_id[idx] = Number(info[0]);
        shark.rule.shop_buy_item_count[idx] = Number(info[5]) || 1;
        shark.rule.shop_buy_item_weight[idx] = 0;
      }
    }
    for (const itemstr of shopConfig.shopItem2) {
      const info = itemstr.split('_');
      const idx = Number(info[7]);
      shop2BuyConfig.value.push({
        idx: idx,
        id: Number(info[0]),
        max: Number(info[5]) || 1,
        need: info[3],
        name: `${info[4]}x${info[2]}:`,
      });
      if (Number(info[0]) != shark.rule.shop_buy_item_id[idx]) {
        shark.rule.shop_buy_item_id[idx] = Number(info[0]);
        shark.rule.shop_buy_item_count[idx] = Number(info[5]) || 1;
        shark.rule.shop_buy_item_weight[idx] = 0;
      }
    }
  }

  const cooperationShopList = await shark.invoke(
      '@getXmlConfigElement',
      'config_cooperative',
      'data',
      'cooperation_shoplist',
  );
  for (const shop of cooperationShopList.elements) {
    for (const item of shop.elements) {
      cooperationShopItems.value.push({
        lv: shop.attributes.startLv,
        ...item.attributes,
      });
    }
  }

  /**
   * shark.rule.zywjn_upgrade[i] = {
   *         'zhiji': {
   *           index: i,
   *           id: 1,
   *           level: 0,
   *           weight: 0
   *         },
   *         'tili': {
   *           index: i,
   *           id: 2,
   *           level: 0,
   *           weight: 0
   *         },
   *         'jineng': {
   *           index: i,
   *           id: 3,
   *           level: 0,
   *           weight: 0
   *         },
   *         'menghuankuangsan': {
   *           index: i,
   *           id: 4,
   *           level: 0,
   *           weight: 0
   *         }
   *       }
   */
  // 兼容旧配置, 若干个版本后删除
  if ((!shark.rule.zywjn_upgrade_config || shark.rule.zywjn_upgrade_config.length === 0)
      && (shark.rule.zywjn_upgrade && shark.rule.zywjn_upgrade.length > 0)) {
    const changeId = function (item) {
      item.id = item.id + '';
      return item;
    }
    shark.rule.zywjn_upgrade_config = [];
    for (let item of shark.rule.zywjn_upgrade) {
      const arr = []
      arr.push(changeId(item.zhiji));
      arr.push(changeId(item.tili));
      arr.push(changeId(item.jineng));
      arr.push(changeId(item.menghuankuangsan));
      shark.rule.zywjn_upgrade_config.push(arr);
    }
  }

  const mineBackupList = await shark.invoke(
      '@getXmlConfigElement',
      'config_cooperative',
      'data',
      'mine_backup_config'
  );
  zywJnConfig.value = mineBackupList.elements[0].elements
      .filter((element) => element.name === 'backup_add')
      .map((element) => {
        return {...element.attributes};
      });
  // 支援位技能配置(目前适配3个支援位)
  for (let i = 0; i < mineBackupList.elements.length || i < 3; i++) {
    // 没有则自动生成配置
    if (!shark.rule.zywjn_upgrade_config[i]) {
      shark.rule.zywjn_upgrade_config[i] = [];
      for (let config of zywJnConfig.value) {
        shark.rule.zywjn_upgrade_config[i].push({
          index: i,
          id: config.index,
          level: 0,
          weight: 0
        });
      }
    }
  }
});

const handleCreateStudyClick = () => {
  shark.rule.miner_study_configs.push({
    miner_ids: [],
    miner_studys: [],
  });
};
const handleDeleteStudyClick = (idx) => {
  if (shark.rule.miner_study_configs.length == 1) {
    ElMessage.error({
      message: `至少保留一条配置!`,
      duration: 1000,
    });
    return;
  }
  shark.rule.miner_study_configs.splice(idx, 1);
};

const handleCreateBookUseClick = () => {
  shark.rule.miner_use_configs.push({
    miner_id: 1,
    miner_uses: [],
  });
};
const handleDeleteBookUseClick = (idx) => {
  if (shark.rule.miner_use_configs.length == 1) {
    ElMessage.error({
      message: `至少保留一条配置!`,
      duration: 1000,
    });
    return;
  }
  shark.rule.miner_use_configs.splice(idx, 1);
};

const handleCreateSaleClick = () => {
  shark.rule.rep_sale_configs.push({
    choose_model: 0,
    item_ids: [],
    item_id_min: 1,
    item_id_max: 7,

    save_model: 0,
    every_save_count: 0,
    total_save_count: 0,
    sale_priority: 0,
  });
};
const handleDeleteSaleClick = (idx) => {
  if (shark.rule.rep_sale_configs.length == 1) {
    ElMessage.error({
      message: `至少保留一条配置!`,
      duration: 1000,
    });
    return;
  }
  shark.rule.rep_sale_configs.splice(idx, 1);
};

const handleCreateRonglianSaveClick = () => {
  shark.rule.ronglian_save_configs.push({
    choose_model: 0,
    item_ids: [],
    item_id_min: 11,
    item_id_max: 46,

    save_model: 0,
    every_save_count: 0,
    total_save_count: 0,
  });
};
const handleDeleteRonglianSaveClick = (idx) => {
  if (shark.rule.ronglian_save_configs.length == 1) {
    ElMessage.error({
      message: `至少保留一条配置!`,
      duration: 1000,
    });
    return;
  }
  shark.rule.ronglian_save_configs.splice(idx, 1);
};

const currentMenghuanSettingPage = ref(1);

const handleCreateMenghuanClick = () => {
  shark.rule.menghuang_teams.push({
    enable: false,
    miner1: null,
    miner1_hp_percent: 1,
    miner2: null,
    miner2_hp_percent: 1,
    miner3: null,
    miner3_hp_percent: 1,
    miner4: null,
    miner4_hp_percent: 1,
    sup1: null,
    sup2: null,
    sup3: null,
    auto_set_miner: false,      // 自动组满这只队伍
    auto_set_miner_zy: false,   // 自动组满这只队伍的支援位
    mines: [],
    hp_lose_percent_max: 0,
    work_percent_min: 100,
    wait_time_max: 60,
    mine_onwer: 0,
    outside_on_no_chance: true,
    no_chance_on_activity: false,
    outside_limits: [999, 999, 999, 999, 999],
    time_not_enough_is_no_chance: false,
    save_miner_work_count: 0,
    harvest_on_no_protect: false,
    midway_add_hp: false,
    dispath_preferential: false,
  });
  currentMenghuanSettingPage.value = shark.rule.menghuang_teams.length;
};
const handleDeleteMenghuanClick = () => {
  if (shark.rule.menghuang_teams.length == 1) {
    ElMessage.error({
      message: `至少保留一条配置!`,
      duration: 1000,
    });
    return;
  }
  shark.rule.menghuang_teams.splice(currentMenghuanSettingPage.value - 1, 1);
  if (currentMenghuanSettingPage.value > shark.rule.menghuang_teams.length) {
    currentMenghuanSettingPage.value = shark.rule.menghuang_teams.length;
  }
};
const handlerMenghuanLeftMoveClick = () => {
  if (currentMenghuanSettingPage.value <= 1) {
    return;
  }
  const curIndex = currentMenghuanSettingPage.value - 1;
  const nextIndex = curIndex - 1;
  const temp = shark.rule.menghuang_teams[curIndex];
  shark.rule.menghuang_teams[curIndex] = shark.rule.menghuang_teams[nextIndex];
  shark.rule.menghuang_teams[nextIndex] = temp;

  currentMenghuanSettingPage.value--;
};

const handlerMenghuanRightMoveClick = () => {
  if (currentMenghuanSettingPage.value >= shark.rule.menghuang_teams.length) {
    return;
  }
  const curIndex = currentMenghuanSettingPage.value - 1;
  const nextIndex = curIndex + 1;
  const temp = shark.rule.menghuang_teams[curIndex];
  shark.rule.menghuang_teams[curIndex] = shark.rule.menghuang_teams[nextIndex];
  shark.rule.menghuang_teams[nextIndex] = temp;
  currentMenghuanSettingPage.value++;
};

const menghuanBatchSettingDialogVisible = ref(false);
const menghuanBatchSettingTeams = ref([]);
const menghuanBatchSettingData = ref({
  mines: [],
  hp_lose_percent_max: 0,
  work_percent_min: 100,
  wait_time_max: 10,
  mine_onwer: 0,
  outside_on_no_chance: true,
  no_chance_on_activity: false,
  outside_limits: [999, 999, 999, 999, 999],
  time_not_enough_is_no_chance: false,
  save_miner_work_count: 0,
  harvest_on_no_protect: false,
  midway_add_hp: false,
});

const handleMenghuanBatchSettingClick = () => {
  menghuanBatchSettingDialogVisible.value = true;

  const curIndex = currentMenghuanSettingPage.value - 1;
  const curTeam = shark.rule.menghuang_teams[curIndex];
  menghuanBatchSettingData.value.mines = [...curTeam.mines];
  menghuanBatchSettingData.value.hp_lose_percent_max = curTeam.hp_lose_percent_max;
  menghuanBatchSettingData.value.work_percent_min = curTeam.work_percent_min;
  menghuanBatchSettingData.value.wait_time_max = curTeam.wait_time_max;
  menghuanBatchSettingData.value.mine_onwer = curTeam.mine_onwer;
  menghuanBatchSettingData.value.outside_on_no_chance = curTeam.outside_on_no_chance;
  menghuanBatchSettingData.value.no_chance_on_activity = curTeam.no_chance_on_activity;

  menghuanBatchSettingData.value.time_not_enough_is_no_chance =
      curTeam.time_not_enough_is_no_chance;
  menghuanBatchSettingData.value.save_miner_work_count = curTeam.save_miner_work_count;
  menghuanBatchSettingData.value.harvest_on_no_protect = curTeam.harvest_on_no_protect;
  menghuanBatchSettingData.value.midway_add_hp = curTeam.midway_add_hp;
  menghuanBatchSettingData.value.outside_limits = [...curTeam.outside_limits];

  menghuanBatchSettingTeams.value = [];
  for (let idx = 0; idx < shark.rule.menghuang_teams.length; ++idx) {
    menghuanBatchSettingTeams.value.push(idx + 1);
  }
};

const handleMenghuanBatchSetting = () => {
  const data = JSON.stringify(menghuanBatchSettingData.value);
  for (let idx = 0; idx < shark.rule.menghuang_teams.length; ++idx) {
    if (!menghuanBatchSettingTeams.value.includes(idx + 1)) {
      continue;
    }
    Object.assign(shark.rule.menghuang_teams[idx], JSON.parse(data));
  }

  ElMessage.info({
    message: '批量设置完成!',
    duration: 1000,
  });
};

const outsideSelectRef = ref();
const outsideSelectFilterable = ref(false);
const outsideClickSelect = () => {
  if (!outsideSelectFilterable.value) {
    outsideSelectFilterable.value = true;
    outsideSelectRef.value.blur();
    outsideSelectRef.value.focus();
  }
};

const currentOutsideSettingPage = ref(1);

const regExp = /\d+/g;
const onOutsideQQListChange = () => {
  const oldQQList = shark.rule.outside_settings[currentOutsideSettingPage.value - 1].qq_list;
  const newQQList = [];

  for (const qq of oldQQList) {
    const matchData = qq.matchAll(regExp);
    for (const data of matchData) {
      if (data) {
        newQQList.push(data[0]);
      }
    }
    shark.rule.outside_settings[currentOutsideSettingPage.value - 1].qq_list = [
      ...new Set(newQQList),
    ];
  }
};

const handleCreateOutSideClick = () => {
  shark.rule.outside_settings.push({
    choose_model: 0,
    dispatch_model: 0,
    search_model: 0,
    pit_level_max: 3,
    mine_level_min: 1,
    mine_level_max: 130,
    pit_level_min: 0,
    qq_list: [],
    search_cd: false,
    miner_ids: [],
    miner_star_min: 1,
    miner_star_max: 5,
    use_safe_card: false,
    save_safe_card_count: 0,
  });
  currentOutsideSettingPage.value = shark.rule.outside_settings.length;
};

const handleDeleteOutSideClick = () => {
  if (shark.rule.outside_settings.length == 1) {
    ElMessage.error({
      message: `至少保留一条配置!`,
      duration: 1000,
    });
    return;
  }
  shark.rule.outside_settings.splice(currentOutsideSettingPage.value - 1, 1);
  if (currentOutsideSettingPage.value > shark.rule.outside_settings.length) {
    currentOutsideSettingPage.value = shark.rule.outside_settings.length;
  }
};

const outsideLevelMinName = computed({
  get() {
    const levelMin =
        shark.rule.outside_settings[currentOutsideSettingPage.value - 1].mine_level_min;
    for (const conf of mineLevelList.value) {
      if (Number(conf.level) == levelMin) {
        return conf.name;
      }
    }
    return '';
  },
  set(value) {
    for (const conf of mineLevelList.value) {
      if (conf.name == value) {
        shark.rule.outside_settings[currentOutsideSettingPage.value - 1].mine_level_min = Number(
            conf.level,
        );
        return;
      }
    }
  },
});

const outsideLevelMinDisplayLevel = computed({
  get() {
    const levelMin =
        shark.rule.outside_settings[currentOutsideSettingPage.value - 1].mine_level_min;
    for (const conf of mineLevelList.value) {
      if (Number(conf.level) == levelMin) {
        return conf.displayLevel;
      }
    }
    return '';
  },
  set(value) {
    const curName = outsideLevelMinName.value;
    for (const conf of mineLevelList.value) {
      if (conf.name == curName && conf.displayLevel == value) {
        shark.rule.outside_settings[currentOutsideSettingPage.value - 1].mine_level_min = Number(
            conf.level,
        );
        return;
      }
    }
  },
});

const outsideLevelMinDisplayLevels = computed(() => {
  const curName = outsideLevelMinName.value;
  return mineLevelList.value.filter((v) => v.name == curName).map((v) => v.displayLevel);
});

const outsideLevelMaxName = computed({
  get() {
    const levelMax =
        shark.rule.outside_settings[currentOutsideSettingPage.value - 1].mine_level_max;
    for (const conf of mineLevelList.value) {
      if (Number(conf.level) == levelMax) {
        return conf.name;
      }
    }
    return '';
  },
  set(value) {
    for (const conf of mineLevelList.value) {
      if (conf.name == value) {
        shark.rule.outside_settings[currentOutsideSettingPage.value - 1].mine_level_max = Number(
            conf.level,
        );
        return;
      }
    }
  },
});

const outsideLevelMaxDisplayLevel = computed({
  get() {
    const levelMax =
        shark.rule.outside_settings[currentOutsideSettingPage.value - 1].mine_level_max;
    for (const conf of mineLevelList.value) {
      if (Number(conf.level) == levelMax) {
        return conf.displayLevel;
      }
    }
    return '';
  },
  set(value) {
    const curName = outsideLevelMaxName.value;
    for (const conf of mineLevelList.value) {
      if (conf.name == curName && conf.displayLevel == value) {
        shark.rule.outside_settings[currentOutsideSettingPage.value - 1].mine_level_max = Number(
            conf.level,
        );
        return;
      }
    }
  },
});

const outsideLevelMaxDisplayLevels = computed(() => {
  const curName = outsideLevelMaxName.value;
  return mineLevelList.value.filter((v) => v.name == curName).map((v) => v.displayLevel);
});

const pkLevelMinName = computed({
  get() {
    const levelMin = shark.rule.pk_mine_level_min;
    for (const conf of mineLevelList.value) {
      if (Number(conf.level) == levelMin) {
        return conf.name;
      }
    }
    return '';
  },
  set(value) {
    for (const conf of mineLevelList.value) {
      if (conf.name == value) {
        shark.rule.pk_mine_level_min = Number(conf.level);
        return;
      }
    }
  },
});

const pkLevelMinDisplayLevel = computed({
  get() {
    const levelMin = shark.rule.pk_mine_level_min;
    for (const conf of mineLevelList.value) {
      if (Number(conf.level) == levelMin) {
        return conf.displayLevel;
      }
    }
    return '';
  },
  set(value) {
    const curName = pkLevelMinName.value;
    for (const conf of mineLevelList.value) {
      if (conf.name == curName && conf.displayLevel == value) {
        shark.rule.pk_mine_level_min = Number(conf.level);
        return;
      }
    }
  },
});

const pkLevelMinDisplayLevels = computed(() => {
  const curName = pkLevelMinName.value;
  return mineLevelList.value.filter((v) => v.name == curName).map((v) => v.displayLevel);
});

const pkLevelMaxName = computed({
  get() {
    const levelMax = shark.rule.pk_mine_level_max;
    for (const conf of mineLevelList.value) {
      if (Number(conf.level) == levelMax) {
        return conf.name;
      }
    }
    return '';
  },
  set(value) {
    for (const conf of mineLevelList.value) {
      if (conf.name == value) {
        shark.rule.pk_mine_level_max = Number(conf.level);
        return;
      }
    }
  },
});

const pkLevelMaxDisplayLevel = computed({
  get() {
    const levelMax = shark.rule.pk_mine_level_max;
    for (const conf of mineLevelList.value) {
      if (Number(conf.level) == levelMax) {
        return conf.displayLevel;
      }
    }
    return '';
  },
  set(value) {
    const curName = pkLevelMaxName.value;
    for (const conf of mineLevelList.value) {
      if (conf.name == curName && conf.displayLevel == value) {
        shark.rule.pk_mine_level_max = Number(conf.level);
        return;
      }
    }
  },
});

const pkLevelMaxDisplayLevels = computed(() => {
  const curName = pkLevelMaxName.value;
  return mineLevelList.value.filter((v) => v.name == curName).map((v) => v.displayLevel);
});

const pkSelectRef = ref();
const pkSelectFilterable = ref(false);
const pkClickSelect = () => {
  if (!pkSelectFilterable.value) {
    pkSelectFilterable.value = true;
    pkSelectRef.value.blur();
    pkSelectRef.value.focus();
  }
};

const onPkQQListChange = () => {
  const oldQQList = shark.rule.pk_qq_list;
  const newQQList = [];

  for (const qq of oldQQList) {
    const matchData = qq.matchAll(regExp);
    for (const data of matchData) {
      if (data) {
        newQQList.push(data[0]);
      }
    }
    shark.rule.pk_qq_list = [...new Set(newQQList)];
  }
};

/**
 * 判断是否有常驻配置
 */
const notCz = (mine_onwer) => {
  return mine_onwer < 3;
  // return mine_onwer==MineOnwer.CZ ||mine_onwer==MineOnwer.CZ_SELF||mine_onwer==MineOnwer.CZ_SELF_OTHER||mine_onwer==MineOnwer.CZ_OTHER;
};
</script>

<template>
  <el-dialog v-model="menghuanBatchSettingDialogVisible" title="梦幻批量设置" width="80%" center>
    <el-form>
      <el-form-item label="去谁的矿山:">
        <el-select v-model="menghuanBatchSettingData.mine_onwer" style="width: 130px">
          <el-option label="只去常驻" :value="3"/>
          <el-option label="只去自己的" :value="0"/>
          <el-option label="只去他人的" :value="1"/>
          <el-option label="自己+他人" :value="2"/>
          <el-option label="常驻+自己" :value="4"/>
          <el-option label="常驻+他人" :value="5"/>
          <el-option label="常驻+自己+他人" :value="6"/>
        </el-select>
      </el-form-item>

      <el-form-item
          v-if="menghuanBatchSettingData.mine_onwer != 3"
          v-for="(conf, idx) in allMenghMines"
      >
        <el-text v-if="menghuanBatchSettingData.mine_onwer != 0"> 余次&lt;</el-text>
        <el-input-number
            style="width: 50px"
            :min="0"
            :max="999"
            :controls="false"
            v-if="menghuanBatchSettingData.mine_onwer != 0"
            v-model="menghuanBatchSettingData.outside_limits[idx]"
        />
        <el-text> 去{{ conf.mineName[0] }}:</el-text>
        &nbsp;&nbsp;
        <el-checkbox-group v-model="menghuanBatchSettingData.mines">
          <el-checkbox
              v-for="(item, idx) in conf.mines"
              :label="Number(item.toolId)"
              class="checkbox-zero-right"
          >
            {{ idx + 1 + '级' }}
          </el-checkbox>
        </el-checkbox-group>
      </el-form-item>

      <el-form-item label="工作时间至少(%):">
        <el-input-number
            v-model="menghuanBatchSettingData.work_percent_min"
            :min="1"
            :max="100"
            :controls="false"
            style="width: 80px"
        />
      </el-form-item>
      <el-form-item label="最大等待时间(分钟):" v-if="menghuanBatchSettingData.mine_onwer != 0">
        <el-input-number
            v-model="menghuanBatchSettingData.wait_time_max"
            :min="1"
            :max="1440"
            :precision="0"
            :controls="false"
            style="width: 80px"
        />
      </el-form-item>

      <el-form-item label="保留矿工工作次数:">
        <el-input-number
            v-model="menghuanBatchSettingData.save_miner_work_count"
            :min="0"
            :max="3"
            :precision="0"
            :controls="false"
            style="width: 80px"
        />
      </el-form-item>

      <el-form-item label="选项:">
        <el-checkbox
            v-model="menghuanBatchSettingData.outside_on_no_chance"
            label="无法派遣就外派"
        />

        <el-checkbox
            v-model="menghuanBatchSettingData.no_chance_on_activity"
            v-if="menghuanBatchSettingData.outside_on_no_chance"
            label="有经典活动也算无法派遣"
        />
        <el-checkbox
            v-model="menghuanBatchSettingData.time_not_enough_is_no_chance"
            v-if="
            menghuanBatchSettingData.outside_on_no_chance &&
            menghuanBatchSettingData.mine_onwer != 0
          "
            label="时间不够外派也算无法派遣"
        />

        <el-checkbox
            v-if="menghuanBatchSettingData.mine_onwer != 0"
            v-model="menghuanBatchSettingData.midway_add_hp"
            label="中途补血"
        />
      </el-form-item>

      <el-form-item label="应用队伍:">
        <el-checkbox-group v-model="menghuanBatchSettingTeams">
          <el-checkbox
              class="checkbox-zero-right"
              v-for="teamIndx in shark.rule.menghuang_teams.length"
              :label="teamIndx"
          />
        </el-checkbox-group>
      </el-form-item>
    </el-form>

    <el-row>
      <el-col :span="7"></el-col>
      <el-col :span="10">
        <el-button type="info" @click="handleMenghuanBatchSetting" style="width: 100%" plain>
          一键设置
        </el-button>
      </el-col>
      <el-col :span="7"></el-col>
    </el-row>
  </el-dialog>

  <el-row>
    <el-col :span="24" style="text-align: center">
      <el-radio-group v-model="viewName">
        <el-radio-button label="矿山"/>
        <el-radio-button label="矿工"/>
        <el-radio-button label="装备"/>
        <el-radio-button label="培训"/>
        <el-radio-button label="商店"/>
        <el-radio-button label="出售"/>
        <el-radio-button label="熔炼"/>
      </el-radio-group>
    </el-col>
    <el-col :span="24" style="text-align: center">
      <el-radio-group v-model="viewName">
        <el-radio-button label="留家"/>
        <el-radio-button label="梦幻"/>
        <el-radio-button label="组队"/>
        <el-radio-button label="外派"/>
        <el-radio-button label="赶走"/>
        <el-radio-button label="竞技场"/>
        <el-radio-button label="合作社"/>
        <el-radio-button label="支援位技能"/>
      </el-radio-group>
    </el-col>
  </el-row>

  <el-form v-if="viewName == '矿山'">
    <el-form-item label="矿山:">
      <el-checkbox
          v-model="shark.rule.mine_auto_upgrade"
          label="自动升级"
          style="margin-right: 5px"
      />
      <el-text> 保留宝石:</el-text>
      <el-input-number
          v-model="shark.rule.mine_upgrade_save_baoshi"
          :disabled="!shark.rule.mine_auto_upgrade"
          :min="0"
          :precision="0"
          :controls="false"
          style="width: 80px"
      />
    </el-form-item>
    <el-form-item label="矿洞:">
      <el-checkbox v-model="shark.rule.pit_auto_unlock" label="自动解锁"/>
      <el-text> 升级矿洞:</el-text>
      <el-select v-model="shark.rule.pit_up_model" style="width: 90px">
        <el-option label="不升级" :value="0"/>
        <el-option label="主洞优先" :value="1"/>
        <el-option label="副洞优先" :value="2"/>
      </el-select>
    </el-form-item>

    <el-form-item label="仓库:">
      <el-checkbox
          v-model="shark.rule.rep_auto_upgrade"
          label="自动升级容量"
          style="margin-right: 5px"
      />
      <el-text> 至:</el-text>
      <el-input-number
          v-model="shark.rule.rep_auto_upgrade_max"
          :disabled="!shark.rule.rep_auto_upgrade"
          :min="0"
          :max="7000"
          :precision="0"
          :controls="false"
          style="width: 60px"
      />
      <el-text> 材料:</el-text>
      <el-select
          :disabled="!shark.rule.rep_auto_upgrade"
          v-model="shark.rule.rep_upgrade_buy_model"
          style="width: 110px"
      >
        <el-option :value="0" label="不自动购买"/>
        <el-option :value="1" label="缺一就买"/>
        <el-option :value="2" label="缺二就买"/>
        <el-option :value="3" label="能升就买"/>
        <el-option :value="4" label="能买就买"/>
      </el-select>
      <el-tooltip placement="top">
        <template #content>
          自动使用[铂金]购买需要的材料<br/>
          缺一就买: 只缺一种材料且当前铂金能买足剩余材料就买<br/>
          缺二就买: 只缺两种材料且当前铂金能买足剩余材料就买<br/>
          能升就买: 当前铂金能买足剩余材料就买<br/>
          能买就买: 铂金能买一个是一个<br/>
        </template>
        <el-button circle>?</el-button>
      </el-tooltip>

      <el-checkbox
          v-model="shark.rule.add_hp_on_capacity_not_enough"
          label="容量不足立即补血(梦>外>家>禁)"
      />
    </el-form-item>

    <el-form-item label="熔炉:">
      <el-checkbox
          v-model="shark.rule.ronglu_auto_upgrade"
          label="自动升级(星钻)"
          style="margin-right: 5px"
      />
      <el-text> 至:</el-text>
      <el-select
          :disabled="!shark.rule.ronglu_auto_upgrade"
          v-model="shark.rule.ronglu_upgrade_lv"
          style="width: 120px"
      >
        <el-option
            v-for="item in ronglianLevelConfigs"
            :key="Number(item.level)"
            :label="`${item.level}级(每次${item.stones}个)`"
            :value="Number(item.level)"
        />
      </el-select>
    </el-form-item>
    <el-form-item label="砸蛋(任务):">
      <el-select v-model="shark.rule.zadan_model" style="width: 90px">
        <el-option label="不砸蛋" :value="0"/>
        <el-option label="能砸就砸" :value="1"/>
        <el-option label="每天一次" :value="2"/>
      </el-select>
    </el-form-item>

    <el-form-item label="月卡:">
      <el-checkbox v-model="shark.rule.month_card_sign" label="每日自动领取奖励"/>
    </el-form-item>
    <el-form-item label="木盒:">
      <el-checkbox v-model="shark.rule.box_auto_recv" label="自动收取木盒"/>
    </el-form-item>

    <el-form-item label="收获:">
      <el-checkbox v-model="shark.rule.harvest_enable" label="自动收获经典矿工"/>
      <el-checkbox v-model="shark.rule.harvest_menghuang_enable" label="自动收获梦幻矿工"/>

      <el-checkbox v-model="shark.rule.stay_to_next_day" label="留矿第二天收"/>
      <el-checkbox
          :disabled="!shark.rule.stay_to_next_day"
          v-model="shark.rule.stay_on_no_activity"
          label="收集活动期间不留"
      />
      <el-form-item label="周几留:">
        <el-checkbox-group
            v-model="shark.rule.stay_on_which_days"
            :disabled="!shark.rule.stay_to_next_day"
        >
          <el-checkbox
              v-for="day in [1, 2, 3, 4, 5, 6, 7]"
              class="checkbox-zero-right"
              :label="day"
          >
            {{ day }}
          </el-checkbox>
        </el-checkbox-group>
      </el-form-item>
    </el-form-item>

    <el-form-item label="免费领取:">
      <el-checkbox v-model="shark.rule.tiechui_auto_get" label="领取铁锤"/>
      <el-checkbox v-model="shark.rule.task_auto_recv" label="领取勤劳小矿工奖励"/>
    </el-form-item>

    <el-form-item label="矿山每日任务:">
      <el-checkbox v-model="shark.rule.common_task_enable" label="自动领取任务奖励"/>
    </el-form-item>
    <el-form-item label="免费拿矿工:">
      <el-checkbox v-model="shark.rule.free_miner_enable" label="自动激活+领取任务奖励"/>
      <el-checkbox v-model="shark.rule.free_miner_gift" label="自动领取活跃礼包"/>
    </el-form-item>
    <el-form-item label="赤晶榜:">
      <el-checkbox v-model="shark.rule.chijing_reward" label="自动领取积分+月排行奖励"/>
    </el-form-item>
  </el-form>
  <el-form v-if="viewName == '矿工'">
    <el-form-item label="编制:">
      <el-checkbox v-model="shark.rule.miner_unlock_enable" label="扩大付费编制"/>
      <el-text> 至:</el-text>
      <el-select
          :disabled="!shark.rule.miner_unlock_enable"
          v-model="shark.rule.miner_unlock_count"
          style="width: 130px"
      >
        <el-option
            v-for="item in minerMaxNumConfigs"
            :key="Number(item.num)"
            :label="`${item.num}个(星钻${item.price})`"
            :value="Number(item.num)"
        />
      </el-select>
      <el-checkbox v-model="shark.rule.miner_free_unlock_enable" label="领取免费编制"/>
      <el-checkbox v-model="shark.rule.miner_auto_recycle" label="编制不足时自动存入低星矿工"/>
      <el-checkbox v-model="shark.rule.miner_auto_release" label="编制不满时自动取出高星矿工"/>
    </el-form-item>

    <el-divider style="height: 2px; margin-top: 10px; margin-bottom: 10px"></el-divider>

    <el-form-item label="宝石换铂金:">
      <el-select v-model="shark.rule.daibi_exchange_count" style="width: 170px">
        <el-option :key="0" label="不兑换" :value="0"/>
        <el-option
            v-for="item in daibiExchangeConfig"
            :key="item.count"
            :label="`${item.count}次(${item.baoshi}宝石换${item.daibi}铂金)`"
            :value="item.count"
        />
      </el-select>
    </el-form-item>

    <el-form-item :label="`${hongquanDaibiPrice}铂金换1红券:`">
      换
      <el-input-number
          v-model="shark.rule.hongquan_exchange_count"
          :min="0"
          :precision="0"
          :controls="false"
          style="width: 80px"
      />
      次
    </el-form-item>

    <el-form-item :label="`${lvquanDaibiPrice}铂金换1绿券:`">
      换
      <el-input-number
          v-model="shark.rule.lvquan_exchange_count"
          :min="0"
          :precision="0"
          :controls="false"
          style="width: 80px"
      />
      次
    </el-form-item>

    <el-divider style="height: 2px; margin-top: 10px; margin-bottom: 10px"></el-divider>

    <el-form-item class="mine-el-form-item" label="自动免费刷新列表:">
      <el-switch v-model="shark.rule.miner_refresh"/>
    </el-form-item>
    <el-form-item label="宝石招聘模式:">
      <el-select v-model="shark.rule.miner_baoshi_hire_model" style="width: 130px">
        <el-option label="不招聘" :value="0"/>
        <el-option label="价格低到高" :value="1"/>
        <el-option label="价格高到低" :value="2"/>
        <el-option label="手动指定" :value="3"/>
      </el-select>
    </el-form-item>
    <el-form-item v-if="shark.rule.miner_baoshi_hire_model == 3" label="宝石招聘顺序:">
      <el-select
          v-model="shark.rule.miner_baoshi_hire_miners"
          style="width: 250px"
          placeholder="请选择需要招聘的矿工"
          multiple
          filterable
      >
        <el-option
            v-for="item in baoshiMinerList"
            :key="Number(item.id)"
            :label="`${item.name}(${item.id}, ${item.p_baoshi}宝石)`"
            :value="Number(item.id)"
        />
      </el-select>
    </el-form-item>
    <el-form-item label="红券招聘模式:">
      <el-select v-model="shark.rule.miner_hongquan_hire_model" style="width: 130px">
        <el-option label="不招聘" :value="0"/>
        <el-option label="价格低到高" :value="1"/>
        <el-option label="价格高到低" :value="2"/>
        <el-option label="手动指定" :value="3"/>
      </el-select>
    </el-form-item>
    <el-form-item v-if="shark.rule.miner_hongquan_hire_model == 3" label="红券招聘顺序:">
      <el-scrollbar max-height="200px" always>
        <el-select
            v-model="shark.rule.miner_hongquan_hire_miners"
            style="width: 250px"
            placeholder="请选择需要招聘的矿工"
            multiple
            filterable
        >
          <el-option
              v-for="item in hongquanMinerList"
              :key="Number(item.id)"
              :label="`${item.name}(${item.id}, ${item.p_a}红券)`"
              :value="Number(item.id)"
          />
        </el-select>
      </el-scrollbar>
    </el-form-item>
    <el-form-item label="绿券招聘模式:">
      <el-select v-model="shark.rule.miner_lvquan_hire_model" style="width: 130px">
        <el-option label="不招聘" :value="0"/>
        <el-option label="价格低到高" :value="1"/>
        <el-option label="价格高到低" :value="2"/>
        <el-option label="手动指定" :value="3"/>
      </el-select>
    </el-form-item>
    <el-form-item v-if="shark.rule.miner_lvquan_hire_model == 3" label="绿券招聘顺序:">
      <el-scrollbar max-height="200px" always>
        <el-select
            v-model="shark.rule.miner_lvquan_hire_miners"
            style="width: 250px"
            placeholder="请选择需要招聘的矿工"
            multiple
            filterable
        >
          <el-option
              v-for="item in lvquanMinerList"
              :key="Number(item.id)"
              :label="`${item.name}(${item.id}, ${item.p_b}绿券)`"
              :value="Number(item.id)"
          />
        </el-select>
      </el-scrollbar>
    </el-form-item>
    <el-form-item label="星钻招聘模式:">
      <el-select v-model="shark.rule.miner_zuan_hire_model" style="width: 130px">
        <el-option label="不招聘" :value="0"/>
        <el-option label="价格低到高" :value="1"/>
        <el-option label="价格高到低" :value="2"/>
        <el-option label="手动指定" :value="3"/>
      </el-select>
    </el-form-item>
    <el-form-item v-if="shark.rule.miner_zuan_hire_model == 3" label="星钻招聘顺序:">
      <el-scrollbar max-height="200px" always>
        <el-select
            v-model="shark.rule.miner_zuan_hire_miners"
            style="width: 250px"
            placeholder="请选择需要招聘的矿工"
            multiple
            filterable
        >
          <el-option
              v-for="item in zuanMinerList"
              :key="Number(item.id)"
              :label="`${item.name}(${item.id}, ${item.p_zuan}星钻)`"
              :value="Number(item.id)"
          />
        </el-select>
      </el-scrollbar>
    </el-form-item>
    <el-form-item label="铂金招聘模式:">
      <el-select v-model="shark.rule.miner_daibi_hire_model" style="width: 130px">
        <el-option label="不招聘" :value="0"/>
        <el-option label="手动指定" :value="3"/>
      </el-select>
    </el-form-item>
    <el-form-item v-if="shark.rule.miner_daibi_hire_model == 3" label="铂金招聘顺序:">
      <el-scrollbar max-height="200px" always>
        <el-select
            v-model="shark.rule.miner_daibi_hire_miners"
            style="width: 250px"
            placeholder="请选择需要招聘的矿工"
            multiple
            filterable
        >
          <el-option
              v-for="item in daibiMinerList"
              :key="Number(item.id)"
              :label="`${item.name}(${item.id}, ${item.p_daibi}铂金 ${
              Number(item.p_zuan) - Number(item.p_daibi)
            }星钻)`"
              :value="Number(item.id)"
          />
        </el-select>
      </el-scrollbar>
    </el-form-item>
    <el-form-item v-if="shark.rule.miner_daibi_hire_model != 0" label="铂金最低使用百分比:">
      <el-input-number
          v-model="shark.rule.miner_daibi_hire_percent"
          :min="0"
          :max="100"
          :controls="false"
      />
    </el-form-item>
  </el-form>
  <el-form v-if="viewName == '装备'">
    <el-form-item label="青铜熔炉:">
      <el-checkbox v-model="shark.rule.ronglu_auto_open" label="免费开启熔炉"/>
      <el-checkbox v-model="shark.rule.ronglu_tongyaoshi_open" label="钥匙开启熔炉"/>
    </el-form-item>
    <el-form-item label="秘银熔炉:">
      <el-checkbox v-model="shark.rule.ronglu_yingyaoshi_open" label="钥匙开启熔炉"/>
    </el-form-item>
    <el-form-item label="金鼎熔炉:">
      <el-checkbox v-model="shark.rule.ronglu_lingli_open" label="灵力开启熔炉"/>
    </el-form-item>
    <el-form-item label="装备穿戴:">
      <el-select v-model="shark.rule.equip_wear_model" style="width: 110px">
        <el-option label="手动设置" :value="0"/>
        <el-option label="自动穿戴" :value="1"/>
        <el-option label="负重优先" :value="2"/>
      </el-select>
      <el-tooltip placement="top">
        <template #content>
          自动穿戴: 装备按属性从大到小排, 矿工按对应属性从大到小排, 然后依次匹配穿戴<br/>
          负重优先: 装备按属性从大到小排, 矿工负重从大到小排, 然后依次匹配穿戴<br/>
        </template>
        <el-button circle>?</el-button>
      </el-tooltip>

      <el-checkbox
          :disabled="shark.rule.equip_wear_model == 0"
          v-model="shark.rule.equip_star1_skip"
          label="一星矿工不穿戴"
      />
    </el-form-item>
    <el-form-item label="白名单:">
      <el-select
          :disabled="shark.rule.equip_wear_model == 0"
          v-model="shark.rule.equip_skip_miners"
          style="width: 250px"
          placeholder="请选择白名单矿工"
          multiple
          filterable
      >
        <el-option
            v-for="item in minerList"
            :key="Number(item.id)"
            :label="`${item.name}(${item.id})`"
            :value="Number(item.id)"
        />
      </el-select>
      <el-tooltip placement="top">
        <template #content> 白名单的矿工不会穿脱装备</template>
        <el-button circle>?</el-button>
      </el-tooltip>
    </el-form-item>
    <el-form-item label="装备分解:">
      <el-text type="danger"> 已锁定/已穿戴/已强化/已升级的装备不会分解</el-text>
      <el-checkbox v-model="shark.rule.equip_auto_decompose_lv" label="分解优质装备(绿)"/>
      <el-checkbox v-model="shark.rule.equip_auto_decompose_lan" label="分解精良装备(蓝)"/>
    </el-form-item>
  </el-form>

  <el-form v-if="viewName == '培训'">
    <el-divider style="font-size: 12px; height: 2px; margin-top: 10px; margin-bottom: 10px">
      矿工培训设置
    </el-divider>
    <el-form-item label="培训开关:">
      <el-switch v-model="shark.rule.study_enable"/>
    </el-form-item>
    <el-form-item label="保留宝石:">
      <el-input-number
          v-model="shark.rule.study_need_baoshi"
          :disabled="!shark.rule.study_enable"
          :min="0"
          :precision="0"
          :controls="false"
      />
    </el-form-item>
    <el-form-item label="选项:">
      <el-checkbox
          v-model="shark.rule.force_study_once"
          :disabled="!shark.rule.study_enable"
          style="margin-right: 1px"
          label="至少培训两次(任务)"
      />
      <el-tooltip placement="top">
        <template #content> 如果下午1点前没有完成任务, 则会使用150培训任意矿工的职级</template>
        <el-button circle>?</el-button>
      </el-tooltip>
      <el-checkbox
          v-model="shark.rule.speed_study"
          :disabled="!shark.rule.study_enable"
          style="margin-right: 1px"
          label="极速培训"
      />
      <el-tooltip placement="top">
        <template #content>
          在可培训项目中优先使用更高级的课程培训, <br/>
          会出现高级课程培训到已满的项目,<br/>
          但是由于高级课程培训成功率高,<br/>
          总体宝石消耗可能会更低也可能更高.
        </template>
        <el-button circle>?</el-button>
      </el-tooltip>
    </el-form-item>

    <el-form-item label="挑选模式:">
      <el-radio-group v-model="shark.rule.study_model" :disabled="!shark.rule.study_enable">
        <el-radio-button :label="1">类型选择</el-radio-button>
        <el-radio-button :label="2"> 手动选择</el-radio-button>
      </el-radio-group>
    </el-form-item>

    <el-form-item label="留家培训:" v-if="shark.rule.study_model == 1">
      <el-checkbox-group
          v-model="shark.rule.home_miner_studys"
          :disabled="!shark.rule.study_enable"
      >
        <el-checkbox v-for="item in minerStudyList" :label="item" class="checkbox-zero-right"/>
      </el-checkbox-group>
    </el-form-item>

    <el-form-item label="外派培训:" v-if="shark.rule.study_model == 1">
      <el-checkbox-group
          v-model="shark.rule.outside_miner_studys"
          :disabled="!shark.rule.study_enable"
      >
        <el-checkbox v-for="item in minerStudyList" :label="item" class="checkbox-zero-right"/>
      </el-checkbox-group>
    </el-form-item>

    <el-form-item label="禁培矿工:" v-if="shark.rule.study_model == 1">
      <el-scrollbar max-height="200px">
        <el-select
            v-model="shark.rule.forbid_study_miners"
            :disabled="!shark.rule.study_enable"
            style="width: 250px"
            placeholder="请选择不需要培训的矿工"
            multiple
            filterable
        >
          <el-option
              v-for="item in minerList"
              :key="Number(item.id)"
              :label="`${item.name}(${item.id})`"
              :value="Number(item.id)"
          />
        </el-select>
      </el-scrollbar>
    </el-form-item>

    <el-form-item label="禁培项目:" v-if="shark.rule.study_model == 1">
      <el-checkbox-group
          v-model="shark.rule.forbid_miner_studys"
          :disabled="!shark.rule.study_enable"
      >
        <el-checkbox v-for="item in minerStudyList" :label="item" class="checkbox-zero-right"/>
      </el-checkbox-group>
    </el-form-item>

    <el-text v-if="shark.rule.study_model == 1" type="danger">
      待解雇矿工默认禁止培训所有项目
    </el-text>
    <el-card
        v-if="shark.rule.study_model == 2"
        v-for="(config, idx) in shark.rule.miner_study_configs"
        :key="idx"
        body-style="padding: 5px"
    >
      <el-form-item label="培训矿工:">
        <el-row style="width: 100%" justify="space-between">
          <el-col :span="22">
            <el-scrollbar max-height="200px" always>
              <el-select
                  v-model="config.miner_ids"
                  :disabled="!shark.rule.study_enable"
                  style="width: 250px"
                  placeholder="请选择需要培训的矿工"
                  multiple
                  filterable
              >
                <el-option
                    v-for="item in minerList"
                    :key="Number(item.id)"
                    :label="`${item.name}(${item.id})`"
                    :value="Number(item.id)"
                />
              </el-select>
            </el-scrollbar>
          </el-col>
          <el-col :span="2">
            <el-popconfirm
                title="你确定要删除吗?"
                confirm-button-text="是"
                confirm-button-type="danger"
                cancel-button-text="否"
                cancel-button-type="primary"
                @confirm="handleDeleteStudyClick(idx)"
            >
              <template #reference>
                <el-button type="danger" circle> X</el-button>
              </template>
            </el-popconfirm>
          </el-col>
        </el-row>
      </el-form-item>

      <el-form-item label="培训项目:">
        <el-checkbox-group v-model="config.miner_studys" :disabled="!shark.rule.study_enable">
          <el-checkbox v-for="item in minerStudyList" class="checkbox-zero-right" :label="item"/>
        </el-checkbox-group>
      </el-form-item>
    </el-card>

    <el-row v-if="shark.rule.study_model == 2" justify="center">
      <el-col :span="12">
        <el-button type="warning" @click="handleCreateStudyClick"> 添加培训设置</el-button>
      </el-col>
    </el-row>

    <el-divider style="font-size: 12px; height: 2px; margin-top: 10px; margin-bottom: 10px">
      工具书合成设置
    </el-divider>
    <el-form-item label="合成开关:">
      <el-switch v-model="shark.rule.book_synthetic_enable"/>
    </el-form-item>

    <el-form-item label="合成模式:">
      <el-radio-group
          v-model="shark.rule.book_synthetic_model"
          :disabled="!shark.rule.book_synthetic_enable"
      >
        <el-radio-button :label="1"> 能使用不合成</el-radio-button>
        <el-radio-button :label="2"> 手动选择</el-radio-button>
      </el-radio-group>
      <el-tooltip placement="top">
        <template #content>
          能使用不合成: 当前所有矿工都不能使用该工具书时自动合成 <br/>
          手动选择: 手动选择每个类型每个星级的工具书进行合成, 勾选后该星级工具书只用来合成,
          不会给矿工使用
        </template>
        <el-button circle>?</el-button>
      </el-tooltip>
    </el-form-item>

    <el-form-item
        v-if="shark.rule.book_synthetic_model == 2"
        v-for="item in minerStudyList"
        :label="`${item}书合成:`"
    >
      <el-checkbox-group
          v-model="shark.rule.book_synthetic[item]"
          :disabled="!shark.rule.book_synthetic_enable"
          float="left"
      >
        <el-checkbox
            v-for="star in [1, 2, 3, 4, 5]"
            class="checkbox-zero-right"
            :label="star"
            :disabled="star == 5"
        >
          {{ star + '星' }}
        </el-checkbox>
      </el-checkbox-group>
    </el-form-item>

    <el-form-item label="使用开关:">
      <el-switch v-model="shark.rule.book_use_enable"/>
    </el-form-item>

    <el-form-item label="使用模式:">
      <el-radio-group v-model="shark.rule.book_use_model" :disabled="!shark.rule.book_use_enable">
        <el-radio-button :label="1">自动使用</el-radio-button>
        <el-radio-button :label="2"> 手动选择</el-radio-button>
      </el-radio-group>
      <el-tooltip placement="top">
        <template #content>
          自动使用时: <br/>
          职级, 优先强化负重（强化满）高的 <br/>
          寻宝, 优先强化寻宝低的 <br/>
          体力, 优先强化外派体力最低的 <br/>
          效率, 优先强化负重（强化满）最高的 <br/>
          负重, 优先强化负重（强化满）最高的
        </template>
        <el-button circle>?</el-button>
      </el-tooltip>
    </el-form-item>
    <el-text v-if="shark.rule.book_use_model == 1" type="danger">
      待解雇矿工默认不使用工具书
    </el-text>

    <el-card
        v-if="shark.rule.book_use_model == 2"
        v-for="(config, idx) in shark.rule.miner_use_configs"
        body-style="padding: 5px"
    >
      <el-form-item label="强化矿工:">
        <el-row style="width: 100%" justify="space-between">
          <el-col :span="22">
            <el-scrollbar max-height="200px" always>
              <el-select
                  v-model="config.miner_id"
                  :disabled="!shark.rule.book_use_enable"
                  placeholder="请选择需要强化的矿工"
                  style="width: 250px"
                  filterable
              >
                <el-option
                    v-for="item in minerList"
                    :key="Number(item.id)"
                    :label="`${item.name}(${item.id})`"
                    :value="Number(item.id)"
                />
              </el-select>
            </el-scrollbar>
          </el-col>
          <el-col :span="2">
            <el-popconfirm
                title="你确定要删除吗?"
                confirm-button-text="是"
                confirm-button-type="danger"
                cancel-button-text="否"
                cancel-button-type="primary"
                @confirm="handleDeleteBookUseClick(idx)"
            >
              <template #reference>
                <el-button type="danger" circle> X</el-button>
              </template>
            </el-popconfirm>
          </el-col>
        </el-row>
      </el-form-item>

      <el-form-item label="强化项目:">
        <el-checkbox-group v-model="config.miner_uses" :disabled="!shark.rule.book_use_enable">
          <el-checkbox v-for="item in minerStudyList" class="checkbox-zero-right" :label="item"/>
        </el-checkbox-group>
      </el-form-item>
    </el-card>

    <el-row v-if="shark.rule.book_use_model == 2" justify="center">
      <el-col :span="12">
        <el-button type="warning" @click="handleCreateBookUseClick"> 添加强化设置</el-button>
      </el-col>
    </el-row>
  </el-form>

  <el-form v-if="viewName == '商店'">
    <el-form-item label="梦幻周商店开关:">
      <el-switch v-model="shark.rule.shop_enable"/>
      <el-tooltip placement="top">
        <template #content>
          优先>0的项目才会购买. 购买会按优先级从高到底进行购买,
          高优先级未购买到目标值不会继续往下购买.
        </template>
        <el-button circle>?</el-button>
      </el-tooltip>
    </el-form-item>
    <el-form-item label="周一至周六每日只买一次:">
      <el-switch v-model="shark.rule.shop_buy_item_once" :disabled="!shark.rule.shop_enable"/>
      <el-tooltip placement="top">
        <template #content> 开启后每日购买一次就会停止, 星期日不受限制.</template>
        <el-button circle>?</el-button>
      </el-tooltip>
    </el-form-item>
    <el-form-item label="几点后开始购买:">
      <el-input-number
          v-model="shark.rule.shop_buy_start_hours"
          style="width: 80px"
          :disabled="!shark.rule.shop_enable"
          :min="0"
          :max="23"
          :precision="0"
          :controls="false"
      />
    </el-form-item>

    <el-divider style="font-size: 12px; height: 2px; margin-top: 10px; margin-bottom: 10px">
      梦幻碎片商店
    </el-divider>
    <el-form-item v-for="shopItem of shop1BuyConfig" :label="shopItem.name">
      <el-text>碎片x{{ shopItem.need }}换</el-text>
      <el-input-number
          v-model="shark.rule.shop_buy_item_count[shopItem.idx]"
          style="width: 50px"
          :disabled="!shark.rule.shop_enable || !shark.rule.shop_buy_item_weight[shopItem.idx]"
          :min="0"
          :max="shopItem.max"
          :precision="0"
          :controls="false"
      />
      <el-text>次,优先</el-text>
      <el-input-number
          v-model="shark.rule.shop_buy_item_weight[shopItem.idx]"
          :disabled="!shark.rule.shop_enable"
          :min="0"
          :precision="0"
          :controls="false"
          style="width: 50px"
      />
    </el-form-item>
    <el-divider style="font-size: 12px; height: 2px; margin-top: 10px; margin-bottom: 10px">
      梦幻矿石商店
    </el-divider>
    <el-form-item v-for="shopItem of shop2BuyConfig" :label="shopItem.name">
      <el-text> 矿石x{{ shopItem.need }}换</el-text>
      <el-input-number
          v-model="shark.rule.shop_buy_item_count[shopItem.idx]"
          style="width: 50px"
          :disabled="!shark.rule.shop_enable || !shark.rule.shop_buy_item_weight[shopItem.idx]"
          :min="0"
          :max="shopItem.max"
          :precision="0"
          :controls="false"
      />
      <el-text> 次,优先</el-text>
      <el-input-number
          v-model="shark.rule.shop_buy_item_weight[shopItem.idx]"
          style="width: 50px"
          :disabled="!shark.rule.shop_enable"
          :min="0"
          :precision="0"
          :controls="false"
      />
    </el-form-item>

    <br/>
    <el-divider style="font-size: 12px; height: 2px; margin-top: 10px; margin-bottom: 10px"></el-divider>
    <el-divider style="font-size: 12px; height: 2px; margin-top: 10px; margin-bottom: 10px"></el-divider>
    <br/>

<!--    <el-divider style="font-size: 12px; height: 2px; margin-top: 10px; margin-bottom: 10px">
      矿山商店
    </el-divider>
    <el-form-item label="矿山商店开关:">
      <el-switch v-model="shark.rule.mine_shop_enable"/>
      <el-tooltip placement="top">
        <template #content>
          优先>0的项目才会购买. 购买会按优先级从高到底进行购买,
          高优先级未购买到目标值不会继续往下购买.
          <br/>
          备注：
          <br/>
          1、红色招聘券、绿色招聘券的兑换次数，为每天更新（设置1次，则每天都会兑换1次）
          <br/>
          2、其他的兑换次数，为每月周五更新(设置1次，则每月兑换1次)
          <br/>
          3、为防止购买刷屏，建议关闭，使用面板手动购买！！！
        </template>
        <el-button circle>?</el-button>
      </el-tooltip>
    </el-form-item>

    <el-form-item v-for="shopItem of shark.rule.mine_shop_buy_item" :label="`${shopItem.name}:`">
      <el-select
          v-if="shopItem.type === 1"
          :disabled="!shark.rule.mine_shop_enable || !shopItem.weight"
          v-model="shopItem.ids"
          placeholder="请选择需要购买的三星矿书"
          style="width: 100%;"
          multiple
      >
        <el-option
            v-for="item in mineStart3List"
            :key="item.id"
            :label="`${item.name}(${item.id})`"
            :value="item.id"
        />
      </el-select>
      <el-select
          v-if="shopItem.type === 2"
          :disabled="!shark.rule.mine_shop_enable || !shopItem.weight"
          v-model="shopItem.ids"
          placeholder="请选择需要购买的四星矿书"
          style="width: 100%;"
          multiple
      >
        <el-option
            v-for="item in mineStart4List"
            :key="item.id"
            :label="`${item.name}(${item.id})`"
            :value="item.id"
        />
      </el-select>
      <el-select
          v-if="shopItem.type === 3"
          :disabled="!shark.rule.mine_shop_enable || !shopItem.weight"
          v-model="shopItem.ids"
          placeholder="请选择需要购买的五星矿书"
          style="width: 100%;"
          multiple
      >
        <el-option
            v-for="item in mineStart5List"
            :key="item.id"
            :label="`${item.name}(${item.id})`"
            :value="item.id"
        />
      </el-select>
      <el-select
          v-if="shopItem.type === 4"
          :disabled="!shark.rule.mine_shop_enable || !shopItem.weight"
          v-model="shopItem.ids"
          placeholder="请选择需要购买的技能碎片"
          style="width: 100%;"
          multiple
      >
        <el-option
            v-for="item in mineJinengList"
            :key="item.id"
            :label="`${item.name}(${item.id})`"
            :value="item.id"
        />
      </el-select>
      <el-text>铂金x{{ shopItem.need }}换</el-text>
      <el-input-number
          v-model="shopItem.count"
          style="width: 50px"
          :disabled="!shark.rule.mine_shop_enable || !shopItem.weight"
          :min="0"
          :max="shopItem.max"
          :precision="0"
          :controls="false"
      />
      <el-text>次/
        <el-text v-if="shopItem.ids.includes('11111')||shopItem.ids.includes('22222')">天</el-text>
        <el-text v-else>月</el-text>
        ,优先
      </el-text>
      <el-input-number
          v-model="shopItem.weight"
          :disabled="!shark.rule.mine_shop_enable"
          :min="0"
          :precision="0"
          :controls="false"
          style="width: 50px"
      />
    </el-form-item>-->

  </el-form>

  <el-form v-if="viewName == '留家'">
    <el-form-item label="留家开关:">
      <el-switch v-model="shark.rule.homework_enable"/>
    </el-form-item>

    <el-form-item label="加速卡:">
      <el-select
          :disabled="!shark.rule.homework_enable"
          v-model="shark.rule.speed_tool_model"
          style="width: 200px"
      >
        <el-option label="不使用" :value="0"/>
        <el-option label="矿工次数过天时使用" :value="1"/>
        <el-option label="时间不够赶走也要用" :value="2"/>
      </el-select>
    </el-form-item>

    <el-form-item label="加速卡保留:">
      <el-input-number
          v-model="shark.rule.save_speed_tool_amount"
          style="width: 80px"
          :disabled="!shark.rule.homework_enable"
          :min="0"
          :precision="0"
          :controls="false"
      />
    </el-form-item>

    <el-form-item label="留家矿工:">
      <el-select
          :disabled="!shark.rule.homework_enable"
          v-model="shark.rule.work_model"
          style="width: 200px"
      >
        <el-option label="手动分配" :value="3"/>
        <el-option label="自动分配-体力优先" :value="1"/>
        <el-option label="自动分配-星级优先" :value="2"/>
      </el-select>
      <el-tooltip placement="top">
        <template #content>
          手动分配: 自己分配留家的矿工<br/>
          自动分配-体力优先: 留家总体力小于等于480, 可不用使用加速卡就能完成3次挖矿.<br/>
          自动分配-星级优先: 获得炼金石的概率更高, 可能有多余次数无法消耗, 需要使用加速卡.
        </template>
        <el-button circle>?</el-button>
      </el-tooltip>
    </el-form-item>

    <el-form-item v-if="shark.rule.work_model == 3" label="手动分配:">
      <el-scrollbar max-height="200px" always>
        <el-select
            :disabled="!shark.rule.homework_enable"
            v-model="shark.rule.home_miners"
            style="width: 250px"
            placeholder="请选择需要留家的矿工"
            multiple
            filterable
        >
          <el-option
              v-for="item in minerList"
              :key="Number(item.id)"
              :label="`${item.name}(${item.id})`"
              :value="Number(item.id)"
          />
        </el-select>
      </el-scrollbar>
    </el-form-item>

    <el-form-item v-if="shark.rule.work_model == 3" label="自动排序:">
      <el-switch :disabled="!shark.rule.homework_enable" v-model="shark.rule.home_miner_sort"/>
      <el-tooltip placement="top">
        <template #content>
          不开启, 留家矿工按设置顺序派出.<br/>
          开启后, 留家矿工按照体力从小到大的顺序派出.
        </template>
        <el-button circle>?</el-button>
      </el-tooltip>
    </el-form-item>

    <el-form-item label="强制外派(任务):">
      <el-switch :disabled="!shark.rule.homework_enable" v-model="shark.rule.force_dispatch_once"/>
      <el-tooltip placement="top">
        <template #content> 如果没有可外派的矿工, 则强制选择留家最后一个矿工外派一次</template>
        <el-button circle>?</el-button>
      </el-tooltip>
    </el-form-item>

    <el-form-item label="强制梦幻限时矿山(任务):">
      <el-switch :disabled="!shark.rule.homework_enable" v-model="shark.rule.force_menghuang_outside_once"/>
      <el-tooltip placement="top">
        <template #content> 如果没有可挖梦幻限时矿山的矿工, 则强制选择一个留家矿工挖一次(从最后一个开始往前选)
        </template>
        <el-button circle>?</el-button>
      </el-tooltip>
    </el-form-item>

    <el-divider style="font-size: 12px; height: 2px; margin-top: 10px; margin-bottom: 10px"/>

    <el-form-item label="加速留家:">
      <el-switch
          :disabled="!shark.rule.homework_enable"
          v-model="shark.rule.dynamic_homework_enable"
      />
      <el-tooltip placement="top">
        <template #content>
          当超过设定时间后, 指定的矿工自动留家.<br/>
          一般用来给当天未派出的高星矿工自动使用加速卡. <br/>
          加速留家矿工派出先于普通留家矿工.
        </template>
        <el-button circle>?</el-button>
      </el-tooltip>
    </el-form-item>

    <el-form-item label="几点后启用加速留家:">
      <el-input-number
          v-model="shark.rule.dynamic_homework_hours"
          style="width: 80px"
          :disabled="!shark.rule.homework_enable || !shark.rule.dynamic_homework_enable"
          :min="0"
          :max="23"
          :precision="0"
          :controls="false"
      />
    </el-form-item>

    <el-form-item label="使用加速卡加速:">
      <el-switch
          :disabled="!shark.rule.homework_enable || !shark.rule.dynamic_homework_enable"
          v-model="shark.rule.dynamic_speed_card"
      />
    </el-form-item>

    <el-form-item label="加速指定矿工:">
      <el-scrollbar max-height="200px" always>
        <el-select
            :disabled="
            !shark.rule.homework_enable ||
            !shark.rule.dynamic_homework_enable ||
            shark.rule.dynamic_all_miners
          "
            v-model="shark.rule.dynamic_home_miners"
            style="width: 250px"
            placeholder="请选择需要留家的矿工"
            multiple
            filterable
        >
          <el-option
              v-for="item in minerList"
              :key="Number(item.id)"
              :label="`${item.name}(${item.id})`"
              :value="Number(item.id)"
          />
        </el-select>
      </el-scrollbar>
    </el-form-item>

    <el-form-item label="加速所有空闲矿工:">
      <el-switch
          :disabled="!shark.rule.homework_enable || !shark.rule.dynamic_homework_enable"
          v-model="shark.rule.dynamic_all_miners"
      />
      <el-tooltip placement="top">
        <template #content>
          除上面留家、梦幻以外，其余所有矿工都加速留家<br/>
        </template>
        <el-button circle>?</el-button>
      </el-tooltip>
    </el-form-item>

  </el-form>
  <el-form v-if="viewName == '梦幻'">
    <el-form-item label="梦幻开关:">
      <el-switch v-model="shark.rule.menghuang_enable"/>
    </el-form-item>
    <el-form-item label="梦幻均衡外派:">
      <el-switch
          v-model="shark.rule.menghuang_outside_balance_enable"
          :disabled="!shark.rule.menghuang_enable"
      />
      <el-tooltip placement="top">
        <template #content> 开启后会按顺序派遣次数使用最少的队伍</template>
        <el-button circle>?</el-button>
      </el-tooltip>
    </el-form-item>
    <el-form-item label="脚踏两只船:">
      <el-switch
          v-model="shark.rule.menghuang_miner_muti_team"
          :disabled="!shark.rule.menghuang_enable"
      />
      <el-tooltip placement="top">
        <template #content> 开启后多个队伍设置相同矿工将不提示错误</template>
        <el-button circle>?</el-button>
      </el-tooltip>
    </el-form-item>
    <el-form-item label="几点之后再梦幻外派:">
      <el-input-number
          v-model="shark.rule.menghuang_outside_hours"
          style="width: 80px"
          :disabled="!shark.rule.menghuang_enable"
          :min="0"
          :max="23"
          :precision="0"
          :controls="false"
      />
    </el-form-item>
    <el-form-item label="自动升级常驻矿山:">
      <el-switch
          v-model="shark.rule.menghuang_auto_up_common"
          :disabled="!shark.rule.menghuang_enable"
      />
      <el-text> 保留宝石:</el-text>
      <el-input-number
          v-model="shark.rule.menghuang_auto_up_common_save_boshi"
          :disabled="!shark.rule.menghuang_enable || !shark.rule.menghuang_auto_up_common"
          :min="0"
          :precision="0"
          :controls="false"
          style="width: 80px"
      />
    </el-form-item>
    <el-form-item label="预先搜索目标矿山:">
      <el-switch
          v-model="shark.rule.menghuang_search_on_workover"
          :disabled="!shark.rule.menghuang_enable"
      />
      <el-tooltip placement="top">
        <template #content>
          开启后会在23点后且梦幻队伍全部工作完毕,
          自动使用剩余搜索次数为梦幻1队提前搜索到需要的矿山.
        </template
        >
        <el-button circle>?</el-button>
      </el-tooltip>
    </el-form-item>
    <el-form-item label="搜索次数使用模式:">
      <el-select
          :disabled="!shark.rule.menghuang_enable"
          v-model="shark.rule.menghuang_search_model"
          style="width: 130px"
      >
        <el-option label="免费次数优先" :value="0"/>
        <el-option label="二级次数优先" :value="1"/>
        <el-option label="次数平衡使用" :value="2"/>
      </el-select>
    </el-form-item>

    <el-form-item label="保留免费搜索次数:">
      <el-input-number
          v-model="shark.rule.menghuang_save_search"
          style="width: 80px"
          :disabled="!shark.rule.menghuang_enable"
          :min="0"
          :max="100"
          :precision="0"
          :controls="false"
      />
    </el-form-item>
    <el-form-item label="保留二级搜索次数:">
      <el-input-number
          v-model="shark.rule.menghuang_save_up2_search"
          style="width: 80px"
          :disabled="!shark.rule.menghuang_enable"
          :min="0"
          :max="20"
          :precision="0"
          :controls="false"
      />
    </el-form-item>

    <el-form-item label="搜索最小间隔(秒):">
      <el-input-number
          v-model="shark.rule.menghuang_search_delta"
          style="width: 80px"
          :disabled="!shark.rule.menghuang_enable"
          :min="10"
          :max="600"
          :precision="0"
          :controls="false"
      />
    </el-form-item>

    <el-form-item label="搜索最大间隔(分钟):">
      <el-input-number
          v-model="shark.rule.menghuang_search_max_delta"
          style="width: 80px"
          :disabled="!shark.rule.menghuang_enable"
          :min="10"
          :max="1440"
          :precision="0"
          :controls="false"
      />
    </el-form-item>

    <el-form-item label="补血检测最小间隔(秒):">
      <el-input-number
          v-model="shark.rule.menghuang_refresh_delta"
          style="width: 80px"
          :disabled="!shark.rule.menghuang_enable"
          :min="120"
          :max="1800"
          :precision="0"
          :controls="false"
      />
    </el-form-item>
    <el-form-item label="血瓶使用模式:">
      <el-select
          :disabled="!shark.rule.menghuang_enable"
          v-model="shark.rule.menghuang_add_hp_model"
          style="width: 110px"
      >
        <el-option label="大瓶优先" :value="0"/>
        <el-option label="小瓶优先" :value="1"/>
      </el-select>
    </el-form-item>
    <el-form-item label="自动组队模式:">
      <el-select
          :disabled="!shark.rule.menghuang_enable"
          v-model="shark.rule.menghuang_auto_set_model"
          style="width: 110px"
      >
        <el-option label="低星优先" :value="0"/>
        <el-option label="高星优先" :value="1"/>
        <el-option label="高负重优先" :value="2"/>
        <el-option label="高寻宝优先" :value="3"/>
        <el-option label="高负重高寻宝优先" :value="4"/>
      </el-select>
    </el-form-item>

    <el-divider style="font-size: 12px; height: 2px; margin-top: 10px; margin-bottom: 10px"/>
    <el-form-item label="矿山合成开关:">
      <el-switch
          :disabled="!shark.rule.menghuang_enable"
          v-model="shark.rule.menghuang_synthetic_enable"
      />
    </el-form-item>

    <el-form-item label="何时合成矿山:">
      <el-input-number
          v-model="shark.rule.menghuang_synthetic_hours"
          :disabled="!shark.rule.menghuang_enable || !shark.rule.menghuang_synthetic_enable"
          :min="0"
          :max="23"
          :precision="0"
          :controls="false"
          style="width: 60px"
      />
      <el-text> 点</el-text>
    </el-form-item>

    <el-form-item label="合成矿洞1:">
      <el-select
          :disabled="!shark.rule.menghuang_enable || !shark.rule.menghuang_synthetic_enable"
          v-model="shark.rule.menghuang_synthetic_mine1"
          placeholder="请选择矿山"
          multiple
          clearable
          style="width: 260px"
      >
        <el-option
            v-for="opt in allSyntheticMineOptions"
            :key="opt.value"
            :label="opt.label"
            :value="opt.value"
        />
      </el-select>
    </el-form-item>

    <el-form-item label="合成矿洞2:">
      <el-select
          :disabled="!shark.rule.menghuang_enable || !shark.rule.menghuang_synthetic_enable"
          v-model="shark.rule.menghuang_synthetic_mine2"
          placeholder="不选则只合成矿洞1"
          multiple
          clearable
          style="width: 260px"
      >
        <el-option
            v-for="opt in allSyntheticMineOptions"
            :key="opt.value"
            :label="opt.label"
            :value="opt.value"
        />
      </el-select>
    </el-form-item>
    <el-divider style="font-size: 12px; height: 2px; margin-top: 10px; margin-bottom: 10px"/>
    <el-form-item label="碎片升级开关:">
      <el-switch
          :disabled="!shark.rule.menghuang_enable"
          v-model="shark.rule.menghuang_compound_enable"
      />
    </el-form-item>
    <el-form-item v-for="conf in allMenghMines" :label="`升级${conf.mineName}碎片:`">
      <el-checkbox-group
          :disabled="!shark.rule.menghuang_enable || !shark.rule.menghuang_compound_enable"
          v-model="shark.rule.menghuang_compound_mines"
      >
        <el-checkbox
            v-for="(item, idx) in conf.mines"
            class="checkbox-zero-right"
            :label="Number(item.toolId)"
            :disabled="idx == 3"
        >
          {{ idx + 1 + '级' }}
        </el-checkbox>
      </el-checkbox-group>
    </el-form-item>
  </el-form>
  <el-form v-if="viewName == '竞技场'">
    <el-form-item label="开关:">
      <el-checkbox v-model="shark.rule.dreamy_arena_auto_reward" label="自动领取奖励"/>
      <el-checkbox v-model="shark.rule.dreamy_arena_auto_pk" label="自动挑战"/>
    </el-form-item>
    <el-form-item label="几点之后再发起挑战:">
      <el-input-number
          v-model="shark.rule.dreamy_arena_pk_hours"
          :min="6"
          :max="23"
          :precision="0"
          :controls="false"
          style="width: 80px"
      />
    </el-form-item>
    <el-form-item label="保留几次挑战机会:">
      <el-input-number
          v-model="shark.rule.dreamy_arena_pk_save_count"
          :min="0"
          :max="20"
          :precision="0"
          :controls="false"
          style="width: 80px"
      />
    </el-form-item>
    <el-form-item label="选项:">
      <el-checkbox v-model="shark.rule.dreamy_arena_pk_consume_all_after_23" label="23点后消耗全部剩余次数"/>
    </el-form-item>
    <el-form-item label="进攻队伍设置:">
      <el-select v-model="shark.rule.dreamy_arena_jg_model" style="width: 130px">
        <el-option label="手动设置" :value="0"/>
        <el-option label="1队2队最强" :value="1"/>
        <el-option label="2队3队最强" :value="2"/>
        <el-option label="1队3队最强" :value="3"/>
        <el-option label="随机强队位置" :value="4"/>
      </el-select>
    </el-form-item>
    <el-form-item label="防守队伍设置:">
      <el-select v-model="shark.rule.dreamy_arena_fs_model" style="width: 130px">
        <el-option label="手动设置" :value="0"/>
        <el-option label="1队2队最强" :value="1"/>
        <el-option label="2队3队最强" :value="2"/>
        <el-option label="1队3队最强" :value="3"/>
        <el-option label="清空防守队伍" :value="4"/>
      </el-select>
    </el-form-item>
  </el-form>
  <el-form v-if="viewName == '出售'">
    <el-form-item label="出售开关:">
      <el-switch v-model="shark.rule.rep_sale_enable"/>
    </el-form-item>

    <el-card v-for="(config, idx) in shark.rule.rep_sale_configs" body-style="padding: 5px">
      <el-form-item label="挑选模式:">
        <el-row style="width: 100%" justify="space-between">
          <el-col :span="22">
            <el-radio-group :disabled="!shark.rule.rep_sale_enable" v-model="config.choose_model">
              <el-radio-button :label="0"> 道具范围</el-radio-button>
              <el-radio-button :label="1"> 指定道具</el-radio-button>
            </el-radio-group>
          </el-col>
          <el-col :span="2">
            <el-popconfirm
                title="你确定要删除吗?"
                confirm-button-text="是"
                confirm-button-type="danger"
                cancel-button-text="否"
                cancel-button-type="primary"
                @confirm="handleDeleteSaleClick(idx)"
            >
              <template #reference>
                <el-button type="danger" circle> X</el-button>
              </template>
            </el-popconfirm>
          </el-col>
        </el-row>
      </el-form-item>

      <el-form-item v-if="config.choose_model == 0" label="范围起点:">
        <el-select
            :disabled="!shark.rule.rep_sale_enable"
            v-model="config.item_id_min"
            placeholder="请选择道具起始id"
            style="width: 150px"
        >
          <el-option
              v-for="item in mineRepItemList"
              :key="Number(item.id)"
              :label="`${item.name}(${item.id})`"
              :value="Number(item.id)"
          />
        </el-select>
      </el-form-item>

      <el-form-item v-if="config.choose_model == 0" label="范围终点:">
        <el-select
            :disabled="!shark.rule.rep_sale_enable"
            v-model="config.item_id_max"
            placeholder="请选择道具结束id"
            style="width: 150px"
        >
          <el-option
              v-for="item in mineRepItemList"
              :key="Number(item.id)"
              :label="`${item.name}(${item.id})`"
              :value="Number(item.id)"
          />
        </el-select>
      </el-form-item>
      <el-form-item v-if="config.choose_model == 1" label="出售道具:">
        <el-scrollbar max-height="200px" always>
          <el-select
              :disabled="!shark.rule.rep_sale_enable"
              v-model="config.item_ids"
              placeholder="请选择需要出售的道具"
              style="width: 200px"
              multiple
          >
            <el-option
                v-for="item in mineRepItemList"
                :key="Number(item.id)"
                :label="`${item.name}(${item.id})`"
                :value="Number(item.id)"
            />
          </el-select>
        </el-scrollbar>
      </el-form-item>

      <el-form-item label="保留模式:">
        <el-radio-group :disabled="!shark.rule.rep_sale_enable" v-model="config.save_model">
          <el-radio-button :label="0"> 最多保留</el-radio-button>
          <el-radio-button :label="1"> 至少保留</el-radio-button>
        </el-radio-group>
        <el-tooltip placement="top">
          <template #content>
            最多保留: 能卖的时候就卖 <br/>
            至少保留: 仓库容量不足时才卖,卖到够用就停止
          </template>
          <el-button circle>?</el-button>
        </el-tooltip>
      </el-form-item>

      <el-form-item v-if="config.save_model == 0" label="每项最多保留数量:">
        <el-input-number
            v-model="config.every_save_count"
            :disabled="!shark.rule.rep_sale_enable"
            :min="0"
            :precision="0"
            :controls="false"
        />
      </el-form-item>

      <el-form-item label="每项至少保留数量:" v-if="config.save_model == 1">
        <el-input-number
            v-model="config.total_save_count"
            :disabled="!shark.rule.rep_sale_enable"
            :min="0"
            :precision="0"
            :controls="false"
        />
      </el-form-item>
      <el-form-item label="出售优先级:" v-if="config.save_model == 1">
        <el-input-number
            v-model="config.sale_priority"
            :disabled="!shark.rule.rep_sale_enable"
            :controls="false"
        />
        <el-tooltip placement="top">
          <template #content> 优先级高的先出售</template>
          <el-button circle>?</el-button>
        </el-tooltip>
      </el-form-item>
    </el-card>
    <el-row justify="center">
      <el-col :span="12">
        <el-button type="warning" @click="handleCreateSaleClick"> 添加出售设置</el-button>
      </el-col>
    </el-row>
  </el-form>
  <el-form v-if="viewName == '熔炼'">
    <el-form-item label="熔炼开关:">
      <el-switch v-model="shark.rule.ronglian_enable"/>
    </el-form-item>

    <el-form-item label="何时熔炼:">
      <el-radio-group
          :disabled="!shark.rule.ronglian_enable"
          v-model="shark.rule.ronglian_count_model"
      >
        <el-radio-button :label="0"> 能熔就熔</el-radio-button>
        <el-radio-button :label="1"> 满炉才熔</el-radio-button>
      </el-radio-group>
    </el-form-item>

    <el-card v-for="(config, idx) in shark.rule.ronglian_save_configs" body-style="padding: 5px">
      <el-form-item label="留矿模式:">
        <el-row style="width: 100%" justify="space-between">
          <el-col :span="22">
            <el-radio-group :disabled="!shark.rule.ronglian_enable" v-model="config.choose_model">
              <el-radio-button :label="0"> 矿石范围</el-radio-button>
              <el-radio-button :label="1"> 指定矿石</el-radio-button>
            </el-radio-group>
          </el-col>
          <el-col :span="2">
            <el-popconfirm
                title="你确定要删除吗?"
                confirm-button-text="是"
                confirm-button-type="danger"
                cancel-button-text="否"
                cancel-button-type="primary"
                @confirm="handleDeleteRonglianSaveClick(idx)"
            >
              <template #reference>
                <el-button type="danger" circle> X</el-button>
              </template>
            </el-popconfirm>
          </el-col>
        </el-row>
      </el-form-item>

      <el-form-item label="范围起点:" v-if="config.choose_model == 0">
        <el-select
            :disabled="!shark.rule.ronglian_enable"
            v-model="config.item_id_min"
            placeholder="请选择稀有矿起始id"
            style="width: 150px"
        >
          <el-option
              v-for="item in mineXiyouItemList"
              :key="Number(item.id)"
              :label="`${item.name}(${item.id})`"
              :value="Number(item.id)"
          />
        </el-select>
      </el-form-item>

      <el-form-item label="范围终点:" v-if="config.choose_model == 0">
        <el-select
            :disabled="!shark.rule.ronglian_enable"
            v-model="config.item_id_max"
            placeholder="请选择稀有矿结束id"
            style="width: 150px"
        >
          <el-option
              v-for="item in mineXiyouItemList"
              :key="Number(item.id)"
              :label="`${item.name}(${item.id})`"
              :value="Number(item.id)"
          />
        </el-select>
      </el-form-item>

      <el-form-item label="保留矿石:" v-if="config.choose_model == 1">
        <el-scrollbar max-height="200px" always>
          <el-select
              :disabled="!shark.rule.ronglian_enable"
              v-model="config.item_ids"
              placeholder="请选择需要保留的稀有矿石"
              style="width: 200px"
              multiple
          >
            <el-option
                v-for="item in mineXiyouItemList"
                :key="Number(item.id)"
                :label="`${item.name}(${item.id})`"
                :value="Number(item.id)"
            />
          </el-select>
        </el-scrollbar>
      </el-form-item>

      <el-form-item label="保留模式:">
        <el-radio-group :disabled="!shark.rule.ronglian_enable" v-model="config.save_model">
          <el-radio-button :label="0"> 每项保留</el-radio-button>
          <el-radio-button :label="1"> 一起保留</el-radio-button>
        </el-radio-group>
      </el-form-item>

      <el-form-item label="每项保留数量:" v-if="config.save_model == 0">
        <el-input-number
            v-model="config.every_save_count"
            :disabled="!shark.rule.ronglian_enable"
            :min="0"
            :precision="0"
            :controls="false"
        />
      </el-form-item>

      <el-form-item label="一起保留数量:" v-if="config.save_model == 1">
        <el-input-number
            v-model="config.total_save_count"
            :disabled="!shark.rule.ronglian_enable"
            :min="0"
            :precision="0"
            :controls="false"
        />
      </el-form-item>
    </el-card>
    <el-row justify="center">
      <el-col :span="12">
        <el-button type="warning" @click="handleCreateRonglianSaveClick"> 添加熔炼设置</el-button>
      </el-col>
    </el-row>
  </el-form>
  <el-form v-if="viewName == '合作社'">
    <el-form-item label="合作社开关:">
      <el-switch v-model="shark.rule.cooperation_enable"/>
    </el-form-item>

    <el-form-item label="管理:">
      <el-checkbox
          :disabled="!shark.rule.cooperation_enable"
          v-model="shark.rule.cooperation_auto_join"
          label="自动申请加入"
      />
    </el-form-item>

    <el-form-item label="矿工:">
      <el-select
          :disabled="!shark.rule.cooperation_enable"
          v-model="shark.rule.cooperation_work_miner_id"
          style="width: 250px"
          placeholder="请选择需要派遣的矿工"
          filterable
      >
        <el-option :key="0" :label="`自动选择`" :value="0"/>
        <el-option
            v-for="item in minerList"
            :key="Number(item.id)"
            :label="`${item.name}(${item.id})`"
            :value="Number(item.id)"
        />
      </el-select>
    </el-form-item>
    <el-form-item label="工作:">
      <el-checkbox
          :disabled="!shark.rule.cooperation_enable"
          v-model="shark.rule.cooperation_auto_dispatch"
          label="自动上车"
      />
      <el-checkbox
          :disabled="!shark.rule.cooperation_enable"
          v-model="shark.rule.cooperation_dispatch_after22"
          label="22点后上车"
      />
      <el-checkbox
          :disabled="!shark.rule.cooperation_enable"
          v-model="shark.rule.cooperation_auto_work"
          label="自动发车"
      />
      <el-tooltip placement="top">
        <template #content> 满人就发车, 如果人数未满23点后也发车</template>
        <el-button circle>?</el-button>
      </el-tooltip>
    </el-form-item>
    <el-form-item label="仓库:">
      <el-checkbox
          :disabled="!shark.rule.cooperation_enable"
          v-model="shark.rule.cooperation_auto_sale_self"
          label="自动出售社员仓库"
      />
      <el-checkbox
          :disabled="!shark.rule.cooperation_enable"
          v-model="shark.rule.cooperation_auto_sale_team"
          label="自动出售社团仓库"
      />
    </el-form-item>

    <el-form-item label="兑换:">
      <el-scrollbar max-height="200px" always>
        <el-select
            :disabled="!shark.rule.cooperation_enable"
            v-model="shark.rule.cooperation_auto_buy_items"
            placeholder="请选择需要兑换的道具"
            style="width: 300px"
            multiple
        >
          <el-option
              v-for="item in cooperationShopItems"
              :key="Number(item.itemId)"
              :label="`${item.name}(${item.lv}级)`"
              :value="Number(item.itemId)"
          />
        </el-select>
      </el-scrollbar>
    </el-form-item>
  </el-form>

  <el-form v-if="viewName == '组队'">
    <el-divider style="font-size: 12px; height: 2px; margin-top: 10px; margin-bottom: 10px">
      梦幻{{ currentMenghuanSettingPage }}队设置
    </el-divider>
    <el-form-item label="队伍开关:">
      <el-switch
          :disabled="!shark.rule.menghuang_enable"
          v-model="shark.rule.menghuang_teams[currentMenghuanSettingPage - 1].enable"
      />
    </el-form-item>

    <el-form-item label="自动组满这只队伍:">
      <el-switch
          :disabled="
          !shark.rule.menghuang_enable ||
          !shark.rule.menghuang_teams[currentMenghuanSettingPage - 1].enable
        "
          v-model="shark.rule.menghuang_teams[currentMenghuanSettingPage - 1].auto_set_miner"
      />
      <el-tooltip placement="top">
        <template #content>
          根据设置的自动组队模式,自动使用非留家[星级最低/星级最高/负重最高]矿工组满这只队伍
        </template>
        <el-button circle>?</el-button>
      </el-tooltip>
    </el-form-item>

    <el-form-item class="mine-el-form-item" label="自动组满这只队伍的支援位:"
                  v-if="notCz(shark.rule.menghuang_teams[currentMenghuanSettingPage - 1].mine_onwer)">
      <el-switch
          :disabled="
              !shark.rule.menghuang_enable ||
              !shark.rule.menghuang_teams[currentMenghuanSettingPage - 1].enable ||
              !shark.rule.menghuang_teams[currentMenghuanSettingPage - 1].auto_set_miner
            "
          v-model="shark.rule.menghuang_teams[currentMenghuanSettingPage - 1].auto_set_miner_zy"
      />
      <el-tooltip placement="top">
        <template #content>
          根据设置的自动组队模式,自动使用非留家[星级最低/星级最高/负重最高]矿工组满这只队伍的支援位<br/>
          ps: 自动设置的矿工, HP自动补充1%以上
        </template>
        <el-button circle>?</el-button>
      </el-tooltip>
    </el-form-item>

    <el-form-item label="矿工1:">
      <el-select
          :disabled="
          !shark.rule.menghuang_enable ||
          !shark.rule.menghuang_teams[currentMenghuanSettingPage - 1].enable
        "
          v-model="shark.rule.menghuang_teams[currentMenghuanSettingPage - 1].miner1"
          placeholder="请选择矿工"
          style="width: 160px"
          clearable
          filterable
      >
        <el-option
            v-for="item in minerList"
            :key="Number(item.id)"
            :label="`${item.name}(${item.id})`"
            :value="Number(item.id)"
        />
      </el-select>
      <el-text> HP(%):</el-text>
      <el-input-number
          v-model="shark.rule.menghuang_teams[currentMenghuanSettingPage - 1].miner1_hp_percent"
          :disabled="
          !shark.rule.menghuang_enable ||
          !shark.rule.menghuang_teams[currentMenghuanSettingPage - 1].enable
        "
          :min="1"
          :max="100"
          style="width: 60px"
          :controls="false"
      />
    </el-form-item>

    <el-form-item label="矿工2:">
      <el-select
          :disabled="
          !shark.rule.menghuang_enable ||
          !shark.rule.menghuang_teams[currentMenghuanSettingPage - 1].enable
        "
          v-model="shark.rule.menghuang_teams[currentMenghuanSettingPage - 1].miner2"
          placeholder="请选择矿工"
          style="width: 160px"
          clearable
          filterable
      >
        <el-option
            v-for="item in minerList"
            :key="Number(item.id)"
            :label="`${item.name}(${item.id})`"
            :value="Number(item.id)"
        />
      </el-select>
      <el-text> HP(%):</el-text>
      <el-input-number
          v-model="shark.rule.menghuang_teams[currentMenghuanSettingPage - 1].miner2_hp_percent"
          :disabled="
          !shark.rule.menghuang_enable ||
          !shark.rule.menghuang_teams[currentMenghuanSettingPage - 1].enable
        "
          :min="1"
          :max="100"
          style="width: 60px"
          :controls="false"
      />
    </el-form-item>

    <el-form-item label="矿工3:">
      <el-select
          :disabled="
          !shark.rule.menghuang_enable ||
          !shark.rule.menghuang_teams[currentMenghuanSettingPage - 1].enable
        "
          v-model="shark.rule.menghuang_teams[currentMenghuanSettingPage - 1].miner3"
          placeholder="请选择矿工"
          style="width: 160px"
          clearable
          filterable
      >
        <el-option
            v-for="item in minerList"
            :key="Number(item.id)"
            :label="`${item.name}(${item.id})`"
            :value="Number(item.id)"
        />
      </el-select>
      <el-text> HP(%):</el-text>
      <el-input-number
          v-model="shark.rule.menghuang_teams[currentMenghuanSettingPage - 1].miner3_hp_percent"
          :disabled="
          !shark.rule.menghuang_enable ||
          !shark.rule.menghuang_teams[currentMenghuanSettingPage - 1].enable
        "
          :min="1"
          :max="100"
          :controls="false"
          style="width: 60px"
      />
    </el-form-item>

    <el-form-item label="矿工4:">
      <el-select
          :disabled="
          !shark.rule.menghuang_enable ||
          !shark.rule.menghuang_teams[currentMenghuanSettingPage - 1].enable
        "
          v-model="shark.rule.menghuang_teams[currentMenghuanSettingPage - 1].miner4"
          placeholder="请选择矿工"
          style="width: 160px"
          clearable
          filterable
      >
        <el-option
            v-for="item in minerList"
            :key="Number(item.id)"
            :label="`${item.name}(${item.id})`"
            :value="Number(item.id)"
        />
      </el-select>
      <el-text> HP(%):</el-text>
      <el-input-number
          v-model="shark.rule.menghuang_teams[currentMenghuanSettingPage - 1].miner4_hp_percent"
          :disabled="
          !shark.rule.menghuang_enable ||
          !shark.rule.menghuang_teams[currentMenghuanSettingPage - 1].enable
        "
          :min="1"
          :max="100"
          :controls="false"
          style="width: 60px"
      />
    </el-form-item>

    <el-form-item
        label="支援1:"
        v-if="notCz(shark.rule.menghuang_teams[currentMenghuanSettingPage - 1].mine_onwer)"
    >
      <el-select
          :disabled="
          !shark.rule.menghuang_enable ||
          !shark.rule.menghuang_teams[currentMenghuanSettingPage - 1].enable
        "
          v-model="shark.rule.menghuang_teams[currentMenghuanSettingPage - 1].sup1"
          placeholder="请选择矿工"
          style="width: 160px"
          clearable
          filterable
      >
        <el-option
            v-for="item in minerList"
            :key="Number(item.id)"
            :label="`${item.name}(${item.id})`"
            :value="Number(item.id)"
        />
      </el-select>
    </el-form-item>

    <el-form-item
        label="支援2:"
        v-if="notCz(shark.rule.menghuang_teams[currentMenghuanSettingPage - 1].mine_onwer)"
    >
      <el-select
          :disabled="
          !shark.rule.menghuang_enable ||
          !shark.rule.menghuang_teams[currentMenghuanSettingPage - 1].enable
        "
          v-model="shark.rule.menghuang_teams[currentMenghuanSettingPage - 1].sup2"
          placeholder="请选择矿工"
          style="width: 160px"
          clearable
          filterable
      >
        <el-option
            v-for="item in minerList"
            :key="Number(item.id)"
            :label="`${item.name}(${item.id})`"
            :value="Number(item.id)"
        />
      </el-select>
    </el-form-item>

    <el-form-item
        label="支援3:"
        v-if="notCz(shark.rule.menghuang_teams[currentMenghuanSettingPage - 1].mine_onwer)"
    >
      <el-select
          :disabled="
          !shark.rule.menghuang_enable ||
          !shark.rule.menghuang_teams[currentMenghuanSettingPage - 1].enable
        "
          v-model="shark.rule.menghuang_teams[currentMenghuanSettingPage - 1].sup3"
          placeholder="请选择矿工"
          style="width: 160px"
          clearable
          filterable
      >
        <el-option
            v-for="item in minerList"
            :key="Number(item.id)"
            :label="`${item.name}(${item.id})`"
            :value="Number(item.id)"
        />
      </el-select>
    </el-form-item>

    <el-form-item label="药水瓶使用最多能浪费(%):">
      <el-input-number
          v-model="shark.rule.menghuang_teams[currentMenghuanSettingPage - 1].hp_lose_percent_max"
          :disabled="
          !shark.rule.menghuang_enable ||
          !shark.rule.menghuang_teams[currentMenghuanSettingPage - 1].enable
        "
          :min="0"
          :max="80"
          style="width: 60px"
          :controls="false"
      />
    </el-form-item>

    <el-form-item label="去谁的矿山:">
      <el-select
          :disabled="
          !shark.rule.menghuang_enable ||
          !shark.rule.menghuang_teams[currentMenghuanSettingPage - 1].enable
        "
          v-model="shark.rule.menghuang_teams[currentMenghuanSettingPage - 1].mine_onwer"
          style="width: 130px"
      >
        <el-option label="只去常驻" :value="3"/>
        <el-option label="只去自己的" :value="0"/>
        <el-option label="只去他人的" :value="1"/>
        <el-option label="自己+他人" :value="2"/>
        <el-option label="常驻+自己" :value="4"/>
        <el-option label="常驻+他人" :value="5"/>
        <el-option label="常驻+自己+他人" :value="6"/>
      </el-select>

      <el-tooltip placement="top">
        <template #content> 常驻矿山派遣不受下面矿山条件限制!</template>
        <el-button circle>?</el-button>
      </el-tooltip>
    </el-form-item>

    <el-form-item
        v-if="shark.rule.menghuang_teams[currentMenghuanSettingPage - 1].mine_onwer != 3"
        v-for="(conf, idx) in allMenghMines"
    >
      <el-text v-if="shark.rule.menghuang_teams[currentMenghuanSettingPage - 1].mine_onwer != 0">
        余次
        <el-tooltip placement="top">
          <template #content>
            余次为免费的搜索次数与二级搜索次数之和.<br/>
            当余次小于设定值时才会派去右侧勾选的矿山.<br/>
            当选择自己+他人时,自己矿山也不满足余次条件,<br/>
            会先搜索派遣他人梦幻矿山.
          </template>
          <el-button circle>?</el-button>
        </el-tooltip>
        &lt;
      </el-text>
      <el-input-number
          :disabled="
          !shark.rule.menghuang_enable ||
          !shark.rule.menghuang_teams[currentMenghuanSettingPage - 1].enable
        "
          style="width: 50px"
          :controls="false"
          :min="0"
          :max="999"
          v-if="shark.rule.menghuang_teams[currentMenghuanSettingPage - 1].mine_onwer != 0"
          v-model="shark.rule.menghuang_teams[currentMenghuanSettingPage - 1].outside_limits[idx]"
      />
      <el-text> 去{{ conf.mineName[0] }}:</el-text>
      &nbsp;&nbsp;
      <el-checkbox-group
          :disabled="
          !shark.rule.menghuang_enable ||
          !shark.rule.menghuang_teams[currentMenghuanSettingPage - 1].enable
        "
          v-model="shark.rule.menghuang_teams[currentMenghuanSettingPage - 1].mines"
      >
        <el-checkbox
            v-for="(item, idx) in conf.mines"
            :label="Number(item.toolId)"
            class="checkbox-zero-right"
        >
          {{ idx + 1 + '级' }}
        </el-checkbox>
      </el-checkbox-group>
    </el-form-item>

    <el-form-item label="工作时间至少(%):">
      <el-input-number
          v-model="shark.rule.menghuang_teams[currentMenghuanSettingPage - 1].work_percent_min"
          :disabled="
          !shark.rule.menghuang_enable ||
          !shark.rule.menghuang_teams[currentMenghuanSettingPage - 1].enable
        "
          :min="1"
          :max="100"
          :controls="false"
          style="width: 80px"
      />
    </el-form-item>
    <el-form-item
        label="最大等待时间(分钟):"
        v-if="shark.rule.menghuang_teams[currentMenghuanSettingPage - 1].mine_onwer != 0"
    >
      <el-input-number
          v-model="shark.rule.menghuang_teams[currentMenghuanSettingPage - 1].wait_time_max"
          :disabled="
          !shark.rule.menghuang_enable ||
          !shark.rule.menghuang_teams[currentMenghuanSettingPage - 1].enable
        "
          :min="1"
          :max="1440"
          :precision="0"
          :controls="false"
          style="width: 80px"
      />
    </el-form-item>

    <el-form-item label="保留矿工工作次数:">
      <el-input-number
          v-model="shark.rule.menghuang_teams[currentMenghuanSettingPage - 1].save_miner_work_count"
          :disabled="
          !shark.rule.menghuang_enable ||
          !shark.rule.menghuang_teams[currentMenghuanSettingPage - 1].enable
        "
          :min="0"
          :max="3"
          :precision="0"
          :controls="false"
          style="width: 80px"
      />
    </el-form-item>

    <el-form-item label="选项:">
      <el-checkbox
          :disabled="
          !shark.rule.menghuang_enable ||
          !shark.rule.menghuang_teams[currentMenghuanSettingPage - 1].enable
        "
          v-model="shark.rule.menghuang_teams[currentMenghuanSettingPage - 1].outside_on_no_chance"
          label="无法派遣就外派"
      />
      <el-checkbox
          :disabled="
          !shark.rule.menghuang_enable ||
          !shark.rule.menghuang_teams[currentMenghuanSettingPage - 1].enable
        "
          v-model="shark.rule.menghuang_teams[currentMenghuanSettingPage - 1].no_chance_on_activity"
          v-if="shark.rule.menghuang_teams[currentMenghuanSettingPage - 1].outside_on_no_chance"
          label="有经典活动也算无法派遣"
      />
      <el-checkbox
          :disabled="
          !shark.rule.menghuang_enable ||
          !shark.rule.menghuang_teams[currentMenghuanSettingPage - 1].enable
        "
          v-model="
          shark.rule.menghuang_teams[currentMenghuanSettingPage - 1].time_not_enough_is_no_chance
        "
          v-if="
          shark.rule.menghuang_teams[currentMenghuanSettingPage - 1].outside_on_no_chance &&
          shark.rule.menghuang_teams[currentMenghuanSettingPage - 1].mine_onwer != 0
        "
          label="时间不够外派也算无法派遣"
      />
      <el-checkbox
          v-if="shark.rule.menghuang_teams[currentMenghuanSettingPage - 1].mine_onwer != 0"
          :disabled="
          !shark.rule.menghuang_enable ||
          !shark.rule.menghuang_teams[currentMenghuanSettingPage - 1].enable
        "
          v-model="shark.rule.menghuang_teams[currentMenghuanSettingPage - 1].midway_add_hp"
          label="中途补血"
      />
      <el-checkbox
          v-if="
          shark.rule.menghuang_teams[currentMenghuanSettingPage - 1].mine_onwer != 0 &&
          shark.rule.menghuang_outside_balance_enable
        "
          :disabled="
          !shark.rule.menghuang_enable ||
          !shark.rule.menghuang_teams[currentMenghuanSettingPage - 1].enable
        "
          v-model="shark.rule.menghuang_teams[currentMenghuanSettingPage - 1].dispath_preferential"
          label="优先派遣"
      />
    </el-form-item>

    <el-button
        :disabled="!shark.rule.menghuang_enable"
        type="warning"
        plain
        style="margin: 3px"
        @click="handlerMenghuanLeftMoveClick"
    >
      左移
    </el-button>
    <el-button
        :disabled="!shark.rule.menghuang_enable"
        type="danger"
        plain
        style="margin: 3px"
        @click="handleDeleteMenghuanClick"
    >
      删除队伍
    </el-button>

    <el-button
        type="info"
        :disabled="!shark.rule.menghuang_enable"
        plain
        style="margin: 3px"
        @click="handleCreateMenghuanClick"
    >
      添加队伍
    </el-button>
    <el-button
        :disabled="!shark.rule.menghuang_enable"
        type="warning"
        plain
        style="margin: 3px"
        @click="handlerMenghuanRightMoveClick"
    >
      右移
    </el-button>
    <el-button
        :disabled="!shark.rule.menghuang_enable"
        type="success"
        style="margin: 3px"
        @click="handleMenghuanBatchSettingClick"
    >
      批量设置
    </el-button>
    <el-pagination
        background
        layout="prev, pager, next"
        :page-size="1"
        :pager-count="5"
        :page-count="shark.rule.menghuang_teams.length"
        v-model:current-page="currentMenghuanSettingPage"
        :disabled="!shark.rule.menghuang_enable"
    >
    </el-pagination>
  </el-form>

  <el-form v-if="viewName == '外派'">
    <el-form-item label="外派开关:">
      <el-switch v-model="shark.rule.outside_enable"/>
      <el-tooltip v-if="shark.rule.dynamic_homework_enable && shark.rule.dynamic_all_miners" placement="top">
        <template #content>
          动态留家所有空闲矿工已开启，外派设置可能不生效
        </template>
        <el-button circle>?</el-button>
      </el-tooltip>
    </el-form-item>

    <el-form-item label="禁用矿工:">
      <el-checkbox
          v-model="shark.rule.disable_on_no_activity"
          :disabled="!shark.rule.outside_enable"
          label="非收集活动期间才禁用"
      />

      <el-scrollbar max-height="200px" always>
        <el-select
            v-model="shark.rule.disable_miners"
            :disabled="!shark.rule.outside_enable"
            placeholder="请选择需要禁用的矿工"
            style="width: 250px"
            multiple
            filterable
        >
          <el-option
              v-for="item in minerList"
              :key="Number(item.id)"
              :label="`${item.name}(${item.id})`"
              :value="Number(item.id)"
          />
        </el-select>
      </el-scrollbar>
    </el-form-item>

    <el-form-item label="外出矿工:">
      <el-text type="danger">非留家非梦幻且没被禁用就是外出矿工!</el-text>
    </el-form-item>
    <el-form-item label="几点之后再外派:">
      <el-input-number
          v-model="shark.rule.outside_hours"
          :disabled="!shark.rule.outside_enable"
          :min="0"
          :max="23"
          :precision="0"
          :controls="false"
          style="width: 80px"
      />
    </el-form-item>

    <el-divider style="font-size: 12px; height: 2px; margin-top: 10px; margin-bottom: 10px">
      外派分页设置
    </el-divider>

    <el-card shadow="never" body-style="padding: 5px">
      <el-form-item label="挑选模式:">
        <el-radio-group
            v-model="shark.rule.outside_settings[currentOutsideSettingPage - 1].choose_model"
            :disabled="!shark.rule.outside_enable"
        >
          <el-radio-button :label="0">所有矿工</el-radio-button>
          <el-radio-button :label="1">星级选择</el-radio-button>
          <el-radio-button :label="2"> 指定矿工</el-radio-button>
        </el-radio-group>
        <el-tooltip placement="top">
          <template #content>
            从外出矿工中挑选矿工进行外派 <br/>
            所有矿工: 遍历优先级最低, 一般用于兜底设置 <br/>
            星级选择: 遍历优先级中等, 根据矿工星级外派 <br/>
            指定矿工: 遍历优先级最高, 指定哪些矿工去 <br/>
          </template>
          <el-button circle>?</el-button>
        </el-tooltip>
      </el-form-item>

      <el-form-item
          label="星级范围:"
          v-if="shark.rule.outside_settings[currentOutsideSettingPage - 1].choose_model == 1"
      >
        <el-input-number
            v-model="shark.rule.outside_settings[currentOutsideSettingPage - 1].miner_star_min"
            :disabled="!shark.rule.outside_enable"
            :min="1"
            :max="shark.rule.outside_settings[currentOutsideSettingPage - 1].miner_star_max"
            :precision="0"
            :controls="false"
            style="width: 80px"
        />
        <el-text>至:</el-text>
        <el-input-number
            v-model="shark.rule.outside_settings[currentOutsideSettingPage - 1].miner_star_max"
            :disabled="!shark.rule.outside_enable"
            :min="shark.rule.outside_settings[currentOutsideSettingPage - 1].miner_star_min"
            :max="5"
            :precision="0"
            :controls="false"
            style="width: 80px"
        />
      </el-form-item>

      <el-form-item
          label="选择矿工:"
          v-if="shark.rule.outside_settings[currentOutsideSettingPage - 1].choose_model == 2"
      >
        <el-scrollbar max-height="200px" always>
          <el-select
              :disabled="!shark.rule.outside_enable"
              v-model="shark.rule.outside_settings[currentOutsideSettingPage - 1].miner_ids"
              placeholder="请指定派遣的矿工"
              style="width: 250px"
              multiple
              filterable
          >
            <el-option
                v-for="item in minerList"
                :key="Number(item.id)"
                :label="`${item.name}(${item.id})`"
                :value="Number(item.id)"
            />
          </el-select>
        </el-scrollbar>
      </el-form-item>

      <el-form-item label="派遣模式:">
        <el-radio-group
            v-model="shark.rule.outside_settings[currentOutsideSettingPage - 1].dispatch_model"
            :disabled="!shark.rule.outside_enable"
        >
          <el-radio-button :label="0"> 指定范围</el-radio-button>
          <el-radio-button :label="1"> 指定QQ</el-radio-button>
        </el-radio-group>
        <el-tooltip placement="top">
          <template #content>
            指定范围: 指定矿山等级范围, 搜索符合范围的矿山进行挖矿. 优先寻找最高级矿洞,
            一定次数后未找到则将需求矿洞等级降低1级.<br/>
            指定QQ: 指定一组QQ, 只去这些QQ的矿山进行挖矿. 可以手动指定矿洞等级,
            如果没有满足的矿洞会一直等待
          </template>
          <el-button circle>?</el-button>
        </el-tooltip>
      </el-form-item>

      <el-form-item
          label="QQ列表:"
          v-if="shark.rule.outside_settings[currentOutsideSettingPage - 1].dispatch_model == 1"
      >
        <el-scrollbar max-height="200px" always>
          <el-select
              ref="outsideSelectRef"
              v-model="shark.rule.outside_settings[currentOutsideSettingPage - 1].qq_list"
              :disabled="!shark.rule.outside_enable"
              multiple
              allow-create
              default-first-option
              :reserve-keyword="false"
              placeholder="请输入对方QQ号"
              :filterable="outsideSelectFilterable"
              @change="onOutsideQQListChange"
              @focus="outsideClickSelect"
              style="width: 250px"
          >
          </el-select>
        </el-scrollbar>
      </el-form-item>
      <el-form-item
          label="暂时派遣不了就派其他矿工:"
          v-if="shark.rule.outside_settings[currentOutsideSettingPage - 1].dispatch_model == 1"
      >
        <el-switch
            :disabled="!shark.rule.outside_enable"
            v-model="shark.rule.outside_settings[currentOutsideSettingPage - 1].search_cd"
        />
      </el-form-item>
      <el-form-item
          label="最低矿山等级:"
          v-if="shark.rule.outside_settings[currentOutsideSettingPage - 1].dispatch_model == 0"
      >
        <el-select
            v-model="outsideLevelMinName"
            :disabled="!shark.rule.outside_enable"
            placeholder="请选择"
            style="width: 90px"
        >
          <el-option v-for="item in mineNameList" :key="item" :label="item" :value="item"/>
        </el-select>
        <el-select
            v-model="outsideLevelMinDisplayLevel"
            :disabled="!shark.rule.outside_enable"
            placeholder="请选择"
            style="width: 70px"
        >
          <el-option
              v-for="item in outsideLevelMinDisplayLevels"
              :key="item"
              :label="`${item}级`"
              :value="item"
          />
        </el-select>

        <el-text
        >lv:
          {{ shark.rule.outside_settings[currentOutsideSettingPage - 1].mine_level_min }}
        </el-text
        >
      </el-form-item>

      <el-form-item
          label="最高矿山等级:"
          v-if="shark.rule.outside_settings[currentOutsideSettingPage - 1].dispatch_model == 0"
      >
        <el-select
            v-model="outsideLevelMaxName"
            :disabled="!shark.rule.outside_enable"
            placeholder="请选择"
            style="width: 90px"
        >
          <el-option v-for="item in mineNameList" :key="item" :label="item" :value="item"/>
        </el-select>
        <el-select
            v-model="outsideLevelMaxDisplayLevel"
            :disabled="!shark.rule.outside_enable"
            placeholder="请选择"
            style="width: 70px"
        >
          <el-option
              v-for="item in outsideLevelMaxDisplayLevels"
              :key="item"
              :label="`${item}级`"
              :value="item"
          />
        </el-select>

        <el-text>
          lv:
          {{ shark.rule.outside_settings[currentOutsideSettingPage - 1].mine_level_max }}
        </el-text>
      </el-form-item>

      <el-form-item
          label="最大矿山等级下限:"
          v-if="shark.rule.outside_settings[currentOutsideSettingPage - 1].dispatch_model == 2"
      >
        <el-select
            v-model="outsideLevelMinName"
            :disabled="!shark.rule.outside_enable"
            placeholder="请选择"
            style="width: 90px"
        >
          <el-option v-for="item in mineNameList" :key="item" :label="item" :value="item"/>
        </el-select>
        <el-select
            v-model="outsideLevelMinDisplayLevel"
            :disabled="!shark.rule.outside_enable"
            placeholder="请选择"
            style="width: 70px"
        >
          <el-option
              v-for="item in outsideLevelMinDisplayLevels"
              :key="item"
              :label="`${item}级`"
              :value="item"
          />
        </el-select>

        <el-text>
          lv:
          {{ shark.rule.outside_settings[currentOutsideSettingPage - 1].mine_level_min }}
        </el-text>
      </el-form-item>

      <el-form-item label="矿洞等级范围:">
        <el-input-number
            v-model="shark.rule.outside_settings[currentOutsideSettingPage - 1].pit_level_min"
            :disabled="!shark.rule.outside_enable"
            :min="0"
            :max="shark.rule.outside_settings[currentOutsideSettingPage - 1].pit_level_max"
            :precision="0"
            :controls="false"
            style="width: 80px"
        />

        <el-text> 至:</el-text>

        <el-input-number
            v-model="shark.rule.outside_settings[currentOutsideSettingPage - 1].pit_level_max"
            :disabled="!shark.rule.outside_enable"
            :min="shark.rule.outside_settings[currentOutsideSettingPage - 1].pit_level_min"
            :max="3"
            :precision="0"
            :controls="false"
            style="width: 80px"
        />
      </el-form-item>

      <el-form-item
          label="查看模式:"
          v-if="
          shark.rule.outside_settings[currentOutsideSettingPage - 1].dispatch_model == 0 ||
          shark.rule.outside_settings[currentOutsideSettingPage - 1].dispatch_model == 2
        "
      >
        <el-radio-group
            v-model="shark.rule.outside_settings[currentOutsideSettingPage - 1].search_model"
            :disabled="!shark.rule.outside_enable"
        >
          <el-radio-button :label="0">查所有人</el-radio-button>
          <el-radio-button :label="1"> 只查好友</el-radio-button>
          <el-radio-button :label="2"> 只查他人</el-radio-button>
        </el-radio-group>
        <el-tooltip placement="top">
          <template #content>
            矿山搜索一般有8条数据, 4条好友4条陌生人<br/>
            好友少且等级低的优先选[只查他人]
          </template>
          <el-button circle>?</el-button>
        </el-tooltip>
      </el-form-item>

      <el-form-item label="安全卡使用:">
        <el-switch
            v-model="shark.rule.outside_settings[currentOutsideSettingPage - 1].use_safe_card"
            :disabled="!shark.rule.outside_enable"
        />
        <el-text> 保留:</el-text>
        <el-input-number
            v-model="shark.rule.outside_settings[currentOutsideSettingPage - 1].save_safe_card_count"
            :disabled="
            !shark.rule.outside_enable ||
            !shark.rule.outside_settings[currentOutsideSettingPage - 1].use_safe_card
          "
            :min="0"
            :precision="0"
            :controls="false"
            style="width: 80px"
        />
      </el-form-item>

      <el-button
          :disabled="!shark.rule.outside_enable"
          type="danger"
          plain
          @click="handleDeleteOutSideClick"
      >
        删除此分页
      </el-button>

      <el-button
          type="info"
          :disabled="!shark.rule.outside_enable"
          plain
          @click="handleCreateOutSideClick"
      >
        添加新分页
      </el-button>

      <el-tooltip placement="top">
        <template #content>
          外派设置可以配置多条, 多条同时生效. <br/>
          当一个矿工需要外派出去时:<br/>
          优先查找挑选模式为[指定矿工]中是否有包含该矿工的配置, 如果有则使用该配置,
          否则再查找挑选模式为[星级范围]内是否有包含改矿工星级的配置, 如果有则使用该配置,
          否则再查找挑选模式为[所有矿工]的配置是否存在, 如果有则使用该配置, 否则矿工不会工作!<br/>
        </template>
        <el-button circle>?</el-button>
      </el-tooltip>
      <el-pagination
          small
          background
          layout="prev, pager, next"
          :page-size="1"
          :pager-count="5"
          :page-count="shark.rule.outside_settings.length"
          v-model:current-page="currentOutsideSettingPage"
          :disabled="!shark.rule.outside_enable"
      >
      </el-pagination>
    </el-card>
  </el-form>

  <el-form v-if="viewName == '赶走'">
    <el-form-item label="赶走开关:">
      <el-switch v-model="shark.rule.pk_enable"/>
    </el-form-item>

    <el-form-item label="保留几次赶走次数:">
      <el-input-number
          v-model="shark.rule.pk_save_pk_count"
          :disabled="!shark.rule.pk_enable"
          :min="0"
          :max="3"
          :precision="0"
          :controls="false"
          style="width: 80px"
      />
    </el-form-item>

    <el-form-item label="挑选模式:">
      <el-radio-group :disabled="!shark.rule.pk_enable" v-model="shark.rule.pk_choose_model">
        <el-radio-button :label="1">最高职级</el-radio-button>
        <el-radio-button :label="2">非留最高</el-radio-button>
        <el-radio-button :label="3"> 指定矿工</el-radio-button>
      </el-radio-group>
      <el-tooltip placement="top">
        <template #content>
          最高职级: 所有矿工中最高职级的<br/>
          非留最高: 非留家矿工中最高职级的<br/>
          指定矿工: 自己指定几个矿工去pk<br/>
        </template>
        <el-button circle>?</el-button>
      </el-tooltip>
    </el-form-item>

    <el-form-item label="选择矿工:" v-if="shark.rule.pk_choose_model == 3">
      <el-scrollbar max-height="200px" always>
        <el-select
            :disabled="!shark.rule.pk_enable"
            v-model="shark.rule.pk_self_miners"
            placeholder="请选择用来pk的矿工"
            style="width: 250px"
            multiple
            filterable
        >
          <el-option
              v-for="item in minerList"
              :key="Number(item.id)"
              :label="`${item.name}(${item.id})`"
              :value="Number(item.id)"
          />
        </el-select>
      </el-scrollbar>
    </el-form-item>

    <el-form-item label="派遣模式:">
      <el-radio-group :disabled="!shark.rule.pk_enable" v-model="shark.rule.pk_dispatch_model">
        <el-radio-button :label="0">指定范围</el-radio-button>
        <el-radio-button :label="1">指定QQ</el-radio-button>
      </el-radio-group>
      <el-tooltip placement="top">
        <template #content>
          指定范围: 指定矿山等级范围, 搜索符合范围的矿山进行PK. 优先寻找最高级矿洞,
          一定次数后未找到则将需求矿洞等级降低1级.<br/>
          指定QQ: 指定一组QQ, 只去这些QQ的矿山进行PK. 可以手动指定矿洞等级,
          如果没有满足的矿洞会一直等待
        </template>
        <el-button circle>?</el-button>
      </el-tooltip>
    </el-form-item>

    <el-form-item label="QQ列表:" v-if="shark.rule.pk_dispatch_model == 1">
      <el-scrollbar max-height="200px" always>
        <el-select
            ref="pkSelectRef"
            v-model="shark.rule.pk_qq_list"
            :disabled="!shark.rule.pk_enable"
            multiple
            allow-create
            default-first-option
            :reserve-keyword="false"
            placeholder="请输入PK矿山主人的QQ号"
            :filterable="pkSelectFilterable"
            @change="onPkQQListChange"
            @focus="pkClickSelect"
            style="width: 250px"
        >
        </el-select>
      </el-scrollbar>
    </el-form-item>

    <el-form-item label="最低矿山等级:" v-if="shark.rule.pk_dispatch_model == 0">
      <el-select
          v-model="pkLevelMinName"
          :disabled="!shark.rule.pk_enable"
          placeholder="请选择"
          style="width: 90px"
      >
        <el-option v-for="item in mineNameList" :key="item" :label="item" :value="item"/>
      </el-select>
      <el-select
          v-model="pkLevelMinDisplayLevel"
          :disabled="!shark.rule.pk_enable"
          placeholder="请选择"
          style="width: 70px"
      >
        <el-option
            v-for="item in pkLevelMinDisplayLevels"
            :key="item"
            :label="`${item}级`"
            :value="item"
        />
      </el-select>

      <span style="font-size: 12px">
        lv:
        {{ shark.rule.pk_mine_level_min }}
      </span>
    </el-form-item>

    <el-form-item label="最高矿山等级:" v-if="shark.rule.pk_dispatch_model == 0">
      <el-select
          v-model="pkLevelMaxName"
          :disabled="!shark.rule.pk_enable"
          placeholder="请选择"
          style="width: 90px"
      >
        <el-option v-for="item in mineNameList" :key="item" :label="item" :value="item"/>
      </el-select>
      <el-select
          v-model="pkLevelMaxDisplayLevel"
          :disabled="!shark.rule.pk_enable"
          placeholder="请选择"
          style="width: 70px"
      >
        <el-option
            v-for="item in pkLevelMaxDisplayLevels"
            :key="item"
            :label="`${item}级`"
            :value="item"
        />
      </el-select>
      <span style="font-size: 12px">
        lv:
        {{ shark.rule.pk_mine_level_max }}
      </span>
    </el-form-item>

    <el-form-item label="最大矿山等级下限:" v-if="shark.rule.pk_dispatch_model == 2">
      <el-select
          v-model="pkLevelMinName"
          :disabled="!shark.rule.pk_enable"
          placeholder="请选择"
          style="width: 90px"
      >
        <el-option v-for="item in mineNameList" :key="item" :label="item" :value="item"/>
      </el-select>
      <el-select
          v-model="pkLevelMinDisplayLevel"
          :disabled="!shark.rule.pk_enable"
          placeholder="请选择"
          style="width: 70px"
      >
        <el-option
            v-for="item in pkLevelMinDisplayLevels"
            :key="item"
            :label="`${item}级`"
            :value="item"
        />
      </el-select>
      <span style="font-size: 12px">
        lv:
        {{ shark.rule.pk_mine_level_min }}
      </span>
    </el-form-item>

    <el-form-item label="矿洞等级范围:">
      <el-input-number
          v-model="shark.rule.pk_pit_level_min"
          :disabled="!shark.rule.pk_enable"
          :min="0"
          :max="shark.rule.pk_pit_level_max"
          :precision="0"
          :controls="false"
          style="width: 80px"
      />

      <span style="font-size: 12px"> 至: </span>

      <el-input-number
          v-model="shark.rule.pk_pit_level_max"
          :disabled="!shark.rule.pk_enable"
          :min="shark.rule.pk_pit_level_min"
          :max="3"
          :precision="0"
          :controls="false"
          style="width: 80px"
      />
    </el-form-item>

    <el-form-item
        label="查看模式:"
        v-if="shark.rule.pk_dispatch_model == 0 || shark.rule.pk_dispatch_model == 2"
    >
      <el-radio-group :disabled="!shark.rule.pk_enable" v-model="shark.rule.pk_search_model">
        <el-radio-button :label="0">查所有人</el-radio-button>
        <el-radio-button :label="1"> 只查好友</el-radio-button>
        <el-radio-button :label="2"> 只查他人</el-radio-button>
      </el-radio-group>
      <el-tooltip placement="top">
        <template #content>
          矿山搜索一般有8条数据, 4条好友4条陌生人<br/>
          好友少且等级低的优先选[只查他人]
        </template>
        <el-button circle>?</el-button>
      </el-tooltip>
    </el-form-item>

    <el-form-item label="几点之后再PK:">
      <el-input-number
          v-model="shark.rule.pk_outside_hours"
          :disabled="!shark.rule.pk_enable"
          :min="0"
          :max="23"
          :precision="0"
          :controls="false"
          style="width: 80px"
      />
    </el-form-item>

    <el-form-item label="矿工工作完了再PK:">
      <el-switch :disabled="!shark.rule.pk_enable" v-model="shark.rule.pk_on_work_over"/>
    </el-form-item>

    <el-form-item label="胜率:">
      <el-form-item label="胜率至少:">
        <el-input-number
            v-model="shark.rule.pk_win_rate_min"
            :disabled="!shark.rule.pk_enable"
            :min="0"
            :max="100"
            :controls="false"
            style="width: 80px"
        />
      </el-form-item>
      <div style="width: 100%"></div>
      <el-checkbox :disabled="!shark.rule.pk_enable" v-model="shark.rule.pk_use_tool">
        使用勇气瓶
        <el-tooltip placement="top">
          <template #content> 一定次数后未找到满足胜率设置的pk对象, 则使用勇气瓶</template>
          <el-button circle>?</el-button>
        </el-tooltip>
      </el-checkbox>
      <el-form-item label="几次搜索后才使用:">
        <el-input-number
            v-model="shark.rule.pk_after_counter_use_tool"
            :disabled="!shark.rule.pk_enable"
            :min="0"
            :precision="0"
            :controls="false"
            style="width: 80px"
        />
      </el-form-item>
      <el-checkbox :disabled="!shark.rule.pk_enable" v-model="shark.rule.pk_must_win_once">
        至少PK胜利一次(任务)
        <el-tooltip placement="top">
          <template #content>
            当胜率配置小于100时, 如果前几次没有胜利, 最后一次胜率100才PK
          </template>
          <el-button circle>?</el-button>
        </el-tooltip>
      </el-checkbox>
    </el-form-item>

    <el-form-item label="安全卡使用:">
      <el-switch :disabled="!shark.rule.pk_enable" v-model="shark.rule.pk_use_safe_card"/>
      <span style="font-size: 12px; padding-left: 1em"> 保留: </span>
      <el-input-number
          :disabled="!shark.rule.pk_enable || !shark.rule.pk_use_safe_card"
          v-model="shark.rule.pk_save_safe_card_count"
          :min="0"
          :precision="0"
          :controls="false"
          style="width: 80px"
      />
    </el-form-item>

    <el-form-item label="PK特定矿工:">
      <el-switch :disabled="!shark.rule.pk_enable" v-model="shark.rule.pk_fixed_miner"/>
      <el-scrollbar max-height="200px" always>
        <el-select
            v-model="shark.rule.pk_other_miners"
            :disabled="!shark.rule.pk_enable || !shark.rule.pk_fixed_miner"
            placeholder="请指定被PK矿工"
            style="width: 250px"
            multiple
            filterable
        >
          <el-option
              v-for="item in minerList"
              :key="Number(item.id)"
              :label="`${item.name}(${item.id})`"
              :value="Number(item.id)"
          />
        </el-select>
      </el-scrollbar>
    </el-form-item>

    <el-form-item label="PK特定携带:">
      <el-switch :disabled="!shark.rule.pk_enable" v-model="shark.rule.pk_fixed_item_type"/>

      <el-scrollbar max-height="200px" always>
        <el-select
            v-model="shark.rule.pk_other_item_types"
            :disabled="!shark.rule.pk_enable || !shark.rule.pk_fixed_item_type"
            placeholder="请指定产出类型"
            style="width: 250px"
            multiple
        >
          <el-option
              v-for="item in mineOutputItemList"
              :key="Number(item.id)"
              :label="item.name"
              :value="Number(item.id)"
          />
        </el-select>
      </el-scrollbar>
    </el-form-item>
  </el-form>

  <el-form v-if="viewName == '支援位技能'">
    <el-form-item label="支援位技能开关:">
      <el-switch v-model="shark.rule.zywjn_enable"/>
      <el-tooltip placement="top">
        <template #content>
          优先>0的项目才会升级. 升级会按优先级从高到底进行升级, 高优先级未升级到目标值不会继续往下升级.
        </template>
        <el-button circle>?</el-button>
      </el-tooltip>
    </el-form-item>

    <el-form-item label="保留羁绊水晶:">
      <el-input-number
          :disabled="!shark.rule.zywjn_enable"
          v-model="shark.rule.zywjn_least_shuijing"
          style="width: 80px"
          :min="0"
          :precision="0"
          :controls="false"
      />
    </el-form-item>

    <el-form-item label="保留宝石:">
      <el-input-number
          :disabled="!shark.rule.zywjn_enable"
          v-model="shark.rule.zywjn_least_baoshi"
          style="width: 80px"
          :min="0"
          :precision="0"
          :controls="false"
      />
    </el-form-item>

    <el-form-item label="保留财宝币:">
      <el-input-number
          :disabled="!shark.rule.zywjn_enable"
          v-model="shark.rule.zywjn_least_caibao"
          style="width: 80px"
          :min="0"
          :precision="0"
          :controls="false"
      />
    </el-form-item>

    <el-divider style="font-size: 12px; height: 2px; margin-top: 10px; margin-bottom: 10px"></el-divider>

    <el-form-item :label="(index+1)+'号支援位：'" v-for="(item, index) in shark.rule.zywjn_upgrade_config">
      <div v-for="config in item" style="width: 100%">
        <el-text>{{ zywJnConfig.find(c=>c.index === config.id)?.target }} 升至</el-text>
        <el-input-number
            :disabled="!shark.rule.zywjn_enable || !config.weight"
            v-model="config.level"
            style="width: 50px"
            :min="0"
            :max="5"
            :precision="0"
            :controls="false"
        />
        <el-text>级, 优先</el-text>
        <el-input-number
            :disabled="!shark.rule.zywjn_enable"
            v-model="config.weight"
            style="width: 50px"
            :min="0"
            :precision="0"
            :controls="false"
        />
      </div>
    </el-form-item>

  </el-form>
</template>
<style>
.el-form-item {
  margin-bottom: 8px; /* 默认间距宽了 调窄一点 */
}

.checkbox-zero-right {
  padding: 0px;
  margin-left: 0px;
  margin-top: 0px;
  margin-bottom: 0px;
  margin-right: 0px;
}
</style>
