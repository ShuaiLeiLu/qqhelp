<script setup>
import { inject, onMounted, ref } from 'vue';
import { ElMessage } from 'element-plus';

const shark = inject('shark');

const activeTab = ref('xuanyuan');
const loading = ref(false);
const tableData1 = ref([]);
const columnData1 = ref([]);
const tableData2 = ref([]);
const columnData2 = ref([]);
const plan = ref(null);
const lastRefresh = ref('');

const WEEK_DAY_NAMES = ['周四', '周五', '周六', '周日', '周一', '周二', '周三'];

const showErrorMessage = (msg) => {
  ElMessage.error({ message: msg || '操作失败', duration: 2000 });
};

async function refresh() {
  loading.value = true;
  try {
    const res = await shark.invoke('getShowData', { functionName: 'getPanelData' });
    if (res?.ecode !== 0) {
      showErrorMessage(res?.direction || '面板数据获取失败');
      return;
    }
    tableData1.value = res.tableData1 || [];
    columnData1.value = res.columnData1 || [];
    tableData2.value = res.tableData2 || [];
    columnData2.value = res.columnData2 || [];
    plan.value = res.plan || null;

    const now = new Date();
    lastRefresh.value = [
      String(now.getHours()).padStart(2, '0'),
      String(now.getMinutes()).padStart(2, '0'),
      String(now.getSeconds()).padStart(2, '0')
    ].join(':');
  } catch (e) {
    showErrorMessage('面板异常：' + e);
  } finally {
    loading.value = false;
  }
}

onMounted(refresh);
</script>

