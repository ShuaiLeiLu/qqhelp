<script setup>
import { inject, onMounted, onUnmounted, ref, nextTick, watch } from 'vue';
const shark = inject('shark');
const setorderOptions = ref([
  { name: "关闭", value: 1 },
  { name: "指定守卫序号", value: 2 },
  { name: "30级及以上", value: 30 },
  { name: "35级及以上", value: 35 },
  { name: "40级及以上", value: 40 },
  { name: "45级及以上", value: 45 },
  { name: "50级", value: 50 }
]);
const xzlb_cjOptions = ref([
  { name: "免费一次", value: 1 },
  { name: "神铸一次", value: 2 },
  { name: "神铸十次", value: 3 },
  { name: "领取累抽奖励", value: 4 }
]);

// 页签相关
const activeTab = ref('first');

// 时间间隔选项
const timeIntervalOption = ref('1hour'); // 默认1小时

// 守卫序号相关
const guardNumbers = ref([]); // 存储解析后的守卫序号数组

// 验证和格式化守卫序号
const validateGuardNumbers = () => {
  if (!shark.rule.setindex || shark.rule.setindex.trim() === '') {
    // 只有在用户没有手动操作标签时才清空，避免添加标签后的自动清空
    return;
  }
  
  // 替换中文逗号为英文逗号，然后分割
  const input = shark.rule.setindex.replace(/，/g, ',');
  const numbers = input.split(',')
    .map(item => item.trim()) // 去除空格
    .filter(item => item !== '') // 过滤空字符串
    .filter(item => /^\d+$/.test(item)) // 只保留纯数字
    .map(item => parseInt(item)); // 转换为数字
  
  // 如果没有有效数字，直接返回
  if (numbers.length === 0) {
    shark.rule.setindex = '';
    return;
  }
  
  // 去重但保持顺序
  const uniqueNumbers = [];
  numbers.forEach(num => {
    if (!uniqueNumbers.includes(num)) {
      uniqueNumbers.push(num);
    }
  });
  
  // 合并到现有列表，去重
  const combinedNumbers = [...guardNumbers.value];
  uniqueNumbers.forEach(num => {
    if (!combinedNumbers.includes(num)) {
      combinedNumbers.push(num);
    }
  });
  
  guardNumbers.value = combinedNumbers;
  
  // 存储到专门的字段供后台使用
  shark.rule.setindex_list = combinedNumbers;
  
  // 清空文本框
  shark.rule.setindex = '';
};

// 删除指定的守卫序号
const removeGuardNumber = (numToRemove, event) => {
  if (event) {
    event.stopPropagation();
    event.preventDefault();
  }
  guardNumbers.value = guardNumbers.value.filter(num => num !== numToRemove);
  shark.rule.setindex_list = guardNumbers.value;
};

// 清空所有守卫序号
const clearAllGuardNumbers = (event) => {
  if (event) {
    event.stopPropagation();
  }
  guardNumbers.value = [];
  shark.rule.setindex_list = [];
};

// 监听时间间隔选项变化
watch(timeIntervalOption, (newValue) => {
  switch (newValue) {
    case '24hour':
      shark.rule.time_interval = 1440; // 24小时 = 1440分钟
      break;
    case '12hour':
      shark.rule.time_interval = 720; // 12小时 = 720分钟
      break;
    case '6hour':
      shark.rule.time_interval = 360; // 6小时 = 360分钟
      break;
    case '1hour':
      shark.rule.time_interval = 60; // 1小时 = 60分钟
      break;
    case 'custom':
      // 自定义时不改变当前值
      break;
  }
});

// 监听guardNumbers变化，确保与setindex_list同步
watch(guardNumbers, (newValue) => {
  if (JSON.stringify(newValue) !== JSON.stringify(shark.rule.setindex_list)) {
    shark.rule.setindex_list = [...newValue];
  }
}, { deep: true });

// 监听shark.rule.setindex_list变化，确保与guardNumbers同步
watch(() => shark.rule.setindex_list, (newValue) => {
  if (JSON.stringify(newValue) !== JSON.stringify(guardNumbers.value)) {
    guardNumbers.value = [...(newValue || [])];
  }
}, { deep: true });

onMounted(async () => {
  // 初始化默认值
  initializeDefaults();
});

