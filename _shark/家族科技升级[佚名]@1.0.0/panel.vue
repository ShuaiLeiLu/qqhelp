<script setup>
import { ref, inject, onMounted, onBeforeUnmount } from 'vue';
import { ElMessage } from 'element-plus';

const shark = inject('shark');

const TECH_LIST = [
    { name: '远征队伍', max: 3 },  { name: '远征人口', max: 10 },
    { name: '远征精通', max: 20 }, { name: '远征攻击', max: 50 },
    { name: '远征防御', max: 50 }, { name: '远征生命', max: 50 },
    { name: '远征速度', max: 50 }, { name: '家族队伍', max: 2 },
    { name: '家族药剂', max: 8 },  { name: '家族血瓶', max: 10 },
    { name: '家族人口', max: 8 },  { name: '家族攻击', max: 50 },
    { name: '家族防御', max: 50 }, { name: '家族生命', max: 50 },
    { name: '家族速度', max: 50 }, { name: '诛仙队伍', max: 2 },
    { name: '诛仙人口', max: 5 },  { name: '诛仙补血', max: 3 },
    { name: '诛仙攻击', max: 50 }, { name: '诛仙防御', max: 50 },
    { name: '诛仙生命', max: 50 }, { name: '诛仙速度', max: 50 },
];

// 规则兼容（default-rule 缺失时兜底）
if (typeof shark.rule.techName !== 'string') shark.rule.techName = '';
{
    const n = Number(shark.rule.reservePoint);
    if (isNaN(n) || n < 0) shark.rule.reservePoint = 30000;   // 默认改为30000
}

const data = ref({
    status: 'idle', techpoint: 0, coupon: 0, levels: [], logs: [], lastResult: ''
});

let timer = null;
let alive = false;

const tagType = () => ({ idle: 'info', running: 'warning', done: 'success', error: 'danger' }[data.value.status] || 'info');
const statusText = () => ({ idle: '空闲', running: '升级中', done: '完成', error: '出错' }[data.value.status] || data.value.status);

const form = ref({ techName: '', reservePoint: null });

/**
 * 本地校验输入(新增): 提前拦截科技名错误和等级超上限
 * 返回错误信息字符串, 校验通过返回 null
 */
const validateInput = (input) => {
    if (!input || !input.trim()) return null;
    const parts = input.split(/[,，、\s\n]+/).map(s => s.trim()).filter(Boolean);
    for (const part of parts) {
        const eqIdx = part.indexOf('=');
        const namePart = (eqIdx >= 0 ? part.slice(0, eqIdx) : part).trim();
        if (eqIdx >= 0) {
            const lv = parseInt(part.slice(eqIdx + 1).trim(), 10);
            if (isNaN(lv) || lv <= 0) return `「${part}」等级无效, 必须是正整数, 如: 诛仙生命=1`;
        }
        const hit = TECH_LIST.find(t => t.name === namePart);
        if (!hit) return `「${namePart}」不是有效科技名`;
        if (eqIdx >= 0) {
            const lv = parseInt(part.slice(eqIdx + 1).trim(), 10);
            if (lv > hit.max) return `「${namePart}」填写错误: 目标等级${lv} 超过上限, ${hit.name} 最高 ${hit.max} 级`;
        }
    }
    return null;
};

const refresh = async () => {
    try {
        const d = await shark.invoke('getShowData');
        if (d) { data.value = d; alive = true; }
    } catch (e) { alive = false; }
};

const onManualUpgrade = async () => {
    // 提交前本地校验
    const err0 = validateInput(form.value.techName);
    if (err0) {
        ElMessage.error({ message: err0, duration: 3000 });
        return;
    }
    try {
        const err = await shark.invoke('manualUpgrade', {
            techName: form.value.techName,
            reservePoint: form.value.reservePoint === null || form.value.reservePoint === ''
                ? null : Number(form.value.reservePoint),
        });
        if (err) ElMessage.error({ message: err, duration: 3000 });
        else ElMessage.success({ message: '任务已开始, 见运行日志', duration: 1500 });
        refresh();
    } catch (e) { alive = false; }
};

onMounted(() => {
    refresh();
    timer = setInterval(() => { if (alive) refresh(); }, 3000);
});
onBeforeUnmount(() => { if (timer) clearInterval(timer); });
</script>

