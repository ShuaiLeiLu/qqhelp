<script setup>
import { ref, computed, inject } from 'vue';

const shark = inject('shark');

// 兜底初始化(默认值与后端统一: roundGap=12, embedLv=7, ungemThreshold=7, fallbackToLowLv=false)
if (!shark.rule) shark.rule = {};
if (typeof shark.rule.gemTargetLv === 'undefined') shark.rule.gemTargetLv = '';
if (!Number(shark.rule.roundGap)) shark.rule.roundGap = 12;
if (!Array.isArray(shark.rule.gemTypes)) shark.rule.gemTypes = [];
if (typeof shark.rule.embedOn === 'undefined') shark.rule.embedOn = true;
if (typeof shark.rule.embedLv === 'undefined') shark.rule.embedLv = 7;
if (typeof shark.rule.ungemThreshold === 'undefined') shark.rule.ungemThreshold = 7;
if (typeof shark.rule.fallbackToLowLv === 'undefined') shark.rule.fallbackToLowLv = false;
if (typeof shark.rule.priorityHeroes === 'undefined') shark.rule.priorityHeroes = '';
if (typeof shark.rule.ignoreNames === 'undefined') shark.rule.ignoreNames = '';

const GEM_TYPES = ['红玛瑙', '绿翡翠', '蓝水晶', '虎眼石'];
const LEVEL_OPTIONS = [1, 2, 3, 4, 5, 6, 7, 8, 9];

const versionLogs = ref([
  {
    version: '1.1.0',
    logs: [
      '卸载范围: 面板填守卫编号=只卸该守卫穿戴件, 留空=卸全部装备宝石',
      '新增: 高等级宝石耗尽时降级镶低级(默认关)',
      '镶嵌/卸载操作支持"系统繁忙"自动重试3次',
    ]
  },
  {
    version: '1.0.0',
    logs: [
      '初版发布: 宝石自动合成',
      '规则页: 选择宝石类型(多选) + 目标等级, 达到后停止'
    ]
  }
]);

const selectedVersion = ref(versionLogs.value[0].version);

const currentVersionLog = computed(() => {
  return (
    versionLogs.value.find((log) => log.version === selectedVersion.value) ||
    versionLogs.value[0]
  );
});
</script>

