<script setup>
import { inject, ref, computed, watch, onMounted, reactive } from 'vue';
const shark = inject('shark');
import { ElMessage, ElMessageBox } from 'element-plus';
const handlePlantXuanyuanChange1 = () => {
	if (!shark.rule.plant_xuanyuan_plant1 && !shark.rule.plant_xuanyuan_plant2) {
		shark.rule.plant_xuanyuan = false;
	}
};
const handlePlantXuanyuanChange = () => {
	shark.rule.plant_xuanyuan_plant1 = shark.rule.plant_xuanyuan;
	shark.rule.plant_xuanyuan_plant2 = shark.rule.plant_xuanyuan;
};
// 页签管理
const isLicenseOk = ref(false);
const licenseLv = ref(0);
const licenseId = ref(0);

/**
 * 放弃授权
 * @returns {Promise<void>} 无返回值
 */
const handleRevokeLicense = async () => {
	try {
		await ElMessageBox.confirm('确定要放弃授权吗？', '提示', {
			confirmButtonText: '确定',
			cancelButtonText: '取消',
			type: 'warning'
		});
		const ret = await shark.invoke('revokeLicense', licenseId.value);
		if (ret && ret.success) {
			isLicenseOk.value = false;
			licenseLv.value = 0;
			licenseId.value = 0;
			ElMessage.success('已放弃授权');
		} else {
			ElMessage.error('放弃授权失败');
		}
	} catch (err) {
		if (err !== 'cancel') {
			ElMessage.error('放弃授权失败');
		}
	}
};

//// VIP等级名称转换
const getVipName = (level) => {
	if (level >= 9) return '至尊';
	if (level >= 1) return `VIP${level}`;
	return 'VIP用户';
};

const handleYanlingInput = (field = 'myzb_yanling') => {
	let value = shark.rule[field] || '';
	value = value.replace(/[；,，]/g, ';');  // 中文分号、中英文逗号都转英文分号
	value = value.replace(/[^0-9;]/g, '');
	value = value.replace(/;{2,}/g, ';');  // 不允许连续分号
	shark.rule[field] = value;
};

const handleYanlingBlur = (field = 'myzb_yanling', num = 3) => {
	let value = shark.rule[field] || '';
	value = value.replace(/;+/g, ';');
	value = value.replace(/^;|;$/g, '');
	const parts = value.split(';').filter(p => p !== '');
	if (parts.length > num) {
		parts.length = num;
	}
	value = parts.join(';');
	shark.rule[field] = value;
};

const activeTab = ref('planting');
const activeActivityTab = ref('other');
const activeArenaTab = ref('config');
const activePlantTab = ref('config');
const activeExpeditionTab = ref('config');
const activeFamilyTab = ref('config');
const jzz_activeTab = ref('config');
const myzb_activeTab = ref('config');
const slt_activeTab = ref('config');
const zxz_activeTab = ref('config');
const blxj_activeTab = ref('config');
// 精金活动页签
const jingjin_activeTab = ref('config');
const zzzl_activeTab = ref('config');



const dhcls_activeTab = ref('config');
const other_activeTab = ref('config');
const tt_activeTab = ref('config');
const yyld_activeTab = ref('config');
const shdj_activeTab = ref('config');
const xbg_activeTab = ref('config');
const activeDivineForgeTab = ref('first');
const yzlevel_options = [
	{ value: -1, label: '不卡级' },
	{ value: 50, label: '卡50级' },
	{ value: 36, label: '卡36级' },
	{ value: 26, label: '卡26级' },
	{ value: 0, label: '自定义' }
];
// 家族贡献兑换相关变量
const FAMILY_EXCHANGE_DEFAULT_OPTIONS = [
	{ value: '红色营养液', label: '红色营养液' },
	{ value: '黄色营养液', label: '黄色营养液' },
	{ value: '白色营养液', label: '白色营养液' }
];
const family_exchange_options = ref([...FAMILY_EXCHANGE_DEFAULT_OPTIONS]);
const FAMILY_EXCHANGE_XB_DEFAULT_OPTIONS = [
	{ value: '家族科技点', label: '家族科技点' },
	{ value: '星星石', label: '星星石' },
	{ value: '高级暴击碎片', label: '高级暴击碎片' },
	{ value: '高级闪避碎片', label: '高级闪避碎片' },
	{ value: '高级吸血碎片', label: '高级吸血碎片' },
	{ value: '高级格挡碎片', label: '高级格挡碎片' },
	{ value: '高级强力碎片', label: '高级强力碎片' },
	{ value: '特级经验种子', label: '特级经验种子' },
	{ value: '特级暴击碎片', label: '特级暴击碎片' },
	{ value: '特级闪避碎片', label: '特级闪避碎片' },
	{ value: '特级吸血碎片', label: '特级吸血碎片' },
	{ value: '特级格挡碎片', label: '特级格挡碎片' },
	{ value: '特级强力碎片', label: '特级强力碎片' },
	{ value: '普通忘尘丹', label: '普通忘尘丹' },
	{ value: '高级忘尘丹', label: '高级忘尘丹' },
	{ value: '特级忘尘丹', label: '特级忘尘丹' },
];
const family_exchange_optionsforxb = ref([...FAMILY_EXCHANGE_XB_DEFAULT_OPTIONS]);
// 家族战相关变量
const jzz_teamConfig = reactive({
	zhuque: [],
	qinglong: [],
	baihu: [],
	xuanwu: []
});
// 家族战拖拽相关数据
let jzz_dragData = { team: '', index: -1 };
// 牧野争霸队伍配置数据
const myzb_teamConfig = reactive({
	team1: [],
	team2: [],
	team3: []
});
// 牧野争霸拖拽相关数据
let myzb_dragData = { team: '', index: -1 };
// 家族战队伍配置常量
const jzz_TEAM_CONFIG = [
	{ key: 'zhuque', name: '朱雀', type: 'danger' },
	{ key: 'qinglong', name: '青龙', type: 'success' },
	{ key: 'baihu', name: '白虎', type: 'warning' },
	{ key: 'xuanwu', name: '玄武', type: 'info' }
];
// 牧野争霸队伍配置常量
const MYZB_TEAM_CONFIG = [
	{ key: 'team1', name: '队伍一', type: 'danger' },
	{ key: 'team2', name: '队伍二', type: 'success' },
	{ key: 'team3', name: '队伍三', type: 'warning' },
];
// 通天塔晶石兑换选项配置
const tt_crystal_exchange_options = [
	{ key: 'tt_crystal_exchange_critical_shard', label: '暴击碎片' },
	{ key: 'tt_crystal_exchange_dodge_shard', label: '闪避碎片' },
	{ key: 'tt_crystal_exchange_lifesteal_shard', label: '吸血碎片' },
	{ key: 'tt_crystal_exchange_defense_shard', label: '格挡碎片' },
	{ key: 'tt_crystal_exchange_white_nutrient', label: '白色营养液' },
	{ key: 'tt_crystal_exchange_yellow_nutrient', label: '黄色营养液' },
	{ key: 'tt_crystal_exchange_red_nutrient', label: '红色营养液' },
	{ key: 'tt_crystal_exchange_advanced_critical_shard', label: '高级暴击碎片' },
	{ key: 'tt_crystal_exchange_advanced_dodge_shard', label: '高级闪避碎片' },
	{ key: 'tt_crystal_exchange_advanced_lifesteal_shard', label: '高级吸血碎片' },
	{ key: 'tt_crystal_exchange_advanced_defense_shard', label: '高级格挡碎片' },
	{ key: 'tt_crystal_exchange_three_color_essence', label: '三色精华' },
	{ key: 'tt_crystal_exchange_seven_color_essence', label: '七彩精华' },
	{ key: 'tt_crystal_exchange_intermediate_stamina_fruit', label: '中级体力种子' },
	{ key: 'tt_crystal_exchange_advanced_stamina_fruit', label: '高级体力种子' },
	{ key: 'tt_crystal_exchange_intermediate_exp_fruit', label: '中级经验种子' },
	{ key: 'tt_crystal_exchange_advanced_exp_fruit', label: '高级经验种子' },
	{ key: 'tt_crystal_exchange_intermediate_refine_fruit', label: '中级洗练种子' },
	{ key: 'tt_crystal_exchange_common_dust_pill', label: '普通忘尘丹' },
	{ key: 'tt_crystal_exchange_advanced_dust_pill', label: '高级忘尘丹' },
	{ key: 'tt_crystal_exchange_special_dust_pill', label: '特级忘尘丹' },
	{ key: 'tt_crystal_exchange_star_stone', label: '星星石' },
	{ key: 'tt_crystal_exchange_fine_warrior_sword0', label: '普通战士长剑' },
	{ key: 'tt_crystal_exchange_fine_warrior_armor0', label: '普通战士护甲' },
	{ key: 'tt_crystal_exchange_fine_warrior_ring0', label: '普通战士戒指' },
	{ key: 'tt_crystal_exchange_fine_warrior_ornament0', label: '普通战士饰品' },
	{ key: 'tt_crystal_exchange_fine_warrior_sword', label: '精良战士长剑' },
	{ key: 'tt_crystal_exchange_fine_warrior_armor', label: '精良战士护甲' },
	{ key: 'tt_crystal_exchange_fine_warrior_ring', label: '精良战士戒指' },
	{ key: 'tt_crystal_exchange_fine_warrior_ornament', label: '精良战士饰品' }
];
// 更新通天塔购买列表
const updateTtBuyList = () => {
	const selectedLabels = [];
	tt_crystal_exchange_options.forEach(option => {
		if (shark.rule[option.key]) {
			selectedLabels.push(option.label);
		}
	});
	shark.rule.tt_buyList = selectedLabels;
};
// 监听通天塔晶石兑换选项变化
watch(
	() => tt_crystal_exchange_options.map(option => shark.rule[option.key]),
	() => {
		updateTtBuyList();
	},
	{ deep: true }
);
function zxz_handleAttackOrderChange(order, idx) {
	try {
		const allowed = new Set([1, 2, 3, 4]);
		const unique = [];
		for (const v of Array.isArray(order) ? order : []) {
			const num = Number(v);
			if (allowed.has(num) && !unique.includes(num)) unique.push(num);
		}
		if (!Array.isArray(shark.rule.zxz_attackOrders)) shark.rule.zxz_attackOrders = [];
		shark.rule.zxz_attackOrders[idx] = unique;
	} catch (e) {
		ElMessage.error('攻击顺序设置失败');
	}
}
/**
 * 处理诛仙阵选择队伍变更
 * @param {Array<number>} teams 新选择的队伍数组
 * @param {number} idx 配置面板索引
 * @returns {void}
 */
function zxz_handleAttackTeamsChange(teams, idx) {
	try {
		const allowed = new Set([1, 2, 3]);
		const unique = [];
		for (const v of Array.isArray(teams) ? teams : []) {
			const num = Number(v);
			if (allowed.has(num) && !unique.includes(num)) unique.push(num);
		}
		if (!Array.isArray(shark.rule.zxz_attackTeams)) shark.rule.zxz_attackTeams = [];
		shark.rule.zxz_attackTeams[idx] = unique;
		zxz_syncAttackEquipSelection(idx);
	} catch (e) {
		ElMessage.error('队伍选择设置失败');
	}
}

/**
 * 获取指定自动攻击配置索引可用的换装方案下拉选项
 * @param {number} idx 配置面板索引
 * @returns {Array<{label:string,value:number}>} 选项列表
 */
function zxz_getAttackEquipCardOptions(idx) {
	const teams = Array.isArray(shark.rule.zxz_attackTeams?.[idx]) ? shark.rule.zxz_attackTeams[idx] : [];
	const teamSet = new Set(teams.map((t) => Number(t)).filter((t) => [1, 2, 3].includes(t)));
	const list = Array.isArray(shark.rule.zxz_equipCards) ? shark.rule.zxz_equipCards : [];
	return list
		.filter((card) => card && card.completed && teamSet.has(Number(card.team)))
		.map((card) => {
			const teamNum = Number(card.team);
			const name = String(card.name || '').trim() || `方案${Number(card.id) || 0}`;
			return {
				label: `队伍${teamNum} - ${name}`,
				value: Number(card.id)
			};
		})
		.filter((opt) => Number.isFinite(opt.value) && opt.value > 0)
		.sort((a, b) => a.label.localeCompare(b.label, 'zh-Hans-CN'));
}

/**
 * 根据当前选择的队伍，清理已选换装方案（防止选择与队伍不匹配的方案）
 * @param {number} idx 配置面板索引
 * @returns {void}
 */
function zxz_syncAttackEquipSelection(idx) {
	if (!Array.isArray(shark.rule.zxz_attackEquipCardId)) shark.rule.zxz_attackEquipCardId = [];
	const allowedIds = new Set(zxz_getAttackEquipCardOptions(idx).map((opt) => opt.value));
	const rawSelected = shark.rule.zxz_attackEquipCardId[idx];
	const selected = Array.isArray(rawSelected) ? rawSelected : [];
	const list = Array.isArray(shark.rule.zxz_equipCards) ? shark.rule.zxz_equipCards : [];
	const idToTeam = new Map();
	for (const card of list) {
		const id = Number(card?.id);
		const team = Number(card?.team);
		if (Number.isFinite(id) && id > 0 && Number.isFinite(team) && [1, 2, 3].includes(team)) {
			idToTeam.set(id, team);
		}
	}

	const filtered = selected
		.map((v) => Number(v))
		.filter((id) => Number.isFinite(id) && id > 0 && allowedIds.has(id) && idToTeam.has(id));

	const teamToLastId = new Map();
	for (const id of filtered) {
		teamToLastId.set(idToTeam.get(id), id);
	}
	const uniqueByTeam = filtered.filter((id) => teamToLastId.get(idToTeam.get(id)) === id);
	shark.rule.zxz_attackEquipCardId[idx] = uniqueByTeam;
}

/**
 * 处理自动攻击配置的“启用换装”开关变化
 * @param {boolean} enabled 是否启用
 * @param {number} idx 配置面板索引
 * @returns {void}
 */
function zxz_handleAttackEquipEnableChange(enabled, idx) {
	if (!enabled) {
		if (!Array.isArray(shark.rule.zxz_attackEquipCardId)) shark.rule.zxz_attackEquipCardId = [];
		shark.rule.zxz_attackEquipCardId[idx] = [];
		return;
	}
	zxz_syncAttackEquipSelection(idx);
}

/**
 * 处理自动攻击配置的“换装方案”多选变化（同一队伍最多保留一个方案）
 * @param {Array<number>} values 选择的方案ID列表
 * @param {number} idx 配置面板索引
 * @returns {void}
 */
function zxz_handleAttackEquipCardIdChange(values, idx) {
	if (!Array.isArray(shark.rule.zxz_attackEquipCardId)) shark.rule.zxz_attackEquipCardId = [];
	shark.rule.zxz_attackEquipCardId[idx] = Array.isArray(values) ? values : [];
	zxz_syncAttackEquipSelection(idx);
}
/**
 * 仙阵等级输入实时处理（只允许正整数和-，首尾必须是数字）
 * @param {string} value 输入值
 * @param {number} idx 配置面板索引
 * @returns {void}
 */
function zxz_handleFormationLevelInput(value, idx) {
	try {
		const processed = zxz_validateFormationLevel(value, true);
		shark.rule.zxz_formationLevel[idx] = processed;
	} catch (e) {
		// ignore
	}
}

/**
 * 仙阵等级校验与规范化
 * - 只保留数字与连字符
 * - 首尾必须为数字
 * - 非实时模式下，过滤为正整数段并移除空段
 * @param {string} value 输入值
 * @param {boolean} isRealtime 是否实时模式
 * @returns {string} 规范化后的字符串
 */
function zxz_validateFormationLevel(value, isRealtime = false) {
	if (value === null || value === undefined) return '';
	let str = String(value);
	str = str.replace(/[^0-9-]/g, '');
	str = str.replace(/-+/g, '-');
	// 实时输入：不允许首字符为 '-'，且只允许一个 '-'
	if (isRealtime) {
		if (str.startsWith('-')) {
			str = str.replace(/^-+/, '');
		}
		const firstDash = str.indexOf('-');
		if (firstDash !== -1) {
			const before = str.slice(0, firstDash + 1);
			const after = str.slice(firstDash + 1).replace(/-/g, '');
			str = before + after;
		}
		return str;
	}
	// 失焦时再移除首尾的连字符
	str = str.replace(/^-+/, '');
	str = str.replace(/-+$/, '');
	const parts = str.split('-').filter(p => p !== '');
	const valid = parts.filter(p => /^\d+$/.test(p) && parseInt(p, 10) > 0);
	return valid.join('-');
}

/**
 * 确保诛仙阵自动攻击配置面板的各数组字段存在且长度对齐
 * @returns {void}
 */
function zxz_ensureAttackConfigPanelState() {
	try {
		if (!Array.isArray(shark.rule.zxz_attackOrders) || shark.rule.zxz_attackOrders.length === 0) {
			shark.rule.zxz_attackOrders = [[]];
		}
		if (!Array.isArray(shark.rule.zxz_attackTeams) || shark.rule.zxz_attackTeams.length !== shark.rule.zxz_attackOrders.length) {
			shark.rule.zxz_attackTeams = shark.rule.zxz_attackOrders.map(() => []);
		}
		if (!Array.isArray(shark.rule.zxz_formationLevel) || shark.rule.zxz_formationLevel.length !== shark.rule.zxz_attackOrders.length) {
			shark.rule.zxz_formationLevel = shark.rule.zxz_attackOrders.map(() => '');
		}
		if (!Array.isArray(shark.rule.zxz_attackEquipEnable) || shark.rule.zxz_attackEquipEnable.length !== shark.rule.zxz_attackOrders.length) {
			shark.rule.zxz_attackEquipEnable = shark.rule.zxz_attackOrders.map(() => false);
		}
		if (!Array.isArray(shark.rule.zxz_attackEquipCardId) || shark.rule.zxz_attackEquipCardId.length !== shark.rule.zxz_attackOrders.length) {
			shark.rule.zxz_attackEquipCardId = shark.rule.zxz_attackOrders.map(() => []);
		}
	} catch { }
}

watch(
	() => (Array.isArray(shark.rule.zxz_attackOrders) ? shark.rule.zxz_attackOrders.length : 0),
	() => {
		zxz_ensureAttackConfigPanelState();
	},
	{ immediate: true }
);

/**
 * 添加一条攻击顺序配置（复制上一条配置）
 * @returns {void}
 */
function zxz_addAttackConfig() {
	try {
		const list = Array.isArray(shark.rule.zxz_attackOrders) ? shark.rule.zxz_attackOrders : [];
		shark.rule.zxz_attackOrders = [...list, []];
		const teamList = Array.isArray(shark.rule.zxz_attackTeams) ? shark.rule.zxz_attackTeams : [];
		shark.rule.zxz_attackTeams = [...teamList, []];
		const lvlList = Array.isArray(shark.rule.zxz_formationLevel) ? shark.rule.zxz_formationLevel : [];
		shark.rule.zxz_formationLevel = [...lvlList, ''];
		const equipEnableList = Array.isArray(shark.rule.zxz_attackEquipEnable) ? shark.rule.zxz_attackEquipEnable : [];
		shark.rule.zxz_attackEquipEnable = [...equipEnableList, false];
		const equipCardIdList = Array.isArray(shark.rule.zxz_attackEquipCardId) ? shark.rule.zxz_attackEquipCardId : [];
		shark.rule.zxz_attackEquipCardId = [...equipCardIdList, []];
	} catch (e) {
		ElMessage.error('添加配置失败');
	}
}
/**
 * 删除一条攻击顺序配置
 * @param {number} idx 配置面板索引
 * @returns {void}
 */
function zxz_removeAttackConfig(idx) {
	try {
		const list = Array.isArray(shark.rule.zxz_attackOrders) ? shark.rule.zxz_attackOrders : [];
		if (idx === 0) return;
		if (idx < 0 || idx >= list.length) return;
		const newList = list.slice(0, idx).concat(list.slice(idx + 1));
		shark.rule.zxz_attackOrders = newList.length > 0 ? newList : [[]];
		const teamList = Array.isArray(shark.rule.zxz_attackTeams) ? shark.rule.zxz_attackTeams : [];
		const newTeams = teamList.slice(0, idx).concat(teamList.slice(idx + 1));
		shark.rule.zxz_attackTeams = newTeams.length > 0 ? newTeams : [[]];
		const lvlList = Array.isArray(shark.rule.zxz_formationLevel) ? shark.rule.zxz_formationLevel : [];
		const newLvls = lvlList.slice(0, idx).concat(lvlList.slice(idx + 1));
		shark.rule.zxz_formationLevel = newLvls.length > 0 ? newLvls : [''];
		const equipEnableList = Array.isArray(shark.rule.zxz_attackEquipEnable) ? shark.rule.zxz_attackEquipEnable : [];
		const newEquipEnable = equipEnableList.slice(0, idx).concat(equipEnableList.slice(idx + 1));
		shark.rule.zxz_attackEquipEnable = newEquipEnable.length > 0 ? newEquipEnable : [false];
		const equipCardIdList = Array.isArray(shark.rule.zxz_attackEquipCardId) ? shark.rule.zxz_attackEquipCardId : [];
		const newEquipCardIds = equipCardIdList.slice(0, idx).concat(equipCardIdList.slice(idx + 1));
		shark.rule.zxz_attackEquipCardId = newEquipCardIds.length > 0 ? newEquipCardIds : [[]];
	} catch (e) {
		ElMessage.error('删除配置失败');
	}
}
/**
 * 通用的输入验证和处理函数
 * @param {string} value - 输入值
 * @param {boolean} isRealtime - 是否为实时模式
 * @param {string} allowedChars - 允许的字符正则表达式，默认为数字和英文逗号
 * @returns {string} - 处理后的字符串
 */
function validateAndProcessInput(value, isRealtime = false, allowedChars = '[^0-9,]') {
	// 严格的空值检查
	if (value === null || value === undefined || value === '') return '';

	// 确保value是字符串类型
	let processed = String(value);
	processed = normalizeDelimiters(processed);

	// 根据传入的字符规则过滤
	const regex = new RegExp(allowedChars, 'g');
	processed = processed.replace(regex, '');

	// 实时模式只做基础处理
	if (isRealtime) {
		return processed;
	}

	const warnings = [];
	// 移除数字0
	processed = removeZeroNumbers(processed, warnings);
	// 移除重复数字
	processed = removeDuplicateNumbersSimple(processed, warnings);

	// 显示警告信息
	if (warnings.length > 0 && !isRealtime) {
		ElMessage.warning(warnings.join('，') + '，已自动处理');
	}

	// 移除末尾的逗号或分号
	processed = processed.replace(/[,;]+$/g, '');
	return processed;
}

/**
 * 规范分隔符的通用方法
 * @param {string} str - 输入字符串
 * @returns {string} - 规范化后的字符串
 */
const normalizeDelimiters = (str) => {
	// 严格的空值检查
	if (str === null || str === undefined || str === '') return '';
	// 确保是字符串类型
	const inputStr = String(str);
	return inputStr
		.replace(/，/g, ',')//中文逗号转英文逗号
		.replace(/；/g, ';')//中文分号转英文分号
		.replace(/,+/g, ',')//合并多个逗号为单个逗号
		.replace(/;+/g, ';')//合并多个分号为单个分号
		.replace(/([,;]){2,}/g, ';')//合并多个逗号或分号为单个分号
		.replace(/^[,;]+/g, '');//移除开头的逗号或分号
};

/**
 * 移除数字0的通用方法
 * @param {string} processed - 处理的字符串
 * @param {Array} warnings - 警告数组
 * @returns {string} - 移除数字0后的字符串
 */
const removeZeroNumbers = (processed, warnings) => {
	// 严格的空值检查
	if (processed === null || processed === undefined || processed === '') return '';

	// 确保是字符串类型
	const processedStr = String(processed);
	const beforeZero = processedStr;
	const result = processedStr.replace(/\b0\b/g, '');
	if (beforeZero !== result && /\b0\b/.test(beforeZero)) {
		if (Array.isArray(warnings)) {
			warnings.push('守卫编号不能为0');
		}
	}
	return result;
};

/**
 * 移除-1以外的负数的通用方法
 * @param {string} processed - 处理的字符串
 * @param {Array} warnings - 警告数组
 * @returns {string} - 移除-1以外负数后的字符串
 */
const removeNegativeNumbersExceptMinusOne = (processed, warnings) => {
	const beforeNegative = processed;
	// 分割处理以避免影响逗号和分号
	const parts = processed.split(/([,;])/);
	const cleanedParts = parts.map(part => {
		if (part === ',' || part === ';') return part;
		return part.replace(/-(?!1\b)\d+/g, '');
	});
	const result = cleanedParts.join('');
	if (beforeNegative !== result) {
		warnings.push('只允许-1');
	}
	return result;
};

/**
 * 移除重复数字的通用方法（支持分号分隔的队伍格式）
 * @param {string} processed - 处理的字符串
 * @param {Array} warnings - 警告数组
 * @returns {string} - 移除重复数字后的字符串
 */
const removeDuplicateNumbers = (processed, warnings) => {
	const usedNumbers = new Set();
	const duplicates = [];
	const finalTeams = processed.split(';').map(team => {
		if (team === '-1') return team;
		const heroes = team.split(',').filter(hero => {
			const num = hero.trim();
			if (!num) return false;
			if (usedNumbers.has(num)) {
				duplicates.push(num);
				return false;
			}
			usedNumbers.add(num);
			return true;
		});
		return heroes.join(',');
	});
	if (duplicates.length > 0) {
		warnings.push('已移除重复编号');
	}
	return finalTeams.join(';');
};

/**
 * 移除重复数字的通用方法（简单逗号分隔格式）
 * @param {string} processed - 处理的字符串
 * @param {Array} warnings - 警告数组
 * @returns {string} - 移除重复数字后的字符串
 */
const removeDuplicateNumbersSimple = (processed, warnings) => {
	const heroes = processed.split(',').filter(hero => hero.trim());
	const usedNumbers = new Set();
	const duplicates = [];
	const validHeroes = heroes.filter(hero => {
		const num = hero.trim();
		if (!num) return false;
		if (!/^\d+$/.test(num) || parseInt(num) <= 0) return false;
		if (usedNumbers.has(num)) {
			duplicates.push(num);
			return false;
		}
		usedNumbers.add(num);
		return true;
	});
	if (duplicates.length > 0) {
		warnings.push('已移除重复编号');
	}
	return validHeroes.join(',');
};
/**
 * 玄元规则输入验证方法
 * 只允许输入数字、英文逗号和分号
 * @param {string} value - 输入的值
 * @returns {string} - 过滤后的值
 */
function plant_xuanyuan_validateInput(value, isRealtime = false) {
	if (!value) return '';
	// 只保留数字、逗号、分号
	let processed = normalizeDelimiters(value);
	processed = processed.replace(/[^0-9,;]/g, '');
	if (isRealtime) {
		return processed;
	}
	processed = processed.replace(/[,;]+$/g, '');// 移除末尾的逗号或分号
	return processed;
}

function plant_xuanyuan_handleInput(value) {
	const processed = plant_xuanyuan_validateInput(value, true);
	if (processed !== value) {
		shark.rule.plant_xuanyuan_plant = processed;
	}
}

// 玄元规则失去焦点时处理
function plant_xuanyuan_handleBlur() {
	const processed = plant_xuanyuan_validateInput(shark.rule.plant_xuanyuan_plant);
	if (processed !== shark.rule.plant_xuanyuan_plant) {
		shark.rule.plant_xuanyuan_plant = processed;
	}
}

// 诛仙阵统一的输入验证和处理函数
function zxz_validateAndProcessInput(value, isRealtime = false) {
	if (!value) return '';
	let processed = normalizeDelimiters(value);
	processed = processed.replace(/[^0-9,]/g, '')//只允许输入数字、英文逗号
	if (isRealtime) {
		return processed;
	}
	const warnings = [];
	// 移除数字0
	processed = removeZeroNumbers(processed, warnings);
	// 移除重复数字
	processed = removeDuplicateNumbers(processed, warnings);
	// 移除结尾的分隔符
	processed = processed.replace(/[,;]+$/g, '');
	if (warnings.length > 0 && !isRealtime) {
		ElMessage.warning(warnings.join('，') + '，已自动处理');
	}
	return processed;
}

function zxz_handleHeroListInput(value, teamIndex) {
	const processed = zxz_validateAndProcessInput(value, true);
	if (processed !== value) {
		shark.rule[`zxz_heroList${teamIndex}`] = processed;
	}
}

function zxz_handleHeroListBlur(teamIndex) {
	const currentValue = shark.rule[`zxz_heroList${teamIndex}`] || '';
	const processed = zxz_validateAndProcessInput(currentValue);
	if (processed !== currentValue) {
		shark.rule[key] = processed;
	}
}
async function zxz_loadHeroList(teamIndex) {
	loadingStates.value.zxz_heroList = true;
	try {
		let str = await shark.invoke('getZxzHeroList', teamIndex);
		if (!str || typeof str !== 'string') {
			ElMessage.error('加载失败：返回数据格式错误');
			return;
		}
		if (str.startsWith("加载失败")) {
			ElMessage.error(str);
			return;
		}
		shark.rule[`zxz_heroList${teamIndex}`] = str;
		ElMessage.success(`加载成功`);
	} catch (error) {
		ElMessage.error('加载失败，请运行插件后重试');
	} finally {
		loadingStates.value.zxz_heroList = false;
	}
}
const zxz_equipTeamOptions = computed(() => {
	const teamConfigs = [
		{ label: '队伍1', value: 1, heroList: shark.rule.zxz_heroList1 },
		{ label: '队伍2', value: 2, heroList: shark.rule.zxz_heroList2 },
		{ label: '队伍3', value: 3, heroList: shark.rule.zxz_heroList3 }
	];
	return teamConfigs.filter((item) => String(item.heroList || '').trim());
});
const zxz_equipCards = ref([]);
const zxz_equipCardId = ref(0);
const zxz_savingEquipCards = ref(false);

