<script setup>
import {inject, onMounted, onUnmounted, ref} from 'vue';
import {ElMessage, ElMessageBox} from "element-plus";

const shark = inject('shark');

const clickPk = async () => {
  await shark.invoke("pkNum");
}

const clearTeam = async (type, teamIndex) => {
  await shark.invoke("clearTeam", type, teamIndex);
}

// 控制下拉菜单显示
const dropdownVisible = ref({
  xiaZhen: false,
  shangZhen: false
});

// 切换下拉菜单显示状态
const toggleDropdown = (type) => {
  if (type === 'xiaZhen') {
    dropdownVisible.value.xiaZhen = !dropdownVisible.value.xiaZhen;
    dropdownVisible.value.shangZhen = false;
  } else if (type === 'shangZhen') {
    dropdownVisible.value.shangZhen = !dropdownVisible.value.shangZhen;
    dropdownVisible.value.xiaZhen = false;
  }
};

// 选择队伍并执行操作
const selectTeam = async (type, teamIndex) => {
  await clearTeam(type, teamIndex);
  // 隐藏下拉菜单
  dropdownVisible.value.xiaZhen = false;
  dropdownVisible.value.shangZhen = false;
};

// 挖矿时间计算
const calculationTime = async (type) => {
  const data = await shark.invoke("calculationTime", minerId.value, equipmentId.value, type);
  if (data.teamList.length > 0) {
    // 如果用户选择不导出Excel，则只显示数据而不下载
    if (!exportCSV.value) {
      // 不导出CSV，只在控制台显示结果
      ElMessage.success('挖矿时间计算完成，数据已在控制台输出');
      return;
    }

    let csvContent =
        "队伍,id,星级,名称,职级,寻宝,体力,效率,负重,技能1,技能2,技能3,技能4\n"; // 表头
    data.teamList.forEach(team => {
      csvContent +=
          ((team.team ?? '') + ',' +
              (team.id ?? '') + ',' +
              (team.starRating ?? '') + ',' +
              (team.name ?? '') + ',' +
              (team.pk ?? '') + ',' +
              (team.rate ?? '') + ',' +
              (team.power ?? '') + ',' +
              (team.v ?? '') + ',' +
              (team.max_load ?? '') + ',' +
              (team.skill_0 ?? '') + ',' +
              (team.skill_1 ?? '') + ',' +
              (team.skill_2 ?? '') + ',' +
              (team.skill_3 ?? '') + ',' +
              '\n');
    })
    let name = null;
    switch (type) {
      case '0':
        name = '限时';
        break;
      case '1':
        name = '常驻';
        break;
      case '3':
        name = '基础信息';
        break;
    }
    await shark.invoke(
        "@createDownload",
        "矿工数据_" + data.uin + "_" + name + ".csv",
        csvContent
    )
  }
};

// 计算属性，控制按钮是否显示
const isShow = ref(false);

// 定义输入框绑定的响应式数据
const minerId = ref('');
const equipmentId = ref('');
const exportCSV = ref(true); // 控制是否导出CSV

onMounted(async () => {
  // vue中可以在插件没有运行时, 使用@调用utils模块下的所有方法
  isShow.value = await shark.invoke("isShow");
});

// 点击其他地方隐藏下拉菜单
const handleClickOutside = (event) => {
  const container = event.target.closest('.dropdown-container');
  if (!container) {
    dropdownVisible.value.xiaZhen = false;
    dropdownVisible.value.shangZhen = false;
  }
};

// 添加全局点击监听
onMounted(() => {
  document.addEventListener('click', handleClickOutside);
});

