<script setup>
import { ref, inject, onMounted } from 'vue';
import { ElMessage } from 'element-plus';
const shark = inject('shark');
const viewName = ref('基础');
const data = ref({
  activityDatas: [],
});
const showErrorMessage = (message) => {
  ElMessage.error({
    message: message,
    duration: 2000,
  });
};
const refreshPanel = async () => {
  // 调用handle的方法获取数据
  const showData = await shark.invoke('getShowData');
  if (!showData) {
    showErrorMessage(`还未同步数据, 稍后再刷新试试!`);
    return;
  }
  data.value = showData;
};

onMounted(refreshPanel);
</script>

<template>
  <el-row>
    <el-col :span="24" style="display: flex; justify-content: center; align-items: flex-end">
      <el-radio-group v-model="viewName">
        <el-radio-button label="基础" />
      </el-radio-group>
      <el-button text @click="refreshPanel">🔄</el-button>
    </el-col>
  </el-row>
  <el-table v-if="viewName == '基础'" :data="data.activityDatas" style="width: 100%" border>
    <el-table-column prop="name" label="名称" sortable />
    <el-table-column prop="id" label="ID" sortable width="180px" />
    <el-table-column prop="status" label="状态" sortable width="80px" />
  </el-table>
</template>
<style></style>
