<template>
  <div class="fc-layout">
    <!-- ===== 顶部导航栏（单版块插件：仅保留「农•时光」版块） ===== -->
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
        <!-- ============================== 时光 ============================== -->
        <!-- 时光地块（含操作按钮 + 统计） -->
        <div v-if="activeTab === 'time' && activeSubTab === 'lands'" class="fc-page">
          <div class="fc-plant-bar">
            <el-tag :type="timeState.ok ? 'success' : 'danger'" size="small">
              {{ timeState.ok ? `数据正常 · 共${timeState.count}块时光地` : '尚未同步' }}
            </el-tag>
            <el-button type="primary" size="small" :loading="timeRefreshing" @click="manualTimeRefresh">刷新数据</el-button>
            <el-divider direction="vertical" style="height: 20px;" />
            <el-button type="primary" size="small" :loading="batch.timeRipen" @click="ripenTimeAll">一键秒熟</el-button>
            <el-button type="success" size="small" :loading="batch.timeHarvest" @click="harvestTimeAll">一键收获</el-button>
            <el-button type="primary" size="small" :loading="batch.timeEradicate" @click="eradicateTimeAll">一键铲除</el-button>
          </div>
          <el-table :data="timeState.tableData" size="small" style="width: 100%" max-height="520" :default-sort="{ prop: 'lanId', order: 'ascending' }">
            <el-table-column prop="lanId" label="土地" width="60" sortable align="center" />
            <el-table-column prop="level" label="等级" width="90" align="center" />
            <el-table-column prop="cName" label="作物" min-width="140" />
            <el-table-column label="状态" min-width="190">
              <template #default="scope">
                <span>{{ scope.row.stageText }}</span>
                <span v-if="scope.row.nextText" class="fc-plant-status">{{ scope.row.nextText }}{{ formatHMS(scope.row.time) }}</span>
              </template>
            </el-table-column>
            <el-table-column label="操作" width="150" align="center">
              <template #default="scope">
                <el-button type="primary" size="small" plain :disabled="!(scope.row.stage >= 1 && scope.row.stage <= 5)" @click="ripenTimeOne(scope.row)">秒熟</el-button>
                <el-button type="primary" size="small" plain :disabled="!scope.row.cName || scope.row.cName === '空地'" @click="eradicateTimeOne(scope.row)">铲除</el-button>
              </template>
            </el-table-column>
          </el-table>
          <div v-if="!timeState.ok && timeState.direction" class="fc-plant-error">同步失败：{{ timeState.direction }}</div>
        </div>

        <!-- 时光庭院（状态总览，只读） -->
        <div v-if="activeTab === 'time' && activeSubTab === 'yard'" class="fc-page">
          <div class="fc-plant-bar">
            <el-tag :type="yardState.ok ? 'success' : 'danger'" size="small">
              {{ yardState.ok ? '数据正常' : '尚未同步' }}
            </el-tag>
            <el-button type="primary" size="small" :loading="yardRefreshing" @click="manualYardRefresh">刷新数据</el-button>
            <span v-if="yardState.syncTime" class="fc-yard-sync">同步于 {{ formatSyncTime(yardState.syncTime) }}（引擎每轮自动更新，也可手动刷新）</span>
          </div>
          <div class="fc-stat-row" v-if="yardState.ok">
            <el-tag size="small" type="success" effect="plain">繁荣度 {{ yardState.fanrong }}/{{ yardState.frmax || '?' }}</el-tag>
            <el-tag size="small" type="warning" effect="plain">银子 {{ yardState.silver }}</el-tag>
            <el-tag size="small" type="primary" effect="plain">司南 {{ yardState.sinan }}</el-tag>
            <el-tag size="small" effect="plain">探宝累计 {{ yardState.drawcount }} 次</el-tag>
            <el-tag size="small" type="info" effect="plain">小摊 上{{ yardState.xiaotanUp }} 换{{ yardState.xiaotanEx }}</el-tag>
          </div>
          <div class="fc-jieqi-shop-title" v-if="(yardState.npcs || []).length">NPC（住店/闲逛）</div>
          <el-table v-if="(yardState.npcs || []).length" :data="yardState.npcs" size="small" style="width: 100%" max-height="220">
            <el-table-column prop="name" label="NPC" min-width="110" />
            <el-table-column prop="where" label="位置" width="120" align="center" />
            <el-table-column prop="hobby" label="心愿类型" width="90" align="center" />
            <el-table-column prop="gift" label="今日送礼" width="90" align="center" />
          </el-table>
          <div class="fc-jieqi-shop-title" v-if="(yardState.tasks || []).length">今日任务</div>
          <el-table v-if="(yardState.tasks || []).length" :data="yardState.tasks" size="small" style="width: 100%" max-height="220">
            <el-table-column prop="name" label="任务" min-width="140" />
            <el-table-column prop="type" label="类型" width="80" align="center" />
            <el-table-column prop="progress" label="进度" width="90" align="center" />
            <el-table-column prop="desc" label="说明" min-width="200" show-overflow-tooltip />
          </el-table>
          <div class="fc-jieqi-shop-title" v-if="(yardState.stands || []).length">路边小摊</div>
          <el-table v-if="(yardState.stands || []).length" :data="yardState.stands" size="small" style="width: 100%" max-height="160">
            <el-table-column prop="stand" label="摊位" width="70" align="center" />
            <el-table-column prop="up" label="上架珍品" min-width="130" />
            <el-table-column prop="want" label="求购珍品" min-width="130" />
            <el-table-column prop="status" label="状态" width="90" align="center" />
          </el-table>
          <div class="fc-jieqi-shop-title" v-if="(yardState.treasures || []).length">珍品库存</div>
          <el-table v-if="(yardState.treasures || []).length" :data="yardState.treasures" size="small" style="width: 100%" max-height="200">
            <el-table-column prop="name" label="珍品" min-width="140" />
            <el-table-column prop="type" label="类别" width="90" align="center" />
            <el-table-column prop="quality" label="质量" width="90" align="center" />
            <el-table-column prop="num" label="库存" width="90" align="center" />
          </el-table>
          <div v-if="!yardState.ok && yardState.direction" class="fc-plant-error">庭院：{{ yardState.direction }}</div>
        </div>

        <!-- 时光日志 -->
        <div v-if="activeTab === 'time' && activeSubTab === 'logs'" class="fc-page">
          <div class="fc-log-box">
            <div v-for="(line, i) in timeState.engine.logs" :key="i" class="fc-log-line">{{ line }}</div>
            <div v-if="!timeState.engine.logs.length" class="fc-log-empty">暂无执行记录</div>
          </div>
        </div>

        <!-- 节气控分（订单状态 + 阳光商店） -->
        <div v-if="activeTab === 'time' && activeSubTab === 'jieqi'" class="fc-page">
          <div class="fc-plant-bar">
            <el-tag :type="jq.ok ? 'success' : 'danger'" size="small">
              {{ jq.ok ? `数据正常 · 积分${jq.score}/${jq.target}` : '尚未执行' }}
            </el-tag>
            <el-button type="primary" size="small" :loading="jqRunning" @click="runJieqi">立即执行</el-button>
          </div>
          <div class="fc-stat-row" v-if="jq.syncTime">
            <el-tag size="small" type="success" effect="plain">积分 {{ jq.score }}/{{ jq.target || '未设' }}</el-tag>
            <el-tag size="small" type="primary" effect="plain">节气点 {{ jq.jieqidian }}</el-tag>
            <el-tag size="small" type="warning" effect="plain">阳光值 {{ jq.sun }}</el-tag>
            <el-tag size="small" effect="plain">今日提交 {{ jq.tasksnum }}/{{ jq.limit }}</el-tag>
            <el-tag size="small" type="info" effect="plain">特殊单 {{ jq.specialnum }}</el-tag>
            <el-tag size="small" type="danger" effect="plain" class="fc-tag-crops">作物 {{ (jq.crops || []).join('/') }}</el-tag>
          </div>
          <div class="fc-jieqi-shop-title" v-if="jq.weekConf && (jq.weekConf.special || jq.weekConf.normal || jq.weekConf.limit || jq.weekConf.giveup)">
            方案{{ jq.plan }} 第{{ jq.week }}周今日配置：特殊[{{ jq.weekConf.special || '全局' }}] 普通[{{ jq.weekConf.normal || '全局' }}] 上限[{{ jq.weekConf.limit || jq.limit }}] 放弃[{{ jq.weekConf.giveup || '未设' }}]
          </div>
          <el-table :data="jq.orders || []" size="small" style="width: 100%" max-height="360">
            <el-table-column prop="id" label="订单" width="60" align="center" />
            <el-table-column prop="type" label="类型" width="70" align="center" />
            <el-table-column prop="status" label="状态" width="90" align="center" />
            <el-table-column prop="needName" label="需作物" width="90" align="center" />
            <el-table-column prop="needNum" label="需数量" width="80" align="center" />
            <el-table-column prop="jf" label="积分/额外" align="center" />
          </el-table>
          <div v-if="(jq.shop || []).length" class="fc-jieqi-shop-title">阳光商店（已配置的兑换项）</div>
          <el-table v-if="(jq.shop || []).length" :data="jqShopRows" size="small" style="width: 100%" max-height="220">
            <el-table-column prop="name" label="商品" min-width="140" />
            <el-table-column prop="price" label="价格" width="90" align="center" />
            <el-table-column prop="buyText" label="已换" width="110" align="center" />
          </el-table>
          <div v-if="!jq.ok && jq.direction" class="fc-plant-error">节气控分：{{ jq.direction }}</div>
        </div>

        <!-- 偷节气种子（状态 + 手动执行） -->
        <div v-if="activeTab === 'time' && activeSubTab === 'steal'" class="fc-page">
          <div class="fc-plant-bar">
            <el-tag :type="steal.finish ? 'success' : (steal.ok ? 'primary' : 'danger')" size="small">
              {{ steal.finish ? `今日已完成 · 共偷${steal.stolen}个` : (steal.ok ? `运行中 · 第${steal.week}周周${stealDayName}` : '尚未执行') }}
            </el-tag>
            <el-button type="primary" size="small" :loading="stealRunning" @click="runSteal">立即执行</el-button>
          </div>
          <div class="fc-stat-row" v-if="steal.syncTime">
            <el-tag size="small" type="success" effect="plain">已偷 {{ steal.stolen }} 个</el-tag>
            <el-tag size="small" type="warning" effect="plain">剩余配额 {{ (steal.quota || []).join('/') || '未定' }}</el-tag>
            <el-tag size="small" effect="plain">扫描好友 {{ steal.scanned }}</el-tag>
            <el-tag size="small" type="info" effect="plain">监视作物 {{ steal.watching }}</el-tag>
          </div>
          <div class="fc-jieqi-shop-title" v-if="steal.plan">第{{ steal.week }}周今日计划：{{ steal.plan }}</div>
          <div v-if="!steal.ok && steal.direction" class="fc-plant-error">偷节气种子：{{ steal.direction }}</div>
          <div class="fc-log-box">
            <div v-for="(line, i) in steal.logs || []" :key="i" class="fc-log-line">{{ line }}</div>
            <div v-if="!(steal.logs || []).length" class="fc-log-empty">暂无执行记录</div>
          </div>
        </div>
      </div>
    </div>
  </div>
