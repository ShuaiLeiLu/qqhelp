<script setup>
import { computed, inject, onMounted, onUnmounted, ref, watch, h, markRaw, nextTick } from 'vue';

// ===== 面板常量 =====
const DEFAULT_OUTER_TAB = 'hero';
const DEFAULT_INNER_TAB = '0';
const DEFAULT_NAV_LEVEL = 'outer';
const DEFAULT_ACTIVE_OUTER_TAB = '';
const CONTENT_NAV_LEVEL = 'content';
const DEFAULT_WINDOW_WIDTH = 1280;
const MOBILE_BREAKPOINT = 640;
const SUBMENU_MOBILE_WIDTH = '92%';
const SUBMENU_DESKTOP_WIDTH = '560px';
const SUBMENU_DESKTOP_COLUMNS = 'repeat(auto-fit, minmax(160px, 1fr))';
const SUBMENU_MOBILE_MULTI_COLUMNS = 'repeat(2, 1fr)';
const SUBMENU_MOBILE_SINGLE_COLUMN = '1fr';
const ZXZ_DEFAULT_INNER_TAB = '5';
const EMPTY_TEXT = '暂无数据';
const RIPE_TEXT = '已成熟';
const ACTION_COLUMN_KEY = 'action';
const NAME_COLUMN_KEY = 'name';
const CARD_TAG_SKIP_KEYS = ['name', 'uid', 'uin', 'id', 'uuid', 'action'];
const CARD_TAG_KEYWORDS = /积分|战力|胜场|排位|rank|qscore|score|power|win/i;
const CARD_TOP_CLASS_MAP = {
  hero: 'panel-card-top-power',
  arena: 'panel-card-top-score',
  expedition: 'panel-card-top-team',
  slt: 'panel-card-top-family',
  yylm: 'panel-card-top-team',
  zxz: 'panel-card-top-power',
  myzb: 'panel-card-top-family',
};
const DEFAULT_CARD_TOP_CLASS = 'panel-card-top-default';
const REQUEST_METHOD_PREFIX = {
  arena: 'getShowData',
  expedition: 'getExpeditionData',
  slt: 'getSltData',
  yylm: 'getYylmData',
  szlb: 'getSzlbData',
  hero: 'getHeroData',
  jzz: 'getJzzData',
  zxz: 'getZxzData',
  myzb: 'getMyzbData',
};
const EXPORT_METHOD_PREFIX = {
  jzz: 'daochuJzz',
  hero: 'daochuHero',
  arena: 'daochuArena',
  expedition: 'daochuExpedition',
  slt: 'daochuSlt',
  yylm: 'daochuYylm',
  szlb: 'daochuSzlb',
  zxz: 'daochuZxz',
  myzb: 'daochuMyzb',
};

/**
 * 创建面板使用的 SVG 图标组件。
 */
const makeIcon = (paths, options = {}) => markRaw({
  name: 'PanelIcon',
  render() {
    return h(
      'svg',
      {
        xmlns: 'http://www.w3.org/2000/svg',
        viewBox: '0 0 24 24',
        width: '1em',
        height: '1em',
        fill: 'none',
        stroke: 'currentColor',
        'stroke-width': options.strokeWidth ?? 1.8,
        'stroke-linecap': 'round',
        'stroke-linejoin': 'round',
        'aria-hidden': 'true',
      },
      paths.map((d) => h('path', { d })),
    );
  },
});

// 一级菜单图标
const MagicStick = makeIcon([
  'M4 20L20 4',
  'M4 4l16 16',
  'M12 3l1 2 2 1-2 1-1 2-1-2-2-1 2-1z',
]);
const Shield = makeIcon([
  'M12 2L4 6v6c0 5 3.5 9 8 10 4.5-1 8-5 8-10V6l-8-4z',
]);
const Promotion = makeIcon([
  'M5 21V3',
  'M19 21V3',
  'M5 9h14',
  'M5 15h14',
]);
const TrendCharts = makeIcon([
  'M3 20V10',
  'M9 20V4',
  'M15 20v-7',
  'M21 20V8',
]);
const DataLine = makeIcon([
  'M3 12l4-4 4 6 4-8 6 10',
]);
const HomeFilled = makeIcon([
  'M3 11l9-8 9 8v10a1 1 0 01-1 1h-5v-7h-6v7H4a1 1 0 01-1-1V11z',
]);
const StarFilled = makeIcon([
  'M12 2l3 7h7l-5.5 4 2 7-6.5-4-6.5 4 2-7L2 9h7z',
]);
const TrophyBase = makeIcon([
  'M6 4h12v5a6 6 0 01-12 0V4z',
  'M9 14h6v4H9z',
  'M10 18h4',
  'M3 5h3v3a3 3 0 01-3-3z',
  'M21 5h-3v3a3 3 0 003-3z',
]);
const Collection = makeIcon([
  'M3 7h18M3 12h18M3 17h18',
]);
// 二级菜单图标
const DataAnalysis = makeIcon(['M4 20V10', 'M10 20V4', 'M16 20V14', 'M22 20H2']);
const Soldier = makeIcon([
  'M12 2a7 7 0 00-7 7v5h14V9a7 7 0 00-7-7z',
  'M5 14v3a2 2 0 002 2h10a2 2 0 002-2v-3',
]);
const Suitcase = makeIcon([
  'M4 8h16v12H4z',
  'M9 8V6a3 3 0 016 0v2',
  'M8 12h8',
]);
const MapLocation = makeIcon([
  'M12 22s-7-7-7-12a7 7 0 1114 0c0 5-7 12-7 12z',
  'M12 11a2 2 0 100-4 2 2 0 000 4z',
]);
const Document = makeIcon([
  'M14 2H6a2 2 0 00-2 2v16a2 2 0 002 2h12a2 2 0 002-2V8z',
  'M14 2v6h6',
  'M8 13h8',
  'M8 17h6',
]);
const Trophy = makeIcon([
  'M6 4h12v5a6 6 0 01-12 0V4z',
  'M9 14h6v4H9z',
  'M10 18h4',
]);
const Coin = makeIcon([
  'M12 22a10 10 0 100-20 10 10 0 000 20z',
  'M9 9h5a2 2 0 010 4h-4a2 2 0 000 4h5',
  'M12 7v10',
]);
const UserFilled = makeIcon([
  'M12 12a4 4 0 100-8 4 4 0 000 8z',
  'M4 21v-2a6 6 0 0112 0v2',
]);
const Present = makeIcon([
  'M3 8h18v12H3z',
  'M3 8l3-4h12l3 4',
  'M12 4v16',
]);
const Medal = makeIcon([
  'M7 4h10l-2 8h-6z',
  'M12 12a5 5 0 100 10 5 5 0 000-10z',
]);
const Flag = makeIcon(['M5 22V4', 'M5 4h12l-3 4 3 4H5']);
const Tools = makeIcon([
  'M14 7l3 3-3 3-3-3z',
  'M11 10l-8 8v3h3l8-8',
]);
const User = makeIcon([
  'M12 12a4 4 0 100-8 4 4 0 000 8z',
  'M4 21v-2a6 6 0 0112 0v2',
]);
const Files = makeIcon([
  'M3 4h12v16H3z',
  'M7 4V2h12v16h-4',
  'M7 8h4',
  'M7 12h4',
]);
const Sort = makeIcon(['M3 6h18', 'M6 12h12', 'M10 18h4']);
// 工具条图标
const Lightning = makeIcon(['M13 2L3 14h7l-1 8 10-12h-7z']);
const Refresh = makeIcon([
  'M3 12a9 9 0 0115-6.7L21 8',
  'M21 3v5h-5',
  'M21 12a9 9 0 01-15 6.7L3 16',
  'M3 21v-5h5',
]);
const Download = makeIcon([
  'M12 3v14',
  'M7 10l5 5 5-5',
  'M5 21h14',
]);

// 菜单配置（一级 + 二级）
const tabConfig = {
  outer: [
    { key: 'hero', name: '魔法池' },
    { key: 'arena', name: '竞技场', taskName: 'battleLoop' },
    { key: 'expedition', name: '远征', taskName: 'yzLoop' },
    { key: 'slt', name: '试炼塔', taskName: 'sltLoop' },
    { key: 'yylm', name: '鱼跃龙门', taskName: 'yylmLoop' },
    { key: 'jzz', name: '家族战', taskName: 'jzzLoop' },
    { key: 'zxz', name: '诛仙阵', taskName: 'zxzLoop' },
    { key: 'myzb', name: '牧野争霸', taskName: 'myzbLoop' }
  ],
  inner: {
    hero: [
      { key: '0', name: '基础', showDonnload: false, icon: 'DataAnalysis' },
      { key: '1', name: '守卫', showDonnload: true, funcName: "upgradeHero", icon: 'Soldier' },
      { key: '2', name: '装备', showDonnload: false, funcName: "upgradeEquipment", icon: 'Suitcase' },
      { key: '3', name: '灵宝', showDonnload: false, funcName: "upgradeLingbao", icon: 'MagicStick' },
      { key: '4', name: '土地', showDonnload: false, icon: 'MapLocation' },
    ],
    arena: [
      { key: '0', name: '战斗记录', showDonnload: false, icon: 'Document' },
      { key: '1', name: '竞技场排名', showDonnload: false, icon: 'Trophy' },
    ],
    expedition: [
      { key: '0', name: '远征奖励', showDonnload: false, icon: 'Coin' },
      { key: '1', name: '队伍信息', showDonnload: true, icon: 'UserFilled' }
    ],
    slt: [
      { key: '0', name: '奖励列表', showDonnload: false, icon: 'Present' },
      { key: '1', name: '队伍信息', showDonnload: false, icon: 'UserFilled' }
    ],
    yylm: [
      // 鱼跃龙门只有 1 个二级菜单（互助信息），无独立二级卡片页价值，
      // 点击一级菜单卡片时直接进入内容页加载数据
    ],
    jzz: [
      { key: '0', name: '玩家战力榜', showDonnload: true, icon: 'DataLine' },
      { key: '1', name: '队伍积分榜', showDonnload: true, icon: 'Medal' },
      { key: '2', name: '家族积分榜', showDonnload: false, icon: 'Flag' },
    ],
    zxz: [
      { key: '5', name: '操作面板', showDonnload: false, funcName: 'zxzOperate', icon: 'Tools' },
      { key: '0', name: '个人记录', showDonnload: false, icon: 'User' },
      { key: '1', name: '全员记录', showDonnload: false, icon: 'Files' },
      { key: '2', name: '族内排行', showDonnload: false, icon: 'Sort' },
      { key: '3', name: '个人榜', showDonnload: false, icon: 'Trophy' },
      { key: '4', name: '家族榜', showDonnload: false, icon: 'Flag' },
    ],
    myzb: [
      { key: '0', name: '族内积分榜', showDonnload: false, icon: 'Sort' },
      { key: '1', name: '西岐榜', showDonnload: false, icon: 'TrophyBase' },
      { key: '2', name: '朝歌榜', showDonnload: false, icon: 'Trophy' },
    ]
  }
};

const outerIconMap = {
  hero: MagicStick,
  arena: Shield,
  expedition: Promotion,
  slt: TrendCharts,
  yylm: DataLine,
  jzz: HomeFilled,
  zxz: StarFilled,
  myzb: TrophyBase,
};
const innerIconMap = {
  DataAnalysis, Soldier, Suitcase, MapLocation,
  Document, Trophy, Coin, UserFilled,
  Present, Medal, Flag,
  Tools, User, Files, Sort,
  MagicStick, DataLine, TrophyBase,
};
const navIconMap = {
  home: HomeFilled,
  fallback: Collection,
};

/**
 * 判断值是否为空值。
 */
const isEmptyValue = (val) => val === '' || val === null || val === undefined;

/**
 * 判断值是否为 0 或空值。
 */
const isZeroOrEmpty = (val) => val === 0 || val === '0' || isEmptyValue(val);

/**
 * 返回排名徽标样式类。
 */
const rankBadgeClass = (rank) => 'panel-rank-bronze';

/**
 * 查找符合条件的列配置。
 */
const findCol = (cols, predicate) => cols.find(predicate);

/**
 * 格式化战斗时间为面板显示格式。
 */
