<script setup>
import {ref, inject, onMounted, nextTick,computed} from 'vue';
import {ElMessage, ElMessageBox, ElInput, ElCard, ElSpace} from 'element-plus';

const shark = inject('shark');
const viewName = ref('基础');
const data = ref({
  baseDatas: [],
  pitDatas: [],
  minerDatas: [],
  repDatas: [],
  mengHuanbaseDatas: [],
  dispatchDatas: [],
  menghuanMineDatas: [],
});
const shopItems = ref([]); // 商店项目列表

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

// 添加矿山商店兑换相关数据
const mineShopVisible = ref(false);
const currentShopItem = ref(null);
const currentShopItemId = ref(null); // 用于存储当前选中的具体商品ID
const exchangeCount = ref(1);

// 添加仓库物品出售相关数据
const sellItemVisible = ref(false);
const currentSellItem = ref(null);
const sellItemCount = ref(1);

// 从后端获取商店项目
onMounted(async () => {
  await refreshPanel();
  
  try {
    // 获取商店配置
    const shopConfig = await shark.invoke('@getXmlConfigElement', 'config_addon_m', 'data', 'mineShop', 'pg2');
    
    if (shopConfig && shopConfig.elements) {
      // 转换商店配置为可用格式
      const items = [];
      let pg2Index = 0;
      
      for (const item of shopConfig.elements) {
        // 剔除掉 铜矿山碎片1级
        if (item.attributes.id !== '1300') {
          let name = '';
          
          // 根据ID确定名称
          if (item.attributes.id === '11111') {
            name = '红色招聘券';
          } else if (item.attributes.id === '22222') {
            name = '绿色招聘券';
          } else if (item.attributes.id === '33333') {
            name = '赤晶石';
          } else {
            // 尝试从仓库数据中获取物品名称
            const repItem = data.value.repDatas?.find(rep => rep.id == item.attributes.id);
            if (repItem) {
              name = repItem.name;
            } else {
              // 如果在仓库中没找到，尝试获取所有物品配置来查找名称
              try {
                const mineCfg = await shark.invoke('@getXmlConfigElement', 'config_addon_m', 'data', 'mineCfg');
                const itemsConfig = mineCfg.elements
                    .find((element) => element.name == 'items')
                    .elements.map((element) => element.attributes);
                
                const itemConfig = itemsConfig.find(config => config.id == item.attributes.id);
                name = itemConfig ? itemConfig.name : `物品${item.attributes.id}`;
              } catch (error) {
                name = `物品${item.attributes.id}`;
              }
            }
          }
          
          items.push({
            idx: pg2Index,
            ids: [item.attributes.id],
            max: Number(item.attributes.limitNum) || 999,
            need: Number(item.attributes.daibi),
            name: name,
            id: item.attributes.id // 添加实际ID
          });
        }
        pg2Index++;
      }
      
      shopItems.value = items;
    }
  } catch (error) {
    console.error('获取商店配置失败:', error);
    showErrorMessage('获取商店配置失败');
  }
});

// 获取已兑换数量
const getBoughtCount = (shopItem) => {
  // 检查是否是招聘券
  if (shopItem.ids.includes('11111') || shopItem.ids.includes('22222')) {
    if (shopItem.ids.includes('11111')) {
      return data.value.hongquanExchangeCount || 0;
    } else if (shopItem.ids.includes('22222')) {
      return data.value.lvquanExchangeCount || 0;
    }
  } else {
    // 检查普通商品的兑换记录
    const records = data.value.shopRecords || [];
    let totalBought = 0;
    for (const id of shopItem.ids) {
      let record = null;
      if (id === '33333') {
        record = records.find(r => r.id == 8);
      } else {
        record = records.find(r => r.id == id);
      }
      if (record) {
        totalBought += record.num;
      }
    }
    return totalBought;
  }
  return 0;
};

// 获取最大可兑换数量
const getMaxExchangeCount = (shopItem) => {
  const currentDaibi = data.value.daibi || 0;
  const maxByDaibi = Math.floor(currentDaibi / (shopItem.need || 1));
  const maxByLimit = shopItem.max - getBoughtCount(shopItem);
  return Math.max(0, Math.min(maxByDaibi, maxByLimit));
};

// 打开兑换弹窗
const openExchangeDialog = (shopItem) => {
  currentShopItem.value = shopItem;
  
  // 对于包含多个ID的商品，我们只选择第一个ID作为兑换目标
  // 如果是招聘券，直接使用对应的ID
  if (shopItem.ids.includes('11111')) {
    currentShopItemId.value = '206'; // 红色招聘券对应ID
  } else if (shopItem.ids.includes('22222')) {
    currentShopItemId.value = '207'; // 绿色招聘券对应ID
  } else if (shopItem.ids.includes('33333')){// 赤晶对应ID
    currentShopItemId.value = '8';
  }else {
    // 对于其他商品，使用第一个ID
    currentShopItemId.value = shopItem.ids[0];
  }
  
  exchangeCount.value = 1;
  mineShopVisible.value = true;
};

