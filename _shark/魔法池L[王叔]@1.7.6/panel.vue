<script setup>
import { ref, inject, onMounted, onUnmounted, watch, computed, nextTick } from 'vue';
const shark = inject('shark');
// 加载提示可见性：默认关闭，避免初始页签出现遮罩
const tipsVisiable = ref(false);
// 表格加载指示：用于 v-loading 与顶部进度条
const tableLoading = ref(false);
const panelData = ref({
  data: [],
  columns: [],
});
const doitData = ref({}); // 存储doit函数对象

// 分页相关数据
const currentPage = ref(1); // 当前页码
const pageSize = ref(15); // 每页显示条数
const totalItems = ref(0); // 总条数

/**
 * 获取页码存储键名
 * @returns {string} 存储键名
 */
const getPageStorageKey = () => {
  return `panel_page_${outerTab.value}_${innerTab.value}`;
};


/**
 * 保存当前页码到localStorage
 */
const saveCurrentPage = () => {
  try {
    const key = getPageStorageKey();
    localStorage.setItem(key, currentPage.value.toString());
  } catch (error) {
    console.warn('保存页码失败:', error);
  }
};


/**
 * 从localStorage恢复页码
 */
const restoreCurrentPage = () => {
  try {
    const key = getPageStorageKey();
    const savedPage = localStorage.getItem(key);
    if (savedPage) {
      const pageNum = parseInt(savedPage, 10);
      if (pageNum > 0) {
        currentPage.value = pageNum;
      }
    }
  } catch (error) {
    console.warn('恢复页码失败:', error);
    currentPage.value = 1;
  }
};


// 动态表格高度
const tableHeight = ref(400); // 表格高度，默认400px

// 计算分页后的数据
const paginatedData = computed(() => {
  const start = (currentPage.value - 1) * pageSize.value;
  const end = start + pageSize.value;
  return panelData.value.data.slice(start, end);
});


/**
 * 处理分页变化
 * @param {number} page - 新的页码
 */
const handlePageChange = (page) => {
  currentPage.value = page;
  // 保存当前页码
  saveCurrentPage();
  // 页码变化后重算表格高度（分页区域可能出现/消失）
  scheduleCalculateTableHeight();
};

/**
 * 处理每页条数变化
 * @param {number} size 新的每页条数
 */
const handleSizeChange = (size) => {
  pageSize.value = size;
  totalItems.value = panelData.value.data.length;
  const maxPage = Math.ceil(totalItems.value / pageSize.value);
  if (maxPage > 0 && currentPage.value > maxPage) {
    currentPage.value = maxPage;
    saveCurrentPage();
  }
  // 每页条数变化后立即重算表格高度，去除分页消失造成的空白
  scheduleCalculateTableHeight();
};

/**
 * 重置分页状态，优先恢复保存的页码
 */
const resetPagination = () => {
  totalItems.value = panelData.value.data.length;
  // 每次刷新使用默认每页条数（15），不做持久化
  pageSize.value = 15;

  // 先尝试恢复保存的页码
  restoreCurrentPage();

  // 检查恢复的页码是否超出总页数
  const maxPage = Math.ceil(totalItems.value / pageSize.value);
  if (maxPage > 0 && currentPage.value > maxPage) {
    currentPage.value = maxPage;
    saveCurrentPage(); // 保存修正后的页码
  }

  // 如果没有数据或页码无效，重置为1
  if (totalItems.value === 0 || currentPage.value < 1) {
    currentPage.value = 1;
    saveCurrentPage();
  }
};

/**
 * 为行返回内联样式，确保不被全局样式覆盖
 * @param {Object} ctx 行上下文
 * @returns {Object} 样式对象
 */
const getRowStyle = (ctx) => {
  if (outerTab.value !== 'hero' || innerTab.value !== '4') return {};
  const lv = Number(ctx?.row?.level);
  return rowStyleMap[lv] || {};
};

/**
 * 行样式常量映射，避免频繁创建对象
 */
const rowStyleMap = {
  1: { backgroundColor: '#fff' },
  2: { backgroundColor: '#FFCDD2' },
  3: { backgroundColor: '#E1BEE7' },
  4: { backgroundColor: '#FFE082' },
  5: { backgroundColor: '#BBDEFB' },
  6: { backgroundColor: '#616161', color: '#fff' },
};