const formatBattleTime = (ts) => {
  if (ts === null || ts === undefined || ts === '') return '';
  if (typeof ts === 'string') {
    const m = ts.match(/(\d{1,2})\/(\d{1,2})\s+(\d{1,2}:\d{1,2}:\d{1,2})/);
    if (m) {
      return `${m[1].padStart(2, '0')}/${m[2].padStart(2, '0')} ${m[3]}`;
    }
    return ts;
  }
  const n = Number(ts);
  if (isNaN(n)) return String(ts);
  const d = new Date(n * 1000);
  if (isNaN(d.getTime())) return String(ts);
  const mm = String(d.getMonth() + 1).padStart(2, '0');
  const dd = String(d.getDate()).padStart(2, '0');
  const hh = String(d.getHours()).padStart(2, '0');
  const mi = String(d.getMinutes()).padStart(2, '0');
  const ss = String(d.getSeconds()).padStart(2, '0');
  return `${mm}/${dd} ${hh}:${mi}:${ss}`;
};

/**
 * 获取竞技场胜负结果样式类。
 */
const arenaResultClass = (iswin) => {
  if (iswin === '胜利' || iswin === '胜') return 'panel-value-success';
  if (iswin === '失败' || iswin === '败') return 'panel-value-danger';
  if (iswin == 1 || iswin === '1' || iswin === true) return 'panel-value-success';
  if (iswin == 0 || iswin === '0' || iswin === false) return 'panel-value-danger';
  return '';
};
/** 模板使用的别名。 */
const getArenaResultClass = arenaResultClass;

/**
 * 获取竞技场积分变化样式类。
 */
const getArenaRstClass = (rst) => {
  const n = Number(rst);
  if (isNaN(n)) return '';
  return n >= 0 ? 'panel-value-success' : 'panel-value-danger';
};

/**
 * 解析成熟时间字符串为时间戳。
 */
const parseRipeTimestamp = (str) => {
  if (!str) return null;
  const m = String(str).match(/(\d{4})[\/\-](\d{1,2})[\/\-](\d{1,2})\s+(\d{1,2}):(\d{1,2}):(\d{1,2})/);
  if (!m) return null;
  return new Date(+m[1], +m[2] - 1, +m[3], +m[4], +m[5], +m[6]).getTime();
};

/**
 * 格式化土地倒计时秒数。
 */
const formatLandCountdown = (seconds) => {
  if (seconds === 0 || seconds === '0') return RIPE_TEXT;
  if (typeof seconds !== 'number' || seconds <= 0) return '';
  const hh = Math.floor(seconds / 3600);
  const mm = Math.floor((seconds % 3600) / 60);
  const ss = seconds % 60;
  return `${String(hh).padStart(2, '0')}:${String(mm).padStart(2, '0')}:${String(ss).padStart(2, '0')}`;
};

/**
 * 获取土地倒计时显示文本。
 */
const getLandCountdownText = (item, now = Date.now()) => {
  const ripeTs = parseRipeTimestamp(item?.harvestTimeStr);
  if (ripeTs) {
    const remaining = Math.floor((ripeTs - now) / 1000);
    if (remaining <= 0) return RIPE_TEXT;
    return formatLandCountdown(remaining);
  }
  if (typeof item?.harvestTime === 'number') return formatLandCountdown(item.harvestTime);
  return '';
};

/**
 * 获取守卫卡片所需列配置。
 */
const getGuardColumns = (cols = []) => ({
  quality: findCol(cols, (c) => c.key === 'qualityStr'),
  level: findCol(cols, (c) => c.key === 'heroLevelWithStar'),
  maxLevel: findCol(cols, (c) => c.key === 'levelUpLimit'),
  power: findCol(cols, (c) => c.key === 'power'),
  atk: findCol(cols, (c) => c.key === 'attackCanAdd'),
  def: findCol(cols, (c) => c.key === 'defendCanAdd'),
  hp: findCol(cols, (c) => c.key === 'physicalCanAdd'),
});

/**
 * 获取装备卡片第一行列配置。
 */
const getEquipmentRow1 = (cols = []) => [
  findCol(cols, (c) => c.key === 'heroName'),
  findCol(cols, (c) => c.key === 'equipLevel'),
  findCol(cols, (c) => c.key === 'equipStarLevel'),
].filter(Boolean);

/**
 * 获取装备卡片第二行非空属性列配置。
 */
const getEquipmentRow2 = (cols = [], item) => {
  const all = [
    findCol(cols, (c) => c.key === 'attack'),
    findCol(cols, (c) => c.key === 'defend'),
    findCol(cols, (c) => c.key === 'physical'),
    findCol(cols, (c) => c.key === 'speed'),
  ].filter(Boolean);
  return all.filter((col) => !isZeroOrEmpty(item?.[col.key]));
};

const shark = inject('shark');

// ===== 导航状态 =====
const navLevel = ref(DEFAULT_NAV_LEVEL);
const outerTab = ref(DEFAULT_OUTER_TAB);
const innerTab = ref(DEFAULT_INNER_TAB);
const activeOuter = ref(DEFAULT_ACTIVE_OUTER_TAB);
const showSubmenuDialog = ref(false);
const submenuDialogKey = ref('');
const currentSubmenuItems = computed(() => tabConfig?.inner?.[submenuDialogKey.value] || []);
const currentSubmenuTitle = computed(() =>
  (tabConfig?.outer || []).find((tab) => tab.key === submenuDialogKey.value)?.name || ''
);
/**
 * 获取指定一级页签默认二级页签。
 */
const getDefaultInnerTab = (outerKey) => {
  if (outerKey === 'zxz') return ZXZ_DEFAULT_INNER_TAB;
  return DEFAULT_INNER_TAB;
};

/**
 * 打开二级菜单弹窗。
 */
const openSubmenuDialog = (outerKey) => {
  submenuDialogKey.value = outerKey;
  showSubmenuDialog.value = true;
};

/**
 * 切换一级页签，存在二级菜单时打开弹窗，否则直接进入内容页。
 */
const switchOuterTab = (tab) => {
  activeOuter.value = tab.key;
  outerTab.value = tab.key;
  if (tabConfig?.inner?.[tab.key]?.length > 0) {
    openSubmenuDialog(tab.key);
    return;
  }
  innerTab.value = DEFAULT_INNER_TAB;
  navLevel.value = CONTENT_NAV_LEVEL;
  refreshPanel();
};

/**
 * 切换二级页签并进入内容页。
 */
const switchInnerTab = (subTab) => {
  innerTab.value = subTab.key;
  navLevel.value = CONTENT_NAV_LEVEL;
  showSubmenuDialog.value = false;
  refreshPanel();
};

/**
 * 返回面板首页并重置导航状态。
 */
const goHome = () => {
  navLevel.value = DEFAULT_NAV_LEVEL;
  showSubmenuDialog.value = false;
  submenuDialogKey.value = '';
  activeOuter.value = DEFAULT_ACTIVE_OUTER_TAB;
  outerTab.value = DEFAULT_OUTER_TAB;
  innerTab.value = DEFAULT_INNER_TAB;
};

const submenuDialogVisible = showSubmenuDialog;
const onClickOuterCard = switchOuterTab;
const onClickInnerCard = switchInnerTab;
const navHome = goHome;

// ===== 主题监听 =====
const isDarkMode = ref(false);
let themeObserver = null;

/**
 * 检测当前页面是否为暗色主题。
 */
const detectTheme = () => {
  if (typeof document === 'undefined') return;
  const classList = document.documentElement.classList;
  isDarkMode.value = classList.contains('dark');
};

/**
 * 初始化主题 MutationObserver。
 */
const initThemeObserver = () => {
  if (typeof document === 'undefined' || typeof MutationObserver === 'undefined') return;
  detectTheme();
  if (themeObserver) {
    themeObserver.disconnect();
    themeObserver = null;
  }
  themeObserver = new MutationObserver((mutations) => {
    mutations.forEach((mutation) => {
      if (mutation.type === 'attributes' && mutation.attributeName === 'class') {
        detectTheme();
      }
    });
  });
  themeObserver.observe(document.documentElement, {
    attributes: true,
    attributeFilter: ['class'],
  });
};

/**
 * 释放主题 MutationObserver。
 */
const destroyThemeObserver = () => {
  if (themeObserver) {
    themeObserver.disconnect();
    themeObserver = null;
  }
};

// ===== 布局监听（防抖） =====
const windowWidth = ref(typeof window !== 'undefined' ? window.innerWidth : DEFAULT_WINDOW_WIDTH);
let resizeTimer = null;

/**
 * 同步当前窗口宽度。
 */
const updateWindowWidth = () => {
  if (typeof window !== 'undefined') {
    windowWidth.value = window.innerWidth;
  }
};

/**
 * 防抖处理窗口 resize 事件。
 */
const onWindowResize = () => {
  if (resizeTimer) clearTimeout(resizeTimer);
  resizeTimer = setTimeout(() => {
    updateWindowWidth();
    resizeTimer = null;
  }, 120);
};

const submenuDialogWidth = computed(() =>
  windowWidth.value <= MOBILE_BREAKPOINT ? SUBMENU_MOBILE_WIDTH : SUBMENU_DESKTOP_WIDTH
);
const confirmDialogWidth = computed(() =>
  windowWidth.value <= MOBILE_BREAKPOINT ? "90%" : "420px"
);
const submenuDialogColumns = computed(() => {
  if (windowWidth.value > MOBILE_BREAKPOINT) {
    return SUBMENU_DESKTOP_COLUMNS;
  }
  const items = tabConfig.inner[submenuDialogKey.value] || [];
  return items.length > 4 ? SUBMENU_MOBILE_MULTI_COLUMNS : SUBMENU_MOBILE_SINGLE_COLUMN;
});

// ===== 土地倒计时 =====
const landTick = ref(0);
let landInterval = null;

/**
 * 启动土地倒计时定时器。
 */
const startLandCountdownTimer = () => {
  if (landInterval) return;
  landInterval = setInterval(() => {
    landTick.value++;
  }, 1000);
};

/**
 * 停止土地倒计时定时器。
 */
const stopLandCountdownTimer = () => {
  if (landInterval) {
    clearInterval(landInterval);
    landInterval = null;
  }
};

/**
 * 获取单条土地倒计时显示文本。
 */
const getLandCountdown = (item) => {
  void landTick.value;
  return getLandCountdownText(item);
};

watch(
  computed(() => outerTab.value === 'hero' && innerTab.value === '4'),
  (active) => {
    if (active) startLandCountdownTimer();
    else stopLandCountdownTimer();
  },
  { immediate: true }
);

// ===== 网络/请求/导出/任务 =====
const tableLoading = ref(false);
const panelData = ref({ data: [], columns: [] });
const doitData = ref({});
const operationDialogVisible = ref(false);
const currentOperationRow = ref(null);
// 通用确认弹窗
const confirmVisible = ref(false);
const confirmConfig = ref({ title: '', message: '', onConfirm: null });
let isRefreshing = false;

/**
 * 根据当前页签生成刷新方法名。
 */
const getRefreshMethodName = () => {
  const prefix = REQUEST_METHOD_PREFIX[outerTab.value];
  if (!prefix) return '';
  if (outerTab.value === 'yylm' || outerTab.value === 'szlb') return prefix;
  return `${prefix}${innerTab.value}`;
};

/**
 * 根据当前页签生成导出方法名。
 */
const getExportMethodName = () => {
  const prefix = EXPORT_METHOD_PREFIX[outerTab.value];
  if (!prefix) return '';
  if (outerTab.value === 'hero' || outerTab.value === 'yylm' || outerTab.value === 'szlb') return prefix;
  return `${prefix}${innerTab.value}`;
};

/**
 * 清空面板数据和操作数据。
 */
const clearPanelState = () => {
  panelData.value.data = [];
  panelData.value.columns = [];
  doitData.value = {};
};

/**
 * 刷新当前面板数据。
 */
