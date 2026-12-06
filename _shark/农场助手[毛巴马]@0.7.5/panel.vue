<script setup>
import { ref, inject, onMounted } from 'vue';
import { ElMessage } from 'element-plus';

const shark = inject('shark');


const activeModule = ref('farm');
const gardenViewName = ref('基础');
const gardenData = ref(null);
const expandedLandRows = ref([]);
const vipLandData = ref([]);
const jieqiData = ref(null);
const jieqiViewName = ref('订单');
const xiaoxianData = ref(null);
const refreshXiaoxianTarget = ref(92004);

const landData = ref([]);
const refreshPanel = async () => {
  // 一次性加载所有模块数据
  try {
    const showData = await shark.invoke('getShowData');
    if (showData) { landData.value = showData; }
  } catch (e) { }
  try {
    gardenData.value = await shark.invoke('getGardenShowData');
  } catch (e) { }
  try {
    vipLandData.value = await shark.invoke('getVipShowData');
  } catch (e) { }
  try { jieqiData.value = await shark.invoke('getJieqiShowData'); } catch (e) {}
  try { xiaoxianData.value = await shark.invoke('getXiaoxianShowData'); } catch (e) {}
};

async function refreshJieqi() {
  try { jieqiData.value = await shark.invoke('getJieqiShowData'); } catch (e) {}
}

async function refreshXiaoxianFn() {
  try {
    await shark.invoke('refreshXiaoxian', { targetId: refreshXiaoxianTarget.value });
    xiaoxianData.value = await shark.invoke('getXiaoxianShowData');
  } catch (e) {}
}
const pollGarden = async () => {
  while (!gardenData.value) {
    await new Promise(r => setTimeout(r, 1000));
    try {
      gardenData.value = await shark.invoke('getGardenShowData');
    } catch (e) { }
  }
};
onMounted(async () => {
  await refreshPanel();
  pollGarden();
});

const input_kw = ref('');
const onClickSearchCrop = async () => {
  if (input_kw.value != '') {
    const crops = await shark.invoke('searchCrop', input_kw.value);
    const s_result = crops.map(cit => cit.name + ': ' + cit.id);
    ElMessage({
      showClose: true,
      dangerouslyUseHTMLString: true,
      message: s_result.length > 0 ? '' + s_result.join('<br>') : '查询无果!',
      type: 'primary',
      duration: 3000,
    });
  }
};

const onClickRefreshShop = async () => {
  const errmsg = await shark.invoke('refreshShop');
  if (errmsg) {
    ElMessage.error({ message: errmsg, duration: 2000 });
    return;
  }
  await refreshPanel();
};

const handleCommand = async (command, row) => {
  if (command == 'exchange') {
    const errmsg = await shark.invoke('shopExchange', row.no);
    if (errmsg) {
      ElMessage.error({ message: errmsg, duration: 2000 });
      return;
    }
    await refreshPanel();
  }
};
</script>

<template>
  <el-radio-group v-model="activeModule" style="margin-bottom: 8px">
    <el-radio-button label="farm">🌾 农场种植</el-radio-button>
    <el-radio-button label="garden">🌸 VIP花园</el-radio-button>
    <el-radio-button label="vip">🌱 VIP普通种植</el-radio-button>
    <el-radio-button label="jieqi">☀️ 节气系统</el-radio-button>
    <el-radio-button label="xiaoxian">🧚 小仙</el-radio-button>
  </el-radio-group>

  <template v-if="activeModule === 'farm'">
    <el-form-item>
      <el-input v-model="input_kw" style="width: 280px" clearable placeholder="id或名称(多个用,分隔)" />
      <el-button type="primary" plain @click="onClickSearchCrop">查询种子</el-button>
    </el-form-item>
    <el-table :data="landData" style="width: 100%" border>
      <el-table-column align="center" prop="id" label="土地" width=50 />
      <el-table-column align="center" prop="level" label="等级" width=50 />
      <el-table-column header-align="center" prop="crop" label="种子" />
      <el-table-column align="center" prop="season" label="季数" width=50 />
      <el-table-column header-align="center" prop="status" label="阶段状态" />
      <el-table-column align="center" prop="fertilize" label="施肥状态" width="65">
        <template #default="scope">
          <el-text v-if="scope?.row?.fertilize" size="small" type="success">{{ scope?.row?.fertilize }}</el-text>
          <el-text v-else size="small" type="info">-</el-text>
        </template>
      </el-table-column>
    </el-table>
  </template>

  