</template>

<script setup>
import { inject, ref, computed, onMounted, onUnmounted } from 'vue';
import { ElMessage } from 'element-plus';

const shark = inject('shark');

// ===== 顶部导航栏配置（单版块插件：只保留「农•时光」版块） =====
const navList = [
  { key: 'time', name: '时光农场', icon: '⏰' },
];

// ===== 左侧子导航配置 =====
const subTabsMap = {
  time: [
    { key: 'lands', name: '地块', icon: '⏰' },
    { key: 'yard', name: '庭院', icon: '🏡' },
    { key: 'jieqi', name: '节气控分', icon: '🧮' },
    { key: 'steal', name: '偷节气种子', icon: '🎯' },
    { key: 'logs', name: '日志', icon: '📜' },
  ],
};

const activeTab = ref('time');
const activeSubTab = ref('lands');
const currentNav = computed(() => navList.find((n) => n.key === activeTab.value));
const currentSubTabs = computed(() => subTabsMap[activeTab.value] || []);

// ===== 时光数据 =====
const timeState = ref({ ok: false, count: 0, tableData: [], syncTime: 0, direction: '', engine: { running: false, lastTime: 0, counts: { ripened: 0, dug: 0, errors: 0 }, logs: [] } });
const timeRefreshing = ref(false);

