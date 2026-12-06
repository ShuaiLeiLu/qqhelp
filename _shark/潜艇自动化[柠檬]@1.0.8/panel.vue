<script setup>
import { ref, inject, onMounted } from "vue";
import { ElMessage } from "element-plus";

const shark = inject("shark");
const loading = ref(true);
const tips = ref("");
const table1 = ref({ data: [], columns: [] });
const table2 = ref({ data: [], columns: [] });
const skillRows = ref([]);
const fragRows = ref([]);
const subs = ref([]);
const opLoading = ref(false);

// 安装技能对话框
const installVisible = ref(false);
const installForm = ref({ skillindex: null, name: "", shipIndex: null, bit: null });

const refreshPanel = async () => {
  try {
    loading.value = true;
    const d = await shark.invoke("getShowData");
    if (!d || (!d.data || d.data.length === 0)) {
      tips.value = "还未同步数据, 稍后再刷新试试!";
      table1.value = { data: [], columns: [] };
      table2.value = { data: [], columns: [] };
      skillRows.value = [];
      fragRows.value = [];
      subs.value = [];
      return;
    }
    tips.value = "";
    table1.value = { data: d.data || [], columns: d.columns || [] };
    table2.value = { data: d.data2 || [], columns: d.columns2 || [] };
    skillRows.value = (d.data3 || []).map(r => ({...r}));
    fragRows.value = (d.data4 || []).map(r => ({...r}));
    subs.value = (d.extra && d.extra.subs || []).map(r => ({...r}));
  } catch (err) {
    tips.value = typeof err === "string" ? err : (err && err.errmsg) || "面板数据加载失败";
  } finally {
    loading.value = false;
  }
};

// 技能操作(升级/安装/合成)统一入口
const doSkillOp = async (action, payload) => {
  if (opLoading.value) return;
  try {
    opLoading.value = true;
    const res = await shark.invoke("qtSkillOp", { action, payload });
    if (res && res.ok) {
      ElMessage.success(res.msg || "操作成功");
    } else {
      ElMessage.error((res && res.msg) || "操作失败");
    }
  } catch (err) {
    ElMessage.error("操作失败: " + (typeof err === "string" ? err : (err && err.message) || "未知错误"));
  } finally {
    opLoading.value = false;
  }
  refreshPanel();
};

// 升级技能
const handleUpgrade = (row) => doSkillOp("levelup", { skillindex: row.index, name: row.name, level: row.level });

// 安装技能: 打开对话框选择潜艇和槽位
const openInstall = (row) => {
  installForm.value = { skillindex: row.index, name: row.name, shipIndex: null, bit: null };
  installVisible.value = true;
};
const confirmInstall = () => {
  const f = installForm.value;
  if (!f.shipIndex || !f.bit) {
    ElMessage.warning("请先选择潜艇和槽位!");
    return;
  }
  const sub = subs.value.find(s => s.index === f.shipIndex);
  installVisible.value = false;
  doSkillOp("install", {
    skillindex: f.skillindex,
    name: f.name,
    shipIndex: f.shipIndex,
    shipName: sub ? sub.name : "",
    bit: f.bit,
  });
};

// 合成技能(碎片满100才可操作)
const handleCompose = (row) => doSkillOp("compose", { sid: row.sid, name: row.name });

onMounted(refreshPanel);
</script>