<!-- <template>
  <el-tabs type="card" tab-position="left">
    <el-tab-pane label="运行状态">
      <el-row :gutter="12">
        <el-col :span="24">
          <el-card shadow="never">
            <template #header>
              <div style="display:flex;justify-content:space-between;align-items:center;">
                <span style="font-weight:bold;">家族科技升级</span>
                <el-tag :type="tagType()" size="small">{{ statusText() }}</el-tag>
              </div>
            </template>

            <el-descriptions :column="3" border size="small">
              <el-descriptions-item label="拥有科技点">{{ data.techpoint || '--' }}</el-descriptions-item>
              <el-descriptions-item label="点券余额">{{ data.coupon || '--' }}</el-descriptions-item>
              <el-descriptions-item label="规则保留">每轮升级前自动检查</el-descriptions-item>
            </el-descriptions>

            <el-table v-if="data.levels.length" :data="data.levels" size="small" border
                      style="margin-top:10px;max-height:320px;">
              <el-table-column prop="name" label="科技" width="110" />
              <el-table-column label="等级" width="90">
                <template #default="{ row }">{{ row.lv }}/{{ row.max }}{{ row.full ? ' ✅' : '' }}</template>
              </el-table-column>
              <el-table-column label="升级消耗" width="130">
                <template #default="{ row }">
                  <div>科技点 {{ row.needPt }}</div>
                  <div style="font-size:11px;color:#909399;">点券 {{ row.needVp }}</div>
                </template>
              </el-table-column>
              <el-table-column label="状态">
                <template #default="{ row }">
                  <el-tag v-if="row.full" type="success" size="small">已满级</el-tag>
                  <el-tag v-else-if="data.techpoint && data.techpoint <= row.needPt" type="warning" size="small">科技点不足</el-tag>
                  <el-tag v-else type="info" size="small">可升级</el-tag>
                </template>
              </el-table-column>
            </el-table>

            <el-form style="margin-top:12px;" inline>
              <el-form-item label="科技名">
                <el-input v-model="form.techName"
                          placeholder="如: 诛仙生命=1,远征攻击=20"
                          style="width:200px;" clearable />
              </el-form-item>
              <el-form-item label="保留科技点">
                <el-input-number v-model="form.reservePoint" :min="0" :controls="false" style="width:100px;" placeholder="默认30000" />
              </el-form-item>
              <el-form-item>
                <el-button type="primary" size="small" :disabled="data.status === 'running'" @click="onManualUpgrade">
                  开始升级
                </el-button>
              </el-form-item>
            </el-form>

            <el-descriptions v-if="data.lastResult" :column="1" border size="small" style="margin-top:10px;">
              <el-descriptions-item label="最近结果">{{ data.lastResult }}</el-descriptions-item>
            </el-descriptions>
          </el-card>
        </el-col>

        <el-col :span="24" style="margin-top:12px;">
          <el-card shadow="never">
            <template #header><span style="font-weight:bold;">运行日志</span></template>
            <div style="max-height:300px;overflow-y:auto;">
              <div v-for="(log,i) in data.logs" :key="i"
                   style="font-size:12px;line-height:1.8;color:#606266;border-bottom:1px solid #f0f0f0;">{{ log }}</div>
              <div v-if="!data.logs.length" style="color:#909399;font-size:12px;">暂无日志</div>
            </div>
          </el-card>
        </el-col>
      </el-row>
    </el-tab-pane>

    <el-tab-pane label="规则设置">
      <el-form label-width="110px" style="max-width:560px;margin-top:10px;">
        <el-form-item label="科技名称:">
          <el-input v-model="shark.rule.techName"
                    placeholder="留空=按顺序升全部"
                    clearable />
        </el-form-item>
        <el-form-item label=" ">
          <span style="font-size:12px;color:#909399;line-height:1.8;">
            支持多个科技顺序升级, 逗号分隔。<br />
            ① 只写科技名 = 升到满级, 如: <b>远征攻击,远征生命</b><br />
            ② 指定等级: 科技名=等级, 如: <b>诛仙生命=1,远征攻击=20</b><br />
            各科技上限: 远征队伍3 / 远征人口10 / 远征精通20 / 攻防生命速度50 /
            家族队伍2 / 家族药剂8 / 家族血瓶10 / 家族人口8 /
            诛仙队伍2 / 诛仙人口5 / 诛仙补血3 / 诛仙攻防生命速度50
          </span>
        </el-form-item>
        <el-form-item label="保留科技点:">
          <el-input-number v-model="shark.rule.reservePoint" :min="0" :controls="false" style="width:140px;" />
        </el-form-item>
      </el-form>
    </el-tab-pane>
  </el-tabs>
</template> -->