// ===== 节气控分 =====
const jq = ref({ ok: false, direction: '', syncTime: 0, score: 0, jieqidian: 0, sun: 0, tasksnum: 0, specialnum: 0, target: 0, week: 0, limit: 0, crops: [], seedIds: [], orders: [], shop: [], plan: 'A', weekConf: { special: '', normal: '', limit: '', giveup: '' } });
const jqRunning = ref(false);
const jqShopRows = computed(() => (jq.value.shop || []).filter((s) => (shark.rule.jq_exchange || []).includes(s.id)).map((s) => ({ ...s, buyText: `${s.buyTimes}/9次` })));
async function runJieqi() {
  if (jqRunning.value) return;
  const r = await safeInvoke('runJieqiScore');
  if (r === null) { ElMessage.warning('插件未运行，请先开启总开关'); return; }
  jqRunning.value = true;
  ElMessage.success('节气控分已开始执行，稍后自动刷新');
  for (let i = 0; i < 10; i++) { await new Promise((res) => setTimeout(res, 3000)); await loadTimeState(); if (jq.value.syncTime) break; }
  jqRunning.value = false;
}

// ===== 偷节气种子 =====
const steal = ref({ ok: false, direction: '', syncTime: 0, week: 0, day: 0, plan: '', quota: [], seedIds: [], stolen: 0, scanned: 0, watching: 0, finish: false, logs: [] });
const stealRunning = ref(false);
const CN_DAY = ['一', '二', '三', '四', '五', '六', '日'];
const stealDayName = computed(() => CN_DAY[(steal.value.day || 1) - 1] || '');
async function runSteal() {
  if (stealRunning.value) return;
  const r = await safeInvoke('runStealSeeds');
  if (r === null) { ElMessage.warning('插件未运行，请先开启总开关'); return; }
  if (!r.started) { ElMessage.info('今日偷取已完成或正在执行中'); return; }
  stealRunning.value = true;
  ElMessage.success('偷取周期已开始，稍后自动刷新');
  const baseSync = steal.value.syncTime || 0;
  for (let i = 0; i < 10; i++) { await new Promise((res) => setTimeout(res, 3000)); await loadTimeState(); if ((steal.value.syncTime || 0) > baseSync && (steal.value.logs || []).length) break; }
  stealRunning.value = false;
}