/**
 * 以 requestAnimationFrame 节流表格高度计算
 */
let heightRecalcScheduled = false;
const scheduleCalculateTableHeight = () => {
  if (heightRecalcScheduled) return;
  heightRecalcScheduled = true;
  requestAnimationFrame(() => {
    calculateTableHeight();
    heightRecalcScheduled = false;
  });
};

/**
 * 计算表格高度
 */
const calculateTableHeight = () => {
  try {
    const containerDiv = document.querySelector('.iframe-container') || document.querySelector('[data-v-3d16b6dc]');
    const containerHeight = containerDiv ? containerDiv.clientHeight : window.innerHeight;

    // 动态计算预留高度
    // 判断是否有内页签
    const hasInnerTabs = tabConfig.inner[outerTab.value] && tabConfig.inner[outerTab.value].length > 0;
    // 判断是否有分页条
    const hasPagination = totalItems.value > pageSize.value;

    let reservedHeight;
    if (hasInnerTabs && hasPagination) {
      reservedHeight = 153; // 有内页签 + 有分页
    } else if (hasInnerTabs && !hasPagination) {
      reservedHeight = 125; // 有内页签 + 无分页
    } else if (!hasInnerTabs && hasPagination) {
      reservedHeight = 96; // 无内页签 + 有分页
    } else {
      reservedHeight = 73; // 无内页签 + 无分页
    }

    const calculatedHeight = Math.max(100, Math.min(1000, containerHeight - reservedHeight));

    // 只有高度变化超过阈值时才更新，减少不必要的重渲染
    if (Math.abs(tableHeight.value - calculatedHeight) > 5) {
      tableHeight.value = calculatedHeight;
    }
  } catch (error) {
    // 出错时使用默认高度
    if (tableHeight.value === 0) {
      tableHeight.value = 400;
    }
  }
};

/**
 * 窗口大小变化处理函数
 */
const handleResize = () => {
  calculateTableHeight();
};
/**
 * 最近一次“基础”页签数据签名
 */
const baseLastSignature = ref('');
/**
 * 无感刷新“基础”页签数据
 * 仅在数据签名发生变化或明确要求 alwaysUpdate 时更新
 * - 不显示加载提示
 * - 保持当前分页（超出最大页时自动收敛）
 * @param {boolean} alwaysUpdate 是否忽略签名直接更新（用于页签切换）
 */
const refreshBaseIfChanged = async (alwaysUpdate = false) => {
  try {
    tableLoading.value = true;
    const data = await shark.invoke('getHeroData0');
    const signature = JSON.stringify({ d: data?.data || [], c: data?.columns || [] });
    if (alwaysUpdate || signature !== baseLastSignature.value) {
      baseLastSignature.value = signature;
      panelData.value = {
        data: data.data || [],
        columns: data.columns || []
      };
      doitData.value = data.doit || {};
      // 保持分页：只在超出最大页时修正
      totalItems.value = panelData.value.data.length;
      const maxPage = Math.ceil(totalItems.value / pageSize.value);
      if (maxPage > 0 && currentPage.value > maxPage) {
        currentPage.value = maxPage;
        saveCurrentPage();
      }
      nextTick(() => {
        calculateTableHeight();
      });
    }
  } catch { }
  // 无感刷新：确保遮罩隐藏
  tipsVisiable.value = false;
  tableLoading.value = false;
};
const outerTab = ref('hero'); // 外层页签：竞技场、远征
const innerTab = ref('0'); // 内层页签：竞技场排名、战斗记录
// 页签配置
const tabConfig = {
  outer: [
    { key: 'hero', name: '魔法池' },
    { key: 'arena', name: '竞技场', taskName: 'battleLoop' },
    { key: 'expedition', name: '远征', taskName: 'yzLoop' },
    { key: 'slt', name: '试炼塔', taskName: 'sltLoop' },
    { key: 'yylm', name: '鱼跃龙门', taskName: 'yylmLoop' },
    { key: 'jzz', name: '家族战', taskName: 'jzzLoop' },
    { key: 'zxz', name: '诛仙阵', taskName: 'zxzLoop' },
    { key: 'myzb', name: '牧野争霸', taskName: 'myzbLoop' }
  ],
  inner: {
    hero: [
      { key: '0', name: '基础', showDonnload: false },
      { key: '1', name: '守卫', showDonnload: true, funcName: "upgradeHero" },
      { key: '2', name: '装备', showDonnload: false, funcName: "upgradeEquipment" },
      { key: '3', name: '灵宝', showDonnload: false, funcName: "upgradeLingbao" },
      { key: '4', name: '土地', showDonnload: false },
    ],
    arena: [
      { key: '0', name: '战斗记录', showDonnload: false },
      { key: '1', name: '竞技场排名', showDonnload: false },
    ],
    expedition: [
      { key: '0', name: '远征奖励', showDonnload: false },
      { key: '1', name: '队伍信息', showDonnload: true }
    ],
    slt: [
      { key: '0', name: '奖励列表', showDonnload: false },
      { key: '1', name: '队伍信息', showDonnload: false }
    ],
    yylm: [
      { key: '0', name: '互助信息', showDonnload: false },
    ],
    jzz: [
      { key: '0', name: '玩家战力榜', showDonnload: true },
      { key: '1', name: '队伍积分榜', showDonnload: true },
      { key: '2', name: '家族积分榜', showDonnload: false },
    ],
    zxz: [
      { key: '5', name: '操作面板', showDonnload: false, funcName: 'zxzOperate' },
      { key: '0', name: '个人记录', showDonnload: false },
      { key: '1', name: '全员记录', showDonnload: false },
      { key: '2', name: '族内排行', showDonnload: false },
      { key: '3', name: '个人榜', showDonnload: false },
      { key: '4', name: '家族榜', showDonnload: false },
    ],
    myzb: [
      { key: '0', name: '族内积分榜', showDonnload: false },
      { key: '1', name: '西岐榜', showDonnload: false },
      { key: '2', name: '朝歌榜', showDonnload: false },
    ]
  }
};

