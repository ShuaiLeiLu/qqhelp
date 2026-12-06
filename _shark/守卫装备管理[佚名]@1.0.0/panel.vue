<script setup>
import { ref, computed, inject, onMounted } from 'vue';
import { ElMessage, ElMessageBox } from 'element-plus';

const shark = inject('shark');

const SLOT_NAMES = { 1: '武器', 2: '护甲', 3: '戒指', 4: '饰品' };
const QUALITY_NAMES = { 1: '普通', 2: '精良', 3: '史诗' };
const QUALITY_TAG = { 1: 'info', 2: 'primary', 3: 'danger' };
const QUALITY_ORDER = { 3: 0, 2: 1, 1: 2 };

const data = ref({
    status: 'idle',
    safeMode: false,
    heroCount: 0,
    equipCount: 0,
    wornGroups: [],
    freeEquips: [],
    freeCount: 0,
});

const searchHero = ref('');
const filterType = ref(0);
const filterQuality = ref(0);
const sortBy = ref('quality');

const statusText = s => ({ idle: '待命', operating: '操作中', done: '完成', error: '出错' }[s] || s);
const tagType = s => ({ idle: 'info', operating: 'warning', done: 'success', error: 'danger' }[s] || 'info');

// ==================== 数据加工 ====================

const heroRows = computed(() => {
    const kw = searchHero.value.trim().toLowerCase();
    return (data.value.wornGroups || [])
        .map(g => {
            const total = g.equips || [];
            let list = total.filter(e =>
                (!filterType.value || e.type === filterType.value) &&
                (!filterQuality.value || e.quality === filterQuality.value)
            );
            list = [...list].sort((a, b) => {
                if (sortBy.value === 'quality') {
                    if (a.quality !== b.quality) return QUALITY_ORDER[a.quality] - QUALITY_ORDER[b.quality];
                    if (a.star !== b.star) return b.star - a.star;
                    return b.lv - a.lv;
                }
                if (sortBy.value === 'star') {
                    if (a.star !== b.star) return b.star - a.star;
                    if (a.quality !== b.quality) return QUALITY_ORDER[a.quality] - QUALITY_ORDER[b.quality];
                    return b.lv - a.lv;
                }
                return b.lv - a.lv;
            });
            const name = (g.name || `守卫${g.heroIndex}`).toLowerCase();
            return {
                heroIndex: g.heroIndex,
                name: g.name || `守卫${g.heroIndex}`,
                heroId: g.heroId,
                level: g.level,
                count: total.length,
                visible: !kw || name.includes(kw) || String(g.heroIndex).includes(kw),
                list,
            };
        })
        .filter(r => r.visible);
});

const totalWorn = computed(() =>
    (data.value.wornGroups || []).reduce((sum, g) => sum + (g.count || 0), 0)
);

const freeRows = computed(() => {
    let list = (data.value.freeEquips || []).filter(e =>
        (!filterType.value || e.type === filterType.value) &&
        (!filterQuality.value || e.quality === filterQuality.value)
    );
    list = [...list].sort((a, b) => {
        if (a.quality !== b.quality) return QUALITY_ORDER[a.quality] - QUALITY_ORDER[b.quality];
        if (a.star !== b.star) return b.star - a.star;
        return b.lv - a.lv;
    });
    return list;
});

// ==================== 交互（✅ 无定时轮询, 仅按需刷新） ====================

// 静默拉取快照（只读, 不触发服务器请求）
const refresh = async () => {
    try {
        const d = await shark.invoke('getHeroEquipShowData');
        if (d) data.value = d;
    } catch (e) { /* 静默 */ }
};

// 手动同步（触发服务器请求 + 输出报告）
const onSync = async () => {
    try {
        const err = await shark.invoke('onManualSync');
        if (err) ElMessage.error({ message: err, duration: 2500 });
        else ElMessage.success({ message: '装备数据已同步', duration: 1500 });
        refresh();
    } catch (e) {
        ElMessage.error({ message: '插件未运行或请求失败', duration: 2000 });
    }
};

const onUnequipOne = async (equipIndex, heroIndex, name) => {
    try {
        await ElMessageBox.confirm(
            `确认卸下【${name}】(idx:${equipIndex}) ？`, '卸下装备',
            { type: 'warning', confirmButtonText: '卸下', cancelButtonText: '取消' }
        );
    } catch (e) { return; }
    try {
        const err = await shark.invoke('onUnequipOne', { equipIndex, heroIndex });
        if (err) ElMessage.error({ message: err, duration: 2500 });
        else ElMessage.success({ message: `✅ 已卸下 ${name}`, duration: 1500 });
        refresh();
    } catch (e) {
        ElMessage.error({ message: '操作失败: ' + String(e), duration: 2500 });
    }
};