// ===== 时光庭院（只读状态） =====
const yardState = ref({ ok: false, direction: '', syncTime: 0, fanrong: 0, frmax: 0, silver: 0, sinan: 0, drawcount: 0, xiaotanUp: '0/20', xiaotanEx: '0/20', rooms: [], npcs: [], tasks: [], stands: [], treasures: [] });
const yardRefreshing = ref(false);
function formatSyncTime(sec) { const t = new Date((Number(sec) || 0) * 1000); const p = (n) => n.toString().padStart(2, '0'); return `${p(t.getHours())}:${p(t.getMinutes())}:${p(t.getSeconds())}`; }
async function manualYardRefresh() {
  yardRefreshing.value = true;
  const r = await safeInvoke('refreshYard');
  if (r === null) { yardRefreshing.value = false; ElMessage.warning('插件未运行，请先开启总开关'); return; }
  const baseSync = yardState.value.syncTime || 0;
  for (let i = 0; i < 6; i++) { await new Promise((res) => setTimeout(res, 3000)); await loadTimeState(); if ((yardState.value.syncTime || 0) > baseSync) break; }
  yardRefreshing.value = false;
  ElMessage.success('庭院数据已刷新');
}

// ===== 时间格式 =====
const pad = (n) => n.toString().padStart(2, '0');
function formatHMS(sec) { sec = Math.max(0, Math.floor(Number(sec) || 0)); return `${pad(Math.floor(sec / 3600))}:${pad(Math.floor((sec % 3600) / 60))}:${pad(sec % 60)}`; }