/**
 * 获取外层页签的默认子页签键值
 * @param {string} outerKey 外层页签键
 * @returns {string} 默认的内层页签键
 */
const getDefaultInnerTab = (outerKey) => {
  if (outerKey === 'zxz') return '5';
  return '0';
};

// 通用页签禁用逻辑
const createTabDisableLogic = () => {
  const outerTabDisabled = {};
  const innerTabDisabled = {};

  // 为每个外层页签创建禁用逻辑
  tabConfig.outer.forEach(tab => {
    outerTabDisabled[tab.key] = computed(() => {
      return outerTab.value !== tab.key && tipsVisiable.value;
    });
  });

  // 为每个内层页签创建禁用逻辑
  Object.keys(tabConfig.inner).forEach(outerKey => {
    if (!innerTabDisabled[outerKey]) {
      innerTabDisabled[outerKey] = {};
    }

    tabConfig.inner[outerKey].forEach(tab => {
      innerTabDisabled[outerKey][tab.key] = computed(() => {
        return (outerTab.value !== outerKey || (outerTab.value === outerKey && innerTab.value !== tab.key)) && tipsVisiable.value;
      });
    });
  });

  return { outerTabDisabled, innerTabDisabled };
};

// 使用通用禁用逻辑
const { outerTabDisabled, innerTabDisabled } = createTabDisableLogic();

// 便捷访问方法
const isTabDisabled = (type, outerKey, innerKey = null) => {
  if (type === 'outer') {
    return outerTabDisabled[outerKey]?.value || false;
  } else if (type === 'inner') {
    return innerTabDisabled[outerKey]?.[innerKey]?.value || false;
  }
  return false;
};