// 执行兑换操作
const executeExchange = async () => {
  if (!currentShopItem.value) {
    ElMessage.error('请选择要兑换的物品');
    return;
  }
  
  if (exchangeCount.value <= 0) {
    ElMessage.error('兑换数量必须大于0');
    return;
  }
  
  // 这里需要调用后端逻辑进行兑换操作
  try {
    const result = await shark.invoke('mineShopExchange', {
      itemId: currentShopItemId.value,
      count: exchangeCount.value
    });
    
    if (result.success) {
      ElMessage.success(`兑换成功！消耗${currentShopItem.value.need * exchangeCount.value}铂金，获得${currentShopItem.value.name}x${exchangeCount.value}`);
      mineShopVisible.value = false;
      refreshPanel(); // 刷新面板数据
    } else {
      ElMessage.error(result.message || '兑换失败');
    }
  } catch (error) {
    ElMessage.error('兑换失败: ' + error.message);
  }
};

// 计算预期收益
const calculateEarnings = () => {
  if (!currentSellItem.value) return;
  
  // 提取价格数值（去掉货币单位）
  const priceStr = currentSellItem.value.price;
  const priceMatch = priceStr.match(/(\d+)/);
  const price = priceMatch ? parseInt(priceMatch[1]) : 0;
  
  const totalEarnings = price * sellItemCount.value;
  
  // 更新预期收益显示
  setTimeout(() => {
    const earningsElement = document.getElementById('expected-earnings');
    if (earningsElement) {
      earningsElement.textContent = totalEarnings;
    }
  }, 0);
};

// 打开出售弹窗
const openSellItemDialog = (item) => {
  currentSellItem.value = item;
  sellItemCount.value = 1;
  sellItemVisible.value = true;
  calculateEarnings(); // 初始化预期收益
};

// 执行出售操作
const executeSellItem = async () => {
  if (!currentSellItem.value || sellItemCount.value <= 0) {
    ElMessage.error('请选择要出售的物品和数量');
    return;
  }
  
  // 检查数量是否超过库存
  if (sellItemCount.value > currentSellItem.value.count) {
    ElMessage.error('出售数量不能超过库存数量');
    return;
  }
  
  try {
    const result = await shark.invoke('sellRepItem', {
      itemId: currentSellItem.value.id,
      count: sellItemCount.value
    });
    
    if (result.success) {
      ElMessage.success(result.message);
      sellItemVisible.value = false;
      refreshPanel(); // 刷新面板数据
    } else {
      ElMessage.error(result.message || '出售失败');
    }
  } catch (error) {
    ElMessage.error('出售失败: ' + error.message);
  }
};

// 统计数据相关
const statisticsDays = ref(7);
const statisticsData = ref([]);
const statisticsLoading = ref(false);
const selectedItems = ref([]);
const availableItems = ref([]);
const chartRef = ref(null);
const yAxisType = ref('linear'); // 'linear' 或 'log'
let chartInstance = null;

// 主统计视图模式 (table/chart)
const mainViewMode = ref('chart');

// 主统计表格数据
const mainTableData = computed(() => {
  return selectedItems.value.map(name => {
    const row = { name };
    let total = 0;
    for (const day of statisticsData.value) {
      const val = day.items[name] || 0;
      row[day.dayLabel] = val;
      total += val;
    }
    row.total = total;
    return row;
  });
});

// 分类统计视图模式 (table/chart)
const catViewModes = ref({});
// 分类图表实例
const categoryChartInstances = {};
// 分类图表 DOM 引用
const categoryChartRefs = {};

// 设置分类图表引用
const setCategoryChartRef = (el, index) => {
  if (el) {
    categoryChartRefs[index] = el;
    // 当切换到图表模式时渲染
    if ((catViewModes.value[index] || 'chart') === 'chart') {
      renderCategoryChart(index);
    }
  }
};

