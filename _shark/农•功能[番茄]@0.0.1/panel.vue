<template>
  <div class="fc-layout">
    <!-- ===== 顶部导航栏（7大版块+图标，无开关） ===== -->
    <div class="fc-topnav">
      <div
        v-for="nav in navList"
        :key="nav.key"
        class="fc-nav-item"
        :class="{ 'is-active': activeTab === nav.key }"
        @click="switchTab(nav.key)"
      >
        <span class="fc-nav-icon" style="display:none">{{ nav.icon }}</span>
        <span class="fc-nav-text">{{ nav.name }}</span>
      </div>
    </div>

    <!-- ===== 主体：左侧子导航 + 右侧内容 ===== -->
    <div class="fc-body">
      <!-- 左侧子导航 -->
      <div class="fc-sidebar">
        <div
          v-for="sub in currentSubTabs"
          :key="sub.key"
          class="fc-sub-item"
          :class="{ 'is-active': activeSubTab === sub.key }"
          @click="activeSubTab = sub.key"
        >
          <span class="fc-sub-icon">{{ sub.icon }}</span>
          <span class="fc-sub-text">{{ sub.name }}</span>
        </div>
      </div>

      <!-- 右侧内容区 -->
      <div class="fc-content">
        <!-- ============================== 种植 ============================== -->
        <!-- 地块（含原概览信息） -->
        <div v-if="activeTab === 'other' && activeSubTab === 'pkg'" class="fc-page">
          <div class="fc-plant-bar">
            <el-tag :type="pkgData.totalOpened ? 'success' : 'info'" size="small">
              累计开启 {{ pkgData.totalOpened }} 个包裹
            </el-tag>
            <span class="fc-plant-time">上次查询 {{ pkgData.lastQuery }} · 上次打开 {{ pkgData.lastOpen }}</span>
            <el-button size="small" :loading="pkgLoading" @click="loadPkg(true)">刷新</el-button>
          </div>
          <div v-if="pkgData.lastResult" class="fc-plant-time">最近结果：{{ pkgData.lastResult }}</div>
          <el-table v-if="pkgData.items.length" :data="pkgData.items" size="small" style="width: 100%" max-height="300">
            <el-table-column prop="id" label="ID" width="90" align="center" />
            <el-table-column prop="name" label="包裹" min-width="150" />
            <el-table-column prop="num" label="数量" width="90" align="center" sortable />
            <el-table-column label="已勾选自动开启" width="130" align="center">
              <template #default="{ row }">
                <span :style="(shark.rule.pkg_ids || []).includes(row.id) ? 'color:#67c23a' : 'color:#909399'">{{ (shark.rule.pkg_ids || []).includes(row.id) ? '是' : '否' }}</span>
              </template>
            </el-table-column>
          </el-table>
          <div v-else class="fc-log-empty">暂无包裹数据，点「刷新」查询（自动开启请到规则页-其它-包裹管理配置）</div>
          <template v-if="pkgData.logs.length">
            <div class="fc-jieqi-shop-title">运行日志</div>
            <div class="fc-log-box">
              <div v-for="(line, i) in pkgData.logs" :key="i" class="fc-log-line">{{ line }}</div>
            </div>
          </template>
        </div>

        <!-- ============================== 其它 - 商店统计 ============================== -->
        <div v-if="activeTab === 'other' && activeSubTab === 'shopstat'" class="fc-page">
          <div class="fc-plant-bar">
            <el-tag :type="shopPool.syncCount ? 'success' : 'info'" size="small">
              {{ shopPool.syncCount ? `累计同步 ${shopPool.syncCount} 个时段 · 上次 ${shopPool.lastUpdate || '-'}` : '尚未同步' }}
            </el-tag>
            <el-select v-model="poolView" size="small" style="width: 150px">
              <el-option v-for="m in statModules" :key="m.key" :label="m.name" :value="m.key" />
            </el-select>
            <el-button size="small" :loading="poolLoading" @click="loadShopPool(true)">刷新</el-button>
            <el-divider direction="vertical" style="height: 20px;" />
            <el-button type="primary" size="small" @click="exportCsv(false)">导出当前模块CSV</el-button>
            <el-button type="success" size="small" @click="exportCsv(true)">导出全部CSV</el-button>
            <el-button type="danger" size="small" plain @click="clearPool">清空统计</el-button>
          </div>
          <el-table :data="poolRows" size="small" style="width: 100%" max-height="520">
            <el-table-column type="index" label="#" width="55" align="center" />
            <el-table-column prop="name" label="物品" min-width="170" />
            <el-table-column label="价格 / 进度" width="100" align="center">
              <template #default="{ row }">{{ row.value === '' ? '-' : row.value }}</template>
            </el-table-column>
            <el-table-column label="最低" width="80" align="center">
              <template #default="{ row }">{{ row.min === '' ? '-' : row.min }}</template>
            </el-table-column>
            <el-table-column label="最高" width="80" align="center">
              <template #default="{ row }">{{ row.max === '' ? '-' : row.max }}</template>
            </el-table-column>
            <el-table-column prop="seen" label="出现次数" width="90" align="center" sortable />
            <el-table-column prop="first" label="首次记录" width="110" align="center" />
            <el-table-column prop="last" label="最近记录" width="110" align="center" />
          </el-table>
          <div v-if="!poolRows.length" class="fc-log-empty">暂无统计数据，等待自动同步或到规则页点「立即同步」</div>
          <div class="fc-plant-status">商店物品候选池由服务端随机下发，此处为多次同步累计的统计并集（同名物品聚合）</div>
        </div>

        <!-- ============================== 其它 - 功能状态 ============================== -->
        <div v-if="activeTab === 'other' && activeSubTab === 'status'" class="fc-page">
          <div class="fc-plant-bar">
            <el-tag :type="otherFailCount ? 'danger' : (otherOkCount || otherRunCount ? 'success' : 'info')" size="small">
              成功{{ otherOkCount }} · 失败{{ otherFailCount }} · 执行中{{ otherRunCount }} · 未执行{{ otherIdleCount }}
            </el-tag>
            <span class="fc-plant-time">显示各功能最近一轮自动执行的结果，点击行可查看该功能的运行日志</span>
            <el-button size="small" :loading="otherLoading" @click="loadOther(true)">刷新</el-button>
          </div>
          <el-table :data="otherRows" size="small" style="width: 100%" max-height="380" highlight-current-row @row-click="onOtherRowClick">
            <el-table-column prop="name" label="功能" width="110" align="center" />
            <el-table-column label="状态" width="96" align="center">
              <template #default="{ row }">
                <el-tag size="small" :type="row.tagType">{{ row.statusText }}</el-tag>
              </template>
            </el-table-column>
            <el-table-column label="上次执行" width="150" align="center">
              <template #default="{ row }">{{ row.lastText }}</template>
            </el-table-column>
            <el-table-column label="内容信息" min-width="260">
              <template #default="{ row }">
                <span>{{ row.summary }}</span>
                <span v-if="row.direction" class="fc-plant-error" style="margin-left: 8px">{{ row.direction }}</span>
              </template>
            </el-table-column>
            <el-table-column label="操作" width="100" align="center">
              <template #default="{ row }">
                <el-button type="primary" size="small" plain :disabled="row.running" @click="runOther(row.key)">{{ row.running ? '执行中' : '立即执行' }}</el-button>
              </template>
            </el-table-column>
          </el-table>
          <template v-if="otherSelLogs.length">
            <div class="fc-jieqi-shop-title">{{ otherSelName }} · 运行日志（最近{{ otherSelLogs.length }}条）</div>
            <div class="fc-log-box" style="max-height: 220px;">
              <div v-for="(line, i) in otherSelLogs" :key="i" class="fc-log-line">{{ line }}</div>
            </div>
          </template>
          <div v-else class="fc-log-empty">{{ hasOtherData ? '所选功能暂无运行日志' : '暂无状态数据：插件未运行，或各功能开关未开启、尚未到执行时间' }}</div>
        </div>

      </div>
    </div>
  </div>