// ===== 安全 invoke：插件未运行/重载时静默返回 null，避免面板报错 =====
async function safeInvoke(name, arg) {
  try {
    return await shark.invoke(name, arg);
  } catch (e) {
    return null;
  }
}

// ===== 时光数据操作 =====
async function loadTimeState() { const d = await safeInvoke('getTimeData'); if (d) { if (!d.engine) d.engine = { running: false, lastTime: 0, counts: { ripened: 0, dug: 0, errors: 0 }, logs: [] }; d.tableData = (d.tableData || []).map((r) => ({ ...r, _base: r.time || 0, _tickMode: r.stage === 6 || r.stage === 7 ? 'up' : 'down' })); timeState.value = d; if (d.jieqi) jq.value = d.jieqi; if (d.steal) steal.value = d.steal; if (d.yard) yardState.value = d.yard; } return d; }
function isTimeStale(d) { if (!d || !d.ok) return true; const intervalMin = Number(shark.rule.time_interval) || 60; return Math.floor(Date.now() / 1000) - (d.syncTime || 0) > intervalMin * 60 + 60; }
async function manualTimeRefresh() { timeRefreshing.value = true; const r = await safeInvoke('refreshTime'); if (r === null) { timeRefreshing.value = false; ElMessage.warning('插件未运行，请先开启总开关'); return; } for (let i = 0; i < 6; i++) { await new Promise((r) => setTimeout(r, 3000)); const d = await loadTimeState(); if (d && d.ok && !isTimeStale(d)) break; } timeRefreshing.value = false; ElMessage.success('时光数据已刷新'); }

// ===== 批量动作（时光地块） =====
const batch = ref({ timeHarvest: false, timeEradicate: false, timeRipen: false });
async function doTimeAction(name, key, tip, arg) {
  if (batch.value[key]) return; batch.value[key] = true;
  const r = await safeInvoke(name, arg);
  if (r === null) { ElMessage.warning('插件未运行，请先开启总开关'); batch.value[key] = false; return; }
  ElMessage.success(tip);
  const baseSync = timeState.value.syncTime || 0;
  for (let i = 0; i < 8; i++) { await new Promise((r) => setTimeout(r, 3000)); const d = await loadTimeState(); if (d && d.ok && (d.syncTime || 0) > baseSync) break; }
  batch.value[key] = false;
}
const harvestTimeAll = () => doTimeAction('harvestTimeLand', 'timeHarvest', '一键收获时光作物已开始');
const ripenTimeAll = () => doTimeAction('ripenTimeLand', 'timeRipen', '一键秒熟时光作物已开始');
const eradicateTimeAll = () => doTimeAction('eradicateTimeLand', 'timeEradicate', '一键铲除时光作物已开始');
// 单地块操作
const ripenTimeOne = (row) => doTimeAction('ripenTimeLand', `timeRipen${row.lanId}`, `时光土地${row.lanId}秒熟已开始`, row.lanId);
const eradicateTimeOne = (row) => doTimeAction('eradicateTimeLand', `timeErad${row.lanId}`, `时光土地${row.lanId}铲除已开始`, row.lanId);

