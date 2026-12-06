<script setup>
import { ref, inject, onMounted, computed, reactive, watch } from 'vue';
const shark = inject('shark');

const versionCode = 191;
const money_coupon_options = ref([]);

const landTools = ref([]);
const leafTools = ref([]);

onMounted(async () => {
  ensureJieqiWeekRules();
  ensureFriendFarmRules();
  parsePlantRules();
  parseVipPlantRules();
  parseFertilizeRules();
  parseVipFertilizeRules();
  let exchangeXml = await shark.invoke(
    '@getXmlConfigElement',
    'config_other',
    'data',
    'coupon_money_change'
  );
  money_coupon_options.value = JSON.parse(exchangeXml.elements[0].cdata).coupon_money_change.map(
    a => { return { label: a.money + '->' + a.desc, value: '' + a.id + ',' + a.money + ',' + a.coupon }; }
  );
  money_coupon_options.value.unshift({ label: '关', value: '' });
  exchangeXml = null;

  try {
    const vipPlants = await shark.invoke(
      '@getXmlConfigElement', 'config_other', 'data', 'vip_plants'
    );
    const vipPlantsConfig = JSON.parse(vipPlants.elements[0].cdata);
    landTools.value = vipPlantsConfig.vip_plants.tools.filter((t) => t.type === 121);
    leafTools.value = vipPlantsConfig.vip_plants.tools.filter(
      (t) => t.type === 124 || t.type === 126
    );
  } catch(e) { /* garden tools may not be available */ }

  // Fetch crop configs for seed selector
  try {
    allCrops.value = await shark.invoke('@getCropConfigs') || [];
  } catch (e) {
    allCrops.value = [];
  }
});

const activeModule = ref('farm');
const activePlantRuleTab = ref('farm');
const activeFertilizeRuleTab = ref('farm');


// Collapsible sections for farm module
const sections = reactive({
  farmDaily: true, farmSeed: false, farmMaintain: false, farmHarvest: false,
  farmPlant: false, farmFertilize: false,
  jieqiBasic: true, jieqiWeek: false, jieqiSteal: false, jieqiShop: false, jieqiSkill: false,
});
function toggleSection(key) { sections[key] = !sections[key]; }
function toggleAllSections(expand) {
  const keys = Object.keys(sections);
  keys.forEach(k => { sections[k] = expand; });
}
const friendFarmScanModeOptions = [
  { label: '指定好友', value: 'priority' },
  { label: '可操作好友', value: 'operable' },
  { label: '全量好友', value: 'all' },
];

const showFriendFarmPriorityInput = computed(() =>
  Array.isArray(shark.rule.friend_farm_scan_modes) &&
  shark.rule.friend_farm_scan_modes.includes('priority')
);

const filteredFriendFarmScanModes = computed(() =>
  friendFarmScanModeOptions.filter(o => o.value !== 'all' || shark.rule.friend_farm_show_all)
);

const reclaim_upgrade_land_options = [
  { label: '开新地', value: 99 },
  { label: '升红', value: 1 },
  { label: '升黑', value: 2 },
  { label: '升金', value: 4 },
  { label: '升紫晶', value: 8 },
  { label: '升蓝晶', value: 16 },
  { label: '升黑晶', value: 32 },
];

const jieqiWeekTab = ref('week1');

const jieqiWeekHelp = ref(false);
const jieqiStealHelp = ref(false);
const weekCopyBarExpanded = ref(false);
const showJieqiOrderInput = ref(false);

// 自定义确认弹窗
var confirmDialogVisible = ref(false);
var confirmDialogTitle = ref('');
var confirmDialogMessage = ref('');
var confirmDialogResolve = null;
function showConfirmDialog(title, message) {
  return new Promise(function(resolve) {
    confirmDialogTitle.value = title;
    confirmDialogMessage.value = message;
    confirmDialogResolve = resolve;
    confirmDialogVisible.value = true;
  });
}
function onConfirmDialogOk() { confirmDialogVisible.value = false; if (confirmDialogResolve) confirmDialogResolve(true); }
function onConfirmDialogCancel() { confirmDialogVisible.value = false; if (confirmDialogResolve) confirmDialogResolve(false); }

// 周配置可视化规则编辑
const specialOrderRules = ref([]);
const normalOrderRules = ref([]);
const orderLimitRules = ref([]);
const abandonTimeRules = ref([]);
const editingRuleType = ref('');
const editingDialogRuleIndex = ref(-1);
const ruleDialogVisible = ref(false);
const ruleFormDays = ref([1,2,3,4,5,6,7]);
const ruleFormTypes = ref([1,2,3]);
const ruleFormConditions = reactive({ sunshine: undefined, lastDigit: undefined, amount: undefined });
const ruleFormLimit = ref(5);
const ruleFormHour = ref(20);

const tool_exchange_options = [
  { label: '节气点x100(价80,限9)', value: 1 },
  { label: '节气点x500(价450,限9)', value: 2 },
  { label: '节气点x2000(价1900,限9)', value: 3 },
  { label: '节气点x10000(价10000,限9)', value: 4 },
  { label: '极速有机化肥x5(价1200,限9)', value: 5 },
  { label: '飞速有机化肥x5(价1800,限9)', value: 6 },
  { label: '黄金手套x1(价2000,限9)', value: 7 },
  { label: '三色精华x50(价1500,限9)', value: 8 },
  { label: '七彩精华x50(价2500,限9)', value: 9 },
  { label: '深海红晶石x10(价600,限9)', value: 10 },
  { label: '深海蓝晶石x10(价1000,限9)', value: 11 },
  { label: '深海绿晶石x10(价1400,限9)', value: 12 },
  { label: '深海黄晶石x10(价2000,限9)', value: 13 },
  { label: '白色营养液x50(价1000,限9)', value: 14 },
  { label: '红色营养液x50(价500,限9)', value: 15 },
  { label: '黄色营养液x50(价1500,限9)', value: 16 },
];

const glove_use_plan_options = [
  { label: '周一', value: 1 },
  { label: '周二', value: 2 },
  { label: '周三', value: 3 },
  { label: '周四', value: 4 },
  { label: '周五', value: 5 },
  { label: '周六', value: 6 },
  { label: '周日', value: 7 },
];

const allCrops = ref([]);
const seedSelectorVisible = ref(false);
const editingRuleIndex = ref(-1);
const landStart = ref(1);
const landEnd = ref(24);
const selectedSeeds = ref([]);
const seedSearchText = ref('');
const seedFilterCategory = ref('category');
const parsedPlantRules = ref([]);
const parsedVipPlantRules = ref([]);
const parsedFertilizeRules = ref([]);
const parsedVipFertilizeRules = ref([]);
const vipEditing = ref(false);

// Seed category definitions
const seedCategories = [
  { key: '#1', label: '时光种子' },
  { key: '#2', label: '本期节气' },
  { key: '#3', label: '美食材料' },
  { key: '#4', label: '加工坊' },
  { key: '#5', label: '运输机' },
  { key: '#6', label: '本期高级种子' },
  { key: '#8', label: '未点亮' },
];

const fertilizerOptions = [
  { label: '普通化肥1h (1)', value: 1 },
  { label: '高速化肥2.5h (2)', value: 2 },
  { label: '极速化肥5.5h (3)', value: 3 },
  { label: '飞速化肥8h (7)', value: 7 },
  { label: '普通有机化肥1h (30)', value: 30 },
  { label: '高速有机化肥2.5h (31)', value: 31 },
  { label: '极速有机化肥5.5h (32)', value: 32 },
  { label: '飞速有机化肥8h (33)', value: 33 },
  { label: '高速点券化肥2.5h (36)', value: 36 },
  { label: '极速点券化肥5.5h (37)', value: 37 },
  { label: '飞速点券化肥8h (38)', value: 38 },
];

function createEmptyStealList() {
  return { seed1: 0, seed2: 0, seed3: 0, seed4: 0 };
}

function ensureWeekRule(w) {
  if (!shark.rule.weekset) shark.rule.weekset = {};
  const key = 'week' + w;
  if (!shark.rule.weekset[key]) {
    shark.rule.weekset[key] = {
      score_limit: 0,
      special_order: '',
      normal_order: '',
      order_submit_limit: '',
      order_abandon_when: '',
      steal_way: 1,
      steal_list: createEmptyStealList(),
    };
  }
  if (shark.rule.weekset[key].steal_way === undefined || shark.rule.weekset[key].steal_way === null || shark.rule.weekset[key].steal_way === '') {
    shark.rule.weekset[key].steal_way = shark.rule.steal_way || 1;
  }
  ensureWeekStealList(w);
  return shark.rule.weekset[key];
}

function ensureWeekStealList(w) {
  const key = 'week' + w;
  if (!shark.rule.weekset) shark.rule.weekset = {};
  if (!shark.rule.weekset[key]) shark.rule.weekset[key] = {};
  if (!shark.rule.weekset[key].steal_list || typeof shark.rule.weekset[key].steal_list !== 'object') {
    shark.rule.weekset[key].steal_list = createEmptyStealList();
  }
  for (const seedKey of ['seed1', 'seed2', 'seed3', 'seed4']) {
    if (shark.rule.weekset[key].steal_list[seedKey] === undefined || shark.rule.weekset[key].steal_list[seedKey] === null) {
      shark.rule.weekset[key].steal_list[seedKey] = 0;
    }
  }
  return shark.rule.weekset[key].steal_list;
}

function ensureJieqiWeekRules() {
  for (let w = 1; w <= 4; w++) {
    ensureWeekRule(w);
  }
}

// ===== 节气系统规则配置工具函数（纯数据转换） =====
function isConsecutive(arr) {
  if (arr.length <= 1) return false;
  var sorted = [...arr].sort(function(a, b) { return a - b; });
  for (var i = 1; i < sorted.length; i++) {
    if (sorted[i] !== sorted[i - 1] + 1) return false;
  }
  return true;
}

function parseSpecialOrderConfig(config) {
  if (!config) return [];
  try {
    return config.split('|').map(function(part) {
      var parts = part.split('=');
      var days = parts[0];
      var types = parts[1];
      var dayList = days.includes('-')
        ? (function() { var s = days.split('-').map(Number); return Array.from({length: s[1] - s[0] + 1}, function(_, i) { return s[0] + i; }); })()
        : days.split(',').map(Number);
      return { days: dayList, types: types.split(',').map(Number) };
    });
  } catch (e) {
    return [];
  }
}

function generateSpecialOrderConfig(rules) {
  if (!rules || rules.length === 0) return '';
  return rules.map(function(rule) {
    var daysStr = rule.days.length > 1 && isConsecutive(rule.days)
      ? rule.days[0] + '-' + rule.days[rule.days.length - 1]
      : rule.days.join(',');
    return daysStr + '=' + rule.types.join(',');
  }).join('|');
}

function parseNormalOrderConfig(config) {
  if (!config) return [];
  try {
    return config.split('|').map(function(part) {
      var parts = part.split('=');
      var days = parts[0];
      var conditions = parts[1];
      var dayList = days.includes('-')
        ? (function() { var s = days.split('-').map(Number); return Array.from({length: s[1] - s[0] + 1}, function(_, i) { return s[0] + i; }); })()
        : days.split(',').map(Number);
      var conds = {};
      conditions.split(',').forEach(function(c) {
        if (c.startsWith('光:')) conds.sunshine = Number(c.slice(2));
        else if (c.startsWith('分:')) conds.lastDigit = Number(c.slice(2));
        else if (c.startsWith('量:')) conds.amount = Number(c.slice(2));
      });
      return { days: dayList, conditions: conds };
    });
  } catch (e) {
    return [];
  }
}

function generateNormalOrderConfig(rules) {
  if (!rules || rules.length === 0) return '';
  return rules.map(function(rule) {
    var daysStr = rule.days.length > 1 && isConsecutive(rule.days)
      ? rule.days[0] + '-' + rule.days[rule.days.length - 1]
      : rule.days.join(',');
    var condArr = [];
    if (rule.conditions.sunshine !== undefined) condArr.push('光:' + rule.conditions.sunshine);
    if (rule.conditions.lastDigit !== undefined) condArr.push('分:' + rule.conditions.lastDigit);
    if (rule.conditions.amount !== undefined) condArr.push('量:' + rule.conditions.amount);
    return daysStr + '=' + condArr.join(',');
  }).join('|');
}

function parseOrderLimitConfig(config) {
  if (!config) return [];
  try {
    return config.split('|').map(function(part) {
      var parts = part.split('=');
      var days = parts[0];
      var limit = Number(parts[1]);
      var dayList = days.includes('-')
        ? (function() { var s = days.split('-').map(Number); return Array.from({length: s[1] - s[0] + 1}, function(_, i) { return s[0] + i; }); })()
        : days.split(',').map(Number);
      return { days: dayList, limit: limit };
    });
  } catch (e) {
    return [];
  }
}

function generateOrderLimitConfig(rules) {
  if (!rules || rules.length === 0) return '';
  return rules.map(function(rule) {
    var daysStr = rule.days.length > 1 && isConsecutive(rule.days)
      ? rule.days[0] + '-' + rule.days[rule.days.length - 1]
      : rule.days.join(',');
    return daysStr + '=' + rule.limit;
  }).join('|');
}

function parseAbandonTimeConfig(config) {
  if (!config) return [];
  try {
    return config.split('|').map(function(part) {
      var parts = part.split('=');
      var days = parts[0];
      var hour = Number(parts[1]);
      var dayList = days.includes('-')
        ? (function() { var s = days.split('-').map(Number); return Array.from({length: s[1] - s[0] + 1}, function(_, i) { return s[0] + i; }); })()
        : days.split(',').map(Number);
      return { days: dayList, hour: hour };
    });
  } catch (e) {
    return [];
  }
}

function generateAbandonTimeConfig(rules) {
  if (!rules || rules.length === 0) return '';
  return rules.map(function(rule) {
    var daysStr = rule.days.length > 1 && isConsecutive(rule.days)
      ? rule.days[0] + '-' + rule.days[rule.days.length - 1]
      : rule.days.join(',');
    return daysStr + '=' + rule.hour;
  }).join('|');
}

function formatDaysRange(days) {
  if (!days || days.length === 0) return '';
  var sorted = [...days].sort(function(a, b) { return a - b; });
  if (isConsecutive(sorted)) {
    return sorted[0] + '-' + sorted[sorted.length - 1];
  }
  return sorted.join(',');
}

var weekDayNames = { 1: '周一', 2: '周二', 3: '周三', 4: '周四', 5: '周五', 6: '周六', 7: '周日' };
function dayName(d) { return weekDayNames[d] || ''; }

var typeMap = { 1: '金币', 2: '点券', 3: '节气点' };
function typeName(t) { return typeMap[t] || '类型' + t; }

function hl(s) { return '<span style="color:#409eff;font-weight:500">' + s + '</span>'; }

function explainSpecialOrder(config) {
  if (!config) return '';
  try {
    var parts = config.split('|').map(function(part) {
      var p = part.split('=');
      var days = p[0];
      var types = p[1];
      var dayRange = days.includes('-')
        ? days.split('-').map(function(d) { return weekDayNames[d]; }).join('至')
        : days.split(',').map(function(d) { return weekDayNames[d]; }).join('、');
      var typeList = types.split(',').map(function(t) { return (typeMap[t] || '类型' + t) + '类型'; }).join('、');
      return hl(dayRange) + '提交' + typeList;
    });
    return '✓ ' + parts.join('；');
  } catch (e) {
    return '⚠ 配置格式错误';
  }
}

function explainNormalOrder(config) {
  if (!config) return '';
  try {
    var parts = config.split('|').map(function(part) {
      var p = part.split('=');
      var days = p[0];
      var conditions = p[1];
      var dayRange = days.includes('-')
        ? days.split('-').map(function(d) { return weekDayNames[d]; }).join('至')
        : days.split(',').map(function(d) { return weekDayNames[d]; }).join('、');
      var condList = conditions.split(',').map(function(c) {
        if (c.startsWith('光:')) return '阳光系数≥' + c.slice(2);
        if (c.startsWith('分:')) return '果实末位≤' + c.slice(2);
        if (c.startsWith('量:')) return '果实需求量≥' + c.slice(2);
        return c;
      }).join(' 且 ');
      return hl(dayRange) + '提交满足 ' + condList + ' 的订单';
    });
    return '✓ ' + parts.join('；');
  } catch (e) {
    return '⚠ 配置格式错误';
  }
}