/**
 * 判断指定队伍是否在当前换装配置中可用
 * @param {string|number} team 队伍编号
 * @returns {boolean} 是否可用
 */
function zxz_isEquipTeamAvailable(team) {
	return zxz_equipTeamOptions.value.some((item) => item.value === Number(team));
}

/**
 * 创建一张默认的诛仙阵换装配置卡片
 * @returns {{id:number,name:string,team:string|number,statusText:string,equipData:string,completed:boolean,loading:boolean}} 卡片对象
 */
function zxz_createEquipCard() {
	zxz_equipCardId.value += 1;
	return {
		id: zxz_equipCardId.value,
		name: '',
		team: '',
		statusText: '',
		equipData: '',
		completed: false,
		loading: false
	};
}

/**
 * 规范化诛仙阵换装配置卡片数据
 * @param {Array<any>} list 原始卡片列表
 * @returns {Array<any>} 规范化后的卡片列表
 */
function zxz_normalizeEquipCards(list) {
	if (!Array.isArray(list)) return [];
	return list.map((item) => {
		const teamValue = zxz_isEquipTeamAvailable(item?.team) ? Number(item.team) : '';
		const card = {
			id: Number(item?.id) || 0,
			name: typeof item?.name === 'string' ? item.name : '',
			team: teamValue,
			statusText: typeof item?.statusText === 'string' ? item.statusText : '',
			equipData: typeof item?.equipData === 'string' ? item.equipData : '',
			completed: Boolean(item?.completed),
			loading: false
		};
		if (!card.completed) {
			card.statusText = card.statusText || '';
			card.equipData = '';
		}
		return card;
	});
}

/**
 * 同步本地卡片列表到 shark.rule 前端状态
 * @returns {void}
 */
async function zxz_syncEquipCardsToRule() {
	zxz_savingEquipCards.value = true;
	try {
		shark.rule.zxz_equipCards = zxz_equipCards.value
			.filter((item) => item?.completed)
			.map((item) => ({
				id: item.id,
				name: item.name,
				team: item.team,
				statusText: item.statusText,
				completed: item.completed,
				equipData: item.equipData
			}));
		console.log(shark.rule.zxz_equipCards);
	} catch (error) {
		ElMessage.error('保存失败，请运行插件后重试');
	} finally {
		zxz_savingEquipCards.value = false;
	}
}

/**
 * 从 shark.rule 初始化诛仙阵换装配置卡片
 * @returns {void}
 */
function zxz_initEquipCards() {
	const normalizedCards = zxz_normalizeEquipCards(shark.rule.zxz_equipCards);
	const maxId = normalizedCards.reduce((max, item) => Math.max(max, Number(item.id) || 0), 0);
	zxz_equipCards.value = normalizedCards;
	zxz_equipCardId.value = maxId;
}

/**
 * 判断当前是否存在未完成的换装配置卡片
 * @returns {boolean} 是否存在未完成卡片
 */
function zxz_hasPendingEquipCard() {
	return zxz_equipCards.value.some((item) => !item.completed);
}

const zxz_canSaveEquipCards = computed(() => zxz_equipCards.value.length > 0 && !zxz_hasPendingEquipCard());

/**
 * 新增一张诛仙阵换装配置卡片
 * @returns {void}
 */
function zxz_addEquipCard() {
	if (zxz_hasPendingEquipCard()) {
		ElMessage.warning('请先完成当前未完成的配置卡片');
		return;
	}
	zxz_equipCards.value.push(zxz_createEquipCard());
}

/**
 * 删除一张诛仙阵换装配置卡片
 * @param {number} index 卡片索引
 * @returns {void}
 */
function zxz_removeEquipCard(index) {
	if (index < 0 || index >= zxz_equipCards.value.length) return;
	zxz_equipCards.value.splice(index, 1);
	zxz_syncEquipCardsToRule();
}

/**
 * 规范化配置名用于比较（trim + 小写）
 * @param {any} name 配置名
 * @returns {string} 规范化后的配置名
 */
function zxz_normalizeEquipCardName(name) {
	return String(name || '').trim().toLowerCase();
}

/**
 * 判断同一队伍内配置名是否重复
 * @param {number} team 队伍编号
 * @param {string} name 配置名
 * @param {number} currentIndex 当前卡片索引
 * @returns {boolean} 是否重复
 */
function zxz_isEquipCardNameDuplicate(team, name, currentIndex) {
	const normalizedName = zxz_normalizeEquipCardName(name);
	if (!normalizedName) return false;
	return zxz_equipCards.value.some((item, idx) => {
		if (idx === currentIndex) return false;
		if (Number(item?.team) !== Number(team)) return false;
		return zxz_normalizeEquipCardName(item?.name) === normalizedName;
	});
}

/**
 * 处理诛仙阵换装卡片队伍切换
 * 若卡片已存在 equipData，则按顺序将守卫序号替换为新队伍的守卫序号，装备灵宝配置保持不变
 * @param {string|number} team 选中的队伍
 * @param {number} index 卡片索引
 * @returns {void}
 */
function zxz_handleEquipCardTeamChange(team, index) {
	const currentCard = zxz_equipCards.value[index];
	if (!currentCard) {
		console.warn('[zxz_handleEquipCardTeamChange] currentCard not found, index=', index);
		return;
	}
	const isNewTeamAvailable = zxz_isEquipTeamAvailable(team);
	const newTeam = isNewTeamAvailable ? Number(team) : '';
	// 选中的队伍无效时，清空卡片队伍及相关数据
	if (!isNewTeamAvailable) {
		console.warn('[zxz_handleEquipCardTeamChange] 选中的队伍无效，清空数据');
		currentCard.team = '';
		currentCard.statusText = '';
		currentCard.equipData = '';
		currentCard.completed = false;
		return;
	}
	// 尚未加载过装备数据时，按原逻辑清空
	if (!currentCard.equipData || typeof currentCard.equipData !== 'string') {
		currentCard.team = newTeam;
		currentCard.statusText = '';
		currentCard.equipData = '';
		currentCard.completed = false;
		return;
	}
	// 从 shark.rule.zxz_heroListN 中解析新队伍的守卫序号
	const rawHeroList = shark.rule[`zxz_heroList${newTeam}`];
	const newTeamGuardIds = String(rawHeroList || '')
		.split(/[,;]/)
		.map((item) => item.trim())
		.filter((item) => /^\d+$/.test(item));
	// 新队伍没有守卫序号时，无法替换，直接清空
	if (newTeamGuardIds.length === 0) {
		console.warn('[zxz_handleEquipCardTeamChange] 新队伍没有守卫序号，清空');
		currentCard.team = newTeam;
		currentCard.statusText = '';
		currentCard.equipData = '';
		currentCard.completed = false;
		return;
	}
	// 按顺序替换每条守卫配置中的守卫序号，保留装备灵宝数据
	const entries = currentCard.equipData.split(';');
	const replacedEntries = entries.map((entry, idx) => {
		const trimmed = entry.trim();
		if (!trimmed) return trimmed;
		const separatorIndex = trimmed.indexOf('|');
		if (separatorIndex <= 0) return trimmed;
		const newId = newTeamGuardIds[idx];
		if (newId === undefined) return trimmed;
		return `${newId}${trimmed.slice(separatorIndex)}`;
	});
	currentCard.team = newTeam;
	currentCard.equipData = replacedEntries.join(';');
	currentCard.completed = true;
	currentCard.statusText = '已自动替换守卫序号，请点击保存按钮';
}

/**
 * 加载指定队伍的诛仙阵装备灵宝配置
 * @param {number} teamIndex 队伍编号
 * @returns {Promise<string>} 加载成功后的原始装备数据
 */
async function zxz_loadEquipList(teamIndex) {
	let str = await shark.invoke('getZxzEquipList', teamIndex);
	if (!str || typeof str !== 'string') {
		throw new Error('加载失败：返回数据格式错误');
	}
	if (str.startsWith("加载失败")) {
		throw new Error(str);
	}
	return str;
}

/**
 * 加载单张诛仙阵换装配置卡片
 * @param {number} index 卡片索引
 * @returns {Promise<void>} 无返回值
 */
async function zxz_loadEquipCard(index) {
	const currentCard = zxz_equipCards.value[index];
	if (!currentCard) return;
	const trimmedName = String(currentCard.name || '').trim();
	if (!trimmedName) {
		ElMessage.warning('请先输入配置名');
		return;
	}
	if (!zxz_isEquipTeamAvailable(currentCard.team)) {
		ElMessage.warning('请先选择队伍');
		return;
	}
	if (zxz_isEquipCardNameDuplicate(Number(currentCard.team), trimmedName, index)) {
		ElMessage.warning('同一队伍的配置名不可以重复');
		return;
	}
	currentCard.loading = true;
	currentCard.statusText = '';
	currentCard.equipData = '';
	currentCard.completed = false;
	try {
		const equipData = await zxz_loadEquipList(Number(currentCard.team));
		currentCard.equipData = equipData;
		currentCard.statusText = '已成功载入，请点击保存按钮';
		currentCard.completed = true;
		ElMessage.success('加载成功');
	} catch (error) {
		currentCard.statusText = '';
		currentCard.equipData = '';
		currentCard.completed = false;
		ElMessage.error(error?.message || '加载失败，请运行插件后重试');
	} finally {
		currentCard.loading = false;
	}
}

/**
 * 保存当前全部诛仙阵换装配置卡片到 shark.rule
 * @returns {void}
 */
function zxz_saveEquipCards() {
	zxz_syncEquipCardsToRule();
	ElMessage.success('保存成功');
}

/**
 * 在上阵队伍配置变化后，删除所有引用失效队伍的换装卡片
 * @returns {void}
 */
function zxz_syncEquipCardsWithHeroTeams() {
	const nextCards = zxz_equipCards.value.filter((card) => {
		if (!card.team) return true;
		return zxz_isEquipTeamAvailable(card.team);
	});
	if (nextCards.length === zxz_equipCards.value.length) return;
	zxz_equipCards.value = nextCards;
	zxz_syncEquipCardsToRule();
}

// 家族战计算属性：判断队伍是否有守卫
const jzz_hasHeroes = computed(() => {
	const result = {};
	jzz_TEAM_CONFIG.forEach(({ key }) => {
		const team = jzz_teamConfig[key];
		result[key] = team.length > 0 && !team.includes(-1);
	});
	return result;
});

// 家族战计算属性：获取每个队伍的守卫数量
const jzz_teamCounts = computed(() => {
	const result = {};
	jzz_TEAM_CONFIG.forEach(({ key }) => {
		const team = jzz_teamConfig[key];
		result[key] = jzz_hasHeroes.value[key] ? team.length : 0;
	});
	return result;
});

// 牧野争霸计算属性：判断队伍是否有守卫
const myzb_hasHeroes = computed(() => {
	const result = {};
	MYZB_TEAM_CONFIG.forEach(({ key }) => {
		const team = myzb_teamConfig[key];
		result[key] = team.length > 0 && !team.includes(-1);
	});
	return result;
});

// 牧野争霸计算属性：获取每个队伍的守卫数量
const myzb_teamCounts = computed(() => {
	const result = {};
	MYZB_TEAM_CONFIG.forEach(({ key }) => {
		const team = myzb_teamConfig[key];
		result[key] = myzb_hasHeroes.value[key] ? team.length : 0;
	});
	return result;
});

// 家族战工具函数
const jzz_isActiveTeam = (teamStr) => teamStr && teamStr !== '-1' && teamStr !== '';
const jzz_countActiveTeams = (teams) => teams.filter(jzz_isActiveTeam).length;

// 牧野争霸工具函数
const myzb_isActiveTeam = (teamStr) => teamStr && teamStr !== '-1' && teamStr !== '';
const myzb_countActiveTeams = (teams) => teams.filter(myzb_isActiveTeam).length;

// 家族战解析上阵队伍字符串
function jzz_parseHeroList() {
	const teamNames = jzz_TEAM_CONFIG.map(t => t.key);
	if (!shark.rule.jzz_heroList) {
		teamNames.forEach(name => jzz_teamConfig[name] = []);
		return;
	}
	try {
		const teams = shark.rule.jzz_heroList.split(/[;；]/).map(team => team.trim());
		teamNames.forEach((teamName, index) => {
			const teamStr = teams[index] || '';
			if (!jzz_isActiveTeam(teamStr)) {
				jzz_teamConfig[teamName] = teamStr === '-1' ? [-1] : [];
				return;
			}
			const heroes = teamStr.split(/[,，]/)
				.map(hero => hero.trim())
				.filter(hero => hero !== '')
				.map(hero => parseInt(hero) || hero);

			jzz_teamConfig[teamName] = heroes.length ? heroes : [-1];
		});
	} catch (error) {
		ElMessage.error('队伍配置格式错误');
	}
}
// 牧野争霸解析上阵队伍字符串
function myzb_parseHeroList() {
	const teamNames = MYZB_TEAM_CONFIG.map(t => t.key);
	if (!shark.rule.myzb_heroList) {
		teamNames.forEach(name => myzb_teamConfig[name] = []);
		return;
	}
	try {
		const teams = shark.rule.myzb_heroList.split(/[;；]/).map(team => team.trim());
		teamNames.forEach((teamName, index) => {
			const teamStr = teams[index] || '';

			if (!myzb_isActiveTeam(teamStr)) {
				myzb_teamConfig[teamName] = teamStr === '-1' ? [-1] : [];
				return;
			}
			const heroes = teamStr.split(/[,，]/)
				.map(hero => hero.trim())
				.filter(hero => hero !== '')
				.map(hero => parseInt(hero) || hero);

			myzb_teamConfig[teamName] = heroes.length ? heroes : [-1];
		});
	} catch (error) {
		ElMessage.error('队伍配置格式错误');
	}
}
// 家族战删除守卫
function jzz_removeHero(team, index) {
	jzz_teamConfig[team].splice(index, 1);
	if (jzz_teamConfig[team].length === 0) {
		jzz_teamConfig[team] = [-1];
	}
	jzz_updateHeroList();
}
// 牧野争霸删除守卫
function myzb_removeHero(team, index) {
	myzb_teamConfig[team].splice(index, 1);
	if (myzb_teamConfig[team].length === 0) {
		myzb_teamConfig[team] = [-1];
	}
	myzb_updateHeroList();
}

// 家族战拖拽开始
function jzz_handleDragStart(event, team, index) {
	jzz_dragData.team = team;
	jzz_dragData.index = index;
	event.dataTransfer.effectAllowed = 'move';
}
// 家族战拖拽放置
function jzz_handleDrop(event, targetTeam, targetIndex) {
	event.preventDefault();

	if (jzz_dragData.team !== targetTeam || jzz_dragData.index === targetIndex) {
		return;
	}

	const sourceTeam = jzz_dragData.team;
	const sourceIndex = jzz_dragData.index;

	// 移动元素
	const draggedItem = jzz_teamConfig[sourceTeam][sourceIndex];
	jzz_teamConfig[sourceTeam].splice(sourceIndex, 1);
	jzz_teamConfig[targetTeam].splice(targetIndex, 0, draggedItem);

	jzz_updateHeroList();
}
// 牧野争霸拖拽开始
function myzb_handleDragStart(event, team, index) {
	myzb_dragData.team = team;
	myzb_dragData.index = index;
	event.dataTransfer.effectAllowed = 'move';
}
// 牧野争霸拖拽放置
function myzb_handleDrop(event, targetTeam, targetIndex) {
	event.preventDefault();

	if (myzb_dragData.team !== targetTeam || myzb_dragData.index === targetIndex) {
		return;
	}

	const sourceTeam = myzb_dragData.team;
	const sourceIndex = myzb_dragData.index;

	// 移动元素
	const draggedItem = myzb_teamConfig[sourceTeam][sourceIndex];
	myzb_teamConfig[sourceTeam].splice(sourceIndex, 1);
	myzb_teamConfig[targetTeam].splice(targetIndex, 0, draggedItem);

	myzb_updateHeroList();
}
// 家族战更新上阵队伍字符串
function jzz_updateHeroList() {
	const teamStrings = jzz_TEAM_CONFIG.map(({ key }) => {
		const team = jzz_teamConfig[key];
		return (!team.length || (team.length === 1 && team[0] === -1)) ? '-1' : team.join(',');
	});

	shark.rule.jzz_heroList = teamStrings.join(';');
}
// 牧野争霸更新上阵队伍字符串
function myzb_updateHeroList() {
	const teamStrings = MYZB_TEAM_CONFIG.map(({ key }) => {
		const team = myzb_teamConfig[key];
		return (!team.length || (team.length === 1 && team[0] === -1)) ? '-1' : team.join(',');
	});

	shark.rule.myzb_heroList = teamStrings.join(';');
}
async function jzz_loadHeroList() {
	// 设置加载状态
	loadingStates.value.jzz_heroList = true;
	try {
		let str = await shark.invoke('getJzzHeroList');
		if (str.startsWith("加载失败")) {
			ElMessage.error(str);
			return;
		}
		const processed = jzz_validateAndProcessInput(str, true);
		shark.rule.jzz_heroList = processed;
		jzz_parseHeroList();
		ElMessage.success(`加载成功`);
	} catch (error) {
		ElMessage.error('加载失败，请运行插件后重试');
	} finally {
		// 清除加载状态
		loadingStates.value.jzz_heroList = false;
	}
}
async function tsmj_loadHeroList() {
	// 设置加载状态
	loadingStates.value.tsmj_heroList = true;
	try {
		let str = await shark.invoke('gettsmjHeroList');
		if (str.startsWith("加载失败")) {
			ElMessage.error(str);
			return;
		}
		const processed = jzz_validateAndProcessInput(str, true);
		shark.rule.tsmj_heroList = processed;
		ElMessage.success(`加载成功`);
	} catch (error) {
		ElMessage.error('加载失败，请运行插件后重试');
	} finally {
		// 清除加载状态
		loadingStates.value.tsmj_heroList = false;
	}
}

// 家族战统一的输入验证和处理函数
function jzz_validateAndProcessInput(value, isRealtime = false) {
	if (!value) return '';
	let processed = value;
	processed = normalizeDelimiters(processed);
	// 1. 基础字符过滤 - 只允许数字、逗号、分号、负号
	processed = processed.replace(/[^0-9,，;；\-]/g, '');
	// 暂时简化，只做基础处理
	if (isRealtime) {
		return processed;
	}
	const warnings = [];
	// 3. 移除数字0
	processed = removeZeroNumbers(processed, warnings);
	// 4. 移除-1以外的负数
	processed = removeNegativeNumbersExceptMinusOne(processed, warnings);
	// 5. 限制分号数量和队伍数量
	const semicolons = (processed.match(/[;]/g) || []).length;
	if (semicolons > 3) {
		processed = processed.split(';').slice(0, 4).join(';');
		warnings.push('最多4个队伍');
	}
	const teams = processed.split(';');
	if (jzz_countActiveTeams(teams) > 3) {
		warnings.push('最多上阵3个队伍');
	}
	// 6. 处理-1混合队伍
	const cleanedTeams = teams.map(team => {
		const heroes = team.split(',').filter(h => h.trim());
		if (heroes.includes('-1')) {
			const others = heroes.filter(h => h !== '-1');
			if (others.length > 0) {
				warnings.push(`-1队伍已清理其他守卫`);
			}
			return '-1';
		}
		return heroes.join(',');
	});
	processed = cleanedTeams.join(';');
	// 7. 移除重复数字
	processed = removeDuplicateNumbers(processed, warnings);
	// 显示警告信息
	if (warnings.length > 0 && !isRealtime) {
		ElMessage.warning(warnings.join('，') + '，已自动处理');
	}
	processed = processed.replace(/[,;]+$/g, '');// 移除末尾的逗号或分号
	return processed;
}
// 家族战处理输入
function jzz_handleHeroListInput(value) {
	const processed = jzz_validateAndProcessInput(value, true);
	if (processed !== value) {
		shark.rule.jzz_heroList = processed;
	}
	jzz_parseHeroList();
}
//家族战失去焦点时处理
function jzz_handleHeroListBlur() {
	const processed = jzz_validateAndProcessInput(shark.rule.jzz_heroList);
	if (processed !== shark.rule.jzz_heroList) {
		shark.rule.jzz_heroList = processed;
	}
	jzz_parseHeroList();
}
// 牧野争霸统一的输入验证和处理函数
function myzb_validateAndProcessInput(value, isRealtime = false) {
	if (!value) return '';
	let processed = value;
	processed = normalizeDelimiters(processed);
	// 1. 基础字符过滤 - 只允许数字、逗号、分号、负号
	processed = processed.replace(/[^0-9,，;；\-]/g, '');
	// 暂时简化，只做基础处理
	if (isRealtime) {
		return processed;
	}
	const warnings = [];
	// 3. 移除数字0
	processed = removeZeroNumbers(processed, warnings);
	// 4. 移除-1以外的负数
	processed = removeNegativeNumbersExceptMinusOne(processed, warnings);
	// 5. 限制分号数量和队伍数量（牧野争霸最多2个队伍，即最多1个分号）
	const semicolons = (processed.match(/[;]/g) || []).length;
	if (semicolons > 2) {
		processed = processed.split(';').slice(0, 3).join(';');
		warnings.push('最多3个队伍');
	}
	const teams = processed.split(';');
	if (myzb_countActiveTeams(teams) > 3) {
		warnings.push('最多上阵3个队伍');
	}
	// 6. 处理-1混合队伍
	const cleanedTeams = teams.map(team => {
		const heroes = team.split(',').filter(h => h.trim());
		if (heroes.includes('-1')) {
			const others = heroes.filter(h => h !== '-1');
			if (others.length > 0) {
				warnings.push(`-1队伍已清理其他守卫`);
			}
			return '-1';
		}
		return heroes.join(',');
	});
	processed = cleanedTeams.join(';');
	// 7. 移除重复数字
	processed = removeDuplicateNumbers(processed, warnings);
	// 显示警告信息
	if (warnings.length > 0 && !isRealtime) {
		ElMessage.warning(warnings.join('，') + '，已自动处理');
	}
	processed = processed.replace(/[,;]+$/g, '');// 移除末尾的逗号或分号
	return processed;
}
async function myzb_loadHeroList() {
	// 设置加载状态
	loadingStates.value.myzb_heroList = true;
	try {
		let str = await shark.invoke('getMyzbHeroList');
		if (str.startsWith("加载失败")) {
			ElMessage.error(str);
			return;
		}
		const processed = myzb_validateAndProcessInput(str, true);
		shark.rule.myzb_heroList = processed;
		myzb_parseHeroList();
		ElMessage.success(`加载成功`);
	} catch (error) {
		ElMessage.error('加载失败，请运行插件后重试');
	} finally {
		// 清除加载状态
		loadingStates.value.myzb_heroList = false;
	}
}
// 牧野争霸处理输入
function myzb_handleHeroListInput(value) {
	const processed = myzb_validateAndProcessInput(value, true);
	if (processed !== value) {
		shark.rule.myzb_heroList = processed;
	}
	myzb_parseHeroList();
}
//牧野争霸失去焦点
function myzb_handleHeroListBlur() {
	const processed = myzb_validateAndProcessInput(shark.rule.myzb_heroList);
	if (processed !== shark.rule.myzb_heroList) {
		shark.rule.myzb_heroList = processed;
	}
	myzb_parseHeroList();
}
// 竞技场统一的输入验证和处理函数
async function jjc_loadHeroList(ruleKey = 'jjc_heroList') {
	if (!(ruleKey in loadingStates.value)) {
		loadingStates.value[ruleKey] = false;
	}
	loadingStates.value[ruleKey] = true;
	try {
		let str = await shark.invoke('getJjcHeroList', ruleKey);
		if (str.startsWith("加载失败")) {
			ElMessage.error(str);
			return;
		}
		const processed = validateAndProcessInput(str, true);
		shark.rule[ruleKey] = processed;
		ElMessage.success(`加载成功`);
	} catch (error) {
		ElMessage.error('加载失败，请运行插件后重试');
	} finally {
		loadingStates.value[ruleKey] = false;
	}
}
// 竞技场处理输入
function jjc_handleHeroListInput(ruleKey, value) {
	const processed = validateAndProcessInput(value, true);
	if (processed !== value) {
		shark.rule[ruleKey] = processed;
	}
}
//竞技场失去焦点
function jjc_handleHeroListBlur(ruleKey) {
	const processed = validateAndProcessInput(shark.rule[ruleKey], false);
	if (processed !== shark.rule[ruleKey]) {
		shark.rule[ruleKey] = processed;
	}
}
// 牧野争霸商店配置
let myzb_yxbg_shopList = [
	{
		type: 1,
		name: "紫霄天藏",
		goods: [
			{ name: "牧野背景(30天)x1(价1200,限1)", value: 1, price: 1200, limit: 1 },
			{ name: "牧野争霸房子x1(价960,限1)", value: 2, price: 960, limit: 1 },
			{ name: "牧野争霸矿山x1(价960,限1)", value: 3, price: 960, limit: 1 },
			{ name: "牧野争霸魔法池x1(价960,限1)", value: 4, price: 960, limit: 1 },
			{ name: "牧野争霸小摊x1(价480,限1)", value: 5, price: 480, limit: 1 },
			{ name: "牧野争霸狗窝x1(价480,限1)", value: 6, price: 480, limit: 1 },
			{ name: "牧野争霸码头x1(价480,限1)", value: 7, price: 480, limit: 1 },
			{ name: "牧野争霸加工坊x1(价240,限1)", value: 8, price: 240, limit: 1 },
			{ name: "天命种子x5(价140,限20)", value: 9, price: 140, limit: 20 },
			{ name: "特级强力碎片x5(价210,限20)", value: 10, price: 210, limit: 20 },
			{ name: "家族科技点x200(价60,限5)", value: 11, price: 60, limit: 5 },
			{ name: "高级忘尘丹x1(价1400,限1)", value: 12, price: 1400, limit: 1 },
			{ name: "特级忘尘丹x1(价5250,限1)", value: 13, price: 5250, limit: 1 }
		]
	},
	{
		type: 2,
		name: "玄光秘阁",
		goods: [
			{ name: "天命种子x5(价160,限20)", value: 1, price: 160, limit: 20 },
			{ name: "特级强力碎片x5(价240,限20)", value: 2, price: 240, limit: 20 },
			{ name: "家族科技点x200(价70,限5)", value: 3, price: 70, limit: 5 },
			{ name: "神奇绿液x10(价80,限5)", value: 4, price: 80, limit: 5 },
			{ name: "特级体力碎片x5(价160,限20)", value: 5, price: 160, limit: 20 },
			{ name: "仙铸灵粹x1(价80,限10)", value: 6, price: 80, limit: 10 },
			{ name: "特级技能选择包x10(价400,限10)", value: 7, price: 400, limit: 10 },
			{ name: "星星石x100(价800,限10)", value: 8, price: 800, limit: 10 },
			{ name: "高级忘尘丹x1(价1600,限1)", value: 9, price: 1600, limit: 1 },
			{ name: "特级忘尘丹x1(价6000,限1)", value: 10, price: 6000, limit: 1 },
			{ name: "淬灵石x10(价160,限5)", value: 11, price: 160, limit: 5 }
		]
	},
	{
		type: 3,
		name: "青冥宝斋",
		goods: [
			{ name: "云庐背景(30天)x1(价400,限1)", value: 1, price: 400, limit: 1 },
			{ name: "云庐竹隐房子x1(价320,限1)", value: 2, price: 320, limit: 1 },
			{ name: "云庐竹隐矿山x1(价320,限1)", value: 3, price: 320, limit: 1 },
			{ name: "云庐竹隐魔法池x1(价320,限1)", value: 4, price: 320, limit: 1 },
			{ name: "云庐竹隐小摊x1(价160,限1)", value: 5, price: 160, limit: 1 },
			{ name: "云庐竹隐狗窝x1(价160,限1)", value: 6, price: 160, limit: 1 },
			{ name: "云庐竹隐码头x1(价160,限1)", value: 7, price: 160, limit: 1 },
			{ name: "云庐竹隐加工坊x1(价80,限1)", value: 8, price: 80, limit: 1 },
			{ name: "神奇绿液x10(价100,限10)", value: 9, price: 100, limit: 10 },
			{ name: "家族科技点x100(价45,限10)", value: 10, price: 45, limit: 10 },
			{ name: "神兽材料随机包x10(价60,限10)", value: 11, price: 60, limit: 10 },
			{ name: "特级技能选择包x5(价225,限10)", value: 12, price: 225, limit: 10 },
			{ name: "天命种子x5(价180,限20)", value: 13, price: 180, limit: 20 },
			{ name: "特级体力种子x5(价180,限20)", value: 14, price: 180, limit: 20 },
			{ name: "特级经验种子x5(价180,限20)", value: 15, price: 180, limit: 20 },
			{ name: "高级洗练种子x5(价180,限20)", value: 16, price: 180, limit: 20 },
			{ name: "星星石x10(价90,限10)", value: 17, price: 90, limit: 10 },
			{ name: "速度种子x5(价110,限10)", value: 18, price: 110, limit: 10 },
			{ name: "仙铸灵粹x1(价90,限10)", value: 19, price: 90, limit: 10 },
			{ name: "普通忘尘丹x1(价90,限10)", value: 20, price: 90, limit: 10 },
			{ name: "高级忘尘丹x1(价1800,限1)", value: 21, price: 1800, limit: 1 },
			{ name: "淬灵石x10(价200,限20)", value: 22, price: 200, limit: 20 }
		]
	}
];