const refreshPanel = async () => {
  try {
    if (isRefreshing) return;
    isRefreshing = true;
    tableLoading.value = true;
    if (!outerTab.value) outerTab.value = DEFAULT_OUTER_TAB;
    if (!innerTab.value) innerTab.value = DEFAULT_INNER_TAB;

    const methodName = getRefreshMethodName();
    if (!methodName) {
      tableLoading.value = false;
      return;
    }
    const data = await shark.invoke(methodName);
    const columns = data.columns || [];
    const hasActions = data.doit && Object.keys(data.doit).length > 0;
    if (hasActions && !columns.find((col) => col.key === ACTION_COLUMN_KEY)) {
      columns.push({ name: '功能', key: ACTION_COLUMN_KEY, width: 50 });
    }
    panelData.value = { data: data.data || [], columns };
    doitData.value = data.doit || {};
    if (outerTab.value === 'hero' && innerTab.value === '4') {
      landTick.value++;
    }
    nextTick(() => {
      tableLoading.value = false;
    });
  } catch (err) {
    tableLoading.value = false;
  } finally {
    isRefreshing = false;
  }
};

/**
 * 导出当前页签数据。
 */
const exportData = async () => {
  try {
    const methodName = getExportMethodName();
    if (methodName) {
      const data = await shark.invoke(methodName);
      if (data) {
        await shark.invoke('@createDownload', data.fileName, data.fileData);
      }
    }
  } catch (err) {
    console.error('导出失败:', err);
  }
};

/**
 * 强制刷新当前页签数据。
 */
const refreshCurrentTab = async () => {
  try {
    if (isRefreshing) isRefreshing = false;
    await refreshPanel();
  } catch (err) {
    console.error('刷新失败:', err);
    isRefreshing = false;
  }
};

/**
 * 启动当前一级页签配置的任务。
 */
const startTask = async () => {
  try {
    const currentTab = tabConfig.outer.find((tab) => tab.key === outerTab.value);
    if (!currentTab || !currentTab.taskName) {
      console.error('当前页签没有配置taskName');
      return;
    }
    await shark.invoke('taskStart', currentTab.taskName);
  } catch (err) {
    console.error('任务启动失败:', err);
  }
};

/**
 * 判断当前页签是否配置任务名。
 */
const hasCurrentTaskName = () => {
  const currentTab = tabConfig.outer.find((tab) => tab.key === outerTab.value);
  return currentTab && currentTab.taskName;
};

/**
 * 获取当前二级页签配置。
 */
const getCurrentInnerTab = () => {
  const innerTabs = tabConfig.inner[outerTab.value] || [];
  return innerTabs.find((tab) => tab.key === innerTab.value);
};

/**
 * 打开操作弹窗。
 */
const showOperationDialog = (row) => {
  currentOperationRow.value = row;
  operationDialogVisible.value = true;
};
const openOperationDialog = showOperationDialog;

/**
 * 执行当前行对应操作。
 */
const executeOperation = async (opName) => {
  try {
    operationDialogVisible.value = false;
    const row = currentOperationRow.value;
    const firstColumnKey = panelData.value.columns[0]?.key;
    const param = row[firstColumnKey];
    const currentInnerTabs = tabConfig.inner[outerTab.value];
    const currentTab = currentInnerTabs?.find((tab) => tab.key === innerTab.value);
    const funcName = currentTab?.funcName;
    if (!funcName) return;
    const params = { key: param, command: opName, ...doitData.value[opName] };
    const ret = await shark.invoke(funcName, params);
    if (ret) refreshCurrentTab();
    currentOperationRow.value = null;
  } catch (error) {
    operationDialogVisible.value = true;
  }
};

/**
 * 诛仙阵操作面板：点击队伍的换装方案按钮
 * @param {{ id: number, name: string }} opt 方案对象
 * @param {number} teamIndex 队伍编号
 */
const zxzClickOperateOpt = (opt, teamIndex) => {
  const optId = opt?.id;
  askConfirm(
    '切换换装方案',
    `确认将队伍${numberToChinese(teamIndex)}切换到方案【${opt?.name ?? optId}】？将替换当前守卫的装备(灵宝)。`,
    async () => {
      console.log('zxz operate:', { teamIndex, optId });
      try {
        await shark.invoke('zxzOperate', { type: 1, teamIndex, optId });
        await refreshCurrentTab();
      } catch (e) {
        console.error('换装失败:', e);
      }
    }
  );
};

/**
 * 数字转中文（一、二、三、...、十、十一）
 * @param {number} n
 * @returns {string}
 */
const numberToChinese = (n) => {
  if (!Number.isFinite(n) || n <= 0) return String(n ?? "");
  if (n < 11) return ["一", "二", "三", "四", "五", "六", "七", "八", "九", "十"][n - 1];
  if (n < 20) return "十" + ["一", "二", "三", "四", "五", "六", "七", "八", "九"][n - 11];
  return String(n);
};

/**
 * 计算换装方案按钮的布局列数：1个=1列，2个=2列，3个及以上=3列
 * @param {Array<any>} opts 方案按钮列表
 * @returns {Record<string, string>} style对象
 */
const zxzGetOptGridStyle = (opts) => {
  const count = Array.isArray(opts) ? opts.length : 0;
  const cols = count <= 1 ? 1 : (count === 2 ? 2 : 3);
  return { gridTemplateColumns: `repeat(${cols}, 1fr)` };
};

// 弹出通用确认框
const askConfirm = (title, message, onConfirm) => {
  confirmConfig.value = { title, message, onConfirm };
  confirmVisible.value = true;
};

const handleConfirm = async () => {
  const cfg = confirmConfig.value;
  confirmVisible.value = false;
  if (cfg.onConfirm) await cfg.onConfirm();
};

const zxzRecordCurrentInfo = () => {
  askConfirm(
    '记录当前信息',
    '确认将当前所有英雄的装备(灵宝)作为初始配置保存？后续恢复初始妆扮将还原到该状态。',
    async () => {
      try {
        await shark.invoke('initZxzEquipList');
        await refreshCurrentTab();
      } catch (e) {
        console.error('记录当前信息失败:', e);
      }
    }
  );
};

const zxzRecoverInitOutfit = () => {
  askConfirm(
    '恢复初始妆扮',
    '确认将所有英雄还原到已记录的初始装备(灵宝)？该操作会清空当前战斗换装。',
    async () => {
      try {
        await shark.invoke('zxzOperate', { type: 2 });
        await refreshCurrentTab();
      } catch (e) {
        console.error('恢复初始妆扮失败:', e);
      }
    }
  );
};

const zxzCheckOutfit = () => {
  askConfirm(
    '换装检测',
    '确认执行换装检测？将按当前选中的换装方案校验所有守卫的装备(灵宝)是否到位。',
    async () => {
      try {
        const ret = await shark.invoke('zxzCheckOutfit');
        console.log('换装检测:', ret);
        await refreshCurrentTab();
      } catch (e) {
        console.error('换装检测失败:', e);
      }
    }
  );
};

watch(outerTab, (newTab, oldTab) => {
  if (newTab !== oldTab && newTab !== undefined && navLevel.value === CONTENT_NAV_LEVEL) {
    if (isRefreshing) isRefreshing = false;
    clearPanelState();
    if (tabConfig.inner[newTab]) innerTab.value = getDefaultInnerTab(newTab);
    refreshPanel();
  }
}, { immediate: false });

watch(innerTab, (newTab, oldTab) => {
  if (tabConfig.inner[outerTab.value] && newTab !== oldTab && newTab !== undefined && navLevel.value === CONTENT_NAV_LEVEL) {
    if (isRefreshing) isRefreshing = false;
    clearPanelState();
    refreshPanel();
  }
}, { immediate: false });

const reloadCurrentTab = startTask;

// ===== 数据预处理 =====
const activeList = computed(() => panelData.value.data || []);
const columns = computed(() => panelData.value.columns || []);

const hasOperations = () => doitData.value && Object.keys(doitData.value).length > 0;
const cardTitleKey = computed(() => {
  if (columns.value.length === 0) return NAME_COLUMN_KEY;
  const found = columns.value.find((c) => c.key === NAME_COLUMN_KEY);
  return found ? found.key : columns.value[0].key;
});
const cardTagKey = computed(() => {
  const skipKeys = new Set(CARD_TAG_SKIP_KEYS);
  for (const c of columns.value) {
    if (skipKeys.has(c.key)) continue;
    if (c.key === cardTitleKey.value) continue;
    if (CARD_TAG_KEYWORDS.test(`${c.name || ''}${c.key || ''}`)) return c.key;
  }
  return null;
});
const cardTagColumn = computed(() => {
  if (!cardTagKey.value) return null;
  return columns.value.find((c) => c.key === cardTagKey.value) || null;
});
const cardBodyColumns = computed(() => {
  const skipKeys = new Set([cardTitleKey.value, cardTagKey.value, ACTION_COLUMN_KEY]);
  return columns.value.filter((c) => !skipKeys.has(c.key));
});
const cardTopClass = computed(() => {
  if (outerTab.value === 'jzz' && innerTab.value === '0') return 'panel-card-top-power';
  if (outerTab.value === 'jzz' && innerTab.value === '1') return 'panel-card-top-team';
  if (outerTab.value === 'jzz' && innerTab.value === '2') return 'panel-card-top-family';
  return CARD_TOP_CLASS_MAP[outerTab.value] || DEFAULT_CARD_TOP_CLASS;
});

const isHeroBaseTabRef = computed(() => outerTab.value === 'hero' && innerTab.value === '0');
const isGuardTabRef = computed(() => outerTab.value === 'hero' && innerTab.value === '1');
const isEquipmentTabRef = computed(() => outerTab.value === 'hero' && innerTab.value === '2');
const isLingbaoTabRef = computed(() => outerTab.value === 'hero' && innerTab.value === '3');
const isLandTabRef = computed(() => outerTab.value === 'hero' && innerTab.value === '4');
const isArenaBattleRef = computed(() => outerTab.value === 'arena' && innerTab.value === '0');
const isArenaRankRef = computed(() => outerTab.value === 'arena' && innerTab.value === '1');
const isExpeditionRewardRef = computed(() => outerTab.value === 'expedition' && innerTab.value === '0');
const isExpeditionTeamRef = computed(() => outerTab.value === 'expedition' && innerTab.value === '1');
const isSltRewardRef = computed(() => outerTab.value === 'slt' && innerTab.value === '0');
const isSltTeamRef = computed(() => outerTab.value === 'slt' && innerTab.value === '1');
const isJzzFamilyScoreRef = computed(() => outerTab.value === 'jzz' && innerTab.value === '2');
const isZxzPersonalRef = computed(() => outerTab.value === 'zxz' && innerTab.value === '0');
const isZxzAllRef = computed(() => outerTab.value === 'zxz' && innerTab.value === '1');
const isZxzFamilyRankRef = computed(() => outerTab.value === 'zxz' && innerTab.value === '2');
const isZxzPersonalRankRef = computed(() => outerTab.value === 'zxz' && innerTab.value === '3');
const isZxzFamilyGlobalRankRef = computed(() => outerTab.value === 'zxz' && innerTab.value === '4');
const isMyzbRef = computed(() => outerTab.value === 'myzb');

const magicBaseMap = computed(() => {
  const map = {};
  activeList.value.forEach((row) => {
    if (row?.name1) map[row.name1] = row.value1 ?? '';
    if (row?.name2) map[row.name2] = row.value2 ?? '';
  });
  return map;
});
const getMagicBaseValue = (name) => magicBaseMap.value?.[name] ?? '';
const magicBaseItems = computed(() => [
  {
    title: '基础信息',
    items: [
      { label: '守卫总数', value: getMagicBaseValue('守卫总数'), highlight: true },
      { label: '竞技场战力', value: getMagicBaseValue('竞技场战力'), highlight: true },
      { label: '空闲装备', value: getMagicBaseValue('空闲装备'), highlight: true },
      { label: '空闲灵宝', value: getMagicBaseValue('空闲灵宝'), highlight: true },
    ],
  },
  {
    title: '核心资源',
    items: [
      { label: '星星石', value: getMagicBaseValue('星星石'), highlight: true },
      { label: '灵宝晶片', value: getMagicBaseValue('灵宝晶片'), highlight: true },
      { label: '纯元灵粹', value: getMagicBaseValue('纯元灵粹'), highlight: true },
      { label: '圣辉灵粹', value: getMagicBaseValue('圣辉灵粹'), highlight: true },
      { label: '玄妙灵粹', value: getMagicBaseValue('玄妙灵粹'), highlight: true },
    ],
  },
  {
    title: '经验果',
    items: [
      { label: '普通', value: getMagicBaseValue('普通经验果'), highlight: true },
      { label: '中级', value: getMagicBaseValue('中级经验果'), highlight: true },
      { label: '高级', value: getMagicBaseValue('高级经验果'), highlight: true },
      { label: '特级', value: getMagicBaseValue('特级经验果'), highlight: true },
    ],
  },
  {
    title: '体力果',
    items: [
      { label: '普通', value: getMagicBaseValue('普通体力果'), highlight: true },
      { label: '中级', value: getMagicBaseValue('中级体力果'), highlight: true },
      { label: '高级', value: getMagicBaseValue('高级体力果'), highlight: true },
      { label: '特级', value: getMagicBaseValue('特级体力果'), highlight: true },
    ],
  },
]);
const topPowerCard = computed(() => ({ vip: getMagicBaseValue('VIP授权') }));