function explainOrderLimit(config) {
  if (!config) return '';
  try {
    var parts = config.split('|').map(function(part) {
      var p = part.split('=');
      var days = p[0];
      var limit = p[1];
      if (days.includes('-')) {
        var s = days.split('-');
        return hl(weekDayNames[s[0]]) + '至' + hl(weekDayNames[s[1]]) + '每天最多提交' + limit + '单';
      } else if (days.includes(',')) {
        var dayList = days.split(',').map(function(d) { return weekDayNames[d]; }).join('、');
        return hl(dayList) + '每天最多提交' + limit + '单';
      } else {
        return hl(weekDayNames[days]) + '最多提交' + limit + '单';
      }
    });
    return '✓ ' + parts.join('；');
  } catch (e) {
    return '⚠ 配置格式错误';
  }
}

function explainAbandonTime(config) {
  if (!config) return '';
  try {
    var parts = config.split('|').map(function(part) {
      var p = part.split('=');
      var days = p[0];
      var hour = p[1];
      if (days.includes('-')) {
        var s = days.split('-');
        return hl(weekDayNames[s[0]]) + '至' + hl(weekDayNames[s[1]]) + ' ' + hour + '点后放弃果实不足的订单';
      } else if (days.includes(',')) {
        var dayList = days.split(',').map(function(d) { return weekDayNames[d]; }).join('、');
        return hl(dayList) + ' ' + hour + '点后放弃果实不足的订单';
      } else {
        return hl(weekDayNames[days]) + ' ' + hour + '点后放弃果实不足的订单';
      }
    });
    return '✓ ' + parts.join('；');
  } catch (e) {
    return '⚠ 配置格式错误';
  }
}

function syncRulesFromConfig() {
  if (!shark.rule || !shark.rule.weekset) {
    specialOrderRules.value = [];
    normalOrderRules.value = [];
    orderLimitRules.value = [];
    abandonTimeRules.value = [];
    return;
  }
  var week = shark.rule.weekset[jieqiWeekTab.value];
  if (!week) {
    specialOrderRules.value = [];
    normalOrderRules.value = [];
    orderLimitRules.value = [];
    abandonTimeRules.value = [];
    return;
  }
  specialOrderRules.value = parseSpecialOrderConfig(week.special_order);
  normalOrderRules.value = parseNormalOrderConfig(week.normal_order);
  orderLimitRules.value = parseOrderLimitConfig(week.order_submit_limit);
  abandonTimeRules.value = parseAbandonTimeConfig(week.order_abandon_when);
}

function syncConfigFromRules() {
  var week = shark.rule.weekset[jieqiWeekTab.value];
  if (!week) return;
  week.special_order = generateSpecialOrderConfig(specialOrderRules.value);
  week.normal_order = generateNormalOrderConfig(normalOrderRules.value);
  week.order_submit_limit = generateOrderLimitConfig(orderLimitRules.value);
  week.order_abandon_when = generateAbandonTimeConfig(abandonTimeRules.value);
}

function openRuleDialog(type, idx) {
  editingRuleType.value = type;
  editingDialogRuleIndex.value = idx;
  if (type === 'special') {
    var rule = idx >= 0 ? specialOrderRules.value[idx] : null;
    ruleFormDays.value = rule ? [...rule.days] : [1,2,3,4,5,6,7];
    ruleFormTypes.value = rule ? [...rule.types] : [1,2,3];
  } else if (type === 'normal') {
    var rule2 = idx >= 0 ? normalOrderRules.value[idx] : null;
    ruleFormDays.value = rule2 ? [...rule2.days] : [1,2,3,4,5,6,7];
    ruleFormConditions.sunshine = rule2 && rule2.conditions ? rule2.conditions.sunshine : undefined;
    ruleFormConditions.lastDigit = rule2 && rule2.conditions ? rule2.conditions.lastDigit : undefined;
    ruleFormConditions.amount = rule2 && rule2.conditions ? rule2.conditions.amount : undefined;
  } else if (type === 'limit') {
    var rule3 = idx >= 0 ? orderLimitRules.value[idx] : null;
    ruleFormDays.value = rule3 ? [...rule3.days] : [1,2,3,4,5,6,7];
    ruleFormLimit.value = rule3 ? rule3.limit : 5;
  } else if (type === 'abandon') {
    var rule4 = idx >= 0 ? abandonTimeRules.value[idx] : null;
    ruleFormDays.value = rule4 ? [...rule4.days] : [1,2,3,4,5,6,7];
    ruleFormHour.value = rule4 ? rule4.hour : 20;
  }
  ruleDialogVisible.value = true;
}

function saveRule() {
  var days = [...ruleFormDays.value].sort(function(a, b) { return a - b; });
  if (days.length === 0) { shark.elmessage && shark.elmessage('warning', '请至少选择一天'); return; }
  if (editingRuleType.value === 'special') {
    var types = [...ruleFormTypes.value];
    if (types.length === 0) { shark.elmessage && shark.elmessage('warning', '请至少选择一种订单类型'); return; }
    var newRule = { days: days, types: types };
    if (editingDialogRuleIndex.value >= 0) { specialOrderRules.value[editingDialogRuleIndex.value] = newRule; }
    else { specialOrderRules.value.push(newRule); }
  } else if (editingRuleType.value === 'normal') {
    var conds = {};
    if (ruleFormConditions.sunshine !== undefined && ruleFormConditions.sunshine !== null && ruleFormConditions.sunshine !== '') conds.sunshine = Number(ruleFormConditions.sunshine);
    if (ruleFormConditions.lastDigit !== undefined && ruleFormConditions.lastDigit !== null && ruleFormConditions.lastDigit !== '') conds.lastDigit = Number(ruleFormConditions.lastDigit);
    if (ruleFormConditions.amount !== undefined && ruleFormConditions.amount !== null && ruleFormConditions.amount !== '') conds.amount = Number(ruleFormConditions.amount);
    if (Object.keys(conds).length === 0) { shark.elmessage && shark.elmessage('warning', '请至少设置一个提交条件'); return; }
    var newRule2 = { days: days, conditions: conds };
    if (editingDialogRuleIndex.value >= 0) { normalOrderRules.value[editingDialogRuleIndex.value] = newRule2; }
    else { normalOrderRules.value.push(newRule2); }
  } else if (editingRuleType.value === 'limit') {
    if (!ruleFormLimit.value || ruleFormLimit.value < 1) { shark.elmessage && shark.elmessage('warning', '请设置大于0的数量上限'); return; }
    var newRule3 = { days: days, limit: ruleFormLimit.value };
    if (editingDialogRuleIndex.value >= 0) { orderLimitRules.value[editingDialogRuleIndex.value] = newRule3; }
    else { orderLimitRules.value.push(newRule3); }
  } else if (editingRuleType.value === 'abandon') {
    if (ruleFormHour.value === undefined || ruleFormHour.value === null || ruleFormHour.value < 0 || ruleFormHour.value > 23) { shark.elmessage && shark.elmessage('warning', '请设置0-23之间的整点时间'); return; }
    var newRule4 = { days: days, hour: ruleFormHour.value };
    if (editingDialogRuleIndex.value >= 0) { abandonTimeRules.value[editingDialogRuleIndex.value] = newRule4; }
    else { abandonTimeRules.value.push(newRule4); }
  }
  syncConfigFromRules();
  ruleDialogVisible.value = false;
}

function deleteRule(type, idx) {
  if (type === 'special') specialOrderRules.value.splice(idx, 1);
  else if (type === 'normal') normalOrderRules.value.splice(idx, 1);
  else if (type === 'limit') orderLimitRules.value.splice(idx, 1);
  else if (type === 'abandon') abandonTimeRules.value.splice(idx, 1);
  syncConfigFromRules();
}

function copyWeekConfig(fromWeek, toWeek, skipConfirm) {
  function doCopy() {
    if (!shark.rule.weekset[toWeek]) ensureWeekRule(Number(toWeek.replace('week', '')));
    var source = shark.rule.weekset[fromWeek];
    shark.rule.weekset[toWeek] = {
      score_limit: source.score_limit,
      special_order: source.special_order,
      normal_order: source.normal_order,
      order_submit_limit: source.order_submit_limit,
      order_abandon_when: source.order_abandon_when,
      steal_way: source.steal_way,
      steal_list: { seed1: source.steal_list.seed1, seed2: source.steal_list.seed2, seed3: source.steal_list.seed3, seed4: source.steal_list.seed4 },
    };
  }
  if (skipConfirm) { doCopy(); return; }
  var wn = { week1: '第1周', week2: '第2周', week3: '第3周', week4: '第4周' };
  showConfirmDialog(
    '确定要将 ' + wn[fromWeek] + ' 的配置复制到 ' + wn[toWeek] + ' 吗？','此操作会覆盖 ' + wn[toWeek] + ' 的所有配置。'
  ).then(function(ok) { if (ok) doCopy(); });
}

var weekNames = { week1: '第1周', week2: '第2周', week3: '第3周', week4: '第4周' };
function copyCurrentWeekToAll() {
  var currentWeek = jieqiWeekTab.value;
  var targetWeeks = ['week1', 'week2', 'week3', 'week4'].filter(function(w) { return w !== currentWeek; });
  var targetNames = targetWeeks.map(function(w) { return weekNames[w]; }).join('、');
  showConfirmDialog(
    '确定要将 ' + weekNames[currentWeek] + ' 的配置复制到 ' + targetNames + ' 吗？', '此操作会覆盖其他周的所有配置。'
  ).then(function(ok) {
    if (!ok) return;
    targetWeeks.forEach(function(w) { copyWeekConfig(currentWeek, w, true); });
    shark.elmessage && shark.elmessage('success', '批量复制成功');
  });
}

// 切换周时同步可视化规则
watch(jieqiWeekTab, function() {
  syncRulesFromConfig();
});

// 初始化同步
syncRulesFromConfig();

function ensureFriendFarmRules() {
  if (shark.rule.friend_farm_enable === undefined) shark.rule.friend_farm_enable = false;
  if (!Array.isArray(shark.rule.friend_farm_scan_modes)) shark.rule.friend_farm_scan_modes = [];
  if (shark.rule.friend_farm_friends === undefined || shark.rule.friend_farm_friends === null) {
    shark.rule.friend_farm_friends = '';
  }
  if (!Number(shark.rule.friend_farm_interval)) shark.rule.friend_farm_interval = 1800;
  if (shark.rule.friend_farm_show_all === undefined) shark.rule.friend_farm_show_all = false;
}

const filteredCrops = computed(() => {
  let list = Array.isArray(allCrops.value) ? allCrops.value : [];
  const search = seedSearchText.value.trim().toLowerCase();
  if (search && list.length > 0) {
    list = list.filter(c =>
      String(c.id).includes(search) ||
      (c.name && c.name.toLowerCase().includes(search))
    );
  }
  return list;
});

const landMax = computed(() => vipEditing.value ? 10 : 48);

// Total land count for plant-summary stats
const totalPlantedLand = computed(() => {
  const rules = activePlantRuleTab.value === 'farm' ? parsedPlantRules.value : parsedVipPlantRules.value;
  if (rules.length === 0) return 0;
  let total = 0;
  for (const r of rules) {
    total += Math.max(0, (r.landEnd || 0) - (r.landStart || 0) + 1);
  }
  return total;
});

function parsePlantRules() {
  const rules = shark.rule.farm_plant || [];
  const result = [];
  for (const raw of rules) {
    const parts = raw.split('=');
    if (parts.length !== 2) continue;
    const landPart = parts[0];
    const seedPart = parts[1];
    let landStart, landEnd;
    if (landPart.includes('-')) {
      const [s, e] = landPart.split('-').map(Number);
      landStart = s; landEnd = e;
    } else {
      landStart = landEnd = Number(landPart);
    }
    const seeds = seedPart.split(/[ ,.;，；]/).filter(s => s.length > 0);
    result.push({ landStart, landEnd, seeds });
  }
  parsedPlantRules.value = result;
}

function serializePlantRules() {
  shark.rule.farm_plant = parsedPlantRules.value.map(r =>
    (r.landStart === r.landEnd ? String(r.landStart) : r.landStart + '-' + r.landEnd) +
    '=' + r.seeds.join(',')
  );
}

function openSeedSelector(index) {
  vipEditing.value = false;
  if (index >= 0) {
    const rule = parsedPlantRules.value[index];
    landStart.value = rule.landStart;
    landEnd.value = rule.landEnd;
    selectedSeeds.value = [...rule.seeds];
    editingRuleIndex.value = index;
  } else {
    landStart.value = 1;
    landEnd.value = 24;
    selectedSeeds.value = [];
    editingRuleIndex.value = -1;
  }
  seedSearchText.value = '';
  seedFilterCategory.value = 'category';
  seedSelectorVisible.value = true;
}

function confirmSeedSelector() {
  if (landStart.value <= 0 || landEnd.value <= 0 || selectedSeeds.value.length === 0) return;
  if (landStart.value > landEnd.value) {
    [landStart.value, landEnd.value] = [landEnd.value, landStart.value];
  }
  const rule = {
    landStart: landStart.value,
    landEnd: landEnd.value,
    seeds: [...selectedSeeds.value],
  };
  if (vipEditing.value) {
    if (editingRuleIndex.value >= 0) {
      parsedVipPlantRules.value[editingRuleIndex.value] = rule;
    } else {
      parsedVipPlantRules.value.push(rule);
    }
    serializeVipPlantRules();
  } else {
    if (editingRuleIndex.value >= 0) {
      parsedPlantRules.value[editingRuleIndex.value] = rule;
    } else {
      parsedPlantRules.value.push(rule);
    }
    serializePlantRules();
  }
  vipEditing.value = false;
  seedSelectorVisible.value = false;
}

function toggleSeedCategory(catKey) {
  const idx = selectedSeeds.value.indexOf(catKey);
  if (idx >= 0) {
    selectedSeeds.value.splice(idx, 1);
  } else {
    selectedSeeds.value.push(catKey);
  }
  selectedSeeds.value = [...selectedSeeds.value];
}

function toggleSpecificSeed(seedId) {
  const key = String(seedId);
  const idx = selectedSeeds.value.indexOf(key);
  if (idx >= 0) {
    selectedSeeds.value.splice(idx, 1);
  } else {
    selectedSeeds.value.push(key);
  }
  selectedSeeds.value = [...selectedSeeds.value];
}

function removeSelectedSeed(key) {
  const idx = selectedSeeds.value.indexOf(key);
  if (idx >= 0) {
    selectedSeeds.value.splice(idx, 1);
    selectedSeeds.value = [...selectedSeeds.value];
  }
}

function moveSeedUp(index) {
  if (index <= 0) return;
  [selectedSeeds.value[index - 1], selectedSeeds.value[index]] =
    [selectedSeeds.value[index], selectedSeeds.value[index - 1]];
  selectedSeeds.value = [...selectedSeeds.value];
}

function moveSeedDown(index) {
  if (index >= selectedSeeds.value.length - 1) return;
  [selectedSeeds.value[index], selectedSeeds.value[index + 1]] =
    [selectedSeeds.value[index + 1], selectedSeeds.value[index]];
  selectedSeeds.value = [...selectedSeeds.value];
}

function getSeedDisplayName(seed) {
  // Category codes
  const catMap = {
    '#1': '时光种子', '#2': '本期节气', '#3': '美食材料',
    '#4': '加工坊', '#5': '运输机', '#6': '本期高级种子',
    '#8': '未点亮',
  };
  if (seed in catMap) return catMap[seed] + ' (' + seed + ')';
  // Specific seed ID
  const crops = Array.isArray(allCrops.value) ? allCrops.value : [];
  const crop = crops.find(c => String(c.id) === seed);
  if (crop && crop.name) return crop.name + ' (' + seed + ')';
  return '种子' + seed;
}

function deletePlantRule(index) {
  parsedPlantRules.value.splice(index, 1);
  serializePlantRules();
}

function parseRuleLandRange(landPart) {
  if (!landPart) return null;
  if (landPart.includes('-')) {
    const [start, end] = landPart.split('-').map(Number);
    if (Number.isFinite(start) && Number.isFinite(end)) {
      return { landStart: start, landEnd: end };
    }
    return null;
  }
  const land = Number(landPart);
  if (!Number.isFinite(land)) return null;
  return { landStart: land, landEnd: land };
}

