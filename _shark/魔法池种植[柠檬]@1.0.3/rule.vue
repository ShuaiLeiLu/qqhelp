<script setup>
import { inject, onMounted, ref, computed } from 'vue';

const shark = inject('shark');

/* ============================================================
 * 0. 屏幕宽度响应式
 * ============================================================ */
const isMobile = ref(false);
function detectScreen() {
  isMobile.value = (typeof window !== 'undefined' && window.innerWidth < 600);
}

/* ============================================================
 * 一、选项数据
 * ============================================================ */
const ALL_SEED_OPTIONS = [
  { name: '普通经验果实', value: 'exp_normal' },
  { name: '中级经验果实', value: 'exp_mid' },
  { name: '高级经验果实', value: 'exp_high' },
  { name: '特级经验果实', value: 'exp_super' },
  { name: '普通体力果实', value: 'stamina_normal' },
  { name: '中级体力果实', value: 'stamina_mid' },
  { name: '高级体力果实', value: 'stamina_high' },
  { name: '特级体力果实', value: 'stamina_super' },
  { name: '普通洗练果实', value: 'refine_normal' },
  { name: '中级洗练果实', value: 'refine_mid' },
  { name: '高级洗练果实', value: 'refine_high' },
  { name: '速度果实', value: 'speed' },
  { name: '天命果实', value: 'destiny' },
  { name: '玄元果实', value: 'xuanyuan' },
  { name: '高级玄元果实', value: 'adv_xuanyuan' }
];

const PRIORITY_OPTIONS = [
  { name: '中级经验果实', value: 'exp_mid' },
  { name: '高级经验果实', value: 'exp_high' },
  { name: '特级经验果实', value: 'exp_super' },
  { name: '中级体力果实', value: 'stamina_mid' },
  { name: '高级体力果实', value: 'stamina_high' },
  { name: '特级体力果实', value: 'stamina_super' },
  { name: '中级洗练果实', value: 'refine_mid' },
  { name: '高级洗练果实', value: 'refine_high' },
  { name: '速度果实', value: 'speed' },
  { name: '天命果实', value: 'destiny' }
];

const MATURE_CROP_OPTIONS = [
  { name: '经验果实(所有)', value: 'exp_all' },
  { name: '体力果实(所有)', value: 'stamina_all' },
  { name: '洗练果实(所有)', value: 'refine_all' },
  { name: '普通经验果实', value: 'exp_normal' },
  { name: '中级经验果实', value: 'exp_mid' },
  { name: '高级经验果实', value: 'exp_high' },
  { name: '特级经验果实', value: 'exp_super' },
  { name: '普通体力果实', value: 'stamina_normal' },
  { name: '中级体力果实', value: 'stamina_mid' },
  { name: '高级体力果实', value: 'stamina_high' },
  { name: '特级体力果实', value: 'stamina_super' },
  { name: '普通洗练果实', value: 'refine_normal' },
  { name: '中级洗练果实', value: 'refine_mid' },
  { name: '高级洗练果实', value: 'refine_high' },
  { name: '速度果实', value: 'speed' },
  { name: '天命果实', value: 'destiny' }
];

const WEEK_DAY_OPTIONS = [
  { name: '周四', value: 0 },
  { name: '周五', value: 1 },
  { name: '周六', value: 2 },
  { name: '周日', value: 3 },
  { name: '周一', value: 4 },
  { name: '周二', value: 5 },
  { name: '周三', value: 6 }
];

const SCORE_LEVEL_OPTIONS = [
  { name: '不启用', value: 0 },
  { name: '500', value: 500 },
  { name: '800', value: 800 },
  { name: '1200', value: 1200 },
  { name: '1400', value: 1400 },
  { name: '1600', value: 1600 }
];

const SKIP_PERIOD_OPTIONS = [
  { name: '每期都种', value: 0 },
  { name: '隔1期种一次', value: 1 },
  { name: '隔2期种一次', value: 2 }
];

/* ============================================================
 * 二、初始化兜底
 * ============================================================ */
onMounted(() => {
  detectScreen();
  if (typeof window !== 'undefined') {
    window.addEventListener('resize', detectScreen);
  }
  if (!Array.isArray(shark.rule.disabled_seeds)) shark.rule.disabled_seeds = [];
  if (!Array.isArray(shark.rule.planting_priority)) shark.rule.planting_priority = [];
  if (!Array.isArray(shark.rule.mature_specify_crop)) shark.rule.mature_specify_crop = [];
  if (!Array.isArray(shark.rule.adv_seed_days)) shark.rule.adv_seed_days = [];
  if (shark.rule.xuanyuan_mode == null) shark.rule.xuanyuan_mode = 0;
  if (shark.rule.planting_count_unlimited == null) shark.rule.planting_count_unlimited = true;
});