const guardColumns = computed(() => getGuardColumns(columns.value));
const guardRow1 = computed(() => [guardColumns.value.quality, guardColumns.value.level, guardColumns.value.maxLevel].filter(Boolean));
const guardRow2 = computed(() => [guardColumns.value.atk, guardColumns.value.def, guardColumns.value.hp].filter(Boolean));
const processedGuardData = computed(() => activeList.value.map((item) => ({ ...item, row1: guardRow1.value, row2: guardRow2.value })));

const equipmentRow1 = computed(() => getEquipmentRow1(columns.value));
const processedEquipmentData = computed(() => activeList.value.map((item) => ({
  ...item,
  row1: equipmentRow1.value,
  row2: getEquipmentRow2(columns.value, item),
})));

const lingbaoColumns = computed(() => [
  findCol(columns.value, (c) => c.key === 'heroName'),
  findCol(columns.value, (c) => c.key === 'lingbaoLevel'),
  findCol(columns.value, (c) => c.key === 'lingbaoStar'),
].filter(Boolean));
const processedLingbaoData = computed(() => activeList.value.map((item) => ({ ...item, columns: lingbaoColumns.value })));

const expeditionTeamColumns = computed(() => [
  findCol(columns.value, (c) => c.key === 'space'),
  findCol(columns.value, (c) => c.key === 'leveluprate'),
].filter(Boolean));
const arenaRankColumns = computed(() => [
  findCol(columns.value, (c) => c.key === 'dw'),
  findCol(columns.value, (c) => c.key === 's'),
].filter(Boolean));

/**
 * 解析 jzz 队伍战力/积分字符串为渲染对象。
 */
const parseJzzTeamData = (powerStr, qscoreStr) => {
  const teams = [];
  let total = null;
  const parsePart = (str) => {
    if (!str || typeof str !== 'string') return [];
    return str.split(';').filter(Boolean).map((part) => {
      const [name, val] = part.split('：');
      return { name: (name || '').trim(), val: (val || '').trim() };
    }).filter((x) => x.name);
  };
  const powerMap = {};
  parsePart(powerStr).forEach((p) => {
    if (p.name === '合计') total = { name: '合计', power: p.val, score: '', win: '' };
    else { powerMap[p.name] = p.val; teams.push({ name: p.name, power: p.val, score: '', win: '' }); }
  });
  parsePart(qscoreStr).forEach((p) => {
    const [score, win] = p.val.split('|');
    if (p.name === '合计') {
      if (!total) total = { name: '合计', power: '', score: '', win: '' };
      total.score = (score || '').trim();
      total.win = (win || '').trim();
    } else {
      const team = teams.find((t) => t.name === p.name);
      if (team) { team.score = (score || '').trim(); team.win = (win || '').trim(); }
      else teams.push({ name: p.name, power: powerMap[p.name] || '', score: (score || '').trim(), win: (win || '').trim() });
    }
  });
  return { teams, total };
};

const jzzTeamList = computed(() => activeList.value.map((item) => ({
  ...item,
  teamData: parseJzzTeamData(item.power, item.qscore),
})));
const yzTeamRows = computed(() => activeList.value.map((item) => ({
  ...item,
  memberRows: Array.isArray(item?.member) ? item.member : [],
})));
const landCards = computed(() => activeList.value.map((item, index) => ({
  ...item,
  countdownText: getLandCountdown(item) || '',
  landTitle: `土地${index + 1}`,
})));

const getCardTitleKey = () => cardTitleKey.value;
const getCardTagColumn = () => cardTagColumn.value;
const getCardTopClass = () => cardTopClass.value;
const getCardBodyColumns = () => cardBodyColumns.value;
const getExpeditionTeamColumns = () => expeditionTeamColumns.value;
const getArenaRankColumns = () => arenaRankColumns.value;
const isHeroBaseTabFn = () => isHeroBaseTabRef.value;
const isHeroGuardTabFn = () => isGuardTabRef.value;
const isHeroEquipmentTabFn = () => isEquipmentTabRef.value;
const isHeroLingbaoTabFn = () => isLingbaoTabRef.value;
const isHeroLandTabFn = () => isLandTabRef.value;
const isArenaBattleTabFn = () => isArenaBattleRef.value;
const isArenaRankTabFn = () => isArenaRankRef.value;
const isExpeditionRewardTabFn = () => isExpeditionRewardRef.value;
const isExpeditionTeamTabFn = () => isExpeditionTeamRef.value;
const isSltRewardTabFn = () => isSltRewardRef.value;
const isSltTeamTabFn = () => isSltTeamRef.value;
const isJzzFamilyScoreTabFn = () => isJzzFamilyScoreRef.value;
const isZxzPersonalTabFn = () => isZxzPersonalRef.value;
const isZxzAllTabFn = () => isZxzAllRef.value;
const isZxzFamilyRankTabFn = () => isZxzFamilyRankRef.value;
const isZxzPersonalRankTabFn = () => isZxzPersonalRankRef.value;
const isZxzFamilyGlobalRankTabFn = () => isZxzFamilyGlobalRankRef.value;
const isMyzbTabFn = () => isMyzbRef.value;

/**
 * 获取一级菜单图标组件。
 */
const getOuterIcon = (key) => outerIconMap[key] || navIconMap.fallback;

/**
 * 获取二级菜单图标组件。
 */
const getInnerIcon = (outerKey, subTab) => {
  if (subTab?.icon && innerIconMap[subTab.icon]) return innerIconMap[subTab.icon];
  return getOuterIcon(outerKey);
};

/**
 * 获取卡片头部标签样式类。
 */
const getHeaderTagClass = (column) => {
  const valueClass = getValueColorClass(column);
  if (valueClass === 'panel-value-score') return 'panel-header-tag-score';
  if (valueClass === 'panel-value-win') return 'panel-header-tag-win';
  return 'panel-header-tag-power';
};

/**
 * 获取字段值语义颜色样式类。
 */
const getValueColorClass = (column) => {
  if (!column) return '';
  const name = (column.name || '').toString();
  const key = (column.key || '').toString();
  if (/power|战力|attack/i.test(name) || /power|attack/i.test(key)) return 'panel-value-power';
  if (/score|积分|qscore|qsc/i.test(name) || /score|qscore|qsc/i.test(key)) return 'panel-value-score';
  if (/win|胜场|胜/i.test(name) || /win|vic/i.test(key)) return 'panel-value-win';
  return '';
};

// 模板仍使用旧名（函数形式），保留兼容别名指向新函数。
const isHeroBaseTab = isHeroBaseTabFn;
const isHeroGuardTab = isHeroGuardTabFn;
const isHeroEquipmentTab = isHeroEquipmentTabFn;
const isHeroLingbaoTab = isHeroLingbaoTabFn;
const isHeroLandTab = isHeroLandTabFn;
const isArenaBattleTab = isArenaBattleTabFn;
const isArenaRankTab = isArenaRankTabFn;
const isExpeditionRewardTab = isExpeditionRewardTabFn;
const isExpeditionTeamTab = isExpeditionTeamTabFn;
const isSltRewardTab = isSltRewardTabFn;
const isSltTeamTab = isSltTeamTabFn;
const isJzzFamilyScoreTab = isJzzFamilyScoreTabFn;
const isZxzPersonalTab = isZxzPersonalTabFn;
const isZxzAllTab = isZxzAllTabFn;
const isZxzFamilyRankTab = isZxzFamilyRankTabFn;
const isZxzPersonalRankTab = isZxzPersonalRankTabFn;
const isZxzFamilyGlobalRankTab = isZxzFamilyGlobalRankTabFn;
const isMyzbTab = isMyzbTabFn;