// 刷新状态标记
let isRefreshing = false;
const refreshPanel = async () => {
  try {
    // 防止重复刷新
    if (isRefreshing) {
      return;
    }
    isRefreshing = true;
    // 显示提示状态
    tipsVisiable.value = true;
    tableLoading.value = true;

    // 确保 outerTab 和 innerTab 有有效值
    if (!outerTab.value) {
      outerTab.value = 'hero'; // 修改默认值为hero
    }
    if (!innerTab.value) {
      innerTab.value = '0';
    }
    let methodName = '';
    // 根据外层和内层页签确定调用的方法
    if (outerTab.value === 'arena') {
      // 竞技场页签
      methodName = 'getShowData' + innerTab.value;
    } else if (outerTab.value === 'expedition') {
      // 远征页签
      methodName = 'getExpeditionData' + innerTab.value;
    } else if (outerTab.value === 'slt') {
      // 试炼塔页签
      methodName = 'getSltData' + innerTab.value;
    } else if (outerTab.value === 'yylm') {
      // 鱼跃龙门页签
      methodName = 'getYylmData';
    } else if (outerTab.value === 'szlb') {
      // 神铸灵宝页签
      methodName = 'getSzlbData';
    } else if (outerTab.value === 'hero') {
      // 魔法池守卫页签
      methodName = 'getHeroData' + innerTab.value;
    }
    else if (outerTab.value === 'jzz') {
      // 家族战页签
      methodName = 'getJzzData' + innerTab.value;
    }
    else if (outerTab.value === 'zxz') {
      // 诛仙阵页签
      methodName = 'getZxzData' + innerTab.value;
    }
    else if (outerTab.value === 'myzb') {
      // 牧野争霸页签
      methodName = 'getMyzbData' + innerTab.value;
    }

    if (!methodName) {
      tipsVisiable.value = false;
      return;
    }
    const data = await shark.invoke(methodName);

    // 处理列数据，自动添加操作列
    let columns = data.columns || [];
    const hasActions = data.doit && Object.keys(data.doit).length > 0;

    // 如果有操作数据且列中没有操作列，则添加操作列
    if (hasActions && !columns.find(col => col.key === 'action')) {
      columns.push({ name: "功能", key: "action", width: 50 });
    }

    // 批量更新数据，减少响应式更新次数
    panelData.value = {
      data: data.data || [],
      columns: columns
    };

    // 处理doit数据
    doitData.value = data.doit || {};

    // 重置分页状态
    resetPagination();

    // 立即隐藏提示状态，不等待calculateTableHeight
    tipsVisiable.value = false;

    // 异步计算表格高度，避免阻塞UI更新
    nextTick(() => {
      calculateTableHeight();
      tableLoading.value = false;
      // 刷新完数据后处理土地倒计时
      if (outerTab.value === 'hero' && innerTab.value === '4') {
        startLandCountdown();
      } else {
        stopLandCountdown();
      }
    });
  } catch (err) {
    if (typeof err == 'string') {
      // 显示错误信息
    } else if (err && err.errmsg) {
      // 显示错误信息
    } else {
      // 显示错误信息
    }
    tipsVisiable.value = false;
    tableLoading.value = false;
  } finally {
    // 无论成功还是失败，都要重置刷新状态
    isRefreshing = false;
  }
};

// 导出数据方法
const exportData = async () => {
  try {
    let methodName = '';
    // 根据当前页签确定导出的方法
    if (outerTab.value === 'jzz') {
      // 家族战页签
      methodName = 'daochuJzz' + innerTab.value;
    } else if (outerTab.value === 'hero') {
      // 魔法池守卫页签
      methodName = 'daochuHero';
    } else if (outerTab.value === 'arena') {
      // 竞技场页签
      methodName = 'daochuArena' + innerTab.value;
    } else if (outerTab.value === 'expedition') {
      // 远征页签
      methodName = 'daochuExpedition' + innerTab.value;
    } else if (outerTab.value === 'slt') {
      // 试炼塔页签
      methodName = 'daochuSlt' + innerTab.value;
    } else if (outerTab.value === 'yylm') {
      // 鱼跃龙门页签
      methodName = 'daochuYylm';
    } else if (outerTab.value === 'szlb') {
      // 神铸灵宝页签
      methodName = 'daochuSzlb';
    }
    else if (outerTab.value === 'zxz') {
      // 诛仙阵页签
      methodName = 'daochuZxz' + innerTab.value;
    }
    else if (outerTab.value === 'myzb') {
      // 牧野争霸页签
      methodName = 'daochuMyzb' + innerTab.value;
    }
    if (methodName) {
      let data = await shark.invoke(methodName);
      if (data) {
        await shark.invoke('@createDownload', data.fileName, data.fileData);
      }
    }
  } catch (err) {
    console.error('导出失败:', err);
  }
};

// 刷新当前页签数据
const refreshCurrentTab = async () => {
  try {
    // 如果正在刷新中，先重置状态
    if (isRefreshing) {
      isRefreshing = false;
    }
    // 基础页签：仅在数据变化时更新，避免无意义加载
    if (outerTab.value === 'hero' && innerTab.value === '0') {
      await refreshBaseIfChanged();
    } else {
      // 显示提示状态
      tipsVisiable.value = true;
      // 刷新数据
      await refreshPanel();
    }
  } catch (err) {
    tipsVisiable.value = true;
    console.error('刷新失败:', err);
    // 确保重置刷新状态
    isRefreshing = false;
  }
};

