<script setup>
import { ref, inject, onMounted, onBeforeUnmount } from 'vue';
import { ElMessage } from 'element-plus';

const shark = inject('shark');

const SLOT_ORDER = [0, 1, 2, 3, 4, 5, 6, 7];
const SLOT_NAMES = ['矿工帽', '矿工服', '矿工包', '矿工靴', '矿工搞', '矿工披风', '矿工水壶', '矿工手套'];

const data = ref({
    status: 'idle',
    equipCount: 0,
    setCount: 0,
    plans: [],
    equipList: []
});

const setCountInput = ref(0);   // 套数输入框（0=不限）

let timer = null;
let alive = false;

const statusText = (s) => ({ idle: '空闲', operating: '操作中', done: '完成', error: '出错' }[s] || s);
const tagType = (s) => ({ idle: 'info', operating: 'warning', done: 'success', error: 'danger' }[s] || 'info');

// 品质（五档）: 2=优质 3=精良 4=史诗 5=传说 6=神话
const qualityTag = (q) => ({ 2: 'info', 3: 'primary', 4: 'success', 5: 'warning', 6: 'danger' }[q] || 'info');
const qualityText = (q) => ({ 2: '优质', 3: '精良', 4: '史诗', 5: '传说', 6: '神话' }[q] || `品质${q}`);

// ★套装编号串：每套固定8位idx，空位输出-1；套内逗号分隔，多套分号分隔
const planIds = (plans) => plans
    .map(p => SLOT_ORDER.map(s => p.parts[s] ? p.parts[s].idx : -1).join(','))
    .join(';');

// ★一键复制（兼容非安全上下文降级方案）
const copyIds = async () => {
    const text = planIds(data.value.plans);
    if (!text || text.startsWith('-1,-1,-1,-1,-1,-1,-1,-1')) {
        ElMessage.warning({ message: '暂无方案可复制', duration: 1500 });
        return;
    }
    try {
        if (navigator.clipboard && window.isSecureContext) {
            await navigator.clipboard.writeText(text);
        } else {
            const ta = document.createElement('textarea');
            ta.value = text;
            ta.style.position = 'fixed';
            ta.style.opacity = '0';
            document.body.appendChild(ta);
            ta.select();
            document.execCommand('copy');
            document.body.removeChild(ta);
        }
        ElMessage.success({ message: '✅ 套装编号串已复制', duration: 1500 });
    } catch (e) {
        ElMessage.error({ message: '复制失败，请手动选择复制', duration: 2000 });
    }
};

const refresh = async () => {
    try {
        const d = await shark.invoke('getEquipShowData');
        if (d) {
            data.value = d;
            setCountInput.value = Number(d.setCount) || 0;
            alive = true;
        }
    } catch (e) {
        alive = false;
    }
};

// 提交套数设置（0=不限）
const applySetCount = async () => {
    try {
        const err = await shark.invoke('onSetCount', { count: setCountInput.value });
        if (err) {
            ElMessage.error({ message: err, duration: 2500 });
        } else {
            ElMessage.success({
                message: `套数已设为 ${setCountInput.value === 0 ? '不限' : setCountInput.value}`,
                duration: 1500
            });
        }
        refresh();
    } catch (e) {
        ElMessage.error({ message: '插件未运行或请求失败', duration: 2000 });
        alive = false;
    }
};

const onSync = async () => {
    try {
        const err = await shark.invoke('onManualSync');
        if (err) ElMessage.error({ message: err, duration: 2500 });
        else ElMessage.success({ message: '装备数据已同步并重新组套', duration: 1500 });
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
            <span style="font-weight:bold;">矿工装备组套面板</span>
            <el-tag :type="tagType(data.status)" size="small">{{ statusText(data.status) }}</el-tag>
          </div>
        </template>

        <el-descriptions :column="3" border size="small">
          <el-descriptions-item label="装备总数">
            <el-tag type="warning" size="large">{{ data.equipCount }}</el-tag>
          </el-descriptions-item>
          <el-descriptions-item label="套数">
            <div style="display:flex;align-items:center;gap:6px;">
              <el-input-number
                v-model="setCountInput"
                :min="0"
                :max="999"
                size="small"
                style="width: 110px;"
                @change="applySetCount"
              />
              <el-tag type="info" size="small">{{ setCountInput === 0 ? '不限' : `固定${setCountInput}套` }}</el-tag>
            </div>
          </el-descriptions-item>
          <el-descriptions-item label="操作">
            <el-button type="primary" size="small" @click="onSync"
              :disabled="data.status === 'operating'">同步组套</el-button>
            <el-button type="success" size="small" @click="copyIds"
              :disabled="!data.plans.length">📋 一键复制</el-button>
          </el-descriptions-item>
        </el-descriptions>

        <!-- 套装编号串 -->
        <el-alert
          :title="planIds(data.plans) || '暂无方案——点击同步组套'"
          type="info"
          :closable="false"
          style="margin-top:10px;word-break:break-all;"
        />

        <!-- 套装方案表 -->
        <el-table v-if="data.plans.length" :data="data.plans" size="small" border style="margin-top:10px;">
          <el-table-column prop="setNo" label="套号" width="70" align="center">
            <template #default="{ row }">第{{ row.setNo }}套</template>
          </el-table-column>
          <el-table-column v-for="(slot, i) in SLOT_ORDER" :key="slot" :label="SLOT_NAMES[i]" min-width="170">
            <template #default="{ row }">
              <span v-if="row.parts[slot]">
                {{ row.parts[slot].idx }}|{{ row.parts[slot].name }}|{{ row.parts[slot].jiejinglv }}阶{{ row.parts[slot].star }}星|+{{ row.parts[slot].lv }}
              </span>
              <span v-else style="color:#c0c4cc;">-1（空）</span>
            </template>
          </el-table-column>
          <el-table-column label="完整" width="70" align="center">
            <template #default="{ row }">
              <el-tag :type="row.complete ? 'success' : 'danger'" size="small">
                {{ row.complete ? '完整' : '缺件' }}
              </el-tag>
            </template>
          </el-table-column>
        </el-table>
        <el-empty v-else description="暂无套装方案——点击同步组套" :image-size="70" />

        <!-- 全部装备列表 -->
        <el-table v-if="data.equipList.length" :data="data.equipList" size="small" border
          style="margin-top:10px;" max-height="360">
          <el-table-column prop="idx" label="实例idx" width="85" align="center" />
          <el-table-column prop="id" label="编号" width="70" align="center" />
          <el-table-column prop="name" label="名称" min-width="130" />
          <el-table-column label="品质" width="70" align="center">
            <template #default="{ row }">
              <el-tag size="small" :type="qualityTag(row.quality)">{{ qualityText(row.quality) }}</el-tag>
            </template>
          </el-table-column>
          <el-table-column prop="jiejinglv" label="阶段" width="60" align="center" />
          <el-table-column prop="star" label="星级" width="60" align="center" />
          <el-table-column prop="lv" label="等级" width="60" align="center" />
          <el-table-column prop="inSet" label="入套" width="80" align="center">
            <template #default="{ row }">
              <el-tag v-if="row.inSet" type="success" size="small">{{ row.inSet }}</el-tag>
              <el-tag v-else type="info" size="small">未入套</el-tag>
            </template>
          </el-table-column>
        </el-table>
      </el-card>
    </el-col>
  </el-row>
</template>