// 分类道具映射
const categoryMap = {
  '赤晶统计': ['赤晶碎片', '赤晶结晶', '蓝晶碎片'],
  '矿锭统计': ['石矿', '铁矿', '铜矿', '银矿', '金矿', '钛矿', '秘银矿', '精金矿', '财宝币', '白钨矿'],
  '仓库材料统计': ['钉锤', '钉子', '木板', '铁铲', '油漆', '勇气瓶(小)'],
  '矿工碎片统计': [
    '蓝矮人碎片', '黄矮人碎片', '绿矮人碎片', '紫矮人碎片', '红矮人碎片', '白矮人碎片',
    '农小鱼碎片', '农大鳄碎片', '农遥遥碎片', '金矮人碎片', '农小鸿碎片', '轩辕宝碎片',
    '鱼哥碎片', '农壮壮碎片', '农博士碎片', '摇滚工碎片', '实习妹碎片', '嘻哈哥碎片',
    '福爷爷碎片', '福妞妞碎片', '醉汉碎片', '小球星碎片', '小学妹碎片', '万人迷碎片',
    '唐斌碎片', '大土豪碎片', '福奶奶碎片', '福胖胖碎片', '福约翰碎片', '白雪公主碎片',
    '海盗水手碎片', '福舅舅碎片', '海盗船长碎片', '女海盗碎片', '探险家碎片', '金鼠王碎片',
    '神灯碎片', '小忍者碎片', '小红帽碎片', '金鼠公主碎片', '瓦利碎片', '小王子碎片',
    '小公主碎片', '老巫婆碎片', '灰姑娘碎片', '凯尔碎片', '地精碎片', '娃子碎片',
    '精灵女王碎片', '福牛碎片', '爱丽丝碎片', '红女王碎片', '合金猎人碎片', '莉莉娅碎片',
    '阿尔斯碎片', '虎娃碎片', '小发明家碎片', '卡特碎片', '波波碎片', '帕克碎片',
    '卡琳娜碎片', '杨宗保碎片', '穆桂英碎片', '伊娃碎片', '克里斯碎片', '功夫兔碎片',
    '雷霆碎片', '安迪碎片', '瑞克碎片', '闪电碎片', '火凤碎片', '里昂碎片',
    '琼恩碎片', '克莱尔碎片', '格雷碎片', '图拉克碎片', '塔拉碎片', '肯特碎片',
    '尤娜碎片', '楚轩碎片', '艾米莉碎片', '索菲亚碎片', '哈里斯碎片', '祥龙碎片',
    '卡鲁斯碎片', '泰利碎片', '维鲁碎片', '尤利娅碎片', '妮露碎片', '艾科碎片',
    '莱昂特碎片', '幽绫碎片', '泽维尔碎片', '黎华碎片', '森哲夫碎片', '奥拉碎片',
    '星绮碎片', '灵蛇碎片', '小魔法师碎片', '小女巫碎片', '薇薇安碎片', '维克森碎片',
    '芙蕾雅碎片', '提尔碎片', '露比碎片', '皮克碎片', '伊斯特碎片', '诺拉碎片',
    '红雀碎片', '天马碎片', '赤霓碎片', '凯恩碎片', '安娜碎片', '青霄碎片', '凯洛碎片'
  ],
  '矿山碎片统计': [
    '铜矿山碎片1级', '铜矿山碎片2级', '铜矿山碎片3级', '铜矿山碎片4级',
    '银矿山碎片1级', '银矿山碎片2级', '银矿山碎片3级', '银矿山碎片4级',
    '金矿山碎片1级', '金矿山碎片2级', '金矿山碎片3级', '金矿山碎片4级',
    '钛矿山碎片1级', '钛矿山碎片2级', '钛矿山碎片3级', '钛矿山碎片4级',
    '财宝山碎片1级', '财宝山碎片2级', '财宝山碎片3级', '财宝山碎片4级'
  ],
  '技能碎片统计': [
    '职级技能碎片', '寻宝技能碎片', '体力技能碎片', '效率技能碎片', '负重技能碎片',
    '队伍暴击碎片', '队伍闪避碎片', '队伍命中碎片', '队伍韧性碎片', '坚强不屈碎片',
    '暴击技能碎片', '闪避技能碎片', '地精炸弹碎片', '治疗技能碎片', '刺杀技能碎片',
    '战斗技艺碎片', '越战越勇碎片', '护盾技能碎片', '命中技能碎片', '韧性技能碎片',
    '矿山掠夺碎片', '保护资源碎片', '寻宝者碎片', '晶化技能碎片', '队伍晶化碎片',
    '贯通技能碎片', '队伍贯通碎片'
  ]
};

// 按分类组织的统计数据
const categoryStatistics = computed(() => {
  const result = [];
  for (const [categoryName, itemNames] of Object.entries(categoryMap)) {
    const rows = [];
    for (const name of itemNames) {
      const row = { name };
      let total = 0;
      let hasData = false;
      for (const day of statisticsData.value) {
        const val = day.items[name] || 0;
        row[day.dayLabel] = val;
        total += val;
        if (val > 0) hasData = true;
      }
      row.total = total;
      if (hasData) rows.push(row);
    }
    if (rows.length > 0) {
      result.push({ categoryName, items: rows });
    }
  }
  return result;
});

// 渲染分类柱状图
const renderCategoryChart = async (index) => {
  const cat = categoryStatistics.value[index];
  if (!cat || !categoryChartRefs[index]) return;

  await nextTick();
  await new Promise(resolve => setTimeout(resolve, 100));

  let echartsLib;
  try {
    echartsLib = await loadEcharts();
  } catch (error) {
    showErrorMessage('图表库加载失败: ' + error.message);
    return;
  }

  // 销毁旧实例
  if (categoryChartInstances[index]) {
    categoryChartInstances[index].dispose();
  }

  const container = categoryChartRefs[index];
  container.style.width = '100%';
  container.style.height = '400px';

  const chart = echartsLib.init(container);
  categoryChartInstances[index] = chart;

  const days = statisticsData.value.map(d => d.dayLabel);
  const series = cat.items.map(item => ({
    name: item.name,
    type: 'bar',
    label: { show: true, position: 'top' },
    data: days.map(day => item[day] || 0)
  }));

  const option = {
    tooltip: {
      trigger: 'axis',
      axisPointer: { type: 'shadow' }
    },
    legend: {
      data: cat.items.map(i => i.name),
      top: 0,
      type: 'scroll',
      textStyle: { fontSize: 11 }
    },
    grid: {
      left: '3%',
      right: '4%',
      bottom: '3%',
      top: '15%',
      containLabel: true
    },
    xAxis: {
      type: 'category',
      data: days
    },
    yAxis: {
      type: yAxisType.value === 'log' ? 'log' : 'value',
      ...(yAxisType.value === 'log' ? { min: 1 } : {})
    },
    series: series
  };

  chart.setOption(option);
  chart.resize();
  setTimeout(() => chart.resize(), 100);
};

