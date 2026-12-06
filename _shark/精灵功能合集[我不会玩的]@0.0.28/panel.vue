<script setup>
import { inject, onMounted, ref } from "vue";
import { ElMessage, ElMessageBox } from "element-plus";

const shark = inject("shark");
const panelContainerRef = ref(null);
const activeTab = ref("sprites");
const loading = ref(false);
const spriteRows = ref([]);
const warehouseRows = ref([]);
const warehouseSummary = ref({
  max: 0,
  totalCount: 0,
  leftCount: 0,
});

const showError = (message) => {
  ElMessage.error({
    message,
    duration: 2000,
  });
};

const showSuccess = (message) => {
  ElMessage.success({
    message,
    duration: 2000,
  });
};

const refreshPanel = async () => {
  loading.value = true;
  try {
    const data = await shark.invoke("getSpritePanelData");
    if (!data) {
      showError("未获取到面板数据，请稍后重试");
      return;
    }

    if (data.spriteError) {
      showError(data.spriteError);
    }
    if (data.warehouseError) {
      showError(data.warehouseError);
    }

    spriteRows.value = data.spriteRows || [];
    warehouseRows.value = data.warehouseRows || [];
    warehouseSummary.value = data.warehouseSummary || {
      max: 0,
      totalCount: 0,
      leftCount: 0,
    };
  } catch (error) {
    showError(`刷新失败: ${error?.message || error}`);
  } finally {
    loading.value = false;
  }
};

// 表演场仓库道具名称映射
const mcVirtualConfig = [
  { id: 248, name: "双倍经验卡(7天)" },
  { id: 249, name: "黄金动物卡(10分钟)" },
  { id: 250, name: "中级幼崽卡 (7天)" },
  { id: 251, name: "高级幼崽卡(7天)" },
  { id: 350, name: "简单福袋" },
  { id: 351, name: "一般福袋" },
  { id: 352, name: "挑战福袋" },
  { id: 353, name: "随机福袋" },
  { id: 395, name: "精灵升级药水(小)" },
  { id: 396, name: "精灵升级药水(中)" },
  { id: 397, name: "精灵升级药水(大)" },
  { id: 398, name: "普通训练糖果" },
  { id: 399, name: "高级训练糖果" },
  { id: 400, name: "普通宠物玩具" },
  { id: 401, name: "中级宠物玩具" },
  { id: 402, name: "精致宠物玩具" },
  { id: 426, name: "花园雨露(小)" },
  { id: 427, name: "花园雨露(中)" },
  { id: 428, name: "花园雨露(大)" },
  { id: 472, name: "精灵初级技能书" },
  { id: 473, name: "精灵中级技能书" },
  { id: 474, name: "精灵高级技能书" },
  { id: 476, name: "精灵技能遗忘书" },
  { id: 2031, name: "初级辅导书" },
  { id: 2032, name: "高级辅导书" },
  { id: 2254, name: "装饰品" },
  { id: 2255, name: "建材" },
  { id: 2260, name: "鲜花" },
  { id: 2258, name: "飞吻" },
  { id: 2261, name: "小红心" },
  { id: 2262, name: "喝彩" },
  { id: 2263, name: "拥抱" },
  { id: 2264, name: "粉丝" },
  { id: 2271, name: "普通能力药水" },
  { id: 2272, name: "高级能力药水" },
  { id: 2273, name: "霓虹灯" },
  { id: 2274, name: "普通天赋书" },
  { id: 2275, name: "遗忘天赋书" },
  { id: 2276, name: "应援棒" },
  { id: 2277, name: "灯牌" },
  { id: 2279, name: "表演体力" },
  { id: 2280, name: "幸运礼盒" },
  { id: 2281, name: "幸运礼券" },
  { id: 2282, name: "加速沙漏" },
  { id: 2286, name: "高级天赋书" },
  { id: 2424, name: "烟花" },
  { id: 2483, name: "粮票" },
  { id: 2820, name: "花园精华" },
  { id: 2959, name: "小鱼苗" },
  { id: 2960, name: "萌宠时代" },
  { id: 2963, name: "星辉硬币" },
  { id: 2982, name: "竞技币" },
  { id: 2983, name: "万能币" },
  { id: 2997, name: "进阶训练糖果" },
  { id: 3219, name: "服饰硬币" },
  { id: 2259, name: "掌声" },
];