// 神铸灵宝相关选项
const setorderOptions = ref([
	{ name: "关闭", value: 1 },
	{ name: "指定守卫序号", value: 2 },
	{ name: "30级及以上", value: 30 },
	{ name: "35级及以上", value: 35 },
	{ name: "40级及以上", value: 40 },
	{ name: "45级及以上", value: 45 },
	{ name: "50级", value: 50 }
]);

const xzlb_cjOptions = ref([
	{ name: "免费一次", value: 1 },
	{ name: "神铸一次", value: 2 },
	{ name: "神铸十次", value: 3 },
	{ name: "领取累抽奖励", value: 4 },
	{ name: "到达上限后只进行免费抽奖", value: 5 }
]);

const szlb_tx = ref([
	{ name: "玉、扇、剑", value: 1 },
	{ name: "琴、氅、瓶", value: 2 }
]);

// 守卫序号相关
const guardNumbers = ref([]); // 存储解析后的守卫序号数组

// 加载状态管理
const loadingStates = ref({
	slt_heroList: false,
	slt_heroList12: false,
	slt_heroList15: false,
	slt_heroList18: false,
	jzz_heroList: false,
	zxz_heroList: false,
	myzb_heroList: false,
	tt_heroList: false,
	jjc_heroList: false,
	yz_heroList: false,
	jjc_backup_heroList: false,
	yz_backup_heroList: false,
	yz_leave: false,
});
// 验证和格式化守卫序号
const validateGuardNumbers = () => {
	// 使用通用的validateAndProcessInput函数进行处理
	const processed = validateAndProcessInput(shark.rule.setindex, false);
	if (processed !== shark.rule.setindex) {
		shark.rule.setindex = processed;
	}

	// 如果处理后为空，直接返回
	if (!processed) {
		return;
	}

	// 分割并转换为数字数组
	const numbers = processed.split(',')
		.map(item => item.trim())
		.filter(item => item !== '')
		.map(item => parseInt(item));

	// 如果没有有效数字，直接返回
	if (numbers.length === 0) {
		shark.rule.setindex = '';
		return;
	}

	// 合并到现有列表，去重
	const combinedNumbers = [...guardNumbers.value];
	numbers.forEach(num => {
		if (!combinedNumbers.includes(num)) {
			combinedNumbers.push(num);
		}
	});

	guardNumbers.value = combinedNumbers;

	// 存储到专门的字段供后台使用
	shark.rule.setindex_list = combinedNumbers;

	// 清空文本框
	shark.rule.setindex = '';
};

// 删除指定的守卫序号
const removeGuardNumber = (numToRemove, event) => {
	if (event) {
		event.stopPropagation();
		event.preventDefault();
	}
	guardNumbers.value = guardNumbers.value.filter(num => num !== numToRemove);
	shark.rule.setindex_list = guardNumbers.value;
};

// 清空所有守卫序号
const clearAllGuardNumbers = (event) => {
	if (event) {
		event.stopPropagation();
	}
	guardNumbers.value = [];
	shark.rule.setindex_list = [];
};

// 鱼跃龙门相关变量
const yyld_qqInput = ref('');

const yyld_qqTags = computed(() => {
	// 严格的空值检查
	if (!shark.rule.yyld_invite_qq || shark.rule.yyld_invite_qq === null || shark.rule.yyld_invite_qq === undefined) return [];

	// 确保是字符串类型
	const qqStr = String(shark.rule.yyld_invite_qq);
	const qqs = qqStr
		.split(',')
		.map(qq => qq.trim())
		.filter(qq => /^\d+$/.test(qq) && qq.length > 4 && qq.length < 12); // 只保留纯数字且长度大于4小于12
	return [...new Set(qqs)];
});

let yyld_fertdesc = [
	{ key: "1", title: "普通化肥1小时" },
	{ key: "2", title: "高速化肥2.5小时" },
	{ key: "3", title: "急速化肥5.5小时" },
	{ key: "7", title: "飞速化肥8小时" },
	{ key: "30", title: "普通有机化肥1小时" },
	{ key: "31", title: "高速有机化肥2.5小时" },
	{ key: "32", title: "急速有机化肥5.5小时" },
	{ key: "33", title: "飞速有机化肥8小时" },
];

const yyld_handleQQInput = () => {
	// 严格的空值检查
	if (!yyld_qqInput.value || yyld_qqInput.value === null || yyld_qqInput.value === undefined) return;

	// 确保输入值是字符串类型
	const inputValue = String(yyld_qqInput.value);
	const inputArr = inputValue.split(',').map(q => q.trim());

	// 确保shark.rule.yyld_invite_qq存在并是字符串类型
	const currentRuleValue = shark.rule.yyld_invite_qq || '';
	const currentQQs = currentRuleValue ?
		String(currentRuleValue).split(',').map(qq => qq.trim()) : [];
	let added = 0, failed = 0, failMsg = '';

	for (const newQQ of inputArr) {
		// 跳过空字符串
		if (!newQQ || newQQ === '') continue;

		if (!/^\d+$/.test(newQQ)) {
			failMsg = 'QQ号必须为纯数字';
			failed++;
			continue;
		}
		if (newQQ.length <= 4 || newQQ.length >= 12) {
			failMsg = 'QQ号长度需大于4且小于12位';
			failed++;
			continue;
		}
		if (currentQQs.includes(newQQ)) {
			failMsg = '不能重复添加QQ号';
			failed++;
			continue;
		}
		if (currentQQs.length >= 10) {
			failMsg = '最多只能添加10个QQ号';
			failed++;
			break;
		}
		currentQQs.push(newQQ);
		added++;
	}
	shark.rule.yyld_invite_qq = currentQQs.join(',');
	if (added > 0) {
		ElMessage.success(`成功添加${added}个QQ`);
	} else if (failed > 0 && failMsg) {
		ElMessage.error(`添加失败：${failMsg}`);
	}
	yyld_qqInput.value = '';
};

const yyld_removeQQ = (index) => {
	const currentQQs = yyld_qqTags.value;
	// 添加数组边界检查
	if (index >= 0 && index < currentQQs.length) {
		currentQQs.splice(index, 1);
		shark.rule.yyld_invite_qq = currentQQs.join(',');
	}
};

const yyld_clearAllQQ = () => {
	shark.rule.yyld_invite_qq = '';
	yyld_qqInput.value = '';
	ElMessage.success('已清空所有QQ号');
};

// 试炼塔相关 - 队伍配置数据（支持单队伍与12/15/18三种队伍）
const slt_teamConfig = reactive({
	team: [],
	team12: [],
	team15: [],
	team18: []
});

// 试炼塔相关 - 拖拽相关数据
let slt_dragData = { team: '', index: -1 };

// 试炼塔相关 - 计算属性：判断队伍是否有守卫
const slt_hasHeroes = computed(() => {
	return slt_teamConfig.team.length > 0;
});

// 试炼塔相关 - 每个字段的最大数量限制
function slt_getMaxCountByField(field) {
	switch (field) {
		case 'slt_heroList12':
			return 12;
		case 'slt_heroList15':
			return 15;
		case 'slt_heroList18':
			return 18;
		default:
			return Infinity;
	}
}

// 试炼塔相关 - 解析上阵队伍字符串
function slt_parseHeroList(field = 'slt_heroList') {
	const value = shark.rule[field];
	// 严格的空值检查
	if (!value || value === null || value === undefined) {
		if (field === 'slt_heroList') slt_teamConfig.team = [];
		else if (field === 'slt_heroList12') slt_teamConfig.team12 = [];
		else if (field === 'slt_heroList15') slt_teamConfig.team15 = [];
		else if (field === 'slt_heroList18') slt_teamConfig.team18 = [];
		return;
	}
	try {
		// 确保是字符串类型
		const valueStr = String(value);
		const heroes = valueStr.split(/[,，]/)
			.map(hero => hero.trim())
			.filter(hero => hero !== '')
			.map(hero => {
				const num = parseInt(hero);
				return isNaN(num) ? hero : num;
			});

		const list = heroes.length ? heroes : [];
		if (field === 'slt_heroList') slt_teamConfig.team = list;
		else if (field === 'slt_heroList12') slt_teamConfig.team12 = list;
		else if (field === 'slt_heroList15') slt_teamConfig.team15 = list;
		else if (field === 'slt_heroList18') slt_teamConfig.team18 = list;
	} catch (error) {
		ElMessage.error('队伍配置格式错误');
		// 确保在错误时也设置空数组
		if (field === 'slt_heroList') slt_teamConfig.team = [];
		else if (field === 'slt_heroList12') slt_teamConfig.team12 = [];
		else if (field === 'slt_heroList15') slt_teamConfig.team15 = [];
		else if (field === 'slt_heroList18') slt_teamConfig.team18 = [];
	}
}

// 试炼塔相关 - 删除守卫
function slt_removeHero(teamKey, index) {
	const arr = teamKey === 'team' ? slt_teamConfig.team : slt_teamConfig[teamKey];
	if (!arr) return;
	arr.splice(index, 1);
	slt_updateHeroList(teamKey);
}

// 试炼塔相关 - 拖拽开始
function slt_handleDragStart(event, teamKey, index) {
	slt_dragData.team = teamKey;
	slt_dragData.index = index;
	event.dataTransfer.effectAllowed = 'move';
}

// 试炼塔相关 - 拖拽放置
function slt_handleDrop(event, targetTeamKey, targetIndex) {
	event.preventDefault();

	if (slt_dragData.index === targetIndex) {
		return;
	}

	const sourceIndex = slt_dragData.index;

	// 移动元素（按队伍键处理）
	const arr = targetTeamKey === 'team' ? slt_teamConfig.team : slt_teamConfig[targetTeamKey];
	if (!arr) return;
	const draggedItem = arr[sourceIndex];
	arr.splice(sourceIndex, 1);
	arr.splice(targetIndex, 0, draggedItem);

	slt_updateHeroList(targetTeamKey);
}

// 试炼塔相关 - 更新上阵队伍字符串
function slt_updateHeroList(teamKey = 'team') {
	const team = teamKey === 'team' ? slt_teamConfig.team : slt_teamConfig[teamKey];
	const field = teamKey === 'team' ? 'slt_heroList' : `slt_heroList${teamKey.replace('team', '')}`;
	shark.rule[field] = team && team.length ? team.join(',') : '';
}

// 试炼塔相关 - 统一的输入验证和处理函数
function slt_validateAndProcessInput(value, isRealtime = false, field = 'slt_heroList') {
	// 严格的空值检查
	if (value === null || value === undefined || value === '') return '';
	// 确保value是字符串类型
	let processed = String(value);
	const maxCount = slt_getMaxCountByField(field);
	processed = normalizeDelimiters(processed);
	processed = processed.replace(/[^0-9,，]/g, '');
	// 实时模式：基础处理 + 数量限制（不弹警告）
	if (isRealtime) {
		const parts = processed.split(',').filter(p => p !== '');
		if (parts.length > maxCount) {
			processed = parts.slice(0, maxCount).join(',');
		}
		return processed;
	}
	const warnings = [];
	// 5. 移除数字0
	processed = removeZeroNumbers(processed, warnings);
	// 6. 移除重复数字
	processed = removeDuplicateNumbersSimple(processed, warnings);
	// 7. 数量限制（仅在非实时模式下提示）
	const validHeroes = processed.split(',').filter(hero => hero.trim());
	if (validHeroes.length > maxCount) {
		validHeroes.splice(maxCount);
		if (maxCount !== Infinity) {
			warnings.push(`最多只能设置${maxCount}个守卫编号`);
		}
	}
	processed = validHeroes.join(',');
	// 显示警告信息
	if (warnings.length > 0 && !isRealtime) {
		ElMessage.warning(warnings.join('，') + '，已自动处理');
	}
	processed = processed.replace(/[,;]+$/g, '');// 移除末尾的逗号或分号
	return processed;
}

// 试炼塔相关 - 处理输入
function slt_handleHeroListInput(value, field = 'slt_heroList') {
	// 添加空值检查
	if (value === null || value === undefined) {
		value = '';
	}
	const processed = slt_validateAndProcessInput(value, true, field);
	if (processed !== value) {
		shark.rule[field] = processed;
	}
	slt_parseHeroList(field);
}
//试炼塔失去焦点
function slt_handleHeroListBlur(field = 'slt_heroList') {
	// 确保shark.rule[field]存在
	const currentValue = shark.rule[field] || '';
	const processed = slt_validateAndProcessInput(currentValue, false, field);
	if (processed !== currentValue) {
		shark.rule[field] = processed;
	}
	slt_parseHeroList(field);
}

async function slt_loadHeroList(type = 10) {
	let field = "";
	if (type == 10) field = 'slt_heroList'
	else if (type == 12) field = 'slt_heroList12'
	else if (type == 15) field = 'slt_heroList15'
	else if (type == 18) field = 'slt_heroList18'

	// 设置加载状态
	loadingStates.value[field] = true;

	try {
		// 调用后端接口获取配置
		let str = await shark.invoke('getSltHeroList', type);
		// 添加更严格的返回值检查
		if (!str || typeof str !== 'string') {
			ElMessage.error('加载失败：返回数据格式错误');
			return;
		}
		if (str.startsWith("加载失败")) {
			ElMessage.error(str);
			return;
		}
		// 设置对应文本框的值
		shark.rule[field] = str;
		// 触发解析和更新
		slt_parseHeroList(field);
		ElMessage.success(`加载成功`);
	} catch (error) {
		ElMessage.error('加载失败，请运行插件后重试');
	} finally {
		// 清除加载状态
		loadingStates.value[field] = false;
	}
}
/**
 * 退出队伍操作，包含确认提示
 */
async function yz_leave() {
	try {
		await ElMessageBox.confirm('确定要退出当前队伍吗？', '提示', {
			confirmButtonText: '确定',
			cancelButtonText: '取消',
			type: 'warning',
			customClass: 'yz-leave-confirm-box'
		});
	} catch {
		return;
	}
	// 设置加载状态
	loadingStates.value['yz_leave'] = true;
	try {
		let str = await shark.invoke('yz_leave');
		if (!str || typeof str !== 'string') {
			ElMessage.error('操作失败：返回数据格式错误');
			return;
		}
		if (str !== '操作成功') {
			ElMessage.error(str);
			return;
		}
		ElMessage.success(`操作成功`);
	} catch (error) {
		ElMessage.error('操作失败，请运行插件后重试');
	} finally {
		// 清除加载状态
		loadingStates.value['yz_leave'] = false;
	}
}
// 试炼塔相关 - 响应式数据
const slt_teamList = ref([]);

// 通天塔相关 - 队伍配置
const ttt_teamConfig = reactive({
	team: []
});

// 通天塔相关 - 拖拽相关数据
let ttt_dragData = { team: '', index: -1 };

// 通天塔相关 - 计算属性：判断队伍是否有守卫
const ttt_hasHeroes = computed(() => {
	return ttt_teamConfig.team.length > 0;
});

// 通天塔相关 - 解析上阵队伍字符串
function ttt_parseHeroList() {
	// 严格的空值检查
	if (!shark.rule.tt_heroList || shark.rule.tt_heroList === null || shark.rule.tt_heroList === undefined) {
		ttt_teamConfig.team = [];
		return;
	}
	try {
		// 确保是字符串类型
		const heroListStr = String(shark.rule.tt_heroList);
		const heroes = heroListStr.split(/[,，]/)
			.map(hero => hero.trim())
			.filter(hero => hero !== '')
			.map(hero => {
				const num = parseInt(hero);
				return isNaN(num) ? hero : num;
			});

		ttt_teamConfig.team = heroes.length ? heroes : [];
	} catch (error) {
		ElMessage.error('队伍配置格式错误');
		ttt_teamConfig.team = [];
	}
}

// 通天塔相关 - 删除守卫
function ttt_removeHero(teamKey, index) {
	ttt_teamConfig.team.splice(index, 1);
	ttt_updateHeroList();
}

// 通天塔相关 - 拖拽开始
function ttt_handleDragStart(event, team, index) {
	ttt_dragData.team = 'team';
	ttt_dragData.index = index;
	event.dataTransfer.effectAllowed = 'move';
}

// 通天塔相关 - 拖拽放置
function ttt_handleDrop(event, targetTeam, targetIndex) {
	event.preventDefault();
	if (ttt_dragData.index === targetIndex) {
		return;
	}
	const sourceIndex = ttt_dragData.index;
	// 移动元素
	const draggedItem = ttt_teamConfig.team[sourceIndex];
	ttt_teamConfig.team.splice(sourceIndex, 1);
	ttt_teamConfig.team.splice(targetIndex, 0, draggedItem);
	ttt_updateHeroList();
}

// 通天塔相关 - 更新上阵队伍字符串
function ttt_updateHeroList() {
	const team = ttt_teamConfig.team;
	shark.rule.tt_heroList = team.length ? team.join(',') : '';
}
// 通天塔相关 - 统一的输入验证和处理函数
async function tt_loadHeroList() {
	// 设置加载状态
	loadingStates.value.tt_heroList = true;
	try {
		let str = await shark.invoke('getTtHeroList');
		// 添加更严格的返回值检查
		if (!str || typeof str !== 'string') {
			ElMessage.error('加载失败：返回数据格式错误');
			return;
		}
		if (str.startsWith("加载失败")) {
			ElMessage.error(str);
			return;
		}
		const processed = validateAndProcessInput(str, true);
		shark.rule.tt_heroList = processed;
		ttt_parseHeroList();
		ElMessage.success(`加载成功`);
	} catch (error) {
		ElMessage.error('加载失败，请运行插件后重试');
	} finally {
		// 清除加载状态
		loadingStates.value.tt_heroList = false;
	}
}
// 通天塔相关 - 处理输入
function ttt_handleHeroListInput(value) {
	// 添加空值检查
	if (value === null || value === undefined) {
		value = '';
	}
	const processed = validateAndProcessInput(value, true);
	if (processed !== value) {
		shark.rule.tt_heroList = processed;
	}
	ttt_parseHeroList();
}

//通天塔失去焦点时处理输入
function ttt_handleHeroListBlur() {
	// 确保shark.rule.tt_heroList存在
	const currentValue = shark.rule.tt_heroList || '';
	const processed = validateAndProcessInput(currentValue);
	if (processed !== currentValue) {
		shark.rule.tt_heroList = processed;
	}
	ttt_parseHeroList();
}

const slt_buffList = ref([]);
const slt_levelList = ref([]);
const blxj_rewardList = ref([]);
const shdj_rewardList = ref([]);
const dfw_rewardList = ref([]);
const magicSeedList = ref([]);
const jingjin_rewardList1 = ref([]);
const jingjin_rewardList2 = ref([]);



const slt_hpList = [
	{ name: "每次攻击前补血", value: 0 },
	{ name: "有守卫空血时补血", value: 1 },
	{ name: "boss前补血", value: 2 }
];

const slt_loseList = [
	{ name: "返回营地", value: 1 },
	{ name: "更改营地", value: 2 }
];

// 常量配置
const CONSTANTS = {
	QQ: {
		MIN_LENGTH: 5,
		MAX_LENGTH: 11,
		SELF_MAX_COUNT: 4,
		OTHER_MAX_COUNT: 10,
		PATTERN: /^\d+$/
	},
	DEFAULTS: {
		FORCE: 100,
		SLEEP: 60
	}
};

// 错误信息配置
const ERROR_MESSAGES = {
	QQ_FORMAT: 'QQ号必须为纯数字',
	QQ_LENGTH: `QQ号长度需${CONSTANTS.QQ.MIN_LENGTH}-${CONSTANTS.QQ.MAX_LENGTH}位`,
	QQ_DUPLICATE: '不能重复添加QQ号',
	QQ_LIMIT_SELF: `最多只能添加${CONSTANTS.QQ.SELF_MAX_COUNT}个QQ号`,
	QQ_LIMIT_OTHER: `最多只能添加${CONSTANTS.QQ.OTHER_MAX_COUNT}个QQ号`
};

// 远征相关变量
const selfQQInput = ref('');
const otherQQInput = ref('');

// 图片加载错误处理
const imageError = ref(false);
const onImageError = () => {
	imageError.value = true;
	console.log('图片加载失败，请检查base64编码是否正确');
};

const showImageDialog = ref(false);

const showStarryBg = ref(false);

// 通用默认值设置方法
const setDefaultValue = (rulePath, defaultValue) => {
	if (shark.rule[rulePath] == undefined) {
		shark.rule[rulePath] = defaultValue;
	}
};

// 批量设置默认值
const initializeDefaults = () => {
	// 竞技场配置
	setDefaultValue('jjc_enable', false);
	setDefaultValue('jjc_StartTime', 1);
	setDefaultValue('jjc_SleepTime', 30);
	setDefaultValue('jjc_dont_run_thursday', true);
	setDefaultValue('jjc_auto_get_daily_gift', true);
	setDefaultValue('jjc_auto_get_monthly_gift', true);
	setDefaultValue('jjc_free_refresh', true);
	setDefaultValue('jjc_opponent_power', 10);
	setDefaultValue('jjc_choice', '0');
	setDefaultValue('jjc_heroList', '-1');
	// 远征配置
	setDefaultValue('yz_enable', false);
	setDefaultValue('yz_choice', '1');
	setDefaultValue('yz_self_check', '1');
	setDefaultValue('yz_self_space', 4);
	setDefaultValue('yz_other_check', '1');
	setDefaultValue('yz_sleep', 30);
	setDefaultValue('yz_show_qq', false);
	// 试炼塔配置
	setDefaultValue('slt_enable', false);
	setDefaultValue('slt_choice', '0');
	setDefaultValue('slt_showPreview', false);
	setDefaultValue('slt_sleep_set', 60);
	setDefaultValue('slt_firstGroup', []);
	setDefaultValue('slt_firstBuff', []);
	setDefaultValue('slt_heroblood_add', 2);
	setDefaultValue('slt_losswin_set', 1);
	//神铸灵宝配置
	setDefaultValue('szlb_enable', false);
	setDefaultValue('time_interval', 60);
	setDefaultValue('xzlb_cj', []);
	setDefaultValue('txlb_cj', []);
	setDefaultValue('szlb_complete_task', false);
	setDefaultValue('setorder', 1);
	setDefaultValue('auto_change', true);
	setDefaultValue('forbid_1star', false);
	setDefaultValue('forbid_1level', false);
	setDefaultValue('forbid_same_quality', false);
	setDefaultValue('forbid_locked', false);
	setDefaultValue('xzlb_lingcui_choice', 1);
	setDefaultValue('tx_szlb_pool', 1);
	// 鱼跃龙门配置
	setDefaultValue('yyld_enable', false);
	setDefaultValue('yyld_begin', 6);
	setDefaultValue('yyld_jump_end', 20);
	setDefaultValue('yyld_invite_auto', true);
	setDefaultValue('yyld_jump_auto', true);
	setDefaultValue('yyld_receive_auto', true);
	setDefaultValue('yyld_rank_gift', true);
	setDefaultValue('yyld_usecrop', true);
	setDefaultValue('yyld_xiaotan', true);
	setDefaultValue('yyld_shifei', true);
	setDefaultValue('yyld_land', 1);
	setDefaultValue('yyld_fertilizer', '1');
	setDefaultValue('yyld_sleep', 60);
	// 仙皇点将配置
	setDefaultValue('shdj_enable', false);
	setDefaultValue('shdj_auto_draw1', false);
	setDefaultValue('shdj_auto_draw5', false);
	setDefaultValue('shdj_exc', []);
	setDefaultValue('shdj_auto_exc', false);
	setDefaultValue('shdj_excTime', '2');
	setDefaultValue('shdj_sleep', 60);
	//寻宝阁配置
	setDefaultValue('xbg_enable', false);
	setDefaultValue('xbg_chouNum', 1);
	setDefaultValue('xbg_resetNum', 0);
	setDefaultValue('xbg_sleep', 120);
	// 大富翁配置
	setDefaultValue('dfw_enable', false);
	setDefaultValue('dfw_playCnt', '0');
	setDefaultValue('dfw_qybuy', false);
	setDefaultValue('dfw_jzbuy', false);
	setDefaultValue('dfw_exc', '');
	setDefaultValue('dfw_sleep', 60);
	// 兑换淬灵石配置
	setDefaultValue('dhcls_enable', false);
	setDefaultValue('dhcls_auto_cylc', false);
	setDefaultValue('dhcls_auto_shlc', false);
	setDefaultValue('dhcls_auto_fsqy', false);
	setDefaultValue('dhcls_auto_dq', false);
	setDefaultValue('dhcls_auto_jz', false);
	setDefaultValue('dhcls_cylc_count', 500);
	setDefaultValue('dhcls_shlc_count', 500);
	setDefaultValue('dhcls_fsqy_count', 500);
	setDefaultValue('dhcls_dq_count', 500);
	setDefaultValue('dhcls_jz_count', 10000);
	setDefaultValue('dhcls_sleep', 60);
	// 其他配置
	setDefaultValue('other_auto_7day_gift', true);
	setDefaultValue('other_auto_daily_gift', true);
	setDefaultValue('other_auto_star_gift', true);
	setDefaultValue('other_auto_refresh_crystal', true);
	setDefaultValue('other_auto_fsqy_gift', true);
	setDefaultValue('other_auto_daily_task', true);
	setDefaultValue('other_auto_open_random_gift', false);
	setDefaultValue('other_auto_get_xyseed', true);
	setDefaultValue('other_auto_get_crystal', true);
	setDefaultValue('other_auto_get_daily_limitation', false);
	setDefaultValue('other_auto_get_1000_guard', false);
	setDefaultValue('other_sleep', 60);
	// 通天塔配置
	setDefaultValue('tt_upway', ["0"]);
	setDefaultValue('tt_choice', '0');
	setDefaultValue('tt_heroList', '');
	setDefaultValue('tt_downway', ["2"]);
	setDefaultValue('tt_limit', 200);
	setDefaultValue('tt_downblood', 10000);
	setDefaultValue('tt_minphy', 50);
	setDefaultValue('tt_enable', false);
	setDefaultValue('tt_sleep', 60);
	setDefaultValue('tt_buyList', []);
	setDefaultValue('tt_auto_buy_crystal', false);
	// 通天塔晶石兑换选项默认值
	setDefaultValue('tt_crystal_exchange_critical_shard', false);
	setDefaultValue('tt_crystal_exchange_dodge_shard', false);
	setDefaultValue('tt_crystal_exchange_lifesteal_shard', false);
	setDefaultValue('tt_crystal_exchange_defense_shard', false);
	setDefaultValue('tt_crystal_exchange_white_nutrient', false);
	setDefaultValue('tt_crystal_exchange_yellow_nutrient', false);
	setDefaultValue('tt_crystal_exchange_red_nutrient', false);
	setDefaultValue('tt_crystal_exchange_advanced_critical_shard', false);
	setDefaultValue('tt_crystal_exchange_advanced_dodge_shard', false);
	setDefaultValue('tt_crystal_exchange_advanced_lifesteal_shard', false);
	setDefaultValue('tt_crystal_exchange_advanced_defense_shard', false);
	setDefaultValue('tt_crystal_exchange_three_color_essence', false);
	setDefaultValue('tt_crystal_exchange_seven_color_essence', false);
	setDefaultValue('tt_crystal_exchange_intermediate_stamina_fruit', false);
	setDefaultValue('tt_crystal_exchange_advanced_stamina_fruit', false);
	setDefaultValue('tt_crystal_exchange_intermediate_exp_fruit', false);
	setDefaultValue('tt_crystal_exchange_advanced_exp_fruit', false);
	setDefaultValue('tt_crystal_exchange_intermediate_refine_fruit', false);
	setDefaultValue('tt_crystal_exchange_common_dust_pill', false);
	setDefaultValue('tt_crystal_exchange_advanced_dust_pill', false);
	setDefaultValue('tt_crystal_exchange_special_dust_pill', false);
	setDefaultValue('tt_crystal_exchange_star_stone', false);
	setDefaultValue('tt_crystal_exchange_fine_warrior_sword0', false);
	setDefaultValue('tt_crystal_exchange_fine_warrior_armor0', false);
	setDefaultValue('tt_crystal_exchange_fine_warrior_ring0', false);
	setDefaultValue('tt_crystal_exchange_fine_warrior_ornament0', false);
	setDefaultValue('tt_crystal_exchange_fine_warrior_sword', false);
	setDefaultValue('tt_crystal_exchange_fine_warrior_armor', false);
	setDefaultValue('tt_crystal_exchange_fine_warrior_ring', false);
	setDefaultValue('tt_crystal_exchange_fine_warrior_ornament', false);
	// 家族战配置
	setDefaultValue('jzz_heroList', '');
	setDefaultValue('jzz_auto_blood_type', 1);
	setDefaultValue('jzz_choice', '2');
	setDefaultValue('jzz_refill_potion', true);
	setDefaultValue('jzz_use_potion', true);
	setDefaultValue('jzz_auto_get', true);
	setDefaultValue('jzz_print_not_join', false);
	setDefaultValue('jzz_use_order', 2);
	setDefaultValue('jzz_showPreview', false);
	// 牧野争霸配置
	setDefaultValue('myzb_enable', false);
	setDefaultValue('myzb_heroList', "-1;-1;-1");
	setDefaultValue('myzb_auto_sign', true);
	setDefaultValue('myzb_auto_up', true);
	setDefaultValue('myzb_auto_get', true);
	setDefaultValue('myzb_choice', '2');
	setDefaultValue('myzb_sleep_set', 60);
	setDefaultValue('myzb_zxtc_exc', []);
	setDefaultValue('myzb_xgmg_exc', []);
	setDefaultValue('myzb_qmbz_exc', []);
	setDefaultValue('myzb_showPreview', false);
	// 诛仙阵配置
	setDefaultValue('zxz_enable', false);
	setDefaultValue('zxz_qiyong', false);
	setDefaultValue('zxz_onlyEquip', false);
	setDefaultValue('zxz_equip_mode', 1);
	setDefaultValue('zxz_down', false);
	setDefaultValue('zxz_choice', '2');
	setDefaultValue('zxz_zTime', 22);
	setDefaultValue('zxz_enable_wait', false);
	setDefaultValue('zxz_auto_blood_type', 3);
	setDefaultValue('zxz_auto_get', false);
	setDefaultValue('zxz_minHp', 0);
	setDefaultValue('zxz_sleep', 60);
	setDefaultValue('zxz_concurrency', 4);
	setDefaultValue('zxz_equipCards', []);
	setDefaultValue('zxz_attackTeams', []);
	setDefaultValue('zxz_formationLevel', []);
	setDefaultValue('zxz_attackOrders', []);
	setDefaultValue('zxz_attackEquipEnable', []);
	setDefaultValue('zxz_attackEquipCardId', []);
	setDefaultValue('zxz_autoAttack', true);
	setDefaultValue('zxz_defaultOrder', true);

	// 汴梁星聚配置
	setDefaultValue('blxj_auto_draw', false);
	setDefaultValue('blxj_auto_reward', false);
	setDefaultValue('blxj_auto_free_gift', false);
	setDefaultValue('blxj_auto_buy_gift', false);
	setDefaultValue('blxj_auto_exc', false);
	setDefaultValue('blxj_exc', []);
	setDefaultValue('blxj_sleep', 60);
	//仙府配置
	setDefaultValue('xfmz_enable', false);
	setDefaultValue('xfmz_auto_draw', true);
	setDefaultValue('xfmz_auto_reward', true);
	setDefaultValue('xfmz_auto_free_gift', true);
	setDefaultValue('xfmz_auto_buy_gift', false);
	setDefaultValue('xfmz_auto_draw_reward', false);
	setDefaultValue('xfmz_sleep', 60);
	setDefaultValue('xfmz_buyType', '');
	// 种植配置
	setDefaultValue('plant_enable', false);
	setDefaultValue('plant_auto_harvest', false);
	setDefaultValue('plant_xuanyuan_plant1', true);
	setDefaultValue('plant_xuanyuan_plant2', true);
	setDefaultValue('plant_add_gaoji_cnt', 0);
	setDefaultValue('plant_mode', '0');
	setDefaultValue('plant_auto_useLy', false);
	setDefaultValue('plant_auto_useLy_time', 95);
	setDefaultValue('plant_auto_useLy_type', []);
	setDefaultValue('plant_forbidSeed', []);
	setDefaultValue('plant_stop_buy', 100);
	setDefaultValue('plant_exp', false);
	setDefaultValue('plant_exp_buy', '0');
	setDefaultValue('plant_exp_count', 1);
	setDefaultValue('plant_physical', false);
	setDefaultValue('plant_physical_buy', '0');
	setDefaultValue('plant_physical_count', 1);
	setDefaultValue('plant_refine', false);
	setDefaultValue('plant_refine_buy', '0');
	setDefaultValue('plant_refine_count', 1);
	setDefaultValue('plant_speed', false);
	setDefaultValue('plant_speed_count', 1);
	setDefaultValue('plant_destiny', false);
	setDefaultValue('plant_destiny_count', 1);
	setDefaultValue('plant_xuanyuan', false);
	setDefaultValue('plant_xuanyuan_count', 1);
	setDefaultValue('plant_xuanyuan_plant', '');
	// 家族配置
	setDefaultValue('family_enable', false);
	setDefaultValue('family_auto_sign', false);
	setDefaultValue('family_auto_shaketree', false);
	setDefaultValue('family_auto_task', false);
	setDefaultValue('family_sleep', 60);
	setDefaultValue('family_exchange_items', []);
	setDefaultValue('family_exchange_itemsforxb', []);

};