/**
 * 重载当前页签 - 调用对应的taskName方法
 */
const reloadCurrentTab = async () => {
  try {
    // 获取当前外层页签的配置
    const currentTab = tabConfig.outer.find(tab => tab.key === outerTab.value);

    if (!currentTab || !currentTab.taskName) {
      console.error('当前页签没有配置taskName');
      return;
    }

    // 显示提示状态
    tipsVisiable.value = true;
    // 调用对应的taskName方法
    const result = await shark.invoke('taskStart', currentTab.taskName);
    if (result) {
      // 延迟隐藏提示
      setTimeout(() => {
        tipsVisiable.value = false;
      }, 200);
    } else {
      tipsVisiable.value = false;
    }
  } catch (err) {
    tipsVisiable.value = true;
    console.error('任务启动失败:', err);
  }
};

/**
 * 检查当前页签是否有taskName配置
 */
const hasCurrentTaskName = () => {
  const currentTab = tabConfig.outer.find(tab => tab.key === outerTab.value);
  return currentTab && currentTab.taskName;
};

// 通用的操作处理方法
const handleCommand = async (command, row) => {
  try {
    // 获取第一列的值作为参数
    const firstColumnKey = panelData.value.columns[0]?.key;
    const param = row[firstColumnKey];

    // 从当前内层页签配置中获取方法名
    const currentInnerTabs = tabConfig.inner[outerTab.value];
    const currentTab = currentInnerTabs?.find(tab => tab.key === innerTab.value);
    console.log(currentTab)
    const funcName = currentTab?.funcName;

    if (!funcName) {
      console.error('当前页签没有配置funcName');
      return;
    }

    // 构建参数对象
    const params = {
      key: param,
      command: command,
      ...doitData.value[command] // 展开doit中的配置
    };

    // 调用后端方法
    let ret = await shark.invoke(funcName, params);
    if (ret) {
      //刷新当前页面
      refreshCurrentTab();
    }
  } catch (error) {
    console.error('执行操作失败:', error);
  }
};
let landCountdownTimer = null;
let landAutoRefreshTimer = 0;
/**
 * 将成熟时间字符串转换为距离现在的剩余秒数
 * 支持格式：
 * - HH:MM:SS（纯倒计时字符串）
 * - YYYY/MM/DD HH:MM:SS（绝对时间字符串）
 * - YYYY-MM-DD HH:MM:SS（绝对时间字符串）
 * - YYYY-MM-DDTHH:MM:SS（绝对时间字符串）
 * 若为"已成熟"或非法值，返回0
 * @param {string} timeStr 成熟时间字符串
 * @returns {number} 距离现在的剩余秒数，不合法或已成熟时返回0
 */
const landTimeStringToSeconds = (timeStr) => {
  try {
    if (!timeStr) return 0;
    const str = typeof timeStr === 'string' ? timeStr.trim() : String(timeStr);
    if (str.length === 0) return 0;
    // 纯倒计时：HH:MM:SS
    const hms = str.match(/^(\d{1,2}):(\d{2}):(\d{2})$/);
    if (hms) {
      const h = parseInt(hms[1], 10) || 0;
      const m = parseInt(hms[2], 10) || 0;
      const s = parseInt(hms[3], 10) || 0;
      return h * 3600 + m * 60 + s;
    }

    // 绝对时间：支持 / 或 - 分隔，支持空格或 T 作为日期时间分隔
    const abs = str.match(/^([0-9]{4})[\/-]([0-9]{1,2})[\/-]([0-9]{1,2})(?:[ T]([0-9]{1,2}):([0-9]{2}):([0-9]{2}))$/);
    if (abs) {
      const year = parseInt(abs[1], 10);
      const month = Math.max(0, (parseInt(abs[2], 10) || 1) - 1);
      const day = parseInt(abs[3], 10) || 1;
      const hour = parseInt(abs[4] || '0', 10) || 0;
      const minute = parseInt(abs[5] || '0', 10) || 0;
      const second = parseInt(abs[6] || '0', 10) || 0;
      const target = new Date(year, month, day, hour, minute, second).getTime();
      const diff = Math.floor((target - Date.now()) / 1000);
      return diff > 0 ? diff : 0;
    }

    // 其它格式不支持，返回0
    return 0;
  } catch (e) {
    return 0;
  }
};
/**
 * 将秒数格式化为时间字符串
 * @param {number} totalSeconds 秒数
 * @returns {string} HH:MM:SS
 */
