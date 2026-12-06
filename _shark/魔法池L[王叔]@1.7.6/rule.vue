<script setup>
import { inject, ref, computed, watch, onMounted, reactive } from 'vue';
const shark = inject('shark');
import { ElMessage, ElMessageBox } from 'element-plus';
/**
 * 加载临时授权码
 * @returns {Promise<void>} 无返回值，成功后写入 shark.rule.license
 */
const loadTempLicense = async () => {
	try {
		const ret = await shark.invoke('getTempLicense');
		if (ret && ret.license) {
			if (ret.license.indexOf("获取失败") === -1) {
				shark.rule.license = ret.license;
				ElMessage.success('临时授权码已加载');
				shark.rule.tempLicense += 1;
			} else {
				ElMessage.error(ret.license);
			}
		} else {
			ElMessage.error('未获取到临时码');
		}
	} catch (err) {
		if (err.errmsg)
			ElMessage.error(err.errmsg);
		else
			ElMessage.error('加载临时码失败');
	}
};
const handlePlantXuanyuanChange1 = () => {
	if (!shark.rule.plant_xuanyuan_plant1 && !shark.rule.plant_xuanyuan_plant2) {
		shark.rule.plant_xuanyuan = false;
	}
};
const handlePlantXuanyuanChange = () => {
	shark.rule.plant_xuanyuan_plant1 = shark.rule.plant_xuanyuan;
	shark.rule.plant_xuanyuan_plant2 = shark.rule.plant_xuanyuan;
};
const updateLogs = ref([
	{
		version: 'v1.7.6',
		date: '2026-4-19',
		items: [
			'竞技场：优化自动切换队伍逻辑',
			'竞技场：优化每月1号，每日礼包领取逻辑',
			'诛仙阵：添加只换装备选项',
			'诛仙阵：添加队伍1无补血次数时不攻击诛仙阵逻辑',
		]
	}, {
		version: 'v1.7.5',
		date: '2026-4-17',
		items: [
			'修复远征自定义卡级问题',
			'修复仙府秘藏报错',
			'优化授权用户每日任务领取逻辑',
		]
	}, {
		version: 'v1.7.4',
		date: '2026-4-9',
		items: [
			'vip：添加至臻赠礼功能',
		]
	}, {
		version: 'v1.7.3',
		date: '2026-4-7',
		items: [
			'修复竞技场每日礼包领取问题',
			'远征优化卡级选项',
			'远征新增是否单飞选项',
		]
	}, {
		version: 'v1.7.2',
		date: '2026-3-21',
		items: [
			'会员功能添加竞技场月底自动切换阵容功能',
			'公共功能添加精金活动',
		]
	}, {
		version: 'v1.7.1',
		date: '2026-3-13',
		items: [
			'修复玄元种植周期不准的问题',
		]
	}, {
		version: 'v1.7.0',
		date: '2026-3-12',
		items: [
			'神铸灵宝新增完成每日任务选项',
		]
	}, {
		version: 'v1.6.9',
		date: '2026-3-2',
		items: [
			'玄元种植新增当期榜单最后一天补种高级玄元种子功能',
			'修复恶意刷永久授权的bug',
		]
	}, {
		version: 'v1.6.8',
		date: '2026-2-28',
		items: [
			'玄元种植新增间隔一期种植配置，可手动选择单期种还是双期种',
			'PS:今天(2026-2-28)为玄元榜周期-双期，单双周期有在日志中体现',
		]
	}, {
		version: 'v1.6.7',
		date: '2026-2-25',
		items: [
			'仙府秘藏增加领取累积积分奖励功能',
		]
	}, {
		version: 'v1.6.6',
		date: '2026-2-24',
		items: [
			'家族战面板添加家族排名',
			'优化诛仙阵攻击逻辑',
		]
	}, {
		version: 'v1.6.5',
		date: '2026-2-12',
		items: [
			'神铸灵宝添加[到达上限后只进行免费抽奖]选项',
			'新增灵宝：葫芦'
		]
	}, {
		version: 'v1.6.4',
		date: '2026-1-29',
		items: [
			'大富翁兑换规则增加清空选项',
		]
	}, {
		version: 'v1.6.3',
		date: '2026-1-29',
		items: [
			'修复牧野言灵上阵',
			'由于言灵只能上阵一个队伍，所以在言灵未上阵任何队伍时，插件上阵队伍1，如果言灵已手动上阵，插件不会自动上阵其他队伍。',
		]
	}, {
		version: 'v1.6.2',
		date: '2026-1-27',
		items: [
			'修复魔法池玄元种植bug。',
		]
	}, {
		version: 'v1.6.1',
		date: '2026-1-26',
		items: [
			'修复魔法池种植秒熟不选时报错的问题。',
		]
	}, {
		version: 'v1.6.0',
		date: '2026-1-21',
		items: [
			'添加(VIP)功能：自动刷新|购买|放生1000气韵抵扣的守卫。',
			'修复魔法池种植bug。',
		]
	}, {
		version: 'v1.5.8',
		date: '2026-1-16',
		items: [
			'修复【未配置时取默认攻击顺序】开关不生效的问题。'
		]
	}, {
		version: 'v1.5.7',
		date: '2026-1-16',
		items: [
			'添加(VIP)诛仙换装保护机制，避免装备脱下后宝石被卸。'
		]
	}, {
		version: 'v1.5.6',
		date: '2026-1-15',
		items: [
			'添加(VIP)诛仙阵未配置攻击顺序时，是否取默认顺序功能。'
		]
	}, {
		version: 'v1.5.5',
		date: '2026-1-15',
		items: [
			'添加诛仙阵言灵自动切换功能'
		]
	}, {
		version: 'v1.5.4',
		date: '2026-1-3',
		items: [
			'修复竞技场礼包不领取的问题',
		]
	}, {
		version: 'v1.5.3',
		date: '2026-1-1',
		items: [
			'修复不打试炼塔的问题',
		]
	}, {
		version: 'v1.5.2',
		date: '2025-12-28',
		items: [
			'添加试炼塔、通天塔、竞技场自动上阵言灵功能。',
			'添加领取言灵七日礼功能，位置：活动=>其他。',
		]
	}, {
		version: 'v1.5.1',
		date: '2025-12-26',
		items: [
			'修复跨年时，玄元榜数据初始化失败的问题。',
		]
	}, {
		version: 'v1.5.0',
		date: '2025-12-22',
		items: [
			'修复诛仙换装时报错的问题。',
		]
	}, {
		version: 'v1.4.9',
		date: '2025-12-22',
		items: [
			'远征退出队伍改为按钮操作，避免频繁重载插件。',
			'修复诛仙补血问题。',
		]
	}, {
		version: 'v1.4.8',
		date: '2025-12-19',
		items: [
			'修复灵宝预设新增bug',
		]
	}, {
		version: 'v1.4.7',
		date: '2025-12-19',
		items: [
			'诛仙阵换装加入灵宝预设方案，节省换装时间。',
			'游戏官方灵宝预设方案只能换前6个灵宝，所以后面的4个灵宝仍然会逐个更换',
		]
	}, {
		version: 'v1.4.6',
		date: '2025-12-18',
		items: [
			'诛仙阵修复手动换装和自动换装冲突的问题',
			'神铸灵宝新增自动换装开关，诛仙期间尽量关掉，避免与诛仙换装冲突。',
		]
	}, {
		version: 'v1.4.5',
		date: '2025-12-15',
		items: [
			'魔法池添加土地面板。',
			'诛仙阵面板添加[脱光]按钮。',
			'诛仙阵攻击顺序中添加[诛仙剑]。',
			'诛仙阵添加超时设定选项，详见使用说明。',
			'优化玄元种植逻辑，支持只输入每周积分上限，例：0;0;1600;1600',
		]
	},
	{
		version: 'v1.4.4',
		date: '2025-11-29',
		items: [
			'诛仙阵再添会员特殊功能：',
			'1、半自动换装，可在面板操作；',
			'2、自定义外围剑阵攻击顺序。'
		]
	}, {
		version: 'v1.4.3',
		date: '2025-11-26',
		items: [
			'修复灵宝自动换装报错',
			'活动:汴梁星聚改为最后一天12点后兑换',
			'诛仙阵队伍配置改为三队，所有用户须重新加载',
			'添加诛仙阵换装付费功能，默认关闭',
			'添加首页基础信息',
			'添加临时授权功能，每账号限三次。'
		]
	}, {
		version: 'v1.4.2',
		date: '2025-11-13',
		items: [
			'修复灵宝自动换装报错',
			'添加第10灵宝',
			'修复玄元榜时间计算错误',
		]
	},
	{
		version: 'v1.4.1',
		date: '2025-11-4',
		items: [
			'优化玄元种植逻辑，每日前21次优先播种普通玄元种子，之后优先播种高级玄元种子',
		]
	},
	{
		version: 'v1.4.0',
		date: '2025-10-31',
		items: [
			'修复每周第一次玄元种植未统计分数的问题',
			'新增大促每日购买一次10钻限购灵宝'
		]
	},
	{
		version: 'v1.3.9',
		date: '2025-10-25',
		items: [
			'修复大富翁选择投掷五次而未选择投掷一次时，频繁刷新的bug',
		]
	}, {
		version: 'v1.3.8',
		date: '2025-10-20',
		items: [
			'规则配置页取消打印队伍选项，统一使用加载按钮',
			'诛仙阵超时判断bug修复',
			'优化魔法池守卫导出和远征队伍导出'
		]
	},
	{
		version: 'v1.3.7',
		date: '2025-10-16',
		items: [
			'修复玄元规则未采集今日积分问题',
			'试炼塔新增VIP配置选项'
		]
	},
	{
		version: 'v1.3.6',
		date: '2025-10-16',
		items: [
			'修复试炼塔卡死问题'
		]
	},
	{
		version: 'v1.3.5',
		date: '2025-10-12',
		items: [
			'修复种植背包种子时没判断玄元规则的bug',
			'优化玄元规则：每周可设置3个数字或2个数字，如 35,229,1600；35,1600；0,0,0；0,0。两种规则可同时生效',
			'示例说明：第一周 35,229,1600 → 每天最多种35、每天最多229分、每周最多1600分；第二周 35,1600 → 每天最多种35、每周最多1600分；达到任一条件均停止'
		]
	}
]);
// 页签管理
const isLicenseOk = ref(false);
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
	team2: []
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
	{ key: 'team2', name: '队伍二', type: 'success' }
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
	} catch (e) {
		ElMessage.error('队伍选择设置失败');
	}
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
 * 初始化诛仙阵攻击顺序配置面板
 * @returns {void}
 */