const onUnequipAll = async (row) => {
    try {
        await ElMessageBox.confirm(
            `确认卸下守卫【${row.name}】的全部 ${row.count} 件装备？`, '一键卸下',
            { type: 'warning', confirmButtonText: '全部卸下', cancelButtonText: '取消' }
        );
    } catch (e) { return; }
    try {
        const err = await shark.invoke('onUnequipHero', { heroIndex: row.heroIndex });
        if (err) ElMessage.error({ message: err, duration: 2500 });
        else ElMessage.success({ message: `✅ 守卫【${row.name}】装备已全部卸下`, duration: 1500 });
        refresh();
    } catch (e) {
        ElMessage.error({ message: '操作失败: ' + String(e), duration: 2500 });
    }
};

const onUnequipEvery = async () => {
    try {
        await ElMessageBox.confirm(
            `确认卸下【所有守卫】的全部 ${totalWorn.value} 件装备？此操作不可撤销！`,
            '一键卸下所有装备',
            { type: 'error', confirmButtonText: '全部卸下', cancelButtonText: '取消' }
        );
    } catch (e) { return; }
    try {
        const err = await shark.invoke('onUnequipAll');
        if (err) ElMessage.error({ message: err, duration: 2500 });
        else ElMessage.success({ message: `✅ 所有装备已卸下`, duration: 1500 });
        refresh();
    } catch (e) {
        ElMessage.error({ message: '操作失败: ' + String(e), duration: 2500 });
    }
};

const onEquipOne = async (eq) => {
    let heroIndex;
    try {
        const { value } = await ElMessageBox.prompt(
            `将【${eq.name}】穿戴到哪个守卫？(输入守卫编号 #heroIndex)`, '穿戴装备',
            { confirmButtonText: '穿戴', cancelButtonText: '取消',
              inputPattern: /^\d+$/, inputErrorMessage: '请输入数字编号' }
        );
        heroIndex = Number(value);
    } catch (err) { return; }
    try {
        const err = await shark.invoke('onEquipOne', { equipIndex: eq.equipIndex, heroIndex });
        if (err) ElMessage.error({ message: err, duration: 2500 });
        else ElMessage.success({ message: `✅ 已穿戴到守卫#${heroIndex}`, duration: 1500 });
        refresh();
    } catch (err) {
        ElMessage.error({ message: '操作失败: ' + String(err), duration: 2500 });
    }
};

// ✅ 仅挂载时拉取一次本地快照, 之后完全静默
onMounted(refresh);
</script>

