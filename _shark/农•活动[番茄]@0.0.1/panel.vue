<template>
  <div class="fc-layout">
    <!-- ===== 顶部导航栏（单版块插件：仅「农•活动」） ===== -->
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
        <!-- ============================== 活动 - 活动状态 ============================== -->
        <div v-if="activeTab === 'activity' && activeSubTab === 'status'" class="fc-page">
          <div class="fc-plant-bar">
            <el-tag :type="actState.running ? 'success' : 'info'" size="small">
              {{ actState.running ? '今日周期执行中' : (actState.lastTs ? '今日周期已结束' : '尚未启动') }}
            </el-tag>
            <el-tag size="small" type="info">共 {{ actState.total }} 个活动</el-tag>
            <el-select v-model="actTypeFilter" size="small" style="width: 110px">
              <el-option label="全部" value="all" />
              <el-option label="农场" value="farm" />
              <el-option label="牧场" value="pasture" />
            </el-select>
            <el-button size="small" :loading="actLoading" @click="loadActivity">刷新</el-button>
            <el-input
              v-model="actSearch"
              size="small"
              clearable
              placeholder="搜索活动名称"
              style="width: 180px;"
            />
          </div>
          <el-table :data="actRows" size="small" style="width: 100%" max-height="520">
            <el-table-column type="index" label="#" width="55" align="center" />
            <el-table-column prop="name" label="活动" min-width="150" />
            <el-table-column label="类型" width="80" align="center">
              <template #default="{ row }">{{ row.type === 'farm' ? '农场' : '牧场' }}</template>
            </el-table-column>
            <el-table-column
              label="状态"
              width="110"
              align="center"
              sortable
              :sort-by="actStatusRank"
              :sort-orders="['ascending', 'descending', null]"
            >
              <template #default="{ row }">
                <el-tag size="small" :type="row.status === '成功' ? 'success' : row.status === '失败' ? 'danger' : 'info'">{{ row.status }}</el-tag>
              </template>
            </el-table-column>
            <el-table-column label="配置进行中" width="100" align="center">
              <template #default="{ row }">
                <el-tag v-if="row.configActive === true" size="small" type="success">进行中</el-tag>
                <el-tag v-else-if="row.configActive === false" size="small" type="info">未进行</el-tag>
                <span v-else style="color: var(--el-text-color-secondary);">—</span>
              </template>
            </el-table-column>
          </el-table>
          <div v-if="!actRows.length" class="fc-log-empty">{{ actState.activities.length ? '没有匹配的活动' : '暂无数据，等活动周期启动后点「刷新」' }}</div>
        </div>

        <!-- ============================== 活动 - 活动配置浏览 ============================== -->
        <div v-if="activeTab === 'activity' && activeSubTab === 'config'" class="fc-page">
          <div class="fc-plant-bar">
            <el-tag :type="acTotal ? 'success' : 'info'" size="small">共 {{ acTotal }} 条活动配置</el-tag>
            <el-select v-model="acSource" size="small" style="width: 100px" @change="acReload">
              <el-option label="全部" value="all" />
              <el-option label="农场" value="farm" />
              <el-option label="牧场" value="ranch" />
            </el-select>
            <el-checkbox v-model="acOnlyActive" size="small" @change="acReload">只看进行中</el-checkbox>
            <el-input
              v-model="acSearch"
              size="small"
              clearable
              placeholder="搜索ID/名称/任意字段"
              style="flex: 1; min-width: 140px; max-width: 240px;"
              @input="acOnSearch"
            />
            <el-button size="small" style="margin-left: 6px" @click="acToggleSort">
              {{ acSortLabel }} {{ acSortAsc ? '↑' : '↓' }}
            </el-button>
            <el-button size="small" :loading="acLoading" @click="acReload(true)">刷新</el-button>
          </div>
          <el-table :data="acRows" v-loading="acLoading" size="small" border style="width: 100%" max-height="500">
            <el-table-column prop="source" label="来源" width="70" align="center" />
            <el-table-column prop="name" label="活动名称" min-width="150" show-overflow-tooltip />
            <el-table-column prop="module" label="活动模块" min-width="170" show-overflow-tooltip />
            <el-table-column prop="playType" label="玩法" min-width="90" show-overflow-tooltip />
            <el-table-column prop="start_time" label="开始时间" width="150" show-overflow-tooltip />
            <el-table-column prop="expire_time" label="结束时间" width="150" show-overflow-tooltip />
            <el-table-column label="操作" width="60" fixed="right" align="center">
              <template #default="{ row }">
                <el-button link type="primary" size="small" @click="acOpenDetail(row)">详情</el-button>
              </template>
            </el-table-column>
          </el-table>
          <el-pagination
            v-model:current-page="acPage"
            v-model:page-size="acPageSize"
            :total="acTotal"
            :page-sizes="[20, 50, 100, 200]"
            layout="total, prev, pager, next"
            small
            style="margin-top: 6px; justify-content: center"
            @current-change="acLoad"
          />
          <el-drawer v-model="acDrawer" :title="acDetailTitle" direction="rtl" size="60%">
            <pre class="fc-log-line" style="max-height: none; white-space: pre-wrap; word-break: break-all;">{{ acDetailJson }}</pre>
          </el-drawer>
          <div v-if="!acRows.length && !acLoading" class="fc-log-empty">{{ acErr || '暂无数据，点「刷新」加载游戏活动配置' }}</div>
        </div>

      </div>
    </div>
  </div>