</template>

<script setup>import { inject, ref, computed, onMounted, onUnmounted, watch } from 'vue';

import { ElMessage } from 'element-plus';

const shark = inject('shark');

// ===== 顶部导航栏配置（单版块插件：只保留农•功能版块） =====
const navList = [
  { key: 'other', name: '农•功能', icon: '📦' },
];

// ===== 左侧子导航配置 =====
const subTabsMap = {
  other: [
    { key: 'status', name: '功能状态', icon: '🩺' },
    { key: 'pkg', name: '包裹管理', icon: '📦' },
    { key: 'shopstat', name: '商店统计', icon: '📊' },
  ],
};

const activeTab = ref('other');
const activeSubTab = ref('pkg');
const currentNav = computed(() => navList.find((n) => n.key === activeTab.value));
const currentSubTabs = computed(() => subTabsMap[activeTab.value] || []);


// ===== 安全 invoke：插件未运行/重载时静默返回 null，避免面板报错 =====
async function safeInvoke(name, arg) {
  try {
    return await shark.invoke(name, arg);
  } catch (e) {
    return null;
  }
}

// ===== 时间格式化（「功能状态」页「上次执行」列 + CSV 文件名时间戳用） =====
const pad = (n) => n.toString().padStart(2, '0');
function formatFull(sec) { const d = new Date((Number(sec) || 0) * 1000); return `${pad(d.getMonth() + 1)}-${pad(d.getDate())} ${pad(d.getHours())}:${pad(d.getMinutes())}:${pad(d.getSeconds())}`; }