onMounted(() => {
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
	} catch { }
});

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

const sortedLogs = computed(() => [...updateLogs.value].sort((a, b) => new Date(b.date) - new Date(a.date)));
const selectedVersion = ref(sortedLogs.value[0]?.version || '');
const selectedLog = computed(() => sortedLogs.value.find(l => l.version === selectedVersion.value) || sortedLogs.value[0] || null);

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
async function zxz_loadEquipList(teamIndex) {
	// 设置加载状态
	loadingStates.value[`zxz_equipment${teamIndex}`] = true;
	try {
		let str = await shark.invoke('getZxzEquipList', teamIndex);
		// 添加更严格的返回值检查
		if (!str || typeof str !== 'string') {
			ElMessage.error('加载失败：返回数据格式错误');
			shark.rule[`zxz_equipment${teamIndex}`] = "";
			return;
		}
		if (str.startsWith("加载失败")) {
			shark.rule[`zxz_equipment${teamIndex}`] = "";
			ElMessage.error(str);
			return;
		}
		// 设置对应文本框的值
		shark.rule[`zxz_equipment${teamIndex}`] = str;
		ElMessage.success(`加载成功`);
	} catch (error) {
		ElMessage.error('加载失败，请运行插件后重试');
	} finally {
		// 清除加载状态
		loadingStates.value[`zxz_equipment${teamIndex}`] = false;
	}
}
/**
 * 复制队伍一的装备灵宝到指定队伍
 * @param {number} teamIndex 目标队伍序号（2或3）
 * @returns {void}
 */