</template>

<script setup>import { inject, ref, computed, onMounted, onUnmounted, watch } from 'vue';



const shark = inject('shark');

// ===== 顶部导航栏配置（单版块插件：只保留「农•活动」版块） =====
const navList = [
  { key: 'activity', name: '农•活动', icon: '🎉' },
];

// ===== 左侧子导航配置 =====
const subTabsMap = {
  activity: [
    { key: 'status', name: '活动状态', icon: '🎉' },
    { key: 'config', name: '活动配置', icon: '🧭' },
  ],
};

const activeTab = ref('activity');
const activeSubTab = ref('status');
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

// ===== 版块联动：跟随规则页当前版块（规则页切换时写入 localStorage，面板打开/运行中自动跳转） =====
const UI_TAB_KEY = 'nchd_ui_tab';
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
  if (key === 'activity') { await loadActivity(); }
}

// ===== 活动状态（111个活动模块逐个执行结果） =====
const actState = ref({ running: false, lastTs: 0, total: 0, activities: [] });
const actLoading = ref(false);
const actTypeFilter = ref('all');
const actSearch = ref('');
// 状态排序优先级：数字越小越靠前（首次点「状态」表头即失败置顶，便于挑异常）
const ACT_STATUS_RANK = { '失败': 0, '成功': 1, '等待执行': 2, '未启用': 3, '活动未进行': 4, '未知状态': 5 };
const actStatusRank = (row) => ACT_STATUS_RANK[row.status] ?? 99;
const actRows = computed(() => {
  const kw = actSearch.value.trim().toLowerCase();
  return actState.value.activities.filter((a) => {
    if (actTypeFilter.value !== 'all' && a.type !== actTypeFilter.value) return false;
    if (kw && !String(a.name || '').toLowerCase().includes(kw)) return false;
    return true;
  });
});

async function loadActivity() {
  actLoading.value = true;
  try {
    const d = await safeInvoke('getActivityData');
    if (d) actState.value = d;
  } finally {
    actLoading.value = false;
  }
}

