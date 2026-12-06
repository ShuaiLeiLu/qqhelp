<script setup>
import {ref, inject, onMounted, nextTick, triggerRef, onUnmounted, computed} from "vue";
import {ElMessage, ElMessageBox} from "element-plus";

const shark = inject("shark");
const data = ref({
  planting: {
    tableData: [],
  },
});

const loading = ref(false);

// 格式化时间为 HH:MM:SS 格式
const formatTime = (seconds) => {
  // 处理无效值或负数
  if (isNaN(seconds) || seconds < 0) {
    seconds = 0;
  }

  const hours = Math.floor(seconds / 3600);
  const minutes = Math.floor((seconds % 3600) / 60);
  const secs = Math.floor(seconds % 60);
  return `${hours.toString().padStart(2, '0')}:${minutes.toString().padStart(2, '0')}:${secs.toString().padStart(2, '0')}`;
};

// 定时器引用
let timer = null;

// 启动定时器，每秒更新一次时间显示
const startTimer = () => {
  clearInterval(timer);
  timer = setInterval(() => {
    // 减少每个时间值1秒
    if (data.value?.planting?.tableData) {
      data.value.planting.tableData = data.value.planting.tableData.map(item => {
        const newTime = Math.max(0, (item._rawTime || item.time) - 1);
        return {
          ...item,
          _rawTime: newTime,
          time: formatTime(newTime)
        };
      });
    }
  }, 1000); // 每秒更新一次
};

const showErrorMessage = (message) => {
  ElMessage.error({
    message: message,
    duration: 2000,
  });
};

const refreshPanel = async () => {
  try {
    // 调用handle的方法获取数据
    loading.value = true;
    const showData = await shark.invoke("getShowData");
    if (!showData) {
      showErrorMessage(`还未同步数据, 稍后再刷新试试!`);
      return;
    }
    // 处理时间格式
    if (showData && showData?.planting?.tableData) {
      showData.planting.tableData = showData.planting.tableData.map(item => ({
        ...item,
        _rawTime: item.time,
        time: formatTime(item.time)
      }));
    }
    // 启动定时器
    startTimer();

    data.value = showData;

    loading.value = false;


  } catch (error) {
    loading.value = false;
  }
};

function tableRowClassName({rowIndex}) {
  return rowIndex % 2 === 1
      ? "custom-stripe-row-singular"
      : "custom-stripe-row-odd";
}

const update = async (btn, landId) => {
  if (btn.endsWith('InAnInstant')) {
    ElMessageBox.confirm(
        '确定要使用有机化肥秒熟作物吗?',
        '提示',
        {
          confirmButtonText: '确定',
          cancelButtonText: '取消',
          type: 'warning',
        }
    ).then(async () => {
      await shark.invoke('update', btn, landId);
      await refreshPanel();
    }).catch(() => {
      ElMessage({
        type: 'info',
        message: '已取消有机化肥秒熟作物',
      });
    })
  }
}

const eradicate = async (btn, landId) => {
  ElMessageBox.confirm(
      '确定要铲除作物吗?',
      '提示',
      {
        confirmButtonText: '确定',
        cancelButtonText: '取消',
        type: 'warning',
      }
  ).then(async () => {
    await shark.invoke('eradicate', btn, landId);
    await refreshPanel();
  }).catch(() => {
    ElMessage({
      type: 'info',
      message: '已取消铲除作物',
    });
  })
}