const landSecondsToString = (totalSeconds) => {
  const t = Math.max(0, Number(totalSeconds) || 0);
  const h = Math.floor(t / 3600).toString().padStart(2, '0');
  const m = Math.floor((t % 3600) / 60).toString().padStart(2, '0');
  const s = (t % 60).toString().padStart(2, '0');
  return `${h}:${m}:${s}`;
};
/**
 * 启动土地收获计时倒计时
 * 仅在“魔法池→土地”子页签下运行
 * - 使用行数据中的 `harvestTimeStr` 作为原始成熟时间
 * - 将倒计时文本写入列字段 `ts`（表头为“收获计时”）
 * @returns {void}
 */
const startLandCountdown = () => {
  try {
    if (landCountdownTimer) clearInterval(landCountdownTimer);
    if (!(outerTab.value === 'hero' && innerTab.value === '4')) return;

    // 单次更新函数：根据原始成熟时间计算剩余秒数，并写回 ts
    const updateRows = () => {
      const rows = panelData.value?.data || [];
      for (const row of rows) {
        const sec = landTimeStringToSeconds(row?.harvestTimeStr);
        if (sec === 0) {
          if (row && row.crop_id > 0) {
            row.ts = '已成熟';
          } else {
            row.ts = '';
          }
        } else if (sec > 0) {
          const next = sec - 1;
          row.ts = next <= 0 ? '已成熟' : landSecondsToString(next);
        }
      }
    };

    // 先立即更新一次，避免初始空白
    updateRows();
    // 再每秒更新
    landCountdownTimer = setInterval(updateRows, 1000);
  } catch { }
};
/**
 * 停止土地收获计时倒计时
 * @returns {void}
 */
const stopLandCountdown = () => {
  try {
    if (landCountdownTimer) {
      clearInterval(landCountdownTimer);
      landCountdownTimer = null;
    }
  } catch { }
};

/**
 * 无感刷新“魔法池→土地”子页签数据
 * 不显示加载状态，直接更新数据与列，并维持当前分页
 * @returns {Promise<void>}
 */
const refreshLandSilent = async () => {
  try {
    if (!(outerTab.value === 'hero' && innerTab.value === '4')) return;
    const data = await shark.invoke('getHeroData4');
    let columns = data.columns || [];
    const hasActions = data.doit && Object.keys(data.doit).length > 0;
    if (hasActions && !columns.find(col => col.key === 'action')) {
      columns.push({ name: '功能', key: 'action', width: 80 });
    }
    panelData.value = {
      data: data.data || [],
      columns
    };
    doitData.value = data.doit || {};
    // 维持当前分页，必要时收敛到最大页
    totalItems.value = panelData.value.data.length;
    const maxPage = Math.ceil(totalItems.value / pageSize.value);
    if (maxPage > 0 && currentPage.value > maxPage) {
      currentPage.value = maxPage;
      saveCurrentPage();
    }
    nextTick(() => {
      calculateTableHeight();
      startLandCountdown();
    });
  } catch { }
};
/**
 * 停止“土地”页签无感刷新定时器
 * @returns {void}
 */
const stopLandAutoRefresh = () => {
  try {
    if (landAutoRefreshTimer) {
      window.clearInterval(landAutoRefreshTimer);
      landAutoRefreshTimer = 0;
    }
  } catch { }
};

// 统一的10秒自动刷新计时器（基础/土地共用）
let unifiedAutoRefreshTimer = 0;
/**
 * 启动统一的10秒自动刷新计时器
 * - hero 基础：调用无感刷新（仅在数据变更时更新）
 * - hero 土地：调用是否需要刷新检查，必要时无感刷新
 * 其它页签下计时器空转不做任何事
 */
const startUnifiedAutoRefresh = () => {
  try {
    stopUnifiedAutoRefresh();
    unifiedAutoRefreshTimer = window.setInterval(async () => {
      try {
        if (outerTab.value !== 'hero') return;
        if (innerTab.value === '0') {
          await refreshBaseIfChanged();
        } else if (innerTab.value === '4') {
          const need = await shark.invoke('getNeedRefreshPanel');
          if (need === true) {
            await refreshLandSilent();
          }
        }
      } catch { }
    }, 10000);
  } catch { }
};
/**
 * 停止统一的10秒自动刷新计时器
 */