// 在组件挂载时初始化默认值
onMounted(() => {
	initializeDefaults();
	zxz_initEquipCards();
});
watch(
	() => [shark.rule.zxz_heroList1, shark.rule.zxz_heroList2, shark.rule.zxz_heroList3],
	() => {
		zxz_syncEquipCardsWithHeroTeams();
	}
);
watch(
	() => shark.rule.yz_choice,
	(val, oldVal) => {
		if (val !== '1') {
			shark.rule.yz_self_check = '1';
			shark.rule.yz_self_force = '';
			shark.rule.yz_self_qqlist = '';
			selfQQInput.value = '';
		}
		if (val !== '2') {
			shark.rule.yz_other_check = '1';
			shark.rule.yz_other_force = '';
			shark.rule.yz_other_qqlist = '';
			otherQQInput.value = '';
		}
		if (val === '2') {
			shark.rule.yz_level_config = -1;
		}
	}
);
watch(
	() => shark.rule.yz_self_check,
	(val, oldVal) => {
		// 由可用变为不可用时清空
		if (val !== '2') shark.rule.yz_self_force = '';
		if (val !== '3') {
			shark.rule.yz_self_qqlist = '';
			selfQQInput.value = '';
		}
	}
);
// QQ管理通用方法
const createQQManager = (ruleKey, inputRef, maxCount, limitMessage) => {
	const tags = computed(() => {
		// 严格的空值检查
		if (!shark.rule[ruleKey] || shark.rule[ruleKey] === null || shark.rule[ruleKey] === undefined) return [];

		// 确保是字符串类型
		const ruleValue = String(shark.rule[ruleKey]);
		const qqs = ruleValue
			.split(',')
			.map(qq => qq.trim())
			.filter(qq => CONSTANTS.QQ.PATTERN.test(qq) &&
				qq.length >= CONSTANTS.QQ.MIN_LENGTH &&
				qq.length <= CONSTANTS.QQ.MAX_LENGTH);
		return [...new Set(qqs)];
	});

	const handleInput = () => {
		// 严格的空值检查
		if (!inputRef.value || inputRef.value === null || inputRef.value === undefined) return;

		// 确保输入值是字符串类型
		const inputValue = String(inputRef.value);
		const inputArr = inputValue.split(',').map(q => q.trim());

		// 确保shark.rule[ruleKey]存在并是字符串类型
		const currentRuleValue = shark.rule[ruleKey] || '';
		const currentQQs = currentRuleValue ?
			String(currentRuleValue).split(',').map(qq => qq.trim()) : [];

		let added = 0, failed = 0, failMsg = '';

		for (const newQQ of inputArr) {
			// 跳过空字符串
			if (!newQQ || newQQ === '') continue;

			if (!CONSTANTS.QQ.PATTERN.test(newQQ)) {
				failMsg = ERROR_MESSAGES.QQ_FORMAT;
				failed++;
				continue;
			}
			if (newQQ.length < CONSTANTS.QQ.MIN_LENGTH || newQQ.length > CONSTANTS.QQ.MAX_LENGTH) {
				failMsg = ERROR_MESSAGES.QQ_LENGTH;
				failed++;
				continue;
			}
			if (currentQQs.includes(newQQ)) {
				failMsg = ERROR_MESSAGES.QQ_DUPLICATE;
				failed++;
				continue;
			}
			if (currentQQs.length >= maxCount) {
				failMsg = limitMessage;
				failed++;
				break;
			}
			currentQQs.push(newQQ);
			added++;
		}

		shark.rule[ruleKey] = currentQQs.join(',');

		if (added > 0) {
			ElMessage.success(`成功添加${added}个QQ`);
		} else if (failed > 0 && failMsg) {
			ElMessage.error(`添加失败：${failMsg}`);
		}

		inputRef.value = '';
	};

	const removeTag = (index) => {
		const currentQQs = tags.value;
		// 添加数组边界检查
		if (index >= 0 && index < currentQQs.length) {
			currentQQs.splice(index, 1);
			shark.rule[ruleKey] = currentQQs.join(',');
		}
	};

	const clearAll = () => {
		shark.rule[ruleKey] = '';
		inputRef.value = '';
		ElMessage.success('已清空所有QQ号');
	};

	return { tags, handleInput, removeTag, clearAll };
};
// 创建QQ管理器实例
const selfQQManager = createQQManager(
	'yz_self_qqlist',
	selfQQInput,
	CONSTANTS.QQ.SELF_MAX_COUNT,
	ERROR_MESSAGES.QQ_LIMIT_SELF
);

const otherQQManager = createQQManager(
	'yz_other_qqlist',
	otherQQInput,
	CONSTANTS.QQ.OTHER_MAX_COUNT,
	ERROR_MESSAGES.QQ_LIMIT_OTHER
);
// 从管理器解构方法
const { tags: selfQQTags, handleInput: handleSelfQQInput, removeTag: removeSelfQQ, clearAll: clearAllSelfQQ } = selfQQManager;
const selfForceDisabled = computed(() => shark.rule.yz_self_check !== '2');
const selfQQInputDisabled = computed(() => shark.rule.yz_self_check !== '3');
// 从管理器解构其他QQ方法
const { tags: otherQQTags, handleInput: handleOtherQQInput, removeTag: removeOtherQQ, clearAll: clearAllOtherQQ } = otherQQManager;
const otherForceDisabled = computed(() => shark.rule.yz_other_check !== '2');
const otherQQInputDisabled = computed(() => shark.rule.yz_other_check !== '3');

// 计算玄元输入框是否应该禁用
const xuanyuanCountDisabled = computed(() => {
	if (!Array.isArray(shark.rule.plant_auto_useLy_type)) return false;

	// 检查是否选择了包含'玄元'的选项
	let rst = shark.rule.plant_auto_useLy_type.some(item => {
		const seedItem = magicSeedList.value.find(seed => seed.value === item);
		return seedItem && seedItem.name.includes('玄元');
	});
	if (rst) {
		shark.rule.plant_xuanyuan_count = 1;
	}
	return rst;
});

watch(
	() => shark.rule.yz_other_check,
	(val, oldVal) => {
		if (val !== '2') shark.rule.yz_other_force = '';
		if (val !== '3') {
			shark.rule.yz_other_qqlist = '';
			otherQQInput.value = '';
		}
	}
);

watch(
	() => otherForceDisabled.value,
	(newVal, oldVal) => {
		if (oldVal === true && newVal === false) {
			shark.rule.yz_other_force = 100;
		}
	}
);

watch(
	() => selfForceDisabled.value,
	(newVal, oldVal) => {
		if (oldVal === true && newVal === false) {
			shark.rule.yz_self_force = 100;
		}
	}
);

// 通用模糊处理函数
const createBlurHandler = (ruleKey, defaultValue) => () => {
	if (shark.rule[ruleKey] == undefined) {
		shark.rule[ruleKey] = defaultValue;
	}
};
// 处理监测间隔输入框失去焦点
const handleyzSleepBlur = createBlurHandler('yz_sleep', CONSTANTS.DEFAULTS.SLEEP);
const handlettSleepBlur = createBlurHandler('tt_sleep', CONSTANTS.DEFAULTS.SLEEP);
const handlesltSleepBlur = createBlurHandler('slt_sleep_set', CONSTANTS.DEFAULTS.SLEEP);
const handlemyzbSleepBlur = createBlurHandler('myzb_sleep_set', CONSTANTS.DEFAULTS.SLEEP);
const handlezxzSleepBlur = createBlurHandler('zxz_sleep', CONSTANTS.DEFAULTS.SLEEP);
const handleblxjSleepBlur = createBlurHandler('blxj_sleep', CONSTANTS.DEFAULTS.SLEEP);
const handlejjcSleepBlur = createBlurHandler('jjc_SleepTime', CONSTANTS.DEFAULTS.SLEEP);
const handleyyldSleepBlur = createBlurHandler('yyld_sleep', CONSTANTS.DEFAULTS.SLEEP);
const handleShdjSleepBlur = createBlurHandler('shdj_sleep', CONSTANTS.DEFAULTS.SLEEP);
const handledfwSleepBlur = createBlurHandler('dfw_sleep', CONSTANTS.DEFAULTS.SLEEP);
const handlexfSleepBlur = createBlurHandler('xf_sleep', CONSTANTS.DEFAULTS.SLEEP);
const handledhclsSleepBlur = createBlurHandler('dhcls_sleep', CONSTANTS.DEFAULTS.SLEEP);
const handleotherSleepBlur = createBlurHandler('other_sleep', CONSTANTS.DEFAULTS.SLEEP);
const handleSelfForceBlur = createBlurHandler('yz_self_force', CONSTANTS.DEFAULTS.FORCE);
const handleOtherForceBlur = createBlurHandler('yz_other_force', CONSTANTS.DEFAULTS.FORCE);
const handleFamilySleepBlur = createBlurHandler('family_sleep', CONSTANTS.DEFAULTS.SLEEP);
const getActivityConfig = async (module) => {
	return await shark.invoke(
		'@getJsonConfigElement',
		'UnityCommonConfig',
		'ActivityConfig',
		'ActivityList',
		{ activitymodule: module }
	);
}
onMounted(async () => {
	try {
		try {
			const ret = await shark.invoke('getLicense');
			if (ret && ret.isLicenseOk) {
				isLicenseOk.value = true;
				licenseLv.value = ret.licenseLv;
				licenseId.value = ret.licenseId;
			}
		} catch (err) {
			if (err.errmsg)
				ElMessage.error(err.errmsg);
			else
				ElMessage.error('加载授权信息失败');
		}
		// 试炼塔相关配置初始化
		const config = await shark.invoke(
			'@getJsonConfigElement',
			'UnityCommonConfig',
			'ManaPoolHeroTrial',
		);

		if (config && config.BuffConfig) {
			slt_teamList.value = config.BuffConfig.GroupIndex?.map(item => ({ name: item.describe, value: item.index })) || [];
			slt_buffList.value = config.BuffConfig.TotalBuff?.map(item => ({ name: item.describe.split('\n')[0], value: item.type })) || [];
		}

		if (config && config.HardDescribe) {
			slt_levelList.value = config.HardDescribe.split(",").map((item, index) => ({ name: item, value: index + 1 }));
		}

		const blxjconfig = await getActivityConfig('SenLinQiYuModule');
		if (blxjconfig && blxjconfig.shopitems) {
			// 按逗号分割，然后提取每个项目的中文名称部分和完整值
			blxj_rewardList.value = blxjconfig.shopitems.split(',').map((item) => {
				// 找到最后一个下划线的位置，提取中文名称
				const lastUnderscoreIndex = item.lastIndexOf('_');
				let name = item;
				if (lastUnderscoreIndex !== -1) {
					name = item.substring(lastUnderscoreIndex + 1);
				}
				return {
					name: name,
					value: item
				}
			});
		}

		const jjconfig = await getActivityConfig('ShowWeiModule');
		if (jjconfig) {
			if (jjconfig.items2) {
				// 按逗号分割，然后提取每个项目的中文名称部分和完整值
				jingjin_rewardList1.value = jjconfig.items2.split(',').map((item, index) => {
					// 找到最后一个下划线的位置，提取中文名称
					const lastUnderscoreIndex = item.lastIndexOf('_');
					let name = item;
					if (lastUnderscoreIndex !== -1) {
						name = item.substring(lastUnderscoreIndex + 1);
					}
					return {
						name: name,
						value: index
					}
				});
			}
			if (jjconfig.items3) {
				// 按逗号分割，然后提取每个项目的中文名称部分和完整值
				jingjin_rewardList2.value = jjconfig.items3.split(',').map((item, index) => {
					// 找到最后一个下划线的位置，提取中文名称
					const lastUnderscoreIndex = item.lastIndexOf('_');
					let name = item;
					if (lastUnderscoreIndex !== -1) {
						name = item.substring(lastUnderscoreIndex + 1);
					}
					return {
						name: name,
						value: index
					}
				});
			}
		}

		const shdjconfig = await getActivityConfig('XianHuangModule');
		if (shdjconfig && shdjconfig.gift_info_exchange) {
			shdj_rewardList.value = Object.entries(shdjconfig.gift_info_exchange).map(([key, value]) => {
				return {
					name: value,
					value: key
				}
			});
		}
		const dfwconfig = await getActivityConfig('NCDaFuWengModule');
		if (dfwconfig && dfwconfig.FourReward) {
			// 按逗号分割，然后提取每个项目的中文名称部分和完整值
			dfw_rewardList.value = dfwconfig.FourReward.map((item, index) => {
				// 找到最后一个下划线的位置，提取中文名称
				const lastUnderscoreIndex = item.lastIndexOf('_');
				let name = item;
				if (lastUnderscoreIndex !== -1) {
					name = item.substring(lastUnderscoreIndex + 1);
				}
				return {
					name: name,
					value: index + 1
				}
			});
		}

		const txlbconfig = await getActivityConfig('GameActivityCenterModule');
		if (txlbconfig && txlbconfig.tx_weizhi1 && txlbconfig.tx_weizhi2) {
			szlb_tx.value = [
				{ name: txlbconfig.tx_weizhi1, value: 1 },
				{ name: txlbconfig.tx_weizhi2, value: 2 }
			];
		}

		//魔法池种子
		let magicSeedConfig = await shark.invoke(
			'@getXmlConfigElement',
			'config_other',
			'data',
			'magicSeed',
		);
		let magicSeed = JSON.parse(magicSeedConfig.elements[0].cdata).magicSeed;
		if (magicSeed) {
			magicSeedList.value = magicSeed.map(item => ({ name: item.name + "(生长周期" + item.growing + "秒)", value: item.id }));
		}
		magicSeedConfig = null;
		magicSeed = null;
		// 初始化时解析已有配置
		if (shark.rule.slt_heroList) {
			slt_parseHeroList();
		}
		// 初始化时解析12/15/18人队伍配置（需授权）
		if (shark.rule.slt_heroList12) {
			slt_parseHeroList('slt_heroList12');
		}
		if (shark.rule.slt_heroList15) {
			slt_parseHeroList('slt_heroList15');
		}
		if (shark.rule.slt_heroList18) {
			slt_parseHeroList('slt_heroList18');
		}
		// 通天塔初始化时解析已有配置
		if (shark.rule.tt_heroList) {
			ttt_parseHeroList();
		}
		// 初始化守卫序号显示
		if (shark.rule.setindex_list && Array.isArray(shark.rule.setindex_list)) {
			guardNumbers.value = [...shark.rule.setindex_list];
		}
		// 初始化时解析已有配置
		if (shark.rule.jzz_heroList) {
			jzz_parseHeroList();
		}
		// 初始化时解析已有配置
		if (shark.rule.myzb_heroList) {
			myzb_parseHeroList();
		}
	} catch (error) {
		console.warn('配置初始化失败:', error);
	}
});