const itemNameMap = Object.fromEntries(
  mcVirtualConfig.map((item) => [item.id, item.name]),
);

const getItemName = (tcId) => itemNameMap[tcId] || "未知物品";

// 背景滤镜配置（与 rule.vue 保持一致）
const backgroundFilterOptions = [
  { value: "blur", unit: "px" },
  { value: "brightness", unit: "" },
  { value: "contrast", unit: "" },
  { value: "grayscale", unit: "" },
  { value: "hue-rotate", unit: "deg" },
  { value: "invert", unit: "" },
  { value: "opacity", unit: "" },
  { value: "saturate", unit: "" },
  { value: "sepia", unit: "" },
];

const getFilterStyle = (filters) =>
  filters
    .map((item) => {
      const matched = backgroundFilterOptions.find(
        (opt) => opt.value === item.filter,
      );
      return `${item.filter}(${item.param}${matched?.unit || ""})`;
    })
    .join(" ");

// 应用个性化 UI 配置（与 rule.vue 的 setProperty 逻辑一致）
const applyCustomUI = (rule) => {
  const el = panelContainerRef.value;
  if (!el) return;
  el.style.setProperty(
    "--custom-label-text-color",
    rule.sprite_custom_color || "#ffffff",
  );
  el.style.setProperty(
    "--custom-label-font-family",
    rule.sprite_custom_font || "inherit",
  );
  el.style.setProperty(
    "--custom-label-text-size",
    `${rule.sprite_custom_fontSize || 14}px`,
  );
  if (rule.sprite_custom_backgroundImage) {
    el.style.setProperty(
      "--custom-background-image",
      `url("${rule.sprite_custom_backgroundImage}")`,
    );
    el.style.setProperty("--custom-background-color", "transparent");
  } else {
    el.style.setProperty(
      "--custom-background-color",
      rule.sprite_custom_backgroundColor || "#1a1a2e",
    );
  }
  const filterArr = rule.sprite_custom_backgroundFilter || [];
  el.style.setProperty(
    "--custom-background-filter",
    getFilterStyle(filterArr),
  );
};

const handleRelease = async (row) => {
  try {
    const result = await shark.invoke("releaseSprite", [row.optId]);
    if (result.ok) {
      showSuccess(result.message);
      await refreshPanel();
    } else {
      showError(result.message);
    }
  } catch (error) {
    showError(`放生失败: ${error?.message || error}`);
  }
};

const handleSell = async (row) => {
  try {
    const { value: num } = await ElMessageBox.prompt(
      `请输入要出售「${getItemName(row.tcId)}」的数量（当前持有: ${row.count}）`,
      "出售物品",
      {
        confirmButtonText: "出售",
        cancelButtonText: "取消",
        inputPattern: /^[1-9]\d*$/,
        inputErrorMessage: "请输入正整数",
      },
    );
    const count = parseInt(num, 10);
    if (count > row.count) {
      showError("出售数量不能超过持有数量");
      return;
    }
    const result = await shark.invoke("sellWarehouseItem", row.tcId, count);
    if (result.ok) {
      showSuccess(result.message);
      await refreshPanel();
    } else {
      showError(result.message);
    }
  } catch (error) {
    if (error !== "cancel") {
      showError(`出售失败: ${error?.message || error}`);
    }
  }
};

onMounted(async () => {
  // 先获取 player.rule 应用个性化 UI
  const rule = await shark.invoke("getPlayerRule");
  if (rule) {
    applyCustomUI(rule);
  }
  // 再刷新面板数据
  await refreshPanel();
});
</script>

