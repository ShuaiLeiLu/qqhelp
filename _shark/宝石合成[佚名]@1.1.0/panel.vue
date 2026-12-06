<script setup>
import { ref, computed, inject, onMounted, onBeforeUnmount } from 'vue';
import { ElMessage } from 'element-plus';

const shark = inject('shark');

// 常量兜底值: 仅在后台首轮数据到达前短暂使用, 到达后由下发的 config 覆盖
const FALLBACK = {
    gemTypes: ['红玛瑙', '绿翡翠', '蓝水晶', '虎眼石'],
    gemIdMap: {
        '红玛瑙': { 1: 2786, 2: 2787, 3: 2788, 4: 2789, 5: 2790, 6: 2791, 7: 2792, 8: 2821, 9: 2822 },
        '绿翡翠': { 1: 2793, 2: 2794, 3: 2795, 4: 2796, 5: 2797, 6: 2798, 7: 2799, 8: 2825, 9: 2826 },
        '蓝水晶': { 1: 2800, 2: 2801, 3: 2802, 4: 2803, 5: 2804, 6: 2805, 7: 2806, 8: 2823, 9: 2824 },
        '虎眼石': { 1: 2807, 2: 2808, 3: 2809, 4: 2810, 5: 2811, 6: 2812, 7: 2813, 8: 2827, 9: 2828 }
    },
    synthCost: 3,
    maxLv: 9
};

const data = ref({
    status: 'idle',
    running: {},
    bag: {},
    panelTargets: {},
    embedConfig: null,
    equipGems: {},
    totalSynth: 0,
    roundSynth: 0,
    lastSync: 0,
    config: null
});

let timer = null;
let alive = false;

const cfg = computed(() => data.value.config || FALLBACK);
const GEM_TYPES = computed(() => cfg.value.gemTypes || []);
const GEM_ID_MAP = computed(() => cfg.value.gemIdMap || {});
const SYNTH_COST = computed(() => cfg.value.synthCost || 3);
const MAX_LV = computed(() => cfg.value.maxLv || 9);

const statusText = (s) => ({ idle: '空闲', running: '合成中', done: '完成', error: '出错' }[s] || s);
const tagType = (s) => ({ idle: 'info', running: 'warning', done: 'success', error: 'danger' }[s] || 'info');

const bagNum = (id) => data.value.bag[id] || 0;

// 背包各类型宝石总数
const typeTotals = computed(() =>
    GEM_TYPES.value.map(t => {
        let total = 0;
        for (let lv = 1; lv <= MAX_LV.value; lv++) {
            total += bagNum((GEM_ID_MAP.value[t] || {})[lv]);
        }
        return { type: t, total };
    })
);

// 背包宝石总数
const bagTotal = computed(() =>
    typeTotals.value.reduce((sum, x) => sum + x.total, 0)
);

// 装备上宝石总数(所有已快照守卫之和)
const equipGemTotal = computed(() => {
    const eg = data.value.equipGems || {};
    return Object.values(eg).reduce((s, n) => s + (Number(n) || 0), 0);
});

// 各守卫装备宝石明细(展示用)
const equipGemList = computed(() => {
    const eg = data.value.equipGems || {};
    return Object.entries(eg).map(([hero, num]) => ({ hero, num }));
});

// 每个等级的宝石数量: 等级行(1-9全部显示) × 类型列
const levelRows = computed(() => {
    const rows = [];
    for (let lv = 1; lv <= MAX_LV.value; lv++) {
        const cells = GEM_TYPES.value.map(t => {
            const id = (GEM_ID_MAP.value[t] || {})[lv];
            const num = bagNum(id);
            return { type: t, id, num, canSynth: num >= SYNTH_COST.value };
        });
        const total = cells.reduce((s, c) => s + c.num, 0);
        rows.push({ level: lv, cells, total });
    }
    return rows;
});

// 各类型可合成次数 + 运行状态
const stats = computed(() =>
    GEM_TYPES.value.map(t => {
        let times = 0;
        for (let lv = 1; lv < MAX_LV.value; lv++) {
            times += Math.floor(bagNum((GEM_ID_MAP.value[t] || {})[lv]) / SYNTH_COST.value);
        }
        return { type: t, times, running: !!data.value.running[t] };
    })
);

// 面板自动合成的目标等级(面板独立设置)
const autoTargets = ref({});
const targetOf = (type) => autoTargets.value[type] ?? data.value.panelTargets?.[type] ?? (MAX_LV.value - 1);
const setTarget = (type, lv) => { autoTargets.value[type] = lv; };

const refresh = async () => {
    try {
        let d = await shark.invoke('getGemData');
        if (typeof d === 'string') {
            try { d = JSON.parse(d); } catch { return; }
        }
        if (d) {
            data.value = d;
            alive = true;
        }
    } catch (e) {
        alive = false;
    }
};

// 手动同步
const onSync = async () => {
    try {
        const err = await shark.invoke('onManualSync');
        if (err) ElMessage.error({ message: err, duration: 2500 });
        else ElMessage.success({ message: '背包数据已同步', duration: 1500 });
        refresh();
    } catch (e) {
        ElMessage.error({ message: '插件未运行或请求失败', duration: 2000 });
        alive = false;
    }
};

