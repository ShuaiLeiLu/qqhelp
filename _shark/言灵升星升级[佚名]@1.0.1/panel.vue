<script setup>
import { ref, inject, onMounted, onBeforeUnmount } from 'vue';
import { ElMessage } from 'element-plus';

const shark = inject('shark');

const data = ref({
    status: 'idle',
    yanlings: [],
    pillNum: 0,
    pieces: {},
    lastResult: '',
    logs: []
});

let timer = null;
let alive = false;

const MAX_STAR = 16, MAX_LEVEL = 50;
const LEVEL_COST = { 1:50,2:55,3:60,4:65,5:70,6:75,7:80,8:85,9:90,10:95,11:100,12:105,13:110,14:115,15:120,16:125,17:130,18:135,19:140,20:145,21:155,22:165,23:175,24:185,25:195,26:205,27:215,28:225,29:235,30:245,31:255,32:265,33:275,34:285,35:295,36:305,37:315,38:325,39:335,40:345,41:365,42:385,43:405,44:425,45:445,46:465,47:485,48:505,49:525 };
const STAR_COST = { 0:20,1:20,2:20,3:40,4:40,5:40,6:40,7:80,8:60,9:60,10:60,11:120,12:100,13:100,14:100,15:200 };
const pieceId = id => 11200 + id;

const statusText = (s) => ({ idle:'空闲', querying:'查询中', operating:'操作中', done:'完成', error:'出错' }[s] || s);
const tagType = (s) => ({ idle:'info', querying:'warning', operating:'warning', done:'success', error:'danger' }[s] || 'info');
const levelCost = (lv) => LEVEL_COST[lv] || 0;
const starCost = (s) => STAR_COST[s] || 0;
const canLevel = (y) => y.level < MAX_LEVEL && data.value.pillNum >= levelCost(y.level);
const canStar = (y) => y.star < MAX_STAR && (data.value.pieces[y.id] || 0) >= starCost(y.star);

const starTip = (star) => {
    if (star === 7) return '7→8为突破节点, 进阶成长期';
    if (star === 11) return '11→12为突破节点, 进阶完全体';
    if (star === 15) return '15→16为突破节点';
    return '';
};

// 空状态提示文案
const emptyText = () => {
    if (data.value.status === 'querying') return '正在查询言灵数据...';
    if (data.value.status === 'error') return '查询出错, 请检查插件日志';
    return '暂无言灵数据——插件完成首轮查询后自动显示';
};

const refresh = async () => {
    try {
        const d = await shark.invoke('getYanlingShowData');
        if (d) { data.value = d; alive = true; }
    } catch (e) {
        alive = false;
    }
};

const onManualLevelUp = async (id) => {
    try {
        const err = await shark.invoke('onManualLevelUp', { yanlingId: id });
        if (err) ElMessage.error({ message: err, duration: 2500 });
        else ElMessage.success({ message: `言灵${id} 资质升级已执行`, duration: 1500 });
        refresh();
    } catch (e) {
        ElMessage.error({ message: '插件未运行或请求失败', duration: 2000 });
        alive = false;
    }
};

const onManualStarUp = async (id) => {
    try {
        const err = await shark.invoke('onManualStarUp', { yanlingId: id });
        if (err) ElMessage.error({ message: err, duration: 2500 });
        else ElMessage.success({ message: `言灵${id} 升星已执行`, duration: 1500 });
        refresh();
    } catch (e) {
        ElMessage.error({ message: '插件未运行或请求失败', duration: 2000 });
        alive = false;
    }
};

onMounted(() => {
    refresh();
    timer = setInterval(() => { if (alive) refresh(); }, 5000);
});
onBeforeUnmount(() => { if (timer) clearInterval(timer); });
</script>