onMounted(() => {
  if (typeof window !== 'undefined') {
    updateWindowWidth();
    window.addEventListener('resize', onWindowResize);
  }
  initThemeObserver();
});
onUnmounted(() => {
  if (typeof window !== 'undefined') {
    window.removeEventListener('resize', onWindowResize);
  }
  if (resizeTimer) {
    clearTimeout(resizeTimer);
    resizeTimer = null;
  }
  stopLandCountdownTimer();
  destroyThemeObserver();
});
</script>
<template>
  <div :class="{ 'panel-theme-dark': isDarkMode, 'panel-theme-light': !isDarkMode }">
    <!-- 左上角导航：仅保留返回主页按钮（玻璃态） -->
    <div class="panel-nav-bar">
      <button v-if="navLevel !== DEFAULT_NAV_LEVEL" class="panel-nav-btn" @click="navHome" title="返回主页">
        <el-icon>
          <HomeFilled />
        </el-icon>
        <span>返回主页</span>
      </button>
    </div>

    <!-- ===== 一级页签卡片（点击弹窗显示二级菜单） ===== -->
    <div v-if="navLevel === DEFAULT_NAV_LEVEL" class="panel-nav-view">
      <div class="panel-nav-grid panel-nav-grid--outer">
        <div v-for="tab in tabConfig.outer" :key="tab.key" class="panel-nav-card panel-nav-card--outer"
          :class="{ 'is-selected': activeOuter === tab.key }" @click="onClickOuterCard(tab)">
          <el-icon class="panel-icon-box panel-icon-box--lg">
            <component :is="getOuterIcon(tab.key)" />
          </el-icon>
          <span class="panel-nav-text">{{ tab.name }}</span>
        </div>
      </div>
    </div>

    <!-- ===== 内容页签（数据面板） ===== -->
    <template v-else>
      <!-- 内容页签工具条（保留原有刷新/导出/任务启动；标题文字移除以避免与左上角返回按钮重叠） -->
      <div class="panel-content-toolbar">
        <div class="panel-content-actions">
          <span v-if="hasCurrentTaskName()" class="panel-content-action" @click="reloadCurrentTab" title="启动任务">
            <el-icon>
              <Lightning />
            </el-icon>
            <span>启动</span>
          </span>
          <span v-if="getCurrentInnerTab()?.showDonnload" class="panel-content-action" @click="exportData" title="导出数据">
            <el-icon>
              <Download />
            </el-icon>
            <span>导出</span>
          </span>
          <span class="panel-content-action" @click="refreshCurrentTab" title="刷新数据">
            <el-icon>
              <Refresh />
            </el-icon>
            <span>刷新</span>
          </span>
        </div>
      </div>
      <!-- 顶部加载条 -->
      <div v-show="tableLoading" class="loading-bar"></div>
      <!-- 通用卡片视图（全部页签统一为卡片化展示） -->
      <div v-loading="tableLoading" class="panel-card-view">
        <div class="panel-card-grid">
          <template v-if="isHeroBaseTab()">
            <div class="panel-card panel-card-top-power panel-card--overview">
              <div class="panel-card-header">
                <span class="panel-card-title">玩家数据总览</span>
                <span class="panel-header-tag panel-header-tag-score">VIP：{{ topPowerCard.vip }}</span>
              </div>
              <div class="panel-card-body">
                <template v-for="(group, gi) in magicBaseItems" :key="group.title">
                  <div v-if="gi > 0" class="panel-section-divider"></div>
                  <div class="panel-rank-badge panel-rank-bronze panel-rank-badge--name">{{ group.title }}</div>
                  <div class="panel-card-row panel-card-row--auto panel-card-row--n4">
                    <div v-for="item in group.items" :key="item.label" class="panel-card-cell">
                      <div class="panel-cell-label">{{ item.label }}</div>
                      <div class="panel-cell-value" :class="{ 'panel-value-primary': item.highlight }">{{ item.value }}
                      </div>
                    </div>
                  </div>
                </template>
              </div>
            </div>
          </template>
          <!-- jzz 玩家战力榜：内嵌 panel-team-table -->
          <template v-else-if="outerTab === 'jzz' && innerTab === '0'">
            <div v-for="(item, idx) in jzzTeamList" :key="idx" class="panel-card"
              :class="[getCardTopClass(), hasOperations() ? 'panel-card--actionable' : 'panel-card--static']">
              <div class="panel-card-header">
                <span class="panel-rank-badge" :class="rankBadgeClass(idx + 1)">{{ idx + 1 }}</span>
                <span class="panel-rank-badge panel-rank-bronze panel-rank-badge--name">{{ item.name }}</span>
                <span class="panel-header-tag panel-header-tag-score" title="积分排行">积#{{ item.qrang }}</span>
              </div>
              <div class="panel-card-body">
                <div class="panel-team-table">
                  <div class="panel-team-head">
                    <div class="panel-team-cell">队伍</div>
                    <div class="panel-team-cell">战力</div>
                    <div class="panel-team-cell">积分</div>
                    <div class="panel-team-cell">胜场</div>
                  </div>
                  <div v-for="team in item.teamData.teams" :key="team.name" class="panel-team-row">
                    <div class="panel-team-cell panel-team-name">{{ team.name }}</div>
                    <div class="panel-team-cell panel-value-power">{{ team.power }}</div>
                    <div class="panel-team-cell panel-value-score">{{ team.score }}</div>
                    <div class="panel-team-cell panel-value-win">{{ team.win }}</div>
                  </div>
                  <div v-if="item.teamData.total" class="panel-team-row panel-team-total">
                    <div class="panel-team-cell panel-team-name">合计</div>
                    <div class="panel-team-cell panel-value-power">{{ item.teamData.total.power }}</div>
                    <div class="panel-team-cell panel-value-score">{{ item.teamData.total.score }}</div>
                    <div class="panel-team-cell panel-value-win">{{ item.teamData.total.win }}</div>
                  </div>
                </div>
              </div>
              <div v-if="hasOperations()" class="panel-card-footer">
                <button class="operation-btn" @click="openOperationDialog(item)">操作</button>
              </div>
            </div>
          </template>
          <!-- 家族战家族积分榜卡片：名字继承铜色 pill 背景；body 2 cell（家族编号/排名） -->
          <template v-else-if="isJzzFamilyScoreTab()">
            <div v-for="(item, idx) in activeList" :key="idx" class="panel-card"
              :class="[getCardTopClass(), hasOperations() ? 'panel-card--actionable' : 'panel-card--static']">
              <div class="panel-card-header">
                <span class="panel-rank-badge panel-rank-bronze panel-rank-badge--name">{{ item.name }}</span>
                <span v-if="getCardTagColumn()" class="panel-header-tag" :class="getHeaderTagClass(getCardTagColumn())">
                  {{ getCardTagColumn().name }} {{ item[getCardTagColumn().key] }}
                </span>
              </div>
              <div class="panel-card-body">
                <div class="panel-card-row panel-card-row--auto panel-card-row--n2">
                  <div v-for="col in getCardBodyColumns()" :key="col.key" class="panel-card-cell">
                    <div class="panel-cell-label">{{ col.name }}</div>
                    <div class="panel-cell-value" :class="getValueColorClass(col)">{{ item[col.key] }}</div>
                  </div>
                </div>
              </div>
              <div v-if="hasOperations()" class="panel-card-footer">
                <button class="operation-btn" @click="openOperationDialog(item)">操作</button>
              </div>
            </div>
          </template>
          <!-- 诛仙阵个人记录 / 全员记录卡片：昵称继承铜色 pill 背景；body 4 cell（攻击阵法/阵法等级/造成伤害/攻击时间） -->
          <template v-else-if="isZxzPersonalTab() || isZxzAllTab()">
            <div v-for="(item, idx) in activeList" :key="idx" class="panel-card"
              :class="[getCardTopClass(), hasOperations() ? 'panel-card--actionable' : 'panel-card--static']">
              <div class="panel-card-header">
                <span class="panel-rank-badge panel-rank-bronze panel-rank-badge--name">{{ item.nick }}</span>
                <span v-if="getCardTagColumn()" class="panel-header-tag" :class="getHeaderTagClass(getCardTagColumn())">
                  {{ getCardTagColumn().name }} {{ item[getCardTagColumn().key] }}
                </span>
              </div>
              <div class="panel-card-body">
                <div class="panel-card-row panel-card-row--auto panel-card-row--n2">
                  <div v-for="col in getCardBodyColumns().slice(0, 2)" :key="col.key" class="panel-card-cell">
                    <div class="panel-cell-label">{{ col.key === 'lv' ? item.name : col.name }}</div>
                    <div class="panel-cell-value" :class="getValueColorClass(col)">{{ item[col.key] }}</div>
                  </div>
                </div>
                <div v-if="getCardBodyColumns().length > 2"
                  class="panel-card-row panel-card-row--auto panel-card-row--n2">
                  <div v-for="col in getCardBodyColumns().slice(2, 4)" :key="col.key" class="panel-card-cell">
                    <div class="panel-cell-label">{{ col.name }}</div>
                    <div class="panel-cell-value" :class="getValueColorClass(col)">
                      <template v-if="col.key === 'ts'">{{ formatBattleTime(item[col.key]) }}</template>
                      <template v-else>{{ item[col.key] }}</template>
                    </div>
                  </div>
                </div>
              </div>
              <div v-if="hasOperations()" class="panel-card-footer">
                <button class="operation-btn" @click="openOperationDialog(item)">操作</button>
              </div>
            </div>
          </template>
          <!-- 诛仙阵族内排行 / 个人榜卡片：昵称铜色 pill + 黄色 tag 徽标（QQ:xxx 样式）；body 2 cell（排名/分数） -->
          <template v-else-if="isZxzFamilyRankTab() || isZxzPersonalRankTab()">
            <div v-for="(item, idx) in activeList" :key="idx" class="panel-card"
              :class="[getCardTopClass(), hasOperations() ? 'panel-card--actionable' : 'panel-card--static']">
              <div class="panel-card-header">
                <span class="panel-rank-badge panel-rank-bronze panel-rank-badge--name">{{ item.nick }}</span>
                <span class="panel-header-tag panel-header-tag-score" :title="item.uin">QQ:{{ item.uin }}</span>
              </div>
              <div class="panel-card-body">
                <div class="panel-card-row panel-card-row--auto panel-card-row--n2">
                  <div class="panel-card-cell">
                    <div class="panel-cell-label">排名</div>
                    <div class="panel-cell-value">{{ item.idx }}</div>
                  </div>
                  <div class="panel-card-cell">
                    <div class="panel-cell-label">分数</div>
                    <div class="panel-cell-value">{{ item.score }}</div>
                  </div>
                </div>
              </div>
              <div v-if="hasOperations()" class="panel-card-footer">
                <button class="operation-btn" @click="openOperationDialog(item)">操作</button>
              </div>
            </div>
          </template>
          <!-- 牧野争霸三页共用卡片：昵称铜色 pill 背景；body 2 cell（排名/QQ） -->
          <template v-else-if="isMyzbTab()">
            <div v-for="(item, idx) in activeList" :key="idx" class="panel-card"
              :class="[getCardTopClass(), hasOperations() ? 'panel-card--actionable' : 'panel-card--static']">
              <div class="panel-card-header">
                <span class="panel-rank-badge panel-rank-bronze panel-rank-badge--name">{{ item.nick }}</span>
                <span v-if="getCardTagColumn()" class="panel-header-tag" :class="getHeaderTagClass(getCardTagColumn())">
                  {{ getCardTagColumn().name }} {{ item[getCardTagColumn().key] }}
                </span>
              </div>
              <div class="panel-card-body">
                <div class="panel-card-row panel-card-row--auto panel-card-row--n2">
                  <div v-for="col in getCardBodyColumns()" :key="col.key" class="panel-card-cell">
                    <div class="panel-cell-label">{{ col.name }}</div>
                    <div class="panel-cell-value" :class="getValueColorClass(col)">{{ item[col.key] }}</div>
                  </div>
                </div>
              </div>
              <div v-if="hasOperations()" class="panel-card-footer">
                <button class="operation-btn" @click="openOperationDialog(item)">操作</button>
              </div>
            </div>
          </template>
          <!-- 诛仙阵家族榜卡片：家族名继承铜色 pill 背景；body 2 cell（排名/等级） -->
          <template v-else-if="isZxzFamilyGlobalRankTab()">
            <div v-for="(item, idx) in activeList" :key="idx" class="panel-card"
              :class="[getCardTopClass(), hasOperations() ? 'panel-card--actionable' : 'panel-card--static']">
              <div class="panel-card-header">
                <span class="panel-rank-badge panel-rank-bronze panel-rank-badge--name">{{ item.name }}</span>
                <span v-if="getCardTagColumn()" class="panel-header-tag" :class="getHeaderTagClass(getCardTagColumn())">
                  {{ getCardTagColumn().name }} {{ item[getCardTagColumn().key] }}
                </span>
              </div>
              <div class="panel-card-body">
                <div class="panel-card-row panel-card-row--auto panel-card-row--n2">
                  <div v-for="col in getCardBodyColumns()" :key="col.key" class="panel-card-cell">
                    <div class="panel-cell-label">{{ col.name }}</div>
                    <div class="panel-cell-value" :class="getValueColorClass(col)">{{ item[col.key] }}</div>
                  </div>
                </div>
              </div>
              <div v-if="hasOperations()" class="panel-card-footer">
                <button class="operation-btn" @click="openOperationDialog(item)">操作</button>
              </div>
            </div>
          </template>
          <!-- 守卫专属卡片：右上角战力；名字后追加 heroIndex；2 行 × 3 cell（品质/等级/等级上限；攻/防/体） -->
          <template v-else-if="isHeroGuardTab()">
            <div v-for="(item, idx) in processedGuardData" :key="idx" class="panel-card"
              :class="[getCardTopClass(), hasOperations() ? 'panel-card--actionable' : 'panel-card--static']">
              <div class="panel-card-header">
                <span class="panel-rank-badge panel-rank-bronze panel-rank-badge--name">
                  {{ item.name }}({{ item.heroIndex }})
                </span>
                <span class="panel-header-tag panel-header-tag-score" :title="item.power">{{ item.power }}</span>
              </div>
              <div class="panel-card-body">
                <div class="panel-card-row panel-card-row--auto panel-card-row--n3">
                  <div v-for="col in item.row1" :key="col.key" class="panel-card-cell">
                    <div class="panel-cell-label">{{ col.name }}</div>
                    <div class="panel-cell-value" :class="getValueColorClass(col)">{{ item[col.key] }}</div>
                  </div>
                </div>
                <div class="panel-card-row panel-card-row--auto panel-card-row--n3">
                  <div v-for="col in item.row2" :key="col.key" class="panel-card-cell">
                    <div class="panel-cell-label">{{ col.name }}</div>
                    <div class="panel-cell-value" :class="getValueColorClass(col)">{{ item[col.key] }}</div>
                  </div>
                </div>
              </div>
              <div v-if="hasOperations()" class="panel-card-footer">
                <button class="operation-btn" @click="openOperationDialog(item)">操作</button>
              </div>
            </div>
          </template>
          <!-- 装备专属卡片：无序号 badge；行 1（守卫/等级/星级）；行 2（攻/防/生命/速度，自动过滤 0 值） -->
          <template v-else-if="isHeroEquipmentTab()">
            <div v-for="(item, idx) in processedEquipmentData" :key="idx" class="panel-card"
              :class="[getCardTopClass(), hasOperations() ? 'panel-card--actionable' : 'panel-card--static']">
              <div class="panel-card-header">
                <span class="panel-rank-badge panel-rank-bronze panel-rank-badge--name">{{ item.name }}</span>
              </div>
              <div class="panel-card-body">
                <div class="panel-card-row panel-card-row--auto panel-card-row--n3">
                  <div v-for="col in item.row1" :key="col.key" class="panel-card-cell">
                    <div class="panel-cell-label">{{ col.name }}</div>
                    <div class="panel-cell-value" :class="getValueColorClass(col)">{{ item[col.key] }}</div>
                  </div>
                </div>
                <div class="panel-card-row panel-card-row--auto panel-card-row--n2" :data-cols="item.row2.length">
                  <div v-for="col in item.row2" :key="col.key" class="panel-card-cell">
                    <div class="panel-cell-label">{{ col.name }}</div>
                    <div class="panel-cell-value" :class="getValueColorClass(col)">{{ item[col.key] }}</div>
                  </div>
                </div>
              </div>
              <div v-if="hasOperations()" class="panel-card-footer">
                <button class="operation-btn" @click="openOperationDialog(item)">操作</button>
              </div>
            </div>
          </template>
          <!-- 灵宝专属卡片：无序号 badge；守卫/等级/星级 单行 3 cell -->
          <template v-else-if="isHeroLingbaoTab()">
            <div v-for="(item, idx) in processedLingbaoData" :key="idx" class="panel-card"
              :class="[getCardTopClass(), hasOperations() ? 'panel-card--actionable' : 'panel-card--static']">
              <div class="panel-card-header">
                <span class="panel-rank-badge panel-rank-bronze panel-rank-badge--name">{{ item.name }}</span>
              </div>
              <div class="panel-card-body">
                <div class="panel-card-row panel-card-row--auto panel-card-row--n3">
                  <div v-for="col in item.columns" :key="col.key" class="panel-card-cell">
                    <div class="panel-cell-label">{{ col.name }}</div>
                    <div class="panel-cell-value" :class="getValueColorClass(col)">{{ item[col.key] }}</div>
                  </div>
                </div>
              </div>
              <div v-if="hasOperations()" class="panel-card-footer">
                <button class="operation-btn" @click="openOperationDialog(item)">操作</button>
              </div>
            </div>
          </template>
          <!-- 竞技场战斗记录卡片：无标签，只显示值；名字放进铜色 badge；挑战时间 MM/DD HH:mm:ss -->
          <template v-else-if="isArenaBattleTab()">
            <div v-for="(item, idx) in activeList" :key="idx" class="panel-card"
              :class="[getCardTopClass(), hasOperations() ? 'panel-card--actionable' : 'panel-card--static']">
              <div class="panel-card-header">
                <span class="panel-rank-badge panel-rank-bronze panel-rank-badge--name">{{ item.name }}</span>
                <span class="panel-header-tag panel-header-tag-score" :title="item.power">{{ item.power }}</span>
              </div>
              <div class="panel-card-body">
                <div class="panel-card-row panel-card-row--auto panel-card-row--n2">
                  <div class="panel-card-cell">
                    <div class="panel-cell-value panel-cell-value--solo">{{ item.tp }}</div>
                  </div>
                  <div class="panel-card-cell">
                    <div class="panel-cell-value panel-cell-value--solo">{{ item.uin }}</div>
                  </div>
                </div>
                <div class="panel-card-row panel-card-row--auto panel-card-row--n2">
                  <div class="panel-card-cell">
                    <div class="panel-cell-value panel-cell-value--solo" :class="getArenaResultClass(item.iswin)">
                      {{ item.iswin }}
                    </div>
                  </div>
                  <div class="panel-card-cell">
                    <div class="panel-cell-value panel-cell-value--solo" :class="getArenaRstClass(item.rst)">
                      {{ item.rst }}
                    </div>
                  </div>
                </div>
                <div class="panel-card-row panel-card-row--auto panel-card-row--n2">
                  <div class="panel-card-cell">
                    <div class="panel-cell-value panel-cell-value--solo panel-cell-value--countdown">
                      {{ item.score }}
                    </div>
                  </div>
                  <div class="panel-card-cell">
                    <div class="panel-cell-value panel-cell-value--solo panel-cell-value--mono">
                      {{ formatBattleTime(item.ts) }}
                    </div>
                  </div>
                </div>
              </div>
              <div v-if="hasOperations()" class="panel-card-footer">
                <button class="operation-btn" @click="openOperationDialog(item)">操作</button>
              </div>
            </div>
          </template>
          <!-- 远征奖励卡片：扁平网格展示所有奖励，每格包含名字 + 数量 -->
          <template v-else-if="isExpeditionRewardTab()">
            <div class="panel-card-row panel-card-row--auto panel-card-row--n6">
              <div v-for="item in activeList" :key="item.name" class="panel-card-cell panel-card-cell--reward">
                <div class="panel-cell-label" :title="item.name">{{ item.name }}</div>
                <div class="panel-cell-value">×{{ item.total }}</div>
              </div>
              <div v-if="!activeList || activeList.length === 0" class="panel-empty">{{ EMPTY_TEXT }}</div>
            </div>
          </template>
          <!-- 试炼塔队伍卡片：守卫名+序号合并为铜色 pill 背景；单行 2 cell（当前血量/总血量） -->
          <template v-else-if="isSltTeamTab()">
            <div v-for="(item, idx) in activeList" :key="idx" class="panel-card"
              :class="[getCardTopClass(), hasOperations() ? 'panel-card--actionable' : 'panel-card--static']">
              <div class="panel-card-header">
                <span class="panel-rank-badge panel-rank-bronze panel-rank-badge--name">
                  {{ item.nickName }}({{ item.heroIndex }})
                </span>
                <span class="panel-header-tag panel-header-tag-score" :title="item.power">{{ item.power }}</span>
              </div>
              <div class="panel-card-body">
                <div class="panel-card-row panel-card-row--auto panel-card-row--n2">
                  <div class="panel-card-cell">
                    <div class="panel-cell-label">当前血量</div>
                    <div class="panel-cell-value" :class="getValueColorClass({ name: '当前血量' })">
                      {{ item.leftBlood }}
                    </div>
                  </div>
                  <div class="panel-card-cell">
                    <div class="panel-cell-label">总血量</div>
                    <div class="panel-cell-value" :class="getValueColorClass({ name: '总血量' })">
                      {{ item.totalBlood }}
                    </div>
                  </div>
                </div>
              </div>
              <div v-if="hasOperations()" class="panel-card-footer">
                <button class="operation-btn" @click="openOperationDialog(item)">操作</button>
              </div>
            </div>
          </template>
          <!-- 试炼塔奖励列表：复用奖励网格样式（名字 + 蓝色 ×数量） -->
          <template v-else-if="isSltRewardTab()">
            <div class="panel-card-row panel-card-row--auto panel-card-row--n6">
              <div v-for="item in activeList" :key="item.id || item.name"
                class="panel-card-cell panel-card-cell--reward">
                <div class="panel-cell-label" :title="item.name">{{ item.name }}</div>
                <div class="panel-cell-value">×{{ item.num }}</div>
              </div>
              <div v-if="!activeList || activeList.length === 0" class="panel-empty">{{ EMPTY_TEXT }}</div>
            </div>
          </template>
          <!-- 远征队伍卡片：队长铜色 pill 背景 + 战力徽标（只显数值）；body 第 1 行：组队情况/总精通；第 2 行：队员 -->
          <template v-else-if="isExpeditionTeamTab()">
            <div v-for="(item, idx) in yzTeamRows" :key="idx" class="panel-card"
              :class="[getCardTopClass(), hasOperations() ? 'panel-card--actionable' : 'panel-card--static']">
              <div class="panel-card-header">
                <span class="panel-rank-badge panel-rank-bronze panel-rank-badge--name">{{ item.leader }}</span>
                <span class="panel-header-tag panel-header-tag-score" :title="item.force">{{ item.force }}</span>
              </div>
              <div class="panel-card-body">
                <div class="panel-card-row panel-card-row--auto panel-card-row--n2">
                  <div v-for="col in getExpeditionTeamColumns()" :key="col.key" class="panel-card-cell">
                    <div class="panel-cell-label">{{ col.name }}</div>
                    <div class="panel-cell-value" :class="getValueColorClass(col)">{{ item[col.key] }}</div>
                  </div>
                </div>
                <div class="panel-card-row panel-card-row--auto panel-card-row--n2">
                  <div v-for="(member, i) in item.memberRows" :key="i" class="panel-card-cell">
                    <div class="panel-cell-label">{{ member.name }}</div>
                    <div class="panel-cell-value">{{ member.qq ? `${member.qq}` : '' }}</div>
                  </div>
                </div>
              </div>
              <div v-if="hasOperations()" class="panel-card-footer">
                <button class="operation-btn" @click="openOperationDialog(item)">操作</button>
              </div>
            </div>
          </template>
          <!-- 竞技场排名卡片：名字放铜色 pill 背景 + QQ 蓝徽标；body 2 cell（段位/征战点） -->
          <template v-else-if="isArenaRankTab()">
            <div v-for="(item, idx) in activeList" :key="idx" class="panel-card"
              :class="[getCardTopClass(), hasOperations() ? 'panel-card--actionable' : 'panel-card--static']">
              <div class="panel-card-header">
                <span class="panel-rank-badge panel-rank-bronze panel-rank-badge--name">{{ item.name }}</span>
                <span class="panel-header-tag panel-header-tag-score" :title="item.u">QQ:{{ item.u }}</span>
              </div>
              <div class="panel-card-body">
                <div class="panel-card-row panel-card-row--auto panel-card-row--n2">
                  <div v-for="col in getArenaRankColumns()" :key="col.key" class="panel-card-cell">
                    <div class="panel-cell-label">{{ col.name }}</div>
                    <div class="panel-cell-value" :class="getValueColorClass(col)">{{ item[col.key] }}</div>
                  </div>
                </div>
              </div>
              <div v-if="hasOperations()" class="panel-card-footer">
                <button class="operation-btn" @click="openOperationDialog(item)">操作</button>
              </div>
            </div>
          </template>
          <!-- 土地专属卡片：头部"土地1/2/3" + 右上角 V{n} 土地等级；body 单行 2 cell（作物/收获计时，倒计时读 harvestTime/harvestTimeStr） -->
          <template v-else-if="isHeroLandTab()">
            <div v-for="(item, idx) in landCards" :key="idx" class="panel-card"
              :class="[getCardTopClass(), hasOperations() ? 'panel-card--actionable' : 'panel-card--static']">
              <div class="panel-card-header">
                <span class="panel-rank-badge panel-rank-bronze panel-rank-badge--name">{{ item.landTitle }}</span>
                <span class="panel-header-tag panel-header-tag-score" :title="'土地等级'">V{{ item.level }}</span>
              </div>
              <div class="panel-card-body">
                <div class="panel-card-row panel-card-row--auto panel-card-row--n2">
                  <div class="panel-card-cell">
                    <div class="panel-cell-value panel-cell-value--solo">{{ item.crop_name }}</div>
                  </div>
                  <div class="panel-card-cell">
                    <div class="panel-cell-value panel-cell-value--solo panel-cell-value--countdown">
                      {{ item.countdownText || '-' }}
                    </div>
                  </div>
                </div>
              </div>
              <div v-if="hasOperations()" class="panel-card-footer">
                <button class="operation-btn" @click="openOperationDialog(item)">操作</button>
              </div>
            </div>
          </template>
          <!-- 通用卡片：基于 panelData.columns 自动渲染 -->
          <template v-else>
            <div v-for="(item, idx) in activeList" :key="idx" class="panel-card"
              :class="[getCardTopClass(), hasOperations() ? 'panel-card--actionable' : 'panel-card--static']">
              <div class="panel-card-header">
                <template v-if="outerTab === 'zxz' && innerTab === '5' && getCardTitleKey() === 'idx'">
                  <span class="panel-rank-badge panel-rank-bronze panel-rank-badge--name">队伍{{ item[getCardTitleKey()]
                  }}</span>
                </template>
                <template v-else>
                  <span class="panel-rank-badge" :class="rankBadgeClass(idx + 1)">{{ idx + 1 }}</span>
                  <span class="panel-rank-badge panel-rank-bronze panel-rank-badge--name">{{ item[getCardTitleKey()]
                  }}</span>
                  <span v-if="getCardTagColumn()" class="panel-header-tag"
                    :class="getHeaderTagClass(getCardTagColumn())">
                    {{ getCardTagColumn().name }} {{ item[getCardTagColumn().key] }}
                  </span>
                </template>
              </div>
              <div class="panel-card-body">
                <div class="panel-card-row">
                  <div v-for="col in getCardBodyColumns()" :key="col.key" class="panel-card-cell">
                    <div class="panel-cell-label">{{ col.name }}</div>
                    <div class="panel-cell-value" :class="getValueColorClass(col)">
                      <template v-if="col.key === 'opt' && Array.isArray(item[col.key])">
                        <div class="panel-opt-grid" :style="zxzGetOptGridStyle(item[col.key])">
                          <button v-for="opt in item[col.key]" :key="opt.id" class="operation-btn"
                            @click="zxzClickOperateOpt(opt, item.idx)">
                            {{ opt.name }}
                          </button>
                          <span v-if="item[col.key].length === 0">-</span>
                        </div>
                      </template>
                      <template v-else>{{ item[col.key] }}</template>
                    </div>
                  </div>
                </div>
              </div>
              <div v-if="hasOperations()" class="panel-card-footer">
                <button class="operation-btn" @click="openOperationDialog(item)">操作</button>
              </div>
            </div>
            <div v-if="outerTab === 'zxz' && innerTab === '5'"
              class="panel-card panel-card--static panel-zxz-action-card" :class="[getCardTopClass()]">
              <div class="panel-card-header">
                <span class="panel-rank-badge panel-rank-bronze panel-rank-badge--name">换装操作</span>
              </div>
              <div class="panel-card-body">
                <div class="panel-zxz-action">
                  <button class="operation-btn" @click="zxzRecordCurrentInfo">记录当前信息</button>
                  <button class="operation-btn" @click="zxzRecoverInitOutfit">恢复初始妆扮</button>
                  <button class="operation-btn" @click="zxzCheckOutfit">换装检测</button>
                </div>
              </div>
            </div>
          </template>
          <!-- 空数据提示 -->
          <div v-if="!activeList || activeList.length === 0" class="panel-empty">{{ EMPTY_TEXT }}</div>
        </div>
      </div>
    </template>

    <!-- 操作弹窗 -->
    <el-dialog v-model="operationDialogVisible" width="420px" center :close-on-click-modal="true" :show-close="false">
      <div class="operation-dialog-content">
        <div v-for="(op, opName) in doitData" :key="opName" class="operation-dialog-item"
          @click="executeOperation(opName)">
          <i class="el-icon-setting"></i>
          <span>{{ opName }}</span>
        </div>
      </div>
    </el-dialog>

    <!-- 二级菜单弹窗（点击一级菜单卡片触发） -->
    <el-dialog v-model="submenuDialogVisible" :width="submenuDialogWidth" center :close-on-click-modal="true"
      :show-close="true" custom-class="panel-submenu-dialog">
      <div v-if="submenuDialogKey" class="panel-submenu-dialog-header">
        <el-icon class="panel-icon-box panel-icon-box--md">
          <component :is="getOuterIcon(submenuDialogKey)" />
        </el-icon>
        <span class="panel-submenu-dialog-title">
          {{ currentSubmenuTitle }}
        </span>
      </div>
      <div class="panel-nav-submenu-grid" :style="{ gridTemplateColumns: submenuDialogColumns }">
        <div v-for="subTab in currentSubmenuItems" :key="subTab.key" class="panel-nav-submenu-card"
          @click="onClickInnerCard(subTab)">
          <el-icon class="panel-icon-box panel-icon-box--sm">
            <component :is="getInnerIcon(submenuDialogKey, subTab)" />
          </el-icon>
          <span class="panel-nav-submenu-text">{{ subTab.name }}</span>
        </div>
      </div>
    </el-dialog>

    <!-- 通用确认弹窗 -->
    <el-dialog v-model="confirmVisible" :width="confirmDialogWidth" center :close-on-click-modal="false" :show-close="true"
      custom-class="panel-confirm-dialog">
      <div class="panel-confirm-content">
        <div class="panel-confirm-title">{{ confirmConfig.title }}</div>
        <div class="panel-confirm-message">{{ confirmConfig.message }}</div>
        <div class="panel-confirm-actions">
          <button class="panel-confirm-btn panel-confirm-btn--cancel" @click="confirmVisible = false">取消</button>
          <button class="panel-confirm-btn panel-confirm-btn--ok" @click="handleConfirm">确认</button>
        </div>
      </div>
    </el-dialog>
  </div>