const eradicateTimeCrop = async (btn) => {
  try {
    // 创建土地选择选项（全部 + 1-30）
    const landOptions = [{label: '全部', value: 'all'}];
    for (let i = 1; i <= 30; i++) {
      landOptions.push({label: `第${i}块`, value: i});
    }

    const landSelectHtml = `
      <div style="margin-bottom: 10px;">请选择要${btn}的土地：</div>
      <select id="landSelect" style="width: 100%; padding: 8px; border: 1px solid #dcdfe6; border-radius: 4px;">
        ${landOptions.map(opt => `<option value="${opt.value}">${opt.label}</option>`).join('')}
      </select>
    `;

    await ElMessageBox.confirm(
        landSelectHtml,
        `${btn}时光作物`,
        {
          confirmButtonText: '确定',
          cancelButtonText: '取消',
          type: 'warning',
          dangerouslyUseHTMLString: true,
          customClass: 'land-select-dialog'
        }
    );

    // 点击确定后获取选中的值
    const selectElement = document.getElementById('landSelect');
    const selectedValue = selectElement ? selectElement.value : null;

    if (!selectedValue) {
      ElMessage({
        type: 'warning',
        message: '未选择土地',
      });
      return;
    }
    if (btn === '铲除') {
      if (selectedValue === 'all') {
        // 选择全部，不传landId参数
        await shark.invoke('eradicate', 'sg');
      } else {
        // 选择具体地块，传入地块编号
        await shark.invoke('eradicate', 'sg', parseInt(selectedValue));
      }
    } else {
      if (selectedValue === 'all') {
        // 选择全部，不传landId参数
        await shark.invoke('cookedInSeconds');
      } else {
        // 选择具体地块，传入地块编号
        await shark.invoke('cookedInSeconds', parseInt(selectedValue));
      }
    }


    await refreshPanel();

    ElMessage({
      type: 'success',
      message: selectedValue === 'all' ? `已${btn}全部时光作物` : `已${btn}第${selectedValue}块时光作物`,
    });
  } catch (error) {
    // 用户点击取消按钮
    ElMessage({
      type: 'info',
      message: `已取消${btn}时光作物`,
    });
  }
}


onMounted(() => {
  refreshPanel();
});

onUnmounted(() => {
  clearInterval(timer);
});
</script>

<template>
  <div class="farm-collection-panel">
    <el-skeleton :rows="10" animated v-if="loading"/>
    <el-divider content-position="left">
      <el-text>▶ 农场土地</el-text>
    </el-divider>
    <el-table
        :data="data.planting.tableData"
        :row-class-name="tableRowClassName"
        style="width: 100%"
        :default-sort="{prop: 'time', order: 'descending'}"
    >
      <el-table-column prop="lanId" label="土地"/>
      <el-table-column prop="level" label="等级"/>
      <el-table-column prop="cName" label="作物"/>
      <el-table-column label="状态">
        <template #default="scope">
          {{ scope.row.nextText }}{{ scope.row.time }}
        </template>
      </el-table-column>
      <el-table-column label="操作" width="150px">
        <template #default="props">
          <el-button
              type="primary"
              size="small"
              @click="update('cookedInAnInstant', props.row.lanId)"
          >
            秒熟
          </el-button>
          <el-button
              type="primary"
              size="small"
              @click="eradicate('nc', props.row.lanId)"
          >
            铲除
          </el-button>
        </template>
      </el-table-column>
    </el-table>
    <div style="display: flex; gap: 10px; margin-top: 15px; flex-wrap: wrap;">
      <el-button
          type="primary"
          size="small"
          @click="update('allCookedInAnInstant')"
      >
        一键秒熟农场作物
      </el-button>
      <el-button
          type="primary"
          size="small"
          @click="eradicate('nc')"
      >
        一键铲除农场作物
      </el-button>
      <el-button
          type="success"
          size="small"
          @click="eradicateTimeCrop('铲除')"
      >
        铲除时光作物
      </el-button>
      <el-button
          type="success"
          size="small"
          @click="eradicateTimeCrop('秒熟')"
      >
        秒熟时光作物
      </el-button>
    </div>
  </div>
</template>

<style>
/*!* 通用样式 *!
.farm-collection-panel {
  font-size: 12px;
  color: #666;
  !* 背景图片样式 - 可通过外链 URL 自定义 *!
  background-image: url('https://gips2.baidu.com/it/u=4147599185,1433493596&fm=3074&app=3074&f=PNG?w=2560&h=1440'); !* 替换为你的图片 URL *!
  background-size: cover; !* cover: 覆盖整个面板 | contain: 完整显示图片 | 100% 100%: 拉伸填充 *!
  background-position: center; !* center, top, bottom, left, right 或具体坐标 *!
  background-repeat: no-repeat; !* no-repeat: 不重复 | repeat: 重复平铺 *!
  background-attachment: fixed; !* fixed: 固定背景 | scroll: 随内容滚动 *!
}*/
</style>