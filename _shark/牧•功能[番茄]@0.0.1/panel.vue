<template>
  <div class="fc-layout">
    <!-- ===== 顶部导航栏（单版块插件） ===== -->
    <div class="fc-topnav">
      <div
        v-for="nav in navList"
        :key="nav.key"
        class="fc-nav-item"
        :class="{ 'is-active': activeTab === nav.key }"
        @click="switchTab(nav.key)"
      >
        <span class="fc-nav-icon">{{ nav.icon }}</span>
        <span class="fc-nav-text">{{ nav.name }}</span>
      </div>
    </div>

    <!-- ===== 主体：左侧子导航 + 右侧内容 ===== -->
    <div class="fc-body">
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

      <div class="fc-content">
        <!-- ============================== 功能状态 ============================== -->
        <div v-if="activeSubTab === 'status'" class="fc-page">
          <div class="fc-plant-bar">
            <el-tag :type="failCount ? 'danger' : (okCount || runCount ? 'success' : 'info')" size="small">
              成功{{ okCount }} · 失败{{ failCount }} · 执行中{{ runCount }} · 未执行{{ idleCount }}
            </el-tag>
            <span class="fc-plant-time">显示各模块最近一轮自动执行的结果，点击行可查看该模块的运行日志</span>
            <el-button size="small" :loading="loading" @click="loadStatus(true)">刷新</el-button>
          </div>
          <el-table :data="rows" size="small" style="width: 100%" max-height="380" highlight-current-row @row-click="onRowClick">
            <el-table-column prop="name" label="功能" width="110" align="center" />
            <el-table-column label="状态" width="96" align="center">
              <template #default="{ row }">
                <el-tag size="small" :type="row.tagType">{{ row.statusText }}</el-tag>
              </template>
            </el-table-column>
            <el-table-column label="上次执行" width="150" align="center">
              <template #default="{ row }">{{ row.lastText }}</template>
            </el-table-column>
            <el-table-column label="内容信息" min-width="260" show-overflow-tooltip>
              <template #default="{ row }">
                <span>{{ row.summary }}</span>
                <span v-if="row.direction" class="fc-plant-error" style="margin-left: 8px">{{ row.direction }}</span>
              </template>
            </el-table-column>
            <el-table-column label="操作" width="100" align="center">
              <template #default="{ row }">
                <el-button type="primary" size="small" plain :disabled="row.running" @click.stop="runModule(row.key)">{{ row.running ? '执行中' : '立即执行' }}</el-button>
              </template>
            </el-table-column>
          </el-table>
          <template v-if="selLogs.length">
            <div class="fc-jieqi-shop-title">{{ selName }} · 运行日志（最近{{ selLogs.length }}条）</div>
            <div class="fc-log-box" style="max-height: 220px;">
              <div v-for="(line, i) in selLogs" :key="i" class="fc-log-line">{{ line }}</div>
            </div>
          </template>
          <div v-else class="fc-log-empty">{{ hasData ? (selName ? '所选模块暂无运行日志' : '点击表格行可查看该模块的运行日志') : '暂无状态数据：插件未运行，或各模块开关未开启' }}</div>
        </div>

        <!-- ============================== 牧场概览 ============================== -->
        <div v-if="activeSubTab === 'overview'" class="fc-page">
          <div class="fc-plant-bar">
            <el-tag :type="ov.ok ? 'success' : 'info'" size="small">
              {{ ov.ok ? `数据正常 · 同步于 ${formatFull(ov.syncTime)}` : '尚未同步' }}
            </el-tag>
            <el-button size="small" :loading="ovLoading" @click="loadOverview(true)">刷新</el-button>
          </div>

          <!-- 养殖 -->
          <template v-if="ov.aqua && ov.aqua.info">
            <div class="fc-jieqi-shop-title">养殖（{{ ov.aqua.info.nick || '—' }}）</div>
            <div class="fc-stat-row">
              <el-tag size="small" type="warning" effect="plain">金币 {{ ov.aqua.info.money ?? '—' }}</el-tag>
              <el-tag size="small" type="danger" effect="plain">点券 {{ ov.aqua.info.coupon ?? '—' }}</el-tag>
              <el-tag size="small" type="success" effect="plain">金钻 {{ ov.aqua.info.goldDiamond ?? '—' }}</el-tag>
              <el-tag size="small" type="primary" effect="plain">牧草 {{ ov.aqua.info.animalFood ?? '—' }}</el-tag>
              <el-tag size="small" effect="plain">窝lv{{ ov.aqua.info.houseLv ?? '—' }} · 棚lv{{ ov.aqua.info.shedLv ?? '—' }}</el-tag>
              <el-tag size="small" effect="plain" v-if="ov.aqua.info.goldHouse">金位 窝{{ ov.aqua.info.goldHouse }} · 棚{{ ov.aqua.info.goldShed }}</el-tag>
            </div>
            <el-table :data="ov.aqua.tableData" size="small" style="width: 100%" max-height="220">
              <el-table-column prop="serial" label="位" width="55" align="center" />
              <el-table-column prop="name" label="动物" min-width="120" />
              <el-table-column prop="house" label="家" width="70" align="center" />
              <el-table-column prop="newName" label="当前阶段" min-width="90" align="center" />
              <el-table-column prop="nextName" label="下一阶段" min-width="90" align="center" />
              <el-table-column label="剩余" width="100" align="center">
                <template #default="{ row }">{{ row.time < 0 ? '—' : formatHMS(row.time) }}</template>
              </el-table-column>
            </el-table>
          </template>

          <!-- 饲养大厅 -->
          <template v-if="ov.hall">
            <div class="fc-jieqi-shop-title">饲养大厅</div>
            <el-table :data="ov.hall.tableData" size="small" style="width: 100%" max-height="180">
              <el-table-column prop="name" label="动物" min-width="110" />
              <el-table-column prop="status" label="状态" width="90" align="center" />
              <el-table-column prop="food" label="食物" width="70" align="center" />
              <el-table-column prop="product" label="产品" width="70" align="center" />
              <el-table-column label="剩余" width="100" align="center">
                <template #default="{ row }">{{ row.time > 0 ? formatHMS(row.time) : '—' }}</template>
              </el-table-column>
            </el-table>
          </template>

          <!-- 栖息大树 -->
          <template v-if="ov.bird">
            <div class="fc-jieqi-shop-title">栖息大树<template v-if="ov.bird.tree">（lv{{ ov.bird.tree.lv }} · 精力{{ ov.bird.tree.power }} · {{ ov.bird.tree.birdCount }}只鸟）</template></div>
            <el-table :data="ov.bird.tableData" size="small" style="width: 100%" max-height="180">
              <el-table-column prop="name" label="飞鸟" min-width="110" />
              <el-table-column prop="rank" label="阶级" width="70" align="center" />
              <el-table-column prop="lv" label="产出" width="80" align="center" />
              <el-table-column prop="tip" label="状态" width="90" align="center" />
              <el-table-column label="剩余" width="110" align="center">
                <template #default="{ row }">{{ row.time > 0 ? formatHMS(row.time) : '—' }}</template>
              </el-table-column>
            </el-table>
          </template>

          <!-- 表演场 -->
          <template v-if="ov.show && ov.show.info">
            <div class="fc-jieqi-shop-title">表演场</div>
            <div class="fc-stat-row">
              <el-tag size="small" type="success" effect="plain">免费体力 {{ ov.show.info.freeTili ?? '—' }}</el-tag>
              <el-tag size="small" type="warning" effect="plain">道具体力 {{ ov.show.info.vt2279 ?? '—' }}</el-tag>
              <el-tag size="small" type="primary" effect="plain">上阵 {{ ov.show.info.spriteCount ?? '—' }}/{{ ov.show.info.cellNum ?? '—' }}</el-tag>
              <el-tag size="small" effect="plain">免费PK {{ ov.show.info.freepkNum ?? '—' }}</el-tag>
            </div>
            <el-table :data="ov.show.tableData" size="small" style="width: 100%" max-height="180">
              <el-table-column prop="opt_id" label="精灵ID" width="90" align="center" />
              <el-table-column prop="status" label="状态" width="90" align="center" />
              <el-table-column prop="performeNum" label="已表演" width="70" align="center" />
              <el-table-column label="剩余" width="110" align="center">
                <template #default="{ row }">{{ row.time > 0 ? formatHMS(row.time) : '—' }}</template>
              </el-table-column>
            </el-table>
          </template>

          <div v-if="!ov.ok && ov.direction" class="fc-plant-error">概览同步失败：{{ ov.direction }}</div>
          <div v-if="!ov.ok" class="fc-log-empty">暂无数据，点「刷新」同步（需插件总开关已开启）</div>
        </div>

        <!-- ============================== 图鉴养殖 ============================== -->
        <div v-if="activeSubTab === 'book'" class="fc-page">
          <div class="fc-plant-bar">
            <el-tag :type="book.ok ? 'success' : 'info'" size="small">
              {{ book.ok ? `共 ${book.rows.length} 项 · 同步于 ${formatFull(book.syncTime)}` : '尚未同步' }}
            </el-tag>
            <span class="fc-plant-time">勾选后点「兑换N只」（材料不足自动失败）；「秒熟全部」用罐头把未成熟动物催熟；日志见「功能状态」页养殖模块</span>
            <el-button size="small" :loading="bookLoading" @click="loadBook(true)">刷新</el-button>
          </div>
          <div class="fc-plant-bar" style="margin-top: 4px;">
            <el-input-number v-model="bookCount" :min="1" :max="10" size="small" />
            <el-button size="small" type="primary" plain :disabled="!selBookRows.length" @click="exchangeSelected">兑换选中 ×{{ bookCount }}</el-button>
            <el-button size="small" type="warning" plain @click="matureAll">秒熟全部</el-button>
            <span class="fc-plant-time">已选 {{ selBookRows.length }} 项</span>
          </div>
          <el-table :data="book.rows" size="small" style="width: 100%" max-height="480" @selection-change="onBookSelChange">
            <el-table-column type="selection" width="42" />
            <el-table-column prop="keyName" label="图鉴" width="110" align="center" />
            <el-table-column prop="animal_name" label="动物" min-width="110" />
            <el-table-column label="点亮/满星" width="96" align="center">
              <template #default="{ row }">
                <el-tag v-if="row.isMaxLv" size="small" type="success">满星</el-tag>
                <el-tag v-else-if="row.islightUp" size="small" type="primary">已点亮</el-tag>
                <el-tag v-else size="small" type="info">未点亮</el-tag>
              </template>
            </el-table-column>
            <el-table-column prop="harvest" label="已收获" width="80" align="center" />
            <el-table-column prop="release" label="放养中" width="80" align="center" />
            <el-table-column prop="backpack" label="背包" width="70" align="center" />
            <el-table-column label="操作" width="90" align="center">
              <template #default="{ row }">
                <el-button size="small" text type="primary" @click="exchangeOne(row)">兑1只</el-button>
              </template>
            </el-table-column>
          </el-table>
          <div v-if="!book.ok" class="fc-log-empty">暂无数据，点「刷新」同步（需插件总开关已开启；首次构建图鉴较慢）</div>
        </div>
      </div>
    </div>
  </div>