<template>
  <div class="sprite-panel" ref="panelContainerRef">
    <el-row style="margin-bottom: 8px; align-items: center">
      <el-col :span="12">
        <el-text type="info" class="custom-text">精灵模块面板</el-text>
      </el-col>
      <el-col :span="12" style="text-align: right">
        <el-button :loading="loading" type="primary" plain @click="refreshPanel">
          刷新
        </el-button>
      </el-col>
    </el-row>

    <el-tabs v-model="activeTab">
      <el-tab-pane label="精灵列表" name="sprites">
        <el-table :data="spriteRows" v-loading="loading">
          <el-table-column prop="optId" label="实例ID" min-width="90" />
          <el-table-column prop="name" label="名称" min-width="130" />
          <el-table-column prop="spriteId" label="精灵ID" min-width="90" />
          <el-table-column prop="level" label="等级" min-width="70" sortable />
          <el-table-column prop="star" label="星级" min-width="70" sortable />
          <el-table-column prop="qzlv" label="气质等级" min-width="90" sortable />
          <el-table-column prop="natureId" label="属性ID" min-width="80" />
          <el-table-column label="操作" width="90" fixed="right">
            <template #default="{ row }">
              <el-button type="danger" size="small" plain @click="handleRelease(row)">
                放生
              </el-button>
            </template>
          </el-table-column>
        </el-table>
      </el-tab-pane>

      <el-tab-pane label="表演场仓库" name="warehouse">
        <el-row style="margin-bottom: 8px">
          <el-col :span="24">
            <el-text type="info">
              仓库容量: {{ warehouseSummary.totalCount }}/{{ warehouseSummary.max }}
              ，剩余: {{ warehouseSummary.leftCount }}
            </el-text>
          </el-col>
        </el-row>
        <el-table :data="warehouseRows" v-loading="loading">
          <el-table-column prop="tcId" label="道具ID" min-width="100" />
          <el-table-column label="名称" min-width="180">
            <template #default="{ row }">
              {{ getItemName(row.tcId) }}
            </template>
          </el-table-column>
          <el-table-column prop="count" label="数量" min-width="100" sortable />
          <el-table-column label="操作" width="90" fixed="right">
            <template #default="{ row }">
              <el-button type="warning" size="small" plain @click="handleSell(row)">
                出售
              </el-button>
            </template>
          </el-table-column>
        </el-table>
      </el-tab-pane>
    </el-tabs>
  </div>
</template>

<style>
/* 精灵模块共用个性化样式（panel 与 rule 共享） */
.sprite-panel {
  position: relative;
  height: 100%;
  min-height: 100vh;
  padding: 16px;
}

.sprite-panel::after {
  content: "";
  position: absolute;
  left: 0;
  right: 0;
  bottom: 0;
  top: 0;
  z-index: -1;
  background-image: var(--custom-background-image);
  background-repeat: no-repeat;
  background-color: var(--custom-background-color);
  background-size: 100% 100%;
  filter: var(--custom-background-filter);
}

.sprite-panel .el-tabs__content {
  overflow-y: auto;
}

.sprite-panel .el-form-item__label,
.sprite-panel .el-tabs__item,
.sprite-panel .el-tabs__item,
.sprite-panel .custom-text,
.sprite-panel .el-table__cell,
.sprite-panel .el-text {
  color: var(--custom-label-text-color) !important;
  font-family: var(--custom-label-font-family) !important;
}

.sprite-panel .el-form-item__label,
.sprite-panel .el-text {
  font-size: var(--custom-label-text-size) !important;
}

.sprite-panel-popover {
  white-space: pre-wrap !important;
}

 .sprite-panel .el-table, .sprite-panel tr, .sprite-panel .el-table__row, .sprite-panel .el-table__cell {
  background: transparent!important;
 }
</style>