/* ============================================================
 * 三、计算属性
 * ============================================================ */
const xuanyuanMode = computed(() => Number(shark.rule.xuanyuan_mode) || 0);
const isAutoMode = computed(() => xuanyuanMode.value === 1);
const isManualMode = computed(() => xuanyuanMode.value === 2);
const isXuanyuanOpen = computed(() => xuanyuanMode.value !== 0);
const unlimited = computed(() => shark.rule.planting_count_unlimited !== false);
</script>

<template>
  <el-card class="main-card">
    <template #header>
      <div class="card-header">
        <span>⚙️ 魔法池土地种植设置</span>
      </div>
    </template>

    <el-form
      :label-width="isMobile ? 'auto' : '200px'"
      :label-position="isMobile ? 'top' : 'right'"
    >
      <!-- ============ 一、基础设置 ============ -->
      <el-divider content-position="left">🕒 基础设置</el-divider>

      <el-form-item label="收获延迟(秒)">
        <el-input-number
          v-model="shark.rule.harvest_delay_seconds"
          :min="0" :max="86400" :step="1"
          style="width: 180px;"
        />
        <span class="tip">0 表示无延迟</span>
      </el-form-item>

      <!-- ============ 二、禁用列表 ============ -->
      <el-divider content-position="left">🚫 禁用列表（优先级最高）</el-divider>

      <el-alert
        type="warning"
        :closable="false"
        show-icon
        style="margin-bottom: 12px;"
        title="选中即不种"
        description="无论在其他地方怎么设置，选中的种子都不会被种植。"
      />

      <el-form-item label="禁种种子">
        <el-select
          v-model="shark.rule.disabled_seeds"
          multiple collapse-tags collapse-tags-tooltip
          style="width: 100%;"
          placeholder="选择要禁种的种子"
        >
          <el-option
            v-for="s in ALL_SEED_OPTIONS"
            :key="s.value"
            :label="s.name"
            :value="s.value"
          />
        </el-select>
      </el-form-item>

      <!-- ============ 三、玄元种植 ============ -->
      <el-divider content-position="left">💎 玄元种植</el-divider>
      
     <!-- ★ 新增：土地等级建议 -->
      <el-alert
        type="success"
        :closable="false"
        show-icon
        style="margin-bottom: 12px;"
        title="💡 土地等级建议"
        description="普通土地：800分 | 红土地：1200分 | 紫土地：1400分 | 金土地及以上：1600分"
      />

      <el-form-item label="种植模式">
        <el-select v-model="shark.rule.xuanyuan_mode" style="width: 100%; max-width: 300px;">
          <el-option label="关闭（不种玄元）" :value="0" />
          <el-option label="自动模式（按积分目标动态种）" :value="1" />
          <el-option label="手动模式（按周排期种）" :value="2" />
        </el-select>
      </el-form-item>

      <!-- 通用设置（两种模式都显示） -->
      <template v-if="isXuanyuanOpen">
        <el-form-item label="种下立刻秒熟收获">
          <el-switch v-model="shark.rule.xuanyuan_instant_harvest" />
          <span class="tip">种下 → 绿液秒熟 → 立刻收获</span>
        </el-form-item>

        <el-form-item label="要求有绿液才种">
          <el-switch v-model="shark.rule.xuanyuan_require_green_tea" />
        </el-form-item>

        <el-form-item label="自动领取玄元奖励">
          <el-switch v-model="shark.rule.auto_get_rewards" />
        </el-form-item>
      </template>

      <!-- 自动模式专属 -->
      <template v-if="isAutoMode">
        <el-divider content-position="left">🤖 自动模式配置</el-divider>

        <el-form-item label="目标积分档位">
          <el-select v-model="shark.rule.score_target" style="width: 200px;">
            <el-option
              v-for="l in SCORE_LEVEL_OPTIONS"
              :key="l.value"
              :label="l.name"
              :value="l.value"
            />
          </el-select>
          <span class="tip">每周四积分清零后重新计算</span>
        </el-form-item>

        <el-form-item label="使用高级玄元种子">
          <el-switch v-model="shark.rule.use_advanced_seed" />
        </el-form-item>

        <el-form-item label="达标余量系数">
          <el-input-number
            v-model="shark.rule.target_buffer"
            :min="1.0" :max="2.0" :step="0.05" :precision="2"
            style="width: 160px;"
          />
          <span class="tip">1.1 表示留 10% 缓冲</span>
        </el-form-item>

        <el-form-item label="每日种子来源估算">
          <div>
            <el-checkbox v-model="shark.rule.seed_from_task">魔法池任务（+10/天）</el-checkbox>
            <el-checkbox v-model="shark.rule.seed_from_vip">VIP礼包（+5/天）</el-checkbox>
            <el-checkbox v-model="shark.rule.seed_from_value_pack">增值礼包（+5/天）</el-checkbox>
          </div>
        </el-form-item>

        <el-form-item label="每周活动高级种子">
          <el-input-number
            v-model="shark.rule.adv_seed_weekly"
            :min="0" :max="100"
            style="width: 140px;"
          />
          <span class="tip">个/周</span>
        </el-form-item>
      </template>

      <!-- 手动模式专属 -->
      <template v-if="isManualMode">
        <el-divider content-position="left">📅 手动模式配置</el-divider>

        <el-alert
          type="info"
          :closable="false"
          style="margin-bottom: 12px;"
          title="每期 4 周"
          description="每周 7 个数字（对应周内 7 天），逗号分隔。留空表示该周不种。积分方案 4 个数字对应 4 周各自的目标，留空按 1000 分。"
        />

        <el-form-item label="第一周方案">
          <el-input
            v-model="shark.rule.plan_week1"
            placeholder="例如：37,37,37,37,37,37,31（留空不种）"
            style="width: 100%;"
          />
        </el-form-item>
        <el-form-item label="第二周方案">
          <el-input v-model="shark.rule.plan_week2" placeholder="留空不种" style="width: 100%;" />
        </el-form-item>
        <el-form-item label="第三周方案">
          <el-input v-model="shark.rule.plan_week3" placeholder="留空不种" style="width: 100%;" />
        </el-form-item>
        <el-form-item label="第四周方案">
          <el-input v-model="shark.rule.plan_week4" placeholder="留空不种" style="width: 100%;" />
        </el-form-item>

        <el-form-item label="积分方案">
          <el-input
            v-model="shark.rule.plan_score_target"
            placeholder="例如：0,0,0,1600（留空默认1000）"
            style="width: 100%;"
          />
        </el-form-item>

        <el-divider content-position="left">高级玄元配合</el-divider>

        <el-form-item label="使用高级玄元种子">
          <el-switch v-model="shark.rule.use_advanced_seed" />
        </el-form-item>

        <el-form-item label="当天普通计划数 > 阈值时启用高级">
          <el-input-number
            v-model="shark.rule.adv_seed_threshold"
            :min="0" :max="999"
            style="width: 140px;"
          />
        </el-form-item>

        <el-form-item label="高级玄元种植日">
          <el-select
            v-model="shark.rule.adv_seed_days"
            multiple collapse-tags
            style="width: 100%;"
            placeholder="留空=每天；可多选"
          >
            <el-option
              v-for="d in WEEK_DAY_OPTIONS"
              :key="d.value"
              :label="d.name"
              :value="d.value"
            />
          </el-select>
        </el-form-item>

        <el-divider content-position="left">启动阈值</el-divider>

        <el-form-item label="当期种子 ≥ 此值才启动">
          <el-input-number
            v-model="shark.rule.period_seed_threshold"
            :min="0" :max="9999"
            style="width: 140px;"
          />
          <span class="tip">0 = 不限制</span>
        </el-form-item>

        <el-form-item label="当周种子 ≥ 此值才启动">
          <el-input-number
            v-model="shark.rule.week_seed_threshold"
            :min="0" :max="9999"
            style="width: 140px;"
          />
          <span class="tip">每周四判断，0 = 不限制</span>
        </el-form-item>

        <el-divider content-position="left">隔期种植</el-divider>

        <el-form-item label="隔期策略">
          <el-select v-model="shark.rule.skip_periods" style="width: 200px;">
            <el-option
              v-for="o in SKIP_PERIOD_OPTIONS"
              :key="o.value"
              :label="o.name"
              :value="o.value"
            />
          </el-select>
        </el-form-item>
      </template>

      <!-- ============ 四、普通种植 ============ -->
      <el-divider content-position="left">🌱 普通种植</el-divider>

      <el-form-item label="数量模式">
        <el-radio-group v-model="shark.rule.planting_count_unlimited">
          <el-radio :label="true">无上限（有多少空地种多少）</el-radio>
          <el-radio :label="false">按数量限制</el-radio>
        </el-radio-group>
      </el-form-item>

      <el-form-item label="播种优先级">
        <el-select
          v-model="shark.rule.planting_priority"
          multiple collapse-tags collapse-tags-tooltip
          style="width: 100%;"
          placeholder="按选择顺序播种；留空跳过优先级种植"
        >
          <el-option
            v-for="s in PRIORITY_OPTIONS"
            :key="s.value"
            :label="s.name"
            :value="s.value"
          />
        </el-select>
      </el-form-item>

      <template v-if="!unlimited">
        <div class="group-title">各类种子数量</div>
        <el-form-item label="中级经验果实">
          <el-input-number v-model="shark.rule.exp_mid_count" :min="0" :max="999" style="width: 140px;" />
        </el-form-item>
        <el-form-item label="高级经验果实">
          <el-input-number v-model="shark.rule.exp_high_count" :min="0" :max="999" style="width: 140px;" />
        </el-form-item>
        <el-form-item label="特级经验果实">
          <el-input-number v-model="shark.rule.exp_super_count" :min="0" :max="999" style="width: 140px;" />
        </el-form-item>

        <el-form-item label="中级体力果实">
          <el-input-number v-model="shark.rule.stamina_mid_count" :min="0" :max="999" style="width: 140px;" />
        </el-form-item>
        <el-form-item label="高级体力果实">
          <el-input-number v-model="shark.rule.stamina_high_count" :min="0" :max="999" style="width: 140px;" />
        </el-form-item>
        <el-form-item label="特级体力果实">
          <el-input-number v-model="shark.rule.stamina_super_count" :min="0" :max="999" style="width: 140px;" />
        </el-form-item>

        <el-form-item label="中级洗练果实">
          <el-input-number v-model="shark.rule.refine_mid_count" :min="0" :max="999" style="width: 140px;" />
        </el-form-item>
        <el-form-item label="高级洗练果实">
          <el-input-number v-model="shark.rule.refine_high_count" :min="0" :max="999" style="width: 140px;" />
        </el-form-item>

        <el-form-item label="速度果实">
          <el-input-number v-model="shark.rule.speed_seed_count" :min="0" :max="999" style="width: 140px;" />
        </el-form-item>
        <el-form-item label="天命果实">
          <el-input-number v-model="shark.rule.destiny_seed_count" :min="0" :max="999" style="width: 140px;" />
        </el-form-item>
      </template>

      <!-- ============ 五、土地分配 ============ -->
      <el-divider content-position="left">🌾 土地分配（普通三件套）</el-divider>

      <el-alert
        type="info"
        :closable="false"
        style="margin-bottom: 12px;"
        title="按顺序从剩余空地分配"
        description="执行顺序：普通经验 → 普通体力 → 普通洗练。数字表示用几块地种，0 = 不种。"
      />

      <el-form-item label="普通经验果实占用地块">
        <el-input-number
          v-model="shark.rule.land_alloc_exp_normal"
          :min="0" :max="99"
          style="width: 140px;"
        />
        <span class="tip">块</span>
      </el-form-item>

      <el-form-item label="普通体力果实占用地块">
        <el-input-number
          v-model="shark.rule.land_alloc_stamina_normal"
          :min="0" :max="99"
          style="width: 140px;"
        />
        <span class="tip">块</span>
      </el-form-item>

      <el-form-item label="普通洗练果实占用地块">
        <el-input-number
          v-model="shark.rule.land_alloc_refine_normal"
          :min="0" :max="99"
          style="width: 140px;"
        />
        <span class="tip">块</span>
      </el-form-item>

      <el-form-item label="普通种子自动购买">
        <el-checkbox v-model="shark.rule.exp_normal_buy">普通经验</el-checkbox>
        <el-checkbox v-model="shark.rule.stamina_normal_buy">普通体力</el-checkbox>
        <el-checkbox v-model="shark.rule.refine_normal_buy">普通洗练</el-checkbox>
      </el-form-item>

      <!-- ============ 六、秒熟（普通作物） ============ -->
      <el-divider content-position="left">⚡ 秒熟（普通作物）</el-divider>

      <el-form-item label="秒熟比例(%)">
        <el-input-number
          v-model="shark.rule.mature_remain_ratio"
          :min="0" :max="100" :step="1"
          style="width: 140px;"
        />
        <span class="tip">剩余/总时长 &gt; 该比例时秒熟；0 = 禁用</span>
      </el-form-item>

      <el-form-item label="秒熟指定作物">
        <el-select
          v-model="shark.rule.mature_specify_crop"
          multiple collapse-tags collapse-tags-tooltip
          style="width: 100%;"
          placeholder="留空则不执行秒熟"
        >
          <el-option
            v-for="c in MATURE_CROP_OPTIONS"
            :key="c.value"
            :label="c.name"
            :value="c.value"
          />
        </el-select>
      </el-form-item>

    </el-form>
  </el-card>
</template>

<style>
.el-form-item {
  margin-bottom: 12px;
}

.group-title {
  font-size: 13px;
  font-weight: 600;
  color: #606266;
  margin: 12px 0 6px 4px;
  padding-left: 8px;
  border-left: 3px solid #409eff;
}

.tip {
  color: #909399;
  font-size: 12px;
  margin-left: 8px;
}
</style>