<template>
  <div>
    <!-- ============ 顶部切换 + 刷新 ============ -->
    <el-row style="margin-bottom: 12px;" :gutter="8">
      <el-col :xs="24" :sm="16">
        <el-radio-group v-model="activeTab" size="default">
          <el-radio-button label="xuanyuan">💎 玄元</el-radio-button>
          <el-radio-button label="seed">🌱 种子/果实</el-radio-button>
          <el-radio-button label="land">🏞️ 土地</el-radio-button>
        </el-radio-group>
      </el-col>
      <el-col :xs="24" :sm="8" style="text-align: right;">
        <span style="color: #909399; font-size: 12px; margin-right: 10px;">
          最近刷新：{{ lastRefresh || '-' }}
        </span>
        <el-button size="small" @click="refresh" :loading="loading">🔄 刷新</el-button>
      </el-col>
    </el-row>

    <!-- ============ 第一页：玄元 ============ -->
    <div v-if="activeTab === 'xuanyuan'">
      <!-- 玄元统计卡片 -->
      <el-card v-if="plan" header="📊 玄元统计" style="margin-bottom: 12px;">
        <el-row :gutter="10">
          <el-col :xs="12" :sm="8" :md="6">
            <div class="info-cell">
              <div class="info-label">上期排名</div>
              <div class="info-value">{{ plan.lastRank || '-' }}</div>
            </div>
          </el-col>
          <el-col :xs="12" :sm="8" :md="6">
            <div class="info-cell">
              <div class="info-label">本期排名</div>
              <div class="info-value">{{ plan.currentRank || '未上榜' }}</div>
            </div>
          </el-col>
          <el-col :xs="12" :sm="8" :md="6">
            <div class="info-cell">
              <div class="info-label">当日种植玄元数</div>
              <div class="info-value">
                {{ plan.dailyCommon ?? 0 }} / {{ plan.dailyCommonTarget ?? 0 }}
              </div>
            </div>
          </el-col>
          <el-col :xs="12" :sm="8" :md="6">
            <div class="info-cell">
              <div class="info-label">当日高级玄元数</div>
              <div class="info-value">
                {{ plan.dailyAdvanced ?? 0 }} / {{ plan.dailyAdvancedTarget ?? 0 }}
              </div>
            </div>
          </el-col>
          <el-col :xs="12" :sm="8" :md="6">
            <div class="info-cell">
              <div class="info-label">当日玄元积分</div>
              <div class="info-value">{{ plan.dailyScore ?? 0 }} 分</div>
            </div>
          </el-col>
          <el-col :xs="12" :sm="8" :md="6">
            <div class="info-cell">
              <div class="info-label">本周总积分</div>
              <div class="info-value">{{ plan.currentScore ?? 0 }} 分</div>
            </div>
          </el-col>
        </el-row>
      </el-card>

      <!-- 种植状态卡片 -->
      <el-card v-if="plan" header="⚙️ 种植状态">
        <el-row :gutter="10">
          <el-col :xs="12" :sm="8" :md="6">
            <div class="info-cell">
              <div class="info-label">种植模式</div>
              <div class="info-value">{{ plan.mode }}</div>
            </div>
          </el-col>
          <el-col :xs="12" :sm="8" :md="6">
            <div class="info-cell">
              <div class="info-label">当前期 / 周</div>
              <div class="info-value">
                第 {{ plan.period }} 期 · 第 {{ plan.weekInPeriod }} 周
                <span style="color:#909399;font-size:12px;">
                  （{{ WEEK_DAY_NAMES[plan.dayInWeek] || '未知' }}）
                </span>
              </div>
            </div>
          </el-col>
          <el-col :xs="12" :sm="8" :md="6">
            <div class="info-cell">
              <div class="info-label">神奇绿液</div>
              <div class="info-value">
                <span :style="{ color: plan.greenTea > 0 ? '#67c23a' : '#f56c6c' }">
                  {{ plan.greenTea }} 瓶
                </span>
              </div>
            </div>
          </el-col>
          <el-col :xs="12" :sm="8" :md="6">
            <div class="info-cell">
              <div class="info-label">普通玄元种子</div>
              <div class="info-value">{{ plan.commonStock }} 颗</div>
            </div>
          </el-col>
          <el-col :xs="12" :sm="8" :md="6">
            <div class="info-cell">
              <div class="info-label">高级玄元种子</div>
              <div class="info-value">{{ plan.advStock }} 颗</div>
            </div>
          </el-col>
          <el-col :xs="12" :sm="8" :md="6" v-if="plan.skipPeriod">
            <div class="info-cell">
              <el-tag type="warning" size="small">本期为跳过期</el-tag>
            </div>
          </el-col>
        </el-row>
      </el-card>
    </div>

    <!-- ============ 第二页：种子/果实 ============ -->
    <div v-else-if="activeTab === 'seed'">
      <el-card header="🌱 作物与种子">
        <el-table
          :data="tableData1"
          size="small"
          border
          style="width: 100%;"
          :empty-text="loading ? '加载中…' : '暂无数据'"
        >
          <el-table-column
            v-for="col in columnData1"
            :key="col.key"
            :prop="col.key"
            :label="col.name"
            :width="col.width || 'auto'"
            align="center"
            show-overflow-tooltip
          />
        </el-table>
      </el-card>
    </div>

    <!-- ============ 第三页：土地 ============ -->
    <div v-else-if="activeTab === 'land'">
      <el-card header="🏞️ 土地状态">
        <el-table
          :data="tableData2"
          size="small"
          border
          style="width: 100%;"
          :empty-text="loading ? '加载中…' : '暂无数据'"
        >
          <el-table-column
            v-for="col in columnData2"
            :key="col.key"
            :prop="col.key"
            :label="col.name"
            :width="col.width || 'auto'"
            align="center"
            show-overflow-tooltip
          />
        </el-table>
      </el-card>
    </div>
  </div>
</template>

<style scoped>
.info-cell {
  padding: 8px 10px;
  margin-bottom: 6px;
  border-left: 3px solid #409eff;
  background: #fafcff;
  border-radius: 3px;
}
.info-label {
  color: #909399;
  font-size: 12px;
  margin-bottom: 4px;
}
.info-value {
  color: #303133;
  font-size: 14px;
  font-weight: 600;
  word-break: break-all;
}
</style>