</script>
<template>
	<!-- 主要内容区 -->
	<div :class="isLicenseOk && showStarryBg ? 'vip-theme' : ''"
		:style="(isLicenseOk && showStarryBg) ? 'background: linear-gradient(180deg, #1a0533 0%, #2d1b4e 30%, #4a2c7a 60%, #667eea 100%); min-height: 100vh; width: 100%; position: relative; overflow: hidden; pointer-events: auto;' : ''">
		<template v-if="isLicenseOk && showStarryBg">
			<div class="star star-1"></div>
			<div class="star star-2"></div>
			<div class="star star-3"></div>
			<div class="star star-4"></div>
			<div class="star star-5"></div>
			<div class="star star-6"></div>
			<div class="star star-7"></div>
			<div class="star star-8"></div>
			<div class="star star-9"></div>
			<div class="star star-10"></div>
			<div class="star star-11"></div>
			<div class="star star-12"></div>
		</template>
		<el-tabs v-model="activeTab" tab-position="left">
			<el-tab-pane label="种植" name="planting">
				<el-switch v-model="shark.rule.plant_enable" size="large" active-text="启用" inactive-text="禁用"
					active-color="#13ce66" inactive-color="#ff4949" :width="120" />
				<el-tabs v-model="activePlantTab" :disabled="!shark.rule.plant_enable">
					<el-form label-width="auto" :disabled="!shark.rule.plant_enable">
						<el-form-item label="自动收获:">
							<el-checkbox v-model="shark.rule.plant_auto_harvest" label="是" />
						</el-form-item>
						<el-form-item label="种植模式:">
							<el-radio-group v-model="shark.rule.plant_mode">
								<el-radio label="0">不处理</el-radio>
								<el-radio label="1">仅背包</el-radio>
								<el-radio label="2">自定义</el-radio>
							</el-radio-group>
						</el-form-item>
						<!-- 自定义种植选项 -->
						<el-form-item v-if="shark.rule.plant_mode === '2'" label="种植类型:">
							<el-tooltip content="经验、体力、洗练三个数只和要等于土地总数，若小于36，插件会自动选背包种最少的种子种。" placement="top">
								<div style="display: flex; flex-direction: column; gap: 8px;">
									<div style="display: flex; align-items: center; gap: 8px;">
										<el-checkbox v-model="shark.rule.plant_exp" label="经验" />
										<el-select v-if="shark.rule.plant_exp" v-model="shark.rule.plant_exp_buy"
											placeholder="购买方式" style="width: 85px;">
											<el-option label="自动购买" value="1" />
											<el-option label="不购买" value="0" />
										</el-select>
										<el-input-number v-if="shark.rule.plant_exp"
											v-model="shark.rule.plant_exp_count" :min="0" :max="36" :controls="false"
											placeholder="数量" style="width: 45px;" />
									</div>
									<div style="display: flex; align-items: center; gap: 8px;">
										<el-checkbox v-model="shark.rule.plant_physical" label="体力" />
										<el-select v-if="shark.rule.plant_physical"
											v-model="shark.rule.plant_physical_buy" placeholder="购买方式"
											style="width: 85px;">
											<el-option label="自动购买" value="1" />
											<el-option label="不购买" value="0" />
										</el-select>
										<el-input-number v-if="shark.rule.plant_physical"
											v-model="shark.rule.plant_physical_count" :min="0" :max="36"
											:controls="false" placeholder="数量" style="width: 45px;" />
									</div>
									<div style="display: flex; align-items: center; gap: 8px;">
										<el-checkbox v-model="shark.rule.plant_refine" label="洗练" />
										<el-select v-if="shark.rule.plant_refine" v-model="shark.rule.plant_refine_buy"
											placeholder="购买方式" style="width: 85px;">
											<el-option label="自动购买" value="1" />
											<el-option label="不购买" value="0" />
										</el-select>
										<el-input-number v-if="shark.rule.plant_refine"
											v-model="shark.rule.plant_refine_count" :min="0" :max="36" :controls="false"
											placeholder="数量" style="width: 45px;" />
									</div>
									<div style="display: flex; align-items: center; gap: 8px;">
										<el-checkbox v-model="shark.rule.plant_speed" label="速度" />
										<el-input-number v-if="shark.rule.plant_speed"
											v-model="shark.rule.plant_speed_count" :min="0" :max="36" :controls="false"
											placeholder="数量" style="width: 85px;" />
									</div>
									<div style="display: flex; align-items: center; gap: 8px;">
										<el-checkbox v-model="shark.rule.plant_destiny" label="天命" />
										<el-input-number v-if="shark.rule.plant_destiny"
											v-model="shark.rule.plant_destiny_count" :min="0" :max="36"
											:controls="false" placeholder="数量" style="width: 85px;" />
									</div>
									<div style="display: flex; align-items: center; gap: 8px;">
										<el-checkbox v-model="shark.rule.plant_xuanyuan" label="玄元"
											@change="handlePlantXuanyuanChange" />
										<el-input-number v-if="shark.rule.plant_xuanyuan"
											v-model="shark.rule.plant_xuanyuan_count" :min="0" :max="36"
											:controls="false" :disabled="xuanyuanCountDisabled" placeholder="数量"
											style="width: 85px;" />
									</div>
								</div>
							</el-tooltip>
						</el-form-item>
						<el-form-item v-if="shark.rule.plant_mode !== '0'
							&& (shark.rule.plant_xuanyuan && shark.rule.plant_xuanyuan_count > 0)" label="玄元规则:">
							<el-input style="width: 95%" v-model="shark.rule.plant_xuanyuan_plant" :controls="false"
								placeholder="20,800;0,0;40,1600;40,1600" @input="plant_xuanyuan_handleInput"
								@blur="plant_xuanyuan_handleBlur">
							</el-input>
							<el-tooltip placement="top">
								<template #content>
									配置四周种植计划，每周用;隔开。<br>
									20,800代表每天最多种20颗，每周最多拿800分就停止种植。<br>
								</template>
								<span
									style="margin-left: 5px; color: #409eff; cursor: help; font-weight: bold;">?</span>
							</el-tooltip>
							<div style="margin-top: 4px;">
								<el-checkbox v-model="shark.rule.plant_xuanyuan_plant1" label="单期种"
									@change="handlePlantXuanyuanChange1" />
								<el-checkbox v-model="shark.rule.plant_xuanyuan_plant2" label="双期种"
									@change="handlePlantXuanyuanChange1" />
								<el-tooltip placement="top">
									<template #content>
										如果每期玄元榜都种，两个都勾选。<br>
										如果需要隔一期种，那么任选一个勾选。<br>
										可从日志中看到当前时间属于单期还是双期。<br>
										两个都不勾选，就不种。<br>
									</template>
									<span
										style="margin-left: 5px; color: #409eff; cursor: help; font-weight: bold;">?</span>
								</el-tooltip>
							</div>
						</el-form-item>
						<el-form-item v-if="shark.rule.plant_mode !== '0'
							&& (shark.rule.plant_xuanyuan && shark.rule.plant_xuanyuan_count > 0)" label="补种高级:">
							<el-input-number style="width: 95%" v-model="shark.rule.plant_add_gaoji_cnt" :min="0"
								:max="9999" :controls="false" placeholder="当期最后一天，补种高级玄元种子">
								<template #suffix>
									<span>颗</span>
								</template>
							</el-input-number>
							<el-tooltip placement="top">
								<template #content>
									在当期最后一天，达到上限后，补种高级玄元种子。<br>
									达到上限前种的不计入此规则数量。<br>
									如果当期不种，不进行补种。<br>
								</template>
								<span
									style="margin-left: 5px; color: #409eff; cursor: help; font-weight: bold;">?</span>
							</el-tooltip>
						</el-form-item>
						<el-form-item v-if="shark.rule.plant_mode !== '0'
							&& ((shark.rule.plant_exp_buy === '1' && shark.rule.plant_exp)
								|| (shark.rule.plant_physical_buy === '1' && shark.rule.plant_physical)
								|| (shark.rule.plant_refine_buy === '1' && shark.rule.plant_refine))" label="停止购买:">
							<el-input-number style="width: 100%" v-model="shark.rule.plant_stop_buy" :min="1"
								:max="9999" :controls="false" placeholder="万点券">
								<template #suffix>
									<span>万点券</span>
								</template>
							</el-input-number>
						</el-form-item>
						<el-form-item label="是否秒熟:">
							<el-checkbox v-model="shark.rule.plant_auto_useLy" label="是" />
						</el-form-item>
						<el-form-item label="秒熟时机:" v-if="shark.rule.plant_auto_useLy">
							<el-input-number v-model="shark.rule.plant_auto_useLy_time" :min="10" :max="95"
								:controls="false" placeholder="百分比" style="width: 95%;">
								<template #suffix>
									<span>%</span>
								</template>
							</el-input-number>
							<el-tooltip placement="top">
								<template #content>
									剩余时间占总成熟时间的百分比。<br>
									建议配置在80%以上。<br>
								</template>
								<span
									style="margin-left: 5px; color: #409eff; cursor: help; font-weight: bold;">?</span>
							</el-tooltip>
						</el-form-item>
						<el-form-item label="秒熟作物:" v-if="shark.rule.plant_auto_useLy">
							<el-select v-model="shark.rule.plant_auto_useLy_type" style="width: 95%;" multiple clearable
								placeholder="请选择作物类型">
								<el-option v-for="item in magicSeedList" :key="item.value" :label="item.name"
									:value="item.value" />
							</el-select>
							<el-tooltip placement="top">
								<template #content>
									秒熟作物只会种在等级最高的土地上。<br>
								</template>
								<span
									style="margin-left: 5px; color: #409eff; cursor: help; font-weight: bold;">?</span>
							</el-tooltip>
						</el-form-item>
						<el-form-item label="禁种作物:">
							<el-select v-model="shark.rule.plant_forbidSeed" style="width: 95%;" multiple clearable
								placeholder="请选择作物类型">
								<el-option v-for="item in magicSeedList" :key="item.value" :label="item.name"
									:value="item.value" />
							</el-select>
							<el-tooltip placement="top">
								<template #content>
									禁止种植的作物，必定排除。<br>
								</template>
								<span
									style="margin-left: 5px; color: #409eff; cursor: help; font-weight: bold;">?</span>
							</el-tooltip>
						</el-form-item>
					</el-form>
				</el-tabs>
			</el-tab-pane>
			<!-- 家族 -->
			<el-tab-pane label="家族" name="family">
				<el-switch v-model="shark.rule.family_enable" size="large" active-text="启用" inactive-text="禁用"
					active-color="#13ce66" inactive-color="#ff4949" :width="120" />
				<el-tabs v-model="activeFamilyTab" tab-position="top" :disabled="!shark.rule.family_enable">
					<el-form label-width="auto" :disabled="!shark.rule.family_enable">
						<el-form-item label="自动签到:">
							<el-checkbox v-model="shark.rule.family_auto_sign" label="是" />
						</el-form-item>
						<el-form-item label="自动摇钱树:">
							<el-checkbox v-model="shark.rule.family_auto_shaketree" label="是" />
						</el-form-item>
						<el-form-item label="领取任务:">
							<el-checkbox v-model="shark.rule.family_auto_task" label="是" />
						</el-form-item>
						<el-form-item label="贡献兑换:">
							<el-select v-model="shark.rule.family_exchange_items" multiple clearable filterable
								placeholder="请选择要兑换的物品" style="width: 100%;" :disabled="!shark.rule.family_enable"
								allow-create
								@visible-change="(visible) => visible && (family_exchange_options.value = [...FAMILY_EXCHANGE_DEFAULT_OPTIONS])">
								<el-option v-for="option in family_exchange_options" :key="option.value"
									:label="option.label" :value="option.value" />
							</el-select>
						</el-form-item>
						<el-form-item label="仙币兑换:">
							<el-select v-model="shark.rule.family_exchange_itemsforxb" multiple clearable filterable
								placeholder="请选择要兑换的物品" style="width: 100%;" :disabled="!shark.rule.family_enable"
								allow-create
								@visible-change="(visible) => visible && (family_exchange_optionsforxb.value = [...FAMILY_EXCHANGE_XB_DEFAULT_OPTIONS])">
								<el-option v-for="option in family_exchange_optionsforxb" :key="option.value"
									:label="option.label" :value="option.value" />
							</el-select>
						</el-form-item>
						<el-form-item label="监测间隔:">
							<el-input-number v-model="shark.rule.family_sleep" :min="1" :max="9999" :controls="false"
								@blur="handleFamilySleepBlur">
								<template #suffix>
									<span>分钟</span>
								</template>
							</el-input-number>
						</el-form-item>
					</el-form>
				</el-tabs>
			</el-tab-pane>
			<!-- 活动 -->
			<el-tab-pane label="活动" name="activities">
				<el-tabs v-model="activeActivityTab" tab-position="top">
					<!-- 寻宝阁页签 -->
					<el-tab-pane name="xbg-star">
						<template #label>
							<span>
								<i>⭐</i>
								寻宝阁
							</span>
						</template>
						<el-switch v-model="shark.rule.xbg_enable" size="large" active-text="启用" inactive-text="禁用"
							active-color="#13ce66" inactive-color="#ff4949" :width="120" />
						<el-tabs v-model="xbg_activeTab" :disabled="!shark.rule.xbg_enable">
							<el-form :disabled="!shark.rule.xbg_enable">
								<el-form-item label="抽几次后重置:">
									<el-input-number style="width: 100%" v-model="shark.rule.xbg_chouNum" :min="1"
										:max="99" :controls="false">
										<template #suffix>
											<span>次</span>
										</template>
									</el-input-number>
								</el-form-item>
								<el-form-item label="重置次数:">
									<el-input-number style="width: 100%" v-model="shark.rule.xbg_resetNum" :min="0"
										:max="99" :controls="false">
										<template #suffix>
											<span>次</span>
										</template>
									</el-input-number>
								</el-form-item>
								<el-form-item label="监测间隔:">
									<el-input-number style="width: 100%" v-model="shark.rule.xbg_sleep" :min="1"
										:max="9999" :controls="false" placeholder="请输入监测间隔" @blur="handleXbgSleepBlur">
										<template #suffix>
											<span>分钟</span>
										</template>
									</el-input-number>
								</el-form-item>
							</el-form>
						</el-tabs>
					</el-tab-pane>
					<!-- 仙皇点将页签 -->
					<el-tab-pane name="shdj-star">
						<template #label>
							<span>
								<i>⭐</i>
								仙皇点将
							</span>
						</template>
						<el-switch v-model="shark.rule.shdj_enable" size="large" active-text="启用" inactive-text="禁用"
							active-color="#13ce66" inactive-color="#ff4949" :width="120" />
						<el-tabs v-model="shdj_activeTab" :disabled="!shark.rule.shdj_enable">
							<el-form :disabled="!shark.rule.shdj_enable">
								<el-form-item label="开启功能:">
									<div style="display: flex; flex-direction: column; gap: 8px;">
										<el-checkbox v-model="shark.rule.shdj_auto_draw1" label="单抽" />
										<el-checkbox v-model="shark.rule.shdj_auto_draw5" label="五连抽" />
										<el-checkbox v-model="shark.rule.shdj_auto_exc" label="自动兑换" />
									</div>
								</el-form-item>
								<el-form-item label="兑换物品:" v-if="shark.rule.shdj_auto_exc">
									<el-select v-model="shark.rule.shdj_exc" multiple clearable placeholder="请选择兑换物品">
										<el-option v-for="item in shdj_rewardList" :key="item.value" :label="item.name"
											:value="item.value" />
									</el-select>
								</el-form-item>
								<el-form-item label="兑换时间:" v-if="shark.rule.shdj_auto_exc">
									<el-radio-group v-model="shark.rule.shdj_excTime">
										<el-radio label="1">能兑换就兑换</el-radio>
										<el-radio label="2">最后一天12点,按选择顺序兑换</el-radio>
									</el-radio-group>
								</el-form-item>
								<el-form-item label="监测间隔:">
									<el-input-number style="width: 100%" v-model="shark.rule.shdj_sleep" :min="1"
										:max="9999" :controls="false" placeholder="请输入监测间隔" @blur="handleShdjSleepBlur">
										<template #suffix>
											<span>分钟</span>
										</template>
									</el-input-number>
								</el-form-item>
							</el-form>
						</el-tabs>
					</el-tab-pane>
					<!-- 鱼跃龙门页签 -->
					<el-tab-pane name="fish-dragon">
						<template #label>
							<span>
								<i>🐟</i>
								鱼跃龙门
							</span>
						</template>
						<el-switch v-model="shark.rule.yyld_enable" size="large" active-text="启用" inactive-text="禁用"
							active-color="#13ce66" inactive-color="#ff4949" :width="120" />
						<el-tabs v-model="yyld_activeTab" :disabled="!shark.rule.yyld_enable">
							<el-form :disabled="!shark.rule.yyld_enable">
								<el-form-item label="执行时间:">
									<el-input-number style="width: 100%" v-model="shark.rule.yyld_begin" :min="1"
										:max="23" :precision="0" :value-on-clear="0" :controls="false"
										placeholder="默认6">
										<template #suffix>
											<span>点</span>
										</template>
									</el-input-number>
								</el-form-item>
								<el-form-item label="QQ列表:">
									<div style="width: 100%;">
										<div style="display: flex; gap: 5px; margin-bottom: 10px;">
											<el-input v-model="yyld_qqInput" style="width: 100%;" clearable
												:placeholder="yyld_qqTags.length >= 10 ? '已达到最大数量限制' : '输入QQ号后点其他位置自动添加'"
												@blur="yyld_handleQQInput"
												:disabled="yyld_qqTags.length >= 10 || !shark.rule.yyld_enable" />
											<el-button type="danger"
												:disabled="!yyld_qqTags.length || !shark.rule.yyld_enable"
												@click="yyld_clearAllQQ">
												清空
											</el-button>
										</div>
										<div v-if="yyld_qqTags.length > 0" style="margin-top: 10px;">
											<el-tag v-for="(qq, index) in yyld_qqTags" :key="index"
												:closable="shark.rule.yyld_enable" @close="yyld_removeQQ(index)"
												style="margin-right: 5px; margin-bottom: 5px;">
												{{ qq }}
											</el-tag>
										</div>
									</div>
								</el-form-item>
								<el-form-item label="五次期望高度:">
									<el-input-number style="width: 100%" v-model="shark.rule.yyld_jump_end" :min="20"
										:max="25" :precision="0" :value-on-clear="0" :controls="false"
										placeholder="默认20">
									</el-input-number>
								</el-form-item>
								<el-form-item label="自动操作:">
									<div style="display: flex; flex-direction: column; gap: 8px;">
										<el-checkbox v-model="shark.rule.yyld_invite_auto" label="邀请和助力" />
										<el-checkbox v-model="shark.rule.yyld_jump_auto" label="跳龙门" />
										<el-checkbox v-model="shark.rule.yyld_receive_auto" label="领取高度奖励" />
										<el-checkbox v-model="shark.rule.yyld_rank_gift" label="领取排行榜奖励" />
									</div>
								</el-form-item>
								<el-form-item label="完成任务:">
									<div style="display: flex; flex-direction: column; gap: 8px;">
										<el-checkbox v-model="shark.rule.yyld_usecrop" label="使用体力果" />
										<el-checkbox v-model="shark.rule.yyld_xiaotan" label="小摊提交" />
										<el-checkbox v-model="shark.rule.yyld_shifei" label="每日施肥" />
									</div>
								</el-form-item>
								<el-form-item label="施肥土地:" v-show="shark.rule.yyld_shifei && shark.rule.yyld_enable">
									<el-input-number style="width: 100%" v-model="shark.rule.yyld_land" :min="1"
										:max="36" :precision="0" :value-on-clear="0" :controls="false"
										placeholder="默认1">
										<template #suffix>
											<span>号土地</span>
										</template>
									</el-input-number>
									<el-tooltip placement="top">
										<template #content>
											农场升级土地时的顺序，默认1
										</template>
										<el-button style="width: 15px;height: 15px" circle>?</el-button>
									</el-tooltip>
								</el-form-item>
								<el-form-item label="施肥方式:" v-show="shark.rule.yyld_shifei && shark.rule.yyld_enable">
									<el-select v-model="shark.rule.yyld_fertilizer" placeholder="请选择施肥方式">
										<el-option v-for="item in yyld_fertdesc" :key="item.key" :label="item.title"
											:value="item.key" />
									</el-select>
								</el-form-item>
								<el-form-item label="监测间隔:">
									<el-input-number style="width: 100%" v-model="shark.rule.yyld_sleep" :min="1"
										:max="9999" :controls="false" placeholder="请输入监测间隔" @blur="handleyyldSleepBlur">
										<template #suffix>
											<span>分钟</span>
										</template>
									</el-input-number>
								</el-form-item>
							</el-form>
						</el-tabs>
					</el-tab-pane>
					<!-- 神铸灵宝页签 -->
					<el-tab-pane name="divine-forge">
						<template #label>
							<span>
								<i>⚒️</i>
								神铸灵宝
							</span>
						</template>
						<el-switch v-model="shark.rule.szlb_enable" size="large" active-text="启用" inactive-text="禁用"
							active-color="#13ce66" inactive-color="#ff4949" :width="120" />
						<el-tabs v-model="activeDivineForgeTab" tab-position="top" :disabled="!shark.rule.szlb_enable">
							<!-- 第一个页签：抽奖设置 -->
							<el-tab-pane name="first">
								<template #label>
									<span>
										<i>🔮</i>
										抽奖设置
									</span>
								</template>
								<h3>抽奖设置</h3>
								<el-form-item label="常驻灵宝抽奖">
									<el-select v-model="shark.rule.xzlb_cj" multiple placeholder="请选择抽奖方式"
										:disabled="!shark.rule.szlb_enable">
										<el-option v-for="item in xzlb_cjOptions" :key="item.value" :label="item.name"
											:value="item.value" />
									</el-select>
								</el-form-item>
								<el-form-item label="特选灵宝抽奖">
									<el-select v-model="shark.rule.txlb_cj" multiple placeholder="请选择抽奖方式"
										:disabled="!shark.rule.szlb_enable">
										<el-option v-for="item in xzlb_cjOptions" :key="item.value" :label="item.name"
											:value="item.value" />
									</el-select>
								</el-form-item>
								<el-form-item label="完成任务">
									<el-checkbox :disabled="!shark.rule.szlb_enable"
										v-model="shark.rule.szlb_complete_task">每日至少抽两次</el-checkbox>
									<el-tooltip placement="top">
										<template #content>
											每日下午8点判断，<br>
											如果未抽满两次则自动抽满两次。<br>
										</template>
										<span
											style="margin-left: 5px; color: #409eff; cursor: help; font-weight: bold;">?</span>
									</el-tooltip>
								</el-form-item>
								<h3>特选设置</h3>
								<el-form-item label="灵粹用于">
									<el-radio-group v-model="shark.rule.xzlb_lingcui_choice"
										:disabled="!shark.rule.szlb_enable">
										<el-radio :label="1">常驻灵宝</el-radio>
										<el-radio :label="2">特选灵宝</el-radio>
									</el-radio-group>
								</el-form-item>
								<el-form-item label="特选位置">
									<el-radio-group v-model="shark.rule.tx_szlb_pool"
										:disabled="!shark.rule.szlb_enable">
										<el-radio v-for="item in szlb_tx" :key="item.value" :label="item.value">{{
											item.name
										}}</el-radio>
									</el-radio-group>
								</el-form-item>
								<!-- 时间间隔设置 -->
								<el-form-item label="执行间隔:">
									<el-input-number style="width: 100%" v-model="shark.rule.time_interval" :min="1"
										:max="9999" :disabled="!shark.rule.szlb_enable" :controls="false"
										placeholder="请输入执行间隔">
										<template #suffix>
											<span>分钟</span>
										</template>
									</el-input-number>
								</el-form-item>
							</el-tab-pane>
							<!-- 第二个页签：自动穿戴 -->
							<el-tab-pane name="second">
								<template #label>
									<span>
										<i>⚔️</i>
										自动穿戴
									</span>
								</template>
								<el-form-item label="自动穿戴">
									<el-checkbox v-model="shark.rule.auto_change"
										:disabled="!shark.rule.szlb_enable">是</el-checkbox>
								</el-form-item>
								<h3 v-if="shark.rule.auto_change">替换设置</h3>
								<el-form-item label="替换逻辑" v-if="shark.rule.auto_change">
									<el-select v-model="shark.rule.setorder" placeholder="请选择替换逻辑"
										:disabled="!shark.rule.szlb_enable">
										<el-option v-for="item in setorderOptions" :key="item.value" :label="item.name"
											:value="item.value" />
									</el-select>
								</el-form-item>
								<div v-show="shark.rule.setorder === 2" v-if="shark.rule.auto_change">
									<el-form-item label="守卫序号">
										<el-input v-model="shark.rule.setindex" placeholder="输入序号，多个用逗号分隔，点其他位置自动确认"
											clearable :disabled="!shark.rule.szlb_enable"
											@blur="validateGuardNumbers" />
									</el-form-item>
									<div v-show="guardNumbers.length > 0">
										<span>已设置序号</span>
										<el-button size="small" type="danger" text
											@click="!shark.rule.szlb_enable ? null : clearAllGuardNumbers()"
											:disabled="!shark.rule.szlb_enable">
											清空全部
										</el-button>
										<el-tag v-for="num in guardNumbers" :key="num"
											:closable="shark.rule.szlb_enable" :disabled="!shark.rule.szlb_enable"
											@close="(event) => !shark.rule.szlb_enable ? null : removeGuardNumber(num, event)">
											{{ num }}
										</el-tag>
									</div>
								</div>
								<h3 v-if="shark.rule.auto_change">禁止替换</h3>
								<div style="display: flex; flex-direction: column; gap: 8px;"
									v-if="shark.rule.auto_change">
									<el-checkbox v-model="shark.rule.forbid_1star"
										:disabled="!shark.rule.szlb_enable">非1星灵宝</el-checkbox>
									<el-checkbox v-model="shark.rule.forbid_1level"
										:disabled="!shark.rule.szlb_enable">非1级灵宝</el-checkbox>
									<el-checkbox v-model="shark.rule.forbid_same_quality"
										:disabled="!shark.rule.szlb_enable">非同品质灵宝</el-checkbox>
									<el-checkbox v-model="shark.rule.forbid_locked"
										:disabled="!shark.rule.szlb_enable">锁定灵宝</el-checkbox>
								</div>
							</el-tab-pane>
						</el-tabs>
					</el-tab-pane>
					<!-- 汴梁星聚页签 -->
					<el-tab-pane name="bianliang-star">
						<template #label>
							<span>
								<i>⭐</i>
								汴梁星聚
							</span>
						</template>
						<el-switch v-model="shark.rule.blxj_enable" size="large" active-text="启用" inactive-text="禁用"
							active-color="#13ce66" inactive-color="#ff4949" :width="120" />
						<el-tabs v-model="blxj_activeTab" :disabled="!shark.rule.blxj_enable">
							<el-form :disabled="!shark.rule.blxj_enable">
								<el-form-item label="开启功能:">
									<div style="display: flex; flex-direction: column; gap: 8px;">
										<el-checkbox v-model="shark.rule.blxj_auto_draw" label="自动抽奖" />
										<el-checkbox v-model="shark.rule.blxj_auto_reward" label="领取累计奖励" />
										<el-checkbox v-model="shark.rule.blxj_auto_free_gift" label="领取免费礼包" />
										<el-checkbox v-model="shark.rule.blxj_auto_buy_gift" label="购买气韵礼包" />
										<div style="display: inline-flex; align-items: center; gap: 8px;">
											<el-checkbox v-model="shark.rule.blxj_auto_exc" label="积分兑换" />
											<el-tooltip placement="top">
												<template #content>
													活动最后一天12点开始兑换，依次兑换选择的物品
												</template>
												<el-button size="small" circle
													style="width: 16px; height: 16px; padding: 0; line-height: 16px;">?</el-button>
											</el-tooltip>
										</div>
									</div>
								</el-form-item>
								<el-form-item label="兑换物品:" v-if="shark.rule.blxj_auto_exc">
									<el-select v-model="shark.rule.blxj_exc" multiple clearable placeholder="请选择兑换物品">
										<el-option v-for="item in blxj_rewardList" :key="item.value" :label="item.name"
											:value="item.value" />
									</el-select>
								</el-form-item>
								<el-form-item label="监测间隔:">
									<el-input-number style="width: 100%" v-model="shark.rule.blxj_sleep" :min="1"
										:max="9999" :controls="false" placeholder="请输入监测间隔" @blur="handleblxjSleepBlur">
										<template #suffix>
											<span>分钟</span>
										</template>
									</el-input-number>
								</el-form-item>
							</el-form>
						</el-tabs>
					</el-tab-pane>
					<!-- 大富翁页签 -->
					<el-tab-pane name="monopoly">
						<template #label>
							<span>
								<i>💰</i>
								大富翁
							</span>
						</template>
						<el-switch v-model="shark.rule.dfw_enable" size="large" active-text="启用" inactive-text="禁用"
							active-color="#13ce66" inactive-color="#ff4949" :width="120" />
						<el-tabs v-model="dfw_activeTab" :disabled="!shark.rule.dfw_enable">
							<el-form :disabled="!shark.rule.dfw_enable">
								<el-form-item label="开启功能:">
									<div style="display: flex; flex-direction: column; gap: 8px;">
										<el-checkbox v-model="shark.rule.dfw_qybuy" label="气韵购买"
											:disabled="!shark.rule.dfw_enable" />
										<el-checkbox v-model="shark.rule.dfw_jzbuy" label="晶钻补足4圈"
											:disabled="!shark.rule.dfw_enable" />
									</div>
								</el-form-item>
								<el-form-item label="投掷色子:">
									<el-select v-model="shark.rule.dfw_playCnt" :disabled="!shark.rule.dfw_enable"
										placeholder="请选择" multiple clearable filterable>
										<el-option label="投掷一次" value="0" />
										<el-option label="投掷五次" value="1" />
									</el-select>
								</el-form-item>
								<el-form-item label="兑换物品:">
									<el-select v-model="shark.rule.dfw_exc" :disabled="!shark.rule.dfw_enable" clearable
										placeholder="请选择兑换物品">
										<el-option v-for="item in dfw_rewardList" :key="item.value" :label="item.name"
											:value="item.value" />
									</el-select>
								</el-form-item>
								<el-form-item label="监测间隔:">
									<el-input-number style="width: 100%" v-model="shark.rule.dfw_sleep"
										:disabled="!shark.rule.dfw_enable" :min="1" :max="9999" :controls="false"
										placeholder="请输入监测间隔" @blur="handledfwSleepBlur">
										<template #suffix>
											<span>分钟</span>
										</template>
									</el-input-number>
								</el-form-item>
							</el-form>
						</el-tabs>
					</el-tab-pane>
					<!-- 仙府页签 -->
					<el-tab-pane name="xianfu">
						<template #label>
							<span>
								<i>🏛️</i>
								仙府秘藏
							</span>
						</template>
						<el-switch v-model="shark.rule.xfmz_enable" size="large" active-text="启用" inactive-text="禁用"
							active-color="#13ce66" inactive-color="#ff4949" :width="120" />
						<el-tabs v-model="xfmz_activeTab" :disabled="!shark.rule.xfmz_enable">
							<el-form :disabled="!shark.rule.xfmz_enable">
								<el-form-item label="开启功能:">
									<div style="display: flex; flex-direction: column; gap: 8px;">
										<el-checkbox v-model="shark.rule.xfmz_auto_draw" label="自动镶嵌任务"
											:disabled="!shark.rule.xfmz_enable" />
										<el-checkbox v-model="shark.rule.xfmz_auto_reward" label="自动合成任务"
											:disabled="!shark.rule.xfmz_enable" />
										<el-checkbox v-model="shark.rule.xfmz_auto_free_gift" label="自动拆卸闲置装备宝石任务"
											:disabled="!shark.rule.xfmz_enable" />
										<el-checkbox v-model="shark.rule.xfmz_auto_buy_gift" label="自动购买宝石任务"
											:disabled="!shark.rule.xfmz_enable" />
										<el-checkbox v-model="shark.rule.xfmz_auto_draw_reward" label="领取累积积分奖励"
											:disabled="!shark.rule.xfmz_enable" />
									</div>
								</el-form-item>
								<el-form-item label="购买宝石:" v-if="shark.rule.xfmz_auto_buy_gift">
									<el-select v-model="shark.rule.xfmz_buyType" :disabled="!shark.rule.xfmz_enable"
										placeholder="请选择" filterable>
										<el-option label="红玛瑙(攻击-武器)15钻" value="1" />
										<el-option label="绿翡翠(血量-戒指)8钻" value="2" />
										<el-option label="蓝水晶(防御-防具)8钻" value="3" />
										<el-option label="虎眼石(速度-饰品)5钻" value="4" />
									</el-select>
								</el-form-item>
								<el-form-item label="监测间隔:">
									<el-input-number style="width: 100%" v-model="shark.rule.xfmz_sleep"
										:disabled="!shark.rule.xfmz_enable" :min="1" :max="9999" :controls="false"
										placeholder="请输入监测间隔" @blur="handlexfSleepBlur">
										<template #suffix>
											<span>分钟</span>
										</template>
									</el-input-number>
								</el-form-item>
							</el-form>
						</el-tabs>
					</el-tab-pane>
					<!-- 兑换淬灵石页签 -->
					<el-tab-pane name="duihuancuilingshi">
						<template #label>
							<span>
								<i>💎</i>
								兑换淬灵石
							</span>
						</template>
						<el-switch v-model="shark.rule.dhcls_enable" size="large" active-text="启用" inactive-text="禁用"
							active-color="#13ce66" inactive-color="#ff4949" :width="120" />
						<el-tabs v-model="dhcls_activeTab" :disabled="!shark.rule.dhcls_enable">
							<el-form :disabled="!shark.rule.dhcls_enable">
								<el-form-item label="开启功能:">
									<div style="display: flex; flex-direction: column; gap: 8px;">
										<div style="display: flex; align-items: center; gap: 8px;">
											<el-checkbox v-model="shark.rule.dhcls_auto_cylc" label="纯元灵粹" />
											<el-input-number v-if="shark.rule.dhcls_auto_cylc"
												v-model="shark.rule.dhcls_cylc_count" :min="1" :max="500"
												:controls="false" placeholder="数量" style="width: 120px;" />
										</div>
										<div style="display: flex; align-items: center; gap: 8px;">
											<el-checkbox v-model="shark.rule.dhcls_auto_shlc" label="圣辉灵粹" />
											<el-input-number v-if="shark.rule.dhcls_auto_shlc"
												v-model="shark.rule.dhcls_shlc_count" :min="1" :max="500"
												:controls="false" placeholder="数量" style="width: 120px;" />
										</div>
										<div style="display: flex; align-items: center; gap: 8px;">
											<el-checkbox v-model="shark.rule.dhcls_auto_fsqy" label="封神气韵" />
											<el-input-number v-if="shark.rule.dhcls_auto_fsqy"
												v-model="shark.rule.dhcls_fsqy_count" :min="1" :max="500"
												:controls="false" placeholder="数量" style="width: 120px;" />
										</div>
										<div style="display: flex; align-items: center; gap: 8px;">
											<el-checkbox v-model="shark.rule.dhcls_auto_dq" label="点券" />
											<el-input-number v-if="shark.rule.dhcls_auto_dq"
												v-model="shark.rule.dhcls_dq_count" :min="1" :max="500"
												:controls="false" placeholder="数量" style="width: 120px;" />
										</div>
										<div style="display: flex; align-items: center; gap: 8px;">
											<el-checkbox v-model="shark.rule.dhcls_auto_jz" label="晶钻" />
											<el-input-number v-if="shark.rule.dhcls_auto_jz"
												v-model="shark.rule.dhcls_jz_count" :min="1" :max="10000"
												:controls="false" placeholder="数量" style="width: 120px;" />
										</div>
									</div>
								</el-form-item>
								<el-form-item label="监测间隔:">
									<el-input-number style="width: 100%" v-model="shark.rule.dhcls_sleep" :min="1"
										:disabled="!shark.rule.dhcls_enable" :max="9999" :controls="false"
										placeholder="请输入监测间隔" @blur="handledhclsSleepBlur">
										<template #suffix>
											<span>分钟</span>
										</template>
									</el-input-number>
								</el-form-item>
							</el-form>
						</el-tabs>
					</el-tab-pane>
					<!-- 精金页签 -->
					<el-tab-pane name="jingjin-star">
						<template #label>
							<span>
								<i>💰</i>
								精金活动
							</span>
						</template>
						<el-switch v-model="shark.rule.jingjin_enable" size="large" active-text="启用" inactive-text="禁用"
							active-color="#13ce66" inactive-color="#ff4949" :width="120" />
						<el-tabs v-model="jingjin_activeTab" :disabled="!shark.rule.jingjin_enable">
							<el-form :disabled="!shark.rule.jingjin_enable">
								<el-form-item label="每日领取:">
									<el-checkbox v-model="shark.rule.jingjin_qy" label="开启" />
								</el-form-item>
								<el-form-item label="气韵兑换:">
									<el-select v-model="shark.rule.jingjin_qyexc" multiple clearable
										placeholder="请选择兑换物品">
										<el-option v-for="item in jingjin_rewardList1" :key="item.value"
											:label="item.name" :value="item.value" />
									</el-select>
								</el-form-item>
								<el-form-item label="精金兑换:">
									<el-select v-model="shark.rule.jingjin_jjexc" multiple clearable
										placeholder="请选择兑换物品">
										<el-option v-for="item in jingjin_rewardList2" :key="item.value"
											:label="item.name" :value="item.value" />
									</el-select>
								</el-form-item>
								<el-form-item label="监测间隔:">
									<el-input-number style="width: 100%" v-model="shark.rule.jingjin_sleep" :min="1"
										:max="9999" :controls="false" placeholder="请输入监测间隔">
										<template #suffix>
											<span>分钟</span>
										</template>
									</el-input-number>
								</el-form-item>
							</el-form>
						</el-tabs>
					</el-tab-pane>
					<!-- 至臻赠礼页签 -->
					<el-tab-pane name="zzzl">
						<template #label>
							<span>
								<i>💰</i>
								至臻赠礼
							</span>
						</template>
						<el-switch v-model="shark.rule.zzzl_enable" size="large" active-text="启用" inactive-text="禁用"
							active-color="#13ce66" inactive-color="#ff4949" :width="120" />
						<el-tabs v-model="zzzl_activeTab" :disabled="!shark.rule.zzzl_enable">
							<el-form :disabled="!shark.rule.zzzl_enable">
								<el-form-item label="自动赠送:">
									<el-checkbox v-model="shark.rule.zzzl_send" :disabled="!shark.rule.zzzl_enable"
										label="开启" />
								</el-form-item>
								<el-form-item label="礼包1:" v-if="shark.rule.zzzl_send">
									<el-input-number style="width: 100%" v-model="shark.rule.zzzl1_qq"
										:disabled="!shark.rule.zzzl_enable" :controls="false" placeholder="请输入要送礼的qq号">
										<template #suffix>
											<span>QQ</span>
										</template>
									</el-input-number>
								</el-form-item>
								<el-form-item label="礼包2:" v-if="shark.rule.zzzl_send">
									<el-input-number style="width: 100%" v-model="shark.rule.zzzl2_qq"
										:disabled="!shark.rule.zzzl_enable" :controls="false" placeholder="请输入要送礼的qq号">
										<template #suffix>
											<span>QQ</span>
										</template>
									</el-input-number>
								</el-form-item>
								<el-form-item label="礼包3:" v-if="shark.rule.zzzl_send">
									<el-input-number style="width: 100%" v-model="shark.rule.zzzl3_qq"
										:disabled="!shark.rule.zzzl_enable" :controls="false" placeholder="请输入要送礼的qq号">
										<template #suffix>
											<span>QQ</span>
										</template>
									</el-input-number>
								</el-form-item>
								<el-form-item label="礼包4:" v-if="shark.rule.zzzl_send">
									<el-input-number style="width: 100%" v-model="shark.rule.zzzl4_qq"
										:disabled="!shark.rule.zzzl_enable" :controls="false" placeholder="请输入要送礼的qq号">
										<template #suffix>
											<span>QQ</span>
										</template>
									</el-input-number>
								</el-form-item>
								<el-form-item label="自动收礼:">
									<el-checkbox v-model="shark.rule.zzzl_recv" :disabled="!shark.rule.zzzl_enable"
										label="开启" />
								</el-form-item>
								<el-form-item label="监测间隔:">
									<el-input-number style="width: 100%" v-model="shark.rule.zzzl_sleep" :min="1"
										:max="9999" :controls="false" placeholder="请输入监测间隔">
										<template #suffix>
											<span>分钟</span>
										</template>
									</el-input-number>
								</el-form-item>
							</el-form>
						</el-tabs>
					</el-tab-pane>
					<el-tab-pane name="tsmj">
						<template #label>
							<span>
								<i>💰</i>
								探索秘境
							</span>
						</template>
						<el-switch v-model="shark.rule.tsmj_enable" size="large" active-text="启用" inactive-text="禁用"
							active-color="#13ce66" inactive-color="#ff4949" :width="120" />
						<el-tabs v-model="tsmj_activeTab" :disabled="!shark.rule.tsmj_enable">
							<el-form :disabled="!shark.rule.tsmj_enable">
								<el-form-item label="参与方式:">
									<el-select v-model="shark.rule.tsmj_choice" placeholder="请选择参与方式"
										:disabled="!shark.rule.tsmj_enable">
										<el-option label="按守卫战力高低自动上阵" value="1" />
										<el-option label="手动配置守卫上阵" value="2" />
									</el-select>
								</el-form-item>
								<!-- 上阵配置卡片 -->
								<el-form-item label="上阵队伍:" v-if="shark.rule.tsmj_choice === '2'">
									<el-input v-model="shark.rule.tsmj_heroList" placeholder="例如：1,2,3,4;6,7,8;9,10,11"
										:disabled="!shark.rule.tsmj_enable">
										<template #append>
											<el-button type="primary" size="mini" :loading="loadingStates.tsmj_heroList"
												@click="() => tsmj_loadHeroList()">加载</el-button>
										</template>
									</el-input>
								</el-form-item>
								<el-form-item label="言灵配置:" v-if="shark.rule.tsmj_choice === '2'">
									<el-input v-model="shark.rule.tsmj_yanling" placeholder="例如：101;102;103"
										:disabled="!shark.rule.tsmj_enable" style="width: 95%">
									</el-input>
									<el-tooltip placement="top">
										<template #content>
											应龙101，凤凰102，鲲鹏103，诸怀104，涂山105，白泽106。<br>
											用英文分号隔开。<br>
										</template>
										<span
											style="margin-left: 5px; color: #409eff; cursor: help; font-weight: bold;">?</span>
									</el-tooltip>
								</el-form-item>
								<div style="display: flex; align-items: center; gap: 8px;">
								</div>
								<el-form-item label="冒险星级(地图一):">
									<el-checkbox v-model="shark.rule.tsmj_auto_daily_reward1" label="自动领奖" />
								</el-form-item>
								<el-form-item label="冒险星级(地图二):">
									<el-checkbox v-model="shark.rule.tsmj_auto_daily_reward2" label="自动领奖" />
								</el-form-item>
								<el-form-item label="自动抽奖(地图一):">
									<el-checkbox v-model="shark.rule.tsmj_auto_daily_gift1" label="是" />
								</el-form-item>
								<el-form-item label="自动抽奖(地图二):">
									<el-checkbox v-model="shark.rule.tsmj_auto_daily_gift2" label="是" />
								</el-form-item>
								<el-form-item label="监测间隔:">
									<el-input-number style="width: 100%" v-model="shark.rule.tsmj_sleep" :min="1"
										:max="9999" :controls="false" placeholder="请输入监测间隔">
										<template #suffix>
											<span>分钟</span>
										</template>
									</el-input-number>
								</el-form-item>
							</el-form>
						</el-tabs>
					</el-tab-pane>
					<!-- 其他页签 -->
					<el-tab-pane name="other">
						<template #label>
							<span>
								<i>📋</i>
								其他
							</span>
						</template>
						<el-switch v-model="shark.rule.other_enable" size="large" active-text="启用" inactive-text="禁用"
							active-color="#13ce66" inactive-color="#ff4949" :width="120" />
						<el-tabs v-model="other_activeTab" :disabled="!shark.rule.other_enable">
							<el-form :disabled="!shark.rule.other_enable">
								<el-form-item label="开启功能:">
									<div style="display: flex; flex-direction: column; gap: 8px;">
										<div style="display: flex; align-items: center; gap: 8px;">
											<el-checkbox v-model="shark.rule.other_auto_7day_gift" label="领取言灵七日礼" />
										</div>
										<div style="display: flex; align-items: center; gap: 8px;">
											<el-checkbox v-model="shark.rule.other_auto_daily_gift" label="领取每日贵族礼包" />
										</div>
										<div style="display: flex; align-items: center; gap: 8px;">
											<el-checkbox v-model="shark.rule.other_auto_star_gift" label="领取星宫奖励" />
										</div>
										<div style="display: flex; align-items: center; gap: 8px;">
											<el-tooltip content="每日下午四点以后免费刷新一次，非贵族3以上勾选无效" placement="top">
												<el-checkbox v-model="shark.rule.other_auto_refresh_crystal"
													label="免费刷新晶石商店" />
											</el-tooltip>
										</div>
										<div style="display: flex; align-items: center; gap: 8px;">
											<el-checkbox v-model="shark.rule.other_auto_fsqy_gift" label="领取气韵福袋" />
										</div>
										<div style="display: flex; align-items: center; gap: 8px;">
											<el-checkbox v-model="shark.rule.other_auto_daily_task" label="领取每日任务" />
										</div>
										<div style="display: flex; align-items: center; gap: 8px;">
											<el-tooltip content="勾选后同时打开矿山相关的随机包，请谨慎操作。" placement="top">
												<el-checkbox v-model="shark.rule.other_auto_open_random_gift"
													label="打开随机包" />
											</el-tooltip>
										</div>
										<div style="display: flex; align-items: center; gap: 8px;">
											<el-tooltip content="勾选后同时领取收获次数和累计积分奖励。" placement="top">
												<el-checkbox v-model="shark.rule.other_auto_get_xyseed"
													label="领取玄元种子累积奖励" />
											</el-tooltip>
										</div>
										<div style="display: flex; align-items: center; gap: 8px;">
											<el-checkbox v-model="shark.rule.other_auto_get_crystal" label="领取充晶钻好礼" />
										</div>
										<div style="display: flex; align-items: center; gap: 8px;">
											<el-checkbox v-model="shark.rule.other_auto_get_daily_limitation"
												label="大促每日购买一次10钻限购灵宝" />
										</div>
										<div style="display: flex; align-items: center; gap: 8px;">
											<el-checkbox v-model="shark.rule.other_auto_get_1000_guard"
												label="封神商店刷新|购买|放生1000气韵守卫" />
										</div>
										<div style="display: flex; align-items: center; gap: 8px;">
											<el-checkbox v-model="shark.rule.other_auto_get_week1_gift"
												label="购买周一500%科技礼包" />
										</div>
										<div style="display: flex; align-items: center; gap: 8px;">
											<el-checkbox v-model="shark.rule.other_auto_get_week2_gift"
												label="购买周一500%天命礼包" />
										</div>
									</div>
								</el-form-item>
								<el-form-item label="监测间隔:">
									<el-input-number style="width: 100%" v-model="shark.rule.other_sleep" :min="1"
										:disabled="!shark.rule.other_enable" :max="9999" :controls="false"
										placeholder="请输入监测间隔" @blur="handleotherSleepBlur">
										<template #suffix>
											<span>分钟</span>
										</template>
									</el-input-number>
								</el-form-item>
							</el-form>
						</el-tabs>
					</el-tab-pane>
				</el-tabs>
			</el-tab-pane>
			<el-tab-pane label="竞技场" name="config">
				<el-switch v-model="shark.rule.jjc_enable" size="large" active-text="启用" inactive-text="禁用"
					active-color="#13ce66" inactive-color="#ff4949" :width="120" />
				<el-tabs v-model="activeArenaTab">
					<el-form label-width="auto" :disabled="!shark.rule.jjc_enable">
						<el-form-item label="几点开始:">
							<el-input-number v-model="shark.rule.jjc_StartTime" :min="0" :max="23" :controls="false">
								<template #suffix>
									<span>点</span>
								</template>
							</el-input-number>
						</el-form-item>
						<el-form-item label="参与方式:">
							<el-select v-model="shark.rule.jjc_choice" placeholder="请选择参与方式"
								:disabled="!shark.rule.jjc_enable">
								<el-option label="不自动上阵" value="0" />
								<el-option label="按守卫战力高低自动上阵" value="1" />
								<el-option label="手动配置守卫上阵" value="2" />
							</el-select>
						</el-form-item>
						<el-form-item label="切换队伍:" v-if="shark.rule.jjc_choice === '2'"
							:disabled="!shark.rule.jjc_enable">
							<el-checkbox v-model="shark.rule.auto_switch" label="月底最后一周切换[主力]竞技场" />
						</el-form-item>
						<el-form-item label="预留天数:" v-if="shark.rule.auto_switch">
							<el-input-number v-model="shark.rule.reserve_days" :min="1" :max="13" :controls="false">
								<template #suffix>
									<span>天</span>
								</template>
							</el-input-number>
							<el-tooltip placement="bottom">
								<template #content>
									如果加上周日，最后一周不足此天数，则提前一周切换<br>
									例如：2026-3-29日是最后一个周日，预留天数为5天，而最后一周只有3天[29、30、31]，就会提前一周切换。<br>
									这种情况下，最后一周的周日主力打完竞技场后会切换回备用队伍(竞技场二队)
								</template>
								<span style="margin-left: 5px; color: #409eff; cursor: help; font-weight: bold;">?
								</span>
							</el-tooltip>
						</el-form-item>
						<el-form-item label="言灵配置:" v-if="shark.rule.jjc_choice === '2'">
							<el-input v-model="shark.rule.jjc_yanling" placeholder="例如：101;102;103"
								@input="handleYanlingInput('jjc_yanling')" @blur="handleYanlingBlur('jjc_yanling', 4)"
								:disabled="!shark.rule.jjc_enable" style="width: 95%">
							</el-input>
							<el-tooltip placement="top">
								<template #content>
									应龙101，凤凰102，鲲鹏103，诸怀104，涂山105，白泽106。<br>
									依次对应竞技场·主、远征·备、竞技场·备、远征·主，用英文分号隔开。<br>
									如果不启用月底切换阵容，则只配置的一个言灵即可。<br>
								</template>
								<span
									style="margin-left: 5px; color: #409eff; cursor: help; font-weight: bold;">?</span>
							</el-tooltip>
						</el-form-item>
						<el-card class="jjc-team-card" shadow="never" v-if="shark.rule.jjc_choice === '2'">
							<template #header>{{ !shark.rule.auto_switch ? '竞技场配置' : '月底竞技场主力配置' }}</template>
							<el-form-item :label="!shark.rule.auto_switch ? '队伍:' : '队伍(竞·主):'"
								v-if="shark.rule.jjc_choice === '2'">
								<el-input v-model="shark.rule.jjc_heroList" placeholder="例如：1,2,3,4"
									@input="(value) => jjc_handleHeroListInput('jjc_heroList', value)"
									@blur="() => jjc_handleHeroListBlur('jjc_heroList')"
									:disabled="!shark.rule.jjc_enable">
									<template #append>
										<el-button type="primary" size="mini" :loading="loadingStates.jjc_heroList"
											@click="() => jjc_loadHeroList('jjc_heroList')">加载</el-button>
									</template>
								</el-input>
							</el-form-item>
							<el-form-item label="队伍(征·备):"
								v-if="shark.rule.jjc_choice === '2' && shark.rule.auto_switch">
								<el-input v-model="shark.rule.yz_backup_heroList" placeholder="例如：1,2,3,4"
									@input="(value) => jjc_handleHeroListInput('yz_backup_heroList', value)"
									@blur="() => jjc_handleHeroListBlur('yz_backup_heroList')"
									:disabled="!shark.rule.jjc_enable">
									<template #append>
										<el-button type="primary" size="mini"
											:loading="loadingStates.yz_backup_heroList"
											@click="() => jjc_loadHeroList('yz_backup_heroList')">加载</el-button>
									</template>
								</el-input>
							</el-form-item>
						</el-card>
						<el-card class="jjc-team-card" shadow="never"
							v-if="shark.rule.jjc_choice === '2' && shark.rule.auto_switch">
							<template #header>日常远征主力配置</template>
							<el-form-item label="队伍(竞·备):" v-if="shark.rule.jjc_choice === '2'">
								<el-input v-model="shark.rule.jjc_backup_heroList" placeholder="例如：1,2,3,4"
									@input="(value) => jjc_handleHeroListInput('jjc_backup_heroList', value)"
									@blur="() => jjc_handleHeroListBlur('jjc_backup_heroList')"
									:disabled="!shark.rule.jjc_enable">
									<template #append>
										<el-button type="primary" size="mini"
											:loading="loadingStates.jjc_backup_heroList"
											@click="() => jjc_loadHeroList('jjc_backup_heroList')">加载</el-button>
									</template>
								</el-input>
							</el-form-item>
							<el-form-item label="队伍(征·主):" v-if="shark.rule.jjc_choice === '2'">
								<el-input v-model="shark.rule.yz_heroList" placeholder="例如：1,2,3,4"
									@input="(value) => jjc_handleHeroListInput('yz_heroList', value)"
									@blur="() => jjc_handleHeroListBlur('yz_heroList')"
									:disabled="!shark.rule.jjc_enable">
									<template #append>
										<el-button type="primary" size="mini" :loading="loadingStates.yz_heroList"
											@click="() => jjc_loadHeroList('yz_heroList')">加载</el-button>
									</template>
								</el-input>
							</el-form-item>
						</el-card>

						<el-form-item label="监测间隔:">
							<el-input-number v-model="shark.rule.jjc_SleepTime" :min="1" :max="9999" :controls="false"
								@blur="handlejjcSleepBlur">
								<template #suffix>
									<span>分钟</span>
								</template>
							</el-input-number>
						</el-form-item>
						<el-form-item label="刷新对手:">
							<el-checkbox v-model="shark.rule.jjc_free_refresh" label="战力大于指定值时，刷新对手" />
							<el-tooltip placement="top">
								<template #content>
									默认使用免费次数刷新，如果勾选钻二以上只打分身，则自动开启晶钻刷新。<br>
									对手战力的值为基于自身战力上下多少万<br>
									例如你的战力是500，对手战力-10，则表示490万战力以上的刷走。<br>
								</template>
								<span
									style="margin-left: 5px; color: #409eff; cursor: help; font-weight: bold;">?</span>
							</el-tooltip>
						</el-form-item>
						<el-form-item label="只打分身:">
							<el-checkbox v-model="shark.rule.jjc_diamond_refresh" label="钻二及以上段位，使用晶钻刷分身" />
							<el-tooltip placement="top">
								<template #content>
									此功能会消耗晶钻，谨慎开启。<br>
									用于在钻二及以上段位，老实刷分身上分。<br>
								</template>
								<span
									style="margin-left: 5px; color: #409eff; cursor: help; font-weight: bold;">?</span>
							</el-tooltip>
						</el-form-item>
						<el-form-item label="最多消耗:" v-if="shark.rule.jjc_diamond_refresh">
							<el-input-number v-model="shark.rule.jjc_diamond_max" :min="1" :max="9999"
								:controls="false">
								<template #suffix>
									<span>钻</span>
								</template>
							</el-input-number>
							<el-tooltip placement="top">
								<template #content>
									允许每天最多消耗的晶钻数量。<br>
									若达到此数量，将不再继续挑战。<br>
								</template>
								<span
									style="margin-left: 5px; color: #409eff; cursor: help; font-weight: bold;">?</span>
							</el-tooltip>
						</el-form-item>
						<el-form-item label="对手战力:"
							v-if="shark.rule.jjc_free_refresh || shark.rule.jjc_diamond_refresh">
							<el-input-number v-model="shark.rule.jjc_opponent_power" :min="-2000" :max="2000"
								:controls="false">
								<template #suffix>
									<span>万</span>
								</template>
							</el-input-number>
							<el-tooltip placement="top">
								<template #content>
									默认使用免费次数刷新，如果勾选钻二以上只打分身，则自动开启晶钻刷新。<br>
									对手战力的值为基于自身战力上下多少万<br>
									例如你的战力是500，对手战力-10，则表示490万战力以上的刷走。<br>
								</template>
								<span
									style="margin-left: 5px; color: #409eff; cursor: help; font-weight: bold;">?</span>
							</el-tooltip>
						</el-form-item>
						<el-form-item label="周四操作:">
							<el-checkbox v-model="shark.rule.jjc_dont_run_thursday" label="12点前不执行" />
						</el-form-item>
						<el-form-item label="每日礼包:">
							<el-checkbox v-model="shark.rule.jjc_auto_get_daily_gift" label="自动领取" />
						</el-form-item>
						<el-form-item label="每月礼包:">
							<el-checkbox v-model="shark.rule.jjc_auto_get_monthly_gift" label="自动领取" />
						</el-form-item>
					</el-form>
				</el-tabs>
			</el-tab-pane>
			<el-tab-pane label="远征" name="expedition">
				<el-switch v-model="shark.rule.yz_enable" size="large" active-text="启用" inactive-text="禁用"
					active-color="#13ce66" inactive-color="#ff4949" :width="120" />
				<el-tabs v-model="activeExpeditionTab">
					<el-form label-width="auto" :disabled="!shark.rule.yz_enable">
						<!-- 参与方式 -->
						<el-form-item label="参与方式:">
							<el-select v-model="shark.rule.yz_choice" placeholder="请选择参与方式">
								<el-option label="组建自己队伍" value="1" />
								<el-option label="加入别人队伍" value="2" />
							</el-select>
						</el-form-item>
						<!-- 审核加入自家队伍方式 -->
						<el-form-item label="审核方式:" v-show="shark.rule.yz_choice === '1'">
							<el-select v-model="shark.rule.yz_self_check" placeholder="请选择审核方式">
								<el-option label="全部同意" value="1" />
								<el-option label="仅同意战力高于指定值加入" value="2" />
								<el-option label="仅同意指定q号加入" value="3" />
							</el-select>
						</el-form-item>
						<!-- 战力阈值 -->
						<el-form-item label="战力阈值:"
							v-show="shark.rule.yz_choice === '1' && shark.rule.yz_self_check === '2'">
							<el-input-number v-model="shark.rule.yz_self_force" :min="1" :max="999" :controls="false"
								placeholder="请输入战力值" :disabled="selfForceDisabled" @blur="handleSelfForceBlur">
								<template #suffix>
									<span>万</span>
								</template>
							</el-input-number>
						</el-form-item>
						<!-- QQ白名单 -->
						<el-form-item label="QQ白名单:"
							v-show="shark.rule.yz_choice === '1' && shark.rule.yz_self_check === '3'">
							<el-input v-model="selfQQInput" clearable
								:placeholder="selfQQTags.length >= 4 ? '已达到最大数量限制' : '输入QQ号后点其他位置自动添加'"
								@blur="handleSelfQQInput" :disabled="selfQQInputDisabled" />
							<el-button type="danger" :disabled="!selfQQTags.length || selfQQInputDisabled"
								@click="clearAllSelfQQ">
								清空
							</el-button>
							<div v-if="selfQQTags.length > 0">
								已添加 {{ selfQQTags.length }}/4 个QQ号
								<el-tag v-for="(qq, index) in selfQQTags" :key="index" closable
									@close="removeSelfQQ(index)">
									{{ qq }}
								</el-tag>
							</div>
						</el-form-item>
						<el-form-item label="卡级配置:" v-show="shark.rule.yz_choice === '1'">
							<el-select v-model="shark.rule.yz_level_config" placeholder="请选择卡级配置">
								<el-option v-for="item in yzlevel_options" :key="item.value" :label="item.label"
									:value="item.value" />
							</el-select>
						</el-form-item>
						<el-form-item label="最高等级:"
							v-show="shark.rule.yz_choice === '1' && shark.rule.yz_level_config == 0">
							<el-input-number v-model="shark.rule.yz_level" :min="5" :max="50" :controls="false"
								placeholder="请输入远征最高等级" style="width: 100%;">
								<template #suffix>
									<span>级</span>
								</template>
							</el-input-number>
						</el-form-item>
						<el-form-item label="自动单开:" v-show="shark.rule.yz_choice === '2'">
							<el-checkbox v-model="shark.rule.yz_auto_team" label="周日23点后未加入任何队伍时自动建队" />
						</el-form-item>
						<!-- 申请加入别人队伍方式 -->
						<el-form-item label="申请方式:" v-show="shark.rule.yz_choice === '2'">
							<el-select v-model="shark.rule.yz_other_check" placeholder="请选择申请加入别人队伍方式">
								<el-option label="全部申请" value="1" />
								<el-option label="仅申请战力高于指定值队伍" value="2" />
								<el-option label="仅申请指定q号队伍" value="3" />
							</el-select>
						</el-form-item>
						<!-- 战力阈值 -->
						<el-form-item label="战力阈值:"
							v-show="shark.rule.yz_choice === '2' && shark.rule.yz_other_check === '2'">
							<el-input-number v-model="shark.rule.yz_other_force" :min="1" :max="9999" :controls="false"
								placeholder="请输入战力值" :disabled="otherForceDisabled" @blur="handleOtherForceBlur">
								<template #suffix>
									<span>万</span>
								</template>
							</el-input-number>
						</el-form-item>
						<el-form-item label="队长座数:"
							v-show="shark.rule.yz_choice === '2' && shark.rule.yz_other_check === '2'">
							<el-input-number v-model="shark.rule.yz_self_space" :min="1" :max="4" :controls="false"
								placeholder="请输入队长座数" :disabled="otherForceDisabled">
								<template #suffix>
									<span>座</span>
								</template>
							</el-input-number>
						</el-form-item>
						<!-- QQ白名单 -->
						<el-form-item label="QQ白名单:"
							v-show="shark.rule.yz_choice === '2' && shark.rule.yz_other_check === '3'">
							<el-input v-model="otherQQInput" clearable
								:placeholder="otherQQTags.length >= 10 ? '已达到最大数量限制' : '输入QQ号后点其他位置自动添加'"
								@blur="handleOtherQQInput" :disabled="otherQQInputDisabled" />
							<el-button type="danger" :disabled="!otherQQTags.length || otherQQInputDisabled"
								@click="clearAllOtherQQ">
								清空
							</el-button>
							<div v-if="otherQQTags.length > 0">
								已添加 {{ otherQQTags.length }}/10 个QQ号
								<el-tag v-for="(qq, index) in otherQQTags" :key="index" closable
									@close="removeOtherQQ(index)">
									{{ qq }}
								</el-tag>
							</div>
						</el-form-item>

						<el-form-item label="监测间隔:">
							<el-input-number v-model="shark.rule.yz_sleep" :min="1" :max="360" :controls="false"
								placeholder="请输入监测间隔" @blur="handleyzSleepBlur">
								<template #suffix>
									<span>分钟</span>
								</template>
							</el-input-number>
						</el-form-item>
						<el-form-item label="显示QQ:">
							<el-checkbox v-model="shark.rule.yz_show_qq" label="是" />
						</el-form-item>
						<el-button type="primary" size="medium" :loading="loadingStates.yz_leave"
							@click="() => yz_leave()">退出队伍</el-button>
					</el-form>
				</el-tabs>
			</el-tab-pane>
			<el-tab-pane label="试炼塔" name="trial-tower">
				<el-switch v-model="shark.rule.slt_enable" size="large" active-text="启用" inactive-text="禁用"
					active-color="#13ce66" inactive-color="#ff4949" :width="120" />
				<el-tabs v-model="slt_activeTab">
					<el-form label-width="auto" :disabled="!shark.rule.slt_enable">
						<el-form-item label="特殊处理:">
							<el-checkbox v-model="shark.rule.slt_skip_time" label="跳过活动时间判断" />
						</el-form-item>
						<el-form-item label="参与方式:">
							<el-select v-model="shark.rule.slt_choice" placeholder="请选择参与方式"
								:disabled="!shark.rule.slt_enable">
								<el-option label="不自动上阵" value="0" />
								<el-option label="按守卫战力高低自动上阵" value="1" />
								<el-option label="手动配置守卫序号上阵" value="2" />
							</el-select>
						</el-form-item>
						<el-form-item label="10人配置:" v-show="shark.rule.slt_choice === '2'">
							<el-input v-model="shark.rule.slt_heroList" placeholder="例如：1,2,3,4,10,11"
								@input="slt_handleHeroListInput" @blur="slt_handleHeroListBlur"
								:disabled="!shark.rule.slt_enable">
								<template #append>
									<el-button type="primary" size="mini" :loading="loadingStates.slt_heroList"
										@click="() => slt_loadHeroList(10)">加载</el-button>
								</template>
							</el-input>
						</el-form-item>
						<el-form-item label="12人配置:" v-show="shark.rule.slt_choice === '2'">
							<el-input v-model="shark.rule.slt_heroList12" placeholder="例如：1,2,3,4,10,11"
								@input="val => slt_handleHeroListInput(val, 'slt_heroList12')"
								@blur="slt_handleHeroListBlur('slt_heroList12')" :disabled="!shark.rule.slt_enable">
								<template #append>
									<el-button type="primary" size="mini" :loading="loadingStates.slt_heroList12"
										@click="() => slt_loadHeroList(12)">加载</el-button>
								</template>
							</el-input>
						</el-form-item>
						<el-form-item label="15人配置:" v-show="shark.rule.slt_choice === '2'">
							<el-input v-model="shark.rule.slt_heroList15" placeholder="例如：1,2,3,4,10,11"
								@input="val => slt_handleHeroListInput(val, 'slt_heroList15')"
								@blur="slt_handleHeroListBlur('slt_heroList15')" :disabled="!shark.rule.slt_enable">
								<template #append>
									<el-button type="primary" size="mini" :loading="loadingStates.slt_heroList15"
										@click="() => slt_loadHeroList(15)">加载</el-button>
								</template>
							</el-input>
						</el-form-item>
						<el-form-item label="18人配置:" v-show="shark.rule.slt_choice === '2'">
							<el-input v-model="shark.rule.slt_heroList18" placeholder="例如：1,2,3,4,10,11"
								@input="val => slt_handleHeroListInput(val, 'slt_heroList18')"
								@blur="slt_handleHeroListBlur('slt_heroList18')" :disabled="!shark.rule.slt_enable">
								<template #append>
									<el-button type="primary" size="mini" :loading="loadingStates.slt_heroList18"
										@click="() => slt_loadHeroList(18)">加载</el-button>
								</template>
							</el-input>
						</el-form-item>
						<el-form-item label="言灵配置:" v-if="shark.rule.slt_choice === '2'">
							<el-input v-model="shark.rule.slt_yanling" placeholder="例如：101;102;103"
								@input="handleYanlingInput('slt_yanling')" @blur="handleYanlingBlur('slt_yanling', 4)"
								:disabled="!shark.rule.slt_enable" style="width: 95%">
							</el-input>
							<el-tooltip placement="top">
								<template #content>
									应龙101，凤凰102，鲲鹏103，诸怀104，涂山105，白泽106。<br>
									依次对应不同人数配置的队伍，用英文分号隔开。<br>
								</template>
								<span
									style="margin-left: 5px; color: #409eff; cursor: help; font-weight: bold;">?</span>
							</el-tooltip>
						</el-form-item>
						<el-form-item label="显示预览:" v-show="shark.rule.slt_choice === '2'">
							<el-checkbox v-model="shark.rule.slt_showPreview" label="显示队伍配置预览"
								:disabled="!shark.rule.slt_enable" />
						</el-form-item>
						<!-- 队伍配置展示 -->
						<div v-if="shark.rule.slt_choice === '2' && shark.rule.slt_showPreview">
							<el-card shadow="hover">
								<template #header>
									<span>🛡️ 队伍配置预览</span>
								</template>
								试炼塔队伍：
								<template v-if="slt_hasHeroes">
									<el-tag v-for="(hero, index) in slt_teamConfig.team" :key="`team-${index}`"
										:closable="!shark.rule.slt_enable ? false : true"
										@close="(!shark.rule.slt_enable) ? null : slt_removeHero('team', index)"
										type="primary" :draggable="shark.rule.slt_enable"
										@dragstart="(shark.rule.slt_enable) ? slt_handleDragStart($event, 'team', index) : null"
										@dragover.prevent
										@drop="(shark.rule.slt_enable) ? slt_handleDrop($event, 'team', index) : null"
										style="margin-left: 2px;">
										{{ hero }}
									</el-tag>
								</template>
								<span v-else style="margin-left: 2px;">暂无守卫</span>
								<!-- 12/15/18 队伍预览 -->
								<div style="margin-top: 10px;">
									<div>12人队伍：</div>
									<template v-if="slt_teamConfig.team12 && slt_teamConfig.team12.length">
										<el-tag v-for="(hero, index) in slt_teamConfig.team12" :key="`team12-${index}`"
											:closable="!shark.rule.slt_enable ? false : true"
											@close="(!shark.rule.slt_enable) ? null : slt_removeHero('team12', index)"
											type="success" :draggable="shark.rule.slt_enable"
											@dragstart="(shark.rule.slt_enable) ? slt_handleDragStart($event, 'team12', index) : null"
											@dragover.prevent
											@drop="(shark.rule.slt_enable) ? slt_handleDrop($event, 'team12', index) : null"
											style="margin-left: 2px;">
											{{ hero }}
										</el-tag>
									</template>
									<span v-else style="margin-left: 2px;">暂无守卫</span>

									<div style="margin-top: 8px;">15人队伍：</div>
									<template v-if="slt_teamConfig.team15 && slt_teamConfig.team15.length">
										<el-tag v-for="(hero, index) in slt_teamConfig.team15" :key="`team15-${index}`"
											:closable="!shark.rule.slt_enable ? false : true"
											@close="(!shark.rule.slt_enable) ? null : slt_removeHero('team15', index)"
											type="warning" :draggable="shark.rule.slt_enable"
											@dragstart="(shark.rule.slt_enable) ? slt_handleDragStart($event, 'team15', index) : null"
											@dragover.prevent
											@drop="(shark.rule.slt_enable) ? slt_handleDrop($event, 'team15', index) : null"
											style="margin-left: 2px;">
											{{ hero }}
										</el-tag>
									</template>
									<span v-else style="margin-left: 2px;">暂无守卫</span>

									<div style="margin-top: 8px;">18人队伍：</div>
									<template v-if="slt_teamConfig.team18 && slt_teamConfig.team18.length">
										<el-tag v-for="(hero, index) in slt_teamConfig.team18" :key="`team18-${index}`"
											:closable="!shark.rule.slt_enable ? false : true"
											@close="(!shark.rule.slt_enable) ? null : slt_removeHero('team18', index)"
											type="info" :draggable="shark.rule.slt_enable"
											@dragstart="(shark.rule.slt_enable) ? slt_handleDragStart($event, 'team18', index) : null"
											@dragover.prevent
											@drop="(shark.rule.slt_enable) ? slt_handleDrop($event, 'team18', index) : null"
											style="margin-left: 2px;">
											{{ hero }}
										</el-tag>
									</template>
									<span v-else style="margin-left: 2px;">暂无守卫</span>
								</div>
							</el-card>
						</div>
						<!-- 策略配置卡片 -->
						<el-form-item label="优先组合(buff):">
							<el-select v-model="shark.rule.slt_firstGroup" placeholder="请选择" multiple clearable
								:disabled="!shark.rule.slt_enable">
								<el-option v-for="item in slt_teamList" :key="item.value" :label="item.name"
									:value="item.value" />
							</el-select>
						</el-form-item>
						<el-form-item label="优先类别(buff):">
							<el-select v-model="shark.rule.slt_firstBuff" placeholder="请选择" multiple clearable
								:disabled="!shark.rule.slt_enable">
								<el-option v-for="item in slt_buffList" :key="item.value" :label="item.name"
									:value="item.value" />
							</el-select>
						</el-form-item>
						<el-form-item label="守卫自动补血:">
							<el-select v-model="shark.rule.slt_heroblood_add" placeholder="请选择"
								:disabled="!shark.rule.slt_enable">
								<el-option v-for="item in slt_hpList" :key="item.value" :label="item.name"
									:value="item.value" />
							</el-select>
						</el-form-item>
						<el-form-item label="空血怎么处理:">
							<el-select v-model="shark.rule.slt_losswin_set" placeholder="请选择"
								:disabled="!shark.rule.slt_enable">
								<el-option v-for="item in slt_loseList" :key="item.value" :label="item.name"
									:value="item.value" />
							</el-select>
						</el-form-item>
						<el-form-item label="通关某营地后:">
							<el-select v-model="shark.rule.slt_arivelevel_set" placeholder="请选择" clearable filterable
								:disabled="!shark.rule.slt_enable">
								<el-option v-for="item in slt_levelList" :key="item.value" :label="item.name"
									:value="item.value" />
							</el-select>
						</el-form-item>
						<el-form-item label="更改哪个营地:">
							<el-select v-model="shark.rule.slt_hardlevel_set" placeholder="请选择" clearable filterable
								:disabled="!shark.rule.slt_enable">
								<el-option v-for="item in slt_levelList" :key="item.value" :label="item.name"
									:value="item.value" />
							</el-select>
						</el-form-item>
						<el-form-item label="监测时间间隔:">
							<el-input-number style="width: 200px" v-model="shark.rule.slt_sleep_set" :min="1"
								:max="999999" :controls="false" placeholder="默认60" @blur="handlesltSleepBlur"
								:disabled="!shark.rule.slt_enable">
								<template #suffix>
									<span>分</span>
								</template>
							</el-input-number>
						</el-form-item>
					</el-form>
				</el-tabs>
			</el-tab-pane>
			<el-tab-pane label="通天塔" name="heaven-tower">
				<el-switch v-model="shark.rule.tt_enable" size="large" active-text="启用" inactive-text="禁用"
					active-color="#13ce66" inactive-color="#ff4949" :width="120" />
				<el-tabs v-model="tt_activeTab">
					<!-- 规则配置页签 -->
					<el-tab-pane name="config">
						<template #label>
							<span>
								<i>⚙️</i>
								规则配置
							</span>
						</template>
						<el-form label-width="auto" :disabled="!shark.rule.tt_enable">
							<el-form-item label="参与方式:">
								<el-select v-model="shark.rule.tt_choice" placeholder="请选择参与方式"
									:disabled="!shark.rule.tt_enable">
									<el-option label="不自动上阵" value="0" />
									<el-option label="按守卫战力从高到低上阵" value="1" />
									<el-option label="按守卫防御从高到低上阵" value="2" />
									<el-option label="手动配置守卫序号上阵" value="3" />
								</el-select>
							</el-form-item>
							<el-form-item label="上阵队伍:" v-show="shark.rule.tt_choice === '3'">
								<el-input v-model="shark.rule.tt_heroList" placeholder="例如：1,2,3,4,10,11"
									@input="ttt_handleHeroListInput" @blur="ttt_handleHeroListBlur"
									:disabled="!shark.rule.tt_enable">
									<template #append>
										<el-button type="primary" size="mini" :loading="loadingStates.tt_heroList"
											@click="() => tt_loadHeroList()">加载</el-button>
									</template>
								</el-input>
							</el-form-item>
							<el-form-item label="言灵配置:" v-if="shark.rule.tt_choice === '3'">
								<el-input v-model="shark.rule.tt_yanling" placeholder="例如：101;102;103"
									@input="handleYanlingInput('tt_yanling')" @blur="handleYanlingBlur('tt_yanling', 1)"
									:disabled="!shark.rule.tt_enable" style="width: 95%">
								</el-input>
								<el-tooltip placement="top">
									<template #content>
										应龙101，凤凰102，鲲鹏103，诸怀104，涂山105，白泽106。<br>
										用英文分号隔开。<br>
									</template>
									<span
										style="margin-left: 5px; color: #409eff; cursor: help; font-weight: bold;">?</span>
								</el-tooltip>
							</el-form-item>
							<el-form-item label="显示预览:" v-show="shark.rule.tt_choice === '3'">
								<el-checkbox v-model="shark.rule.ttt_showPreview" label="显示队伍配置预览"
									:disabled="!shark.rule.tt_enable" />
							</el-form-item>
							<!-- 队伍配置展示 -->
							<div v-if="shark.rule.tt_choice === '3' && shark.rule.ttt_showPreview">
								<el-card shadow="hover">
									<template #header>
										<span>🏗️ 队伍配置预览</span>
									</template>
									通天塔队伍：
									<template v-if="ttt_hasHeroes">
										<el-tag v-for="(hero, index) in ttt_teamConfig.team" :key="`team-${index}`"
											:closable="shark.rule.tt_enable"
											@close="(!shark.rule.tt_enable) ? null : ttt_removeHero('team', index)"
											type="primary" :draggable="shark.rule.tt_enable"
											@dragstart="(shark.rule.tt_enable) ? ttt_handleDragStart($event, 'team', index) : null"
											@dragover.prevent
											@drop="(shark.rule.tt_enable) ? ttt_handleDrop($event, 'team', index) : null"
											style="margin-left: 2px;">
											{{ hero }}
										</el-tag>
									</template>
									<span v-else style="margin-left: 2px;">暂无守卫</span>
								</el-card>
							</div>
							<el-form-item label="上楼条件:">
								<el-select v-model="shark.rule.tt_upway" multiple :clearable="false"
									placeholder="请选择上楼条件" :disabled="!shark.rule.tt_enable">
									<el-option label="打完boss" value="0" :disabled="true" />
									<el-option label="打三个小怪" value="1" />
									<el-option label="开三个宝箱" value="2" />
								</el-select>
							</el-form-item>
							<el-form-item label="下楼条件:">
								<el-select v-model="shark.rule.tt_downway" multiple :clearable="false"
									placeholder="请选择下楼条件" :disabled="!shark.rule.tt_enable">
									<el-option label="有守卫掉血大于指定血量时下降5层" value="1" />
									<el-option label="达到指定层后下降5层" value="2" />
								</el-select>
							</el-form-item>
							<el-form-item v-if="shark.rule.tt_downway && shark.rule.tt_downway.includes('2')"
								label="指定层级:">
								<el-input-number style="width: 200px" v-model="shark.rule.tt_limit" :min="1"
									:max="10000" :controls="false" placeholder="默认200"
									:disabled="!shark.rule.tt_enable">
									<template #suffix>
										<span>层</span>
									</template>
								</el-input-number>
								<strong style="margin-left: 10px;"> 打到指定层级就下降</strong>
							</el-form-item>
							<el-form-item v-if="shark.rule.tt_downway && shark.rule.tt_downway.includes('1')"
								label="指定血量:">
								<el-input-number style="width: 200px" v-model="shark.rule.tt_downblood" :min="1"
									:max="500000" :controls="false" placeholder="默认10000"
									:disabled="!shark.rule.tt_enable">
									<template #suffix>
										<span>点</span>
									</template>
								</el-input-number>
								<strong style="margin-left: 10px;"> 当次掉血超过指定血量就下降</strong>
							</el-form-item>
							<el-form-item label="最低体力:">
								<el-input-number style="width: 200px" v-model="shark.rule.tt_minphy" :min="1" :max="100"
									:controls="false" placeholder="默认50" :disabled="!shark.rule.tt_enable">
									<template #suffix>
										<span>点</span>
									</template>
								</el-input-number>
								<strong style="margin-left: 10px;"> 大于此体力时开始处理通天塔</strong>
							</el-form-item>
							<el-form-item label="监测间隔:">
								<el-input-number style="width: 200px" v-model="shark.rule.tt_sleep" :min="1"
									:max="999999" :controls="false" placeholder="默认60" @blur="handlettSleepBlur"
									:disabled="!shark.rule.tt_enable">
									<template #suffix>
										<span>分</span>
									</template>
								</el-input-number>
							</el-form-item>
						</el-form>
					</el-tab-pane>
					<!-- 晶石商店页签 -->
					<el-tab-pane name="crystal-shop">
						<template #label>
							<span>
								<i>💎</i>
								晶石商店
							</span>
						</template>
						<el-form label-width="auto" :disabled="!shark.rule.tt_enable">
							<el-form-item label="自动购买:">
								<el-checkbox v-model="shark.rule.tt_auto_buy_crystal" label="启用自动购买晶石" />
							</el-form-item>
							<el-form-item label="自动兑换:" v-if="shark.rule.tt_auto_buy_crystal">
								<div style="display: flex; flex-wrap: wrap; gap: 10px;">
									<el-checkbox v-for="option in tt_crystal_exchange_options" :key="option.key"
										v-model="shark.rule[option.key]" :label="option.label" />
								</div>
							</el-form-item>
						</el-form>
					</el-tab-pane>
				</el-tabs>
			</el-tab-pane>
			<el-tab-pane label="家族战" name="family-war">
				<el-switch v-model="shark.rule.jzz_enable" size="large" active-text="启用" inactive-text="禁用"
					active-color="#13ce66" inactive-color="#ff4949" :width="120" />
				<el-tabs v-model="jzz_activeTab">
					<el-form @submit.prevent>
						<!-- 基础配置卡片 -->
						<el-form-item label="参与方式:">
							<el-select v-model="shark.rule.jzz_choice" placeholder="请选择参与方式"
								:disabled="!shark.rule.jzz_enable">
								<el-option label="按守卫战力高低自动上阵" value="1" />
								<el-option label="手动配置守卫上阵" value="2" />
							</el-select>
						</el-form-item>
						<!-- 上阵配置卡片 -->
						<el-form-item label="上阵队伍:" v-if="shark.rule.jzz_choice === '2'">
							<el-input v-model="shark.rule.jzz_heroList" placeholder="例如：1,2,3,4;6,7,8;-1;9,10,11"
								@input="jzz_handleHeroListInput" @blur="jzz_handleHeroListBlur"
								:disabled="!shark.rule.jzz_enable">
								<template #append>
									<el-button type="primary" size="mini" :loading="loadingStates.jzz_heroList"
										@click="() => jzz_loadHeroList()">加载</el-button>
								</template>
							</el-input>
						</el-form-item>
						<el-form-item label="言灵配置:" v-if="shark.rule.jzz_choice === '2'">
							<el-input v-model="shark.rule.jzz_yanling" placeholder="例如：101;102;103"
								@input="handleYanlingInput('jzz_yanling')" @blur="handleYanlingBlur('jzz_yanling', 4)"
								:disabled="!shark.rule.jzz_enable" style="width: 95%">
							</el-input>
							<el-tooltip placement="top">
								<template #content>
									应龙101，凤凰102，鲲鹏103，诸怀104，涂山105，白泽106。<br>
									用英文分号隔开。<br>
								</template>
								<span
									style="margin-left: 5px; color: #409eff; cursor: help; font-weight: bold;">?</span>
							</el-tooltip>
						</el-form-item>
						<el-form-item label="显示预览:" v-if="shark.rule.jzz_choice === '2'">
							<el-checkbox v-model="shark.rule.jzz_showPreview" label="显示队伍配置预览"
								:disabled="!shark.rule.jzz_enable" />
						</el-form-item>
						<!-- 队伍配置展示 -->
						<div
							v-if="shark.rule.jzz_heroList && shark.rule.jzz_showPreview && shark.rule.jzz_choice === '2'">
							<el-card shadow="hover" style="width: 95%;">
								<template #header>
									<span>🛡️ 队伍配置预览</span>
								</template>
								<div v-for="team in jzz_TEAM_CONFIG" :key="team.key">
									{{ team.name }}({{ jzz_teamCounts[team.key] }})：
									<template v-if="jzz_hasHeroes[team.key]">
										<el-tag v-for="(hero, index) in jzz_teamConfig[team.key]"
											:key="`${team.key}-${index}`"
											:closable="!shark.rule.jzz_enable ? false : true"
											@close="(shark.rule.jzz_enable) ? jzz_removeHero(team.key, index) : null"
											:type="team.type" :draggable="shark.rule.jzz_enable"
											@dragstart="(shark.rule.jzz_enable) ? jzz_handleDragStart($event, team.key, index) : null"
											@dragover.prevent
											@drop="(shark.rule.jzz_enable) ? jzz_handleDrop($event, team.key, index) : null"
											style="margin-left: 2px;">
											{{ hero }}
										</el-tag>
									</template>
									<span v-else style="margin-left: 2px;"></span>
								</div>
							</el-card>
						</div>
						<!-- 战斗配置卡片 -->
						<el-form-item label="自动补血:">
							<el-radio-group v-model="shark.rule.jzz_auto_blood_type" :disabled="!shark.rule.jzz_enable">
								<el-radio :label="1">不补血</el-radio>
								<el-radio :label="2">补一颗(普)</el-radio>
								<el-radio :label="3">补满</el-radio>
							</el-radio-group>
						</el-form-item>
						<el-form-item label="补充血瓶:">
							<el-checkbox v-model="shark.rule.jzz_refill_potion" label="自动补满血瓶"
								:disabled="!shark.rule.jzz_enable" />
						</el-form-item>
						<el-form-item label="使用血瓶:">
							<el-checkbox v-model="shark.rule.jzz_use_potion" label="自动使用血瓶"
								:disabled="!shark.rule.jzz_enable" />
						</el-form-item>
						<el-form-item label="使用顺序:">
							<el-radio-group v-model="shark.rule.jzz_use_order" :disabled="!shark.rule.jzz_enable">
								<el-radio :value="1" label="特体=>普体" />
								<el-radio :value="2" label="普体=>特体" />
							</el-radio-group>
						</el-form-item>
						<el-form-item label="使用药剂:">
							<el-radio-group v-model="shark.rule.jzz_use_yj" :disabled="!shark.rule.jzz_enable">
								<el-radio label="0">不使用</el-radio>
								<el-radio label="1">一键使用</el-radio>
								<el-radio label="2">自定义使用</el-radio>
							</el-radio-group>
						</el-form-item>
						<el-form-item label="控制药量:" v-if="shark.rule.jzz_use_yj == 2">
							<el-input v-model="shark.rule.jzz_yjstr" placeholder="例如：3,3,3;3,1,2;-1;0,0,3"
								style="width: 95%" :disabled="!shark.rule.jzz_enable">
							</el-input>
							<el-tooltip placement="top">
								<template #content>
									四队用分号隔开，不使用的队用-1表示。<br>
									每队配置三个数量，分别对应攻击、防御、速度，逗号隔开。<br>
								</template>
								<span
									style="margin-left: 5px; color: #409eff; cursor: help; font-weight: bold;">?</span>
							</el-tooltip>
						</el-form-item>
						<!-- 其他配置卡片 -->
						<el-form-item label="领取奖励:">
							<el-checkbox v-model="shark.rule.jzz_auto_get" label="自动领取奖励"
								:disabled="!shark.rule.jzz_enable" />
						</el-form-item>
						<el-form-item label="打印信息:">
							<el-checkbox v-model="shark.rule.jzz_print_not_join" label="打印未参战人员信息"
								:disabled="!shark.rule.jzz_enable" />
						</el-form-item>
					</el-form>
				</el-tabs>
			</el-tab-pane>
			<el-tab-pane label="诛仙阵" name="immortal-formation">
				<el-switch v-model="shark.rule.zxz_enable" size="large" active-text="启用" inactive-text="禁用"
					active-color="#13ce66" inactive-color="#ff4949" :width="120" />
				<el-tabs v-model="zxz_activeTab">
					<el-tab-pane name="config">
						<template #label>
							<span>
								<i>⚙️</i>
								规则配置
							</span>
						</template>
						<el-form @submit.prevent>
							<el-form-item label="参与方式:">
								<el-select v-model="shark.rule.zxz_choice" placeholder="请选择参与方式"
									:disabled="!shark.rule.zxz_enable">
									<el-option label="按守卫战力高低自动上阵" value="1" />
									<el-option label="手动配置守卫上阵" value="2" />
								</el-select>
							</el-form-item>
							<el-form-item label="队伍一:" v-if="shark.rule.zxz_choice === '2'">
								<el-input v-model="shark.rule.zxz_heroList1" placeholder="请输入诛仙上阵队伍"
									:disabled="!shark.rule.zxz_enable" @input="(val) => zxz_handleHeroListInput(val, 1)"
									@blur="() => zxz_handleHeroListBlur(1)">
									<template #append>
										<el-button type="primary" size="mini" :loading="loadingStates.zxz_heroList"
											:disabled="!shark.rule.zxz_enable"
											@click="() => zxz_loadHeroList(1)">加载</el-button>
									</template>
								</el-input>
							</el-form-item>
							<el-form-item label="队伍二:" v-if="shark.rule.zxz_choice === '2'">
								<el-input v-model="shark.rule.zxz_heroList2" placeholder="请输入诛仙上阵队伍"
									:disabled="!shark.rule.zxz_enable" @input="(val) => zxz_handleHeroListInput(val, 2)"
									@blur="() => zxz_handleHeroListBlur(2)">
									<template #append>
										<el-button type="primary" size="mini" :loading="loadingStates.zxz_heroList"
											:disabled="!shark.rule.zxz_enable"
											@click="() => zxz_loadHeroList(2)">加载</el-button>
									</template>
								</el-input>
							</el-form-item>
							<el-form-item label="队伍三:" v-if="shark.rule.zxz_choice === '2'">
								<el-input v-model="shark.rule.zxz_heroList3" placeholder="请输入诛仙上阵队伍"
									:disabled="!shark.rule.zxz_enable" @input="(val) => zxz_handleHeroListInput(val, 3)"
									@blur="() => zxz_handleHeroListBlur(3)">
									<template #append>
										<el-button type="primary" size="mini" :loading="loadingStates.zxz_heroList"
											:disabled="!shark.rule.zxz_enable"
											@click="() => zxz_loadHeroList(3)">加载</el-button>
									</template>
								</el-input>
							</el-form-item>
							<el-form-item label="言灵配置:" v-if="shark.rule.zxz_choice === '2'">
								<el-input v-model="shark.rule.zxz_yanling" placeholder="例如：101;102;103"
									@input="handleYanlingInput('zxz_yanling')" @blur="handleYanlingBlur('zxz_yanling')"
									:disabled="!shark.rule.zxz_enable" style="width: 95%">
								</el-input>
								<el-tooltip placement="top">
									<template #content>
										应龙101，凤凰102，鲲鹏103，诸怀104，涂山105，白泽106。<br>
										用英文分号隔开。<br>
									</template>
									<span
										style="margin-left: 5px; color: #409eff; cursor: help; font-weight: bold;">?</span>
								</el-tooltip>
							</el-form-item>
							<el-form-item label="超时设定:">
								<el-tooltip content="如果不选，则可能因各种原因打不满次数。" placement="top">
									<el-checkbox v-model="shark.rule.zxz_enable_wait" label="超过设定时间后，按默认顺序攻击"
										:disabled="!shark.rule.zxz_enable" />
								</el-tooltip>
							</el-form-item>
							<el-form-item label="最晚等待时间:" v-if="shark.rule.zxz_enable_wait">
								<el-tooltip content="时间超过此时间后，依次攻击左、右、上、中。" placement="top">
									<el-input-number style="width: 200px" v-model="shark.rule.zxz_zTime" :min="0"
										:max="23" :controls="false" placeholder="默认22"
										:disabled="!shark.rule.zxz_enable">
										<template #suffix>
											<span>点</span>
										</template>
									</el-input-number>
								</el-tooltip>
							</el-form-item>
							<el-form-item label="自动补血:">
								<el-radio-group v-model="shark.rule.zxz_auto_blood_type"
									:disabled="!shark.rule.zxz_enable">
									<el-radio :label="1">不补血</el-radio>
									<el-radio :label="2">补一颗(普)</el-radio>
									<el-radio :label="3">补满</el-radio>
								</el-radio-group>
							</el-form-item>
							<el-form-item label="自动领取奖励:">
								<el-checkbox v-model="shark.rule.zxz_auto_get" label="是"
									:disabled="!shark.rule.zxz_enable" />
							</el-form-item>
							<el-form-item label="最低血量:">
								<el-tooltip content="低于此血量时，只打诛仙剑，如果填0，则不限制血量。" placement="top">
									<el-input-number style="width: 200px" v-model="shark.rule.zxz_minHp" :min="0"
										:max="999999" :controls="false" placeholder="默认10"
										:disabled="!shark.rule.zxz_enable">
										<template #suffix>
											<span>万</span>
										</template>
									</el-input-number>
								</el-tooltip>
							</el-form-item>
							<el-form-item label="监测间隔:">
								<el-input-number style="width: 200px" v-model="shark.rule.zxz_sleep" :min="2"
									:max="999999" :controls="false" placeholder="默认60" @blur="handlezxzSleepBlur"
									:disabled="!shark.rule.zxz_enable">
									<template #suffix>
										<span>秒</span>
									</template>
								</el-input-number>
							</el-form-item>
						</el-form>
					</el-tab-pane>
					<!-- 新增：换装页签 -->
					<el-tab-pane name="equip" v-if="shark.rule.zxz_choice === '2'">
						<template #label>
							<span>
								<i>🪄</i>
								换装
							</span>
						</template>
						<el-form @submit.prevent>
							<el-form-item label="启用换装:">
								<el-checkbox v-model="shark.rule.zxz_qiyong" label="是"
									:disabled="!shark.rule.zxz_enable" />
							</el-form-item>
							<el-form-item label="换装模式:" v-if="shark.rule.zxz_qiyong">
								<el-radio-group v-model="shark.rule.zxz_equip_mode" :disabled="!shark.rule.zxz_enable">
									<el-radio :label="1">战前换装</el-radio>
									<el-radio :label="2">活动期间换装</el-radio>
								</el-radio-group>
								<el-tooltip placement="top">
									<template #content>
										此模式只影响面板显示<br>
									</template>
									<span
										style="margin-left: 5px; color: #409eff; cursor: help; font-weight: bold;">?</span>
								</el-tooltip>
							</el-form-item>
							<el-form-item label="只换装备，不换灵宝:" v-if="shark.rule.zxz_qiyong">
								<el-checkbox v-model="shark.rule.zxz_onlyEquip" label="是"
									:disabled="!shark.rule.zxz_enable" />
							</el-form-item>
							<el-form-item label="补血前脱光:" v-if="shark.rule.zxz_qiyong">
								<el-checkbox v-model="shark.rule.zxz_down" label="是"
									:disabled="!shark.rule.zxz_enable" />
							</el-form-item>
							<el-form-item label="并发数:" v-if="shark.rule.zxz_qiyong">
								<el-input-number style="width: 200px" v-model="shark.rule.zxz_concurrency" :min="1"
									:max="6" :step="1" :controls="true" :disabled="!shark.rule.zxz_enable" />
								<el-tooltip placement="top">
									<template #content>
										换装/脱装等操作的并行任务数<br>
										值越大越快但可能导致操作频繁<br>
									</template>
									<span
										style="margin-left: 5px; color: #409eff; cursor: help; font-weight: bold;">?</span>
								</el-tooltip>
							</el-form-item>
							<el-form-item label="" v-if="shark.rule.zxz_qiyong">
								<div style="width:100%; display:flex; flex-direction:column; gap:12px;">
									<div style="display:flex; gap:8px; align-items:center; flex-wrap:wrap;">
										<el-button type="primary" size="mini" :disabled="!shark.rule.zxz_enable"
											@click="zxz_addEquipCard">新增配置</el-button>
										<el-button type="success" size="mini" :loading="zxz_savingEquipCards"
											:disabled="!shark.rule.zxz_enable || !zxz_canSaveEquipCards || zxz_savingEquipCards"
											@click="zxz_saveEquipCards">保存</el-button>
									</div>
									<el-empty v-if="zxz_equipCards.length === 0" description="暂无换装配置，请点击新增配置"
										:image-size="72" />
									<div v-else style="display:flex; flex-wrap:wrap; gap:12px; align-items:flex-start;">
										<el-card v-for="(card, idx) in zxz_equipCards" :key="card.id" shadow="never"
											style="width:360px; max-width:100%;">
											<template #header>
												<div
													style="display:flex; justify-content:space-between; align-items:center; gap:8px;">
													<div style="display:flex; align-items:center; gap:8px;">
														<el-badge :value="idx + 1" type="primary" />
														<span>换装配置</span>
													</div>
													<el-button type="danger" size="mini"
														:disabled="!shark.rule.zxz_enable"
														@click="() => zxz_removeEquipCard(idx)">删除</el-button>
												</div>
											</template>
											<div style="display:flex; flex-direction:column; gap:12px;">
												<el-input v-model="card.name" placeholder="请输入配置名"
													:disabled="!shark.rule.zxz_enable">
												</el-input>
												<el-select v-model="card.team" placeholder="请选择队伍"
													:disabled="!shark.rule.zxz_enable"
													@change="(value) => zxz_handleEquipCardTeamChange(value, idx)">
													<el-option v-for="item in zxz_equipTeamOptions" :key="item.value"
														:label="item.label" :value="item.value" />
												</el-select>
												<el-input v-model="card.statusText" readonly placeholder="请先选择队伍并点击加载"
													:disabled="!shark.rule.zxz_enable" style="width:100%;">
													<template #append>
														<el-button type="primary" size="mini" :loading="card.loading"
															:disabled="!shark.rule.zxz_enable || card.loading"
															@click="() => zxz_loadEquipCard(idx)">加载</el-button>
													</template>
												</el-input>
											</div>
										</el-card>
									</div>
								</div>
							</el-form-item>
						</el-form>
					</el-tab-pane>
					<el-tab-pane name="auto">
						<template #label>
							<span>
								<i>⚔️</i>
								自动攻击
							</span>
						</template>
						<el-form @submit.prevent>
							<el-form-item label="是否自动攻击:">
								<el-checkbox v-model="shark.rule.zxz_autoAttack" label="是"
									:disabled="!shark.rule.zxz_enable" />
							</el-form-item>
							<el-form-item label="队伍一无补血次数后，不打诛仙剑:" v-if="shark.rule.zxz_autoAttack">
								<el-checkbox v-model="shark.rule.zxz_noAttackTeam1" label="是"
									:disabled="!shark.rule.zxz_enable" />
							</el-form-item>
							<el-form-item label="未配置时取默认顺序:" v-if="shark.rule.zxz_autoAttack">
								<el-checkbox v-model="shark.rule.zxz_defaultOrder" label="是"
									:disabled="!shark.rule.zxz_enable" />
							</el-form-item>
							<el-card shadow="never" style="margin-top:8px;" v-if="shark.rule.zxz_autoAttack">
								<template #header>
									<div style="display:flex;justify-content:space-between;align-items:center;">
										<span>攻击顺序配置</span>
										<el-button type="primary" size="mini" :disabled="!shark.rule.zxz_enable"
											@click="zxz_addAttackConfig">添加配置</el-button>
									</div>
								</template>
								<div style="display:flex; flex-wrap:wrap; gap:12px; align-items:flex-start;">
									<el-card v-for="(_, idx) in shark.rule.zxz_attackOrders" :key="'atk-panel-' + idx"
										shadow="never" style="width:360px; max-width:100%;">
										<template #header>
											<div style="display:flex;justify-content:space-between;align-items:center;">
												<span>配置 {{ idx + 1 }}</span>
												<el-button v-if="idx > 0" type="danger" size="mini"
													@click="zxz_removeAttackConfig(idx)">删除</el-button>
											</div>
										</template>
										<el-form-item label="诛仙队伍:">
											<el-select v-model="shark.rule.zxz_attackTeams[idx]" multiple clearable
												:disabled="!shark.rule.zxz_enable" placeholder="请选择队伍"
												@change="(val) => zxz_handleAttackTeamsChange(val, idx)">
												<el-option label="队伍一" :value="1"></el-option>
												<el-option label="队伍二" :value="2"></el-option>
												<el-option label="队伍三" :value="3"></el-option>
											</el-select>
										</el-form-item>
										<el-form-item label="启用换装:">
											<el-switch v-model="shark.rule.zxz_attackEquipEnable[idx]"
												:disabled="!shark.rule.zxz_enable"
												@change="(val) => zxz_handleAttackEquipEnableChange(val, idx)" />
										</el-form-item>
										<el-form-item label="换装方案:" v-if="shark.rule.zxz_attackEquipEnable[idx]">
											<el-select v-model="shark.rule.zxz_attackEquipCardId[idx]" multiple
												clearable filterable
												:disabled="!shark.rule.zxz_enable || !shark.rule.zxz_attackEquipEnable[idx]"
												placeholder="请选择换装方案（每队伍最多选一个）"
												@change="(val) => zxz_handleAttackEquipCardIdChange(val, idx)">
												<el-option v-for="opt in zxz_getAttackEquipCardOptions(idx)"
													:key="opt.value" :label="opt.label" :value="opt.value" />
											</el-select>
										</el-form-item>
										<el-form-item label="仙阵等级:">
											<el-input v-model="shark.rule.zxz_formationLevel[idx]" clearable
												:disabled="!shark.rule.zxz_enable" placeholder="请输入仙阵等级，例如：1-25"
												@input="(v) => zxz_handleFormationLevelInput(v, idx)" />
										</el-form-item>
										<el-form-item label="攻击顺序:">
											<el-select v-model="shark.rule.zxz_attackOrders[idx]" multiple clearable
												:disabled="!shark.rule.zxz_enable" placeholder="请选择攻击顺序"
												@change="(val) => zxz_handleAttackOrderChange(val, idx)">
												<el-option label="戮仙（左）" :value="2"></el-option>
												<el-option label="陷仙（右）" :value="3"></el-option>
												<el-option label="绝仙（上）" :value="1"></el-option>
												<el-option label="诛仙（中）" :value="4"></el-option>
											</el-select>
										</el-form-item>
									</el-card>
								</div>
							</el-card>
						</el-form>
					</el-tab-pane>
				</el-tabs>
			</el-tab-pane>
			<el-tab-pane label="牧野" name="pastoral-battle">
				<el-switch v-model="shark.rule.myzb_enable" size="large" active-text="启用" inactive-text="禁用"
					active-color="#13ce66" inactive-color="#ff4949" :width="120" />
				<el-tabs v-model="myzb_activeTab" :disabled="!shark.rule.myzb_enable">
					<el-form label-width="auto" :disabled="!shark.rule.myzb_enable">
						<el-form-item label="自动操作:">
							<div style="display: flex; flex-direction: column; gap: 8px;">
								<el-checkbox v-model="shark.rule.myzb_auto_sign" label="自动报名"
									:disabled="!shark.rule.myzb_enable" />
								<el-checkbox v-model="shark.rule.myzb_auto_up" label="自动上阵"
									:disabled="!shark.rule.myzb_enable" />
								<el-checkbox v-model="shark.rule.myzb_auto_get" label="自动领取奖励"
									:disabled="!shark.rule.myzb_enable" />
							</div>
						</el-form-item>
						<el-form-item label="参与方式:" v-if="shark.rule.myzb_auto_up">
							<el-select v-model="shark.rule.myzb_choice" placeholder="请选择参与方式"
								:disabled="!shark.rule.myzb_enable">
								<el-option label="按守卫战力高低自动上阵" value="1" />
								<el-option label="手动配置守卫上阵" value="2" />
							</el-select>
						</el-form-item>
						<el-form-item label="上阵队伍:" v-if="shark.rule.myzb_choice === '2' && shark.rule.myzb_auto_up">
							<el-input v-model="shark.rule.myzb_heroList" placeholder="例如：1,2,3,4;9,10,11;12,13,14"
								@input="myzb_handleHeroListInput" @blur="myzb_handleHeroListBlur"
								:disabled="!shark.rule.myzb_enable">
								<template #append>
									<el-button type="primary" size="mini" :loading="loadingStates.myzb_heroList"
										@click="() => myzb_loadHeroList()">加载</el-button>
								</template>
							</el-input>
						</el-form-item>
						<el-form-item label="言灵配置:" v-if="shark.rule.myzb_choice === '2' && shark.rule.myzb_auto_up">
							<el-input v-model="shark.rule.myzb_yanling" placeholder="例如：101;102;103"
								@input="handleYanlingInput('myzb_yanling')" @blur="handleYanlingBlur('myzb_yanling')"
								:disabled="!shark.rule.myzb_enable" style="width: 95%">
							</el-input>
							<el-tooltip placement="top">
								<template #content>
									应龙101，凤凰102，鲲鹏103，诸怀104，涂山105，白泽106。<br>
									用英文分号隔开。<br>
								</template>
								<span
									style="margin-left: 5px; color: #409eff; cursor: help; font-weight: bold;">?</span>
							</el-tooltip>
						</el-form-item>
						<el-form-item label="显示预览:" v-if="shark.rule.myzb_choice === '2' && shark.rule.myzb_auto_up">
							<el-checkbox v-model="shark.rule.myzb_showPreview" label="显示队伍配置预览"
								:disabled="!shark.rule.myzb_enable" />
						</el-form-item>
						<!-- 队伍配置展示 -->
						<div
							v-if="shark.rule.myzb_heroList && shark.rule.myzb_showPreview && shark.rule.myzb_choice === '2' && shark.rule.myzb_auto_up">
							<el-card shadow="hover">
								<template #header>
									<span>🛡️ 队伍配置预览</span>
								</template>
								<div v-for="team in MYZB_TEAM_CONFIG" :key="team.key">
									{{ team.name }}({{ myzb_teamCounts[team.key] }})：
									<template v-if="myzb_hasHeroes[team.key]">
										<el-tag v-for="(hero, index) in myzb_teamConfig[team.key]"
											:key="`${team.key}-${index}`"
											:closable="!shark.rule.myzb_enable ? false : true"
											@close="myzb_removeHero(team.key, index)" :type="team.type"
											:draggable="shark.rule.myzb_enable"
											@dragstart="myzb_handleDragStart($event, team.key, index)" @dragover.prevent
											@drop="myzb_handleDrop($event, team.key, index)" style="margin-left: 2px;">
											{{ hero }}
										</el-tag>
									</template>
									<span v-else style="margin-left: 2px;"></span>
								</div>
							</el-card>
						</div>
						<el-form-item label="紫霄天藏兑换:">
							<el-select v-model="shark.rule.myzb_zxtc_exc" placeholder="请选择" multiple clearable
								:disabled="!shark.rule.myzb_enable">
								<el-option v-for="item in myzb_yxbg_shopList[0].goods" :key="item.value"
									:label="item.name" :value="item.value" />
							</el-select>
						</el-form-item>
						<el-form-item label="玄光秘阁兑换:">
							<el-select v-model="shark.rule.myzb_xgmg_exc" placeholder="请选择" multiple clearable
								:disabled="!shark.rule.myzb_enable">
								<el-option v-for="item in myzb_yxbg_shopList[1].goods" :key="item.value"
									:label="item.name" :value="item.value" />
							</el-select>
						</el-form-item>
						<el-form-item label="青冥宝斋兑换:">
							<el-select v-model="shark.rule.myzb_qmbz_exc" placeholder="请选择" multiple clearable
								:disabled="!shark.rule.myzb_enable">
								<el-option v-for="item in myzb_yxbg_shopList[2].goods" :key="item.value"
									:label="item.name" :value="item.value" />
							</el-select>
						</el-form-item>
						<el-form-item label="监测时间间隔:">
							<el-input-number style="width: 200px" v-model="shark.rule.myzb_sleep_set" :min="1"
								:max="999999" :controls="false" placeholder="默认60" @blur="handlemyzbSleepBlur"
								:disabled="!shark.rule.myzb_enable">
								<template #suffix>
									<span>分</span>
								</template>
							</el-input-number>
						</el-form-item>
					</el-form>
				</el-tabs>
			</el-tab-pane>
			<el-tab-pane label="催更" name="donate">
				<div v-if="isLicenseOk && showStarryBg"
					style="position: relative; z-index: 1; text-align: center; padding: 60px 20px;">
					<div style="margin-bottom: 40px;">
						<div
							style="width: 150px; height: 150px; background: linear-gradient(135deg, #9b59b6 0%, #8e44ad 50%, #9b59b6 100%); border-radius: 50%; display: flex; align-items: center; justify-content: center; margin: 0 auto 30px; font-size: 80px; box-shadow: 0 10px 40px rgba(155, 89, 182, 0.5), inset 0 -5px 20px rgba(0, 0, 0, 0.2), inset 0 5px 20px rgba(255, 255, 255, 0.3); position: relative; overflow: hidden;">
							<div
								style="position: absolute; top: 0; left: -100%; width: 50%; height: 100%; background: linear-gradient(90deg, transparent, rgba(255, 255, 255, 0.4), transparent); animation: crown-shine 3s ease-in-out infinite;">
							</div>
							👑
						</div>
						<div
							style="font-size: 48px; font-weight: 700; color: #ffd700; text-shadow: 0 0 20px rgba(255, 215, 0, 0.8), 0 2px 10px rgba(0, 0, 0, 0.3); margin-bottom: 20px;">
							{{ getVipName(licenseLv) }}</div>
						<h2
							style="color: #fff; margin-bottom: 16px; font-size: 32px; font-weight: 700; text-shadow: 0 2px 10px rgba(0, 0, 0, 0.3);">
							感谢您的支持</h2>
						<p
							style="margin-bottom: 12px; font-size: 18px; color: rgba(255, 255, 255, 0.9); line-height: 1.8;">
							可享用所有魔法池相关定制插件</p>
						<p style="font-size: 16px; color: rgba(255, 255, 255, 0.7); font-style: italic;">如有定制需求请联系插件作者
						</p>
						<div style="margin-top: 12px;">
							<el-button size="small" @click="showStarryBg = !showStarryBg"
								:type="showStarryBg ? 'warning' : 'info'">
								{{ showStarryBg ? '关闭星空背景' : '开启星空背景' }}
							</el-button>
						</div>
					</div>
				</div>
				<!-- 图片对话框 -->
				<el-dialog v-model="showImageDialog" width="90%" center>
					<div style="text-align: center; padding: 0;  max-width: 400px; margin: 0 auto;">
						<img src="https://www.shark5.cn/uploads/pic001.jpg" alt="微信打赏码" @error="onImageError"
							style="width: 100%; height: auto; display: block;" />
					</div>
				</el-dialog>
				<div v-if="!isLicenseOk || !showStarryBg" style="margin: 40px 20px; text-align: center;">
					<div class="vip-license-card">
						<div class="license-header">
							<span style="font-size: 24px;">🔑</span>
							<span style="font-size: 20px; font-weight: 600;">授权激活</span>
						</div>

						<el-form-item>
							<el-input v-model="shark.rule.license" placeholder="请输入授权码" size="large" />
						</el-form-item>
						<div class="license-divider">
							<span>或</span>
						</div>
						<el-button type="success" size="large" @click="showImageDialog = true" class="donate-btn">
							<span style="font-size: 18px;">💰</span>
							<span style="margin-left: 8px;">微信打赏码</span>
						</el-button>
						<div style="margin-top: 12px;">
							<el-button size="small" @click="showStarryBg = !showStarryBg"
								:type="showStarryBg ? 'warning' : 'info'">
								{{ showStarryBg ? '关闭星空背景' : '开启星空背景' }}
							</el-button>
						</div>
					</div>
					<div class="contact-info">
						<div class="contact-item">
							<span>60永久享用所有魔法池相关定制插件</span>
						</div>
						<div class="contact-item">
							<span>售后QQ群: <strong>1038460085</strong>，加群备注：授权</span>
						</div>
						<div class="contact-item">
							<span>微信小程序: <strong>shark助手</strong></span>
						</div>
						<div class="contact-item">
							<span>付款后凭付款截图联系作者充值积分</span>
						</div>
						<div v-if="licenseId > 0" style="margin-top: 10px; text-align: center;">
							<el-button size="small" @click="handleRevokeLicense" type="danger">
								放弃授权
							</el-button>
						</div>
					</div>
				</div>
			</el-tab-pane>
		</el-tabs>
	</div>