</template>

<script setup>import { inject, ref, computed, onMounted, onUnmounted } from 'vue';
import { ElMessage } from 'element-plus';

const shark = inject('shark');

// ===== 顶部导航栏配置（单版块插件：只保留「牧•功能」版块） =====
const navList = [
  { key: 'pasture', name: '牧•功能', icon: '🐑' },
];

// ===== 左侧子导航配置 =====
const subTabsMap = {
  pasture: [
    { key: 'status', name: '功能状态', icon: '🩺' },
    { key: 'overview', name: '牧场概览', icon: '📋' },
    { key: 'book', name: '图鉴养殖', icon: '📖' },
  ],
};

const activeTab = ref('pasture');
const activeSubTab = ref('status');
const currentSubTabs = computed(() => subTabsMap[activeTab.value] || []);

// 顶部导航切换（单版块插件仅一个页签）
function switchTab(key) {
  activeTab.value = key;
}

// ===== 功能状态（5 模块最近一轮执行结果） =====
const pastureModules = [
  { key: 'aqua', name: '养殖' },
  { key: 'hall', name: '饲养大厅' },
  { key: 'bird', name: '栖息大树' },
  { key: 'show', name: '表演场' },
  { key: 'steal', name: '偷产物' },
];
const state = ref({});
const loading = ref(false);
const selKey = ref('');
let tick = 0;
const hasData = computed(() => Object.keys(state.value).length > 0);