// ===== 活动配置浏览（数据源/查询模式） =====
const acRows = ref([]);
const acTotal = ref(0);
const acPage = ref(1);
const acPageSize = ref(50);
const acSearch = ref('');
const acSource = ref('all');
const acOnlyActive = ref(false);
const acSortField = ref('start_time');
const acSortAsc = ref(false);
const acLoading = ref(false);
const acErr = ref('');
const acLoaded = ref(false);
const acDrawer = ref(false);
const acDetailRow = ref(null);
const acSortLabel = computed(() => ({ start_time: '开始时间', expire_time: '结束时间', name: '活动名称' }[acSortField.value] || acSortField.value));
const acDetailTitle = computed(() => {
  if (!acDetailRow.value) return '记录详情';
  const r = acDetailRow.value;
  return String(r.name || r.abname || r.module || r.id || '记录') + ' - 详情';
});
const acDetailJson = computed(() => {
  try {
    return JSON.stringify(acDetailRow.value, null, 2);
  } catch (e) {
    return String(acDetailRow.value);
  }
});

let acSearchTimer = null;
function acOnSearch() {
  if (acSearchTimer) clearTimeout(acSearchTimer);
  acSearchTimer = setTimeout(() => { acPage.value = 1; acLoad(); }, 400);
}
function acReload(refresh) {
  acPage.value = 1;
  acLoad(refresh === true);
}
function acToggleSort() {
  // 开始时间 ↔ 结束时间 ↔ 活动名称 轮换排序字段
  const order = ['start_time', 'expire_time', 'name'];
  acSortField.value = order[(order.indexOf(acSortField.value) + 1) % order.length];
  acPage.value = 1;
  acLoad();
}
function acOpenDetail(row) {
  acDetailRow.value = row;
  acDrawer.value = true;
}
async function acLoad(refresh) {
  acLoading.value = true;
  acErr.value = '';
  try {
    const d = await safeInvoke('queryActivityConfig', {
      search: acSearch.value,
      source: acSource.value,
      onlyActive: acOnlyActive.value,
      page: acPage.value,
      pageSize: acPageSize.value,
      sortField: acSortField.value,
      sortAsc: acSortAsc.value,
      refresh: refresh === true,
    });
    if (d && d.isok) {
      acRows.value = d.rows;
      acTotal.value = d.total;
      acLoaded.value = true;
    } else {
      acErr.value = (d && d.msg) || '插件未运行，请先开启总开关';
    }
  } finally {
    acLoading.value = false;
  }
}
// 首次切到「活动配置」子页时惰性加载
watch(activeSubTab, (sub) => {
  if (sub === 'config' && !acLoaded.value && !acLoading.value) acLoad();
});

onMounted(async () => {
  // 单版块插件：只有一个页签，直接进入农•活动页（规则页联动键仍生效，用于回到同一页签）
  await switchTab('activity');
  window.addEventListener('storage', onStorageTab);
});
onUnmounted(() => { window.removeEventListener('storage', onStorageTab); });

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

/* ===== 计数行（等宽网格：所有标签同宽对齐，窄屏自动换行仍保持对齐） ===== */
.fc-stat-row { display: grid; grid-template-columns: repeat(auto-fill, minmax(110px, 1fr)); gap: 6px; }
/* 计数标签与表格表头同高（24px），上下间距与页面节奏一致 */
.fc-stat-row .el-tag { width: 100%; justify-content: center; box-sizing: border-box; margin-right: 0; height: 24px; padding: 0 8px; }
/* 表格行距微收，表头/单元格与计数行对齐 */
.fc-content .el-table--small .el-table__cell { padding: 5px 0; }



/* ===== 日志框 ===== */
.fc-log-box {
  max-height: 500px; overflow-y: auto; padding: 8px 12px;
  background: var(--el-fill-color-light); border-radius: 6px;
  border: 1px solid var(--el-border-color);
}
.fc-log-line { font-size: 12px; line-height: 1.8; color: var(--el-text-color-regular); font-family: Consolas, 'Courier New', monospace; }
.fc-log-empty { font-size: 13px; color: var(--el-text-color-secondary); padding: 20px; text-align: center; }

</style>


<!-- ===== 魔法池面板换肤：对齐农场合集 fc-* 设计语言（颜色/字体/线条，不动结构与功能） ===== -->