// 查询统计数据
const queryStatistics = async () => {
  statisticsLoading.value = true;
  try {
    const result = await shark.invoke('getStatisticsData', String(statisticsDays.value));
    if (result.code === 0) {
      statisticsData.value = result.data;

      // 合并所有出现过的道具名称
      const itemSet = new Set();
      result.data.forEach(day => {
        Object.keys(day.items).forEach(name => itemSet.add(name));
      });
      availableItems.value = Array.from(itemSet).sort();

      // 默认选中前8个道具（如果未选择过）
      if (selectedItems.value.length === 0 && availableItems.value.length > 0) {
        selectedItems.value = ['炼金石','梦幻水晶','梦幻矿石','梦幻碎片'];
        // selectedItems.value = availableItems.value.slice(0, Math.min(8, availableItems.value.length));
      }

      // 等待 DOM 更新后渲染图表
      await new Promise(resolve => setTimeout(resolve, 200));
      await renderChart();
    } else {
      showErrorMessage(result.message || '查询失败');
    }
  } catch (error) {
    const errorMsg = error?.message || (typeof error === 'string' ? error : JSON.stringify(error));
    showErrorMessage('查询异常: ' + errorMsg);
  } finally {
    statisticsLoading.value = false;
  }
};

// 动态加载线上 echarts
const loadEcharts = () => {
  return new Promise((resolve, reject) => {
    if (window.echarts) {
      resolve(window.echarts);
      return;
    }
    const script = document.createElement('script');
    script.src = 'https://cdn.jsdelivr.net/npm/echarts@5/dist/echarts.min.js';
    script.onload = () => resolve(window.echarts);
    script.onerror = () => reject(new Error('加载 echarts 失败'));
    document.head.appendChild(script);
  });
};

// 渲染柱状图
const renderChart = async () => {
  if (mainViewMode.value !== 'chart') return;

  ElMessage.info({
    message: `开始渲染图表... (数据:${statisticsData.value.length}, 选中:${selectedItems.value.length})`,
    duration: 1500
  });

  if (!chartRef.value) {
    ElMessage.error('图表容器未找到,请确保在统计页面');
    return;
  }

  if (statisticsData.value.length === 0) {
    ElMessage.warning('请先点击"查询数据"获取统计数据');
    return;
  }

  if (selectedItems.value.length === 0) {
    ElMessage.warning('请至少选择一个道具');
    return;
  }

  // 确保 DOM 已更新
  await nextTick();

  // 等待更长时间让容器获得正确尺寸
  await new Promise(resolve => setTimeout(resolve, 300));

  // 再次检查容器
  if (!chartRef.value) {
    ElMessage.error('图表容器仍未找到');
    return;
  }

  let echartsLib;
  try {
    echartsLib = await loadEcharts();
  } catch (error) {
    showErrorMessage('图表库加载失败: ' + error.message);
    return;
  }

  if (chartInstance) {
    chartInstance.dispose();
  }

  // 确保容器有尺寸
  const container = chartRef.value;

  // 强制设置容器尺寸（使用相对单位）
  container.style.width = '100%';
  container.style.height = '60vh';
  container.style.minHeight = '400px';
  container.style.maxHeight = '800px';

  ElMessage.info(`容器尺寸: ${container.offsetWidth}x${container.offsetHeight}`);

  // 等待一帧让样式生效
  await new Promise(resolve => requestAnimationFrame(resolve));

  chartInstance = echartsLib.init(container);

  const days = statisticsData.value.map(d => d.dayLabel);
  const series = selectedItems.value.map(itemName => {
    return {
      name: itemName,
      type: 'bar',
      label: { show: true, position: 'top' },
      data: statisticsData.value.map(day => day.items[itemName] || 0)
    };
  });

  const option = {
    tooltip: {
      trigger: 'axis',
      axisPointer: { type: 'shadow' }
    },
    legend: {
      data: selectedItems.value,
      top: 0,
      type: 'scroll'
    },
    grid: {
      left: '3%',
      right: '4%',
      bottom: '3%',
      top: '12%',
      containLabel: true
    },
    xAxis: {
      type: 'category',
      data: days
    },
    yAxis: {
      type: yAxisType.value === 'log' ? 'log' : 'value',
      // 如果是对数刻度,设置最小值为1(对数不能为0)
      ...(yAxisType.value === 'log' ? { min: 1 } : {})
    },
    series: series
  };

  chartInstance.setOption(option);

  // 立即调用一次 resize
  chartInstance.resize();

  // 多次调用 resize 确保图表正确显示
  setTimeout(() => {
    chartInstance.resize();
  }, 100);

  setTimeout(() => {
    chartInstance.resize();
    ElMessage.success('图表刷新成功');
  }, 300);
};
</script>