</template>
<style scoped>
.loading-bar {
  width: 100%;
  height: 3px;
  background: var(--panel-primary);
}
</style>
<style>
.panel-card-view {
  width: 100%;
  flex: 1;
  min-height: 0;
  overflow-y: auto;
  padding: 8px 4px;
  box-sizing: border-box;
  background: var(--panel-page-bg);
}

.panel-card-grid {
  display: grid;
  grid-template-columns: repeat(auto-fill, minmax(300px, 1fr));
  gap: 8px;
  padding: 4px;
}

.panel-card {
  background: var(--panel-card-bg) !important;
  border-radius: 12px;
  overflow: hidden;
  border: 1px solid var(--panel-card-border);
  display: flex;
  flex-direction: column;
}

.panel-card:hover {
  border-color: var(--panel-primary-soft);
}

.panel-card-top {
  border-top: 3px solid var(--panel-text-muted);
}

.panel-card-top-power {
  border-top-color: var(--panel-primary);
}

.panel-card-top-team {
  border-top-color: var(--panel-success);
}

.panel-card-top-family,
.panel-card-top-score {
  border-top-color: var(--panel-warning);
}

.panel-card--actionable .panel-card-body {
  padding-bottom: 6px;
}

.panel-card-footer {
  padding: 6px 14px 10px;
  border-top: 1px dashed var(--panel-divider);
  display: flex;
  justify-content: flex-end;
  background: var(--panel-cell-bg);
}