// 手动合成 / 一键合成(防连点)
const synthesizing = ref(new Set());
const onSynth = async (cell, batch = false) => {
    const key = `${cell.id}:${batch ? 'b' : 's'}`;
    if (synthesizing.value.has(key)) return;
    synthesizing.value.add(key);
    try {
        const err = await shark.invoke(batch ? 'onBatchSynth' : 'onManualSynth', { id: cell.id });
        if (err) ElMessage.error({ message: err, duration: 2500 });
        else ElMessage.success({ message: '合成已执行', duration: 1500 });
        refresh();
    } catch (e) {
        ElMessage.error({ message: '插件未运行或请求失败', duration: 2000 });
        alive = false;
    } finally {
        synthesizing.value.delete(key);
    }
};

// 自动合成 启动/停止
const onAutoSynth = async (type) => {
    try {
        const err = await shark.invoke('onAutoSynth', { type, targetLv: targetOf(type) });
        if (err) ElMessage.error({ message: err, duration: 2500 });
        else ElMessage.success({ message: `${type} 自动合成已启动(目标${targetOf(type)}级)`, duration: 1500 });
        refresh();
    } catch (e) {
        ElMessage.error({ message: '插件未运行或请求失败', duration: 2000 });
        alive = false;
    }
};
const onStopSynth = async (type) => {
    try {
        const err = await shark.invoke('onStopSynth', { type });
        if (err) ElMessage.error({ message: err, duration: 2500 });
        else ElMessage.success({ message: `${type} 已请求停止`, duration: 1500 });
        refresh();
    } catch (e) {
        ElMessage.error({ message: '插件未运行或请求失败', duration: 2000 });
        alive = false;
    }
};

// ==================== 宝石装卸(逐孔版) ====================
const heroInput = ref('');
const gemOps = ref(new Set());   // 防连点

const validateHero = () => {
    const n = parseInt(String(heroInput.value).trim(), 10);
    if (isNaN(n) || n <= 0) {
        ElMessage.warning({ message: '请输入有效的守卫编号', duration: 2000 });
        return null;
    }
    return n;
};

// 逐孔卸载: 编号留空=全部装备
const onUngem = async () => {
    const raw = String(heroInput.value).trim();
    const n = raw === '' ? null : parseInt(raw, 10);
    if (raw !== '' && (isNaN(n) || n <= 0)) {
        ElMessage.warning({ message: '守卫编号留空=全部, 或填有效编号', duration: 2000 });
        return;
    }
    const key = `u${n ?? 'all'}`;
    if (gemOps.value.has(key)) return;
    gemOps.value.add(key);
    try {
        const err = await shark.invoke('onUngemHero', { heroindex: n ?? 0 });
        if (err) ElMessage.error({ message: err, duration: 2500 });
        else ElMessage.success({ message: `${n ? `守卫${n}` : '全部装备'} 逐孔卸载已执行(不受阈值限制)`, duration: 2000 });
        refresh();
    } catch (e) {
        ElMessage.error({ message: '插件未运行或请求失败', duration: 2000 });
        alive = false;
    } finally {
        gemOps.value.delete(key);
    }
};