<template>
  <div class="sub-panel">
    <el-row>
      <el-col :span="24" style="display: flex; justify-content: flex-end">
        <el-button text @click="refreshPanel">🔄 刷新</el-button>
      </el-col>
    </el-row>

    <el-skeleton :rows="8" animated v-if="loading"/>

    <template v-else>
      <el-empty v-if="tips" :description="tips"/>

      <template v-else>
        <!-- 表1: 基本信息(标题"深海探险", 不显示k1/v1/k2/v2表头) -->
        <template v-if="table1.data.length > 0">
          <el-divider content-position="left">
            <el-text>▶ 深海探险</el-text>
          </el-divider>
          <el-table :data="table1.data" style="width: 100%" size="small" :show-header="false">
            <el-table-column
              v-for="col in table1.columns"
              :key="col.key"
              :prop="col.key"
              :label="col.name || col.key"
            />
          </el-table>
        </template>

        <!-- 表2: 潜艇列表 -->
        <template v-if="table2.data.length > 0">
          <el-divider content-position="left">
            <el-text>▶ 我的潜艇</el-text>
          </el-divider>
          <el-table :data="table2.data" style="width: 100%" size="small">
            <el-table-column
              v-for="col in table2.columns"
              :key="col.key"
              :prop="col.key"
              :label="col.name || col.key"
            />
          </el-table>
        </template>

        <!-- 表3: 技能列表(升级/安装) -->
        <template v-if="skillRows.length > 0">
          <el-divider content-position="left">
            <el-text>▶ 技能列表</el-text>
          </el-divider>
          <el-table :data="skillRows" style="width: 100%" size="small" border stripe>
            <el-table-column prop="index" label="序号" sortable width="70"/>
            <el-table-column prop="name" label="名称" width="80"/>
            <el-table-column prop="level" label="等级" sortable width="70"/>
            <el-table-column prop="desc" label="效果"/>
            <el-table-column prop="where" label="位置"/>
            <el-table-column prop="fragText" label="碎片/升级所需" width="120"/>
            <el-table-column label="操作" width="160">
              <template #default="scope">
                <el-tooltip
                  :disabled="scope.row.canUp"
                  :content="scope.row.maxed ? '已满级' : `碎片不足, 升级需要${scope.row.need}个`"
                  placement="top"
                >
                  <span>
                    <el-button
                      size="small"
                      type="primary"
                      :disabled="!scope.row.canUp"
                      :loading="opLoading"
                      @click="handleUpgrade(scope.row)"
                    >
                      升级
                    </el-button>
                  </span>
                </el-tooltip>
                <el-button
                  size="small"
                  type="success"
                  :loading="opLoading"
                  @click="openInstall(scope.row)"
                >
                  安装
                </el-button>
              </template>
            </el-table-column>
          </el-table>
        </template>

        <!-- 表4: 技能碎片(满100可合成) -->
        <template v-if="fragRows.length > 0">
          <el-divider content-position="left">
            <el-text>▶ 技能碎片</el-text>
          </el-divider>
          <el-table :data="fragRows" style="width: 100%" size="small" border stripe>
            <el-table-column prop="name" label="碎片名称"/>
            <el-table-column prop="count" label="数量" sortable width="90"/>
            <el-table-column label="操作" width="100">
              <template #default="scope">
                <el-button
                  size="small"
                  type="warning"
                  :disabled="!scope.row.can"
                  :loading="opLoading"
                  @click="handleCompose(scope.row)"
                >
                  合成
                </el-button>
              </template>
            </el-table-column>
          </el-table>
        </template>
      </template>
    </template>

    <!-- 安装技能对话框 -->
    <el-dialog v-model="installVisible" title="安装技能" width="340px">
      <el-form label-width="70px">
        <el-form-item label="技能">
          <el-text>{{ installForm.name }} (序号{{ installForm.skillindex }})</el-text>
        </el-form-item>
        <el-form-item label="潜艇">
          <el-select v-model="installForm.shipIndex" placeholder="选择潜艇" style="width: 100%">
            <el-option
              v-for="s in subs"
              :key="s.index"
              :value="s.index"
              :label="`${s.index}号[${s.name}] ${s.status} (槽: ${s.slots.join(' | ')})`"
            />
          </el-select>
        </el-form-item>
        <el-form-item label="槽位">
          <el-select v-model="installForm.bit" placeholder="选择槽位" style="width: 100%">
            <el-option :value="1" label="槽1"/>
            <el-option :value="2" label="槽2"/>
            <el-option :value="3" label="槽3"/>
          </el-select>
        </el-form-item>
      </el-form>
      <template #footer>
        <el-button @click="installVisible = false">取消</el-button>
        <el-button type="primary" :loading="opLoading" @click="confirmInstall">确定安装</el-button>
      </template>
    </el-dialog>
  </div>
</template>

<style>
.sub-panel {
  font-size: 12px;
  color: #606266;
}
.sub-panel .el-text:not(.el-text-tips) {
  font-weight: 800;
  font-size: 14px;
}
.sub-panel .el-table {
  margin-top: 8px;
}
</style>