const stopUnifiedAutoRefresh = () => {
  try {
    if (unifiedAutoRefreshTimer) {
      window.clearInterval(unifiedAutoRefreshTimer);
      unifiedAutoRefreshTimer = 0;
    }
  } catch { }
};
// 监听外层页签变化
watch(outerTab, (newTab, oldTab) => {
  if (newTab !== oldTab && newTab !== undefined) {
    // 如果正在刷新中，先重置状态
    if (isRefreshing) {
      isRefreshing = false;
    }
    // 非“基础”页签切换时，清空并显示加载；基础页签保持现有数据以避免闪烁
    if (!(newTab === 'hero' && innerTab.value === '0')) {
      panelData.value.data = [];
      panelData.value.columns = [];
      doitData.value = {};
      // 重置总条数，页码将在resetPagination中恢复
      totalItems.value = 0;
      tipsVisiable.value = true;
    }

    // 如果切换到有内层页签的外层页签，重置内层页签为第一个
    if (tabConfig.inner[newTab]) {
      innerTab.value = getDefaultInnerTab(newTab);
      // 重置内层页签后，需要重新设置总条数以触发resetPagination恢复新页签的页码
      totalItems.value = 0;
    }

    // 立即加载数据（基础页签仅在变化时更新）
    if (newTab === 'hero' && innerTab.value === '0') {
      refreshBaseIfChanged(true);
      startUnifiedAutoRefresh();
    } else {
      stopUnifiedAutoRefresh();
      refreshPanel();
    }
    // 外层页签切换时同步处理土地倒计时
    if (!(outerTab.value === 'hero' && innerTab.value === '4')) {
      stopLandCountdown();
    }
  }
}, { immediate: false });

// 监听内层页签变化（在竞技场和远征页签下有效）
watch(innerTab, (newTab, oldTab) => {
  if (tabConfig.inner[outerTab.value] && newTab !== oldTab && newTab !== undefined) {
    // 如果正在刷新中，先重置状态
    if (isRefreshing) {
      isRefreshing = false;
    }
    // 非“基础”子页签切换时，清空并显示加载；基础页签保持现有数据
    if (!(outerTab.value === 'hero' && newTab === '0')) {
      panelData.value.data = [];
      panelData.value.columns = [];
      doitData.value = {};
      // 重置总条数，页码将在resetPagination中恢复
      totalItems.value = 0;
      tipsVisiable.value = true;
    }

    // 立即加载数据（基础页签仅在变化时更新）
    if (outerTab.value === 'hero' && newTab === '0') {
      refreshBaseIfChanged(true);
      startUnifiedAutoRefresh();
    } else {
      // 若切到土地页签，也启动统一计时器
      if (outerTab.value === 'hero' && newTab === '4') {
        startUnifiedAutoRefresh();
      } else {
        stopUnifiedAutoRefresh();
      }
      refreshPanel();
    }
    // 内层页签切换时同步处理土地倒计时
    if (!(outerTab.value === 'hero' && innerTab.value === '4')) {
      stopLandCountdown();
    }
  }
}, { immediate: false });


onMounted(() => {
  // 初始化时恢复页码状态
  restoreCurrentPage();
  // 延迟初始化，避免多个页签同时加载导致ResizeObserver错误
  nextTick(() => {
    // 确保只有当前激活的页签才加载数据
    if (outerTab.value === 'hero') { // 默认激活的页签
      if (innerTab.value === '0') {
        refreshBaseIfChanged(true);
        startUnifiedAutoRefresh();
      } else {
        // hero-土地页签也启用统一计时器
        if (innerTab.value === '4') {
          startUnifiedAutoRefresh();
        } else {
          stopUnifiedAutoRefresh();
        }
        refreshPanel();
      }
    }
  });

  // 初始化表格高度
  calculateTableHeight();
  // 添加窗口大小变化监听器
  window.addEventListener('resize', handleResize);
  // 启动统一的10秒自动刷新计时器（基础/土地）
  startUnifiedAutoRefresh();
});

