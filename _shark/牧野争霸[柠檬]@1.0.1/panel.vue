<script setup>
import { inject, onMounted, ref } from 'vue';
import { ElMessage } from 'element-plus';

const shark = inject('shark');

const data = ref({
  signup: '-',
  day: '-',
  step: '-',
  zhenying: 0,
  vt14001: 0,
  userscore: 0,
  familyScore: 0,
  familyRank: '-'
});

const zy_desc = { 1: '西岐', 2: '朝歌' };

const showErrorMessage = (msg) => {
  ElMessage.error({ message: msg || '操作失败', duration: 2000 });
};

async function refresh() {
  const res = await shark.invoke('getShowData', { functionName: 'getStatus' });
  if (res && res.ecode !== 0) {
    showErrorMessage(res.direction);
    return;
  }
  data.value = res;
}

async function doJoin() {
  const res = await shark.invoke('getShowData', { functionName: 'doJoin' });
  if (res?.ecode === 0) {
    ElMessage.success({ message: res.direction, duration: 2000 });
    refresh();
  } else {
    showErrorMessage(res?.direction);
  }
}

onMounted(refresh);
</script>

<template>
  <div>
    <el-card header="牧野争霸状态">
      <el-row>
        <el-col :span="24" style="text-align: right;">
          <el-button @click="refresh">🔄 刷新</el-button>
          <el-button type="primary" @click="doJoin">立即报名</el-button>
        </el-col>
      </el-row>

      <el-descriptions :column="2" border style="margin-top: 12px;">
        <el-descriptions-item label="报名状态">{{ data.signup }}</el-descriptions-item>
        <el-descriptions-item label="活动进度">day {{ data.day }} / step {{ data.step }}</el-descriptions-item>
        <el-descriptions-item label="阵营">{{ zy_desc[data.zhenying] || '-' }}</el-descriptions-item>
        <el-descriptions-item label="玉虚宝玉">{{ data.vt14001 }}</el-descriptions-item>
        <el-descriptions-item label="个人积分">{{ data.userscore }}</el-descriptions-item>
        <el-descriptions-item label="家族积分">{{ data.familyScore }}</el-descriptions-item>
        <el-descriptions-item label="家族排名">{{ data.familyRank }}</el-descriptions-item>
      </el-descriptions>
    </el-card>
  </div>
</template>