// 初始化默认值
const initializeDefaults = () => {
  // 确保配置存在，设置默认值
  if (typeof shark.rule.setorder === 'undefined') {
    shark.rule.setorder = 0;
  }

  if (typeof shark.rule.time_interval === 'undefined') {
    shark.rule.time_interval = 60;
  }
  
  // 初始化守卫序号相关字段
  if (typeof shark.rule.setindex === 'undefined') {
    shark.rule.setindex = '';
  }
  if (typeof shark.rule.setindex_list === 'undefined') {
    shark.rule.setindex_list = [];
  }
  
  // 根据 time_interval 初始化时间间隔选项
  switch (shark.rule.time_interval) {
    case 1440:
      timeIntervalOption.value = '24hour';
      break;
    case 720:
      timeIntervalOption.value = '12hour';
      break;
    case 360:
      timeIntervalOption.value = '6hour';
      break;
    case 60:
      timeIntervalOption.value = '1hour';
      break;
    default:
      timeIntervalOption.value = 'custom';
      break;
  }
  
  if (typeof shark.rule.xzlb_cj === 'undefined') {
    shark.rule.xzlb_cj = [];
  }
  if (typeof shark.rule.txlb_cj === 'undefined') {
    shark.rule.txlb_cj = [];
  }
  if (typeof shark.rule.forbid_1star === 'undefined') {
    shark.rule.forbid_1star = false;
  }
  if (typeof shark.rule.forbid_1level === 'undefined') {
    shark.rule.forbid_1level = false;
  }
  if (typeof shark.rule.forbid_same_quality === 'undefined') {
    shark.rule.forbid_same_quality = false;
  }
  if (typeof shark.rule.forbid_locked === 'undefined') {
    shark.rule.forbid_locked = false;
  }
  if (typeof shark.rule.xzlb_lingcui_choice === 'undefined') {
    shark.rule.xzlb_lingcui_choice = 1;
  }
  if (typeof shark.rule.tx_szlb_pool === 'undefined') {
    shark.rule.tx_szlb_pool = 1;
  }
  
  // 初始化守卫序号显示
  if (shark.rule.setindex_list && shark.rule.setindex_list.length > 0) {
    guardNumbers.value = shark.rule.setindex_list;
  }
  
  // 如果文本框有值，自动添加标签
  if (shark.rule.setindex && shark.rule.setindex.trim() !== '') {
    validateGuardNumbers();
  }
};
</script>