<template>
  <el-row>
    <el-col :span="24" style="display: flex; justify-content: center; align-items: flex-end">
      <el-radio-group v-model="viewName">
        <el-radio-button label="基础"/>
        <el-radio-button label="矿工"/>
        <el-radio-button label="矿洞"/>
        <el-radio-button label="梦幻"/>
        <el-radio-button label="仓库"/>
        <el-radio-button label="商店"/>
        <el-radio-button label="统计"/>
      </el-radio-group>
      <el-button text @click="refreshPanel">🔄</el-button>
    </el-col>
  </el-row>

  <el-table v-if="viewName == '基础'" :data="data.baseDatas" style="width: 100%" border>
    <el-table-column prop="name1" label="字段" width="70px"/>
    <el-table-column prop="value1" label="数据"/>
    <el-table-column prop="name2" label="字段" width="70px"/>
    <el-table-column prop="value2" label="数据"/>
  </el-table>

  <el-table v-if="viewName == '矿工'" :data="data.minerDatas" style="width: 100%" border>
    <el-table-column type="expand" width="30px">
      <template #default="props">
        <div style="font-size: 12px; text-align: center">
          <p>血量: {{ props.row.blood }}</p>
          <p>
            负重: {{ props.row.max_load }} &nbsp; 职级: {{ props.row.pk }} &nbsp; 体力:
            {{ props.row.power }} &nbsp; 寻宝: {{ props.row.rate }} &nbsp; 效率:
            {{ props.row.v }}
          </p>

          <p v-if="props.row.skillDes">经典技能: {{ props.row.skillDes }}</p>
          <p v-if="props.row.fireCount">今天解雇次数: {{ props.row.fireCount }}</p>
          <p v-if="props.row.studyEndTime">培训结束时间: {{ props.row.studyEndTime }}</p>

          <p v-if="props.row.dispatchTime">梦幻派遣时间: {{ props.row.dispatchTime }}</p>

          <p v-if="props.row.friendQQ">
            在[{{ props.row.friendUserName }} qq:{{ props.row.friendQQ }} lv:{{
              props.row.friendMineLv
            }}]的经典矿山[{{ props.row.friendPitIndex }}号洞]挖[{{ props.row.outName }}]
          </p>
          <p></p>
          <p v-if="props.row.friendQQ">开始时间: {{ props.row.startTime }}</p>
          <p v-if="props.row.friendQQ">PK时间: {{ props.row.pkTime }}</p>
          <p v-if="props.row.friendQQ">结束时间: {{ props.row.endTime }}</p>
        </div>
      </template>
    </el-table-column>
    <el-table-column prop="minerId" label="ID" width="50px" align="center"/>
    <el-table-column prop="minerName" label="名称" align="center"/>
    <el-table-column prop="fightPower" label="战力" width="65px" align="center" sortable/>
    <el-table-column prop="minerType" label="类型" width="65px" align="center" sortable/>
    <el-table-column prop="minerStatus" label="状态" width="65px" align="center"/>
  </el-table>

  <!-- 招聘列表 -->
  <div v-if="viewName == '矿工' && data.zhaopinDatas && data.zhaopinDatas.length > 0" style="margin-top: 10px;">
    <div style="text-align: center; font-size: 14px; font-weight: bold; margin-bottom: 6px; color: #e6a23c;">📋 当前可招聘矿工 ({{ data.zhaopinDatas.length }}人)</div>
    <el-table :data="data.zhaopinDatas" style="width: 100%" border size="small">
      <el-table-column prop="minerId" label="ID" width="50px" align="center"/>
      <el-table-column prop="minerName" label="名称" align="center"/>
      <el-table-column prop="star" label="星级" width="55px" align="center" sortable/>
      <el-table-column prop="cost" label="招聘费用" align="center"/>
      <el-table-column label="状态" width="70px" align="center">
        <template #default="props">
          <span v-if="props.row.owned" style="color: #67c23a; font-weight: bold;">已招聘</span>
          <span v-else style="color: #909399;">未招聘</span>
        </template>
      </el-table-column>
      <el-table-column prop="skillDes" label="经典技能" align="center"/>
    </el-table>
  </div>
  <div v-if="viewName == '矿工' && (!data.zhaopinDatas || data.zhaopinDatas.length == 0)" style="text-align: center; color: #909399; font-size: 13px; margin-top: 8px;">
    招聘列表为空（暂无可招聘矿工）
  </div>

  <el-table v-if="viewName == '矿洞'" :data="data.pitDatas" style="width: 100%" border>
    <el-table-column type="expand" width="30px">
      <template #default="props">
        <div style="font-size: 12px; text-align: center">
          <p>
            负重: {{ props.row.max_load }} &nbsp; 职级: {{ props.row.pk }} &nbsp; 体力:
            {{ props.row.power }} &nbsp; 寻宝: {{ props.row.rate }} &nbsp; 效率:
            {{ props.row.v }}
          </p>
          <p>
            产出类型: {{ props.row.outName }} &nbsp;&nbsp;&nbsp; 安全卡:
            {{ props.row.useSafeCard }}
          </p>
          <p>拥有者QQ: {{ props.row.qqNum }}</p>
          <p>开始时间: {{ props.row.startTime }}</p>
          <p>PK时间: {{ props.row.pkTime }}</p>
          <p>结束时间: {{ props.row.endTime }}</p>
        </div>
      </template>
    </el-table-column>
    <el-table-column prop="index" label="矿洞" width="50px" align="center"/>
    <el-table-column prop="lv" label="等级" width="50px" align="center"/>
    <el-table-column prop="userName" label="玩家" align="center"/>
    <el-table-column prop="minerName" label="矿工" width="110px" align="center"/>
    <el-table-column prop="outName" label="产出" width="50px" align="center"/>
  </el-table>

  <el-table
      v-if="viewName == '梦幻'"
      :data="data.mengHuanbaseDatas"
      height="120px"
      style="width: 100%"
      border
  >
    <el-table-column prop="name1" label="字段" width="50px"/>
    <el-table-column prop="value1" label="数据" width="50px"/>
    <el-table-column prop="name2" label="字段" width="50px"/>
    <el-table-column prop="value2" label="数据"/>
    <el-table-column prop="name3" label="字段" width="50px"/>
    <el-table-column prop="value3" label="数据"/>
  </el-table>
  <el-tabs v-if="viewName == '梦幻'" id="mine-panel-tabs" type="border-card">
    <el-tab-pane label="派遣列表">
      <el-table :data="data.dispatchDatas" style="width: 100%" border>
        <el-table-column type="expand" width="30px">
          <template #default="props">
            <el-table :data="props.row.minerData" border>
              <el-table-column prop="minerId" label="ID" width="50px" align="center"/>
              <el-table-column prop="minerName" label="名称" width="130px"/>
              <el-table-column prop="blood" label="血量" width="80px" align="center"/>
              <el-table-column prop="minerStatus" label="状态" align="center"/>
            </el-table>
            <div style="font-size: 12px; text-align: center">
              <p>矿山拥有者QQ: {{ props.row.qqNum }}</p>
              <p>矿山结束时间: {{ props.row.mineOverTime }}</p>
              <p>挖矿开始时间: {{ props.row.enterTime }}</p>
              <p>挖矿结束时间: {{ props.row.overTime }}</p>
            </div>
          </template>
        </el-table-column>
        <el-table-column prop="team" label="派遣队伍" width="110px"/>
        <el-table-column prop="mineName" label="矿山类型" width="80px" align="center"/>
        <el-table-column prop="overTime" label="结束时间" align="center"/>
      </el-table>
    </el-tab-pane>
    <el-tab-pane label="矿山列表">
      <el-table :data="data.menghuanMineDatas" style="width: 100%" border>
        <el-table-column type="expand" width="30px">
          <template #default="props">
            <el-table :data="props.row.teamData" border>
              <el-table-column type="expand" width="30px">
                <template #default="props2">
                  <div style="font-size: 12px; text-align: center">
                    <p>矿洞效率: {{ props2.row.holeEff }}</p>
                    <p>挖矿开始时间: {{ props2.row.enterTime }}</p>
                    <p>PK开始时间: {{ props2.row.pkTime }}</p>
                    <p>挖矿结束时间: {{ props2.row.overTime }}</p>
                  </div>
                </template>
              </el-table-column>
              <el-table-column prop="idx" label="洞口" width="50px" align="center"/>
              <el-table-column prop="uin" label="谁的" width="100px" align="center"/>
              <el-table-column prop="minerNames" label="队伍" align="center"/>
            </el-table>
          </template>
        </el-table-column>
        <el-table-column prop="qqNum" label="谁的矿山" width="100px"/>
        <el-table-column prop="mineName" label="矿山类型" width="80px"/>
        <el-table-column prop="mineOverTime" label="结束时间"/>
      </el-table>
    </el-tab-pane>
  </el-tabs>
  <el-table v-if="viewName == '仓库'" :data="data.repDatas" style="width: 100%" border>
    <el-table-column prop="id" label="ID" sortable/>
    <el-table-column prop="name" label="名称" sortable/>
    <el-table-column prop="price" label="价格" sortable/>
    <el-table-column prop="count" label="数量" sortable/>
    <el-table-column label="操作" width="150px">
      <template #default="props">
        <el-button 
          type="primary" 
          size="small" 
          @click="openSellItemDialog(props.row)"
        >
          出售
        </el-button>
      </template>
    </el-table-column>
  </el-table>
  
  <!-- 商店标签页 -->
  <div v-if="viewName == '商店'" style="padding: 20px;">
    <h2 style="margin-bottom: 20px; text-align: center;">💎 矿山商店</h2>
    
    <el-row :gutter="20">
      <el-col :span="24">
        <div style="display: flex; justify-content: space-between; align-items: center; margin-bottom: 20px;">
          <div style="font-size: 16px; font-weight: bold;">
            当前拥有: <span style="color: #e6a23c; font-weight: bold;">{{ data.daibi || 0 }}</span> 铂金
          </div>
          <el-button type="primary" @click="refreshPanel">刷新数据</el-button>
        </div>
      </el-col>
    </el-row>
    
    <el-row :gutter="20">
      <el-col 
        v-for="shopItem in shopItems" 
        :key="shopItem.idx" 
        :span="8"
        style="margin-bottom: 20px;"
      >
        <el-card class="shop-item-card" shadow="hover">
          <template #header>
            <div class="card-header">
              <span class="item-name">{{ shopItem.name }}</span>
            </div>
          </template>
          
          <div class="item-details">
            <div class="detail-row">
              <span class="label">兑换比例:</span>
              <span class="value">铂金x<span style="color: #e6a23c;">{{ shopItem.need }}</span> / 个</span>
            </div>
            
            <div class="detail-row">
              <span class="label">每月/天上限:</span>
              <span class="value">{{ shopItem.max }} 次</span>
            </div>
            
            <div class="detail-row">
              <span class="label">已兑换:</span>
              <span class="value">{{ getBoughtCount(shopItem) }} 次</span>
            </div>
            
            <div class="detail-row">
              <span class="label">剩余可兑换:</span>
              <span class="value" :style="{ color: getMaxExchangeCount(shopItem) > 0 ? '#67c23a' : '#f56c6c' }">
                {{ getMaxExchangeCount(shopItem) }} 次
              </span>
            </div>
          </div>
          
          <div style="text-align: center; margin-top: 15px;">
            <el-button 
              type="primary" 
              size="small" 
              :disabled="getMaxExchangeCount(shopItem) <= 0"
              @click="openExchangeDialog(shopItem)"
            >
              立即兑换
            </el-button>
          </div>
        </el-card>
      </el-col>
    </el-row>
    
    <div v-if="shopItems.length === 0" style="text-align: center; padding: 40px; color: #909399;">
      <p>暂无商店配置</p>
    </div>
  </div>

  <!-- 兑换弹窗 -->
  <el-dialog v-model="mineShopVisible" title="兑换确认" width="400px" center>
    <div v-if="currentShopItem" style="padding: 10px;">
      <div style="text-align: center; margin-bottom: 15px;">
        <h3 style="color: #606266; margin: 0;">{{ currentShopItem.name }}</h3>
      </div>
      
      <div class="exchange-info">
        <p><strong>兑换比例:</strong> 铂金x<span style="color: #e6a23c;">{{ currentShopItem.need }}</span> / 个</p>
        <p><strong>当前拥有:</strong> <span style="color: #e6a23c;">{{ data.daibi || 0 }}</span> 铂金</p>
        <p><strong>本次兑换需要:</strong> <span style="color: #e6a23c;">{{ (currentShopItem.need || 0) * exchangeCount }}</span> 铂金</p>
        <p><strong>每月/天最多兑换:</strong> {{ currentShopItem.max }} 次</p>
        <p><strong>已兑换:</strong> {{ getBoughtCount(currentShopItem) }} 次</p>
        <p><strong>剩余可兑换:</strong> <span :style="{ color: getMaxExchangeCount(currentShopItem) > 0 ? '#67c23a' : '#f56c6c' }">{{ getMaxExchangeCount(currentShopItem) }}</span> 次</p>
      </div>
      
      <div style="margin: 20px 0;">
        <label style="display: block; margin-bottom: 8px;">兑换数量:</label>
        <el-input-number 
          v-model="exchangeCount" 
          :min="1" 
          :max="getMaxExchangeCount(currentShopItem)"
          :precision="0"
          style="width: 100%;"
        />
        <div style="margin-top: 8px; font-size: 12px; color: #909399;">
          最多可兑换 {{ getMaxExchangeCount(currentShopItem) }} 次
        </div>
      </div>
    </div>
    
    <template #footer>
      <span class="dialog-footer">
        <el-button @click="mineShopVisible = false">取消</el-button>
        <el-button 
          type="primary" 
          @click="executeExchange"
          :disabled="getMaxExchangeCount(currentShopItem) <= 0"
        >
          确定兑换
        </el-button>
      </span>
    </template>
  </el-dialog>

  <!-- 出售仓库物品弹窗 -->
  <el-dialog v-model="sellItemVisible" title="出售仓库物品" width="400px" center>
    <div v-if="currentSellItem" style="padding: 10px;">
      <div style="text-align: center; margin-bottom: 15px;">
        <h3 style="color: #606266; margin: 0;">{{ currentSellItem.name }}</h3>
      </div>
      
      <div class="sell-info">
        <p><strong>当前拥有:</strong> <span style="color: #e6a23c;">{{ currentSellItem.count }}</span> 个</p>
        <p><strong>单个售价:</strong> <span style="color: #e6a23c;">{{ currentSellItem.price }}</span></p>
        <p><strong>预计获得:</strong> <span style="color: #e6a23c;">{{ currentSellItem.price.replace(/[^\d]/g, '') * sellItemCount }}</span></p>
      </div>
      
      <div style="margin: 20px 0;">
        <label style="display: block; margin-bottom: 8px;">出售数量:</label>
        <el-input-number 
          v-model="sellItemCount" 
          :min="1" 
          :max="currentSellItem.count"
          :precision="0"
          style="width: 100%;"
          @change="calculateEarnings"
        />
        <div style="margin-top: 8px; font-size: 12px; color: #909399;">
          最多可出售 {{ currentSellItem.count }} 个
        </div>
      </div>
    </div>
    
    <template #footer>
      <span class="dialog-footer">
        <el-button @click="sellItemVisible = false">取消</el-button>
        <el-button 
          type="primary" 
          @click="executeSellItem"
          :disabled="!currentSellItem || sellItemCount <= 0"
        >
          确定出售
        </el-button>
      </span>
    </template>
  </el-dialog>

  <!-- 统计页面 -->
  <div v-if="viewName == '统计'" key="statistics">
    <el-card class="data-card" shadow="hover">
      <template #header>
        <div class="card-header-actions">
          <span class="card-title">收获统计</span>
        </div>
      </template>

      <div class="statistics-controls">
        <el-form :inline="true" size="small">
          <el-form-item label="对比天数">
            <el-select v-model="statisticsDays" style="width: 120px">
              <el-option label="最近2天" :value="2" />
              <el-option label="最近3天" :value="3" />
              <el-option label="最近7天" :value="7" />
              <el-option label="最近15天" :value="15" />
              <el-option label="最近30天" :value="30" />
            </el-select>
          </el-form-item>
          <el-form-item label="Y轴类型">
            <el-select v-model="yAxisType" style="width: 120px">
              <el-option label="普通刻度" value="linear" />
              <el-option label="对数刻度" value="log" />
            </el-select>
          </el-form-item>
          <el-form-item>
            <el-button type="primary" @click="queryStatistics" :loading="statisticsLoading">
              查询数据
            </el-button>
          </el-form-item>
        </el-form>

        <div v-if="availableItems.length > 0" class="item-selector">
          <el-form :inline="true" size="small">
            <el-form-item label="选择道具">
              <el-select
                  v-model="selectedItems"
                  multiple
                  collapse-tags
                  collapse-tags-tooltip
                  placeholder="请选择要统计的道具"
                  style="width: 320px"
              >
                <el-option
                    v-for="item in availableItems"
                    :key="item"
                    :label="item"
                    :value="item"
                />
              </el-select>
            </el-form-item>
            <el-form-item>
              <el-button type="success" size="small" @click="renderChart">
                刷新图表
              </el-button>
            </el-form-item>
          </el-form>
        </div>
      </div>

      <div v-if="statisticsData.length > 0" class="main-view-toggle">
        <el-radio-group v-model="mainViewMode" size="small" @change="val => val === 'chart' && renderChart()">
          <el-radio-button label="table">表格</el-radio-button>
          <el-radio-button label="chart">柱状图</el-radio-button>
        </el-radio-group>
      </div>

      <!-- 主统计表格视图 -->
      <el-table
          v-if="mainViewMode === 'table' && statisticsData.length > 0"
          :data="mainTableData"
          size="small"
          class="main-table"
          border
      >
        <el-table-column prop="name" label="道具" min-width="120" fixed />
        <el-table-column
            v-for="day in statisticsData"
            :key="day.dayLabel"
            :prop="day.dayLabel"
            :label="day.dayLabel"
            min-width="90"
            align="center"
        />
        <el-table-column prop="total" label="合计" min-width="80" align="center" sortable fixed="right" />
      </el-table>

      <!-- 主统计柱状图视图 -->
      <div v-show="mainViewMode === 'chart' && statisticsData.length > 0" ref="chartRef" class="statistics-chart"></div>
      <el-empty v-if="statisticsData.length === 0" description="请选择天数并点击查询" />

      <!-- 分类统计 -->
      <div v-if="statisticsData.length > 0" class="category-statistics">
        <div v-for="(cat, index) in categoryStatistics" :key="cat.categoryName" class="category-card-wrapper">
          <el-card class="category-card" shadow="hover">
            <template #header>
              <div class="category-header">
                <span class="card-title">{{ cat.categoryName }}</span>
                <el-radio-group v-model="catViewModes[index]" size="small" class="view-mode-toggle">
                  <el-radio-button label="table">表格</el-radio-button>
                  <el-radio-button label="chart">柱状图</el-radio-button>
                </el-radio-group>
              </div>
            </template>

            <!-- 表格视图 -->
            <el-table
                v-if="(catViewModes[index] || 'chart') === 'table'"
                :data="cat.items"
                size="small"
                class="category-table"
                border
            >
              <el-table-column prop="name" label="道具" min-width="120" fixed />
              <el-table-column
                  v-for="day in statisticsData"
                  :key="day.dayLabel"
                  :prop="day.dayLabel"
                  :label="day.dayLabel"
                  min-width="90"
                  align="center"
              />
              <el-table-column prop="total" label="合计" min-width="80" align="center" sortable fixed="right" />
            </el-table>

            <!-- 柱状图视图 -->
            <div
                v-else
                :ref="el => setCategoryChartRef(el, index)"
                class="category-chart"
            ></div>
          </el-card>
        </div>
      </div>
    </el-card>
  </div>