const rows = computed(() => pastureModules.map(({ key, name }) => {
  const st = state.value[key] || {};
  let statusText = '未执行', tagType = 'info';
  if (st.running) { statusText = '执行中'; tagType = 'warning'; }
  else if (st.ok === true) { statusText = '成功'; tagType = 'success'; }
  else if (st.ok === false) { statusText = '失败'; tagType = 'danger'; }
  return { key, name, statusText, tagType, lastText: st.lastTime ? formatFull(st.lastTime) : '-', summary: st.summary || '尚未执行', direction: st.direction || '', running: !!st.running };
}));
const okCount = computed(() => rows.value.filter((r) => r.statusText === '成功').length);
const failCount = computed(() => rows.value.filter((r) => r.statusText === '失败').length);
const runCount = computed(() => rows.value.filter((r) => r.statusText === '执行中').length);
const idleCount = computed(() => rows.value.length - okCount.value - failCount.value - runCount.value);
const selLogs = computed(() => (state.value[selKey.value] || {}).logs || []);
const selName = computed(() => (pastureModules.find((m) => m.key === selKey.value) || {}).name || '');

async function loadStatus(manual = false) {
  if (manual) loading.value = true;
  try {
    const d = await safeInvoke('getPastureData');
    if (d) state.value = d;
    else if (manual) ElMessage.warning('插件未运行，请先开启总开关');
  } finally {
    loading.value = false;
  }
}

const onRowClick = (row) => { selKey.value = row.key; };