<template>
  <div class="lingbao-container">
    <!-- 标题区域 -->
    <div class="header-section">
      <div class="title-wrapper">
        <h2 class="main-title">
          <span class="title-icon">⚡</span>
          灵宝自动处理
        </h2>
      </div>
    </div>
    
    <!-- 主要内容区 -->
    <div class="content-wrapper">
      <!-- 页签 -->
      <el-tabs v-model="activeTab" class="main-tabs">
        <!-- 第一个页签：神铸灵宝 -->
        <el-tab-pane name="first">
          <template #label>
            <span class="tab-label">
              <i class="tab-icon">🔮</i>
              神铸灵宝
            </span>
          </template>
          <div class="tab-content">
            <div class="form-section">
              <h3 class="section-header">抽奖设置</h3>
              <div class="form-row">
                <el-form-item label="常驻灵宝抽奖" class="form-item">
                  <el-select v-model="shark.rule.xzlb_cj" multiple placeholder="请选择抽奖方式" class="form-control">
                    <el-option v-for="item in xzlb_cjOptions" :key="item.value" :label="item.name" :value="item.value" />
                  </el-select>
                </el-form-item>
                <el-form-item label="特选灵宝抽奖" class="form-item">
                  <el-select v-model="shark.rule.txlb_cj" multiple placeholder="请选择抽奖方式" class="form-control">
                    <el-option v-for="item in xzlb_cjOptions" :key="item.value" :label="item.name" :value="item.value" />
                  </el-select>
                </el-form-item>
              </div>
            </div>
            
            <div class="form-section">
              <h3 class="section-header">特选设置</h3>
              <div class="form-row">
                <el-form-item label="灵粹用于" class="form-item">
                  <el-radio-group v-model="shark.rule.xzlb_lingcui_choice" class="radio-group">
                    <el-radio :label="1" class="radio-button">常驻灵宝</el-radio>
                    <el-radio :label="2" class="radio-button">特选灵宝</el-radio>
                  </el-radio-group>
                </el-form-item>
                <el-form-item label="特选位置" class="form-item">
                  <el-radio-group v-model="shark.rule.tx_szlb_pool" class="radio-group">
                    <el-radio :label="1" class="radio-button">玉、扇、剑</el-radio>
                    <el-radio :label="2" class="radio-button">琴、氅、瓶</el-radio>
                  </el-radio-group>
                </el-form-item>
              </div>
            </div>
          </div>
        </el-tab-pane>
        
        <!-- 第二个页签：自动穿戴 -->
        <el-tab-pane name="second">
          <template #label>
            <span class="tab-label">
              <i class="tab-icon">⚔️</i>
              自动穿戴
            </span>
          </template>
          <div class="tab-content">
            <div class="form-section">
              <h3 class="section-header">替换设置</h3>
              <div class="form-row">
                <el-form-item label="替换逻辑" class="form-item">
                  <el-select v-model="shark.rule.setorder" placeholder="请选择替换逻辑" class="form-control">
                    <el-option v-for="item in setorderOptions" :key="item.value" :label="item.name" :value="item.value" />
                  </el-select>
                </el-form-item>
              </div>
              
              <div v-show="shark.rule.setorder === 2" class="guard-section">
                <div class="form-row">
                  <el-form-item label="守卫序号" class="form-item full-width">
                    <el-input 
                      v-model="shark.rule.setindex" 
                      placeholder="输入序号，多个用逗号分隔，按回车确认" 
                      clearable 
                      class="form-control"
                      @blur="validateGuardNumbers" 
                      @keydown.enter="validateGuardNumbers" 
                    />
                  </el-form-item>
                </div>
                
                <div v-show="guardNumbers.length > 0" class="tags-section">
                  <div class="tags-header">
                    <span class="tags-title">已设置序号</span>
                    <el-button size="small" type="danger" text @click="clearAllGuardNumbers" class="clear-all-btn">
                      清空全部
                    </el-button>
                  </div>
                  <div class="tags-container">
                    <el-tag 
                      v-for="num in guardNumbers" 
                      :key="num" 
                      closable 
                      class="guard-tag"
                      @close="(event) => removeGuardNumber(num, event)"
                    >
                      {{ num }}
                    </el-tag>
                  </div>
                </div>
              </div>
            </div>
            
            <div class="form-section">
              <h3 class="section-header">禁止替换</h3>
              <div class="checkbox-container">
                <el-checkbox v-model="shark.rule.forbid_1star" class="checkbox-item">非1星灵宝</el-checkbox>
                <el-checkbox v-model="shark.rule.forbid_1level" class="checkbox-item">非1级灵宝</el-checkbox>
                <el-checkbox v-model="shark.rule.forbid_same_quality" class="checkbox-item">非同品质灵宝</el-checkbox>
                <el-checkbox v-model="shark.rule.forbid_locked" class="checkbox-item">锁定灵宝</el-checkbox>
              </div>
            </div>
          </div>
        </el-tab-pane>
        
        <!-- 第三个页签：使用说明 -->
        <el-tab-pane name="third">
          <template #label>
            <span class="tab-label">
              <i class="tab-icon">📖</i>
              使用说明
            </span>
          </template>
          <div class="tab-content">
            <div class="help-section">
              <div class="help-group">
                <h4 class="help-subtitle">🔮 神铸灵宝</h4>
                <div class="help-content">
                  <p><strong>抽奖设置：</strong></p>
                  <ul>
                    <li><strong>特选灵宝抽奖：</strong>非特选期间，不会进行抽奖</li>
                  </ul>
                  
                  <p><strong>特选设置：</strong></p>
                  <ul>
                    <li><strong>灵粹用于：</strong>特选期间灵粹用于哪个池子，例如选择常驻灵宝，则特选期间,特选灵宝抽奖只使用免费次数。</li>
                    <li><strong>特选位置：</strong>选择特选池的装备位置类型</li>
                  </ul>
                </div>
              </div>
              
              <div class="help-group">
                <h4 class="help-subtitle">⚔️ 自动穿戴</h4>
                <div class="help-content">
                  <p><strong>替换逻辑：</strong></p>
                  <ul>
                    <li><strong>关闭：</strong>不进行自动穿戴</li>
                    <li><strong>指定守卫序号：</strong>只对指定序号的守卫进行装备替换</li>
                    <li><strong>等级限制：</strong>对达到指定等级的守卫进行装备替换</li>
                  </ul>
                  
                  <p><strong>守卫序号设置：</strong></p>
                  <ul>
                    <li>在输入框中输入守卫序号，多个序号用逗号分隔，按回车确认</li>
                    <li>插件替换时，按设置的守卫顺序进行逐一替换更好的灵宝，建议优先录入助力守卫</li>
                    <li>如果哪个守卫的某个灵宝不想被替换，可以在游戏中把这个灵宝锁了</li>
                  </ul>
                  <p><strong>替换逻辑：</strong></p>
                  <ul>
                    <li><strong>高品质替换低品质</strong></li>
                    <li><strong>高战力替换低战力</strong></li>
                    <li><strong>高属性替换低属性</strong></li>
                  </ul>
                  <p><strong>禁止替换：</strong></p>
                  <ul>
                    <li><strong>非1星灵宝：</strong>防止替换已强化的高品质灵宝</li>
                    <li><strong>非1级灵宝：</strong>防止替换已升级的灵宝</li>
                    <li><strong>非同品质灵宝：</strong>只允许同品质灵宝间的替换</li>
                    <li><strong>锁定灵宝：</strong>跳过已锁定的灵宝</li>
                  </ul>
                </div>
              </div>
            </div>
            
            <div class="tips-section">
              <h3 class="tips-title">💡 使用技巧</h3>
              <div class="tips-content">
                <div class="tip-item">
                  <span class="tip-icon">🎯</span>
                  <div class="tip-text">
                    <strong>守卫序号：</strong>在另一个插件【魔法池守卫信息】中查看。
                  </div>
                </div>
                
                <div class="tip-item">
                  <span class="tip-icon">🛡️</span>
                  <div class="tip-text">
                    <strong>安全建议：</strong>开启"禁止替换"相关选项，避免意外替换重要装备
                  </div>
                </div>
              </div>
            </div>
          </div>
        </el-tab-pane>
      </el-tabs>
      
      <!-- 时间间隔设置 -->
      <div class="time-section">
        <h3 class="section-header">
          <i class="section-icon">⏰</i>
          执行间隔
        </h3>
        <div class="time-controls">
          <el-radio-group v-model="timeIntervalOption" class="time-radio-group">
            <el-radio-button label="1hour">1小时</el-radio-button>
            <el-radio-button label="6hour">6小时</el-radio-button>
            <el-radio-button label="12hour">12小时</el-radio-button>
            <el-radio-button label="24hour">24小时</el-radio-button>
            <el-radio-button label="custom">自定义</el-radio-button>
          </el-radio-group>
          <div v-show="timeIntervalOption === 'custom'" class="custom-time">
            <el-input-number 
              v-model="shark.rule.time_interval" 
              :min="1" 
              :max="3600"
              placeholder="1-3600"
              class="time-input"
            />
            <span class="time-unit">分钟</span>
          </div>
        </div>
      </div>
    </div>
  </div>
