<script setup>
import { ref, computed, inject } from 'vue';

const shark = inject('shark');

// 兼容旧版本规则数据缺失（只读，不赋值）
if (!shark.rule) shark.rule = {};
if (typeof shark.rule.ignoreIdx === 'undefined') shark.rule.ignoreIdx = '';
if (typeof shark.rule.excludeQualities === 'undefined') shark.rule.excludeQualities = [];
// 兼容：旧字符串转数组
if (!Array.isArray(shark.rule.excludeQualities)) {
    shark.rule.excludeQualities = String(shark.rule.excludeQualities ?? '')
        .split(/[,，\s]+/).map(Number).filter(v => v >= 2 && v <= 6);
}

const QUALITY_OPTIONS = [
    { value: 2, label: '优质' },
    { value: 3, label: '精良' },
    { value: 4, label: '史诗' },
    { value: 5, label: '传说' },
    { value: 6, label: '神话' },
];

const versionLogs = ref([
  {
    version: '1.0.0',
    logs: [
      '初版发布：矿工装备组套',
      '自动获取装备数据(cgi_ios_mine?act=index), 按 阶段>星级>等级 组套',
      '面板输出套装编号串/套装明细/全部装备列表(含入套标记)'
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
          <el-text>① 排除装备品质(勾选的品质不参与组套)</el-text>
          <br />
          <el-select
            v-model="shark.rule.excludeQualities"
            multiple
            placeholder="不勾选 = 全部品质参与"
            style="width: 360px"
          >
            <el-option
              v-for="q in QUALITY_OPTIONS"
              :key="q.value"
              :label="q.label"
              :value="q.value"
            />
          </el-select>
          <br />
          <el-text size="small" type="info">
            例: 勾选"优质,精良"则只让史诗/传说/神话参与组套。修改后需在主面板重新同步组套生效。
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