function parseContinuousRange(rangePart) {
  const nums = [];
  const raw = String(rangePart || '').trim();
  if (!raw) return null;
  for (const item of raw.split(/[ ,.;，；]/).filter(Boolean)) {
    if (/^\d+$/.test(item)) {
      nums.push(Number(item));
    } else if (/^\d+-\d+$/.test(item)) {
      const [start, end] = item.split('-').map(Number);
      if (start > end) return null;
      for (let i = start; i <= end; i++) nums.push(i);
    } else {
      return null;
    }
  }
  const uniqueNums = [...new Set(nums)].sort((a, b) => a - b);
  if (uniqueNums.length === 0) return null;
  const start = uniqueNums[0];
  const end = uniqueNums[uniqueNums.length - 1];
  if (uniqueNums.length !== end - start + 1) return null;
  return { start, end };
}

function formatRuleLandRange(rule) {
  const start = Number(rule.landStart);
  const end = Number(rule.landEnd);
  if (!Number.isFinite(start) || !Number.isFinite(end)) return '';
  const min = Math.min(start, end);
  const max = Math.max(start, end);
  return min === max ? String(min) : min + '-' + max;
}

function formatRuleRange(startValue, endValue) {
  const start = Number(startValue);
  const end = Number(endValue);
  if (!Number.isFinite(start) || !Number.isFinite(end)) return '';
  const min = Math.min(start, end);
  const max = Math.max(start, end);
  return min === max ? String(min) : min + '-' + max;
}

function parseFertilizeRuleLists(stageList = [], preharvestList = []) {
  const result = [];
  for (const raw of stageList || []) {
    const match = String(raw).match(/^([^:]+):([^:]+):([^=]+)=(\d+)$/);
    if (!match) {
      result.push({ type: 'stage', rawOnly: true, raw: String(raw) });
      continue;
    }
    const land = parseRuleLandRange(match[1]);
    const seasons = parseContinuousRange(match[2]);
    const stages = parseContinuousRange(match[3]);
    if (!land || !seasons || !stages) {
      result.push({ type: 'stage', rawOnly: true, raw: String(raw) });
      continue;
    }
    result.push({
      type: 'stage',
      ...land,
      seasonStart: seasons.start,
      seasonEnd: seasons.end,
      stageStart: stages.start,
      stageEnd: stages.end,
      fertilizerId: Number(match[4]),
    });
  }
  for (const raw of preharvestList || []) {
    const match = String(raw).match(/^([^:]+):([^=]+)=(\d+)$/);
    if (!match) {
      result.push({ type: 'preharvest', rawOnly: true, raw: String(raw) });
      continue;
    }
    const land = parseRuleLandRange(match[1]);
    const seasons = parseContinuousRange(match[2]);
    if (!land || !seasons) {
      result.push({ type: 'preharvest', rawOnly: true, raw: String(raw) });
      continue;
    }
    result.push({
      type: 'preharvest',
      ...land,
      seasonStart: seasons.start,
      seasonEnd: seasons.end,
      fertilizerId: Number(match[3]),
    });
  }
  return result;
}

function serializeFertilizeRuleLists(rules) {
  const stageRules = [];
  const preharvestRules = [];
  for (const rule of rules || []) {
    if (rule.rawOnly) {
      if (rule.type === 'preharvest') preharvestRules.push(rule.raw);
      else stageRules.push(rule.raw);
      continue;
    }
    const landRange = formatRuleLandRange(rule);
    const seasonRange = formatRuleRange(rule.seasonStart, rule.seasonEnd);
    if (!landRange || !seasonRange || !rule.fertilizerId) continue;
    if (rule.type === 'preharvest') {
      preharvestRules.push(landRange + ':' + seasonRange + '=' + rule.fertilizerId);
      continue;
    }
    const stageRange = formatRuleRange(rule.stageStart, rule.stageEnd);
    if (!stageRange) continue;
    stageRules.push(landRange + ':' + seasonRange + ':' + stageRange + '=' + rule.fertilizerId);
  }
  return { stageRules, preharvestRules };
}

function parseFertilizeRules() {
  parsedFertilizeRules.value = parseFertilizeRuleLists(
    shark.rule.farm_fertilize || [],
    shark.rule.farm_preharvest_fertilize || []
  );
}

function serializeFertilizeRules() {
  const { stageRules, preharvestRules } = serializeFertilizeRuleLists(parsedFertilizeRules.value);
  shark.rule.farm_fertilize = stageRules;
  shark.rule.farm_preharvest_fertilize = preharvestRules;
}

function parseVipFertilizeRules() {
  parsedVipFertilizeRules.value = parseFertilizeRuleLists(
    shark.rule.vip_fertilize || [],
    shark.rule.vip_preharvest_fertilize || []
  );
}

function serializeVipFertilizeRules() {
  const { stageRules, preharvestRules } = serializeFertilizeRuleLists(parsedVipFertilizeRules.value);
  shark.rule.vip_fertilize = stageRules;
  shark.rule.vip_preharvest_fertilize = preharvestRules;
}

function ensureStageFertilizeRuleDefaults(rule) {
  if (rule.type === 'stage') {
    const hasStageStart = Number.isFinite(Number(rule.stageStart));
    const hasStageEnd = Number.isFinite(Number(rule.stageEnd));
    if (!hasStageStart && !hasStageEnd) {
      rule.stageStart = 5;
      rule.stageEnd = 5;
    } else if (!hasStageStart) {
      rule.stageStart = Number(rule.stageEnd);
    } else if (!hasStageEnd) {
      rule.stageEnd = Number(rule.stageStart);
    }
  }
}

function handleFertilizeRuleTypeChange(rule) {
  ensureStageFertilizeRuleDefaults(rule);
  serializeFertilizeRules();
}

function createFertilizeRule(type = 'stage') {
  return {
    type,
    landStart: 1,
    landEnd: 24,
    seasonStart: 1,
    seasonEnd: 1,
    stageStart: 5,
    stageEnd: 5,
    fertilizerId: 32,
  };
}

function addFertilizeRule(type = 'stage') {
  parsedFertilizeRules.value.push(createFertilizeRule(type));
  serializeFertilizeRules();
}

function deleteFertilizeRule(index) {
  parsedFertilizeRules.value.splice(index, 1);
  serializeFertilizeRules();
}

function handleVipFertilizeRuleTypeChange(rule) {
  ensureStageFertilizeRuleDefaults(rule);
  serializeVipFertilizeRules();
}

function addVipFertilizeRule(type = 'stage') {
  const rule = createFertilizeRule(type);
  rule.landEnd = 10;
  parsedVipFertilizeRules.value.push(rule);
  serializeVipFertilizeRules();
}

function deleteVipFertilizeRule(index) {
  parsedVipFertilizeRules.value.splice(index, 1);
  serializeVipFertilizeRules();
}

function parseStageFertilizeRules() {
  parseFertilizeRules();
}

function serializeStageFertilizeRules() {
  serializeFertilizeRules();
}

function addStageFertilizeRule() {
  addFertilizeRule('stage');
}

function deleteStageFertilizeRule(index) {
  deleteFertilizeRule(index);
}

function parsePreharvestFertilizeRulesForUi() {
  parseFertilizeRules();
}

function serializePreharvestFertilizeRulesForUi() {
  serializeFertilizeRules();
}

function addPreharvestFertilizeRule() {
  addFertilizeRule('preharvest');
}

function deletePreharvestFertilizeRule(index) {
  deleteFertilizeRule(index);
}

function parseVipPlantRules() {
  const rules = shark.rule.vip_plant || [];
  const result = [];
  for (const raw of rules) {
    const parts = raw.split('=');
    if (parts.length !== 2) continue;
    const landPart = parts[0];
    const seedPart = parts[1];
    let landStart, landEnd;
    if (landPart.includes('-')) {
      const [s, e] = landPart.split('-').map(Number);
      landStart = s; landEnd = e;
    } else {
      landStart = landEnd = Number(landPart);
    }
    const seeds = seedPart.split(/[ ,.;，；]/).filter(s => s.length > 0);
    result.push({ landStart, landEnd, seeds });
  }
  parsedVipPlantRules.value = result;
}

function serializeVipPlantRules() {
  shark.rule.vip_plant = parsedVipPlantRules.value.map(r =>
    (r.landStart === r.landEnd ? String(r.landStart) : r.landStart + '-' + r.landEnd) +
    '=' + r.seeds.join(',')
  );
}

function openVipSeedSelector(index) {
  vipEditing.value = true;
  if (index >= 0) {
    const rule = parsedVipPlantRules.value[index];
    landStart.value = rule.landStart;
    landEnd.value = rule.landEnd;
    selectedSeeds.value = [...rule.seeds];
    editingRuleIndex.value = index;
  } else {
    landStart.value = 1;
    landEnd.value = 10;
    selectedSeeds.value = [];
    editingRuleIndex.value = -1;
  }
  seedSearchText.value = '';
  seedFilterCategory.value = 'category';
  seedSelectorVisible.value = true;
}

function deleteVipPlantRule(index) {
  parsedVipPlantRules.value.splice(index, 1);
  serializeVipPlantRules();
}

function getLandLevelLabel(isRed) {
  const labels = ['普', '红', '黑', '金', '紫晶', '蓝晶', '黑晶'];
  return labels[Number(isRed)] || '普';
}

function getLandLevelClass(isRed) {
  const classes = ['level-normal', 'level-red', 'level-black', 'level-gold', 'level-purple', 'level-blue', 'level-diamond'];
  return classes[Number(isRed)] || 'level-normal';
}
</script>