</template>

<style scoped>
.lingbao-container {
  min-height: 100vh;
  background: linear-gradient(135deg, #f5f7fa 0%, #c3cfe2 100%);
  padding: 24px;
  font-family: -apple-system, BlinkMacSystemFont, 'Segoe UI', Roboto, sans-serif;
}

/* 标题区域 */
.header-section {
  margin-bottom: 32px;
}

.title-wrapper {
  text-align: center;
  padding: 24px;
  background: linear-gradient(135deg, #667eea 0%, #764ba2 100%);
  border-radius: 16px;
  box-shadow: 0 8px 32px rgba(102, 126, 234, 0.3);
}

.main-title {
  margin: 0;
  font-size: 28px;
  font-weight: 700;
  color: white;
  display: flex;
  align-items: center;
  justify-content: center;
  gap: 12px;
}

.title-icon {
  font-size: 32px;
}

/* 内容包装器 */
.content-wrapper {
  max-width: 900px;
  margin: 0 auto;
}

/* 页签样式 */
.main-tabs {
  background: white;
  border-radius: 16px;
  box-shadow: 0 4px 24px rgba(0, 0, 0, 0.1);
  overflow: hidden;
  margin-bottom: 24px;
}

.tab-label {
  display: flex;
  align-items: center;
  gap: 8px;
  font-weight: 600;
  font-size: 15px;
}

.tab-icon {
  font-size: 16px;
}

.tab-content {
  padding: 32px;
}

/* 表单区域 */
.form-section {
  margin-bottom: 32px;
}

.form-section:last-child {
  margin-bottom: 0;
}

.section-header {
  margin: 0 0 20px 0;
  font-size: 18px;
  font-weight: 600;
  color: #2d3748;
  padding-bottom: 12px;
  border-bottom: 2px solid #e2e8f0;
  display: flex;
  align-items: center;
  gap: 8px;
}

.section-icon {
  font-size: 20px;
}

.form-row {
  display: grid;
  grid-template-columns: repeat(auto-fit, minmax(300px, 1fr));
  gap: 24px;
  align-items: start;
}

.form-item {
  margin-bottom: 0;
}

.form-item.full-width {
  grid-column: 1 / -1;
}

.form-control {
  width: 100%;
}

/* 表单控件样式 */
:deep(.el-form-item__label) {
  font-weight: 600;
  color: #4a5568;
  margin-bottom: 8px;
  font-size: 14px;
}

:deep(.el-input__wrapper) {
  border-radius: 8px;
  box-shadow: 0 1px 3px rgba(0, 0, 0, 0.1);
  transition: all 0.2s;
}

:deep(.el-input__wrapper:hover) {
  box-shadow: 0 2px 8px rgba(0, 0, 0, 0.15);
}

:deep(.el-input__wrapper.is-focus) {
  box-shadow: 0 0 0 2px rgba(102, 126, 234, 0.2);
}

:deep(.el-select .el-input__wrapper) {
  border-radius: 8px;
}

/* 单选框样式 */
.radio-group {
  display: flex;
  gap: 16px;
  flex-wrap: wrap;
}

.radio-button {
  margin-right: 0;
}

:deep(.el-radio) {
  margin-right: 0;
  padding: 8px 16px;
  border: 1px solid #d1d5db;
  border-radius: 8px;
  background: #f9fafb;
  transition: all 0.2s;
}

:deep(.el-radio:hover) {
  border-color: #667eea;
  background: #f0f4ff;
}

:deep(.el-radio.is-checked) {
  border-color: #667eea;
  background: #667eea;
  color: white;
}

:deep(.el-radio.is-checked .el-radio__label) {
  color: white;
}

/* 守卫序号区域 */
.guard-section {
  background: #f8fafc;
  padding: 20px;
  border-radius: 12px;
  margin-top: 16px;
  border: 1px solid #e2e8f0;
}

.tags-section {
  margin-top: 16px;
}

.tags-header {
  display: flex;
  justify-content: space-between;
  align-items: center;
  margin-bottom: 12px;
}

.tags-title {
  font-weight: 600;
  color: #4a5568;
  font-size: 14px;
}

.clear-all-btn {
  font-size: 12px;
  padding: 4px 8px;
}

.tags-container {
  display: flex;
  flex-wrap: wrap;
  gap: 8px;
  min-height: 40px;
  padding: 12px;
  background: white;
  border-radius: 8px;
  border: 1px dashed #cbd5e0;
}

.guard-tag {
  font-weight: 600;
  background: linear-gradient(135deg, #4ecdc4, #44a08d);
  border: none;
  color: white;
  border-radius: 6px;
}

/* 复选框样式 */
.checkbox-container {
  display: grid;
  grid-template-columns: repeat(auto-fit, minmax(180px, 1fr));
  gap: 16px;
}

.checkbox-item {
  margin-right: 0;
}

:deep(.el-checkbox) {
  margin-right: 0;
  padding: 12px 16px;
  border: 1px solid #d1d5db;
  border-radius: 8px;
  background: #f9fafb;
  transition: all 0.2s;
  width: 100%;
}

:deep(.el-checkbox:hover) {
  border-color: #667eea;
  background: #f0f4ff;
}

:deep(.el-checkbox.is-checked) {
  border-color: #667eea;
  background: #667eea;
}

:deep(.el-checkbox.is-checked .el-checkbox__label) {
  color: white;
}

:deep(.el-checkbox.is-checked .el-checkbox__inner) {
  background: white;
  border-color: white;
}

/* 时间间隔区域 */
.time-section {
  background: white;
  border-radius: 16px;
  padding: 24px;
  box-shadow: 0 4px 24px rgba(0, 0, 0, 0.1);
}

.time-controls {
  display: flex;
  align-items: center;
  gap: 16px;
  flex-wrap: wrap;
}

.time-radio-group {
  display: flex;
  gap: 4px;
}

:deep(.el-radio-button__inner) {
  padding: 8px 16px;
  border-radius: 8px;
  font-weight: 500;
  transition: all 0.2s;
}

:deep(.el-radio-button:first-child .el-radio-button__inner) {
  border-radius: 8px;
}

:deep(.el-radio-button:last-child .el-radio-button__inner) {
  border-radius: 8px;
}

.custom-time {
  display: flex;
  align-items: center;
  gap: 8px;
}

.time-input {
  width: 120px;
}

.time-unit {
  color: #6b7280;
  font-weight: 500;
  font-size: 14px;
}

/* 响应式设计 */
@media (max-width: 768px) {
  .lingbao-container {
    padding: 16px;
  }
  
  .main-title {
    font-size: 24px;
  }
  
  .tab-content {
    padding: 24px 20px;
  }
  
  .form-row {
    grid-template-columns: 1fr;
    gap: 16px;
  }
  
  .radio-group,
  .time-radio-group {
    flex-direction: column;
    align-items: stretch;
  }
  
  .time-controls {
    flex-direction: column;
    align-items: stretch;
  }
  
  .checkbox-container {
    grid-template-columns: 1fr;
  }
}

/* 动画效果 */
.tab-content {
  animation: fadeIn 0.3s ease-out;
}

@keyframes fadeIn {
  from {
    opacity: 0;
    transform: translateY(8px);
  }
  to {
    opacity: 1;
    transform: translateY(0);
  }
}

/* 使用说明页签样式 */
.help-section,
.tips-section,
.warning-section {
  margin-bottom: 24px;
  padding: 20px;
  border-radius: 12px;
  background: #f8fafc;
  border: 1px solid #e2e8f0;
}

.help-title,
.tips-title,
.warning-title {
  margin: 0 0 16px 0;
  font-size: 18px;
  font-weight: 700;
  color: #2d3748;
}

.help-group {
  margin-bottom: 20px;
}

.help-group:last-child {
  margin-bottom: 0;
}

.help-subtitle {
  margin: 0 0 12px 0;
  font-size: 16px;
  font-weight: 600;
  color: #4a5568;
}

.help-content {
  color: #4a5568;
  line-height: 1.6;
}

.help-content p {
  margin: 0 0 8px 0;
  font-weight: 600;
}

.help-content ul {
  margin: 8px 0 16px 0;
  padding-left: 20px;
}

.help-content li {
  margin-bottom: 4px;
  font-weight: 500;
}

.help-content strong {
  color: #2d3748;
}

/* 使用技巧样式 */
.tips-content {
  display: flex;
  flex-direction: column;
  gap: 16px;
}

.tip-item {
  display: flex;
  align-items: flex-start;
  gap: 12px;
  padding: 16px;
  background: white;
  border-radius: 8px;
  border: 1px solid #e2e8f0;
}

.tip-icon {
  font-size: 20px;
  flex-shrink: 0;
  margin-top: 2px;
}

.tip-text {
  flex: 1;
  color: #4a5568;
  line-height: 1.5;
}

.tip-text strong {
  color: #2d3748;
  font-weight: 600;
}

/* 注意事项样式 */
.warning-section {
  background: #fef5e7;
  border-color: #f6ad55;
}

.warning-title {
  color: #c05621;
}

.warning-content {
  color: #744210;
}

.warning-item p {
  margin: 8px 0;
  font-weight: 500;
}

/* 响应式适配 */
@media (max-width: 768px) {
  .help-section,
  .tips-section,
  .warning-section {
    padding: 16px;
  }
  
  .tip-item {
    flex-direction: column;
    text-align: center;
  }
  
  .tip-icon {
    align-self: center;
  }
}
</style>