.panel-card--actionable .panel-card-footer .operation-btn {
  width: 100%;
  cursor: pointer;
}

.panel-card--static .panel-card-body {
  padding-bottom: 8px;
}

.panel-card--overview {
  grid-column: 1 / -1;
}

.panel-card--overview .panel-card-body {
  display: flex;
  flex-direction: column;
  gap: 10px;
  padding: 14px 18px 10px;
}

.panel-section-divider {
  height: 1px;
  background: var(--panel-card-border);
  margin: 4px 0 2px;
}

.panel-card-header {
  display: flex;
  align-items: center;
  justify-content: space-between;
  gap: 10px;
  padding: 12px 14px 10px;
  background: var(--panel-header-bg);
  border-bottom: 1px solid var(--panel-header-border);
}

.panel-card-title {
  font-size: 15px;
  font-weight: 600;
  color: var(--panel-text-strong);
  flex: 1;
  line-height: 1.35;
  overflow: hidden;
  text-overflow: ellipsis;
  white-space: nowrap;
}

.panel-header-tag {
  display: inline-flex;
  align-items: center;
  padding: 2px 8px;
  font-size: 11px;
  font-weight: 600;
  color: var(--panel-primary) !important;
  border: 1px solid var(--panel-card-border);
  border-radius: 6px;
  flex-shrink: 0;
  line-height: 1.4;
  white-space: nowrap;
}

.panel-header-tag-score {
  color: var(--panel-warning) !important;
}

.panel-header-tag-power {
  color: var(--panel-primary) !important;
}

.panel-header-tag-win {
  color: var(--panel-success) !important;
}

.panel-rank-badge {
  display: inline-flex;
  align-items: center;
  justify-content: center;
  min-width: 28px;
  height: 28px;
  padding: 0 8px;
  border-radius: 14px;
  font-size: 13px;
  font-weight: 700;
  color: #ffffff !important;
  flex-shrink: 0;
}

.panel-rank-bronze {
  background: #b88230 !important;
}

.panel-card-body {
  flex: 1;
  padding: 10px 14px 6px;
  display: flex;
  flex-direction: column;
  gap: 8px;
}

.panel-card-row {
  display: flex;
  flex-wrap: wrap;
  gap: 8px;
}

.panel-card-row--auto {
  display: grid;
  gap: 8px;
  width: 100%;
}

.panel-card-row--n2 {
  grid-template-columns: repeat(2, 1fr);
}

.panel-card-row--n3 {
  grid-template-columns: repeat(3, 1fr);
}

.panel-card-row--n4 {
  grid-template-columns: repeat(4, 1fr);
}

.panel-card-row--n6 {
  grid-template-columns: repeat(6, 1fr);
  gap: 10px;
}

.panel-card-row--auto .panel-card-cell {
  min-width: 0;
}

.panel-cell-value--countdown {
  color: #ff7a45;
  font-family: 'SF Mono', Menlo, Consolas, monospace;
  font-weight: 700;
  letter-spacing: 0.5px;
}

.panel-cell-value--solo {
  text-align: center;
  padding: 6px 0;
}

.panel-cell-value--mono {
  font-family: 'SF Mono', Menlo, Consolas, monospace;
  letter-spacing: 0.5px;
}

.panel-rank-badge--name {
  width: auto;
  min-width: 50px;
  height: 28px;
  padding: 0 14px;
  border-radius: 14px;
  font-size: 13px;
  white-space: nowrap;
  overflow: hidden;
  text-overflow: ellipsis;
  max-width: 160px;
}

.panel-card-row--n6 {
  grid-column: 1 / -1;
}

@media (max-width: 1024px) {
  .panel-card-row--n6 {
    grid-template-columns: repeat(4, 1fr);
  }
}

@media (max-width: 640px) {
  .panel-card-row--n6 {
    grid-template-columns: 1fr;
  }
}

.panel-card-cell--reward {
  display: flex;
  flex-direction: row;
  align-items: center;
  justify-content: space-between;
  gap: 6px;
  background: var(--panel-card-bg);
  border: 1px solid var(--panel-card-border);
  border-radius: 6px;
  padding: 6px 8px;
  min-width: 0;
  min-height: 36px;
}

.panel-card-cell--reward .panel-cell-label {
  flex: 1;
  text-align: left;
  white-space: nowrap;
  overflow: hidden;
  text-overflow: ellipsis;
  color: var(--panel-text-strong);
  font-weight: 600;
}

.panel-card-cell--reward .panel-cell-value {
  color: var(--panel-primary);
  font-weight: 700;
  white-space: nowrap;
  line-height: 1;
}

@media (min-width: 1025px) {
  .panel-card-cell--reward {
    padding: 10px 14px;
    min-height: 60px;
    gap: 8px;
  }

  .panel-card-cell--reward .panel-cell-label {
    font-size: 13px;
  }

  .panel-card-cell--reward .panel-cell-value {
    font-size: 14px;
  }
}

@media (max-width: 640px) {
  .panel-card-cell--reward {
    padding: 10px 14px;
  }

  .panel-card-cell--reward .panel-cell-label {
    font-size: 13px;
  }

  .panel-card-cell--reward .panel-cell-value {
    font-size: 14px;
  }
}

.panel-card-cell {
  flex: 1 1 0;
  background: var(--panel-cell-bg);
  border-radius: 6px;
  padding: 8px 10px;
  min-width: 90px;
}

.panel-cell-label {
  font-size: 11px;
  color: var(--panel-text-muted);
  margin-bottom: 4px;
  letter-spacing: 0.3px;
  text-align: center;
}

.panel-cell-value {
  font-size: 14px;
  font-weight: 600;
  color: var(--panel-text-strong);
  overflow: hidden;
  text-overflow: ellipsis;
  white-space: nowrap;
  text-align: center;
}

.panel-value-power {
  color: var(--panel-primary);
}

.panel-value-score {
  color: var(--panel-warning);
}

.panel-value-win {
  color: var(--panel-success);
}

.panel-value-success {
  color: var(--panel-success);
  font-weight: 700;
}

.panel-value-danger {
  color: var(--panel-danger);
  font-weight: 700;
}

.panel-value-primary {
  color: var(--panel-primary);
  font-weight: 700;
}

.panel-team-table {
  display: flex;
  flex-direction: column;
  border: 1px solid var(--panel-card-border);
  border-radius: 6px;
  overflow: hidden;
}