async function runModule(key) {
  const r = await safeInvoke('runPastureModule', { module: key });
  if (r === null) { ElMessage.warning('插件未运行，请先开启总开关'); return; }
  if (r && r.ok === false) { ElMessage.warning(r.msg || '无法执行'); return; }
  ElMessage.success('已开始执行，稍后自动刷新状态');
  selKey.value = key;
  setTimeout(loadStatus, 3000);
  setTimeout(loadStatus, 8000);
}

// ===== 牧场概览 =====
const ov = ref({ ok: false, syncTime: 0, direction: '', aqua: {}, hall: {}, bird: {}, show: {} });
const ovLoading = ref(false);

async function loadOverview(manual = false) {
  if (manual) ovLoading.value = true;
  try {
    const d = await safeInvoke('getOverview', { refresh: manual === true });
    if (d && d.isok) ov.value = d;
    else if (manual) ElMessage.warning((d && d.direction) || '插件未运行，请先开启总开关');
  } finally {
    ovLoading.value = false;
  }
}

// ===== 图鉴养殖 =====
const book = ref({ ok: false, syncTime: 0, rows: [] });
const bookLoading = ref(false);
const bookCount = ref(1);
const selBookRows = ref([]);

async function loadBook(manual = false) {
  if (manual) bookLoading.value = true;
  try {
    const d = await safeInvoke('getIllustrated');
    if (d && Array.isArray(d.rows)) {
      book.value = { ok: true, syncTime: Date.now() / 1000, rows: d.rows };
    } else if (manual) {
      ElMessage.warning('插件未运行，请先开启总开关');
    }
  } finally {
    bookLoading.value = false;
  }
}

function onBookSelChange(sel) {
  selBookRows.value = sel || [];
}

async function exchangeSelected() {
  if (!selBookRows.value.length) return;
  let okCount = 0;
  let offline = false;
  for (const row of selBookRows.value) {
    const rr = await safeInvoke('exchangeIllustrated', { compoundId: row.compoundId, number: bookCount.value });
    if (rr === null) { offline = true; break; }
    if (rr && rr.ok) okCount++;
  }
  if (offline) ElMessage.warning('插件未运行，请先开启总开关');
  else if (okCount) ElMessage.success(`已提交${okCount}项兑换任务，结果见「功能状态」页养殖日志`);
  else ElMessage.warning('兑换任务提交失败');
}

async function exchangeOne(row) {
  const r = await safeInvoke('exchangeIllustrated', { compoundId: row.compoundId, number: 1 });
  if (r === null) { ElMessage.warning('插件未运行，请先开启总开关'); return; }
  if (r && r.ok) ElMessage.success(`已提交兑换 ${row.animal_name}，结果见「功能状态」页养殖日志`);
  else ElMessage.warning((r && r.msg) || '兑换任务提交失败');
}

async function matureAll() {
  const r = await safeInvoke('instantMature', {});
  if (r === null) { ElMessage.warning('插件未运行，请先开启总开关'); return; }
  if (r && r.ok) ElMessage.success('秒熟任务已开始（罐头贪心），结果见「功能状态」页养殖日志');
}

// ===== 本地工具 =====
async function safeInvoke(channel, payload) {
  try {
    return await shark.invoke(channel, payload);
  } catch (e) {
    return null;
  }
}

const pad = (n) => n.toString().padStart(2, '0');
function formatFull(ts) {
  if (!ts) return '-';
  const d = new Date(ts * 1000);
  return `${pad(d.getMonth() + 1)}-${pad(d.getDate())} ${pad(d.getHours())}:${pad(d.getMinutes())}:${pad(d.getSeconds())}`;
}
function formatHMS(sec) {
  sec = Math.max(0, Math.floor(Number(sec) || 0));
  const h = Math.floor(sec / 3600);
  const m = Math.floor((sec % 3600) / 60);
  const s = sec % 60;
  return `${pad(h)}:${pad(m)}:${pad(s)}`;
}

// ===== 生命周期：进页面拉一次 + 功能状态页 5 秒轮询 =====
let timer = null;
onMounted(() => {
  loadStatus();
  timer = setInterval(() => {
    if (activeSubTab.value === 'status') {
      if (++tick >= 5) { tick = 0; loadStatus(); }
    }
  }, 1000);
});
onUnmounted(() => { clearInterval(timer); });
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

/* ===== 计数行（等宽网格：所有标签同宽对齐） ===== */
.fc-stat-row { display: grid; grid-template-columns: repeat(auto-fill, minmax(110px, 1fr)); gap: 6px; }
.fc-stat-row .el-tag { width: 100%; justify-content: center; box-sizing: border-box; margin-right: 0; height: 24px; padding: 0 8px; }
.fc-content .el-table--small .el-table__cell { padding: 5px 0; }

/* ===== 小节标题 ===== */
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