// ===== 版块联动：跟随规则页当前版块（规则页切换时写入 localStorage，面板打开/运行中自动跳转） =====
const UI_TAB_KEY = 'ncsg_ui_tab';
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
  if (key === 'time') { const d = await loadTimeState(); if (isTimeStale(d)) { timeRefreshing.value = true; const r = await safeInvoke('refreshTime'); if (r !== null) setTimeout(() => { loadTimeState(); }, 4000); timeRefreshing.value = false; } }
}

// ===== 本地倒计时定时器 =====
let timer = null;
onMounted(async () => {
  let saved = null;
  try { saved = localStorage.getItem(UI_TAB_KEY); } catch {}
  if (saved && isValidTab(saved)) await switchTab(saved);
  else await switchTab('time');
  window.addEventListener('storage', onStorageTab);
  timer = setInterval(async () => {
    if (activeTab.value !== 'time') return;
    const elapsed = Math.floor(Date.now() / 1000) - (timeState.value.syncTime || 0);
    timeState.value.tableData = timeState.value.tableData.map((r) => { if (!r.nextText) return r; return { ...r, time: r._tickMode === 'up' ? r._base + Math.max(0, elapsed) : Math.max(0, r._base - Math.max(0, elapsed)) }; });
    const wasRunning = timeState.value.engine.running; const d2 = await safeInvoke('getTimeData'); if (d2 && d2.engine) timeState.value.engine = d2.engine; if (d2 && d2.steal) steal.value = d2.steal; if (wasRunning && !timeState.value.engine.running) await loadTimeState();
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
.fc-plant-status { margin-left: 8px; color: var(--el-text-color-secondary); font-size: 12px; }
.fc-plant-error { font-size: 12px; color: var(--el-color-danger); }

/* ===== 计数行（等宽网格：所有标签同宽对齐，窄屏自动换行仍保持对齐） ===== */
.fc-stat-row { display: grid; grid-template-columns: repeat(auto-fill, minmax(110px, 1fr)); gap: 6px; }
/* 计数标签与表格表头同高（24px），上下间距与页面节奏一致 */
.fc-stat-row .el-tag { width: 100%; justify-content: center; box-sizing: border-box; margin-right: 0; height: 24px; padding: 0 8px; }
/* 作物种子串可能很长：独占一行但框随文字自适应宽度，不再拉满 */
.fc-stat-row .el-tag.fc-tag-crops { grid-column: 1 / -1; justify-self: start; width: max-content; max-width: 100%; height: auto; min-height: 24px; white-space: normal; line-height: 20px; padding: 2px 8px; }
/* 表格行距微收，表头/单元格与计数行对齐 */
.fc-content .el-table--small .el-table__cell { padding: 5px 0; }

/* ===== 节气控分 ===== */
.fc-jieqi-shop-title { font-size: 13px; font-weight: bold; color: var(--el-text-color-regular); margin-top: 4px; }

/* ===== 庭院 ===== */
.fc-yard-sync { font-size: 12px; color: var(--el-text-color-secondary); }

/* ===== 日志框 ===== */
.fc-log-box {
  max-height: 500px; overflow-y: auto; padding: 8px 12px;
  background: var(--el-fill-color-light); border-radius: 6px;
  border: 1px solid var(--el-border-color);
}
.fc-log-line { font-size: 12px; line-height: 1.8; color: var(--el-text-color-regular); font-family: Consolas, 'Courier New', monospace; }
.fc-log-empty { font-size: 13px; color: var(--el-text-color-secondary); padding: 20px; text-align: center; }
</style>