<template>
  <el-radio-group v-model="activeModule" style="margin-bottom: 8px">
    <el-radio-button label="farm">🌾 农场种植</el-radio-button>
    <el-radio-button label="garden">🌸 VIP花园</el-radio-button>
    <el-radio-button label="friendFarm">🤝 好友农场</el-radio-button>
    <el-radio-button label="jieqi">☀️ 节气系统</el-radio-button>
    <el-radio-button label="xiaoxian">🧚 小仙</el-radio-button>
    <el-radio-button v-if="shark.debug || (shark.rule.version && shark.rule.version.includes('-beta'))" label="developer">🛠 开发者中心</el-radio-button>
    <el-radio-button label="changelog">📋 更新日志</el-radio-button>
  </el-radio-group>

  <template v-if="activeModule === &apos;farm&apos;">
    <div class="warning-tip">
      #1=时光种子 #2=本期节气种子 #3=美食材料种子 #4=加工坊材料种子 #5=运输机材料种子 #6=本期高级种子 #8=未点亮种子<br>
      使用本插件前须关闭其它辅助或插件的相关功能，以免相互影响。
    </div>

    <div class="enable-row">
      <span class="enable-label">🌾 农场种植</span>
      <el-switch v-model="shark.rule.farm_enable" data-testid="farm-toggle" />
    </div>

    <template v-if="shark.rule.farm_enable">
      <!-- 每日任务 -->
      <div class="section-card">
        <div class="section-card-header" @click="toggleSection('farmDaily')">
          <span class="section-card-title">📋 每日任务</span>
          <span class="section-card-arrow" :class="{ expanded: sections.farmDaily }">▶</span>
        </div>
        <div class="section-card-body" v-show="sections.farmDaily">
          <div class="switch-row">
            <span class="switch-row-label">领取每日农场评价奖励</span>
            <el-switch v-model="shark.rule.farm_judge_score" />
          </div>
          <div class="switch-row">
            <span class="switch-row-label">领取营养液任务完成奖励</span>
            <el-switch v-model="shark.rule.farm_yingyangye_task" />
          </div>
          <div class="switch-row">
            <span class="switch-row-label">免费购买一次营养液</span>
            <el-switch v-model="shark.rule.farm_yingyangye_freebuy" />
          </div>
          <div class="mobile-form-item mt-8">
            <label class="mobile-form-label">每日金币兑换点券</label>
            <el-select v-model="shark.rule.money_coupon_change" placeholder="关" class="mobile-form-control">
              <el-option v-for="item in money_coupon_options" :label="item.label" :value="item.value" />
            </el-select>
          </div>
          <div class="switch-row">
            <span class="switch-row-label">[年黄钻|VIP] 领满普通肥料</span>
            <el-switch v-model="shark.rule.vip_buy_fertilizer" />
          </div>
        </div>
      </div>

      <!-- 种子与果实 -->
      <div class="section-card">
        <div class="section-card-header" @click="toggleSection('farmSeed')">
          <span class="section-card-title">🌱 种子与果实</span>
          <span class="section-card-arrow" :class="{ expanded: sections.farmSeed }">▶</span>
        </div>
        <div class="section-card-body" v-show="sections.farmSeed">
          <div class="mobile-form-item">
            <label class="mobile-form-label">锁定种子</label>
            <el-input v-model="shark.rule.seed_lock" clearable placeholder="种子id(多个用,分隔)" class="mobile-form-control" />
          </div>
          <div class="mobile-form-item">
            <label class="mobile-form-label">锁定果实</label>
            <el-input v-model="shark.rule.fruit_lock" clearable placeholder="种子id(多个用,分隔)" class="mobile-form-control" />
          </div>
          <div class="mobile-form-item">
            <label class="mobile-form-label">售出果实</label>
            <el-input v-model="shark.rule.fruit_sale" clearable placeholder="种子id(多个用,分隔)" class="mobile-form-control" />
          </div>
          <div class="mobile-form-item">
            <label class="mobile-form-label">土地扩建和升级</label>
            <el-select v-model="shark.rule.reclaim_upgrade_land" multiple placeholder="无" class="mobile-form-control">
              <el-option v-for="item in reclaim_upgrade_land_options" :label="item.label" :value="item.value" />
            </el-select>
          </div>
        </div>
      </div>

      <!-- 日常维护 -->
      <div class="section-card">
        <div class="section-card-header" @click="toggleSection('farmMaintain')">
          <span class="section-card-title">🔧 日常维护</span>
          <span class="section-card-arrow" :class="{ expanded: sections.farmMaintain }">▶</span>
        </div>
        <div class="section-card-body" v-show="sections.farmMaintain">
          <div class="switch-row">
            <span class="switch-row-label">自动除虫、除草和浇水</span>
            <el-switch v-model="shark.rule.keep_health" />
          </div>
          <div class="switch-row">
            <span class="switch-row-label">自动购买种子</span>
            <el-switch v-model="shark.rule.farm_buy_seed" />
          </div>
          <div class="mobile-form-item">
            <label class="mobile-form-label">牧草刷经验</label>
            <div class="help-text" style="margin-bottom:8px">最后一块土地刷经验：强制铲除最后一块的作物后循环种植牧草；挖地后刷经验：铲除作物最后一季收获后留下的作物残茬后循环种植牧草</div>
            <el-select v-model="shark.rule.farm_exp_mode" class="mobile-form-control">
              <el-option label="关闭" value="off" />
              <el-option label="最后一块土地刷经验" value="last_land" />
              <el-option label="挖地后刷经验" value="after_scarify" />
            </el-select>
          </div>
          <div class="switch-row">
            <div class="switch-row-label">
              禁止铲地
              <div style="font-size:12px;color:#909399;margin-top:2px">铲地后会清除土地上的作物</div>
            </div>
            <el-switch v-model="shark.rule.scarify_refuse" />
          </div>
          <div class="switch-row">
            <div class="switch-row-label">
              禁止收获
              <div style="font-size:12px;color:#909399;margin-top:2px">开启后手套收获和延迟收获将停用</div>
            </div>
            <el-switch v-model="shark.rule.harvest_refuse" />
          </div>
        </div>
      </div>

      <!-- 收获设置 -->
      <div class="section-card">
        <div class="section-card-header" @click="toggleSection('farmHarvest')">
          <span class="section-card-title">🧤 收获设置</span>
          <span class="section-card-arrow" :class="{ expanded: sections.farmHarvest }">▶</span>
        </div>
        <div class="section-card-body" v-show="sections.farmHarvest">
          <template v-if="!shark.rule.harvest_refuse">
            <div class="mobile-form-item">
              <label class="mobile-form-label" style="font-weight:500">节气种子使用手套收获</label>
              <div class="help-text" style="margin-top:0;margin-bottom:4px">如果启用了手套收获，则延迟收获将停用。仅当所有节气种子成熟后才会使用手套并收获</div>
            </div>
            <div class="switch-row">
              <div class="switch-row-label">
                青铜手套
                <div style="font-size:12px;color:#909399;margin-top:2px">使用青铜手套收割节气种子</div>
              </div>
              <el-switch v-model="shark.rule.farm_use_bronzeglove" />
            </div>
            <div class="switch-row">
              <div class="switch-row-label">
                黄金手套
                <div style="font-size:12px;color:#909399;margin-top:2px">使用黄金手套收割节气种子</div>
              </div>
              <el-switch v-model="shark.rule.farm_use_goldglove" />
            </div>
            <template v-if="shark.rule.farm_use_bronzeglove || shark.rule.farm_use_goldglove">
              <div class="switch-row">
                <div class="switch-row-label">
                  手套使用日程安排
                  <div style="font-size:12px;color:#909399;margin-top:2px">选择使用手套收获的日期，不选则每天都用</div>
                </div>
                <el-select v-model="shark.rule.glove_use_plan" multiple placeholder="无" style="width:160px;flex-shrink:0">
                  <el-option v-for="item in glove_use_plan_options" :label="item.label" :value="item.value" />
                </el-select>
              </div>
            </template>
            <div class="mobile-form-item" style="margin-top:10px;padding-top:10px;border-top:1px dashed #e4e7ed">
              <div style="display:flex;align-items:center;justify-content:space-between;gap:8px">
                <label class="mobile-form-label" style="font-weight:500;margin-bottom:0">延迟收获</label>
                <div style="display:flex;align-items:center;gap:4px;flex-shrink:0">
                  <el-input-number v-model="shark.rule.harvest_delay" :min="0"
                    :precision="0" :value-on-clear="0" :controls="false"
                    :disabled="shark.rule.harvest_refuse || shark.rule.farm_use_bronzeglove || shark.rule.farm_use_goldglove"
                    data-testid="harvest-delay-input" style="width:80px" />
                  <span style="font-size:13px;color:#606266">秒</span>
                </div>
              </div>
              <div class="help-text">如果启用了手套收获，延迟收获将自动停用</div>
            </div>
          </template>
          <template v-else>
            <div class="help-text" style="color:#c0c4cc">已禁止收获，手套收获和延迟收获均不可用</div>
          </template>
        </div>
      </div>

      <!-- 种植设置 -->
      <div class="section-card">
        <div class="section-card-header" @click="toggleSection('farmFertilize')">
          <span class="section-card-title">🧪 施肥规则</span>
          <span class="section-card-arrow" :class="{ expanded: sections.farmFertilize }">▶</span>
        </div>
        <div class="section-card-body" v-show="sections.farmFertilize">
          <div class="segment-bar">
            <div class="segment-item" :class="{ active: activeFertilizeRuleTab === 'farm' }" @click="activeFertilizeRuleTab = 'farm'">普通土地</div>
            <div class="segment-item" :class="{ active: activeFertilizeRuleTab === 'vip' }" @click="activeFertilizeRuleTab = 'vip'">VIP土地</div>
          </div>

          <div v-if="activeFertilizeRuleTab === 'farm'">
            <div v-for="(rule, idx) in parsedFertilizeRules" :key="'fert-' + idx" class="fertilize-card">
              <template v-if="rule.rawOnly">
                <span style="color:#e6a23c;font-size:13px">{{ rule.raw }}</span>
              </template>
              <template v-else>
                <div class="fertilize-row">
                  <span class="fertilize-label">时机</span>
                  <el-select v-model="rule.type" @change="handleFertilizeRuleTypeChange(rule)" class="mobile-form-control">
                    <el-option label="按阶段施肥" value="stage" />
                    <el-option label="收获前施肥" value="preharvest" />
                  </el-select>
                </div>
                <div class="fertilize-row fertilize-row-range">
                  <span class="fertilize-label">土地</span>
                  <div class="fertilize-range-field">
                    <div class="fertilize-range-input">
                      <el-input-number v-model="rule.landStart" :min="1" :max="48" :controls="false" class="fertilize-number" />
                    </div>
                    <span class="fertilize-range-separator">-</span>
                    <div class="fertilize-range-input">
                      <el-input-number v-model="rule.landEnd" :min="1" :max="48" :controls="false" class="fertilize-number" />
                    </div>
                  </div>
                </div>
                <div class="fertilize-row fertilize-row-range">
                  <span class="fertilize-label">季</span>
                  <div class="fertilize-range-field">
                    <div class="fertilize-range-input">
                      <el-input-number v-model="rule.seasonStart" :min="1" :controls="false" class="fertilize-number" />
                    </div>
                    <span class="fertilize-range-separator">-</span>
                    <div class="fertilize-range-input">
                      <el-input-number v-model="rule.seasonEnd" :min="1" :controls="false" class="fertilize-number" />
                    </div>
                  </div>
                </div>
                <div v-if="rule.type !== 'preharvest'" class="fertilize-row fertilize-row-range">
                  <span class="fertilize-label">阶段</span>
                  <div class="fertilize-range-field">
                    <div class="fertilize-range-input">
                      <el-input-number v-model="rule.stageStart" :min="1" :max="7" :controls="false" class="fertilize-number" />
                    </div>
                    <span class="fertilize-range-separator">-</span>
                    <div class="fertilize-range-input">
                      <el-input-number v-model="rule.stageEnd" :min="1" :max="7" :controls="false" class="fertilize-number" />
                    </div>
                  </div>
                </div>
                <div v-else class="fertilize-row fertilize-row-range is-disabled">
                  <span class="fertilize-label">阶段</span>
                  <span class="disabled-hint">收获前施肥不设阶段</span>
                </div>
                <div class="fertilize-row">
                  <span class="fertilize-label">化肥</span>
                  <el-select v-model="rule.fertilizerId" @change="serializeFertilizeRules" class="mobile-form-control">
                    <el-option v-for="item in fertilizerOptions" :key="item.value" :label="item.label" :value="item.value" />
                  </el-select>
                </div>
              </template>
              <div style="text-align:right;margin-top:8px">
                <el-button size="small" type="danger" plain @click="deleteFertilizeRule(idx)" style="padding:2px 6px;min-height:22px">删除</el-button>
              </div>
            </div>
            <el-button class="add-rule-btn" size="small" @click="addFertilizeRule()" style="margin-top:8px">+ 添加施肥规则</el-button>
            <div class="help-text mt-8">
              &lt;按阶段施肥&gt;格式：土地:季数:阶段=化肥id。如1-20:1,2:5=32表示土地1-20在第1、2季的第5阶段施肥。<br>
              &lt;收获前施肥&gt;格式：土地:季数=化肥id。触发条件：当前剩余时间 &lt;= 化肥缩时效果。按阶段施肥命中最后阶段时也使用该触发条件。
            </div>
          </div>

          <div v-if="activeFertilizeRuleTab === 'vip'">
            <div v-for="(rule, idx) in parsedVipFertilizeRules" :key="'vip-fertilize-' + idx" class="fertilize-card">
              <template v-if="rule.rawOnly">
                <span style="color:#e6a23c;font-size:13px">{{ rule.raw }}</span>
              </template>
              <template v-else>
                <div class="fertilize-row">
                  <span class="fertilize-label">时机</span>
                  <el-select v-model="rule.type" @change="handleVipFertilizeRuleTypeChange(rule)" class="mobile-form-control">
                    <el-option label="按阶段施肥" value="stage" />
                    <el-option label="收获前施肥" value="preharvest" />
                  </el-select>
                </div>
                <div class="fertilize-row fertilize-row-range">
                  <span class="fertilize-label">土地</span>
                  <div class="fertilize-range-field">
                    <div class="fertilize-range-input">
                      <el-input-number v-model="rule.landStart" :min="1" :max="10" :controls="false" class="fertilize-number" />
                    </div>
                    <span class="fertilize-range-separator">-</span>
                    <div class="fertilize-range-input">
                      <el-input-number v-model="rule.landEnd" :min="1" :max="10" :controls="false" class="fertilize-number" />
                    </div>
                  </div>
                </div>
                <div class="fertilize-row fertilize-row-range">
                  <span class="fertilize-label">季</span>
                  <div class="fertilize-range-field">
                    <div class="fertilize-range-input">
                      <el-input-number v-model="rule.seasonStart" :min="1" :controls="false" class="fertilize-number" />
                    </div>
                    <span class="fertilize-range-separator">-</span>
                    <div class="fertilize-range-input">
                      <el-input-number v-model="rule.seasonEnd" :min="1" :controls="false" class="fertilize-number" />
                    </div>
                  </div>
                </div>
                <div v-if="rule.type !== 'preharvest'" class="fertilize-row fertilize-row-range">
                  <span class="fertilize-label">阶段</span>
                  <div class="fertilize-range-field">
                    <div class="fertilize-range-input">
                      <el-input-number v-model="rule.stageStart" :min="1" :max="7" :controls="false" class="fertilize-number" />
                    </div>
                    <span class="fertilize-range-separator">-</span>
                    <div class="fertilize-range-input">
                      <el-input-number v-model="rule.stageEnd" :min="1" :max="7" :controls="false" class="fertilize-number" />
                    </div>
                  </div>
                </div>
                <div v-else class="fertilize-row fertilize-row-range is-disabled">
                  <span class="fertilize-label">阶段</span>
                  <span class="disabled-hint">收获前施肥不设阶段</span>
                </div>
                <div class="fertilize-row">
                  <span class="fertilize-label">化肥</span>
                  <el-select v-model="rule.fertilizerId" @change="serializeVipFertilizeRules" class="mobile-form-control">
                    <el-option v-for="item in fertilizerOptions" :key="item.value" :label="item.label" :value="item.value" />
                  </el-select>
                </div>
              </template>
              <div style="text-align:right;margin-top:8px">
                <el-button size="small" type="danger" plain @click="deleteVipFertilizeRule(idx)" style="padding:2px 6px;min-height:22px">删除</el-button>
              </div>
            </div>
            <el-button class="add-rule-btn" size="small" @click="addVipFertilizeRule()" style="margin-top:8px">+ 添加施肥规则</el-button>
          </div>
        </div>
      </div>
      <div class="section-card">
        <div class="section-card-header" @click="toggleSection('farmPlant')">
          <span class="section-card-title">🌾 种植设置</span>
          <span class="section-card-arrow" :class="{ expanded: sections.farmPlant }">▶</span>
        </div>
        <div class="section-card-body" v-show="sections.farmPlant">
          <div class="plant-summary">
            <div class="plant-summary-item">
              <div class="plant-summary-num">{{ activePlantRuleTab === 'farm' ? parsedPlantRules.length : parsedVipPlantRules.length }}</div>
              <div class="plant-summary-label">种植规则</div>
            </div>
            <div class="plant-summary-item">
              <div class="plant-summary-num" style="color:#67c23a">{{ totalPlantedLand }}</div>
              <div class="plant-summary-label">覆盖土地</div>
            </div>
          </div>

          <div class="segment-bar">
            <div class="segment-item" :class="{ active: activePlantRuleTab === 'farm' }" @click="activePlantRuleTab = 'farm'">🌾 普通</div>
            <div class="segment-item" :class="{ active: activePlantRuleTab === 'vip' }" @click="activePlantRuleTab = 'vip'">🌟 VIP</div>
          </div>

          <div v-if="activePlantRuleTab === 'farm'">
            <div v-if="parsedPlantRules.length > 0">
              <div v-for="(rule, idx) in parsedPlantRules" :key="idx" class="plant-rule-card">
                <div class="plant-rule-accent farm"></div>
                <div class="plant-rule-body">
                  <div class="plant-rule-top">
                    <div class="plant-rule-land-badge" @click="openSeedSelector(idx)">
                      <span class="plant-rule-land-icon">🌾</span>
                      <span class="plant-rule-land-text">{{ rule.landStart === rule.landEnd ? rule.landStart : rule.landStart + ' - ' + rule.landEnd }}号地</span>
                    </div>
                    <div class="plant-rule-seeds" @click="openSeedSelector(idx)">
                      <span v-for="(s, si) in rule.seeds" :key="si" class="plant-seed-tag" :class="s.startsWith('#') ? 'cat' : 'specific'">{{ getSeedDisplayName(s) }}</span>
                    </div>
                  </div>
                  <div class="plant-rule-bottom">
                    <span class="plant-rule-land-info">共 {{ Math.max(0, rule.landEnd - rule.landStart + 1) }} 块地</span>
                    <el-button size="small" type="danger" plain @click.stop="deletePlantRule(idx)" class="plant-rule-del-btn" style="padding:4px 10px;min-height:28px;font-size:12px">删除</el-button>
                  </div>
                </div>
              </div>
            </div>
            <div v-else class="plant-empty">
              <div class="plant-empty-icon">🌱</div>
              <div>暂无种植规则，点击下方添加</div>
            </div>
          </div>

          <div v-if="activePlantRuleTab === 'vip'">
            <div v-if="parsedVipPlantRules.length > 0">
              <div v-for="(rule, idx) in parsedVipPlantRules" :key="idx" class="plant-rule-card">
                <div class="plant-rule-accent vip"></div>
                <div class="plant-rule-body">
                  <div class="plant-rule-top">
                    <div class="plant-rule-land-badge vip" @click="openVipSeedSelector(idx)">
                      <span class="plant-rule-land-icon">🌟</span>
                      <span class="plant-rule-land-text">{{ rule.landStart === rule.landEnd ? rule.landStart : rule.landStart + ' - ' + rule.landEnd }}号地</span>
                    </div>
                    <div class="plant-rule-seeds" @click="openVipSeedSelector(idx)">
                      <span v-for="(s, si) in rule.seeds" :key="si" class="plant-seed-tag" :class="s.startsWith('#') ? 'cat' : 'specific'">{{ getSeedDisplayName(s) }}</span>
                    </div>
                  </div>
                  <div class="plant-rule-bottom">
                    <span class="plant-rule-land-info">共 {{ Math.max(0, rule.landEnd - rule.landStart + 1) }} 块地</span>
                    <el-button size="small" type="danger" plain @click.stop="deleteVipPlantRule(idx)" class="plant-rule-del-btn" style="padding:4px 10px;min-height:28px;font-size:12px">删除</el-button>
                  </div>
                </div>
              </div>
            </div>
            <div v-else class="plant-empty">
              <div class="plant-empty-icon">🌱</div>
              <div>暂无种植规则，点击下方添加</div>
            </div>
          </div>

          <button class="plant-add-btn" @click="activePlantRuleTab === 'farm' ? openSeedSelector(-1) : openVipSeedSelector(-1)">
            <span style="font-size:18px;line-height:1">+</span> 添加种植规则
          </button>
          <div class="help-text mt-8">点击土地范围或种子标签可编辑规则；种子按优先级从上到下依次种植</div>
        </div>
      </div>
    </template>
  </template>

  <template v-if="activeModule === 'garden'">
    <div style="margin-bottom: 8px"><el-text>启用:</el-text>
      <el-switch v-model="shark.rule.garden_enable" data-testid="garden-toggle" />
    </div>

    <template v-if="shark.rule.garden_enable">
    <el-form>
      <div class="garden-conflict-tip">
        <el-text type="warning">注意：VIP 花园（迷人藤）会占用 VIP 土地，不要和农场种植里的 VIP 土地种植设置冲突。</el-text>
      </div>

      <div class="garden-section">
        <el-text style="margin-bottom: 8px; display: block;">VIP 土地种植（迷人藤）:</el-text>
        <el-checkbox-group v-model="shark.rule.garden_lands" class="land-grid">
          <el-checkbox :label="1" class="checkbox-zero-right land-checkbox">土地1</el-checkbox>
          <el-checkbox :label="2" class="checkbox-zero-right land-checkbox">土地2</el-checkbox>
          <el-checkbox :label="3" class="checkbox-zero-right land-checkbox">土地3</el-checkbox>
          <el-checkbox :label="4" class="checkbox-zero-right land-checkbox">土地4</el-checkbox>
          <el-checkbox :label="9" class="checkbox-zero-right land-checkbox">土地9</el-checkbox>
          <el-checkbox :label="5" class="checkbox-zero-right land-checkbox">土地5</el-checkbox>
          <el-checkbox :label="6" class="checkbox-zero-right land-checkbox">土地6</el-checkbox>
          <el-checkbox :label="7" class="checkbox-zero-right land-checkbox">土地7</el-checkbox>
          <el-checkbox :label="8" class="checkbox-zero-right land-checkbox">土地8</el-checkbox>
          <el-checkbox :label="10" class="checkbox-zero-right land-checkbox">土地10</el-checkbox>
        </el-checkbox-group>
        <div style="margin-top: 8px;">
          <el-tooltip placement="top">
          <template #content>开启后，V币不足以支撑药水费用时不会继续种植新藤</template>
          <el-checkbox v-model="shark.rule.garden_auto_calculate" label="精养模式" />
        </el-tooltip>
        </div>
        <hr style="border: none; border-top: 1px dashed; margin: 8px 0;" />
      </div>

      <div class="garden-section">
        <el-text style="margin-bottom: 8px; display: block;">不老藤冲榜:</el-text>
        <el-text type="danger">注意注意!这个功能是冲榜用的,新手玩家不要开!!!</el-text>
        <el-checkbox-group v-model="shark.rule.garden_old_lands" class="land-grid">
          <el-checkbox :label="1" class="checkbox-zero-right land-checkbox" :disabled="!shark.rule.garden_lands.includes(1)">土地1</el-checkbox>
          <el-checkbox :label="2" class="checkbox-zero-right land-checkbox" :disabled="!shark.rule.garden_lands.includes(2)">土地2</el-checkbox>
          <el-checkbox :label="3" class="checkbox-zero-right land-checkbox" :disabled="!shark.rule.garden_lands.includes(3)">土地3</el-checkbox>
          <el-checkbox :label="4" class="checkbox-zero-right land-checkbox" :disabled="!shark.rule.garden_lands.includes(4)">土地4</el-checkbox>
          <el-checkbox :label="9" class="checkbox-zero-right land-checkbox" :disabled="!shark.rule.garden_lands.includes(9)">土地9</el-checkbox>
          <el-checkbox :label="5" class="checkbox-zero-right land-checkbox" :disabled="!shark.rule.garden_lands.includes(5)">土地5</el-checkbox>
          <el-checkbox :label="6" class="checkbox-zero-right land-checkbox" :disabled="!shark.rule.garden_lands.includes(6)">土地6</el-checkbox>
          <el-checkbox :label="7" class="checkbox-zero-right land-checkbox" :disabled="!shark.rule.garden_lands.includes(7)">土地7</el-checkbox>
          <el-checkbox :label="8" class="checkbox-zero-right land-checkbox" :disabled="!shark.rule.garden_lands.includes(8)">土地8</el-checkbox>
          <el-checkbox :label="10" class="checkbox-zero-right land-checkbox" :disabled="!shark.rule.garden_lands.includes(10)">土地10</el-checkbox>
        </el-checkbox-group>
        <div style="margin-top: 8px;">
          <el-form-item label="还剩几天就要用延时药水:">
            <el-input-number v-model="shark.rule.garden_left_day_use_time_tool" :min="1" :precision="0" :controls="false" />
          </el-form-item>
          <el-form-item label="魅力值多少才不用延时药水:">
            <el-input-number v-model="shark.rule.garden_use_time_tool_until_ml" :min="300" :precision="0" :controls="false" />
          </el-form-item>
          <hr style="border: none; border-top: 1px dashed; margin: 8px 0;" />
        </div>
      </div>

      <el-form-item label="药水使用次数:">
        <el-input-number v-model="shark.rule.garden_max_count" :min="0" :precision="0" :controls="false" />
        <el-text type="danger" v-if="shark.rule.garden_max_count == 0">配置为0,表示不限制使用</el-text>
      </el-form-item>

      <el-form-item label="药水使用:">
        <div class="tool-group">
          <div class="tool-row">
            <el-checkbox v-model="shark.rule.garden_use_land_tool" label="使用土地药水" />
            <el-select v-model="shark.rule.garden_land_tool_id" :disabled="!shark.rule.garden_use_land_tool" style="width: 180px">
              <el-option label="随机颜色 V币:200" :value="-1" />
              <el-option label="顺序使用 V币:200" :value="-2" />
              <el-option v-for="tool in landTools" :label="tool.name + ' V币:' + tool.price" :value="tool.itemid" />
            </el-select>
          </div>
          <div class="tool-row">
            <el-checkbox v-model="shark.rule.garden_use_leaf_tool" label="使用花叶药水" />
            <el-select v-model="shark.rule.garden_leaf_tool_id" :disabled="!shark.rule.garden_use_leaf_tool" style="width: 180px">
              <el-option label="顺序使用 V币:200" :value="-2" />
              <el-option v-for="tool in leafTools" :label="tool.name + ' V币:' + tool.price" :value="tool.itemid" />
            </el-select>
          </div>
          <div class="tool-row">
            <el-checkbox v-model="shark.rule.garden_use_speed_tool" label="使用加速药水" />
            <el-checkbox v-model="shark.rule.garden_use_cd_tool" :disabled="!shark.rule.garden_use_speed_tool || (shark.rule.garden_max_count > 0 && shark.rule.garden_max_count <= 60)" label="使用冷却药水" />
            <el-tooltip placement="top">
              <template #content>
                当药水使用次数到达60次, 且冷却时间超过收获时间, 且超过时间小于冷却药水加速的时间,则会使用冷却药水. (保证冷却药水只用一次)
              </template>
              <el-button circle>?</el-button>
            </el-tooltip>
          </div>
        </div>
      </el-form-item>

      <el-form-item label="花园:">
        <div class="garden-group">
          <div class="garden-row">
            <el-checkbox v-model="shark.rule.garden_auto_upgrade" label="自动升级花园" />
            <el-text>至:</el-text>
            <el-input-number v-model="shark.rule.garden_upgrade_level_max" :min="0" :precision="0" :controls="false" style="width: 80px" />
            <el-text>级</el-text>
          </div>
          <div class="garden-row" :disabled="!shark.rule.garden_auto_upgrade" style="margin-left: 20px;">
            <el-text>升级后有效V币至少保留:</el-text>
            <el-input-number v-model="shark.rule.garden_save_vcoin_amount" :disabled="!shark.rule.garden_auto_upgrade" :min="0" :precision="0" :controls="false" style="width: 80px" />
            <el-tooltip placement="top">
              <template #content>有效V币数=持有V币+土地可收获V币+仓库可卖出的V币</template>
              <el-button circle>?</el-button>
            </el-tooltip>
          </div>
          <div class="garden-row">
            <el-checkbox v-model="shark.rule.garden_auto_show" label="自动展示魅力值最高的迷人藤(新手别开)" />
          </div>
        </div>
      </el-form-item>

      <el-form-item label="仓库:">
        <div class="warehouse-group">
          <div class="warehouse-row">
            <el-checkbox v-model="shark.rule.garden_auto_sale" label="自动出售花藤" />
          </div>
          <div class="warehouse-row" v-if="shark.rule.garden_auto_sale" style="margin-left: 20px;">
            <div class="warehouse-field">
              <el-text>保留数量:</el-text>
              <el-input-number v-model="shark.rule.garden_save_amount" :min="0" :precision="0" :controls="false" style="width: 80px" />
            </div>
            <div class="warehouse-field">
              <el-text>魅力值高于多少不出售:</el-text>
              <el-input-number v-model="shark.rule.garden_sale_max_ml" :min="0" :precision="0" :controls="false" style="width: 80px" />
            </div>
          </div>
        </div>
      </el-form-item>

      <el-form-item v-if="shark.debug" label="调试:">
        <el-switch v-model="shark.rule.garden_debug" active-text="打印诊断日志" />
      </el-form-item>
    </el-form>
    </template>
  </template>

  <template v-if="activeModule === 'friendFarm'">
    <el-form>
      <el-form-item label="自动为好友除虫、除草和浇水:">
        <el-switch v-model="shark.rule.friend_farm_enable" data-testid="friend-farm-toggle" />
      </el-form-item>
      <template v-if="shark.rule.friend_farm_enable">
      <el-form-item label="扫描范围:">
        <el-select
            v-model="shark.rule.friend_farm_scan_modes"
            multiple
            placeholder="无"
            size="small"
            style="width: 260px"
        >
          <el-option
              v-for="item in filteredFriendFarmScanModes"
              :key="item.value"
              :label="item.label"
              :value="item.value"
          />
        </el-select>
      </el-form-item>
      <el-form-item v-if="showFriendFarmPriorityInput" label="好友QQ:">
        <el-input
            v-model="shark.rule.friend_farm_friends"
            style="width: 260px;"
            clearable
            placeholder="QQ号（多个用非数字分隔）"
        />
      </el-form-item>
      </template>
    </el-form>
  </template>

  <template v-if="activeModule === 'jieqi'">
    <div class="enable-row">
      <span class="enable-label">☀️ 节气系统</span>
      <el-switch v-model="shark.rule.jieqi_enable" />
    </div>
    <template v-if="shark.rule.jieqi_enable">
      <div class="section-card">
        <div class="section-card-header" @click="toggleSection('jieqiBasic')">
          <span class="section-card-title">📋 基础设置</span>
          <span class="section-card-arrow" :class="{ expanded: sections.jieqiBasic }">▶</span>
        </div>
        <div class="section-card-body" v-show="sections.jieqiBasic">
          <div class="switch-row">
            <span class="switch-row-label">领取每日节气种子</span>
            <el-switch v-model="shark.rule.seed_daily" />
          </div>
          <div class="switch-row">
            <span class="switch-row-label">领取积分奖励</span>
            <el-switch v-model="shark.rule.score_reward" />
          </div>
        </div>
      </div>

      <div class="section-card">
        <div class="section-card-header" @click="toggleSection('jieqiWeek')">
          <span class="section-card-title">
            📅 周配置
            <span class="help-btn" @click.stop="jieqiWeekHelp = !jieqiWeekHelp">?</span>
          </span>
          <span class="section-card-arrow" :class="{ expanded: sections.jieqiWeek }">▶</span>
        </div>
        <div class="section-card-body" v-show="sections.jieqiWeek">
          <div v-show="jieqiWeekHelp" class="week-help">
            <div class="week-help-title">💡 周配置用法</div>
            <div class="week-help-row"><span class="week-help-key">订单类型</span><span>1 指代金币，2 指代点券，3 指代节气点</span></div>
            <div class="week-help-row"><span class="week-help-key">阳光系数</span><span>9~14 之间的整数，数值越大越稀有</span></div>
            <div class="week-help-row"><span class="week-help-key">果实末位数</span><span>订单所需果实数量的最后一位（0~9）</span></div>
            <div class="week-help-row"><span class="week-help-key">果实需求量</span><span>订单所需果实数量（>0 的整数）</span></div>
            <div class="week-help-row"><span class="week-help-key">特殊订单提交设置</span><span>必填，留空则全部放弃。例 <code>4-7=1-3|1-3=2,3</code></span></div>
            <div class="week-help-row"><span class="week-help-key">普通订单提交设置</span><span>必填，留空则全部放弃。例 <code>4-7=光:12,量:250|3=分:6</code></span></div>
            <div class="week-help-row"><span class="week-help-key">订单提交数量上限</span><span>必填，留空则不限制。例 <code>4-7=12|1,2=20|3=100</code></span></div>
            <div class="week-help-row"><span class="week-help-key">防卡单时间</span><span>到点后放弃满足提交条件但果实不足的订单。例 <code>1,2=20|3=16</code></span></div>
            <div class="week-help-row"><span class="week-help-key">注意</span><span>同时设置特殊/普通订单时，<b>所有特殊订单提交完（非刷出）</b>才会开始提交普通订单</span></div>
          </div>
          <div class="week-tabs">
            <div v-for="w in 4" :key="w" class="week-tab" :class="{ active: jieqiWeekTab === 'week' + w }" @click="jieqiWeekTab = 'week' + w">
              <span>第{{ w }}周</span>
            </div>
          </div>
          <div class="week-copy-bar" v-show="weekCopyBarExpanded">