onUnmounted(() => {
  // 移除窗口大小变化监听器
  window.removeEventListener('resize', handleResize);
  stopUnifiedAutoRefresh();
  stopLandCountdown();
  stopLandAutoRefresh();
});
</script>
<style scoped></style>
<template>
  <div>
    <el-tabs v-model="outerTab">
      <el-tab-pane v-for="tab in tabConfig.outer" :key="tab.key" :name="tab.key"
        :disabled="isTabDisabled('outer', tab.key)">
        <template #label>
          <span>
            {{ tab.name }}
            <el-icon v-if="outerTab === tab.key && hasCurrentTaskName()" @click.stop="reloadCurrentTab"
              style="margin-left: 8px; cursor: pointer;" title="启动任务">
              <Lightning />
            </el-icon>
          </span>
        </template>
        <!-- 有子页签的情况 -->
        <template v-if="tabConfig.inner[tab.key] && outerTab === tab.key">
          <el-tabs v-model="innerTab">
            <el-tab-pane v-for="subTab in tabConfig.inner[tab.key]" :key="subTab.key" :name="subTab.key"
              :disabled="isTabDisabled('inner', tab.key, subTab.key)">
              <template #label>
                <span>
                  {{ subTab.name }}
                  <span v-if="subTab.showDonnload && outerTab === tab.key && innerTab === subTab.key"
                    @click.stop="exportData" style="margin-left: 8px; cursor: pointer; color: #409EFF;" title="导出数据">
                    ⬇️
                  </span>
                  <span v-if="outerTab === tab.key && innerTab === subTab.key" @click.stop="refreshCurrentTab"
                    style="margin-left: 8px; cursor: pointer; color: #409EFF;" title="刷新数据">
                    🔄
                  </span>
                </span>
              </template>
              <!-- 顶部加载条 -->
              <div v-show="tableLoading" class="loading-bar"></div>
              <el-table v-loading="tableLoading" :data="paginatedData" :height="tableHeight" style="width: 100%"
                fit="true" :row-style="getRowStyle">
                <el-table-column v-for="column in panelData.columns" :key="column.key" :prop="column.key"
                  :label="column.name" :width="column.width" :fixed="column.key === 'action' ? 'right' : false"
                  fit="true">
                  <template #default="scope">
                    <span v-if="column.key === 'action' && Object.keys(doitData).length > 0">
                      <el-dropdown trigger="click" @command="(command) => handleCommand(command, scope.row)">
                        <span class="el-dropdown-link">
                          操作<i class="el-icon-arrow-down el-icon--right"></i>
                        </span>
                        <template #dropdown>
                          <el-dropdown-menu slot="dropdown">
                            <el-dropdown-item v-for="(value, key) in doitData" :key="key" :command="key">
                              {{ key }}
                            </el-dropdown-item>
                          </el-dropdown-menu>
                        </template>
                      </el-dropdown>
                    </span>
                    <span v-else-if="column.key !== 'action'">{{ scope.row[column.key] }}</span>
                  </template>
                </el-table-column>
              </el-table>
              <!-- 分页组件 -->
              <el-pagination v-if="totalItems > pageSize" class="compact-pagination" small
                @current-change="handlePageChange" @size-change="handleSizeChange" :current-page="currentPage"
                :page-size="pageSize" :total="totalItems" :page-sizes="[10, 15, 20, 50, 100, 200]"
                layout="sizes, prev, pager, next, jumper" style="margin-top: 3px; text-align: center;" />
            </el-tab-pane>
          </el-tabs>
        </template>
      </el-tab-pane>
    </el-tabs>
  </div>
</template>
<style scoped>
/* 顶部加载条样式 */
.loading-bar {
  height: 3px;
  background: linear-gradient(90deg, #409EFF, #79bbff);
  animation: loadingGrow 1s ease-in-out infinite;
}

@keyframes loadingGrow {
  0% {
    width: 0%;
    opacity: 0.7;
  }

  60% {
    width: 85%;
    opacity: 0.9;
  }

  100% {
    width: 100%;
    opacity: 0.7;
  }
}

/* 紧凑分页样式：减半高度与间距 */
:deep(.compact-pagination) {
  font-size: 12px;
  line-height: 22px;
}

:deep(.compact-pagination .el-select) {
  --el-component-size: 22px;
}

:deep(.compact-pagination .el-input__inner) {
  height: 22px;
}

:deep(.compact-pagination .el-pagination__jump .el-input__inner) {
  height: 22px;
}
</style>