// 逐孔装载: 同样支持留空=全部
const onEmbed = async () => {
    const raw = String(heroInput.value).trim();
    const n = raw === '' ? null : parseInt(raw, 10);
    if (raw !== '' && (isNaN(n) || n <= 0)) {
        ElMessage.warning({ message: '守卫编号留空=全部, 或填有效编号', duration: 2000 });
        return;
    }
    const key = `e${n ?? 'all'}`;
    if (gemOps.value.has(key)) return;
    gemOps.value.add(key);
    try {
        const err = await shark.invoke('onEmbedHero', { heroindex: n ?? 0 });
        if (err) ElMessage.error({ message: err, duration: 2500 });
        else ElMessage.success({ message: `${n ? `守卫${n}` : '全部装备'} 逐孔装载已执行`, duration: 2000 });
        refresh();
    } catch (e) {
        ElMessage.error({ message: '插件未运行或请求失败', duration: 2000 });
        alive = false;
    } finally {
        gemOps.value.delete(key);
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
            <span style="font-weight:bold;">宝石合成面板</span>
            <el-tag :type="tagType(data.status)" size="small">{{ statusText(data.status) }}</el-tag>
          </div>
        </template>

        <!-- 插件掉线提示 -->
        <el-alert
          v-if="!alive"
          title="插件未响应, 请检查后台是否运行"
          type="error"
          :closable="false"
          style="margin-bottom: 10px;"
        />

        <!-- 宝石数量统计: 背包 / 装备 分开显示 -->
        <div style="display:flex;align-items:center;gap:10px;flex-wrap:wrap;">
          <el-tag type="danger" size="large" effect="dark">背包宝石: {{ bagTotal }}</el-tag>
          <el-tag type="warning" size="large" effect="dark">装备宝石: {{ equipGemTotal }}</el-tag>
          <el-tag
            v-for="x in typeTotals" :key="x.type"
            :type="x.total > 0 ? 'warning' : 'info'"
            effect="plain"
          >
            {{ x.type }}: {{ x.total }}
          </el-tag>
        </div>

        <!-- 装备宝石明细 -->
        <div v-if="equipGemList.length" style="margin-top:8px;display:flex;gap:8px;flex-wrap:wrap;">
          <el-tag
            v-for="x in equipGemList" :key="x.hero"
            type="warning" effect="plain" size="small"
          >
            装备宝石: {{ x.num }}颗
          </el-tag>
        </div>

        <!-- 同步 + 宝石装卸 -->
        <div style="margin-top:10px;display:flex;gap:8px;align-items:center;flex-wrap:wrap;">
          <el-button type="primary" size="small" @click="onSync">同步数据</el-button>
          <el-divider direction="vertical" />
          <el-input
            v-model="heroInput"
            placeholder="守卫编号, 如 17"
            style="width: 140px"
            size="small"
          />
          <el-button
            size="small" type="warning"
            :disabled="gemOps.size > 0"
            @click="onUngem"
          >逐孔卸载</el-button>
          <el-button
            size="small" type="success"
            :disabled="gemOps.size > 0"
            @click="onEmbed"
          >逐孔装载</el-button>
        </div>

        <!-- 各类型可合成次数 -->
        <div style="display:flex;align-items:center;gap:10px;flex-wrap:wrap;margin-top:10px;">
          <el-tag
            v-for="s in stats" :key="s.type"
            :type="s.running ? 'warning' : s.times > 0 ? 'success' : 'info'"
            effect="plain"
          >
            {{ s.type }}: {{ s.running ? '合成中' : `可合成${s.times}次` }}
          </el-tag>
        </div>

        <!-- 自动合成: 每类型独立目标等级选择 -->
        <div style="display:flex;align-items:center;gap:10px;flex-wrap:wrap;margin-top:10px;">
          <el-text size="small" type="info">自动合成(目标等级面板独立设置):</el-text>
          <template v-for="s in stats" :key="'auto-' + s.type">
            <el-select
              :model-value="targetOf(s.type)"
              size="small"
              style="width: 92px"
              @update:model-value="v => setTarget(s.type, v)"
            >
              <el-option
                v-for="lv in MAX_LV" :key="lv"
                :label="`${lv} 级`" :value="lv"
              />
            </el-select>
            <el-button
              size="small" type="primary"
              :disabled="s.running"
              @click="onAutoSynth(s.type)"
            >{{ s.type }}</el-button>
            <el-button
              v-if="s.running"
              size="small" type="danger"
              @click="onStopSynth(s.type)"
            >停止</el-button>
          </template>
        </div>

        <!-- 每个等级宝石数量矩阵 -->
        <el-table :data="levelRows" size="small" border style="margin-top:10px;">
          <el-table-column prop="level" label="等级" width="70" align="center">
            <template #default="{ row }">
              <el-tag type="info" size="small">{{ row.level }} 级</el-tag>
            </template>
          </el-table-column>
          <el-table-column
            v-for="t in GEM_TYPES" :key="t"
            :label="t" min-width="150" align="center"
          >
            <template #default="{ row }">
              <div
                v-for="c in row.cells.filter(x => x.type === t)"
                :key="c.id"
                class="gem-cell"
              >
                <b :class="{ enough: c.canSynth }">{{ c.num }}</b>
                <span class="gem-btns">
                  <el-tooltip content="合成一次(3合1)">
                    <el-button
                      size="small"
                      :disabled="!c.canSynth || synthesizing.has(`${c.id}:s`)"
                      @click="onSynth(c)"
                    >合成</el-button>
                  </el-tooltip>
                  <el-tooltip content="服务器批量合成">
                    <el-button
                      size="small" type="primary"
                      :disabled="!c.canSynth || synthesizing.has(`${c.id}:b`)"
                      @click="onSynth(c, true)"
                    >一键</el-button>
                  </el-tooltip>
                </span>
              </div>
            </template>
          </el-table-column>
          <el-table-column prop="total" label="该级合计" width="90" align="center">
            <template #default="{ row }">
              <el-tag :type="row.total > 0 ? 'warning' : 'info'" size="small" effect="plain">
                {{ row.total }}
              </el-tag>
            </template>
          </el-table-column>
        </el-table>

        <el-text size="small" type="info" style="display:block;margin-top:8px;">
          逐孔卸载: 只卸下低于保护阈值(规则页⑥)的宝石; 逐孔装载: 只填空孔, 只镶≥下限(规则页⑤)的宝石。
          装备宝石数在"同步数据"或装卸操作后更新。
        </el-text>
      </el-card>
    </el-col>
  </el-row>
</template>

<style scoped>
.gem-cell { display: flex; justify-content: space-between; align-items: center; gap: 8px; }
.gem-btns { display: flex; gap: 4px; }
.enough { color: #67c23a; }
</style>