<span style="font-size:12px;color:#909399">📋 快速复制配置：</span>
            <div style="display:flex;gap:6px;flex-wrap:wrap">
              <template v-for="w in [1,2,3,4]" :key="w">
                <el-button v-if="'week' + w !== jieqiWeekTab" size="small" plain @click="copyWeekConfig(jieqiWeekTab, 'week' + w)">
                  {{ jieqiWeekTab.replace('week', '') }}→{{ w }}
                </el-button>
              </template>
              <el-button size="small" type="primary" plain @click="copyCurrentWeekToAll()">
                {{ jieqiWeekTab.replace('week', '') }}→全部
              </el-button>
            </div>
          </div>
          <div class="week-copy-toggle" @click="weekCopyBarExpanded = !weekCopyBarExpanded">
            <span style="font-size:12px;color:#606266">{{ weekCopyBarExpanded ? '▲ 收起复制工具' : '▼ 展开复制工具' }}</span>
          </div>
          <div class="week-config-card">
            <div class="week-config-section">
              <div class="week-config-section-title">📊 基础设置</div>
              <div class="mobile-form-item">
                <label class="mobile-form-label">积分上限</label>
                <el-input-number v-model="shark.rule.weekset[jieqiWeekTab].score_limit" :min="0" :controls="false" placeholder="如 999999" style="width:100%" class="score-limit-input" />
              </div>
            </div>
            <div class="week-config-section">
              <div class="week-config-section-title">📦 订单提交</div>
              <div class="mobile-form-item">
                <label class="mobile-form-label">特殊订单提交条件</label>
                <el-input v-show="showJieqiOrderInput" v-model="shark.rule.weekset[jieqiWeekTab].special_order" placeholder="例: 1-3=1,2,3|4-7=1" />
                <div v-if="shark.rule.weekset[jieqiWeekTab].special_order" class="config-explain">
                  <span v-html="explainSpecialOrder(shark.rule.weekset[jieqiWeekTab].special_order)"></span>
                </div>
                <div class="visual-rules-block">
                  <div v-for="(r, idx) in specialOrderRules" :key="'s' + idx" class="rule-card clickable" @click="openRuleDialog('special', idx)">
                    <div class="rule-card-content">
                      <div class="rule-card-main">
                        <span class="rule-period">📅 {{ formatDaysRange(r.days) }}</span>
                        <div class="rule-types">
                          <el-tag v-for="t in r.types" :key="t" size="small" type="success">{{ typeName(t) }}类型</el-tag>
                        </div>
                      </div>
                      <div class="rule-card-delete">
                        <el-button size="small" type="danger" plain @click.stop="deleteRule('special', idx)">删除</el-button>
                      </div>
                    </div>
                  </div>
                  <el-button type="primary" plain size="small" style="width:100%;margin-top:8px" @click="openRuleDialog('special', -1)">+ 添加新规则</el-button>
                </div>
              </div>
              <div class="mobile-form-item">
                <label class="mobile-form-label">普通订单提交条件</label>
                <el-input v-show="showJieqiOrderInput" v-model="shark.rule.weekset[jieqiWeekTab].normal_order" placeholder="例: 1-7=光:9,分:1,量:1000" />
                <div v-if="shark.rule.weekset[jieqiWeekTab].normal_order" class="config-explain">
                  <span v-html="explainNormalOrder(shark.rule.weekset[jieqiWeekTab].normal_order)"></span>
                </div>
                <div class="visual-rules-block">
                  <div v-for="(r, idx) in normalOrderRules" :key="'n' + idx" class="rule-card clickable" @click="openRuleDialog('normal', idx)">
                    <div class="rule-card-content">
                      <div class="rule-card-main">
                        <span class="rule-period">📅 {{ formatDaysRange(r.days) }}</span>
                        <div class="rule-types">
                          <el-tag v-if="r.conditions.sunshine !== undefined" size="small" type="info">阳光系数 ≥ {{ r.conditions.sunshine }}</el-tag>
                          <el-tag v-if="r.conditions.lastDigit !== undefined" size="small" type="info">果实末位 ≤ {{ r.conditions.lastDigit }}</el-tag>
                          <el-tag v-if="r.conditions.amount !== undefined" size="small" type="info">需求量 ≥ {{ r.conditions.amount }}</el-tag>
                        </div>
                      </div>
                      <div class="rule-card-delete">
                        <el-button size="small" type="danger" plain @click.stop="deleteRule('normal', idx)">删除</el-button>
                      </div>
                    </div>
                  </div>
                  <el-button type="primary" plain size="small" style="width:100%;margin-top:8px" @click="openRuleDialog('normal', -1)">+ 添加新规则</el-button>
                </div>
              </div>
              <div class="mobile-form-item">
                <label class="mobile-form-label">订单提交数量上限</label>
                <el-input v-show="showJieqiOrderInput" v-model="shark.rule.weekset[jieqiWeekTab].order_submit_limit" placeholder="例: 1-7=5" />
                <div v-if="shark.rule.weekset[jieqiWeekTab].order_submit_limit" class="config-explain">
                  <span v-html="explainOrderLimit(shark.rule.weekset[jieqiWeekTab].order_submit_limit)"></span>
                </div>
                <div class="visual-rules-block">
                  <div v-for="(r, idx) in orderLimitRules" :key="'l' + idx" class="rule-card clickable" @click="openRuleDialog('limit', idx)">
                    <div class="rule-card-content">
                      <div class="rule-card-main">
                        <span class="rule-period">📅 {{ formatDaysRange(r.days) }}</span>
                        <div class="rule-types">
                          <el-tag size="small" type="warning">每天最多 {{ r.limit }} 单</el-tag>
                        </div>
                      </div>
                      <div class="rule-card-delete">
                        <el-button size="small" type="danger" plain @click.stop="deleteRule('limit', idx)">删除</el-button>
                      </div>
                    </div>
                  </div>
                  <el-button type="primary" plain size="small" style="width:100%;margin-top:8px" @click="openRuleDialog('limit', -1)">+ 添加新规则</el-button>
                </div>
              </div>
              <div class="mobile-form-item">
                <label class="mobile-form-label">防卡单时间</label>
                <el-input v-show="showJieqiOrderInput" v-model="shark.rule.weekset[jieqiWeekTab].order_abandon_when" placeholder="例: 1-7=20（20点后放弃）" />
                <div v-if="shark.rule.weekset[jieqiWeekTab].order_abandon_when" class="config-explain">
                  <span v-html="explainAbandonTime(shark.rule.weekset[jieqiWeekTab].order_abandon_when)"></span>
                </div>
                <div class="visual-rules-block">
                  <div v-for="(r, idx) in abandonTimeRules" :key="'a' + idx" class="rule-card clickable" @click="openRuleDialog('abandon', idx)">
                    <div class="rule-card-content">
                      <div class="rule-card-main">
                        <span class="rule-period">📅 {{ formatDaysRange(r.days) }}</span>
                        <div class="rule-types">
                          <el-tag size="small" type="danger">{{ r.hour }} 点后放弃</el-tag>
                        </div>
                      </div>
                      <div class="rule-card-delete">
                        <el-button size="small" type="danger" plain @click.stop="deleteRule('abandon', idx)">删除</el-button>
                      </div>
                    </div>
                  </div>
                  <el-button type="primary" plain size="small" style="width:100%;margin-top:8px" @click="openRuleDialog('abandon', -1)">+ 添加新规则</el-button>
                </div>
              </div>
            </div>
            <div class="week-config-section">
              <div class="week-config-section-title">🌾 偷取策略</div>
              <div class="mobile-form-item">
                <label class="mobile-form-label">偷取策略</label>
                <el-select v-model="shark.rule.weekset[jieqiWeekTab].steal_way">
                  <el-option label="均衡（本周4其他各2）" :value="1" />
                  <el-option label="本周优先（本周7其他各1）" :value="2" />
                  <el-option label="激进（仅本周10）" :value="3" />
                  <el-option label="自定义" :value="4" />
                </el-select>
              </div>
              <div v-if="shark.rule.weekset[jieqiWeekTab].steal_way === 4" class="steal-sub-items">
                <div v-for="(name, idx) in ['后稷赐福','神农赐福','羲和赐福','雨师赐福']" :key="idx" class="steal-sub-item">
                  <span class="steal-sub-label">{{ name }}</span>
                  <el-input-number v-model="shark.rule.weekset[jieqiWeekTab].steal_list['seed' + (idx + 1)]" :min="0" :controls="false" size="small" />
                </div>
              </div>
            </div>
          </div>
        </div>
      </div>

      <div class="section-card">
        <div class="section-card-header" @click="toggleSection('jieqiSteal')">
          <span class="section-card-title">
            🏴 偷种子
            <span class="help-btn" @click.stop="jieqiStealHelp = !jieqiStealHelp">?</span>
          </span>
          <span class="section-card-arrow" :class="{ expanded: sections.jieqiSteal }">▶</span>
        </div>
        <div class="section-card-body" v-show="sections.jieqiSteal">
          <div v-show="jieqiStealHelp" class="week-help">
            <div class="week-help-title">💡 偷种子用法</div>
            <div class="week-help-row"><span class="week-help-key">23 点停偷</span><span>23 点后系统不再触发偷种子，<b>优先保障订单提交</b></span></div>
            <div class="week-help-row"><span class="week-help-key">每日上限</span><span>每天最多偷取 10 个种子（四类分别计数）</span></div>
            <div class="week-help-row"><span class="week-help-key">优先好友</span><span>指定好友的种子优先偷取，多个 QQ 用非数字字符分隔</span></div>
            <div class="week-help-row"><span class="week-help-key">兜底时间</span><span>超过设定时间后不再限制种子品种（18~22 点可选）</span></div>
          </div>
          <div class="switch-row">
            <span class="switch-row-label">偷节气种子</span>
            <el-switch v-model="shark.rule.steal_seed" />
          </div>
          <div class="mobile-form-item mt-8">
            <label class="mobile-form-label">优先好友QQ</label>
            <el-input v-model="shark.rule.steal_friend" placeholder="QQ号（多个用非数字分隔）" />
            <div class="help-text">指定好友的种子优先偷取，多个 QQ 用非数字字符分隔</div>
          </div>
          <div class="mobile-form-item">
            <label class="mobile-form-label">兜底时间（时）</label>
            <el-select v-model="shark.rule.steal_fallback_hour">
              <el-option v-for="h in [18,19,20,21,22]" :key="h" :label="h + '点起不限品种'" :value="h" />
            </el-select>
            <div class="help-text">超过设定时间后不再限制种子品种</div>
          </div>
        </div>
      </div>

      <div class="section-card">
        <div class="section-card-header" @click="toggleSection('jieqiShop')">
          <span class="section-card-title">🛒 商店兑换</span>
          <span class="section-card-arrow" :class="{ expanded: sections.jieqiShop }">▶</span>
        </div>
        <div class="section-card-body" v-show="sections.jieqiShop">
          <div class="mobile-form-item">
            <label class="mobile-form-label">商店道具兑换</label>
            <el-select v-model="shark.rule.tool_exchange" multiple placeholder="无">
              <el-option v-for="item in tool_exchange_options" :key="item.value" :label="item.label" :value="item.value" />
            </el-select>
          </div>
          <div class="mobile-form-item">
            <label class="mobile-form-label">兑换时机</label>
            <el-select v-model="shark.rule.tool_exchange_when">
              <el-option label="每周三20:00" value="1" />
              <el-option label="活动结束当天20:00" value="2" />
            </el-select>
          </div>
        </div>
      </div>

      <div class="section-card">
        <div class="section-card-header" @click="toggleSection('jieqiSkill')">
          <span class="section-card-title">⚡ 技能升级</span>
          <span class="section-card-arrow" :class="{ expanded: sections.jieqiSkill }">▶</span>
        </div>
        <div class="section-card-body" v-show="sections.jieqiSkill">
          <div class="mobile-form-item">
            <label class="mobile-form-label">升级技能组</label>
            <el-select v-model="shark.rule.skill_upgrade" multiple placeholder="选择要升级的技能组">
              <el-option label="收获果实数量组" :value="1" />
              <el-option label="铲地获得种子概率组" :value="2" />
              <el-option label="铲地获得节气点数量组" :value="3" />
              <el-option label="铲地获得节气点概率组" :value="4" />
              <el-option label="成长速度组" :value="5" />
              <el-option label="收获经验组" :value="6" />
            </el-select>
          </div>
        </div>
      </div>
    </template>
  </template>

  <!-- 节气系统规则编辑弹窗 -->
  <el-dialog
    v-model="ruleDialogVisible"
    :title="editingDialogRuleIndex >= 0 ? '编辑规则' : '添加规则'"
    width="92%"
    :show-close="true"
    :close-on-click-modal="false"
    append-to-body
  >
    <div class="rule-dialog-body">
      <div class="rule-dialog-section">
        <label class="mobile-form-label">选择周期</label>
        <el-checkbox-group v-model="ruleFormDays" style="display:flex;flex-wrap:wrap;gap:6px">
          <el-checkbox-button v-for="d in 7" :key="d" :value="d">{{ dayName(d) }}</el-checkbox-button>
        </el-checkbox-group>
      </div>
      <div v-if="editingRuleType === 'special'" class="rule-dialog-section">
        <label class="mobile-form-label">订单类型</label>
        <el-checkbox-group v-model="ruleFormTypes" style="display:flex;flex-direction:column;gap:6px">
          <el-checkbox :value="1">金币类型</el-checkbox>
          <el-checkbox :value="2">点券类型</el-checkbox>
          <el-checkbox :value="3">节气点类型</el-checkbox>
        </el-checkbox-group>
      </div>
      <div v-else-if="editingRuleType === 'normal'" class="rule-dialog-section">
        <label class="mobile-form-label">提交条件（至少一个）</label>
        <div style="display:flex;flex-direction:column;gap:8px">
          <div class="rule-dialog-cond-row">
            <span class="rule-dialog-cond-label">阳光系数</span>
            <span class="rule-dialog-cond-op">≥</span>
            <el-input-number v-model="ruleFormConditions.sunshine" :min="9" :max="14" :controls="false" placeholder="9~14" size="small" style="width:90px" />
          </div>
          <div class="rule-dialog-cond-row">
            <span class="rule-dialog-cond-label">果实末位</span>
            <span class="rule-dialog-cond-op">≤</span>
            <el-input-number v-model="ruleFormConditions.lastDigit" :min="0" :max="9" :controls="false" placeholder="0~9" size="small" style="width:90px" />
          </div>
          <div class="rule-dialog-cond-row">
            <span class="rule-dialog-cond-label">果实需求量</span>
            <span class="rule-dialog-cond-op">≥</span>
            <el-input-number v-model="ruleFormConditions.amount" :min="1" :controls="false" placeholder=">0" size="small" style="width:90px" />
          </div>
        </div>
      </div>
      <div v-else-if="editingRuleType === 'limit'" class="rule-dialog-section">
        <label class="mobile-form-label">每天提交上限</label>
        <div style="display:flex;align-items:center;gap:6px">
          <span style="font-size:13px;color:#606266">最多</span>
          <el-input-number v-model="ruleFormLimit" :min="1" :controls="false" size="small" style="width:90px" />
          <span style="font-size:13px;color:#606266">单</span>
        </div>
      </div>
      <div v-else-if="editingRuleType === 'abandon'" class="rule-dialog-section">
        <label class="mobile-form-label">防卡单时间点</label>
        <div style="display:flex;align-items:center;gap:6px">
          <el-input-number v-model="ruleFormHour" :min="0" :max="23" :controls="false" size="small" style="width:90px" />
          <span style="font-size:13px;color:#606266">点后放弃果实不足的订单</span>
        </div>
      </div>
    </div>
    <template #footer>
      <div style="display:flex;gap:8px">
        <el-button style="flex:1" @click="ruleDialogVisible = false">取消</el-button>
        <el-button type="primary" style="flex:1" @click="saveRule">确定</el-button>
      </div>
    </template>
  </el-dialog>

  <!-- 自定义确认弹窗 -->
  <el-dialog v-model="confirmDialogVisible" :title="confirmDialogTitle" width="360px" :close-on-click-modal="false" :show-close="false" append-to-body>
    <div style="display:flex;align-items:center;gap:10px;margin-bottom:4px">
      <i class="el-icon--warning" style="color:#e6a23c;font-size:24px">⚠</i>
      <span style="font-size:14px;color:#606266">{{ confirmDialogMessage }}</span>
    </div>
    <template #footer>
      <el-button @click="onConfirmDialogCancel">取消</el-button>
      <el-button type="primary" @click="onConfirmDialogOk">确定</el-button>
    </template>
  </el-dialog>

  <template v-if="activeModule === 'xiaoxian'">
    <div style="margin-bottom:8px"><el-text>启用:</el-text>
      <el-switch v-model="shark.rule.xiaoxian_enable" />
    </div>
    <template v-if="shark.rule.xiaoxian_enable">
    <el-form>
      <el-form-item label="功能选择:">
        <el-select v-model="shark.rule.xiaoxian_modules" multiple style="width:250px">
          <el-option label="供奉小仙" :value="1" />
          <el-option label="收取俸禄" :value="2" />
        </el-select>
      </el-form-item>
      <el-form-item label="供奉哪些小仙:">
        <el-select v-model="shark.rule.xiaoxian_dedicate" multiple style="width:250px">
          <el-option label="小仙女" :value="1" />
          <el-option label="土地公" :value="2" />
          <el-option label="财神爷" :value="3" />
          <el-option label="仙皇" :value="4" />
        </el-select>
      </el-form-item>
      <el-form-item label="添加好友策略:">
        <el-select v-model="shark.rule.xiaoxian_add_friends" multiple style="width:250px">
          <el-option label="不添加" :value="0" />
          <el-option label="有小仙女" :value="1" />
          <el-option label="有土地公" :value="2" />
          <el-option label="有财神爷" :value="3" />
          <el-option label="有仙皇" :value="4" />
        </el-select>
      </el-form-item>
      <el-form-item label="添加间隔时间(秒):">
        <el-input-number v-model="shark.rule.xiaoxian_interval" :min="60" :controls="false" style="width:150px" />
      </el-form-item>
      <el-form-item label="异常好友处理:">
        <el-checkbox v-model="shark.rule.xiaoxian_delete_friend" label="供奉提示非互为好友时自动删除该好友" />
      </el-form-item>
    </el-form>
    </template>
  </template>

  <template v-if="activeModule === 'developer'">
    <div class="developer-section">
      <el-text class="developer-section-title">各模块功能开关</el-text>
      <el-form>
        <el-form-item label="农场种植:">
          <el-switch v-model="shark.rule.farm_enable" data-testid="developer-farm-toggle" />
        </el-form-item>
        <el-form-item label="VIP 花园:">
          <el-switch v-model="shark.rule.garden_enable" data-testid="developer-garden-toggle" />
        </el-form-item>
        <el-form-item label="节气系统:">
          <el-switch v-model="shark.rule.jieqi_enable" data-testid="developer-jieqi-toggle" />
        </el-form-item>
        <el-form-item label="小仙:">
          <el-switch v-model="shark.rule.xiaoxian_enable" data-testid="developer-xiaoxian-toggle" />
        </el-form-item>
        <el-form-item label="好友农场扫描间隔:">
          <el-input-number
              v-model="shark.rule.friend_farm_interval"
              :min="60"
              :precision="0"
              :controls="false"
              style="width: 150px"
              data-testid="developer-friend-farm-interval"
          />
          <el-text style="margin-left: 6px;">秒</el-text>
        </el-form-item>
        <el-form-item label="好友农场显示全量好友:">
           <el-switch v-model="shark.rule.friend_farm_show_all" data-testid="developer-friend-farm-show-all" />
         </el-form-item>
         <el-form-item label="节气订单提交原始输入框:">
           <el-switch v-model="showJieqiOrderInput" />
         </el-form-item>
      </el-form>
      <el-divider style="margin:12px 0" />
      <el-text class="developer-section-title">农场模块快捷操作</el-text>
      <div style="display:flex;gap:8px;margin-top:8px">
        <el-button size="small" @click="toggleAllSections(true)" plain>展开全部</el-button>
        <el-button size="small" @click="toggleAllSections(false)" plain>收缩全部</el-button>
      </div>
    </div>
  </template>