// ===== 商店统计（累计物品池明细 + CSV导出） =====
const statModules = [
  { key: 'charm', name: '魅力之星' },
  { key: 'surprise', name: '惊喜商城' },
  { key: 'family', name: '家族贡献' },
  { key: 'fish', name: '捕鱼补偿' },
  { key: 'mbfamily', name: '手农家族' },
  { key: 'seed', name: '种子精华' },
  { key: 'pasture', name: '牧场九宫格' },
  { key: 'pfamtask', name: '牧场家族任务' },
  { key: 'wishstar', name: '许愿星' },
];
const shopPool = ref({ pools: {}, total: 0, lastUpdate: '', syncCount: 0 });
const poolView = ref('charm');
const poolLoading = ref(false);
const poolRows = computed(() => shopPool.value.pools[poolView.value] || []);

async function loadShopPool(manual = false) {
  if (manual) poolLoading.value = true;
  try {
    const r = await safeInvoke('shopStatAct', { action: 'pool' });
    if (r && r.ok) shopPool.value = r;
    else if (manual) ElMessage.warning('插件未运行，请先开启总开关');
  } finally {
    poolLoading.value = false;
  }
}

async function clearPool() {
  const r = await safeInvoke('shopStatAct', { action: 'clearPool' });
  if (r === null) { ElMessage.warning('插件未运行，请先开启总开关'); return; }
  if (r && r.ok) { shopPool.value.pools = {}; shopPool.value.total = 0; ElMessage.success('统计已清空'); }
}