</template>

<style>
#mine-panel-tabs > .ep-tabs__content {
  padding: 0px;
  margin: 0px;
  width: 100%;
}

.shop-item-card {
  border-radius: 8px;
  transition: all 0.3s;
}

.shop-item-card:hover {
  transform: translateY(-5px);
  box-shadow: 0 8px 16px rgba(0,0,0,0.1) !important;
}

.card-header {
  display: flex;
  justify-content: space-between;
  align-items: center;
}

.item-name {
  font-weight: bold;
  color: #303133;
  font-size: 16px;
}

.item-details {
  padding: 10px 0;
}

.detail-row {
  display: flex;
  justify-content: space-between;
  padding: 5px 0;
  font-size: 14px;
}

.detail-row .label {
  color: #909399;
}

.detail-row .value {
  color: #606266;
  font-weight: 500;
}

.exchange-info {
  background-color: #f5f7fa;
  padding: 15px;
  border-radius: 4px;
  margin-bottom: 15px;
}

.exchange-info p {
  margin: 5px 0;
  font-size: 14px;
}

.dialog-footer {
  display: flex;
  justify-content: space-between;
}

.card-header-actions {
  display: flex;
  justify-content: space-between;
  align-items: center;
}

.card-title {
  font-weight: 600;
  font-size: 16px;
  color: #2c3e50;
}