<!-- 种子选择器弹窗 -->
        <el-dialog v-model="seedSelectorVisible" title="种植规则" :fullscreen="true" :close-on-click-modal="false" class="seed-dialog">
          <div class="seed-dialog-body seed-dialog-body-new">
            <!-- 土地范围 -->
            <div class="seed-dialog-section">
              <label class="seed-dialog-label">🚜 土地范围</label>
              <div class="land-range-row">
                <el-input-number v-model="landStart" :min="1" :max="landMax" :controls="false" style="width: 80px" placeholder="起始" />
                <span style="margin: 0 8px">至</span>
                <el-input-number v-model="landEnd" :min="1" :max="landMax" :controls="false" style="width: 80px" placeholder="结束" />
              </div>
            </div>

            <!-- 已选种子 -->
            <div class="seed-dialog-section">
              <label class="seed-dialog-label">🌱 已选种子（点击可移除，上下拖动排序）</label>
              <div class="selected-seeds-list">
                <div v-for="(seed, si) in selectedSeeds" :key="si" class="selected-seed-item">
                  <span class="seed-priority">{{ si + 1 }}</span>
                  <span class="seed-name">{{ getSeedDisplayName(seed) }}</span>
                  <span class="seed-actions">
                    <el-button size="small" :disabled="si === 0" @click="moveSeedUp(si)" style="padding: 2px 6px">↑</el-button>
                    <el-button size="small" :disabled="si === selectedSeeds.length - 1" @click="moveSeedDown(si)" style="padding: 2px 6px">↓</el-button>
                  </span>
                  <el-button size="small" type="danger" plain @click="removeSelectedSeed(seed)" style="padding:2px 6px;min-height:22px">删除</el-button>
                </div>
                <div v-if="selectedSeeds.length === 0" style="color: #999; font-size: 13px; padding: 8px 0">
                  请从下方选择种子分类或搜索具体种子
                </div>
              </div>
            </div>

            <!-- 种子选择 Tab -->
            <div class="seed-dialog-section">
              <label class="seed-dialog-label">🌱 选择种子</label>
              <el-tabs v-model="seedFilterCategory" class="seed-tabs">
                <el-tab-pane label="智能策略" name="category">
                  <div class="category-buttons">
                    <el-button
                      v-for="cat in seedCategories" :key="cat.key"
                      :type="selectedSeeds.includes(cat.key) ? 'primary' : 'default'"
                      size="small"
                      @click="toggleSeedCategory(cat.key)"
                    >
                      {{ cat.key }} {{ cat.label }}
                    </el-button>
                  </div>
                </el-tab-pane>
                <el-tab-pane label="自选种子" name="search">
                  <el-input
                    v-model="seedSearchText"
                    placeholder="输入种子名称或 ID 搜索..."
                    clearable
                    style="margin-bottom: 8px"
                  />
                  <div class="crop-search-results">
                    <div
                      v-for="crop in filteredCrops.slice(0, 50)" :key="crop.id"
                      class="crop-search-item"
                      :class="{ 'crop-selected': selectedSeeds.includes(String(crop.id)) }"
                      @click="toggleSpecificSeed(crop.id)"
                    >
                      <el-checkbox :model-value="selectedSeeds.includes(String(crop.id))" style="pointer-events:none" />
                      <span class="crop-name">{{ crop.name || ('种子' + crop.id) }}</span>
                      <span class="crop-id">ID:{{ crop.id }}</span>
                      <span v-if="crop.isRed !== undefined" class="crop-level-badge" :class="getLandLevelClass(crop.isRed)">
                        {{ getLandLevelLabel(crop.isRed) }}
                      </span>
                    </div>
                    <div v-if="filteredCrops.length === 0 && seedSearchText" style="color: #999; padding: 8px">
                      未找到匹配的种子，可以直接输入种子ID编号
                    </div>
                  </div>
                </el-tab-pane>
              </el-tabs>
            </div>
          </div>

          <template #footer>
            <el-button @click="seedSelectorVisible = false; vipEditing = false">取消</el-button>
            <el-button type="primary" @click="confirmSeedSelector">确认</el-button>
          </template>
        </el-dialog>

  <template v-if="activeModule === 'changelog'">
    <div class="changelog-timeline">
      <div class="tl-item">
        <div class="tl-dot"></div>
        <div class="tl-content">
          <div class="tl-ver">
            <span class="tl-ver-left">v0.7.5</span>
            <span class="tl-ver-right">2026-06-18</span>
            <span class="tl-version-code">{{ versionCode }}</span>
          </div>
          <div class="tl-body">
            <el-text size="small" type="info">· 修正节气特殊订单类型值与中文标签错误</el-text><br>
          </div>
        </div>
      </div>
      <div class="tl-item">
        <div class="tl-dot"></div>
        <div class="tl-content">
          <div class="tl-ver">
            <span class="tl-ver-left">v0.7.4</span>
            <span class="tl-ver-right">2026-06-16</span>
            
          </div>
          <div class="tl-body">
            <el-text size="small" type="info">· 节气系统规则页 UI 重写为卡片式可折叠设计</el-text><br>
            <el-text size="small" type="info">· 周配置新增可视化规则列表、弹窗编辑、批量复制</el-text><br>
          </div>
        </div>
      </div>
      <div class="tl-item">
        <div class="tl-dot"></div>
        <div class="tl-content">
          <div class="tl-ver">
            <span class="tl-ver-left">v0.7.3</span>
            <span class="tl-ver-right">2026-06-11</span>
          </div>
          <div class="tl-body">
            <el-text size="small" type="info">· VIP 土地支持延迟收获</el-text><br>
            <el-text size="small" type="info">· 移除延迟收获和施肥季数上限</el-text><br>
          </div>
        </div>
      </div>
      <div class="tl-item">
        <div class="tl-dot"></div>
        <div class="tl-content">
          <div class="tl-ver">
            <span class="tl-ver-left">v0.7.2</span>
            <span class="tl-ver-right">2026-06-11</span>
          </div>
          <div class="tl-body">
            <el-text size="small" type="info">· 规则页农场种植模块 UI 重写为移动端卡片式设计</el-text><br>
          </div>
        </div>
      </div>
      <div class="tl-item">
        <div class="tl-dot"></div>
        <div class="tl-content">
          <div class="tl-ver">
            <span class="tl-ver-left">v0.7.1</span>
            <span class="tl-ver-right">2026-06-10</span>
          </div>
          <div class="tl-body">
            <el-text size="small" type="info">· 优化延迟收货功能</el-text>
          </div>
        </div>
      </div>
      <div class="tl-item">
        <div class="tl-dot"></div>
        <div class="tl-content">
          <div class="tl-ver">
            <span class="tl-ver-left">v0.7.0</span>
            <span class="tl-ver-right">2026-06-10</span>
          </div>
          <div class="tl-body">
            <el-text size="small" type="info">· 新增好友农场模块：自动为好友除虫、除草、浇水</el-text><br>
            <el-text size="small" type="info">· 恢复农场种植延迟收获配置项</el-text>
          </div>
        </div>
      </div>
      <div class="tl-item">
        <div class="tl-dot"></div>
        <div class="tl-content">
          <div class="tl-ver">
            <span class="tl-ver-left">v0.6.4</span>
            <span class="tl-ver-right">2026-06-09</span>
          </div>
          <div class="tl-body">
            <el-text size="small" type="info">· 节气系统偷取种子功能优化</el-text>
          </div>
        </div>
      </div>
      <div class="tl-item">
        <div class="tl-dot"></div>
        <div class="tl-content">
          <div class="tl-ver">
            <span class="tl-ver-left">v0.6.3</span>
            <span class="tl-ver-right">2026-06-09</span>
          </div>
          <div class="tl-body">
            <el-text size="small" type="info">· 节气系统订单提交和偷取种子功能优化</el-text>
          </div>
        </div>
      </div>
      <div class="tl-item">
        <div class="tl-dot"></div>
        <div class="tl-content">
          <div class="tl-ver">
            <span class="tl-ver-left">v0.6.2</span>
            <span class="tl-ver-right">2026-06-09</span>
          </div>
          <div class="tl-body">
            <el-text size="small" type="info">· 农场种植页合并普通土地和 VIP 土地种植设置</el-text><br>
            <el-text size="small" type="info">· VIP 花园页新增 VIP 土地配置冲突提示</el-text><br>
            <el-text size="small" type="info">· 修复小仙到期时间显示错误</el-text>
          </div>
        </div>
      </div>
      <div class="tl-item">
        <div class="tl-dot"></div>
        <div class="tl-content">
          <div class="tl-ver">
            <span class="tl-ver-left">v0.6.1</span>
            <span class="tl-ver-right">2026-06-08</span>
          </div>
          <div class="tl-body">
            <el-text size="small" type="info">· 智能策略新增本期高级种子</el-text><br>
            <el-text size="small" type="info">· 节气偷种子策略支持按周配置</el-text><br>
            <el-text size="small" type="info">· 施肥规则合并为一组规则列表</el-text><br>
            <el-text size="small" type="info">· 阶段施肥最后阶段按收获前策略触发</el-text><br>
            <el-text size="small" type="info">· 修复自定义偷取配置缺失时报错</el-text>
          </div>
        </div>
      </div>
      <div class="tl-item">
        <div class="tl-dot"></div>
        <div class="tl-content">
          <div class="tl-ver">
            <span class="tl-ver-left">v0.6.0</span>
            <span class="tl-ver-right">2026-06-04</span>
          </div>
          <div class="tl-body">
            <el-text size="small" type="info">· 新增节气系统和小仙模块</el-text>
          </div>
        </div>
      </div>
      <div class="tl-item">
        <div class="tl-dot"></div>
        <div class="tl-content">
          <div class="tl-ver"><span class="tl-ver-left">v0.5.0</span><span class="tl-ver-right">2026-06-03</span></div>
          <div class="tl-body"><el-text size="small" type="info">· VIP 土地播种、收获普通种子</el-text></div>
        </div>
      </div>
      <div class="tl-item">
        <div class="tl-dot"></div>
        <div class="tl-content">
          <div class="tl-ver"><span class="tl-ver-left">v0.4.4</span><span class="tl-ver-right">2026-06-02</span></div>
          <div class="tl-body"><el-text size="small" type="info">· 牧草铲除失败自动重试，避免土地最终种上牧草</el-text></div>
        </div>
      </div>
      <div class="tl-item">
        <div class="tl-dot"></div>
        <div class="tl-content">
          <div class="tl-ver"><span class="tl-ver-left">v0.4.3</span><span class="tl-ver-right">2026-05-29</span></div>
          <div class="tl-body"><el-text size="small" type="info">· 修正土地药水逻辑</el-text><br><el-text size="small" type="info">· 更新日志改为时间轴样式</el-text></div>
        </div>
      </div>
      <div class="tl-item">
        <div class="tl-dot"></div>
        <div class="tl-content">
          <div class="tl-ver"><span class="tl-ver-left">v0.4.2</span><span class="tl-ver-right">2026-05-28</span></div>
          <div class="tl-body"><el-text size="small" type="info">· 面板页农场列表新增施肥状态列</el-text></div>
        </div>
      </div>
      <div class="tl-item">
        <div class="tl-dot"></div>
        <div class="tl-content">
          <div class="tl-ver"><span class="tl-ver-left">v0.4.1</span><span class="tl-ver-right">2026-05-28</span></div>
          <div class="tl-body">
            <el-text size="small" type="info">· 施肥规则简化为「土地:季数=化肥」和「土地:季数:阶段=化肥」，去掉种子限制</el-text><br>
            <el-text size="small" type="info">· 新增种子选择器弹窗：分类选择、名称/ID搜索、优先级排序</el-text>
          </div>
        </div>
      </div>
      <div class="tl-item">
        <div class="tl-dot"></div>
        <div class="tl-content">
          <div class="tl-ver"><span class="tl-ver-left">v0.4.0</span><span class="tl-ver-right">2026-05-27</span></div>
          <div class="tl-body">
            <el-text size="small" type="info">· 新增收获前施肥：剩余时间 ≤ 化肥缩时即施肥</el-text><br>
            <el-text size="small" type="info">· 种植设置支持多备用种子（逗号分隔）</el-text>
          </div>
        </div>
      </div>
      <div class="tl-item">
        <div class="tl-dot"></div>
        <div class="tl-content">
          <div class="tl-ver"><span class="tl-ver-left">v0.3.2</span><span class="tl-ver-right">2026-05-27</span></div>
          <div class="tl-body"><el-text size="small" type="info">· 未勾选土地的成熟迷人藤照常收获，停耕不停收</el-text></div>
        </div>
      </div>
      <div class="tl-item">
        <div class="tl-dot"></div>
        <div class="tl-content">
          <div class="tl-ver"><span class="tl-ver-left">v0.3.1</span><span class="tl-ver-right">2026-05-25</span></div>
          <div class="tl-body">
            <el-text size="small" type="info">· 修复花园模块自动买种失败的问题</el-text><br>
            <el-text size="small" type="info">· 修复花园面板展开详情自动缩回的问题</el-text><br>
            <el-text size="small" type="info">· 修复花园面板卡"正在同步"的问题</el-text>
          </div>
        </div>
      </div>
      <div class="tl-item">
        <div class="tl-dot"></div>
        <div class="tl-content">
          <div class="tl-ver"><span class="tl-ver-left">v0.3.0</span><span class="tl-ver-right">2026-05-25</span></div>
          <div class="tl-body"><el-text size="small" type="info">· 新增花园（VIP土地），基于`养鲨鱼的高哥`的`花园`插件</el-text></div>
        </div>
      </div>
      <div class="tl-item">
        <div class="tl-dot"></div>
        <div class="tl-content">
          <div class="tl-ver"><span class="tl-ver-left">v0.2.1</span><span class="tl-ver-right">2026-05-24</span></div>
          <div class="tl-body">
            <el-text size="small" type="info">· 降低内存占用</el-text><br>
            <el-text size="small" type="info">· 修复挖地后刷经验最后没有铲除牧草</el-text>
          </div>
        </div>
      </div>
      <div class="tl-item">
        <div class="tl-dot"></div>
        <div class="tl-content">
          <div class="tl-ver"><span class="tl-ver-left">v0.2.0</span><span class="tl-ver-right">2026-05-23</span></div>
          <div class="tl-body"><el-text size="small" type="info">· 新增牧草刷经验</el-text></div>
        </div>
      </div>
    </div>
  </template>

  <el-text v-if="shark.debug">{{ shark.rule }}</el-text>