// CSV 构建（带 BOM 防 Excel 中文乱码，逗号/引号/换行转义）
function csvCell(v) { const s = v === undefined || v === null ? '' : String(v); return /[",\r\n]/.test(s) ? `"${s.replace(/"/g, '""')}"` : s; }
function buildCsv(rows) {
  const head = ['模块', '物品', '价格/进度', '最低', '最高', '出现次数', '首次记录', '最近记录'];
  return '\uFEFF' + [head.join(',')]
    .concat(rows.map((r) => [r.storeName, r.name, r.value, r.min, r.max, r.seen, r.first, r.last].map(csvCell).join(',')))
    .join('\r\n');
}
async function exportCsv(all) {
  const rows = [];
  const seen = new Set(); // 按物品名去重: 同一物品只导出唯一一条
  const mods = all ? statModules : statModules.filter((m) => m.key === poolView.value);
  for (const m of mods) {
    for (const r of shopPool.value.pools[m.key] || []) {
      if (seen.has(r.name)) continue;
      seen.add(r.name);
      rows.push({ storeName: m.name, ...r });
    }
  }
  if (!rows.length) { ElMessage.warning('暂无统计数据可导出'); return; }
  const ts = formatFull(Date.now() / 1000).replace(/[-: ]/g, '');
  const modName = all ? '全部' : (statModules.find((m) => m.key === poolView.value) || {}).name;
  const fileName = `商店统计_${modName}_${ts}.csv`;
  try {
    await shark.invoke('@createDownload', fileName, buildCsv(rows));
    ElMessage.success(`已导出 CSV（${rows.length} 条，已去重），双击用 Excel 打开`);
  } catch (e) {
    ElMessage.error(`导出失败[${(e && e.message) || e}]`);
  }
}

// ===== 功能状态（其它功能模块最近一轮执行结果：成功/失败/内容信息/运行日志） =====
// key 与 pluginStatus.other 一致（handle.js getOtherData 原样返回）
const otherModules = [
  { key: 'transport', name: '运输机' },
  { key: 'sfm', name: '种子精华' },
  { key: 'bee', name: '蜂巢' },
  { key: 'xiaotan', name: '路边小摊' },
  { key: 'square', name: '加工坊' },
  { key: 'wish', name: '许愿树' },
  { key: 'xiaowu', name: '订单小屋' },
  { key: 'exchange', name: '兑换' },
  { key: 'fish', name: '鱼塘' },
  { key: 'xiaoxian', name: '小仙' },
  { key: 'qt', name: '潜艇' },
];
const otherState = ref({});
const otherLoading = ref(false);
const otherSelKey = ref('transport');
const hasOtherData = computed(() => Object.keys(otherState.value).length > 0);

const otherRows = computed(() => otherModules.map(({ key, name }) => {
  const st = otherState.value[key] || {};
  let statusText = '未执行', tagType = 'info';
  if (st.running) { statusText = '执行中'; tagType = 'warning'; }
  else if (st.ok === true) { statusText = '成功'; tagType = 'success'; }
  else if (st.ok === false) { statusText = '失败'; tagType = 'danger'; }
  return { key, name, statusText, tagType, lastText: st.lastTime ? formatFull(st.lastTime) : '-', summary: st.summary || '尚未执行', direction: st.direction || '', running: !!st.running };
}));
const otherOkCount = computed(() => otherRows.value.filter((r) => r.statusText === '成功').length);
const otherFailCount = computed(() => otherRows.value.filter((r) => r.statusText === '失败').length);
const otherRunCount = computed(() => otherRows.value.filter((r) => r.statusText === '执行中').length);
const otherIdleCount = computed(() => otherRows.value.length - otherOkCount.value - otherFailCount.value - otherRunCount.value);
const otherSelLogs = computed(() => (otherState.value[otherSelKey.value] || {}).logs || []);
const otherSelName = computed(() => (otherModules.find((m) => m.key === otherSelKey.value) || {}).name || otherSelKey.value);

async function loadOther(manual = false) {
  if (manual) otherLoading.value = true;
  try {
    const d = await safeInvoke('getOtherData');
    if (d) otherState.value = d;
    else if (manual) ElMessage.warning('插件未运行，请先开启总开关');
  } finally {
    otherLoading.value = false;
  }
}

const onOtherRowClick = (row) => { otherSelKey.value = row.key; };

async function runOther(key) {
  const r = await safeInvoke('runOtherModule', { module: key });
  if (r === null) { ElMessage.warning('插件未运行，请先开启总开关'); return; }
  ElMessage.success('已开始执行，稍后自动刷新状态');
  otherSelKey.value = key;
  setTimeout(loadOther, 3000);
  setTimeout(loadOther, 8000);
}

// 状态子页被点开时立即拉取一次（周期轮询挂在下方 1 秒定时器上）
watch(activeSubTab, (k) => { if (activeTab.value === 'other' && k === 'status') loadOther(); });

// ===== 包裹管理（面板信息展示） =====
const pkgData = ref({ items: [], logs: [], totalOpened: 0, lastQuery: '-', lastOpen: '-', lastResult: '' });
const pkgLoading = ref(false);

async function loadPkg(manual = false) {
  if (manual) pkgLoading.value = true;
  try {
    const r = await safeInvoke('getPkgData');
    if (r) pkgData.value = r;
    else if (manual) ElMessage.warning('插件未运行，请先开启总开关');
  } finally {
    pkgLoading.value = false;
  }
}

// ===== 版块联动：跟随规则页当前版块（规则页切换时写入 localStorage，面板打开/运行中自动跳转） =====
// 单版块插件专用页签联动键，避免与其它插件互相覆盖记住的页签。
const UI_TAB_KEY = 'ncgn_ui_tab';
const isValidTab = (k) => navList.some((n) => n.key === k);
function onStorageTab(e) {
  if (e.key === UI_TAB_KEY && e.newValue && isValidTab(e.newValue) && e.newValue !== activeTab.value) switchTab(e.newValue);
}

// ===== 导航切换 =====
async function switchTab(key) {
  activeTab.value = key;
  try { localStorage.setItem(UI_TAB_KEY, key); } catch {}
  const subs = subTabsMap[key] || [];
  activeSubTab.value = subs.length ? subs[0].key : '';
  if (key === 'other') { await loadOther(); await loadShopPool(); await loadPkg(); }
}

// ===== 本地轮询定时器 =====
let timer = null;
let otherTick = 0;
onMounted(async () => {
  // 单版块插件：只有一个页签，直接进入农•功能页（规则页联动键仍生效，用于回到同一页签）
  await switchTab('other');
  window.addEventListener('storage', onStorageTab);
  timer = setInterval(async () => {
    // 功能状态页：1秒一拍、5拍（5秒）轮询一次模块状态，保证「执行中」徽标与结果及时刷新
    if (activeTab.value === 'other' && activeSubTab.value === 'status') {
      if (++otherTick >= 5) { otherTick = 0; loadOther(); }
    }
  }, 1000);
});
onUnmounted(() => { clearInterval(timer); window.removeEventListener('storage', onStorageTab); });

</script>

<style scoped>
.fc-layout { display: flex; flex-direction: column; height: 100%; }

/* ===== 顶部导航栏 ===== */
.fc-topnav { display: flex; gap: 2px; border-bottom: 2px solid var(--el-border-color); padding-bottom: 0; flex-shrink: 0; }
@media (max-width: 720px) { .fc-topnav { overflow-x: auto; } }
.fc-nav-item {
  display: flex; align-items: center; gap: 5px;
  padding: 8px 14px; cursor: pointer; user-select: none;
  border-bottom: 2px solid transparent; margin-bottom: -2px;
  transition: all 0.2s ease; border-radius: 4px 4px 0 0;
}
.fc-nav-item:hover { background: var(--el-fill-color-light); }
.fc-nav-item.is-active { border-bottom-color: #409eff; }
.fc-nav-icon { font-size: 18px; line-height: 1; }
.fc-nav-text { font-size: 14px; font-weight: bold; color: var(--el-text-color-regular); }
.fc-nav-item.is-active .fc-nav-text { color: #409eff; }

/* ===== 主体布局 ===== */
.fc-body { display: flex; flex: 1; overflow: hidden; }

/* ===== 左侧子导航 ===== */
.fc-sidebar {
  width: 70px; flex-shrink: 0;
  border-right: 1px solid var(--el-border-color);
  overflow-y: auto; padding: 6px 0;
}
@media (max-width: 720px) { .fc-sidebar { width: 56px; } }
.fc-sub-item {
  display: flex; align-items: center; justify-content: center;
  padding: 10px 0; cursor: pointer; user-select: none;
  transition: all 0.15s ease; border-left: 3px solid transparent;
}
.fc-sub-item:hover { background: var(--el-fill-color-light); }
.fc-sub-item.is-active { border-left-color: #13ce66; background: var(--el-fill-color-light); }
.fc-sub-icon { display: none; }
.fc-sub-text { font-size: 13px; color: var(--el-text-color-regular); white-space: nowrap; }
.fc-sub-item.is-active .fc-sub-text { color: #13ce66; font-weight: bold; }

/* ===== 右侧内容区 ===== */
.fc-content { flex: 1; overflow-y: auto; padding: 12px 16px; }
.fc-page { display: flex; flex-direction: column; gap: 6px; }

/* ===== 信息条 ===== */
.fc-plant-bar { display: flex; align-items: center; gap: 10px; flex-wrap: wrap; }
.fc-plant-time { font-size: 12px; color: var(--el-text-color-secondary); }
.fc-plant-status { margin-left: 8px; color: var(--el-text-color-secondary); font-size: 12px; }
.fc-plant-error { font-size: 12px; color: var(--el-color-danger); }

/* ===== 计数行（等宽网格：所有标签同宽对齐，窄屏自动换行仍保持对齐） ===== */


/* ===== 节气控分 ===== */
.fc-jieqi-shop-title { font-size: 13px; font-weight: bold; color: var(--el-text-color-regular); margin-top: 4px; }

/* ===== 日志框 ===== */
.fc-log-box {
  max-height: 500px; overflow-y: auto; padding: 8px 12px;
  background: var(--el-fill-color-light); border-radius: 6px;
  border: 1px solid var(--el-border-color);
}
.fc-log-line { font-size: 12px; line-height: 1.8; color: var(--el-text-color-regular); font-family: Consolas, 'Courier New', monospace; }
.fc-log-empty { font-size: 13px; color: var(--el-text-color-secondary); padding: 20px; text-align: center; }

</style>