<template>
  <el-row :gutter="12">
    <el-col :span="24">
      <el-card shadow="never">
        <template #header>
          <div style="display:flex;justify-content:space-between;align-items:center;">
            <span style="font-weight:bold;">言灵培养面板</span>
            <el-tag :type="tagType(data.status)" size="small">{{ statusText(data.status) }}</el-tag>
          </div>
        </template>

        <!-- 状态提示条: 查询中/出错时显示 -->
        <el-alert
          v-if="data.status === 'querying'"
          title="正在查询言灵数据..."
          type="warning"
          :closable="false"
          show-icon
          style="margin-bottom:10px;"
        />
        <el-alert
          v-else-if="data.status === 'error'"
          title="查询出错, 请查看插件运行日志"
          type="error"
          :closable="false"
          show-icon
          style="margin-bottom:10px;"
        />

        <el-descriptions :column="3" border size="small">
          <el-descriptions-item label="资质丹">
            <el-tag type="primary" effect="plain">{{ data.pillNum }}</el-tag>
          </el-descriptions-item>
          <el-descriptions-item label="言灵数量">
            <el-tag effect="plain">{{ data.yanlings.length }} 只</el-tag>
          </el-descriptions-item>
          <el-descriptions-item label="最近操作">
            <span style="white-space:pre-wrap;word-break:break-all;font-size:12px;">
              {{ data.lastResult || '-' }}
            </span>
          </el-descriptions-item>
        </el-descriptions>

        <!-- 言灵表格 -->
        <el-table v-if="data.yanlings.length" :data="data.yanlings" size="small" border style="margin-top:10px;">
          <el-table-column prop="id" label="言灵id" width="80" align="center" />
          <el-table-column label="资质" width="80" align="center">
            <template #default="{ row }">
              <el-tag size="small" effect="plain">lv{{ row.level }}</el-tag>
            </template>
          </el-table-column>
          <el-table-column label="星级" width="70" align="center">
                <template #default="{ row }">{{ row.star }}星</template>
          </el-table-column>
          <el-table-column label="碎片" width="80" align="center">
            <template #default="{ row }">
              {{ data.pieces[row.id] || 0 }}
            </template>
          </el-table-column>
          <el-table-column label="资质升级">
            <template #default="{ row }">
              <el-button
                size="small" type="primary"
                :disabled="row.level >= MAX_LEVEL || data.pillNum < levelCost(row.level) || data.status === 'operating'"
                @click="onManualLevelUp(row.id)"
              >
                {{ row.level >= MAX_LEVEL ? '已满级' : `升到lv${row.level + 1} (资质丹x${levelCost(row.level)})` }}
              </el-button>
            </template>
          </el-table-column>
          <el-table-column label="蕴灵升星">
            <template #default="{ row }">
              <el-tooltip :content="starTip(row.star)" :disabled="!starTip(row.star)" placement="top">
                <el-button
                  size="small" type="success"
                  :disabled="row.star >= MAX_STAR || (data.pieces[row.id] || 0) < starCost(row.star) || data.status === 'operating'"
                  @click="onManualStarUp(row.id)"
                >
                  {{ row.star >= MAX_STAR ? '已满星' : `升到${row.star + 1}星 (碎片x${starCost(row.star)})` }}
                </el-button>
              </el-tooltip>
            </template>
          </el-table-column>
        </el-table>

        <!-- 空状态(Element Plus) -->
        <el-empty
          v-else
          :description="emptyText()"
          :image-size="80"
          style="margin-top:10px;"
        >
          <el-button type="primary" size="small" @click="refresh" :loading="data.status === 'querying'">
            立即刷新
          </el-button>
        </el-empty>

        <!-- 最近操作结果 -->
        <el-alert
          v-if="data.lastResult"
          :title="data.lastResult"
          :type="data.lastResult.includes('✅') ? 'success' : 'info'"
          :closable="false"
          show-icon
          style="margin-top:10px;"
        />

        <div style="margin-top:10px;">
          <el-button type="primary" size="small" @click="refresh"
            :loading="data.status === 'querying' || data.status === 'operating'">
            刷新数据
          </el-button>
        </div>
      </el-card>
    </el-col>

    <el-col :span="24" style="margin-top:12px;">
      <el-card shadow="never">
        <template #header><span style="font-weight:bold;">运行日志</span></template>
        <el-empty v-if="!data.logs.length" description="暂无日志" :image-size="60" />
        <div v-else style="max-height:300px;overflow-y:auto;">
          <div v-for="(log,i) in data.logs" :key="i"
            style="font-size:12px;line-height:1.8;color:#606266;border-bottom:1px solid #f0f0f0;">
            {{ log }}
          </div>
        </div>
      </el-card>
    </el-col>
  </el-row>
</template>