.panel-team-head {
  display: flex;
  background: var(--panel-header-bg);
  font-size: 11px;
  color: var(--panel-text-muted);
  font-weight: 600;
  letter-spacing: 0.3px;
}

.panel-team-row {
  display: flex;
  border-top: 1px solid var(--panel-header-border);
}

.panel-team-row:hover {
  background: var(--panel-cell-bg);
}

.panel-team-head .panel-team-cell,
.panel-team-row .panel-team-cell {
  flex: 1 1 0;
  min-width: 0;
  padding: 7px 6px;
  text-align: center;
  overflow: hidden;
  text-overflow: ellipsis;
  white-space: nowrap;
  font-size: 12px;
}

.panel-team-head .panel-team-cell:first-child,
.panel-team-row .panel-team-cell:first-child {
  flex: 0 0 56px;
  text-align: left;
  padding-left: 10px;
}

.panel-team-name {
  font-weight: 600;
  color: var(--panel-text-strong);
  font-size: 12px;
}

.panel-team-head .panel-team-cell {
  font-weight: 600;
}

.panel-team-total {
  background: var(--panel-warning-soft);
}

.panel-team-total:hover {
  background: var(--panel-warning-soft) !important;
}

.panel-team-total .panel-team-name {
  color: var(--panel-warning);
}

.panel-team-row .panel-cell-value {
  font-size: 13px;
}

.panel-empty {
  grid-column: 1 / -1;
  text-align: center;
  padding: 40px 0;
  color: var(--panel-text-muted);
  font-size: 14px;
}

.el-dialog {
  border-radius: 12px !important;
  overflow: hidden;
}

.el-dialog .el-dialog__header {
  display: none !important;
}

.el-dialog .el-dialog__body {
  padding: 16px 20px !important;
}

.operation-dialog-content {
  display: flex;
  flex-direction: column;
  gap: 8px;
}

.operation-dialog-item {
  display: flex;
  align-items: center;
  gap: 10px;
  padding: 12px 16px;
  background: #667eea;
  color: white;
  border-radius: 8px;
  cursor: pointer;
  font-weight: 500;
  font-size: 14px;
  user-select: none;
}

.operation-dialog-item:hover {
  background: #5a67d8;
}

.operation-dialog-item:active {
  background: #4f5fcf;
}

.operation-dialog-item i {
  font-size: 16px;
  flex-shrink: 0;
}

.panel-confirm-content {
  display: flex;
  flex-direction: column;
  gap: 12px;
}

.panel-confirm-title {
  font-size: 16px;
  font-weight: 600;
  color: #303133;
}

.panel-confirm-message {
  font-size: 14px;
  color: #606266;
  line-height: 1.6;
  white-space: pre-wrap;
}

.panel-confirm-actions {
  display: flex;
  gap: 12px;
  justify-content: flex-end;
  margin-top: 4px;
}

.panel-confirm-btn {
  border: none;
  border-radius: 999px;
  padding: 8px 22px;
  font-size: 14px;
  font-weight: 500;
  cursor: pointer;
  transition: all 0.2s ease;
  color: #fff;
}

.panel-confirm-btn--cancel {
  background: linear-gradient(135deg, #c0c4cc, #909399);
}

.panel-confirm-btn--cancel:hover {
  background: linear-gradient(135deg, #909399, #606266);
}

.panel-confirm-btn--ok {
  background: linear-gradient(135deg, #667eea, #764ba2);
}

.panel-confirm-btn--ok:hover {
  background: linear-gradient(135deg, #556cd6, #653a8e);
}

.operation-btn {
  background: #667eea !important;
  color: white !important;
  border: none !important;
  border-radius: 20px !important;
  padding: 5px 16px !important;
  font-size: 12px !important;
  font-weight: 600 !important;
  cursor: pointer;
}

.operation-btn:hover {
  background: #5a67d8 !important;
}

.panel-opt-grid {
  display: grid;
  gap: 8px;
  width: 100%;
}

.panel-opt-grid .operation-btn {
  width: 100%;
}

.panel-zxz-action-card {
  min-height: 260px;
}

.panel-zxz-action-card .panel-card-body {
  flex: 1;
  display: flex;
}

.panel-zxz-action {
  display: flex;
  flex-direction: column;
  gap: 12px;
  width: 100%;
  flex: 1;
}

.panel-zxz-action .operation-btn {
  width: 100%;
  padding: 12px 18px !important;
  font-size: 14px !important;
  border-radius: 12px !important;
  flex: 1;
  display: flex;
  align-items: center;
  justify-content: center;
}

.panel-theme-dark .panel-card-view .el-loading-mask {
  background-color: var(--panel-page-bg) !important;
  opacity: 0.85;
}

.panel-theme-light,
.panel-theme-dark {
  position: relative;
  display: flex;
  flex-direction: column;
  box-sizing: border-box;
  background: var(--panel-page-bg);
}

.panel-theme-light {
  height: calc(100vh - 17px);
  --panel-page-bg: #eef3fb;
  --panel-card-bg: #ffffff;
  --panel-card-border: #ebeef5;
  --panel-header-bg: #f5f7fa;
  --panel-header-border: #f0f2f5;
  --panel-cell-bg: #f8fafc;
  --panel-text-strong: #303133;
  --panel-text-muted: #909399;
  --panel-primary: #409EFF;
  --panel-primary-soft: #c6e2ff;
  --panel-warning: #e6a23c;
  --panel-warning-soft: #fdf6ec;
  --panel-success: #67c23a;
  --panel-danger: #f56c6c;
  --panel-divider: #ebeef5;
}

.panel-theme-dark {
  height: calc(100vh - 17px);
  --panel-page-bg: #161a22;
  --panel-card-bg: #1f1f1f;
  --panel-card-border: #3a3a3a;
  --panel-header-bg: #2a2a2a;
  --panel-header-border: #3a3a3a;
  --panel-cell-bg: #2a2a2a;
  --panel-text-strong: #e6e6e6;
  --panel-text-muted: #8c8c8c;
  --panel-primary: #79bbff;
  --panel-primary-soft: rgba(120, 170, 255, 0.25);
  --panel-warning: #f0b775;
  --panel-warning-soft: #3a2f20;
  --panel-success: #85ce61;
  --panel-danger: #f56c6c;
  --panel-divider: #3a3a3a;
}

.panel-nav-bar {
  position: absolute;
  top: 16px;
  left: 16px;
  z-index: 5;
  display: flex;
  gap: 10px;
}

.panel-nav-btn {
  display: inline-flex;
  align-items: center;
  gap: 6px;
  height: 34px;
  padding: 0 14px;
  font-size: 13px;
  font-weight: 600;
  color: var(--panel-text-strong);
  background: var(--panel-card-bg);
  border: 1px solid var(--panel-card-border);
  border-radius: 8px;
  cursor: pointer;
  user-select: none;
}

.panel-nav-btn:hover {
  color: var(--panel-primary);
  border-color: var(--panel-primary);
}

.panel-nav-btn .el-icon {
  font-size: 14px;
  color: var(--panel-primary);
}

.panel-nav-view {
  position: relative;
  z-index: 1;
  width: 100%;
  flex: 1;
  min-height: 0;
  padding: 60px 24px 40px;
  box-sizing: border-box;
  display: flex;
  align-items: center;
  justify-content: center;
  overflow-y: auto;
}

.panel-nav-grid {
  display: grid;
  gap: 20px;
  width: 100%;
  max-width: 1200px;
}

.panel-nav-grid--outer {
  grid-template-columns: repeat(4, 1fr);
  max-width: 1120px;
  gap: 20px;
}

.panel-nav-submenu-grid {
  display: grid;
  grid-template-columns: repeat(auto-fit, minmax(160px, 1fr));
  gap: 12px;
}

.panel-nav-submenu-card {
  display: flex;
  align-items: center;
  gap: 10px;
  padding: 14px 16px;
  border-radius: 8px;
  background: var(--panel-card-bg);
  border: 1px solid var(--panel-card-border);
  cursor: pointer;
  user-select: none;
}

.panel-nav-submenu-card:hover {
  border-color: var(--panel-primary);
}

.panel-nav-submenu-text {
  font-size: 14px;
  font-weight: 600;
  color: var(--panel-text-strong);
  white-space: nowrap;
  overflow: hidden;
  text-overflow: ellipsis;
}

.panel-submenu-dialog-header {
  display: flex;
  align-items: center;
  gap: 10px;
  margin-bottom: 16px;
  padding-bottom: 12px;
  border-bottom: 1px solid var(--panel-card-border);
}

.panel-submenu-dialog-title {
  font-size: 16px;
  font-weight: 700;
  color: var(--panel-text-strong);
}

.panel-nav-card {
  position: relative;
  display: flex;
  align-items: center;
  gap: 14px;
  padding: 24px 22px;
  border-radius: 12px;
  background: var(--panel-card-bg);
  border: 1px solid var(--panel-card-border);
  cursor: pointer;
  user-select: none;
  overflow: hidden;
}

.panel-nav-card--outer {
  min-height: 104px;
  font-size: 16px;
}

.panel-nav-card:hover {
  border-color: var(--panel-primary);
}

.panel-nav-card.is-selected {
  border-color: var(--panel-primary);
  border-width: 2px;
  padding: 23px 21px;
}

.panel-nav-card.is-selected .panel-nav-text {
  color: var(--panel-primary);
}

.panel-icon-box {
  flex-shrink: 0;
  display: inline-flex;
  align-items: center;
  justify-content: center;
  color: var(--panel-primary);
}

.panel-icon-box--lg {
  width: 44px;
  height: 44px;
  font-size: 26px;
}

.panel-icon-box--md {
  width: 36px;
  height: 36px;
  font-size: 22px;
}

.panel-icon-box--sm {
  width: 32px;
  height: 32px;
  font-size: 20px;
}

.panel-nav-text {
  flex: 1;
  font-weight: 700;
  color: var(--panel-text-strong);
  white-space: nowrap;
  overflow: hidden;
  text-overflow: ellipsis;
}

@media (max-width: 1024px) {
  .panel-nav-grid--outer {
    grid-template-columns: repeat(2, 1fr);
  }

  .panel-nav-view {
    align-items: flex-start;
  }
}

@media (max-width: 640px) {
  .panel-nav-grid--outer {
    grid-template-columns: repeat(2, 1fr);
    gap: 10px;
  }

  .panel-nav-view {
    padding: 52px 12px 20px;
  }

  .panel-nav-card--outer {
    min-height: 55px;
    padding: 12px 14px;
    font-size: 14px;
    gap: 10px;
  }

  .panel-icon-box--lg {
    width: 32px;
    height: 32px;
    font-size: 18px;
  }

  .panel-nav-submenu-card {
    padding: 10px 12px;
    gap: 8px;
  }

  .panel-icon-box--sm {
    width: 28px;
    height: 28px;
    font-size: 16px;
  }

  .panel-nav-submenu-text {
    font-size: 13px;
  }

  .panel-submenu-dialog-header {
    margin-bottom: 12px;
    padding-bottom: 10px;
  }

  .panel-submenu-dialog-title {
    font-size: 15px;
  }

  .panel-icon-box--md {
    width: 32px;
    height: 32px;
    font-size: 18px;
  }

  .panel-nav-bar {
    flex-wrap: wrap;
    top: 10px;
    left: 10px;
  }

  .panel-nav-btn {
    height: 30px;
    padding: 0 12px;
    font-size: 12px;
  }
}

.panel-content-toolbar {
  position: relative;
  z-index: 2;
  display: flex;
  align-items: center;
  justify-content: flex-end;
  gap: 12px;
  padding: 12px 16px 8px;
}

.panel-content-actions {
  display: flex;
  gap: 8px;
}

.panel-content-action {
  display: inline-flex;
  align-items: center;
  gap: 4px;
  height: 30px;
  padding: 0 12px;
  font-size: 12px;
  font-weight: 600;
  color: var(--panel-primary);
  background: var(--panel-card-bg);
  border: 1px solid var(--panel-card-border);
  border-radius: 8px;
  cursor: pointer;
  user-select: none;
}

.panel-content-action:hover {
  border-color: var(--panel-primary);
  color: var(--panel-primary);
}

.panel-content-action .el-icon {
  font-size: 13px;
}
</style>