// 移除监听
onUnmounted(() => {
  document.removeEventListener('click', handleClickOutside);
});
</script>
<template>
  <div class="main-container">
    <div class="button-group">
      <el-button
          v-if="isShow"
          type="danger"
          size="large"
          @click="clickPk"
          class="main-button">
        无限PK次数
      </el-button>
    </div>

    <div class="dropdown-container section-card">
      <h3 class="section-title">队伍管理</h3>
      <div class="dropdown-controls">
        <el-button
            type="success"
            @click="() => toggleDropdown('xiaZhen')"
            class="dropdown-btn">
          一键下阵
          <i
              :class="{'el-icon-arrow-down': !dropdownVisible.xiaZhen, 'el-icon-arrow-up': dropdownVisible.xiaZhen}"
              class="el-icon--right"></i>
        </el-button>

        <!-- 下阵下拉菜单 -->
        <div
            v-show="dropdownVisible.xiaZhen"
            class="dropdown-menu">
          <div class="dropdown-content">
            <div
                v-for="i in 4"
                :key="'x'+i"
                class="dropdown-item"
                @click="() => selectTeam(0, i)">
              队伍{{ i }}下阵
            </div>
          </div>
        </div>

        <el-button
            type="warning"
            @click="() => toggleDropdown('shangZhen')"
            class="dropdown-btn">
          一键上阵
          <i
              :class="{'el-icon-arrow-down': !dropdownVisible.shangZhen, 'el-icon-arrow-up': dropdownVisible.shangZhen}"
              class="el-icon--right"></i>
        </el-button>

        <!-- 上阵下拉菜单 -->
        <div
            v-show="dropdownVisible.shangZhen"
            class="dropdown-menu">
          <div class="dropdown-content">
            <div
                v-for="i in 4"
                :key="'s'+i"
                class="dropdown-item"
                @click="() => selectTeam(1, i)">
              队伍{{ i }}上阵
            </div>
          </div>
        </div>
      </div>
    </div>

    <!-- 挖矿时间计算 -->
    <div class="section-card">
      <h3 class="section-title">挖矿时间计算</h3>
      <el-form label-position="top">
        <el-form-item label="矿工ID：">
          <el-input
              v-model="minerId"
              placeholder="请输入矿工ID，例如：1,2,3,4,5,6;7,8,9,10,11"
              size="default"/>
        </el-form-item>
        <el-form-item label="装备ID：">
          <el-input
              v-model="equipmentId"
              placeholder="请输入装备ID，例如：1,2,3,4,5,6;7,8,9,10,11"
              size="default"/>
        </el-form-item>
        <el-form-item>
          <el-checkbox
              v-model="exportCSV"
              label="导出Excel"/>
        </el-form-item>
        <div class="form-actions">
          <el-button
              type="primary"
              @click="() => calculationTime('3')">
            导出矿工以及装备信息
          </el-button>
          <el-button
              type="primary"
              @click="() => calculationTime('0')">
            导出限时队伍信息
          </el-button>
          <el-button
              type="primary"
              @click="() => calculationTime('1')">
            导出常驻队伍信息
          </el-button>
        </div>
      </el-form>
    </div>
  </div>
</template>
<style>
.main-container {
  max-width: 600px;
  margin: 0 auto;
  padding: 20px;
  font-family: -apple-system, BlinkMacSystemFont, 'Segoe UI', Roboto, Oxygen, Ubuntu, Cantarell, 'Open Sans', 'Helvetica Neue', sans-serif;
}

.button-group {
  display: flex;
  justify-content: center;
  margin-bottom: 20px;
}

.main-button {
  width: 100%;
  font-size: 16px;
  font-weight: bold;
  height: 44px;
}

.section-card {
  background: #ffffff;
  border-radius: 12px;
  padding: 20px;
  margin-bottom: 20px;
  box-shadow: 0 2px 12px 0 rgba(0, 0, 0, 0.05);
  border: 1px solid #ebeef5;
}

.section-title {
  margin: 0 0 16px 0;
  font-size: 18px;
  font-weight: 600;
  color: #303133;
  display: flex;
  align-items: center;
}

.dropdown-container {
  padding: 16px;
}

.dropdown-controls {
  display: flex;
  gap: 12px;
  flex-wrap: wrap;
}

.dropdown-btn {
  flex: 1;
  min-width: 120px;
  display: flex;
  align-items: center;
  justify-content: center;
}

.dropdown-menu {
  position: absolute;
  z-index: 1000;
  background: white;
  border: 1px solid #ebeef5;
  box-shadow: 0 6px 16px 0 rgba(0, 0, 0, 0.15);
  border-radius: 8px;
  margin-top: 8px;
  min-width: 140px;
}

.dropdown-content {
  padding: 8px 0;
}

.dropdown-item {
  padding: 12px 16px;
  cursor: pointer;
  transition: all 0.2s ease;
  display: flex;
  align-items: center;
}

.dropdown-item:hover {
  background-color: #f0f9ff;
  color: #409eff;
}

.el-form {
  padding: 0;
}

.el-form-item {
  margin-bottom: 16px;
}

.el-form-item__label {
  font-weight: 500;
  color: #606266;
  padding-bottom: 6px;
}

.form-actions {
  display: flex;
  justify-content: flex-end;
  margin-top: 10px;
  flex-wrap: wrap;
  gap: 8px;
}

.el-input__wrapper {
  border-radius: 6px;
}

.el-button {
  border-radius: 6px;
  font-weight: 500;
}

.checkbox-zero-right {
  padding: 0px;
  margin-left: 0px;
  margin-top: 0px;
  margin-bottom: 0px;
  margin-right: 0px;
}

.section-divider {
  margin: 15px 0;
  font-weight: bold;
  color: #409eff;
}

/* 响应式设计 */
@media (max-width: 768px) {
  .main-container {
    padding: 12px;
  }

  .dropdown-controls {
    flex-direction: column;
  }

  .dropdown-btn {
    min-width: auto;
  }

  .section-card {
    padding: 16px;
  }

  .form-actions {
    justify-content: center;
  }

  .form-actions .el-button {
    flex: 1;
    margin-bottom: 8px;
    min-width: auto;
  }
}
</style>