<template v-if="activeModule === 'garden'">
    <el-row>
      <el-col :span="24" style="display: flex; justify-content: center; align-items: flex-end">
        <el-radio-group v-model="gardenViewName">
          <el-radio-button label="基础" />
          <el-radio-button label="土地" />
          <el-radio-button label="花园" />
          <el-radio-button label="仓库" />
          <el-radio-button label="工具" />
          <el-radio-button label="商店" />
        </el-radio-group>
        <el-button text @click="refreshPanel">🔄</el-button>
      </el-col>
    </el-row>

    <!-- 基础 -->
    <el-table v-if="gardenViewName == '基础'" :data="(gardenData?.baseDatas ?? [])" style="width: 100%" border>
      <el-table-column prop="name1" label="字段" />
      <el-table-column prop="value1" label="数据" />
      <el-table-column prop="name2" label="字段" />
      <el-table-column prop="value2" label="数据" />
    </el-table>

    <!-- 土地 -->
    <el-table v-if="gardenViewName == '土地'" :data="(gardenData?.landDatas ?? [])" style="width: 100%" border row-key="index" :expand-row-keys="expandedLandRows" @expand-change="(row, expandedRows) => { expandedLandRows.value = expandedRows.map(r => r.index); }">
      <el-table-column type="expand" width="30px">
        <template #default="props">
          <div style="text-align: center">
            <el-text>药水冷却时间: {{ props.row.tool_time }}</el-text>
            <br />
            <el-text>作物收获时间: {{ props.row.harvest }}</el-text>
          </div>
        </template>
      </el-table-column>
      <el-table-column prop="index" label="土地" />
      <el-table-column prop="name" label="作物" />
      <el-table-column prop="ml" label="魅力值" />
      <el-table-column prop="sum_tool" label="变异次数" />
    </el-table>

    <!-- 花园 -->
    <el-table v-if="gardenViewName == '花园'" :data="(gardenData?.gardenDatas ?? [])" style="width: 100%" border>
      <el-table-column prop="index" label="花盆" />
      <el-table-column prop="name" label="作物" />
      <el-table-column prop="ml" label="魅力值" />
      <el-table-column prop="price" label="售价" />
    </el-table>

    <!-- 仓库 -->
    <el-table v-if="gardenViewName == '仓库'" :data="(gardenData?.repDatas ?? [])" style="width: 100%" border>
      <el-table-column prop="name" label="作物" />
      <el-table-column prop="ml" label="魅力值" />
      <el-table-column prop="price" label="售价" />
    </el-table>

    <!-- 工具 -->
    <el-table v-if="gardenViewName == '工具'" :data="(gardenData?.toolDatas ?? [])" style="width: 100%" border>
      <el-table-column prop="name" label="工具" />
      <el-table-column prop="price" label="价格" />
      <el-table-column prop="count" label="数量" />
    </el-table>

    <!-- 商店 -->
    <template v-if="gardenViewName == '商店'">
      <el-row>
        <el-col :span="24" style="text-align: center">
          <el-button type="success" @click="onClickRefreshShop">免费刷新</el-button>
        </el-col>
      </el-row>
      <el-table :data="(gardenData?.shopDatas ?? [])" style="width: 100%" border>
        <el-table-column prop="name" label="道具" />
        <el-table-column prop="price" label="价格" />
        <el-table-column prop="status" label="状态" />
        <el-table-column fixed="right" label="功能" width="70px">
          <template #default="scope">
            <el-dropdown trigger="click" @command="handleCommand($event, scope.row)">
              <el-button type="primary" text>操作</el-button>
              <template #dropdown>
                <el-dropdown-menu>
                  <el-dropdown-item :disabled="scope.row.status == 1" command="exchange">兑换</el-dropdown-item>
                </el-dropdown-menu>
              </template>
            </el-dropdown>
          </template>
        </el-table-column>
      </el-table>
    </template>
  </template>

<template v-if="activeModule === 'vip'">
    <div style="display:flex; justify-content:flex-end; margin-bottom:8px">
      <el-button type="primary" plain @click="refreshPanel">🔄 刷新</el-button>
    </div>
    <el-table :data="vipLandData" style="width: 100%" border>
      <el-table-column align="center" prop="id" label="VIP土地" width="70" />
      <el-table-column align="center" prop="level" label="等级" width="50" />
      <el-table-column align="center" prop="crop" label="作物" />
      <el-table-column align="center" prop="status" label="状态" />
    </el-table>
  </template>