.statistics-controls {
  padding: 10px 0;
  margin-bottom: 10px;
  border-bottom: 1px solid rgba(0, 0, 0, 0.1);
}

.item-selector {
  margin-top: 10px;
}

.statistics-chart {
  width: 100%;
  height: 60vh; /* 视口高度的60% */
  min-height: 400px;
  max-height: 800px;
  margin-top: 10px;
  display: block;
}

.category-statistics {
  margin-top: 20px;
}

.category-card-wrapper {
  margin-bottom: 15px;
}

.category-card {
  border-radius: 12px;
  overflow: hidden;
  background: rgba(255, 255, 255, 0.98);
}

.category-table {
  font-size: 13px;
}

.category-table :deep(.el-table__header th) {
  background: linear-gradient(135deg, #667eea 0%, #764ba2 100%);
  color: white;
  font-weight: 600;
}

.category-header {
  display: flex;
  justify-content: space-between;
  align-items: center;
}

.view-mode-toggle {
  margin-left: 10px;
}

.category-chart {
  width: 100%;
  height: 400px;
}

.main-view-toggle {
  margin-top: 10px;
  margin-bottom: 10px;
  display: flex;
  justify-content: flex-end;
}

.main-table {
  font-size: 13px;
  margin-top: 10px;
}

.main-table :deep(.el-table__header th) {
  background: linear-gradient(135deg, #667eea 0%, #764ba2 100%);
  color: white;
  font-weight: 600;
}
</style>