</template>

<style>
.yz-leave-confirm-box .el-message-box__btns .el-button {
	font-size: 16px !important;
	padding: 12px 24px !important;
	height: auto !important;
	min-width: 90px !important;
}

/* VIP 星空主题深度美化 */
.vip-theme {
	color: #e0e0e0 !important;
	--el-text-color-regular: #e0e0e0;
	--el-text-color-primary: #ffffff;
	--el-border-color: rgba(255, 255, 255, 0.2);
	--el-border-color-light: rgba(255, 255, 255, 0.1);
	--el-fill-color-blank: rgba(255, 255, 255, 0.05);
	--el-bg-color: rgba(30, 20, 50, 0.5);
	--el-bg-color-overlay: rgba(40, 25, 70, 0.9);
	--el-mask-color: rgba(0, 0, 0, 0.6);
}

.vip-theme .el-form-item__label,
.vip-theme .el-radio__label,
.vip-theme .el-checkbox__label,
.vip-theme .el-switch__label {
	color: #f0f0f0 !important;
	font-weight: 500;
}

.vip-theme .el-checkbox__inner,
.vip-theme .el-radio__inner {
	background-color: rgba(255, 255, 255, 0.1) !important;
	border-color: rgba(255, 255, 255, 0.3) !important;
}

.vip-theme .el-checkbox__input.is-checked .el-checkbox__inner,
.vip-theme .el-radio__input.is-checked .el-radio__inner {
	background-color: #8e44ad !important;
	border-color: #9b59b6 !important;
}