<template>
  <el-tabs type="card" tab-position="left">
    <!-- 规则页 -->
    <el-tab-pane label="规则" :lazy="true">
      <el-form>
        <div>
          <el-text>① 要合成的宝石类型(可多选, 不选=不启用后台自动合成)</el-text>
          <br />
          <el-select
            v-model="shark.rule.gemTypes"
            multiple
            collapse-tags
            clearable
            placeholder="不勾选 = 不启用后台自动合成"
            style="width: 360px"
          >
            <el-option v-for="t in GEM_TYPES" :key="t" :label="t" :value="t" />
          </el-select>
          <br />
          <el-text size="small" type="info">
            此设置仅控制后台定时轮询的自动合成; 面板页的合成按钮不受此限制。
          </el-text>
        </div>

        <div style="margin-top: 16px">
          <el-text>② 合成目标等级(达到后停止, 仅对后台轮询生效)</el-text>
          <br />
          <el-select
            v-model="shark.rule.gemTargetLv"
            placeholder="请选择目标等级 (留空=默认8)"
            style="width: 360px"
          >
            <el-option
              v-for="lv in LEVEL_OPTIONS"
              :key="lv"
              :label="`${lv} 级${lv === 1 ? '(不合成任何宝石)' : ''}`"
              :value="lv"
            />
          </el-select>
          <br />
          <el-text size="small" type="info">
            所有选中类型统一升到此等级为止。选1级=不合成任何宝石;
            9级为最高级(选9等于不停合成直到耗光低级材料)。
          </el-text>
        </div>

        <div style="margin-top: 16px">
          <el-text>③ 两轮间隔(小时, 默认12, 最大24)</el-text>
          <br />
          <el-input-number
            v-model="shark.rule.roundGap"
            :min="1"
            :max="24"
            style="width: 360px"
          />
        </div>

        <el-divider />

        <div>
          <el-text>④ 合成后自动镶嵌(默认开启)</el-text>
          <br />
          <el-switch v-model="shark.rule.embedOn" />
          <br />
          <el-text size="small" type="info">
            仅对⑦指定的守卫生效。逐孔镶嵌: 只填空孔, 不卸下任何已有宝石。
            身上穿戴的装备优先, 背包装备排后。
          </el-text>
        </div>

        <div style="margin-top: 16px">
          <el-text>⑤ 镶嵌宝石等级下限(只镶 ≥ 该等级的宝石, 默认7)</el-text>
          <br />
          <el-select v-model="shark.rule.embedLv" style="width: 360px">
            <el-option
              v-for="lv in LEVEL_OPTIONS"
              :key="lv"
              :label="`${lv} 级`"
              :value="lv"
            />
          </el-select>
          <br />
          <el-text size="small" type="info">
            背包中没有达到下限的宝石时, 对应孔位保持空置
            (若开启⑨降级, 则会改镶低级宝石)。
          </el-text>
        </div>

        <div style="margin-top: 16px">
          <el-text>⑥ 卸载保护阈值(自动流程只卸 &lt; 该等级的宝石, 默认7)</el-text>
          <br />
          <el-select v-model="shark.rule.ungemThreshold" style="width: 360px">
            <el-option
              v-for="lv in LEVEL_OPTIONS"
              :key="lv"
              :label="`${lv} 级`"
              :value="lv"
            />
          </el-select>
          <br />
          <el-text size="small" type="info">
            仅约束自动流程的卸载行为; 面板手动触发的"逐孔卸载"不受此限制(全部卸下)。
          </el-text>
        </div>

        <div style="margin-top: 16px">
          <el-text>⑦ 指定守卫优先镶嵌(编号, 逗号分隔, 按顺序执行, 如: 17,88)</el-text>
          <br />
          <el-input
            v-model="shark.rule.priorityHeroes"
            placeholder="如 17,88"
            style="width: 360px"
          />
        </div>

        <div style="margin-top: 16px">
          <el-text>⑧ 忽略装备(装备名称包含关键词即跳过镶嵌, 逗号分隔, 如: 史诗狂战,游侠)</el-text>
          <br />
          <el-input
            v-model="shark.rule.ignoreNames"
            placeholder="如 史诗狂战"
            style="width: 360px"
          />
        </div>

        <div style="margin-top: 16px">
          <el-text>⑨ 高等级宝石耗尽时降级镶低级(默认关)</el-text>
          <br />
          <el-switch v-model="shark.rule.fallbackToLowLv" />
          <br />
          <el-text size="small" type="info">
            开启后: 背包中≥下限的宝石用完时, 自动改镶低于下限的最高可用宝石;
            关闭时: 对应孔位保持空置。
          </el-text>
        </div>

        <div style="margin-top: 16px">
          <el-text size="small" type="info">
            合成消耗: 3 个 N级 → 1 个 N+1级。
            镶嵌优先级: 品质 史诗 &gt; 精良 &gt; 普通; 同品质系列 狂战 &gt; 战士 &gt; 刺客 &gt; 游侠。
            宝石-装备匹配: 红玛瑙(攻)→武器/戒指, 蓝水晶(防)→盔甲, 绿翡翠(体)→盔甲/戒指, 虎眼石(速)→饰品。
          </el-text>
        </div>
      </el-form>
    </el-tab-pane>

    <!-- 更新日志页 -->
    <el-tab-pane label="更新日志" :lazy="true">
      <div style="padding: 20px">
        <el-select
          v-model="selectedVersion"
          placeholder="请选择版本"
          style="width: 200px; margin-bottom: 20px"
        >
          <el-option
            v-for="(log, index) in versionLogs"
            :key="index"
            :label="log.version"
            :value="log.version"
          />
        </el-select>

        <el-card v-if="currentVersionLog" style="max-width: 800px">
          <template #header>
            <span style="font-size: 16px; font-weight: bold">
              {{ currentVersionLog.version }}
            </span>
          </template>
          <ul style="padding-left: 20px">
            <li
              v-for="(log, index) in currentVersionLog.logs"
              :key="index"
              style="margin-bottom: 8px; line-height: 1.5"
            >
              {{ log }}
            </li>
          </ul>
        </el-card>

        <el-empty v-else description="暂无版本日志信息" style="max-width: 800px" />
      </div>
    </el-tab-pane>
  </el-tabs>
</template>

<style scoped></style>