<script setup>
import { ref, inject, onMounted, onUnmounted, toRaw } from 'vue';
const shark = inject('shark');
const tipsVisiable = ref(true);
const tipsContent = ref('请稍等...');
const panelData = ref({
  height: '300px',
  data: [],
  columns: [],
  height2: '0px',
  data2: [],
  columns2: [],
  ops: [],
});

let needRefreshTimer = null;

// 启动needRefresh监控
const startNeedRefreshTimer = () => {
  if (needRefreshTimer) {
    clearInterval(needRefreshTimer);
  }
  
  needRefreshTimer = setInterval(async () => {
    try {
      const rst = await shark.invoke('needRefresh');
      if (rst === true) {
        refreshPanel();
      }
    } catch (err) {
      console.error('检查needRefresh时出错:', err);
    }
  }, 5000); // 每5秒检查一次
};

// 停止needRefresh监控
const stopNeedRefreshTimer = () => {
  if (needRefreshTimer) {
    clearInterval(needRefreshTimer);
    needRefreshTimer = null;
  }
};

const refreshPanel = async () => {
  try {
    const data = await shark.invoke('getShowData');
    panelData.value = data;
    tipsVisiable.value = false;
  } catch (err) {
    if (typeof err == 'string') {
      tipsContent.value = err;
    } else if (err && err.errmsg) {
      tipsContent.value = err.errmsg;
    } else {
      tipsContent.value = JSON.stringify(err);
    }
    tipsVisiable.value = true;
  }
};

const onClickOperation = async (opName, data) => {
  const downloads = await shark.invoke('doOp', opName, toRaw(data));
  refreshPanel();
  for (const download of downloads) {
    await shark.invoke('@createDownload', download.fileName, download.fileData);
  }
};

onMounted(() => {
  refreshPanel();
  startNeedRefreshTimer(); // 启动needRefresh监控
});

// 组件卸载时清理定时器
onUnmounted(() => {
  stopNeedRefreshTimer(); // 停止needRefresh监控
});
</script>

<template>
  <el-alert v-if="tipsVisiable" :title="tipsContent" type="warning" :closable="false" center />
  <el-table :data="panelData.data" :height="panelData.height">
    <el-table-column
      v-for="column in panelData.columns"
      :prop="column.key"
      :label="column.name"
      :sortable="column.sortable"
    />
    <el-table-column
      v-if="panelData.data2.length == 0 && panelData.ops.length > 0"
      fixed="right"
      width="60px"
      label="功能"
    >
      <template #default="scope">
        <el-dropdown trigger="click" @command="onClickOperation($event, scope.row)">
          <el-button type="primary" text> 操作 </el-button>
          <template #dropdown>
            <el-dropdown-menu>
              <el-dropdown-item v-for="op of panelData.ops" :command="op">
                {{ op }}
              </el-dropdown-item>
            </el-dropdown-menu>
          </template>
        </el-dropdown>
      </template>
    </el-table-column>
  </el-table>
  <el-table v-if="panelData.data2.length > 0" :data="panelData.data2" :height="panelData.height2">
    <el-table-column
      v-for="column in panelData.columns2"
      :prop="column.key"
      :label="column.name"
      :sortable="column.sortable"
    />
    <el-table-column v-if="panelData.ops.length > 0" fixed="right" width="60px" label="功能">
      <template #default="scope">
        <el-dropdown trigger="click" @command="onClickOperation($event, scope.row)">
          <el-button type="primary" text> 操作 </el-button>
          <template #dropdown>
            <el-dropdown-menu>
              <el-dropdown-item v-for="op of panelData.ops" :command="op">
                {{ op }}
              </el-dropdown-item>
            </el-dropdown-menu>
          </template>
        </el-dropdown>
      </template>
    </el-table-column>
  </el-table>
</template>
