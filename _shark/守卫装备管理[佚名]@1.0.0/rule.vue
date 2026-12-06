<script setup>
import { ref, computed, inject } from 'vue';

const shark = inject('shark');

// ✅ 直接绑定 shark.rule, 由鲨鱼自身的保存规则按钮落盘
// 兼容旧数据: 字符串转数组（只做展示层转换, 不回写）
const ruleQualities = computed({
    get() {
        const raw = shark.rule?.excludeQualities;
        if (Array.isArray(raw)) return raw.map(Number).filter(v => v >= 1 && v <= 3);
        if (!raw) return [];
        return String(raw).split(/[,，\s]+/).map(Number).filter(v => v >= 1 && v <= 3);
    },
    set(val) {
        // 仅更新本地绑定; 持久化由鲨鱼的保存规则按钮完成
        if (shark.rule) shark.rule.excludeQualities = val;
    },
});

const QUALITY_OPTIONS = [
    { value: 1, label: '普通' },
    { value: 2, label: '精良' },
    { value: 3, label: '史诗' },
];

// ==================== 更新日志 ====================
const versionLogs = ref([
    {
        version: '1.0.0',
        logs: [
            '初版发布：守卫装备管理',
            '按装备heroIndex归属分组显示守卫穿戴',
            '面板支持 品质/部位筛选、三种排序、守卫搜索、单件卸下、一键卸下、背包装备穿戴',
            '新增：一键卸下所有守卫的全部装备',
        ],
    },
]);
const selectedVersion = ref(versionLogs.value[0].version);
const currentVersionLog = computed(
    () => versionLogs.value.find(l => l.version === selectedVersion.value) || versionLogs.value[0]
);
</script>

<template>
  <el-tabs type="card" tab-position="left">
    <!-- ==================== 规则页 ==================== -->
    <el-tab-pane label="规则" :lazy="true">
      <el-form label-width="140px" style="max-width:700px;padding:20px;">
        <el-form-item label="排除装备品质">
          <!-- ✅ 绑定 shark.rule, 由鲨鱼自己的"保存规则"按钮持久化 -->
          <el-select v-model="ruleQualities" multiple
            placeholder="不勾选 = 全部品质参与" style="width: 360px">
            <el-option v-for="q in QUALITY_OPTIONS" :key="q.value"
              :label="q.label" :value="q.value" />
          </el-select>
          <el-text size="small" type="info" style="display:block;margin-top:6px;">
            例: 勾选"普通,精良"则只有史诗装备参与穿戴操作（卸下操作不受此规则影响）。修改后使用鲨鱼的保存规则按钮生效。
          </el-text>
        </el-form-item>
      </el-form>
    </el-tab-pane>

    <!-- ==================== 更新日志页 ==================== -->
    <el-tab-pane label="更新日志" :lazy="true">
      <div style="padding: 20px">
        <el-select v-model="selectedVersion" placeholder="请选择版本"
          style="width: 200px; margin-bottom: 20px">
          <el-option v-for="log in versionLogs" :key="log.version"
            :label="log.version" :value="log.version" />
        </el-select>

        <el-card v-if="currentVersionLog" style="max-width: 800px">
          <template #header>
            <span style="font-size: 16px; font-weight: bold">
              {{ currentVersionLog.version }}
            </span>
          </template>
          <ul style="padding-left: 20px">
            <li v-for="(log, index) in currentVersionLog.logs" :key="index"
              style="margin-bottom: 8px; line-height: 1.5">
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