<template v-if="activeModule === 'jieqi'">
    <div style="display:flex; justify-content:flex-end; margin-bottom:8px">
      <el-button type="primary" plain @click="refreshJieqi">🔄 刷新</el-button>
    </div>
    <el-text>阳光值: {{ jieqiData?.sun ?? '--' }}</el-text>&nbsp;&nbsp;
    <el-text>节气点: {{ jieqiData?.jieqidian ?? '--' }}</el-text>&nbsp;&nbsp;
    <el-text>向日葵积分: {{ jieqiData?.score ?? '--' }}</el-text><br/>
    <el-text>特殊订单: {{ jieqiData?.specialcount ?? 0 }}/{{ jieqiData?.totalspecial ?? 12 }}</el-text>&nbsp;&nbsp;
    <el-text>已提交: {{ jieqiData?.finishcount ?? 0 }}/100</el-text>

    <el-row style="margin-top:8px">
      <el-col :span="24" style="display:flex; justify-content:center">
        <el-radio-group v-model="jieqiViewName">
          <el-radio-button label="订单" />
          <el-radio-button label="商店" />
          <el-radio-button label="技能" />
        </el-radio-group>
      </el-col>
    </el-row>

    <!-- 订单表 -->
    <el-table v-if="jieqiViewName === '订单'" :data="jieqiData?.orderData ?? []" style="width:100%" border>
      <el-table-column prop="id" label="序号" width="50" />
      <el-table-column prop="crop" label="需求作物" />
      <el-table-column prop="status" label="状态" width="120" />
      <el-table-column prop="ratio" label="光比例" width="70" />
      <el-table-column prop="inventory" label="库存" width="70" />
      <el-table-column prop="reward" label="奖励" />
    </el-table>

    <!-- 商店表 -->
    <el-table v-if="jieqiViewName === '商店'" :data="jieqiData?.toolData ?? []" style="width:100%" border>
      <el-table-column prop="id" label="序号" width="50" />
      <el-table-column prop="name" label="道具" />
      <el-table-column prop="price" label="价格(阳光值)" width="110" />
      <el-table-column prop="excnum" label="已兑/上限" width="90" />
    </el-table>

    <!-- 技能表 -->
    <el-table v-if="jieqiViewName === '技能'" :data="jieqiData?.skillData ?? []" style="width:100%" border>
      <el-table-column prop="id" label="序号" width="50" />
      <el-table-column prop="name" label="技能名" width="80" />
      <el-table-column prop="level" label="等级" width="160" />
      <el-table-column prop="buff" label="效果" />
    </el-table>
  </template>

<template v-if="activeModule === 'xiaoxian'">
    <div style="display:flex; justify-content:flex-end; margin-bottom:8px">
      <el-button type="primary" plain @click="refreshPanel">🔄 刷新</el-button>
    </div>
    <el-descriptions v-if="xiaoxianData?.info" :column="2" size="small" border>
      <el-descriptions-item label="小仙名称">{{ xiaoxianData.info.name }}</el-descriptions-item>
      <el-descriptions-item label="小仙等级">{{ xiaoxianData.info.lv }}</el-descriptions-item>
      <el-descriptions-item label="小仙加成">{{ xiaoxianData.info.rate }}</el-descriptions-item>
      <el-descriptions-item label="到期时间">{{ xiaoxianData.info.validTime }}</el-descriptions-item>
    </el-descriptions>
    <el-table :data="xiaoxianData?.tableData ?? []" style="width:100%; margin-top:8px" border>
      <el-table-column prop="name" label="名称" width="100" />
      <el-table-column prop="lv" label="星级" width="200">
        <template #default="scope">
          <el-text v-for="i in scope.row.lv" :key="i">⭐</el-text>
        </template>
      </el-table-column>
      <el-table-column prop="rate" label="加成" />
    </el-table>

    <el-row :gutter="20" style="margin-top:16px">
      <el-col :span="8">
        <el-button type="primary" style="width:100%" @click="refreshXiaoxianFn">刷小仙</el-button>
      </el-col>
      <el-col :span="16">
        <el-select v-model="refreshXiaoxianTarget" style="width:100%">
          <el-option label="小仙女" :value="92001" />
          <el-option label="土地公" :value="92002" />
          <el-option label="财神爷" :value="92003" />
          <el-option label="仙皇" :value="92004" />
        </el-select>
      </el-col>
    </el-row>
  </template>
</template>