<template>
  <el-row :gutter="12">
    <el-col :span="24">
      <el-card shadow="never">
        <template #header>
          <div style="display:flex;justify-content:space-between;align-items:center;">
            <span style="font-weight:bold;">
              守卫装备管理面板
              <el-tag v-if="data.safeMode" type="warning" size="small" style="margin-left:8px;">🔒安全模式</el-tag>
            </span>
            <el-tag :type="tagType(data.status)" size="small">{{ statusText(data.status) }}</el-tag>
          </div>
        </template>

        <!-- 概览 + 操作 -->
        <el-descriptions :column="5" border size="small">
          <el-descriptions-item label="守卫数">
            <el-tag type="warning" size="large">{{ data.heroCount }}</el-tag>
          </el-descriptions-item>
          <el-descriptions-item label="装备总数">
            <el-tag type="warning" size="large">{{ data.equipCount }}</el-tag>
          </el-descriptions-item>
          <el-descriptions-item label="未穿戴">
            <el-tag type="info" size="large">{{ data.freeCount }}</el-tag>
          </el-descriptions-item>
          <el-descriptions-item label="操作">
            <el-button type="primary" size="small" :disabled="data.status === 'operating'"
              @click="onSync">同步数据</el-button>
          </el-descriptions-item>
          <el-descriptions-item label="危险操作">
            <el-button type="danger" size="small"
              :disabled="data.status === 'operating' || totalWorn === 0"
              @click="onUnequipEvery">一键卸下所有装备({{ totalWorn }})</el-button>
          </el-descriptions-item>
        </el-descriptions>

        <!-- 筛选/搜索栏 -->
        <div style="display:flex;gap:10px;align-items:center;margin-top:10px;flex-wrap:wrap;">
          <el-input v-model="searchHero" placeholder="搜索守卫名称/编号" size="small"
            style="width:180px;" clearable />
          <el-select v-model="filterType" size="small" style="width:110px;">
            <el-option :value="0" label="全部部位" />
            <el-option v-for="(n, t) in SLOT_NAMES" :key="t" :value="Number(t)" :label="n" />
          </el-select>
          <el-select v-model="filterQuality" size="small" style="width:110px;">
            <el-option :value="0" label="全部品质" />
            <el-option v-for="(n, q) in QUALITY_NAMES" :key="q" :value="Number(q)" :label="n" />
          </el-select>
          <el-select v-model="sortBy" size="small" style="width:160px;">
            <el-option value="quality" label="排序: 品质>星级>等级" />
            <el-option value="star" label="排序: 星级>品质>等级" />
            <el-option value="lv" label="排序: 等级优先" />
          </el-select>
        </div>

        <!-- 守卫分组卡片 -->
        <div v-if="heroRows.length" style="margin-top:10px;">
          <el-card v-for="row in heroRows" :key="row.heroIndex" shadow="never"
            style="margin-bottom:8px;">
            <template #header>
              <div style="display:flex;justify-content:space-between;align-items:center;">
                <span>
                  <el-tag type="primary" size="small" style="margin-right:6px;">#{{ row.heroIndex }}</el-tag>
                  <b>{{ row.name }}</b>
                  <el-tag v-if="row.level" type="info" size="small" style="margin-left:6px;">Lv.{{ row.level }}</el-tag>
                  <el-tag size="small" style="margin-left:6px;">穿戴 {{ row.count }} 件</el-tag>
                </span>
                <el-button type="danger" size="small" plain
                  :disabled="data.status === 'operating' || !row.count"
                  @click="onUnequipAll(row)">一键卸下</el-button>
              </div>
            </template>

            <el-table v-if="row.list.length" :data="row.list" size="small" border>
              <el-table-column prop="equipIndex" label="idx" width="70" align="center" />
              <el-table-column prop="name" label="名称" min-width="140" />
              <el-table-column label="品质" width="80" align="center">
                <template #default="{ row: eq }">
                  <el-tag size="small" :type="QUALITY_TAG[eq.quality] || 'info'">
                    {{ QUALITY_NAMES[eq.quality] || `品质${eq.quality}` }}
                  </el-tag>
                </template>
              </el-table-column>
              <el-table-column label="部位" width="70" align="center">
                <template #default="{ row: eq }">{{ SLOT_NAMES[eq.type] || `部位${eq.type}` }}</template>
              </el-table-column>
              <el-table-column label="星级" width="80" align="center">
                <template #default="{ row: eq }">{{ eq.star }}/{{ eq.maxStar }}</template>
              </el-table-column>
              <el-table-column prop="lv" label="等级" width="60" align="center" />
              <el-table-column prop="juling" label="聚灵" width="60" align="center" />
              <el-table-column label="宝石" width="70" align="center">
                <template #default="{ row: eq }">
                  {{ (eq.gems || []).filter(g => g > 0).length }}/3
                </template>
              </el-table-column>
              <el-table-column label="操作" width="90" align="center">
                <template #default="{ row: eq }">
                  <el-button type="danger" size="small" plain
                    :disabled="data.status === 'operating'"
                    @click="onUnequipOne(eq.equipIndex, row.heroIndex, eq.name)">卸下</el-button>
                </template>
              </el-table-column>
            </el-table>
            <el-empty v-else description="该守卫无符合条件的装备" :image-size="50" />
          </el-card>
        </div>
        <el-empty v-else description="暂无数据——点击同步数据" :image-size="70" />

        <!-- 未穿戴装备 -->
        <el-divider content-position="left">未穿戴装备 ({{ freeRows.length }})</el-divider>
        <el-table v-if="freeRows.length" :data="freeRows" size="small" border max-height="300">
          <el-table-column prop="equipIndex" label="idx" width="70" align="center" />
          <el-table-column prop="name" label="名称" min-width="140" />
          <el-table-column label="品质" width="80" align="center">
            <template #default="{ row: eq }">
              <el-tag size="small" :type="QUALITY_TAG[eq.quality] || 'info'">
                {{ QUALITY_NAMES[eq.quality] || `品质${eq.quality}` }}
              </el-tag>
            </template>
          </el-table-column>
          <el-table-column label="部位" width="70" align="center">
            <template #default="{ row: eq }">{{ SLOT_NAMES[eq.type] || `部位${eq.type}` }}</template>
          </el-table-column>
          <el-table-column label="星级" width="80" align="center">
            <template #default="{ row: eq }">{{ eq.star }}/{{ eq.maxStar }}</template>
          </el-table-column>
          <el-table-column prop="lv" label="等级" width="60" align="center" />
          <el-table-column prop="juling" label="聚灵" width="60" align="center" />
          <el-table-column label="操作" width="90" align="center">
            <template #default="{ row: eq }">
              <el-button type="primary" size="small" plain
                :disabled="data.status === 'operating'"
                @click="onEquipOne(eq)">穿戴</el-button>
            </template>
          </el-table-column>
        </el-table>
        <el-empty v-else description="无未穿戴装备" :image-size="50" />
      </el-card>
    </el-col>
  </el-row>
</template>