.vip-theme .el-checkbox__input.is-checked+.el-checkbox__label,
.vip-theme .el-radio__input.is-checked+.el-radio__label {
	color: #ffd700 !important;
}

.vip-theme .el-switch.is-checked .el-switch__core {
	background-color: #8e44ad !important;
	border-color: #9b59b6 !important;
}

.vip-theme .el-input__wrapper,
.vip-theme .el-textarea__inner {
	background-color: rgba(255, 255, 255, 0.08) !important;
	border-radius: 8px !important;
	box-shadow: 0 0 0 1px rgba(255, 255, 255, 0.15) inset !important;
	color: #fff !important;
	transition: all 0.3s ease;
}

.vip-theme .el-input__wrapper:hover,
.vip-theme .el-textarea__inner:hover,
.vip-theme .el-input__wrapper.is-focus,
.vip-theme .el-textarea__inner:focus {
	background-color: rgba(255, 255, 255, 0.15) !important;
	box-shadow: 0 0 0 1px rgba(155, 89, 182, 0.8) inset !important;
}

.vip-theme .el-input__inner,
.vip-theme .el-textarea__inner {
	color: #fff !important;
}

.vip-theme .el-input__inner::placeholder,
.vip-theme .el-textarea__inner::placeholder {
	color: rgba(255, 255, 255, 0.4) !important;
}