</template>

<style>
/* ===== 布局卡片 ===== */
.section-card { background: #fff; border-radius: 8px; margin-bottom: 12px; overflow: hidden; border: 1px solid #dcdfe6; box-shadow: 0 4px 14px rgba(0,0,0,0.07); }
.section-card-header {
  display: flex; align-items: center; justify-content: space-between;
  padding: 12px 14px; cursor: pointer; -webkit-tap-highlight-color: transparent;
  user-select: none;
}
.section-card-header:active { background: #f5f7fa; }
.section-card-title { font-size: 14px; font-weight: 600; color: #303133; display: flex; align-items: center; gap: 6px; }
.section-card-arrow { font-size: 12px; color: #c0c4cc; transition: transform 0.2s; flex-shrink: 0; }
.section-card-arrow.expanded { transform: rotate(90deg); }
.section-card-body { padding: 0 14px 14px; }

/* ===== 启用开关行 ===== */
.enable-row {
  display: flex; align-items: center; justify-content: space-between;
  padding: 10px 12px; background: #fff; border-radius: 8px;
  margin-bottom: 12px; border: 1px solid #dcdfe6; box-shadow: 0 4px 14px rgba(0,0,0,0.07);
}
.enable-label { font-size: 15px; font-weight: 500; color: #303133; }

/* ===== 开关+文字行 ===== */
.switch-row {
  display: flex; align-items: center; justify-content: space-between;
  padding: 10px 0; border-bottom: 1px solid #e4e7ed;
}
.switch-row:last-child { border-bottom: none; }
.switch-row-label { font-size: 14px; color: #303133; flex: 1; line-height: 1.4; }

/* ===== 表单项 ===== */
.mobile-form-item { margin-bottom: 14px; }
.mobile-form-item:last-child { margin-bottom: 0; }
.mobile-form-label { font-size: 13px; color: #606266; margin-bottom: 6px; display: block; line-height: 1.4; }
.mobile-form-control { width: 100%; }

/* ===== 提示信息 ===== */
.warning-tip { background: #fdf6ec; border: 1px solid #faecd8; border-radius: 6px; padding: 8px 12px; font-size: 12px; color: #e6a23c; margin-bottom: 12px; line-height: 1.5; }
.danger-tip { background: #fef0f0; border: 1px solid #fde2e2; border-radius: 6px; padding: 8px 12px; font-size: 12px; color: #f56c6c; margin-bottom: 12px; line-height: 1.5; }
.help-text { font-size: 12px; color: #909399; margin-top: 4px; line-height: 1.4; }

/* ===== Segmented Bar ===== */
.segment-bar { display: flex; background: #f2f3f5; border-radius: 6px; padding: 2px; margin-bottom: 12px; }
.segment-item {
  flex: 1; text-align: center; padding: 6px 0; font-size: 13px; color: #606266;
  border-radius: 4px; cursor: pointer; transition: all 0.15s; -webkit-tap-highlight-color: transparent;
}
.segment-item.active { background: #fff; color: #409eff; font-weight: 500; box-shadow: 0 1px 2px rgba(0,0,0,0.06); }

/* ===== 种植设置 — 统计栏 ===== */
.plant-summary { display: flex; gap: 8px; margin-bottom: 12px; }
.plant-summary-item { flex: 1; background: #fff; border-radius: 8px; padding: 10px 12px; text-align: center; border: 1px solid #dcdfe6; box-shadow: 0 4px 14px rgba(0,0,0,0.07); }
.plant-summary-num { font-size: 18px; font-weight: 700; color: #409eff; line-height: 1.3; }
.plant-summary-label { font-size: 11px; color: #909399; margin-top: 1px; }

/* ===== 种植规则卡片（新设计） ===== */
.plant-rule-card { position: relative; display: flex; background: #fff; border: 1px solid #dcdfe6; border-radius: 10px; margin-bottom: 10px; overflow: hidden; transition: box-shadow 0.2s; box-shadow: 0 3px 10px rgba(0,0,0,0.06); }
.plant-rule-card:hover { box-shadow: 0 3px 12px rgba(0,0,0,0.06); }
.plant-rule-accent { width: 5px; flex-shrink: 0; align-self: stretch; }
.plant-rule-accent.farm { background: linear-gradient(180deg, #409eff, #79bbff); }
.plant-rule-accent.vip { background: linear-gradient(180deg, #e6a23c, #f3d19e); }
.plant-rule-body { flex: 1; padding: 12px 14px; min-width: 0; }
.plant-rule-top { display: flex; align-items: center; gap: 8px; margin-bottom: 8px; }
.plant-rule-land-badge { display: inline-flex; align-items: center; gap: 4px; background: #ecf5ff; border: 1px solid #d9ecff; border-radius: 6px; padding: 4px 10px; cursor: pointer; transition: background 0.15s; flex-shrink: 0; }
.plant-rule-land-badge:hover { background: #d9ecff; }
.plant-rule-land-badge.vip { background: #fdf6ec; border-color: #faecd8; }
.plant-rule-land-icon { font-size: 13px; color: #409eff; }
.plant-rule-land-badge.vip .plant-rule-land-icon { color: #e6a23c; }
.plant-rule-land-text { font-size: 13px; font-weight: 600; color: #409eff; }
.plant-rule-land-badge.vip .plant-rule-land-text { color: #e6a23c; }
.plant-rule-seeds { display: flex; flex-wrap: wrap; gap: 5px; flex: 1; min-width: 0; }
.plant-seed-tag { display: inline-flex; align-items: center; padding: 2px 10px; border-radius: 4px; font-size: 12px; font-weight: 500; line-height: 1.6; cursor: pointer; transition: all 0.15s; white-space: nowrap; }
.plant-seed-tag.cat { background: #ecf5ff; color: #409eff; border: 1px solid #d9ecff; }
.plant-seed-tag.cat:hover { background: #d9ecff; }
.plant-seed-tag.specific { background: #f0f9eb; color: #67c23a; border: 1px solid #e1f3d8; }
.plant-seed-tag.specific:hover { background: #e1f3d8; }
.plant-rule-bottom { display: flex; align-items: center; justify-content: space-between; padding-top: 8px; border-top: 1px solid #e4e7ed; }
.plant-rule-land-info { font-size: 11px; color: #c0c4cc; }
.plant-rule-del-btn { flex-shrink: 0; }
.plant-add-btn { display: flex; align-items: center; justify-content: center; gap: 6px; width: 100%; padding: 12px 0; border: 2px dashed #dcdfe6; border-radius: 10px; background: transparent; color: #909399; font-size: 14px; cursor: pointer; transition: all 0.2s; -webkit-tap-highlight-color: transparent; }
.plant-add-btn:hover { border-color: #409eff; color: #409eff; background: rgba(64,158,255,0.04); }
.plant-add-btn:active { transform: scale(0.98); }
.plant-empty { text-align: center; padding: 24px 0; color: #c0c4cc; font-size: 13px; }
.plant-empty-icon { font-size: 36px; line-height: 1; margin-bottom: 8px; opacity: 0.5; }

/* ===== 施肥规则卡片 ===== */
.fertilize-card {
  background: #f8f9fb; border: 1px solid #dcdfe6; border-radius: 8px;
  padding: 10px 12px; margin-bottom: 8px;
}
.fertilize-row { display: flex; align-items: center; gap: 8px; margin-bottom: 8px; }
.fertilize-row:last-child { margin-bottom: 0; }
.fertilize-label { font-size: 12px; color: #909399; min-width: 28px; white-space: nowrap; }
.fertilize-row .el-select { flex: 1; }
.fertilize-range-field {
  display: grid; grid-template-columns: minmax(0, 1fr) auto minmax(0, 1fr);
  gap: 6px; align-items: end; flex: 1; min-width: 0;
}
.fertilize-range-input { min-width: 0; }
.fertilize-range-separator { color: #c0c4cc; line-height: 32px; }
.fertilize-number { width: 100%; }
.fertilize-row-range.is-disabled {
  opacity: 0.45; pointer-events: none; user-select: none;
}
.disabled-hint { font-size: 11px; color: #c0c4cc; flex: 1; display: flex; align-items: center; min-width: 0; }

/* ===== 种子选择器弹窗（新设计） ===== */
.seed-dialog-body-new { display: flex; flex-direction: column; gap: 20px; padding: 0 4px; }
.seed-dialog-section { display: flex; flex-direction: column; gap: 8px; }
.seed-dialog-section-label { font-size: 14px; font-weight: 600; color: #303133; display: flex; align-items: center; gap: 6px; }
.land-range-row { display: flex; align-items: center; gap: 8px; }
.land-range-row .el-input-number { width: 88px; }
.land-range-row .el-input { width: 88px; }
.land-range-to { color: #c0c4cc; font-size: 13px; }
.selected-seeds-list { display: flex; flex-direction: column; gap: 6px; }
.selected-seed-item { display: flex; align-items: center; gap: 10px; padding: 8px 12px; background: #f0f9eb; border: 1px solid #e1f3d8; border-radius: 8px; }
.selected-seed-item.cat-type { background: #ecf5ff; border-color: #d9ecff; }
.seed-priority { display: inline-flex; align-items: center; justify-content: center; width: 22px; height: 22px; border-radius: 50%; background: #67c23a; color: #fff; font-size: 12px; font-weight: 700; flex-shrink: 0; }
.seed-priority.cat-pri { background: #409eff; }
.seed-name { flex: 1; font-size: 13px; color: #303133; font-weight: 500; }
.seed-actions { display: flex; gap: 4px; }
.category-buttons { display: flex; flex-wrap: wrap; gap: 8px; }
.category-btn { padding: 8px 16px; border-radius: 8px; border: 1px solid #dcdfe6; background: #fff; font-size: 13px; color: #606266; cursor: pointer; transition: all 0.15s; -webkit-tap-highlight-color: transparent; }
.category-btn:hover { border-color: #409eff; color: #409eff; }
.category-btn.active { background: #ecf5ff; border-color: #409eff; color: #409eff; font-weight: 500; }

/* ===== 通用工具类 ===== */
.mt-8 { margin-top: 8px; }
.mt-12 { margin-top: 12px; }
.mb-8 { margin-bottom: 8px; }
.mb-12 { margin-bottom: 12px; }
.el-select { width: 100%; }

/* ===== 以下为其他模块保留样式 ===== */

/* Garden styles */
.land-grid { display: grid; grid-template-columns: repeat(5, auto); gap: 6px; }
.garden-conflict-tip { margin-bottom: 12px; max-width: 520px; }
.land-checkbox { border: 1px solid #dcdfe6; border-radius: 4px; padding: 2px 6px; }
.checkbox-zero-right { margin-right: 0; }
.tool-group, .garden-group, .warehouse-group { display: flex; flex-direction: column; gap: 4px; }
.tool-row, .garden-row, .warehouse-row { display: flex; align-items: center; gap: 8px; margin-bottom: 4px; flex-wrap: wrap; }
.warehouse-field { display: flex; align-items: center; gap: 4px; margin-right: 12px; }

/* Seed dialog - crop search */
.seed-tabs .el-tabs__nav { justify-content: flex-start !important; }
.seed-tabs .el-tab-pane { text-align: left; }
.seed-tabs .el-tabs__content { text-align: left; }
.category-buttons .el-button { margin-left: 0 !important; }
.crop-search-results { max-height: 260px; overflow-y: auto; border: 1px solid #e4e7ed; border-radius: 4px; }
.crop-search-item { display: flex; align-items: center; gap: 8px; padding: 8px 12px; cursor: pointer; border-bottom: 1px solid #e4e7ed; font-size: 13px; }
.crop-search-item:hover { background: #f5f7fa; }
.crop-selected { background: #ecf5ff; }
.crop-name { color: #303133; }
.crop-id { color: #909399; font-size: 12px; }
.crop-level-badge { margin-left: auto; padding: 1px 6px; border-radius: 3px; font-size: 11px; color: #fff; }
.level-normal { background: #909399; }
.level-red { background: #e6a23c; }
.level-black { background: #303133; }
.level-gold { background: #f56c6c; }
.level-purple { background: #9b59b6; }
.level-blue { background: #409eff; }
.level-diamond { background: #67c23a; }

/* Changelog timeline */
.changelog-timeline { border-left: 2px solid #e4e7ed; margin-left: 6px; padding-left: 18px; }
.tl-item { position: relative; padding-bottom: 14px; }
.tl-item:last-child { padding-bottom: 0; }
.tl-dot { position: absolute; left: -23px; top: 4px; width: 8px; height: 8px; border-radius: 50%; background: #e4e7ed; }
.tl-item:first-child .tl-dot { background: #409eff; }
.tl-dot-major { background: #67c23a; }
.tl-ver { display: flex; align-items: center; font-size: 13px; margin-bottom: 2px; }
.tl-ver-left { margin-right: 8px; color: #409eff; font-weight: 500; }
.tl-ver-right { font-size: 12px; color: #909399; font-weight: 400; }
.tl-version-code { margin-left: auto; font-size: 12px; color: #909399; font-weight: 400; }
.tl-body { line-height: 1.6; }

/* Developer form items */
.el-form-item { margin-bottom: 8px; }


/* ===== 节气系统 — 帮助按钮 ===== */
.help-btn {
  display: inline-flex; align-items: center; justify-content: center;
  width: 16px; height: 16px; border-radius: 50%; border: 1px solid #dcdfe6;
  font-size: 10px; color: #909399; cursor: pointer; margin-left: 4px; flex-shrink: 0;
}

/* ===== 节气系统 — 帮助信息块 ===== */
.week-help {
  background: #f0f9eb; border: 1px solid #e1f3d8; border-radius: 6px;
  padding: 10px 12px; margin-bottom: 12px; line-height: 1.6;
}
.week-help-title { font-size: 13px; font-weight: 600; color: #2c8a3e; margin-bottom: 6px; }
.week-help-row { font-size: 12px; color: #606266; margin-bottom: 4px; display: flex; gap: 6px; }
.week-help-row:last-child { margin-bottom: 0; }
.week-help-key { color: #303133; font-weight: 500; flex-shrink: 0; }
.week-help code { background: #fff; border: 1px solid #e4e7ed; border-radius: 3px; padding: 1px 5px; font-size: 12px; font-weight: 500; color: #c25d10; }

/* ===== 节气系统 — 周切换栏 ===== */
.week-tabs { display: flex; gap: 6px; margin-bottom: 12px; }
.week-tab {
  flex: 1; text-align: center; padding: 6px 0; font-size: 13px;
  border: 1px solid #dcdfe6; border-radius: 6px; cursor: pointer;
  transition: all 0.15s; -webkit-tap-highlight-color: transparent;
}
.week-tab.active { background: #409eff; border-color: #409eff; color: #fff; }

/* ===== 节气系统 — 批量复制工具栏 ===== */
.week-copy-bar {
  display: flex; flex-direction: column; gap: 8px; padding: 10px 12px;
  background: #f0f9eb; border: 1px solid #e1f3d8; border-radius: 6px; margin-bottom: 8px;
}
.week-copy-toggle {
  text-align: center; padding: 6px 0; cursor: pointer;
  border: 1px solid #e4e7ed; border-radius: 6px; background: #fff;
  transition: all 0.15s; -webkit-tap-highlight-color: transparent; user-select: none;
}
.week-copy-toggle:hover { background: #f5f7fa; }

/* ===== 节气系统 — 周配置表单卡片 ===== */
.week-config-card {
  background: #fff; border: 1px solid #dcdfe6; border-radius: 10px;
  padding: 14px; display: flex; flex-direction: column; gap: 16px;
  box-shadow: 0 1px 3px rgba(0, 0, 0, 0.04);
}
.week-config-section { display: flex; flex-direction: column; gap: 10px; }
.week-config-section-title {
  font-size: 14px; font-weight: 600; color: #303133;
  padding-bottom: 6px; border-bottom: 2px solid #e4e7ed;
}
.config-explain {
  margin-top: 4px; padding: 6px 10px; background: #f0f9eb;
  border: 1px solid #e1f3d8; border-radius: 4px;
  font-size: 12px; line-height: 1.6; color: #67c23a;
}

/* ===== 可视化规则列表 ===== */
.visual-rules-block { margin-top: 8px; }
.rule-card { background: #fff; border: 1px solid #dcdfe6; border-radius: 8px; padding: 10px 12px; margin-bottom: 6px; box-shadow: 0 2px 6px rgba(0,0,0,0.05); transition: box-shadow 0.2s; }
.rule-card:hover { box-shadow: 0 2px 10px rgba(0,0,0,0.1); }
.rule-card.clickable { cursor: pointer; }
.rule-card-content { display: flex; align-items: center; gap: 8px; }
.rule-card-main { flex: 1; min-width: 0; display: flex; flex-direction: column; gap: 4px; }
.rule-period { font-size: 13px; color: #303133; font-weight: 500; }
.rule-types { display: flex; flex-wrap: wrap; gap: 4px; }
.rule-card-delete { flex-shrink: 0; }

.steal-sub-items { margin-top: 8px; padding: 8px 12px; background: #f8f9fb; border-radius: 6px; }
.steal-sub-item { display: flex; align-items: center; gap: 8px; margin-bottom: 6px; }
.steal-sub-item:last-child { margin-bottom: 0; }
.steal-sub-label { font-size: 12px; color: #606266; min-width: 60px; white-space: nowrap; }

/* ===== 规则编辑弹窗 ===== */
.rule-dialog-body { display: flex; flex-direction: column; gap: 16px; padding: 0 4px; }
.rule-dialog-section { display: flex; flex-direction: column; gap: 8px; }
.rule-dialog-cond-row { display: flex; align-items: center; gap: 8px; }
.rule-dialog-cond-label { font-size: 13px; color: #606266; min-width: 80px; }
.rule-dialog-cond-op { font-size: 13px; color: #909399; }

/* ===== 积分上限输入框左对齐 ===== */
.score-limit-input .el-input__inner { text-align: left !important; }

/* ===== 节气系统 — 宽屏规则卡片网格布局 ===== */
@media (min-width: 768px) {
  .visual-rules-block {
    display: grid;
    grid-template-columns: repeat(auto-fill, minmax(260px, 1fr));
    gap: 10px;
  }
  .visual-rules-block .rule-card { margin-bottom: 0; }
  .visual-rules-block > .el-button { grid-column: 1 / -1; }
}

</style>