function zxz_copyEquipFromTeam1(teamIndex) {
	const source = shark.rule.zxz_equipment1 || '';
	if (!source) {
		ElMessage.warning('复制失败：一队内容为空');
		return;
	}
	shark.rule[`zxz_equipment${teamIndex}`] = source;
	ElMessage.success('复制成功');
}
async function zxz_initEquipList() {
	// 设置加载状态
	loadingStates.value.zxz_heroList = true;
	try {
		let str = await shark.invoke('initZxzEquipList');
		// 添加更严格的返回值检查
		if (!str || typeof str !== 'string') {
			ElMessage.error('初始化失败：返回数据格式错误');
			return;
		}
		if (str.includes("退出")) {
			ElMessage.error(str);
			return;
		}
		ElMessage.success(`初始化成功`);
	} catch (error) {
		ElMessage.error('初始化失败，请运行插件后重试');
	} finally {
		// 清除加载状态
		loadingStates.value.zxz_heroList = false;
	}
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
	if (semicolons > 1) {
		processed = processed.split(';').slice(0, 2).join(';');
		warnings.push('最多2个队伍');
	}
	const teams = processed.split(';');
	if (myzb_countActiveTeams(teams) > 2) {
		warnings.push('最多上阵2个队伍');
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

// 通用默认值设置方法
const setDefaultValue = (rulePath, defaultValue) => {
	if (shark.rule[rulePath] == undefined) {
		shark.rule[rulePath] = defaultValue;
	}
};

// 批量设置默认值
const initializeDefaults = () => {
	// 临时授权码配置
	setDefaultValue('tempLicense', 0);
	// 竞技场配置
	setDefaultValue('jjc_enable', false);
	setDefaultValue('jjc_StartTime', 1);
	setDefaultValue('jjc_SleepTime', 30);
	setDefaultValue('jjc_dont_run_thursday', true);
	setDefaultValue('jjc_auto_get_daily_gift', true);
	setDefaultValue('jjc_auto_get_monthly_gift', true);
	setDefaultValue('jjc_free_refresh', true);
	setDefaultValue('jjc_opponent_power', 100);
	setDefaultValue('jjc_choice', '0');
	setDefaultValue('jjc_heroList', '-1');
	setDefaultValue('jjc_showPreview', false);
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
	setDefaultValue('dhcls_cylc_count', 300);
	setDefaultValue('dhcls_shlc_count', 300);
	setDefaultValue('dhcls_fsqy_count', 300);
	setDefaultValue('dhcls_dq_count', 300);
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
	setDefaultValue('myzb_heroList', "-1;-1");
	setDefaultValue('myzb_auto_sign', true);
	setDefaultValue('myzb_auto_up', true);
	setDefaultValue('myzb_auto_get', true);
	setDefaultValue('myzb_choice', '2');
	setDefaultValue('myzb_sleep_set', 60);
	setDefaultValue('myzb_auto_get_times', 1);
	setDefaultValue('myzb_zxtc_exc', []);
	setDefaultValue('myzb_xgmg_exc', []);
	setDefaultValue('myzb_qmbz_exc', []);
	setDefaultValue('myzb_auto_get_not_get', false);
	setDefaultValue('myzb_showPreview', false);
	// 诛仙阵配置
	setDefaultValue('zxz_enable', false);
	setDefaultValue('zxz_qiyong', false);
	setDefaultValue('zxz_down', false);
	setDefaultValue('zxz_choice', '2');
	setDefaultValue('zxz_zTime', 22);
	setDefaultValue('zxz_enable_wait', false);
	setDefaultValue('zxz_auto_blood_type', 3);
	setDefaultValue('zxz_auto_get', false);
	setDefaultValue('zxz_minHp', 0);
	setDefaultValue('zxz_sleep', 60);
	setDefaultValue('zxz_equipment1', '');
	setDefaultValue('zxz_equipment2', '');
	setDefaultValue('zxz_equipment3', '');
	setDefaultValue('zxz_attackTeams', []);
	setDefaultValue('zxz_formationLevel', []);
	setDefaultValue('zxz_attackOrders', []);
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
});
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
			}
		} catch (err) {
			if (err.errmsg)
				ElMessage.error(err.errmsg);
			else
				ElMessage.error('加载临时码失败');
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
	<el-tabs v-model="activeTab" tab-position="left">
		<el-tab-pane label="种植" name="planting">
			<el-switch v-model="shark.rule.plant_enable" size="large" active-text="启用" inactive-text="禁用"
				active-color="#13ce66" inactive-color="#ff4949" :width="120" />
			<el-tabs v-model="activePlantTab" :disabled="!shark.rule.plant_enable">
				<!-- 规则配置页签 -->
				<el-tab-pane name="config">
					<template #label>
						<span>
							<i>⚙️</i>
							规则配置
						</span>
					</template>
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
						<el-tooltip content="经验、体力、洗练三个数只和要等于土地总数，若小于36，插件会自动选背包种最少的种子种。" placement="top">
							<el-form-item v-if="shark.rule.plant_mode === '2'" label="种植类型:">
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
							</el-form-item>
						</el-tooltip>
						<el-form-item v-if="shark.rule.plant_mode !== '0'
							&& (shark.rule.plant_xuanyuan && shark.rule.plant_xuanyuan_count > 0 && isLicenseOk)" label="玄元规则:">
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
							&& (shark.rule.plant_xuanyuan && shark.rule.plant_xuanyuan_count > 0 && isLicenseOk)" label="补种高级:">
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
				</el-tab-pane>
				<!-- 使用说明页签 -->
				<el-tab-pane name="help">
					<template #label>
						<span>
							<i>📖</i>
							使用说明
						</span>
					</template>
					<h3>🌱 种植功能说明</h3>
					<h4>🏆 功能介绍</h4>
					<ul>
						<li><strong>自动种植：</strong>根据配置自动种植指定类型的作物，天命、速度、玄元种子优先级高于常规种子。</li>
						<li><strong>特殊种子：</strong>秒熟作物中选择的种子，只会种在等级最高的土地上。其他种子会根据配置自动种植。</li>
						<li><strong>智能购买：</strong>当种子不足时自动购买所需种子，仅支持购买普通种子</li>
						<li><strong>自动秒熟：</strong>当作物剩余时间大于设定比例时自动使用秒熟道具</li>
						<li><strong>批量管理：</strong>支持同时配置多种作物类型的种植策略</li>
					</ul>
					<h4>⚙️ 配置说明</h4>
					<ul>
						<li><strong>种植模式：</strong>
							<ul>
								<li><strong>不处理：</strong>完全关闭种植功能</li>
								<li><strong>仅背包：</strong>只使用背包中已有的种子进行种植</li>
								<li><strong>自定义：</strong>可以详细配置每种作物的种植策略</li>
							</ul>
						</li>
						<li><strong>种植类型：</strong>选择需要种植的作物类型（经验、体力、洗练、速度、天命、玄元）</li>
						<li><strong>种植数量：</strong>设置每种作物的种植数量（0-36个）</li>
						<li><strong>秒熟策略：</strong>设置触发秒熟的时间比例（10%-100%），默认95%</li>
					</ul>
					<h4>🎯 使用技巧</h4>
					<ul>
						<li><strong>优先级设置：</strong>插件依次种植速度、天命、玄元、经验、体力、洗练</li>
						<li><strong>数量控制：</strong>如果经验设置了36，则跳过后续种子的判断；如果经验设置了35，体力设置了1，也会跳过体力后面的判断</li>
						<li><strong>秒熟时机：</strong>建议设置95%以上，避免浪费绿液</li>
					</ul>
					<h3>⚠️ 注意事项</h3>
					<ul>
						<li>种植数量不能超过农场总容量（36个位置）</li>
						<li>为防止空地，建议经验+洗练+体力=36，若小于36，插件会自动选背包种最少的种子种。</li>
						<li>自动购买会消耗点券，请根据自身情况合理设置</li>
						<li>秒熟功能需要消耗秒熟绿液，请确保绿液充足</li>
					</ul>
				</el-tab-pane>
			</el-tabs>
		</el-tab-pane>
		<!-- 家族 -->
		<el-tab-pane label="家族" name="family">
			<el-switch v-model="shark.rule.family_enable" size="large" active-text="启用" inactive-text="禁用"
				active-color="#13ce66" inactive-color="#ff4949" :width="120" />
			<el-tabs v-model="activeFamilyTab" tab-position="top" :disabled="!shark.rule.family_enable">
				<!-- 规则配置页签 -->
				<el-tab-pane name="config">
					<template #label>
						<span>
							<i>⚙️</i>
							规则配置
						</span>
					</template>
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
				</el-tab-pane>

				<!-- 使用说明页签 -->
				<el-tab-pane name="help">
					<template #label>
						<span>
							<i>📖</i>
							使用说明
						</span>
					</template>
					<div style="padding: 20px; line-height: 1.6;">
						<h3 style="color: #409EFF; margin-bottom: 15px;">📖 家族功能使用说明</h3>

						<h4 style="color: #67C23A; margin: 20px 0 10px 0;">🎯 功能概述</h4>
						<p>家族功能提供自动化的家族管理服务，包括签到、摇钱树、任务领取和贡献兑换等功能。</p>

						<h4 style="color: #67C23A; margin: 20px 0 10px 0;">⚙️ 配置说明</h4>
						<ul style="margin-left: 20px;">
							<li><strong>自动签到：</strong>每日自动进行家族签到，获得签到奖励</li>
							<li><strong>自动摇钱树：</strong>自动摇动家族摇钱树，每天11点后自动摇动</li>
							<li><strong>领取任务：</strong>自动领取家族任务，提升家族活跃度</li>
							<li><strong>贡献兑换：</strong>自动使用家族贡献兑换指定物品，可同时设置多个兑换物品</li>
							<li><strong>仙币兑换：</strong>自动使用仙币兑换指定物品，可同时设置多个兑换物品</li>
							<li><strong>监测间隔：</strong>设置功能执行的时间间隔（分钟）</li>
						</ul>

						<h4 style="color: #67C23A; margin: 20px 0 10px 0;">💡 使用技巧</h4>
						<ul style="margin-left: 20px;">
							<li>• 建议将监测间隔设置为30-60分钟，避免过于频繁的请求</li>
							<li>• 兑换物品时请确保有足够的贡献值或仙币</li>
							<li>• 兑换清单只提供了部分物品，可自行添加，确保你输入的物品名称完整且与游戏道具名称一致</li>
						</ul>

						<h4 style="color: #E6A23C; margin: 20px 0 10px 0;">⚠️ 注意事项</h4>
						<ul style="margin-left: 20px;">
							<li>• 请确保账号已加入家族，否则功能无法正常使用</li>
						</ul>
					</div>
				</el-tab-pane>
			</el-tabs>
		</el-tab-pane>
		<!-- 活动 -->
		<el-tab-pane label="活动" name="activities">
			<el-tabs v-model="activeActivityTab" tab-position="top">
				<!-- 寻宝阁页签 -->
				<el-tab-pane name="xbg-star" v-if="isLicenseOk">
					<template #label>
						<span>
							<i>⭐</i>
							寻宝阁
						</span>
					</template>
					<el-switch v-model="shark.rule.xbg_enable" size="large" active-text="启用" inactive-text="禁用"
						active-color="#13ce66" inactive-color="#ff4949" :width="120" />
					<el-tabs v-model="xbg_activeTab" :disabled="!shark.rule.xbg_enable">
						<!-- 规则配置页签 -->
						<el-tab-pane name="config">
							<template #label>
								<span>
									<i>⚙️</i>
									规则配置
								</span>
							</template>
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
						</el-tab-pane>
						<!-- 使用说明页签 -->
						<el-tab-pane name="help">
							<template #label>
								<span>
									<i>📖</i>
									使用说明
								</span>
							</template>
							<h4>⚙️ 配置说明</h4>
							<ul>
								<li><strong>抽几次后重置:</strong>每轮抽奖几次，然后重置</li>
								<li><strong>重置次数：</strong>重置次数，0表示不重置</li>
							</ul>
							<h4>🛠️ 使用技巧</h4>
							<ul>
								<li>根据自己需要配置，抽一次就重置性价比最高。</li>
							</ul>
						</el-tab-pane>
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
						<!-- 规则配置页签 -->
						<el-tab-pane name="config">
							<template #label>
								<span>
									<i>⚙️</i>
									规则配置
								</span>
							</template>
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
						</el-tab-pane>
						<!-- 使用说明页签 -->
						<el-tab-pane name="help">
							<template #label>
								<span>
									<i>📖</i>
									使用说明
								</span>
							</template>
							<h4>⚙️ 配置说明</h4>
							<ul>
								<li><strong>开启功能：</strong>选择需要自动执行的功能模块</li>
								<li><strong>单抽：</strong>有抽奖道具就抽</li>
								<li><strong>五连抽：</strong>攒够5个抽奖道具再抽</li>
								<li><strong>自动兑换：</strong>自动兑换指定物品（需要先选择兑换物品）</li>
								<li><strong>兑换物品：</strong>选择要自动兑换的物品，可多选</li>
								<li><strong>兑换时间：</strong>建议选第二项</li>
								<li><strong>监测间隔：</strong>设置检查活动状态的时间间隔</li>
							</ul>
							<h4>🛠️ 使用技巧</h4>
							<ul>
								<li><strong>功能组合：</strong>可以根据需要开启多个功能，插件会按顺序执行</li>
								<li><strong>兑换物品：</strong>建议优先选择高价值物品进行兑换</li>
								<li><strong>监测间隔：</strong>建议设置为30-60分钟，避免频繁请求</li>
							</ul>
							<h3>⚠️ 注意事项</h3>
							<ul>
								<li>• 监测间隔建议设置为1-2个小时，避免过于频繁的请求</li>
								<li>• 兑换物品功能需要先选择要兑换的物品</li>
								<li>• 每次活动兑换列表可能不一样，请及时更换兑换物品</li>
							</ul>
						</el-tab-pane>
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
						<!-- 规则配置页签 -->
						<el-tab-pane name="config">
							<template #label>
								<span>
									<i>⚙️</i>
									规则配置
								</span>
							</template>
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
						</el-tab-pane>
						<!-- 使用说明页签 -->
						<el-tab-pane name="help">
							<template #label>
								<span>
									<i>📖</i>
									使用说明
								</span>
							</template>
							<h3>🐟 鱼跃龙门功能说明</h3>
							<h4>⚙️ 配置说明</h4>
							<ul>
								<li><strong>执行时间：</strong>设置每天几点开始执行鱼跃龙门活动</li>
								<li><strong>QQ列表：</strong>设置参与活动的好友QQ号，VIP玩家最多10个，普通玩家最多8个
								</li>
								<li><strong>五次期望高度：</strong>设置跳跃目标高度，达到5次后停止跳跃</li>
								<li><strong>施肥配置：</strong>设置土地序号和施肥方式，节气种子也可以用普通化肥完成任务
								</li>
								<li><strong>监测间隔：</strong>设置检查活动状态的时间间隔</li>
							</ul>
							<h4>🛠️ 使用技巧</h4>
							<ul>
								<li><strong>QQ号录入：</strong>可逐个录入，也可用逗号分隔一次性录入</li>
								<li><strong>快速添加：</strong>输入完成后按回车键自动添加到列表</li>
								<li><strong>期望高度：</strong>建议设置在21-23之间，可根据剩余体力自由调整</li>
							</ul>
							<h3>⚠️ 注意事项</h3>
							<p>• QQ号录入时请确保格式正确（5-11位数字）</p>
							<p>• 不要输入自己的QQ号，只添加好友的QQ号</p>
							<p>• 监测间隔建议设置为30-60分钟，避免频繁请求</p>
							<p>• 施肥功能会消耗化肥道具，请确保背包有足够的化肥</p>
							<p>• 期望高度设置过高可能导致体力浪费</p>
						</el-tab-pane>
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
								<el-radio-group v-model="shark.rule.tx_szlb_pool" :disabled="!shark.rule.szlb_enable">
									<el-radio v-for="item in szlb_tx" :key="item.value" :label="item.value">{{ item.name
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
										clearable :disabled="!shark.rule.szlb_enable" @blur="validateGuardNumbers" />
								</el-form-item>
								<div v-show="guardNumbers.length > 0">
									<span>已设置序号</span>
									<el-button size="small" type="danger" text
										@click="!shark.rule.szlb_enable ? null : clearAllGuardNumbers()"
										:disabled="!shark.rule.szlb_enable">
										清空全部
									</el-button>
									<el-tag v-for="num in guardNumbers" :key="num" :closable="shark.rule.szlb_enable"
										:disabled="!shark.rule.szlb_enable"
										@close="(event) => !shark.rule.szlb_enable ? null : removeGuardNumber(num, event)">
										{{ num }}
									</el-tag>
								</div>
							</div>
							<h3 v-if="shark.rule.auto_change">禁止替换</h3>
							<div style="display: flex; flex-direction: column; gap: 8px;" v-if="shark.rule.auto_change">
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
						<!-- 第三个页签：使用说明 -->
						<el-tab-pane name="third">
							<template #label>
								<span>
									<i>📖</i>
									使用说明
								</span>
							</template>
							<h4>🔮 神铸灵宝</h4>
							<p><strong>抽奖设置：</strong></p>
							<ul>
								<li><strong>特选灵宝抽奖：</strong>非特选期间，不会进行抽奖</li>
							</ul>
							<p><strong>特选设置：</strong></p>
							<ul>
								<li><strong>灵粹用于：</strong>特选期间灵粹用于哪个池子，例如选择常驻灵宝，则特选期间,特选灵宝抽奖只使用免费次数。
								</li>
								<li><strong>特选位置：</strong>选择特选池的装备位置类型</li>
							</ul>
							<h4>⚔️ 自动穿戴</h4>
							<p><strong>替换逻辑：</strong></p>
							<ul>
								<li><strong>关闭：</strong>不进行自动穿戴</li>
								<li><strong>指定守卫序号：</strong>只对指定序号的守卫进行装备替换</li>
								<li><strong>等级限制：</strong>对达到指定等级的守卫进行装备替换</li>
							</ul>
							<p><strong>守卫序号设置：</strong></p>
							<ul>
								<li>在输入框中输入守卫序号，多个序号用逗号分隔，按回车确认</li>
								<li>插件替换时，按设置的守卫顺序进行逐一替换更好的灵宝，建议优先录入主力守卫</li>
								<li>如果哪个守卫的某个灵宝不想被替换，可以在游戏中把这个灵宝锁了</li>
							</ul>
							<p><strong>替换逻辑：</strong></p>
							<ul>
								<li><strong>高品质替换低品质</strong></li>
								<li><strong>高战力替换低战力</strong></li>
								<li><strong>高属性替换低属性</strong></li>
							</ul>
							<p><strong>禁止替换：</strong></p>
							<ul>
								<li><strong>非1星灵宝：</strong>防止替换已强化的高品质灵宝</li>
								<li><strong>非1级灵宝：</strong>防止替换已升级的灵宝</li>
								<li><strong>非同品质灵宝：</strong>只允许同品质灵宝间的替换</li>
								<li><strong>锁定灵宝：</strong>跳过已锁定的灵宝</li>
							</ul>
							<h3>💡 使用技巧</h3>
							<span>🎯</span>
							<strong>守卫序号：</strong>在另一个插件【魔法池守卫信息】中查看。
							<span>🛡️</span>
							<strong>安全建议：</strong>开启"禁止替换"相关选项，避免意外替换重要装备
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
						<!-- 规则配置页签 -->
						<el-tab-pane name="config">
							<template #label>
								<span>
									<i>⚙️</i>
									规则配置
								</span>
							</template>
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
						</el-tab-pane>
						<!-- 使用说明页签 -->
						<el-tab-pane name="help">
							<template #label>
								<span>
									<i>📖</i>
									使用说明
								</span>
							</template>
							<h4>⚙️ 配置说明</h4>
							<ul>
								<li><strong>开启功能：</strong>选择需要自动执行的功能模块</li>
								<li><strong>抽奖：</strong>自动进行汴梁星聚抽奖活动</li>
								<li><strong>领取累计奖励：</strong>自动领取累计抽奖奖励</li>
								<li><strong>领取免费礼包：</strong>自动领取每日免费礼包</li>
								<li><strong>购买气韵礼包：</strong>自动购买气韵礼包（需要足够气韵）</li>
								<li><strong>积分兑换：</strong>自动兑换指定物品（需要先选择兑换物品）</li>
								<li><strong>兑换物品：</strong>选择要自动兑换的物品，可多选</li>
								<li><strong>监测间隔：</strong>设置检查活动状态的时间间隔</li>
							</ul>
							<h4>🛠️ 使用技巧</h4>
							<ul>
								<li><strong>功能组合：</strong>可以根据需要开启多个功能，插件会按顺序执行</li>
								<li><strong>兑换物品：</strong>建议优先选择高价值物品进行兑换</li>
								<li><strong>监测间隔：</strong>建议设置为30-60分钟，避免频繁请求</li>
							</ul>
							<h3>⚠️ 注意事项</h3>
							<ul>
								<li>• 监测间隔建议设置为30-60分钟，避免过于频繁的请求</li>
								<li>• 兑换物品功能需要先选择要兑换的物品</li>
								<li>• 购买气韵礼包功能会消耗气韵，请谨慎使用</li>
								<li>• 每次活动兑换列表可能不一样，请及时更换兑换物品</li>
							</ul>
						</el-tab-pane>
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
					<el-form-item label="投掷色子:">
						<el-select v-model="shark.rule.dfw_playCnt" :disabled="!shark.rule.dfw_enable" placeholder="请选择"
							multiple clearable filterable>
							<el-option label="投掷一次" value="0" />
							<el-option label="投掷五次" value="1" />
						</el-select>
					</el-form-item>
					<el-form-item label="开启功能:">
						<div style="display: flex; flex-direction: column; gap: 8px;">
							<el-checkbox v-model="shark.rule.dfw_qybuy" label="气韵购买"
								:disabled="!shark.rule.dfw_enable" />
							<el-checkbox v-model="shark.rule.dfw_jzbuy" label="晶钻补足4圈"
								:disabled="!shark.rule.dfw_enable" />
						</div>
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
						<!-- 规则配置页签 -->
						<el-tab-pane name="config">
							<template #label>
								<span>
									<i>⚙️</i>
									规则配置
								</span>
							</template>
							<el-form :disabled="!shark.rule.dhcls_enable">
								<el-form-item label="开启功能:">
									<div style="display: flex; flex-direction: column; gap: 8px;">
										<div style="display: flex; align-items: center; gap: 8px;">
											<el-checkbox v-model="shark.rule.dhcls_auto_cylc" label="纯元灵粹" />
											<el-input-number v-if="shark.rule.dhcls_auto_cylc"
												v-model="shark.rule.dhcls_cylc_count" :min="1" :max="300"
												:controls="false" placeholder="数量" style="width: 120px;" />
										</div>
										<div style="display: flex; align-items: center; gap: 8px;">
											<el-checkbox v-model="shark.rule.dhcls_auto_shlc" label="圣辉灵粹" />
											<el-input-number v-if="shark.rule.dhcls_auto_shlc"
												v-model="shark.rule.dhcls_shlc_count" :min="1" :max="300"
												:controls="false" placeholder="数量" style="width: 120px;" />
										</div>
										<div style="display: flex; align-items: center; gap: 8px;">
											<el-checkbox v-model="shark.rule.dhcls_auto_fsqy" label="封神气韵" />
											<el-input-number v-if="shark.rule.dhcls_auto_fsqy"
												v-model="shark.rule.dhcls_fsqy_count" :min="1" :max="300"
												:controls="false" placeholder="数量" style="width: 120px;" />
										</div>
										<div style="display: flex; align-items: center; gap: 8px;">
											<el-checkbox v-model="shark.rule.dhcls_auto_dq" label="点券" />
											<el-input-number v-if="shark.rule.dhcls_auto_dq"
												v-model="shark.rule.dhcls_dq_count" :min="1" :max="300"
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
						</el-tab-pane>
						<!-- 使用说明页签 -->
						<el-tab-pane name="help">
							<template #label>
								<span>
									<i>📖</i>
									使用说明
								</span>
							</template>
							<h4>⚙️ 配置说明</h4>
							<ul>
								<li><strong>纯元灵粹：</strong>自动使用纯元灵粹兑换，可设置兑换数量（1-300）</li>
								<li><strong>圣辉灵粹：</strong>自动使用圣辉灵粹兑换，可设置兑换数量（1-300）</li>
								<li><strong>封神气韵：</strong>自动使用封神气韵兑换，可设置兑换数量（1-300）</li>
								<li><strong>点券：</strong>自动使用点券兑换，可设置兑换数量（1-300）</li>
								<li><strong>晶钻：</strong>自动使用晶钻兑换，可设置兑换数量（1-10000）</li>
								<li><strong>监测间隔：</strong>设置检查兑换状态的时间间隔</li>
							</ul>

							<h4>🛠️ 使用技巧</h4>
							<ul>
								<li><strong>数量设置：</strong>根据个人需求设置每种物品的兑换数量，避免过度兑换</li>
								<li><strong>监测间隔：</strong>建议设置为30-60分钟，避免频繁请求</li>
							</ul>

							<h3>⚠️ 注意事项</h3>
							<ul>
								<li>• 晶钻是重要货币，开启兑换需谨慎</li>
							</ul>

						</el-tab-pane>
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
						<!-- 规则配置页签 -->
						<el-tab-pane name="config">
							<template #label>
								<span>
									<i>⚙️</i>
									规则配置
								</span>
							</template>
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
						</el-tab-pane>
						<!-- 使用说明页签 -->
						<el-tab-pane name="help">
							<template #label>
								<span>
									<i>📖</i>
									使用说明
								</span>
							</template>
							<h4>⚙️ 配置说明</h4>
							<ul>
								<li><strong>每日领取：</strong>自动领取每日免费气韵</li>
								<li><strong>气韵兑换：</strong>自动兑换气韵商店指定物品（实时按次序依次兑换）</li>
								<li><strong>精金兑换：</strong>自动兑换精金商店指定物品（活动最后一天晚8点后按照选择顺序依次兑换）</li>
								<li><strong>监测间隔：</strong>设置检查活动状态的时间间隔</li>
							</ul>
							<h3>⚠️ 注意事项</h3>
							<ul>
								<li> <strong>气韵兑换：</strong>• 按选择的顺序依次兑换，气韵不足时终止兑换。</li>
								<li> <strong>气韵兑换：</strong>• 活动最后一天晚8点后，气韵不足时会跳过，兑换下一项</li>
								<li> <strong>精金兑换：</strong>• 按选择的顺序依次兑换，精金不足时跳过，兑换下一项。</li>
								<li> 监测间隔建议设置为30-60分钟，避免过于频繁的请求</li>
								<li> 兑换物品功能需要先选择要兑换的物品</li>
								<li> 每次活动兑换列表可能不一样，请及时更换兑换物品</li>
							</ul>
						</el-tab-pane>
					</el-tabs>
				</el-tab-pane>
				<!-- 至臻赠礼页签 -->
				<el-tab-pane name="zzzl" v-if="isLicenseOk">
					<template #label>
						<span>
							<i>💰</i>
							至臻赠礼
						</span>
					</template>
					<el-switch v-model="shark.rule.zzzl_enable" size="large" active-text="启用" inactive-text="禁用"
						active-color="#13ce66" inactive-color="#ff4949" :width="120" />
					<el-tabs v-model="zzzl_activeTab" :disabled="!shark.rule.zzzl_enable">
						<!-- 规则配置页签 -->
						<el-tab-pane name="config">
							<template #label>
								<span>
									<i>⚙️</i>
									规则配置
								</span>
							</template>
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
						</el-tab-pane>
						<!-- 使用说明页签 -->
						<el-tab-pane name="help">
							<template #label>
								<span>
									<i>📖</i>
									使用说明
								</span>
							</template>
							<h4>⚙️ 配置说明</h4>
							<ul>
								<li><strong>开启功能：</strong>总开关，关闭后本模块不执行。</li>
								<li><strong>自动送礼：</strong>按礼包1~4分别读取QQ配置，未填写QQ或配额已满则跳过该礼包。</li>
								<li><strong>自动收礼：</strong>自动遍历可领取列表。</li>
								<li><strong>监测间隔：</strong>按设定分钟周期执行一次赠礼流程。</li>
							</ul>
							<h3>⚠️ 注意事项</h3>
							<ul>
								<li><strong>等级要求：</strong>仅贵族等级达到至臻时执行，未达至臻会停止该任务。</li>
								<li><strong>送礼配额：</strong>按贵族档位自动计算每日上限（1级:2/2/0/0，2级:2/2/2/2，3级:4/4/2/2，4级:4/4/4/4）。
								</li>
								<li><strong>QQ配置：</strong>建议填写真实有效QQ，填0或留空将导致对应礼包不发送。</li>
								<li><strong>间隔建议：</strong>建议30~60分钟，过短会增加请求频率与风控风险。</li>
							</ul>
						</el-tab-pane>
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
						<el-tab-pane name="config">
							<template #label>
								<span>
									<i>⚙️</i>
									规则配置
								</span>
							</template>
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
										<div style="display: flex; align-items: center; gap: 8px;" v-if="isLicenseOk">
											<el-checkbox v-model="shark.rule.other_auto_get_1000_guard"
												label="封神商店刷新|购买|放生1000气韵守卫" />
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

						</el-tab-pane>
					</el-tabs>
				</el-tab-pane>
			</el-tabs>

		</el-tab-pane>
		<el-tab-pane label="竞技场" name="config">
			<el-switch v-model="shark.rule.jjc_enable" size="large" active-text="启用" inactive-text="禁用"
				active-color="#13ce66" inactive-color="#ff4949" :width="120" />
			<el-tabs v-model="activeArenaTab">
				<!-- 规则配置页签 -->
				<el-tab-pane name="config">
					<template #label>
						<span>
							<i>⚙️</i>
							规则配置
						</span>
					</template>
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
						<el-form-item :label="isLicenseOk ? '队伍(竞·主):' : '上阵队伍'" v-if="shark.rule.jjc_choice === '2'">
							<el-input v-model="shark.rule.jjc_heroList" placeholder="例如：1,2,3,4"
								@input="(value) => jjc_handleHeroListInput('jjc_heroList', value)"
								@blur="() => jjc_handleHeroListBlur('jjc_heroList')" :disabled="!shark.rule.jjc_enable">
								<template #append>
									<el-button type="primary" size="mini" :loading="loadingStates.jjc_heroList"
										@click="() => jjc_loadHeroList('jjc_heroList')">加载</el-button>
								</template>
							</el-input>
						</el-form-item>
						<el-form-item label="队伍(征·主):" v-if="shark.rule.jjc_choice === '2' && isLicenseOk">
							<el-input v-model="shark.rule.yz_heroList" placeholder="例如：1,2,3,4"
								@input="(value) => jjc_handleHeroListInput('yz_heroList', value)"
								@blur="() => jjc_handleHeroListBlur('yz_heroList')" :disabled="!shark.rule.jjc_enable">
								<template #append>
									<el-button type="primary" size="mini" :loading="loadingStates.yz_heroList"
										@click="() => jjc_loadHeroList('yz_heroList')">加载</el-button>
								</template>
							</el-input>
						</el-form-item>
						<el-form-item label="队伍(竞·备):" v-if="shark.rule.jjc_choice === '2' && isLicenseOk">
							<el-input v-model="shark.rule.jjc_backup_heroList" placeholder="例如：1,2,3,4"
								@input="(value) => jjc_handleHeroListInput('jjc_backup_heroList', value)"
								@blur="() => jjc_handleHeroListBlur('jjc_backup_heroList')"
								:disabled="!shark.rule.jjc_enable">
								<template #append>
									<el-button type="primary" size="mini" :loading="loadingStates.jjc_backup_heroList"
										@click="() => jjc_loadHeroList('jjc_backup_heroList')">加载</el-button>
								</template>
							</el-input>
						</el-form-item>
						<el-form-item label="队伍(征·备):" v-if="shark.rule.jjc_choice === '2' && isLicenseOk">
							<el-input v-model="shark.rule.yz_backup_heroList" placeholder="例如：1,2,3,4"
								@input="(value) => jjc_handleHeroListInput('yz_backup_heroList', value)"
								@blur="() => jjc_handleHeroListBlur('yz_backup_heroList')"
								:disabled="!shark.rule.jjc_enable">
								<template #append>
									<el-button type="primary" size="mini" :loading="loadingStates.yz_backup_heroList"
										@click="() => jjc_loadHeroList('yz_backup_heroList')">加载</el-button>
								</template>
							</el-input>
						</el-form-item>
						<el-form-item label="切换队伍:" v-if="isLicenseOk">
							<el-checkbox v-model="shark.rule.auto_switch" label="月底最后一周切换[主力]竞技场" />
						</el-form-item>
						<el-form-item label="预留天数:" v-if="shark.rule.auto_switch && isLicenseOk">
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
						<el-form-item label="监测间隔:">
							<el-input-number v-model="shark.rule.jjc_SleepTime" :min="1" :max="9999" :controls="false"
								@blur="handlejjcSleepBlur">
								<template #suffix>
									<span>分钟</span>
								</template>
							</el-input-number>
						</el-form-item>
						<el-form-item label="免费刷新:">
							<el-checkbox v-model="shark.rule.jjc_free_refresh" label="战力大于指定值时，使用免费次数刷新" />
						</el-form-item>
						<el-form-item label="对手战力:" v-if="shark.rule.jjc_free_refresh">
							<el-input-number v-model="shark.rule.jjc_opponent_power" :min="1" :max="1500"
								:controls="false">
								<template #suffix>
									<span>万</span>
								</template>
							</el-input-number>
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
				</el-tab-pane>
				<!-- 使用说明页签 -->
				<el-tab-pane name="help">
					<template #label>
						<span>
							<i>📖</i>
							使用说明
						</span>
					</template>
					<h3>⚔️ 竞技场功能说明</h3>
					<h4>🏆 功能介绍</h4>
					<ul>
						<li><strong>自动挑战：</strong>根据设定时间自动开始竞技场挑战</li>
						<li><strong>智能刷新：</strong>当对手战力过高时使用免费次数刷新对手</li>
						<li><strong>礼包领取：</strong>自动领取每日和每月竞技场奖励</li>
					</ul>
					<h4>⚙️ 配置说明</h4>
					<ul>
						<li><strong>开始时间：</strong>设置每天几点开始执行竞技场挑战</li>
						<li><strong>监测间隔：</strong>设置检查竞技场状态的时间间隔</li>
						<li><strong>免费刷新：</strong>启用后会在对手战力过高时自动刷新</li>
						<li><strong>周四特殊：</strong>周四12点前不执行，避免影响个别任务的完成</li>
					</ul>
					<h3>⚠️ 注意事项</h3>
					<p>• 监测间隔不宜过短，建议30分钟以上</p>
					<p>• 免费刷新会消耗每日免费次数，请合理设置对手战力阈值</p>
					<p>• 周四更新后可能存在竞技场任务，建议启用周四特殊处理</p>
				</el-tab-pane>
			</el-tabs>
		</el-tab-pane>
		<el-tab-pane label="远征" name="expedition">
			<el-switch v-model="shark.rule.yz_enable" size="large" active-text="启用" inactive-text="禁用"
				active-color="#13ce66" inactive-color="#ff4949" :width="120" />
			<el-tabs v-model="activeExpeditionTab">
				<!-- 规则配置页签 -->
				<el-tab-pane name="config">
					<template #label>
						<span>
							<i>⚙️</i>
							规则配置
						</span>
					</template>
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
				</el-tab-pane>
				<!-- 使用说明页签 -->
				<el-tab-pane name="help">
					<template #label>
						<span>
							<i>📖</i>
							使用说明
						</span>
					</template>
					<h3>📝 功能说明</h3>
					<h4>⚔️ 参与方式</h4>
					<ul>
						<li><strong>组建自己队伍：</strong>创建队伍并等待其他玩家加入</li>
						<li><strong>加入别人队伍：</strong>申请加入已有的队伍
							<ul>
								<li><strong>战力阈值：</strong>申请加入别人队伍时，战力高于指定值的队伍</li>
								<li><strong>队长座数：</strong>申请加入别人队伍时，队长座数大于等于指定值(满级4座)的队伍</li>
							</ul>
						</li>
					</ul>

					<h4>🛡️ 使用技巧</h4>
					<ul>
						<li><strong>QQ号录入：</strong>可逐个录入，也可用逗号分隔一次性录入</li>
						<li><strong>快速添加：</strong>输入完成后按回车键自动添加到列表</li>
						<li><strong>数量限制：</strong>组队审核最多4个QQ号，申请队伍最多10个QQ号</li>
					</ul>
					<h3>⚠️ 注意事项</h3>
					<p>• QQ号录入时请确保格式正确（5-11位数字）</p>
					<p>• 监测间隔建议设置为30-60分钟，避免频繁请求</p>
					<p>• 退出队伍功能请谨慎使用，确认无误后再开启</p>
				</el-tab-pane>
			</el-tabs>
		</el-tab-pane>
		<el-tab-pane label="试炼塔" name="trial-tower">
			<el-switch v-model="shark.rule.slt_enable" size="large" active-text="启用" inactive-text="禁用"
				active-color="#13ce66" inactive-color="#ff4949" :width="120" />
			<el-tabs v-model="slt_activeTab">
				<!-- 规则配置页签 -->
				<el-tab-pane name="config">
					<template #label>
						<span>
							<i>⚙️</i>
							规则配置
						</span>
					</template>
					<el-form label-width="auto" :disabled="!shark.rule.slt_enable">
						<el-form-item label="参与方式:">
							<el-select v-model="shark.rule.slt_choice" placeholder="请选择参与方式"
								:disabled="!shark.rule.slt_enable">
								<el-option label="不自动上阵" value="0" />
								<el-option label="按守卫战力高低自动上阵" value="1" />
								<el-option label="手动配置守卫序号上阵" value="2" />
							</el-select>
						</el-form-item>
						<el-form-item label="上阵队伍:" v-show="shark.rule.slt_choice === '2'">
							<el-input v-model="shark.rule.slt_heroList" placeholder="例如：1,2,3,4,10,11"
								@input="slt_handleHeroListInput" @blur="slt_handleHeroListBlur"
								:disabled="!shark.rule.slt_enable">
								<template #append>
									<el-button type="primary" size="mini" :loading="loadingStates.slt_heroList"
										@click="() => slt_loadHeroList(10)">加载</el-button>
								</template>
							</el-input>
						</el-form-item>
						<el-form-item label="12人配置:" v-show="shark.rule.slt_choice === '2' && isLicenseOk">
							<el-input v-model="shark.rule.slt_heroList12" placeholder="例如：1,2,3,4,10,11"
								@input="val => slt_handleHeroListInput(val, 'slt_heroList12')"
								@blur="slt_handleHeroListBlur('slt_heroList12')" :disabled="!shark.rule.slt_enable">
								<template #append>
									<el-button type="primary" size="mini" :loading="loadingStates.slt_heroList12"
										@click="() => slt_loadHeroList(12)">加载</el-button>
								</template>
							</el-input>
						</el-form-item>
						<el-form-item label="15人配置:" v-show="shark.rule.slt_choice === '2' && isLicenseOk">
							<el-input v-model="shark.rule.slt_heroList15" placeholder="例如：1,2,3,4,10,11"
								@input="val => slt_handleHeroListInput(val, 'slt_heroList15')"
								@blur="slt_handleHeroListBlur('slt_heroList15')" :disabled="!shark.rule.slt_enable">
								<template #append>
									<el-button type="primary" size="mini" :loading="loadingStates.slt_heroList15"
										@click="() => slt_loadHeroList(15)">加载</el-button>
								</template>
							</el-input>
						</el-form-item>
						<el-form-item label="18人配置:" v-show="shark.rule.slt_choice === '2' && isLicenseOk">
							<el-input v-model="shark.rule.slt_heroList18" placeholder="例如：1,2,3,4,10,11"
								@input="val => slt_handleHeroListInput(val, 'slt_heroList18')"
								@blur="slt_handleHeroListBlur('slt_heroList18')" :disabled="!shark.rule.slt_enable">
								<template #append>
									<el-button type="primary" size="mini" :loading="loadingStates.slt_heroList18"
										@click="() => slt_loadHeroList(18)">加载</el-button>
								</template>
							</el-input>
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

								<!-- 12/15/18 队伍预览（需授权） -->
								<div v-if="isLicenseOk" style="margin-top: 10px;">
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
				</el-tab-pane>

				<!-- 使用说明页签 -->
				<el-tab-pane name="help">
					<template #label>
						<span>
							<i>📖</i>
							使用说明
						</span>
					</template>
					<h3>📝 功能说明</h3>
					<h4>⚔️ 基本功能</h4>
					<ul>
						<li><strong>优先组合(buff)：</strong>选择优先使用的真言组合，例如煌煌威灵组</li>
						<li><strong>优先类别(buff)：</strong>选择优先使用的buff类型，例如暴击概率</li>
						<li><strong>守卫自动补血：</strong>设置守卫补血的时机策略</li>
						<li><strong>空血处理：</strong>当守卫空血时的处理方式</li>
					</ul>

					<h4>🏰 营地管理</h4>
					<ul>
						<li><strong>通关某营地后：</strong>设置通关指定营地后的处理方式</li>
						<li><strong>更改营地：</strong>选择要更改到的目标营地</li>
						<li><strong>监测间隔：</strong>设置检测状态的时间间隔，建议60分钟</li>
					</ul>
					<h4>💡 使用技巧</h4>
					<ul>
						<li><strong>🎯 Buff选择：</strong>前面两项目的是优先选哪个组合的哪个buff，例如煌煌威灵组+暴击概率。</li>
						<li><strong>🩸 补血策略：</strong>可以选择每次攻击前补血、有守卫空血时补血或boss前补血。</li>
						<li><strong>🏕️ 营地策略：</strong>空血处理如果选了更改营地，那么更改哪个营地需要选一个，否则只是返回当前营地。</li>
						<li><strong>🏕️ 通关策略：</strong>通关某营地后如果选了更改营地，那么更改哪个营地需要选一个，否则只是返回当前营地。</li>
					</ul>

					<h4>📖 配置示例</h4>
					<p>示例配置：设置通关基石坚固10后更改营地为二谛具融10。</p>
					<p>配置步骤：</p>
					<p>1. 选择"通关某营地后"为基石坚固10</p>
					<p>2. 选择"更改哪个营地"为二谛具融10</p>
					<p>3. 这样通关基石坚固10后会自动更改到二谛具融10</p>
					<h4>⚠️ 注意事项</h4>
					<p>• 请确保选择的buff组合和营地等级符合当前账号状态</p>
					<p>• 监测间隔建议设置为60分钟，避免过于频繁的检测</p>
					<p>• 空血处理和通关策略请谨慎设置，确保符合预期</p>
					<p>• 如果选择了更改营地，请同时设置目标营地</p>
				</el-tab-pane>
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
							<el-select v-model="shark.rule.tt_upway" multiple :clearable="false" placeholder="请选择上楼条件"
								:disabled="!shark.rule.tt_enable">
								<el-option label="打完boss" value="0" :disabled="true" />
								<el-option label="打三个小怪" value="1" />
								<el-option label="开三个宝箱" value="2" />
							</el-select>
						</el-form-item>
						<el-form-item label="下楼条件:">
							<el-select v-model="shark.rule.tt_downway" multiple :clearable="false" placeholder="请选择下楼条件"
								:disabled="!shark.rule.tt_enable">
								<el-option label="有守卫掉血大于指定血量时下降5层" value="1" />
								<el-option label="达到指定层后下降5层" value="2" />
							</el-select>
						</el-form-item>
						<el-form-item v-if="shark.rule.tt_downway && shark.rule.tt_downway.includes('2')" label="指定层级:">
							<el-input-number style="width: 200px" v-model="shark.rule.tt_limit" :min="1" :max="10000"
								:controls="false" placeholder="默认200" :disabled="!shark.rule.tt_enable">
								<template #suffix>
									<span>层</span>
								</template>
							</el-input-number>
							<strong style="margin-left: 10px;"> 打到指定层级就下降</strong>
						</el-form-item>
						<el-form-item v-if="shark.rule.tt_downway && shark.rule.tt_downway.includes('1')" label="指定血量:">
							<el-input-number style="width: 200px" v-model="shark.rule.tt_downblood" :min="1"
								:max="500000" :controls="false" placeholder="默认10000" :disabled="!shark.rule.tt_enable">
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
							<el-input-number style="width: 200px" v-model="shark.rule.tt_sleep" :min="1" :max="999999"
								:controls="false" placeholder="默认60" @blur="handlettSleepBlur"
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
				<!-- 规则配置页签 -->
				<el-tab-pane name="config">
					<template #label>
						<span>
							<i>⚙️</i>
							规则配置
						</span>
					</template>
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
						<el-form-item label="显示预览:" v-if="shark.rule.jzz_choice === '2'">
							<el-checkbox v-model="shark.rule.jzz_showPreview" label="显示队伍配置预览"
								:disabled="!shark.rule.jzz_enable" />
						</el-form-item>
						<!-- 队伍配置展示 -->
						<div
							v-if="shark.rule.jzz_heroList && shark.rule.jzz_showPreview && shark.rule.jzz_choice === '2'">
							<el-card shadow="hover">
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
				</el-tab-pane>
				<!-- 使用说明页签 -->
				<el-tab-pane name="help">
					<template #label>
						<span>
							<i>📖</i>
							使用说明
						</span>
					</template>
					<h3>📝 功能说明</h3>
					<h4>⚔️ 参与方式</h4>
					<ul>
						<li><strong>上阵队伍：</strong>规则：1.守卫之间用','分割，队伍之间用';'分割；2.队伍为-1时，表示不上阵此队伍；3.队伍数量最多4个；
						</li>
					</ul>
					<h4>🛡️ 使用技巧</h4>
					<ul>
						<li><strong>导出数据：</strong>两个面板均可导出CSV文件，方便自己分析</li>
						<li><strong>注意事项：</strong>家族战期间此插件要一直打开，若中间有哪天中断了，导出的队伍信息会不完整，请注意。
						</li>
						<li><strong>数据分析：</strong><br>显示'未参战'的队伍，表示该玩家队伍前一天没补血；<br>一直连败的队伍，表示该玩家队伍每天只补一颗果子。
						</li>
					</ul>
					<h3>🛡️ CSV使用方法</h3>
					<p>• WPS可直接打开CSV文件</p>
					<p>• Excel需要通过导入的方式打开CSV文件<br>
						1.打开一个空白的Excel文件<br>
						2.点击"数据"菜单，选择"从文本/CSV"<br>
						3.选择要导入的CSV文件，点击"导入"<br>
						4.选择要刚导出的CSV文件，一直点击"下一步"，直到导入完成<br>
					</p>
				</el-tab-pane>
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
						<el-form-item label="超时设定:">
							<el-tooltip content="如果不选，则可能因各种原因打不满次数。" placement="top">
								<el-checkbox v-model="shark.rule.zxz_enable_wait" label="超过设定时间后，按默认顺序攻击"
									:disabled="!shark.rule.zxz_enable" />
							</el-tooltip>
						</el-form-item>
						<el-form-item label="最晚等待时间:" v-if="shark.rule.zxz_enable_wait">
							<el-tooltip content="时间超过此时间后，依次攻击左、右、上、中。" placement="top">
								<el-input-number style="width: 200px" v-model="shark.rule.zxz_zTime" :min="0" :max="23"
									:controls="false" placeholder="默认22" :disabled="!shark.rule.zxz_enable">
									<template #suffix>
										<span>点</span>
									</template>
								</el-input-number>
							</el-tooltip>
						</el-form-item>
						<el-form-item label="自动补血:">
							<el-radio-group v-model="shark.rule.zxz_auto_blood_type" :disabled="!shark.rule.zxz_enable">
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
							<el-input-number style="width: 200px" v-model="shark.rule.zxz_sleep" :min="2" :max="999999"
								:controls="false" placeholder="默认60" @blur="handlezxzSleepBlur"
								:disabled="!shark.rule.zxz_enable">
								<template #suffix>
									<span>秒</span>
								</template>
							</el-input-number>
						</el-form-item>
					</el-form>
				</el-tab-pane>
				<!-- 新增：换装页签 -->
				<el-tab-pane name="equip" v-if="shark.rule.zxz_choice === '2' && isLicenseOk">
					<template #label>
						<span>
							<i>🪄</i>
							换装
						</span>
					</template>
					<el-form @submit.prevent>
						<el-form-item label="启用换装:">
							<el-checkbox v-model="shark.rule.zxz_qiyong" label="是" :disabled="!shark.rule.zxz_enable" />
						</el-form-item>
						<el-form-item label="只换装备，不换灵宝:" v-if="shark.rule.zxz_qiyong">
							<el-checkbox v-model="shark.rule.zxz_onlyEquip" label="是" :disabled="!shark.rule.zxz_enable" />
						</el-form-item>
						<el-form-item label="补血前脱光:" v-if="shark.rule.zxz_qiyong">
							<el-checkbox v-model="shark.rule.zxz_down" label="是" :disabled="!shark.rule.zxz_enable" />
						</el-form-item>
						<el-form-item label="" v-if="shark.rule.zxz_qiyong">
							<div style="display:flex; flex-wrap:wrap; gap:8px; align-items:flex-start; width:100%;">
								<el-button type="primary" size="mini" :loading="loadingStates.zxz_heroList"
									:disabled="!shark.rule.zxz_enable"
									@click="() => zxz_initEquipList()">点击记录当前守卫信息，用以恢复初始状态</el-button>
								<el-button type="primary" size="mini" :disabled="!shark.rule.zxz_enable"
									@click="() => zxz_copyEquipFromTeam1(2)">二队复制一队</el-button>
								<el-button type="primary" size="mini" :disabled="!shark.rule.zxz_enable"
									@click="() => zxz_copyEquipFromTeam1(3)">三队复制一队</el-button>
							</div>
						</el-form-item>
						<el-form-item label="装备灵宝(队伍一):" v-if="shark.rule.zxz_qiyong">
							<div style="display:flex; gap:8px; align-items:flex-start; width:100%;">
								<el-input type="textarea" v-model="shark.rule.zxz_equipment1"
									:autosize="{ minRows: 3, maxRows: 8 }" placeholder="请输入装备灵宝"
									:disabled="!shark.rule.zxz_enable" readonly style="flex:1 1 auto; width:100%;" />
								<el-button type="primary" size="mini" style="width: 64px"
									:loading="loadingStates.zxz_heroList" :disabled="!shark.rule.zxz_enable"
									@click="() => zxz_loadEquipList(1)">加载</el-button>

							</div>
						</el-form-item>
						<el-form-item label="装备灵宝(队伍二):" v-if="shark.rule.zxz_qiyong">
							<div style="display:flex; gap:8px; align-items:flex-start; width:100%;">
								<el-input type="textarea" v-model="shark.rule.zxz_equipment2"
									:autosize="{ minRows: 3, maxRows: 8 }" placeholder="请输入装备灵宝"
									:disabled="!shark.rule.zxz_enable" readonly style="flex:1 1 auto; width:100%;" />
								<el-button type="primary" size="mini" style="width: 64px"
									:loading="loadingStates.zxz_heroList" :disabled="!shark.rule.zxz_enable"
									@click="() => zxz_loadEquipList(2)">加载</el-button>
							</div>
						</el-form-item>
						<el-form-item label="装备灵宝(队伍三):" v-if="shark.rule.zxz_qiyong">
							<div style="display:flex; gap:8px; align-items:flex-start; width:100%;">
								<el-input type="textarea" v-model="shark.rule.zxz_equipment3"
									:autosize="{ minRows: 3, maxRows: 8 }" placeholder="请输入装备灵宝"
									:disabled="!shark.rule.zxz_enable" readonly style="flex:1 1 auto; width:100%;" />
								<el-button type="primary" size="mini" style="width: 64px"
									:loading="loadingStates.zxz_heroList" :disabled="!shark.rule.zxz_enable"
									@click="() => zxz_loadEquipList(3)">加载</el-button>

							</div>
						</el-form-item>
					</el-form>
				</el-tab-pane>
				<el-tab-pane name="auto" v-if="isLicenseOk">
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
							<div>
								<el-card v-for="(_, idx) in shark.rule.zxz_attackOrders" :key="'atk-panel-' + idx"
									shadow="never" style="margin-bottom:8px;">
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
				<el-tab-pane name="help">
					<template #label>
						<span>
							<i>📖</i>
							使用说明
						</span>
					</template>
					<h3>📝 功能说明</h3>
					<h4>⚔️ 基本功能</h4>
					<ul>
						<li><strong>诛仙上阵队伍：</strong>输入守卫编号，用逗号分隔，例如：1,2,3,4；为防止输错，首次使用时建议在游戏里手动上阵，然后在插件点击加载</li>
						<li><strong>超时设定：</strong>开启后，插件会在设定时间前严格按照设定规则攻击，如果无法攻击设定的剑，也不会攻击其他剑。如果不开启，插件会一直等待，直到可以攻击设定的剑。
						</li>
						<li><strong>最晚等待时间：</strong>在此时间之前，插件按照设置顺序攻击，超过此时间后，插件按照默认顺序攻击。</li>

					</ul>
					<h4>🏆 VIP功能</h4>
					<ul>
						<li><strong>自动换装：</strong>手动在游戏里穿上合适的装备和灵宝，然后点击换装页的加载按钮，保存后用于换装参考。</li>
						<li><strong>半自动换装：</strong>可在自动攻击设置页关闭自动攻击，然后在面板操作换装</li>
						<li><strong>自定义攻击顺序：</strong>可自定义不同等级阵法下，不同队伍攻击阵法的顺序，如果未设置，则按默认顺序攻击，最晚等待时间在此依然有效。</li>
					</ul>
					<h4>🩸 战斗配置</h4>
					<ul>
						<li><strong>最低血量：</strong>低于此血量时，只打诛仙剑，如果填0，则不限制血量</li>
					</ul>
					<h3>⚠️ 注意事项</h3>
					<ul>
						<li><strong>使用诛仙换装期间，请关闭神铸灵宝的自动穿戴和仙府密藏的自动拆卸宝石</strong></li>
					</ul>

				</el-tab-pane>
			</el-tabs>

		</el-tab-pane>
		<el-tab-pane label="牧野" name="pastoral-battle">
			<el-switch v-model="shark.rule.myzb_enable" size="large" active-text="启用" inactive-text="禁用"
				active-color="#13ce66" inactive-color="#ff4949" :width="120" />
			<el-tabs v-model="myzb_activeTab" :disabled="!shark.rule.myzb_enable">
				<!-- 规则配置页签 -->
				<el-tab-pane name="config">
					<template #label>
						<span>
							<i>⚙️</i>
							规则配置
						</span>
					</template>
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
						<el-form-item label="每次领奖尝试:" v-if="shark.rule.myzb_auto_get">
							<el-input-number style="width: 200px" v-model="shark.rule.myzb_auto_get_times" :min="1"
								:max="10" :controls="false" placeholder="默认1" :disabled="!shark.rule.myzb_enable">
								<template #suffix>
									<span>次</span>
								</template>
							</el-input-number>
							<el-checkbox v-model="shark.rule.myzb_auto_get_not_get" label="不能领也要尝试领取"
								:disabled="!shark.rule.myzb_enable" />
						</el-form-item>
						<el-form-item label="参与方式:" v-if="shark.rule.myzb_auto_up">
							<el-select v-model="shark.rule.myzb_choice" placeholder="请选择参与方式"
								:disabled="!shark.rule.myzb_enable">
								<el-option label="按守卫战力高低自动上阵" value="1" />
								<el-option label="手动配置守卫上阵" value="2" />
							</el-select>
						</el-form-item>
						<el-form-item label="上阵队伍:" v-if="shark.rule.myzb_choice === '2' && shark.rule.myzb_auto_up">
							<el-input v-model="shark.rule.myzb_heroList" placeholder="例如：1,2,3,4;9,10,11"
								@input="myzb_handleHeroListInput" @blur="myzb_handleHeroListBlur"
								:disabled="!shark.rule.myzb_enable">
								<template #append>
									<el-button type="primary" size="mini" :loading="loadingStates.myzb_heroList"
										@click="() => myzb_loadHeroList()">加载</el-button>
								</template>
							</el-input>
						</el-form-item>
						<el-form-item label="显示预览:" v-if="shark.rule.myzb_choice === '2' && shark.rule.myzb_auto_up">
							<el-checkbox v-model="shark.rule.myzb_showPreview" label="显示队伍配置预览"
								:disabled="!shark.rule.myzb_enable" />
						</el-form-item>
						<!-- 队伍配置展示 -->
						<div
							v-if="shark.rule.myzb_heroList && shark.rule.myzb_showPreview && shark.rule.myzb_choice === '2'">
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
				</el-tab-pane>
				<!-- 使用说明页签 -->
				<el-tab-pane name="help">
					<template #label>
						<span>
							<i>📖</i>
							使用说明
						</span>
					</template>
					<h3>📝 功能说明</h3>
					<h4>🎯 基本功能</h4>
					<ul>
						<li><strong>自动报名：</strong>自动参与牧野争霸活动报名</li>
						<li><strong>自动上阵：</strong>自动安排守卫上阵参战</li>
						<li><strong>自动领取奖励：</strong>自动领取活动奖励</li>
					</ul>
					<h4>⚔️ 参与方式</h4>
					<ul>
						<li><strong>按守卫战力高低自动上阵：</strong>系统自动选择战力最高的守卫</li>
						<li><strong>手动配置守卫上阵：</strong>可自定义守卫上阵队伍，支持最多2个队伍</li>
					</ul>
					<h4>🛡️ 队伍配置规则</h4>
					<ul>
						<li><strong>格式要求：</strong>守卫之间用','分割，队伍之间用';'分割</li>
						<li><strong>示例：</strong>1,2,3,4;9,10,11 表示队伍一4个守卫，队伍二3个守卫</li>
						<li><strong>特殊标记：</strong>-1表示不上阵该队伍</li>
						<li><strong>限制：</strong>最多2个队伍，守卫编号不能重复，不能为0</li>
					</ul>
					<h3>💡 使用技巧</h3>
					<ul>
						<li><strong>🎯 队伍配置：</strong>手动配置时可使用格式：1,2,3,4;9,10,11 表示多队伍配置。开启显示预览可直观查看队伍配置，支持拖拽调整。</li>
						<li><strong>🔧 智能校验：</strong>输入时会自动过滤非法字符，移除重复编号和0，超出限制时自动截取。</li>
						<li><strong>⏰ 监测间隔：</strong>建议设置为60分钟，避免过于频繁的检测影响游戏体验。</li>
					</ul>
					<h3>⚠️ 注意事项</h3>
					<p>• 手动配置守卫上阵时，最多支持2个队伍（1个分号）</p>
					<p>• 守卫编号不能重复，不能为0，只允许-1表示不上阵</p>
					<p>• 商店兑换请根据自己的积分情况合理选择</p>
					<p>• 监测间隔不要设置过短，以免影响游戏正常运行</p>
				</el-tab-pane>
			</el-tabs>

		</el-tab-pane>
		<el-tab-pane label="催更" name="donate">
			<div style="text-align: center; padding: 60px 20px; background: #fafafa;">
				<div style="max-width: 500px; margin: 0 auto;">
					<div style="margin-bottom: 40px;">
						<div
							style="width: 80px; height: 80px; background: #ffebee; border-radius: 50%; display: flex; align-items: center; justify-content: center; margin: 0 auto 20px; font-size: 32px;">
							❤️
						</div>
						<h2 style="color: #1976d2; margin-bottom: 16px; font-size: 24px; font-weight: 500;">支持作者</h2>
						<p style="margin-bottom: 12px; font-size: 16px; color: #424242; line-height: 1.6;">
							如果这个工具对您有帮助<br>欢迎打赏支持作者继续开发</p>
						<p style="font-size: 14px; color: #757575; font-style: italic;">催更请备注清楚你的诉求<br>例如：什么模块，什么问题</p>
					</div>
					<el-button type="primary" size="large" @click="showImageDialog = true"
						style="background: #1976d2; border: none; padding: 16px 40px; font-size: 16px; border-radius: 8px; font-weight: 500; transition: all 0.3s ease;">
						查看打赏码
					</el-button>
				</div>
			</div>
			<!-- 图片对话框 -->
			<el-dialog v-model="showImageDialog" width="90%" center>
				<div style="text-align: center; padding: 0;  max-width: 400px; margin: 0 auto;">
					<img src="https://s3.bmp.ovh/imgs/2025/07/28/332916604a3248d4.png" alt="微信打赏码" @error="onImageError"
						style="width: 100%; height: auto; display: block;" />
				</div>
			</el-dialog>
			<el-form-item label="授权码:">
				<el-input v-model="shark.rule.license">
					<template #append>
						<el-button type="primary" size="mini" @click="loadTempLicense">加载临时码</el-button>
						<el-input v-model="shark.rule.tempLicense" style="display: none;">
						</el-input>
					</template>
				</el-input>
			</el-form-item>
			<p style="font-size: 14px; color: #757575; font-style: italic;">20永久享用所有魔法池相关定制插件</p>
			<p style="font-size: 14px; color: #757575; font-style: italic;">付款后凭付款截图找作者获取授权码</p>
			<p style="font-size: 14px; color: #757575; font-style: italic;">售后QQ群:1038460085</p>
		</el-tab-pane>
		<!-- 更新日志页签 -->
		<el-tab-pane label="uLog" name="update">
			<div style="padding: 20px;">
				<h3>版本更新日志</h3>
				<el-select v-model="selectedVersion" placeholder="选择版本" size="small" style="width: 220px;">
					<el-option v-for="log in sortedLogs" :key="log.version" :label="log.version" :value="log.version" />
				</el-select>
				<el-card v-if="selectedLog" shadow="never" style="margin-top: 12px;">
					<template #header>
						<span> <strong>{{ selectedLog.version }}</strong> [{{ selectedLog.date }}]</span>
					</template>
					<ul>
						<li v-for="(item, idx) in selectedLog.items" :key="idx" v-html="item"></li>
					</ul>
				</el-card>
			</div>
		</el-tab-pane>
	</el-tabs>
</template>

<style>
.yz-leave-confirm-box .el-message-box__btns .el-button {
	font-size: 16px !important;
	padding: 12px 24px !important;
	height: auto !important;
	min-width: 90px !important;
}
</style>