.vip-theme .el-tabs__item {
	color: rgba(255, 255, 255, 0.6) !important;
	transition: all 0.3s ease;
	font-size: 15px;
	padding: 0 20px !important;
}

.vip-theme .el-tabs__item:hover {
	color: rgba(255, 255, 255, 0.9) !important;
}

.vip-theme .el-tabs__item.is-active {
	color: #ffd700 !important;
	text-shadow: 0 0 10px rgba(255, 215, 0, 0.5);
	font-weight: bold;
	transform: scale(1.05);
}

.vip-theme .el-tabs__nav-wrap::after {
	background-color: rgba(255, 255, 255, 0.1);
}

.vip-theme .el-card {
	background: rgba(40, 20, 60, 0.6) !important;
	border: 1px solid rgba(255, 255, 255, 0.1) !important;
	backdrop-filter: blur(12px);
	-webkit-backdrop-filter: blur(12px);
	border-radius: 12px !important;
	box-shadow: 0 8px 32px rgba(0, 0, 0, 0.2) !important;
	margin-bottom: 20px !important;
}

.vip-theme .el-card+.el-form-item,
.vip-theme .el-card+.el-card {
	margin-top: 20px !important;
}

.vip-theme .el-card__header {
	border-bottom: 1px solid rgba(255, 255, 255, 0.1) !important;
	color: #fff !important;
	font-weight: bold;
}

.vip-theme .el-card__body {
	color: #e0e0e0 !important;
}

.vip-theme .el-table,
.vip-theme .el-table tr,
.vip-theme .el-table th.el-table__cell,
.vip-theme .el-table td.el-table__cell {
	background-color: transparent !important;
	border-bottom: 1px solid rgba(255, 255, 255, 0.05) !important;
	color: #e0e0e0 !important;
}

.vip-theme .el-table {
	background: rgba(30, 15, 50, 0.5) !important;
	border-radius: 8px;
	overflow: hidden;
}

.vip-theme .el-table::before {
	display: none;
}

.vip-theme .el-table--enable-row-hover .el-table__body tr:hover>td.el-table__cell {
	background-color: rgba(255, 255, 255, 0.1) !important;
}

.vip-theme .el-dialog {
	background: rgba(40, 25, 70, 0.9) !important;
	backdrop-filter: blur(16px);
	border: 1px solid rgba(255, 255, 255, 0.1);
	border-radius: 16px !important;
	box-shadow: 0 15px 50px rgba(0, 0, 0, 0.5) !important;
}

.vip-theme .el-dialog__title {
	color: #fff !important;
	font-weight: bold;
}

.vip-theme .el-button--primary {
	background: linear-gradient(135deg, #8e44ad 0%, #9b59b6 100%) !important;
	border: none !important;
	box-shadow: 0 4px 15px rgba(142, 68, 173, 0.4) !important;
	transition: all 0.3s ease;
}

.vip-theme .el-button--primary:hover {
	background: linear-gradient(135deg, #9b59b6 0%, #ab6ac6 100%) !important;
	box-shadow: 0 6px 20px rgba(142, 68, 173, 0.6) !important;
	transform: translateY(-1px);
}

.vip-theme p,
.vip-theme span,
.vip-theme label,
.vip-theme div:not(.el-):not(.star):not(.lake-light):not(.el-tabs__active-bar):not(.el-tag) {
	color: inherit;
}

.vip-theme .el-form-item {
	margin-bottom: 20px;
}

.vip-theme .el-tabs__active-bar {
	background-color: #ffd700;
	box-shadow: 0 0 8px rgba(255, 215, 0, 0.6);
}

.vip-theme .el-select-dropdown {
	background: rgba(40, 25, 70, 0.95) !important;
	border: 1px solid rgba(255, 255, 255, 0.1) !important;
	backdrop-filter: blur(12px);
}

.vip-theme .el-select-dropdown__item {
	color: #e0e0e0 !important;
}

.vip-theme .el-select-dropdown__item.hover,
.vip-theme .el-select-dropdown__item:hover {
	background-color: rgba(255, 255, 255, 0.1) !important;
}

.vip-theme .el-select-dropdown__item.selected {
	color: #ffd700 !important;
	font-weight: bold !important;
	background-color: rgba(155, 89, 182, 0.3) !important;
}

.vip-theme .el-tag {
	color: #ffffff !important;
	background-color: rgba(155, 89, 182, 0.4) !important;
	border-color: rgba(155, 89, 182, 0.8) !important;
}

.vip-theme .el-tag.el-tag--success {
	background-color: rgba(103, 194, 58, 0.3) !important;
	border-color: rgba(103, 194, 58, 0.8) !important;
}

.vip-theme .el-tag.el-tag--warning {
	background-color: rgba(230, 162, 60, 0.3) !important;
	border-color: rgba(230, 162, 60, 0.8) !important;
}

.vip-theme .el-tag.el-tag--danger {
	background-color: rgba(245, 108, 108, 0.3) !important;
	border-color: rgba(245, 108, 108, 0.8) !important;
}

.vip-theme .el-tag .el-tag__close {
	color: #ffffff !important;
}

.vip-theme .el-tag .el-tag__close:hover {
	background-color: rgba(255, 255, 255, 0.3) !important;
}

.vip-license-card {
	background: rgba(30, 30, 30, 0.6) !important;
	border: 1px solid rgba(255, 255, 255, 0.15) !important;
	border-radius: 16px !important;
	padding: 30px 25px !important;
	margin-bottom: 30px !important;
	backdrop-filter: blur(12px);
	box-shadow: 0 10px 40px rgba(0, 0, 0, 0.3);
	width: 100%;
	box-sizing: border-box;
}

.vip-license-card .license-header {
	display: flex;
	align-items: center;
	justify-content: center;
	gap: 12px;
	margin-bottom: 25px;
	color: #f0f0f0;
}

.vip-license-card .license-divider {
	position: relative;
	text-align: center;
	margin: 25px 0;
}

.vip-license-card .license-divider::before {
	content: '';
	position: absolute;
	top: 50%;
	left: 10%;
	width: 80%;
	height: 1px;
	background: linear-gradient(90deg, transparent, rgba(255, 255, 255, 0.2), transparent);
}

.vip-license-card .license-divider span {
	position: relative;
	background: rgba(30, 30, 30, 0.6);
	padding: 0 15px;
	color: rgba(255, 255, 255, 0.5);
	font-size: 13px;
}

.vip-license-card .donate-btn {
	width: 100%;
	height: 50px !important;
	font-size: 16px !important;
	background: linear-gradient(135deg, #27ae60 0%, #2ecc71 100%) !important;
	border: none !important;
	border-radius: 10px !important;
	box-shadow: 0 4px 15px rgba(39, 174, 96, 0.4) !important;
	transition: all 0.3s ease;
}

.vip-license-card .donate-btn:hover {
	transform: translateY(-2px);
	box-shadow: 0 8px 25px rgba(39, 174, 96, 0.5) !important;
	background: linear-gradient(135deg, #2ecc71 0%, #58d68d 100%) !important;
}

.contact-info {
	background: rgba(30, 30, 30, 0.6) !important;
	border-radius: 12px;
	padding: 20px 25px;
	text-align: left;
	width: 100%;
	box-sizing: border-box;
}

.contact-info .contact-item {
	display: flex;
	align-items: flex-start;
	gap: 12px;
	margin-bottom: 14px;
	color: #ffffff;
	font-size: 14px;
	line-height: 1.5;
}

.contact-info .contact-item:last-child {
	margin-bottom: 0;
}

.contact-info .contact-icon {
	font-size: 16px;
	flex-shrink: 0;
	margin-top: 2px;
}

.contact-info .contact-item strong {
	color: #ffd700;
	font-weight: 600;
}

@keyframes crown-glow {

	0%,
	100% {
		box-shadow: 0 10px 40px rgba(155, 89, 182, 0.5), inset 0 -5px 20px rgba(0, 0, 0, 0.2), inset 0 5px 20px rgba(255, 255, 255, 0.3);
	}

	50% {
		box-shadow: 0 10px 60px rgba(155, 89, 182, 0.8), inset 0 -5px 20px rgba(0, 0, 0, 0.2), inset 0 5px 20px rgba(255, 255, 255, 0.3);
	}
}

@keyframes crown-shine {
	0% {
		left: -100%;
	}

	20%,
	100% {
		left: 200%;
	}
}

.lake-light {
	position: absolute;
	border-radius: 50%;
	background: radial-gradient(ellipse at center, rgba(255, 255, 255, 0.3) 0%, transparent 70%);
	pointer-events: none;
}

.star {
	position: absolute;
	background: #fff;
	border-radius: 50%;
	box-shadow: 0 0 6px 2px rgba(255, 255, 255, 0.3);
	pointer-events: none;
}

.star::before {
	content: '';
	position: absolute;
	top: 50%;
	left: -2px;
	width: 100%;
	height: 2px;
	background: linear-gradient(90deg, transparent, rgba(255, 255, 255, 0.8), transparent);
	transform: translateY(-50%);
}

.star::after {
	content: '';
	position: absolute;
	left: 50%;
	top: -2px;
	width: 2px;
	height: 100%;
	background: linear-gradient(180deg, transparent, rgba(255, 255, 255, 0.8), transparent);
	transform: translateX(-50%);
}

.star-1 {
	top: 8%;
	left: 15%;
	width: 3px;
	height: 3px;
	animation: twinkle 2s ease-in-out infinite;
}

.star-2 {
	top: 12%;
	left: 45%;
	width: 2px;
	height: 2px;
	animation: twinkle 1.5s ease-in-out infinite 0.3s;
}

.star-3 {
	top: 5%;
	left: 75%;
	width: 4px;
	height: 4px;
	animation: twinkle 2.5s ease-in-out infinite 0.7s;
}

.star-4 {
	top: 20%;
	left: 25%;
	width: 2px;
	height: 2px;
	animation: twinkle 1.8s ease-in-out infinite 0.5s;
}

.star-5 {
	top: 15%;
	left: 85%;
	width: 3px;
	height: 3px;
	animation: twinkle 2.2s ease-in-out infinite 1s;
}

.star-6 {
	top: 25%;
	left: 55%;
	width: 2px;
	height: 2px;
	animation: twinkle 1.6s ease-in-out infinite 0.2s;
}

.star-7 {
	top: 8%;
	left: 35%;
	width: 3px;
	height: 3px;
	animation: twinkle 2.3s ease-in-out infinite 0.8s;
}

.star-8 {
	top: 30%;
	left: 10%;
	width: 2px;
	height: 2px;
	animation: twinkle 1.9s ease-in-out infinite 0.4s;
}

.star-9 {
	top: 22%;
	left: 70%;
	width: 4px;
	height: 4px;
	animation: twinkle 2.1s ease-in-out infinite 1.2s;
}

.star-10 {
	top: 35%;
	left: 40%;
	width: 2px;
	height: 2px;
	animation: twinkle 1.7s ease-in-out infinite 0.6s;
}

.star-11 {
	top: 18%;
	left: 60%;
	width: 3px;
	height: 3px;
	animation: twinkle 2.4s ease-in-out infinite 0.9s;
}

.star-12 {
	top: 10%;
	left: 92%;
	width: 2px;
	height: 2px;
	animation: twinkle 1.4s ease-in-out infinite 0.1s;
}

@keyframes twinkle {

	0%,
	100% {
		opacity: 0.3;
		transform: scale(1);
	}

	50% {
		opacity: 1;
		transform: scale(1.5);
		box-shadow: 0 0 10px 4px rgba(255, 255, 255, 0.6);
	}
}
</style>
