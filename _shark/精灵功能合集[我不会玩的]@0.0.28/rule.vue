<script setup>
import { inject, onMounted, ref, nextTick } from 'vue';
const shark = inject('shark');

/** ========================= UTILS ============ */
/**
 * 格式化时间戳
 * @param {Number} timestamp - 时间戳（支持毫秒/秒）
 * @param {String} format - 格式化模板，默认：YYYY-MM-DD HH:mm:ss
 * @returns {String} 格式化后的时间字符串
 */
function formatTimestamp(timestamp, format = 'YYYY-MM-DD HH:mm:ss') {
  // 处理秒级时间戳（兼容两种格式）
  let time = timestamp;
  if (String(timestamp).length === 10) {
    time = timestamp * 1000;
  }

  const date = new Date(time);
  // 校验时间是否有效
  if (isNaN(date.getTime())) {
    return '无效时间戳';
  }

  // 补零函数：小于10的数字前面加0
  const padZero = (num) => num.toString().padStart(2, '0');

  // 时间字段映射
  const year = date.getFullYear();
  const month = padZero(date.getMonth() + 1);
  const day = padZero(date.getDate());
  const hours = padZero(date.getHours());
  const minutes = padZero(date.getMinutes());
  const seconds = padZero(date.getSeconds());

  // 替换模板
  return format
    .replace('YYYY', year)
    .replace('MM', month)
    .replace('DD', day)
    .replace('HH', hours)
    .replace('mm', minutes)
    .replace('ss', seconds);
}

/**
 * 秒数格式化 → 天·时·分·秒
 * @param {Number} seconds - 总秒数
 * @returns {String} 格式化后的字符串：X天·X小时·X分·X秒
 */
function formatSeconds(seconds) {
  // 计算天、时、分、秒
  const days = Math.floor(seconds / 86400); // 1天 = 86400秒
  const hours = Math.floor((seconds % 86400) / 3600);
  const minutes = Math.floor((seconds % 3600) / 60);
  const remainingSeconds = Math.floor(seconds % 60);

  // 返回带天的格式
  return `${days}天·${hours}小时·${minutes}分·${remainingSeconds}秒`;
}

// containerref
const spriteContainerRef = ref(null);

// 金钻商店数据
const jzShopList = [
  { index: 523, name: '普通精灵玩具X1，购买3次，150金钻', num: 3 },
  { index: 524, name: '初级进修辅导书X1，购买1次(VIP)，100金钻', num: 1 },
  { index: 525, name: '精灵升级药水(小)X5，购买1次，2500金钻', num: 1 },
  { index: 528, name: '花园精华X1，购买3次，30000金钻', num: 3 },
  { index: 526, name: '小鱼苗X1，购买5次，25000金钻', num: 5 },
  { index: 527, name: '萌宠时代X1，购买5次，25000金钻', num: 5 }
];

// 奇遇币商店数据
const qyShopList = [
  { index: 529, name: '星辉硬币X1，购买1次，2400奇遇币', num: 1 },
  { index: 530, name: '小鱼苗X1，购买5次，1500奇遇币', num: 5 },
  { index: 531, name: '萌宠时代X1，购买5次，1500奇遇币', num: 5 },
  { index: 532, name: '精灵升级药水(小)X10，购买1次，250奇遇币', num: 1 },
  { index: 533, name: '普通精灵玩具X1，购买5次，1250奇遇币', num: 5 },
  { index: 534, name: '花园精华X1，购买5次，1000奇遇币', num: 5 },
  { index: 562, name: '服饰硬币X1，购买1次，500奇遇币', num: 1 },
  { index: 563, name: '彩虹燃料瓶X10，购买5次，5000奇遇币', num: 5 },
];

// 其它
const otherShopList = [
  { index: 535, name: '初级进修辅导书X1，购买3次，900人气值', num: 3 },
  { index: 536, name: '花园精华X1，购买3次，300000金币', num: 3 },
];

// 万能币商店数据, 会花光全部的竞技币
const universalCoinShopList = [
  { index: 0, name: '不兑换', },
  { index: 550, name: '绿林盟主X1，700万能币/次', },
  { index: 551, name: '星辉硬币X1，14万能币/次', },
];

// 竞技币自动购买， 会花光全部的竞技币
const battleCoinShopList = [
  { index: 552, name: '萌宠时代X40，560竞技币/次', },
  { index: 553, name: '小鱼苗X20，280竞技币/次', },
  { index: 554, name: '萌宠时代X20，300竞技币/次', },
  { index: 555, name: '小鱼苗X10，150竞技币/次', },
  { index: 556, name: '幸运礼盒X10，100竞技币/次', },
  { index: 557, name: '精灵升级药水(中)X100，300竞技币/次', },
  { index: 558, name: '普通训练糖果X100，500竞技币/次', },
  { index: 559, name: '中级精灵玩具X20，500竞技币/次', },
];

// 精灵仓库道具信息
const performWarehouseItems = [
  {
    id: 2259,
    name: "掌声"
  },
  {
    id: 2260,
    name: "鲜花"
  },
  {
    id: 2261,
    name: "小红心"
  }, {
    id: 2262,
    name: "喝彩"
  },
  { id: 2263, name: "拥抱", type: 37 },
];

// 自定义出售物品
const performWarehouseCustonItems = [
  { id: 2254, name: "装饰品", type: 37 },
  { id: 2255, name: "建材", type: 37 },
  { id: 2258, name: "飞吻", type: 37 },
  { id: 2273, name: "霓虹灯", type: 37 },
  { id: 2274, name: "普通天赋书", type: 37 },
  { id: 2275, name: "遗忘天赋书", type: 37 },
  { id: 2286, name: "高级天赋书", type: 37 },
  { id: 2276, name: "应援棒", type: 37 },
  { id: 2277, name: "灯牌", type: 37 },
  { id: 2280, name: "幸运礼盒", type: 37 },
  { id: 2281, name: "幸运礼券", type: 37 },
  { id: 2424, name: "烟花", type: 37 },
];

// visitOtherCondition 派遣条件
const visitOtherConditions = [
  { index: 0, name: '无条件' },
  { index: 1, name: '至少是小表演场' },
  { index: 2, name: '至少是中表演场' },
  { index: 3, name: '至少是大表演场' },
  { index: 4, name: '至少是初级场馆' },
  { index: 5, name: '至少是中级场馆' },
  { index: 6, name: '至少是高级场馆' },
  { index: 7, name: '至少是初级歌剧院' },
  { index: 8, name: '至少是中级歌剧院' },
  { index: 9, name: '至少是高级歌剧院' },
];

// 月度任务积分兑穿
const monthTaskExchangeList = [
  { id: 1, name: 'SS随机精灵X1', price: 1000 },
  { id: 2, name: '高级技能书X1', price: 150 },
  { id: 3, name: '小鱼苗X100', price: 600 },
  { id: 4, name: '萌宠时代X100', price: 600 },
  { id: 5, name: '高级训练糖果X50', price: 300 },
];

const handleGardenSelectAll = (val) => {
  shark.rule.autoUpgradeGarden = val;
  shark.rule.autoUseToy = val;
  shark.rule.autoReceiveMonthCard = val;
  shark.rule.autoReceiveLorLevelGift = val;
  shark.rule.autoReceiveLordDailyGift = val;
  shark.rule.autoReceiveMonthTaskReward = val;
  shark.rule.autoUpgradeGoldTree = val;
  shark.rule.autoCollectGoldTree = val;
  shark.rule.autoUpgradeSpriteSchool = val;
  shark.rule.autoDailyMatch = val;
  shark.rule.battle = val;
  shark.rule.autoLike = val;
};

const handlePerformSelectAll = (val) => {
  shark.rule.upgradePerforme = val;
  shark.rule.upgradeSponorShip = val;
  shark.rule.collectSponorShip = val;
  shark.rule.expandRepository = val;
  shark.rule.collectPerforme = val;
  shark.rule.performAtHome = val;
  shark.rule.openLuckyBox = val;
  shark.rule.collectDailyTask = val;
  shark.rule.autoCompleteDailyTask = val;
  shark.rule.performAway = val;
}

const addCustomWarehouseSellItem = () => {
  shark.rule.customWarehouseSellItems = [...shark.rule.customWarehouseSellItems, {
    id: '',
    count: 0,
  }];
}

const removeCustomWarehouseSellItem = (id, index) => {
  shark.rule.customWarehouseSellItems = shark.rule.customWarehouseSellItems.filter((item, i) => i !== index);
}

const fontOptions = [
  { label: "system-ui", value: "system-ui" },
  { label: "cursive", value: "cursive" },
  { label: "serif", value: "serif" },
  { label: "sans-serif", value: "sans-serif" },
  { label: "monospace", value: "monospace" },
  { label: "Microsoft YaHei", value: "Microsoft YaHei" },
  { label: "Hiragino Sans GB", value: "Hiragino Sans GB" },
  { label: "PingFang SC", value: "PingFang SC" },
  { label: "Noto Sans SC", value: "Noto Sans SC" },
  { label: "Noto Sans", value: "Noto Sans" },
];

const backgroundFilterOptions = [
  { label: "模糊", value: "blur", unit: "px", defaultValue: "0" },
  { label: "亮度", value: "brightness", unit: "", defaultValue: "1" },
  { label: "对比度 ", value: "contrast", unit: "", defaultValue: "1" },
  { label: "灰度", value: "grayscale", unit: "", defaultValue: "0" },
  { label: "色相旋转 ", value: "hue-rotate", unit: "deg", defaultValue: "0" },
  { label: "反色 ", value: "invert", unit: "", defaultValue: "0" },
  { label: "透明度", value: "opacity", unit: "", defaultValue: "1" },
  { label: "饱和度 ", value: "saturate", unit: "", defaultValue: "1" },
  { label: "褐色调", value: "sepia", unit: "", defaultValue: "0" },
];

const addCustomBackgroundFilter = () => {
  if (!Array.isArray(shark.rule.sprite_custom_backgroundFilter)) {
    shark.rule.sprite_custom_backgroundFilter = [];
  }
  shark.rule.sprite_custom_backgroundFilter = [...shark.rule.sprite_custom_backgroundFilter, {
    filter: 'blur',
    param: '0',
  }];
}

// 删除最后一个背景滤镜
const removeCustomBackgroundFilter = () => {
  if (shark.rule.sprite_custom_backgroundFilter.length > 0) {
    shark.rule.sprite_custom_backgroundFilter = shark.rule.sprite_custom_backgroundFilter.filter((item, i) => i !== shark.rule.sprite_custom_backgroundFilter.length - 1);
    handleCustomBackgroundFilterChange();
  }
}

const getFilterStyle = (filters) => filters.map(item => {
  const matched = backgroundFilterOptions.find(opt => opt.value === item.filter);
  return `${item.filter}(${item.param}${matched?.unit || ''})`;
}).join(' ');

/**=======================精灵培养========================*/
// 精灵培养项目下拉框选项
const spriteTrainProjectOptions = [
  { id: 1, label: "等级", unit: '级', max: 110 },
  { id: 2, label: "星级", unit: '星', max: 5 },
  { id: 3, label: "气质", unit: '级', max: 10 },
  { id: 4, label: "培训", unit: '级', max: 31 },
];

const addNatureProject = () => {
  shark.rule.sprite_natureProjects = [...shark.rule.sprite_natureProjects, {
    id: 1,
    level: 110,
  }];
}

const getNatureProjectUnit = (id) => {
  const matched = spriteTrainProjectOptions.find(opt => opt.id === id);
  return matched?.unit || '';
}

const getNatureProjectMaxLv = (id) => {
  const matched = spriteTrainProjectOptions.find(opt => opt.id === id);
  return matched?.max || 0;
}

const removeNatureProject = (id, index) => {
  shark.rule.sprite_natureProjects = shark.rule.sprite_natureProjects.filter((item, i) => i !== index);
}

/**==========LICENSE==========*/
const license = ref({});
let playerUin = "";

const requestLicense = (method, url, data) => {
  const realUrl = `http://shark-s-license-evqqwjhqkc.cn-hangzhou.fcapp.run/${url}`;
  return fetch(realUrl, {
    method: method,
    headers: {
      "Content-Type": "application/json",
    },
    body: JSON.stringify(data),
  }).then((res) => res.json());
}

const checkLicense = async (qq) => {
  if (!qq) {
    return null;
  }
  const CACHE_KEY = `shark_sprite_pugin_license_${qq}`;
  const getLicense = (licenseList = []) => {
    const permanentLicense = licenseList.find(
      (l) => l.type === "permanent",
    );
    if (permanentLicense) {
      return permanentLicense;
    } else {
      const sortedlicense = licenseList.sort(
        (a, b) => Number(b.activeAt) - Number(a.activeAt),
      );
      return sortedlicense[0];
    }
  }; // 检查缓存
  const cache = localStorage.getItem(CACHE_KEY);
  if (cache) {
    return JSON.parse(cache);
  } else {
    const { ok, data, msg } = await requestLicense("POST", "queryLicense", {
      id: 1,
      qq,
    });
    if (ok === false) {
      // 新用户给一个体验的激活码
      const { ok, data, msg } = await requestLicense("POST", "queryLicense", {
        id: 2,
        activeType: "trial",
      });
      if (ok && data?.length > 0) {
        await activeLicense(data[0], qq);
      }
    } else if (data?.length > 0) {
      const license = getLicense(data); // 更新缓存
      localStorage.setItem(CACHE_KEY, JSON.stringify(license));
      return license;
    }
  }
}

const activeLicense = async (licenseData, qq) => {
  if (!licenseData || !qq) {
    return null;
  }
  const CACHE_KEY = `shark_sprite_pugin_license_${qq}`;
  const { code, used } = licenseData || {};
  if (used) {
    alert(`激活码${code}已使用`);
  } else {
    const { ok, msg, data } = await requestLicense("POST", "activeLicense", {
      qq,
      code,
    });
    if (ok && data) {
      localStorage.setItem(CACHE_KEY, JSON.stringify(data));
      license.value = data;
      alert(msg);
      return data;
    } else {
      alert(msg);
    }
  }
}

const getLicenseExpireTime = (license) => {
  const { type, validDays, activeAt } = license || {};
  if (!activeAt) {
    return '未激活';
  } else if (type === 'permanent') {
    return '永久有效';
  } else {
    // 根据activeAt和validDays计算到期时间，具体到天、小时
    const expireTime = new Date(Number(activeAt));
    expireTime.setDate(expireTime.getDate() + validDays);
    const time = expireTime.getTime() - Date.now();
    return time > 0 ? formatSeconds(time / 1000) : '已过期';
  }
}

const refreshLicense = async (qq) => {
  if (!qq) {
    console.error("缺少参数");
  } else {
    //  清空缓存，从新活去license
    const CACHE_KEY = `shark_sprite_pugin_license_${qq}`;
    localStorage.removeItem(CACHE_KEY);
    license.value = await checkLicense(qq);
    await nextTick();
  }
}

//  license是否有效
const isLicenseValid = (license) => {
  const { type, validDays, activeAt } = license || {};
  if (!activeAt) {
    return false;
  } else if (type === 'permanent') {
    return true;
  } else {
    const expireTime = new Date(Number(activeAt));
    expireTime.setDate(expireTime.getDate() + validDays);
    return expireTime.getTime() > Date.now();
  }
}

const activateCode = ref("");

/*====================== 自定义UI ====================== */
const handleCustomColorChange = (val) => {
  if (isLicenseValid(license.value)) {
    spriteContainerRef.value.$el.style.setProperty('--custom-label-text-color', val);
  }
}

const handleCustomFontChange = (val) => {
  if (isLicenseValid(license.value)) {
    spriteContainerRef.value.$el.style.setProperty('--custom-label-font-family', val);
  }
}

const handleCustomBackgroundColorChange = (val) => {
  if (isLicenseValid(license.value)) {
    spriteContainerRef.value.$el.style.setProperty('--custom-background-color', val);
  }
}

const handleCustomBackgroundImageChange = (val) => {
  if (isLicenseValid(license.value)) {
    spriteContainerRef.value.$el.style.setProperty('--custom-background-image', `url("${val}")`);
    //要把背景色删除
    spriteContainerRef.value.$el.style.setProperty('--custom-background-color', 'transparent');
  }
}

const handleCustomBackgroundFilterChange = () => {
  if (isLicenseValid(license.value)) {
    if (shark.rule.sprite_custom_backgroundFilter.length >= 0) {
      spriteContainerRef.value.$el.style.setProperty('--custom-background-filter', getFilterStyle(shark.rule.sprite_custom_backgroundFilter));
    }
  }
}

const handleCustomFontSizeChange = (val) => {
  if (isLicenseValid(license.value)) {
    spriteContainerRef.value.$el.style.setProperty('--custom-label-text-size', `${val}px`);
  }
}

// 兼容utc时间格式
const adaptUtcDate = ()=>{
  if (shark.rule.sprite_custom_disableTime) {
    const disableTime = shark.rule.sprite_custom_disableTime;
    if (disableTime.length === 2) {
      // 检测是否为 UTC 格式（包含 T 或 Z）
      if (typeof disableTime[0] === 'string' && (disableTime[0].includes('T') || disableTime[0].includes('Z'))) {
        shark.rule.sprite_custom_disableTime = disableTime.map(timeStr => {
          const d = new Date(timeStr);
          return `${String(d.getHours()).padStart(2, '0')}:${String(d.getMinutes()).padStart(2, '0')}:${String(d.getSeconds()).padStart(2, '0')}`;
        });
      }
    }
    return shark.rule.sprite_custom_disableTime;
  }else{
    return [];
  }
}

onMounted(async () => {
  const { code, uin } = await shark.invoke("checkLogin");
  if (code === 1 && uin) {
    license.value = await checkLicense(uin);
    playerUin = uin;
  }
  handleCustomColorChange(shark.rule.sprite_custom_color);
  handleCustomFontChange(shark.rule.sprite_custom_font);
  handleCustomFontSizeChange(shark.rule.sprite_custom_fontSize);
  spriteContainerRef.value.$el.style.setProperty('--custom-label-text-size', `${shark.rule.sprite_custom_fontSize}px`);
  spriteContainerRef.value.$el.style.setProperty('--custom-label-font-family', shark.rule.sprite_custom_font);
  if (shark.rule.sprite_custom_backgroundImage) {
    handleCustomBackgroundImageChange(shark.rule.sprite_custom_backgroundImage);
  } else {
    handleCustomBackgroundColorChange(shark.rule.sprite_custom_backgroundColor);
  }
  handleCustomBackgroundFilterChange();
  adaptUtcDate();
});

</script>

<template>
  <el-tabs tab-position="left" class="sprite-tabs sprite-panel" ref="spriteContainerRef">
    <el-tab-pane label="精灵花园">
      <el-form style="margin-top: 10px" :label-width="shark.rule.sprite_custom_labelWidth" label-position="left">
        <!-- 全选： checkbox -->
        <el-form-item label="全选">
          <el-checkbox @change="handleGardenSelectAll">
          </el-checkbox>
        </el-form-item>

        <div>
          <el-space size="large">
            <!-- 自动升级花园： checkbox -->
            <el-form-item label="升级花园" prop="autoUpgradeGarden">
              <el-checkbox v-model="shark.rule.autoUpgradeGarden" :true-value="true" :false-value="false">
              </el-checkbox>
            </el-form-item>

            <!-- 自动使用玩具： checkbox -->
            <el-form-item label="使用玩具" prop="autoUseToy">
              <el-checkbox v-model="shark.rule.autoUseToy" :true-value="true" :false-value="false">
              </el-checkbox>
            </el-form-item>
          </el-space>
        </div>
        <div>
          <el-space size="large">
            <!-- 粮票月卡领取： checkbox -->
            <el-form-item label="粮票月卡领取" prop="autoReceiveMonthCard">
              <el-checkbox v-model="shark.rule.autoReceiveMonthCard" :true-value="true" :false-value="false">
              </el-checkbox>
            </el-form-item>

            <!--  月度福利任务领取 checkbox -->
            <el-form-item label="月度任务奖励" prop="autoReceiveMonthTaskReward">
              <el-checkbox v-model="shark.rule.autoReceiveMonthTaskReward" :true-value="true" :false-value="false">
              </el-checkbox>
            </el-form-item>
          </el-space>
        </div>

        <div>
          <el-space size="large">
            <!-- 领取御灵领主礼包： checkbox -->
            <el-form-item label="领主等级礼包" prop="autoReceiveLorLevelGift">
              <el-checkbox v-model="shark.rule.autoReceiveLorLevelGift" :true-value="true" :false-value="false">
              </el-checkbox>
            </el-form-item>

            <!-- 领取御灵领主每日礼包： checkbox -->
            <el-form-item label="领主每日礼包" prop="autoReceiveLordDailyGift">
              <el-checkbox v-model="shark.rule.autoReceiveLordDailyGift" :true-value="true" :false-value="false">
              </el-checkbox>
            </el-form-item>
          </el-space>
        </div>

        <div>
          <el-space size="large">
            <!-- 月度福利任务积分兑换 select 单选 -->
            <el-form-item prop="exchangeMonthTaskReward">
              <template #label>
                <span class="custom-text">月度积分兑换</span>
                <el-popover title="功能说明" :width="200" trigger="hover" content="每个物品只能兑换一次，会按顺序依次兑换，前面的兑换之后才会兑换后面的物品。">
                  <template #reference>
                    <i @click.prevent.stop data-v-58697b5c="" class="el-icon-tips"><svg data-v-58697b5c=""
                        xmlns="http://www.w3.org/2000/svg" viewBox="0 0 1024 1024">
                        <path fill="currentColor"
                          d="M512 64a448 448 0 1 1 0 896.064A448 448 0 0 1 512 64m67.2 275.072c33.28 0 60.288-23.104 60.288-57.344s-27.072-57.344-60.288-57.344c-33.28 0-60.16 23.104-60.16 57.344s26.88 57.344 60.16 57.344M590.912 699.2c0-6.848 2.368-24.64 1.024-34.752l-52.608 60.544c-10.88 11.456-24.512 19.392-30.912 17.28a12.99 12.99 0 0 1-8.256-14.72l87.68-276.992c7.168-35.136-12.544-67.2-54.336-71.296-44.096 0-108.992 44.736-148.48 101.504 0 6.784-1.28 23.68.064 33.792l52.544-60.608c10.88-11.328 23.552-19.328 29.952-17.152a12.8 12.8 0 0 1 7.808 16.128L388.48 728.576c-10.048 32.256 8.96 63.872 55.04 71.04 67.84 0 107.904-43.648 147.456-100.416z">
                        </path>
                      </svg></i>
                  </template>
                </el-popover>
              </template>
              <el-select :collapse-tags="false" multiple clearable style="width: 160px"
                v-model="shark.rule.exchangeMonthTaskReward" placeholder="请选择">
                <el-option v-for="item in monthTaskExchangeList" :key="item.id" :label="item.name"
                  :value="item.id"></el-option>
              </el-select>
            </el-form-item>
          </el-space>
        </div>
         
        <!-- 每日培训一次 -->
        <el-form-item prop="autoTrainOnce">
          <template #label>
            <span class="custom-text">每日培训/训练</span>
            <el-popover popper-class="sprite-panel-popover" title="功能说明" :width="200" trigger="hover"
               :content="`每天中12点以后执行。\n1.对双叠以上培训等级最低的精灵进行一次培训 \n2.对该精灵培训值最低的属性使用普通训练糖果`">
              <template #reference>
                <i @click.prevent.stop data-v-58697b5c="" class="el-icon-tips"><svg data-v-58697b5c=""
                    xmlns="http://www.w3.org/2000/svg" viewBox="0 0 1024 1024">
                    <path fill="currentColor"
                      d="M512 64a448 448 0 1 1 0 896.064A448 448 0 0 1 512 64m67.2 275.072c33.28 0 60.288-23.104 60.288-57.344s-27.072-57.344-60.288-57.344c-33.28 0-60.16 23.104-60.16 57.344s26.88 57.344 60.16 57.344M590.912 699.2c0-6.848 2.368-24.64 1.024-34.752l-52.608 60.544c-10.88 11.456-24.512 19.392-30.912 17.28a12.99 12.99 0 0 1-8.256-14.72l87.68-276.992c7.168-35.136-12.544-67.2-54.336-71.296-44.096 0-108.992 44.736-148.48 101.504 0 6.784-1.28 23.68.064 33.792l52.544-60.608c10.88-11.328 23.552-19.328 29.952-17.152a12.8 12.8 0 0 1 7.808 16.128L388.48 728.576c-10.048 32.256 8.96 63.872 55.04 71.04 67.84 0 107.904-43.648 147.456-100.416z">
                    </path>
                  </svg></i>
              </template>
            </el-popover>
          </template>
          <el-checkbox v-model="shark.rule.autoTrainOnce" :true-value="true" :false-value="false">
          </el-checkbox>
        </el-form-item>

        <el-space size="large">
          <!-- 自动升级金钻树： checkbox -->
          <el-form-item label="升级金钻树" prop="autoUpgradeGoldTree">
            <el-checkbox v-model="shark.rule.autoUpgradeGoldTree" :true-value="true" :false-value="false">
            </el-checkbox>
          </el-form-item>
          <!-- 收取金钻树： checkbox -->
          <el-form-item label="收取金钻树" prop="autoCollectGoldTree">
            <el-checkbox v-model="shark.rule.autoCollectGoldTree" :true-value="true" :false-value="false">
            </el-checkbox>
          </el-form-item>
        </el-space>

        <!-- 进修学堂 checkbox -->
        <el-form-item label="进修学堂学习" prop="autoUpgradeSpriteSchool">
          <el-checkbox v-model="shark.rule.autoUpgradeSpriteSchool" :true-value="true" :false-value="false">
          </el-checkbox>
        </el-form-item>

        <!-- 使用进阶辅导书：select -->
        <el-form-item prop="useAdvancedBook">
          <template #label>
            <span class="custom-text">使用辅导书</span>
            <el-popover title="功能说明" :width="200" trigger="hover"
              content="使用规则: 优先使用高级辅导书，剩余时间大于6小时使用高级辅导书，剩余时间大于3小时使用初级辅导书。能用则用：剩余时间小于辅导书缩减时间也会使用，智能使用：剩余时间大于辅导书缩减时间才会使用。">
              <template #reference>
                <i @click.prevent.stop data-v-58697b5c="" class="el-icon-tips"><svg data-v-58697b5c=""
                    xmlns="http://www.w3.org/2000/svg" viewBox="0 0 1024 1024">
                    <path fill="currentColor"
                      d="M512 64a448 448 0 1 1 0 896.064A448 448 0 0 1 512 64m67.2 275.072c33.28 0 60.288-23.104 60.288-57.344s-27.072-57.344-60.288-57.344c-33.28 0-60.16 23.104-60.16 57.344s26.88 57.344 60.16 57.344M590.912 699.2c0-6.848 2.368-24.64 1.024-34.752l-52.608 60.544c-10.88 11.456-24.512 19.392-30.912 17.28a12.99 12.99 0 0 1-8.256-14.72l87.68-276.992c7.168-35.136-12.544-67.2-54.336-71.296-44.096 0-108.992 44.736-148.48 101.504 0 6.784-1.28 23.68.064 33.792l52.544-60.608c10.88-11.328 23.552-19.328 29.952-17.152a12.8 12.8 0 0 1 7.808 16.128L388.48 728.576c-10.048 32.256 8.96 63.872 55.04 71.04 67.84 0 107.904-43.648 147.456-100.416z">
                    </path>
                  </svg></i>
              </template>
            </el-popover>
          </template>
          <el-select clearable style="width: 160px" v-model="shark.rule.useAdvancedBook" placeholder="请选择">
            <el-option label="不使用" value="0"></el-option>
            <el-option label="能用则用" value="1"></el-option>
            <el-option label="智能使用" value="2"></el-option>
          </el-select>
        </el-form-item>

        <!-- 精灵宝库自动抽取： select -->
        <el-form-item label="精灵宝库抽取" prop="autoExtractSpriteBakery" label-position="left">
          <el-select clearable style="width: 160px" v-model="shark.rule.autoExtractSpriteBakery" placeholder="请选择">
            <el-option label="只抽免费" value="1"></el-option>
            <el-option label="使用星辉硬币" value="2"></el-option>
          </el-select>
        </el-form-item>

        <!-- 星辉硬币保留数量 InputNumber -->
        <el-form-item label="星辉硬币保留" prop="spriteBakeryRemain" label-position="left">
          <el-input-number style="width: 160px" v-model="shark.rule.spriteBakeryRemain" :min="0" :max="1000000"
            controls-position="right" />
        </el-form-item>

        <!-- 服饰抽取： select -->
        <el-form-item label="服饰抽取" prop="autoExtractSpriteClothes" label-position="left">
          <el-select clearable style="width: 160px" v-model="shark.rule.autoExtractSpriteClothes" placeholder="请选择">
            <el-option label="只抽免费" value="1"></el-option>
            <el-option label="使用服饰币" value="2"></el-option>
          </el-select>
        </el-form-item>

        <!-- 服饰币保留数量 InputNumber -->
        <el-form-item label="服饰币保留" prop="spriteClothesCoinRemain" label-position="left">
          <el-input-number style="width: 160px" v-model="shark.rule.spriteClothesCoinRemain" :min="0" :max="1000000"
            controls-position="right" />
        </el-form-item>

        <div>
          <el-space size="large">
            <!-- 每日比赛 checkbox -->
            <el-form-item prop="autoDailyMatch">
              <template #label>
                <span class="custom-text">每日比赛</span>
                <el-popover title="功能说明" :width="200" trigger="hover"
                  content="自动参与每日比赛并领奖，根据每日的比赛主题，从全部精灵中选出对应特长属性最高的6只精灵进行比赛。">
                  <template #reference>
                    <i @click.prevent.stop data-v-58697b5c="" class="el-icon-tips"><svg data-v-58697b5c=""
                        xmlns="http://www.w3.org/2000/svg" viewBox="0 0 1024 1024">
                        <path fill="currentColor"
                          d="M512 64a448 448 0 1 1 0 896.064A448 448 0 0 1 512 64m67.2 275.072c33.28 0 60.288-23.104 60.288-57.344s-27.072-57.344-60.288-57.344c-33.28 0-60.16 23.104-60.16 57.344s26.88 57.344 60.16 57.344M590.912 699.2c0-6.848 2.368-24.64 1.024-34.752l-52.608 60.544c-10.88 11.456-24.512 19.392-30.912 17.28a12.99 12.99 0 0 1-8.256-14.72l87.68-276.992c7.168-35.136-12.544-67.2-54.336-71.296-44.096 0-108.992 44.736-148.48 101.504 0 6.784-1.28 23.68.064 33.792l52.544-60.608c10.88-11.328 23.552-19.328 29.952-17.152a12.8 12.8 0 0 1 7.808 16.128L388.48 728.576c-10.048 32.256 8.96 63.872 55.04 71.04 67.84 0 107.904-43.648 147.456-100.416z">
                        </path>
                      </svg></i>
                  </template>
                </el-popover>
              </template>
              <el-checkbox v-model="shark.rule.autoDailyMatch" :true-value="true" :false-value="false">
              </el-checkbox>
            </el-form-item>

            <!-- 竞技排位 checkbox -->
            <el-form-item prop="battle">
              <template #label>
                <span class="custom-text">竞技排位</span>
                <el-popover popper-class="sprite-panel-popover" :dangerously-use-html-string="true" title="功能说明"
                  :width="200" trigger="hover"
                  :content="`自动参与竞技排位并领奖。规则: \n1.先从自己的精灵当中挑选出对应三种比赛主题特长最高的18只精灵组成三个队伍. \n2.每次从三个对手中挑选出最对应基础属性最弱的，判断自己的三个队伍对应的基础属性值(表演、运动、外形)中至少有两个高于对方才进行挑战，否则刷新对手进行下一轮的判断，如果没有刷新次数也会直接挑战最弱的队伍。`">
                  <template #reference>
                    <i @click.prevent.stop data-v-58697b5c="" class="el-icon-tips"><svg data-v-58697b5c=""
                        xmlns="http://www.w3.org/2000/svg" viewBox="0 0 1024 1024">
                        <path fill="currentColor"
                          d="M512 64a448 448 0 1 1 0 896.064A448 448 0 0 1 512 64m67.2 275.072c33.28 0 60.288-23.104 60.288-57.344s-27.072-57.344-60.288-57.344c-33.28 0-60.16 23.104-60.16 57.344s26.88 57.344 60.16 57.344M590.912 699.2c0-6.848 2.368-24.64 1.024-34.752l-52.608 60.544c-10.88 11.456-24.512 19.392-30.912 17.28a12.99 12.99 0 0 1-8.256-14.72l87.68-276.992c7.168-35.136-12.544-67.2-54.336-71.296-44.096 0-108.992 44.736-148.48 101.504 0 6.784-1.28 23.68.064 33.792l52.544-60.608c10.88-11.328 23.552-19.328 29.952-17.152a12.8 12.8 0 0 1 7.808 16.128L388.48 728.576c-10.048 32.256 8.96 63.872 55.04 71.04 67.84 0 107.904-43.648 147.456-100.416z">
                        </path>
                      </svg></i>
                  </template>
                </el-popover>
              </template>
              <el-checkbox v-model="shark.rule.battle" :true-value="true" :false-value="false">
              </el-checkbox>
            </el-form-item>
          </el-space>
        </div>

        <!-- 自动点赞 checkbox -->
        <el-form-item label="荣耀殿堂点赞" prop="autoLike">
          <el-checkbox v-model="shark.rule.autoLike" :true-value="true" :false-value="false">
          </el-checkbox>
        </el-form-item>
      </el-form>
    </el-tab-pane>
    <!-- <el-tab-pane label="常驻活动">常驻活动</el-tab-pane> -->
    <el-tab-pane label="精灵养成">
      <el-form style="margin-top: 10px" :label-width="shark.rule.sprite_custom_labelWidth" label-position="left">

        <!-- 精灵花园自动更换精灵 checkbox -->
        <el-form-item prop="replaceGardenSprite">
          <template #label>
            花园自动轮换
            <el-popover popper-class="sprite-panel-popover" title="功能说明" :width="200" trigger="hover"
              :content="`精灵按照叠数多少的顺序将没达到指定等级的精灵自动更换到精灵花园，将已经达到指定等级的精灵替换下来`">
              <template #reference>
                <i @click.stop data-v-58697b5c="" class="el-icon-tips"><svg data-v-58697b5c=""
                    xmlns="http://www.w3.org/2000/svg" viewBox="0 0 1024 1024">
                    <path fill="currentColor"
                      d="M512 64a448 448 0 1 1 0 896.064A448 448 0 0 1 512 64m67.2 275.072c33.28 0 60.288-23.104 60.288-57.344s-27.072-57.344-60.288-57.344c-33.28 0-60.16 23.104-60.16 57.344s26.88 57.344 60.16 57.344M590.912 699.2c0-6.848 2.368-24.64 1.024-34.752l-52.608 60.544c-10.88 11.456-24.512 19.392-30.912 17.28a12.99 12.99 0 0 1-8.256-14.72l87.68-276.992c7.168-35.136-12.544-67.2-54.336-71.296-44.096 0-108.992 44.736-148.48 101.504 0 6.784-1.28 23.68.064 33.792l52.544-60.608c10.88-11.328 23.552-19.328 29.952-17.152a12.8 12.8 0 0 1 7.808 16.128L388.48 728.576c-10.048 32.256 8.96 63.872 55.04 71.04 67.84 0 107.904-43.648 147.456-100.416z">
                    </path>
                  </svg></i>
              </template>
            </el-popover>
          </template>
          <el-checkbox v-model="shark.rule.replaceGardenSprite" :true-value="true" :false-value="false">
          </el-checkbox>
        </el-form-item>

        <!-- 轮换等级 inputmunber -->
        <el-form-item label="轮换等级" prop="replaceGardenSpriteLevel">
          <el-input-number style="width: 160px" v-model="shark.rule.replaceGardenSpriteLevel" :min="1" :max="110"
            :step="10" />
        </el-form-item>

        <div>
          <el-space>
            <!-- 精灵自动命名 checkbox -->
            <el-form-item prop="autoNameSprite">
              <template #label>
                <span class="custom-text">自动命名</span>
                <el-popover popper-class="sprite-panel-popover" title="功能说明" :width="200" trigger="hover"
                  :content="`命名规则： \n1.壳子命名，将主属性与性格对应的精灵命名为**壳子，如舞蹈壳子、翻滚壳子. \n2.叠命名，将双叠以上的精灵自动命名为n叠(每个百分比算1叠、每个固定属性算0.1叠)，如3舞蹈、2.1艳丽. \n3. 完美精灵命名，将2叠以上且主属性跟性格对应且跟叠属性对应的精灵命名为@name，如@2舞蹈、@2.5舞蹈2跳跃 \n4. 将既没有叠又不是壳子的精灵命名为废材ID，如废材100、废材101`">
                  <template #reference>
                    <i @click.stop data-v-58697b5c="" class="el-icon-tips"><svg data-v-58697b5c=""
                        xmlns="http://www.w3.org/2000/svg" viewBox="0 0 1024 1024">
                        <path fill="currentColor"
                          d="M512 64a448 448 0 1 1 0 896.064A448 448 0 0 1 512 64m67.2 275.072c33.28 0 60.288-23.104 60.288-57.344s-27.072-57.344-60.288-57.344c-33.28 0-60.16 23.104-60.16 57.344s26.88 57.344 60.16 57.344M590.912 699.2c0-6.848 2.368-24.64 1.024-34.752l-52.608 60.544c-10.88 11.456-24.512 19.392-30.912 17.28a12.99 12.99 0 0 1-8.256-14.72l87.68-276.992c7.168-35.136-12.544-67.2-54.336-71.296-44.096 0-108.992 44.736-148.48 101.504 0 6.784-1.28 23.68.064 33.792l52.544-60.608c10.88-11.328 23.552-19.328 29.952-17.152a12.8 12.8 0 0 1 7.808 16.128L388.48 728.576c-10.048 32.256 8.96 63.872 55.04 71.04 67.84 0 107.904-43.648 147.456-100.416z">
                        </path>
                      </svg></i>
                  </template>
                </el-popover>
              </template>
              <el-checkbox v-model="shark.rule.autoNameSprite" :true-value="true" :false-value="false">
              </el-checkbox>
            </el-form-item>

            <!-- 对没有修改过的名字的精灵命名 checkbox -->
            <el-form-item prop="repeatNameSprite">
              <template #label>
                <span class="custom-text">重复命名</span>
                <el-popover popper-class="sprite-panel-popover" title="功能说明" :width="200" trigger="hover"
                  content="是否对已经命名过的精灵再次命名">
                  <template #reference>
                    <i @click.stop data-v-58697b5c="" class="el-icon-tips"><svg data-v-58697b5c=""
                        xmlns="http://www.w3.org/2000/svg" viewBox="0 0 1024 1024">
                        <path fill="currentColor"
                          d="M512 64a448 448 0 1 1 0 896.064A448 448 0 0 1 512 64m67.2 275.072c33.28 0 60.288-23.104 60.288-57.344s-27.072-57.344-60.288-57.344c-33.28 0-60.16 23.104-60.16 57.344s26.88 57.344 60.16 57.344M590.912 699.2c0-6.848 2.368-24.64 1.024-34.752l-52.608 60.544c-10.88 11.456-24.512 19.392-30.912 17.28a12.99 12.99 0 0 1-8.256-14.72l87.68-276.992c7.168-35.136-12.544-67.2-54.336-71.296-44.096 0-108.992 44.736-148.48 101.504 0 6.784-1.28 23.68.064 33.792l52.544-60.608c10.88-11.328 23.552-19.328 29.952-17.152a12.8 12.8 0 0 1 7.808 16.128L388.48 728.576c-10.048 32.256 8.96 63.872 55.04 71.04 67.84 0 107.904-43.648 147.456-100.416z">
                        </path>
                      </svg></i>
                  </template>
                </el-popover>
              </template>
              <el-checkbox v-model="shark.rule.repeatNameSprite" :true-value="true" :false-value="false">
              </el-checkbox>
            </el-form-item>
          </el-space>
        </div>

        <!-- 精灵放生 checkbox 多选, 只放生没有培养过的 -->
        <el-form-item prop="autoReleaseSprite">
          <template #label>
            <span class="custom-text">精灵放生</span>
            <el-popover title="功能说明" :width="200" trigger="hover" content="只放生没有培养过的精灵">
              <template #reference>
                <i @click.stop data-v-58697b5c="" class="el-icon-tips"><svg data-v-58697b5c=""
                    xmlns="http://www.w3.org/2000/svg" viewBox="0 0 1024 1024">
                    <path fill="currentColor"
                      d="M512 64a448 448 0 1 1 0 896.064A448 448 0 0 1 512 64m67.2 275.072c33.28 0 60.288-23.104 60.288-57.344s-27.072-57.344-60.288-57.344c-33.28 0-60.16 23.104-60.16 57.344s26.88 57.344 60.16 57.344M590.912 699.2c0-6.848 2.368-24.64 1.024-34.752l-52.608 60.544c-10.88 11.456-24.512 19.392-30.912 17.28a12.99 12.99 0 0 1-8.256-14.72l87.68-276.992c7.168-35.136-12.544-67.2-54.336-71.296-44.096 0-108.992 44.736-148.48 101.504 0 6.784-1.28 23.68.064 33.792l52.544-60.608c10.88-11.328 23.552-19.328 29.952-17.152a12.8 12.8 0 0 1 7.808 16.128L388.48 728.576c-10.048 32.256 8.96 63.872 55.04 71.04 67.84 0 107.904-43.648 147.456-100.416z">
                    </path>
                  </svg></i>
              </template>
            </el-popover>
          </template>
          <el-checkbox-group v-model="shark.rule.autoReleaseSprite">
            <el-checkbox label="C" :value="9010" />
            <el-checkbox label="B" :value="9009" />
            <el-checkbox label="A" :value="9008" />
            <el-checkbox label="S" :value="9006" />
            <el-checkbox label="S+" :value="9005" />
          </el-checkbox-group>
        </el-form-item>

          <!-- 出售灵果 checkbox 多选 -->
          <el-form-item prop="autoSellFruit">
            <template #label>
            <span class="custom-text">出售灵果</span>
            <el-popover title="功能说明" :width="200" trigger="hover" content="选定品质的灵果会全部出售，请谨慎使用">
              <template #reference>
                <i @click.stop data-v-58697b5c="" class="el-icon-tips"><svg data-v-58697b5c=""
                    xmlns="http://www.w3.org/2000/svg" viewBox="0 0 1024 1024">
                    <path fill="currentColor"
                      d="M512 64a448 448 0 1 1 0 896.064A448 448 0 0 1 512 64m67.2 275.072c33.28 0 60.288-23.104 60.288-57.344s-27.072-57.344-60.288-57.344c-33.28 0-60.16 23.104-60.16 57.344s26.88 57.344 60.16 57.344M590.912 699.2c0-6.848 2.368-24.64 1.024-34.752l-52.608 60.544c-10.88 11.456-24.512 19.392-30.912 17.28a12.99 12.99 0 0 1-8.256-14.72l87.68-276.992c7.168-35.136-12.544-67.2-54.336-71.296-44.096 0-108.992 44.736-148.48 101.504 0 6.784-1.28 23.68.064 33.792l52.544-60.608c10.88-11.328 23.552-19.328 29.952-17.152a12.8 12.8 0 0 1 7.808 16.128L388.48 728.576c-10.048 32.256 8.96 63.872 55.04 71.04 67.84 0 107.904-43.648 147.456-100.416z">
                    </path>
                  </svg></i>
              </template>
            </el-popover>
          </template>
          <el-checkbox-group v-model="shark.rule.autoSellFruit">
            <el-checkbox label="C" :value="9010" />
            <el-checkbox label="B" :value="9009" />
            <el-checkbox label="A" :value="9008" />
            <el-checkbox label="S" :value="9006" />
            <el-checkbox label="S+" :value="9005" />
          </el-checkbox-group>
        </el-form-item>

        <!-- 自动放生废物SS精灵 checkbox-->
        <el-form-item prop="releaseSSprite">
          <template #label>
            <span class="custom-text">放生废物SS</span>
            <el-popover title="功能说明" :width="200" trigger="hover" content="只放生没有培养过的既没叠又不是壳子的SS精灵">
              <template #reference>
                <i @click.stop data-v-58697b5c="" class="el-icon-tips"><svg data-v-58697b5c=""
                    xmlns="http://www.w3.org/2000/svg" viewBox="0 0 1024 1024">
                    <path fill="currentColor"
                      d="M512 64a448 448 0 1 1 0 896.064A448 448 0 0 1 512 64m67.2 275.072c33.28 0 60.288-23.104 60.288-57.344s-27.072-57.344-60.288-57.344c-33.28 0-60.16 23.104-60.16 57.344s26.88 57.344 60.16 57.344M590.912 699.2c0-6.848 2.368-24.64 1.024-34.752l-52.608 60.544c-10.88 11.456-24.512 19.392-30.912 17.28a12.99 12.99 0 0 1-8.256-14.72l87.68-276.992c7.168-35.136-12.544-67.2-54.336-71.296-44.096 0-108.992 44.736-148.48 101.504 0 6.784-1.28 23.68.064 33.792l52.544-60.608c10.88-11.328 23.552-19.328 29.952-17.152a12.8 12.8 0 0 1 7.808 16.128L388.48 728.576c-10.048 32.256 8.96 63.872 55.04 71.04 67.84 0 107.904-43.648 147.456-100.416z">
                    </path>
                  </svg></i>
              </template>
            </el-popover>
          </template>
          <el-checkbox v-model="shark.rule.releaseSSprite" :true-value="true" :false-value="false">
          </el-checkbox>
        </el-form-item>

        <!--精灵培养开关 switch-->
        <el-form-item prop="spriteTrain">
          <template #label>
            <span class="custom-text">精灵培养</span>
            <el-popover title="功能说明" :width="200" trigger="hover" content="为避免浪费资源，只培养双叠以上且叠属性跟精灵主属性一致的精灵">
              <template #reference>
                <i @click.stop data-v-58697b5c="" class="el-icon-tips"><svg data-v-58697b5c=""
                    xmlns="http://www.w3.org/2000/svg" viewBox="0 0 1024 1024">
                    <path fill="currentColor"
                      d="M512 64a448 448 0 1 1 0 896.064A448 448 0 0 1 512 64m67.2 275.072c33.28 0 60.288-23.104 60.288-57.344s-27.072-57.344-60.288-57.344c-33.28 0-60.16 23.104-60.16 57.344s26.88 57.344 60.16 57.344M590.912 699.2c0-6.848 2.368-24.64 1.024-34.752l-52.608 60.544c-10.88 11.456-24.512 19.392-30.912 17.28a12.99 12.99 0 0 1-8.256-14.72l87.68-276.992c7.168-35.136-12.544-67.2-54.336-71.296-44.096 0-108.992 44.736-148.48 101.504 0 6.784-1.28 23.68.064 33.792l52.544-60.608c10.88-11.328 23.552-19.328 29.952-17.152a12.8 12.8 0 0 1 7.808 16.128L388.48 728.576c-10.048 32.256 8.96 63.872 55.04 71.04 67.84 0 107.904-43.648 147.456-100.416z">
                    </path>
                  </svg></i>
              </template>
            </el-popover>
          </template>
          <el-space size="large">
            <el-switch v-model="shark.rule.sprite_enableNature" :active-value="true" :inactive-value="false" />
            <el-button v-if="shark.rule.sprite_enableNature" style="width: 128px;" type="primary"
              @click="addNatureProject">+培养项目</el-button>
          </el-space>
        </el-form-item>

        <div v-if="shark.rule.sprite_enableNature">
          <el-form-item label-width="0" v-for="(item, index) in shark.rule.sprite_natureProjects"
            :key="item.id || index">
            <!-- 项目名称 select 单选-->
            <el-space size="small">
              <span class="custom-text">培养</span>
              <el-form-item prop="id">
                <el-select style="width: 70px" v-model="item.id" placeholder="请选择">
                  <el-option v-for="project in spriteTrainProjectOptions" :key="project.id" :label="project.label"
                    :value="project.id">
                  </el-option>
                </el-select>
              </el-form-item>
              <span class="custom-text">至</span>
              <el-form-item prop="level">
                <el-input-number :max="getNatureProjectMaxLv(item.id)" style="width: 60px" v-model="item.level" :min="0"
                  :controls="false" />
              </el-form-item>
              <span class="custom-text">{{ getNatureProjectUnit(item.id) }}</span>
              <el-button type="danger" size="small" @click="removeNatureProject(item.id, index)">删除</el-button>
            </el-space>
          </el-form-item>
        </div>

        <!-- 禁止培养的特长 select 多选 -->
        <!-- <el-form-item label="禁止培养的特长" prop="disallowedSpecialties">
          <el-select style="width: 160px" v-model="shark.rule.disallowedSpecialties" multiple placeholder="请选择">
            <el-option label="舞蹈" :value="9007" />
            <el-option label="跳跃" :value="9006" />
            <el-option label="游泳" :value="9005" />
            <el-option label="唱歌" :value="9004" />
            <el-option label="奔跑" :value="9003" />
          </el-select>
        </el-form-item> -->
      </el-form>
    </el-tab-pane>
    <el-tab-pane label="精灵家族">
      <el-form style="margin-top: 10px" label-position="left" :label-width="shark.rule.sprite_custom_labelWidth">
        <!-- 自动申请家族 checkbox -->
        <el-form-item label="自动申请家族" prop="autoApplyFamily">
          <el-checkbox v-model="shark.rule.autoApplyFamily" :true-value="true" :false-value="false">
          </el-checkbox>
        </el-form-item>

        <!-- 申请指定编号家族 inputnumber -->
        <el-form-item label="指定家族编号" prop="applyFamilyId">
          <el-input-number style="width: 160px" v-model="shark.rule.applyFamilyId" :controls="false">
          </el-input-number>
        </el-form-item>

        <!-- 家族等级不低于 inputnumber -->
        <el-form-item label="家族等级高于" prop="minFamilyLevel">
          <el-input-number style="width: 160px" v-model="shark.rule.minFamilyLevel" min="1" max="10" :controls="false">
          </el-input-number>
        </el-form-item>

        <!-- 成员数量不少于 inputnumber -->
        <el-form-item label="成员数量高于" prop="minFamilyMember">
          <el-input-number style="width: 160px" v-model="shark.rule.minFamilyMember" min="1" max="90" :controls="false">
          </el-input-number>
        </el-form-item>

        <el-space size="large">
          <!-- 家族战自动报名 checkbox -->
          <el-form-item label="家族战报名" prop="applySpriteFamilyBattle">
            <el-checkbox v-model="shark.rule.applySpriteFamilyBattle" :true-value="true" :false-value="false">
            </el-checkbox>
          </el-form-item>

          <!-- 家族战自领奖 checkbox -->
          <el-form-item label="家族战领奖" prop="collectSpriteFamilyBattle">
            <el-checkbox v-model="shark.rule.collectSpriteFamilyBattle" :true-value="true" :false-value="false">
            </el-checkbox>
          </el-form-item>
        </el-space>

      </el-form>
    </el-tab-pane>
    <el-tab-pane label="表演场">
      <el-form style="margin-top: 10px" label-position="left" :label-width="shark.rule.sprite_custom_labelWidth">
        <!-- 全选： checkbox -->
        <el-form-item label="全选">
          <el-checkbox @change="handlePerformSelectAll">
          </el-checkbox>
        </el-form-item>
        <div>
          <el-space size="large">
            <!-- 自动升级 checkbox -->
            <el-form-item label="自动升级" prop="upgradePerforme">
              <el-checkbox v-model="shark.rule.upgradePerforme" :true-value="true" :false-value="false">
              </el-checkbox>
            </el-form-item>

            <!-- 自动收取赞助箱 checkbox -->
            <el-form-item label="收取赞助箱" prop="collectSponorShip">
              <el-checkbox v-model="shark.rule.collectSponorShip" :true-value="true" :false-value="false">
              </el-checkbox>
            </el-form-item>
          </el-space>
        </div>

        <div>
          <el-space size="large">
            <!-- 仓库扩建 checkbox -->
            <el-form-item label="仓库扩建" prop="expandRepository">
              <el-checkbox v-model="shark.rule.expandRepository" :true-value="true" :false-value="false">
              </el-checkbox>
            </el-form-item>

            <!-- 自动升级赞助箱 checkbox -->
            <el-form-item label="升级赞助箱" prop="upgradeSponorShip">
              <el-checkbox v-model="shark.rule.upgradeSponorShip" :true-value="true" :false-value="false">
              </el-checkbox>
            </el-form-item>
          </el-space>
        </div>

        <!-- 表演场自动编队 checkbox -->
        <!-- <el-form-item label="表演场自动编队" prop="autoForm">
          <el-checkbox v-model="shark.rule.autoForm" :true-value="true" :false-value="false">
          </el-checkbox>
        </el-form-item> -->

        <div>
          <el-space size="large">
            <!-- 自动收取 checkbox -->
            <el-form-item label="表演自动收取" prop="collectPerforme">
              <el-checkbox v-model="shark.rule.collectPerforme" :true-value="true" :false-value="false">
              </el-checkbox>
            </el-form-item>
            <!-- 表演场留家派遣 checkbox -->
            <el-form-item label="精灵留家派遣" prop="performAtHome">
              <el-checkbox v-model="shark.rule.performAtHome" :true-value="true" :false-value="false">
              </el-checkbox>
            </el-form-item>
          </el-space>
        </div>

        <!-- 表演场外出派遣 checkbox -->
        <el-form-item label="精灵外出派遣" prop="performAway">
          <el-checkbox v-model="shark.rule.performAway" :true-value="true" :false-value="false">
          </el-checkbox>
        </el-form-item>

        <!-- 表演场外出派遣条件 select 单选 -->
        <el-form-item label="派遣条件" prop="performAwayCondition">
          <el-select clearable style="width: 160px" v-model="shark.rule.performAwayCondition" placeholder="请选择,只能单选">
            <el-option v-for="item in visitOtherConditions" :key="item.index" :label="item.name" :value="item.index">
            </el-option>
          </el-select>
        </el-form-item>

        <!-- 留家次数 InputNumber -->
        <el-form-item label="留家次数" prop="performAtHomeNum">
          <el-input-number style="width: 160px" v-model="shark.rule.performAtHomeNum" :min="0" :controls="false">
          </el-input-number>
        </el-form-item>

        <!-- 外派次数 InputNumber -->
        <el-form-item label="外派次数" prop="performAwayNum">
          <el-input-number style="width: 160px" v-model="shark.rule.performAwayNum" :min="0" :controls="false">
          </el-input-number>
        </el-form-item>

        <!-- 开启幸运礼盒 checkbox -->
        <el-form-item label="开启神秘礼盒" prop="openLuckyBox">
          <el-checkbox v-model="shark.rule.openLuckyBox" :true-value="true" :false-value="false">
          </el-checkbox>
        </el-form-item>

        <!-- 幸运礼盒保留数量 inputnumber -->
        <el-form-item label="开启次数保留" prop="keepLuckyNum">
          <el-input-number style="width: 160px" v-model="shark.rule.keepLuckyNum" :min="0" :max="80"
            controls-position="right" />
        </el-form-item>

        <div>
          <el-space size="large">
            <!-- 领取每日任务奖励 -->
            <el-form-item label="每日任务奖励" prop="collectDailyTask">
              <el-checkbox v-model="shark.rule.collectDailyTask" :true-value="true" :false-value="false">
              </el-checkbox>
            </el-form-item>

            <!-- 自动完成 -->
            <el-form-item prop="autoCompleteDailyTask">
              <template #label>
                <span class="custom-text">自动完成</span>
                <el-popover popper-class="sprite-panel-popover" title="功能说明" :width="200" trigger="hover"
                  :content="`判断如果以下任务没有完成会自动完成： \n1.自动使用1次一次普通能力药水. \n2.自动打开神秘礼盒一个. \n3.自动踢台3次.`">
                  <template #reference>
                    <i @click.stop data-v-58697b5c="" class="el-icon-tips"><svg data-v-58697b5c=""
                        xmlns="http://www.w3.org/2000/svg" viewBox="0 0 1024 1024">
                        <path fill="currentColor"
                          d="M512 64a448 448 0 1 1 0 896.064A448 448 0 0 1 512 64m67.2 275.072c33.28 0 60.288-23.104 60.288-57.344s-27.072-57.344-60.288-57.344c-33.28 0-60.16 23.104-60.16 57.344s26.88 57.344 60.16 57.344M590.912 699.2c0-6.848 2.368-24.64 1.024-34.752l-52.608 60.544c-10.88 11.456-24.512 19.392-30.912 17.28a12.99 12.99 0 0 1-8.256-14.72l87.68-276.992c7.168-35.136-12.544-67.2-54.336-71.296-44.096 0-108.992 44.736-148.48 101.504 0 6.784-1.28 23.68.064 33.792l52.544-60.608c10.88-11.328 23.552-19.328 29.952-17.152a12.8 12.8 0 0 1 7.808 16.128L388.48 728.576c-10.048 32.256 8.96 63.872 55.04 71.04 67.84 0 107.904-43.648 147.456-100.416z">
                        </path>
                      </svg></i>
                  </template>
                </el-popover>
              </template>
              <el-checkbox v-model="shark.rule.autoCompleteDailyTask" :true-value="true" :false-value="false">
              </el-checkbox>
            </el-form-item>
          </el-space>

          <!-- 仓库出售 select 多选 -->
          <el-form-item label="仓库出售" prop="performWarehouseSell">
            <el-select clearable style="width: 160px" v-model="shark.rule.performWarehouseSell" multiple
              placeholder="请选择,可以多选">
              <el-option v-for="item in performWarehouseItems" :key="item.id" :label="item.name" :value="item.id">
              </el-option>
            </el-select>
          </el-form-item>

          <!-- 自定义出售物品开关 switch-->
          <el-form-item prop="enableCustomWarehouseSell">
            <template #label>
              <span class="custom-text">自定义出售</span>
              <el-popover popper-class="sprite-panel-popover" title="功能说明" :width="200" trigger="hover"
                content="当仓库剩余空间小于指定的数量时，会按照下面设置的规则(从上到下)和保留数量进行出售，直至仓库空剩余空间达到设置的指定剩余空间。">
                <template #reference>
                  <i @click.stop data-v-58697b5c="" class="el-icon-tips"><svg data-v-58697b5c=""
                      xmlns="http://www.w3.org/2000/svg" viewBox="0 0 1024 1024">
                      <path fill="currentColor"
                        d="M512 64a448 448 0 1 1 0 896.064A448 448 0 0 1 512 64m67.2 275.072c33.28 0 60.288-23.104 60.288-57.344s-27.072-57.344-60.288-57.344c-33.28 0-60.16 23.104-60.16 57.344s26.88 57.344 60.16 57.344M590.912 699.2c0-6.848 2.368-24.64 1.024-34.752l-52.608 60.544c-10.88 11.456-24.512 19.392-30.912 17.28a12.99 12.99 0 0 1-8.256-14.72l87.68-276.992c7.168-35.136-12.544-67.2-54.336-71.296-44.096 0-108.992 44.736-148.48 101.504 0 6.784-1.28 23.68.064 33.792l52.544-60.608c10.88-11.328 23.552-19.328 29.952-17.152a12.8 12.8 0 0 1 7.808 16.128L388.48 728.576c-10.048 32.256 8.96 63.872 55.04 71.04 67.84 0 107.904-43.648 147.456-100.416z">
                      </path>
                    </svg></i>
                </template>
              </el-popover>
            </template>
            <el-space size="large">
              <el-switch v-model="shark.rule.enableCustomWarehouseSell" :active-value="true" :inactive-value="false" />
              <el-button v-if="shark.rule.enableCustomWarehouseSell" style="width: 114px" type="primary" size="small"
                @click="addCustomWarehouseSellItem">+添加物品</el-button>
            </el-space>
          </el-form-item>

          <!-- 仓库空间保留数量 inputnumber-->
          <el-form-item label="仓库保留空间" prop="warehouseSpaceReserve" v-if="shark.rule.enableCustomWarehouseSell">
            <el-input-number style="width: 160px" v-model="shark.rule.warehouseSpaceReserve" :min="0" :max="10000"
              :controls="false" />
          </el-form-item>

          <div v-if="shark.rule.enableCustomWarehouseSell">
            <el-form-item label-width="0" v-for="(item, index) in shark.rule.customWarehouseSellItems"
              :key="item.id || index">
              <!-- 选择出售的物品 select 单选-->
              <el-space size="small">
                <span class="custom-text">出售</span>
                <el-form-item prop="itemId">
                  <el-select clearable style="width: 100px" v-model="item.id" placeholder="请选择">
                    <el-option v-for="item in performWarehouseCustonItems" :key="item.id" :label="item.name"
                      :value="item.id">
                    </el-option>
                  </el-select>
                </el-form-item>
                <span class="custom-text">至</span>
                <el-form-item prop="count">
                  <el-input-number style="width: 60px" v-model="item.count" :min="0" :max="10000" :controls="false" />
                </el-form-item>
                <el-button type="danger" size="small"
                  @click="removeCustomWarehouseSellItem(item.id, index)">删除</el-button>
              </el-space>

            </el-form-item>
          </div>
        </div>

      </el-form>
    </el-tab-pane>
    <el-tab-pane label="精灵商店">
      <el-form :label-width="shark.rule.sprite_custom_labelWidth" label-position="left" style="margin-top: 10px">
        <!-- 金钻购买 select 多选 -->
        <el-form-item label="金钻商店" prop="jinzuanBuy">
          <el-select clearable style="width: 160px" v-model="shark.rule.jinzuanBuy" multiple placeholder="请选择,可以多选">
            <el-option v-for="item in jzShopList" :key="item.index" :label="item.name" :value="item.index">
            </el-option>
          </el-select>
        </el-form-item>

        <!-- 奇遇币购买 select 多选 -->
        <el-form-item label="奇遇币商店" prop="qyBuy">
          <el-select clearable style="width: 160px" v-model="shark.rule.qyBuy" multiple placeholder="请选择,可以多选">
            <el-option v-for="item in qyShopList" :key="item.index" :label="item.name" :value="item.index">
            </el-option>
          </el-select>
        </el-form-item>

        <!-- 万能币购买 select 单选 -->
        <el-form-item label="万能币商店" prop="uniBuy">
          <el-select c style="width: 160px" v-model="shark.rule.uniBuy" placeholder="请选择,只能单选">
            <el-option clearable v-for="item in universalCoinShopList" :key="item.index" :label="item.name"
              :value="item.index">
            </el-option>
          </el-select>
        </el-form-item>

        <!-- 竞技币购买 select  单选 -->
        <el-form-item label="竞技币商店" prop="battleCoinBuy">
          <el-select clearable style="width: 160px" v-model="shark.rule.battleCoinBuy" placeholder="请选择,只能单选">
            <el-option v-for="item in battleCoinShopList" :key="item.index" :label="item.name" :value="item.index">
            </el-option>
          </el-select>
        </el-form-item>

        <!-- 其它购买 select 多选 -->
        <el-form-item label="其它商店" prop="otherBuy">
          <el-select clearable style="width: 160px" v-model="shark.rule.otherBuy" multiple placeholder="请选择,可以多选">
            <el-option v-for="item in otherShopList" :key="item.index" :label="item.name" :value="item.index">
            </el-option>
          </el-select>
        </el-form-item>
      </el-form>
    </el-tab-pane>
    <el-tab-pane label="插件设置">
      <el-form style="margin-top: 10px" :label-width="shark.rule.sprite_custom_labelWidth" label-position="left">
        <div>
          <el-space size="large">
            <!-- 字号设置 inputnumber -->
            <el-form-item label="字号设置" prop="sprite_custom_fontSize">
              <el-input-number @change="handleCustomFontSizeChange" v-model="shark.rule.sprite_custom_fontSize"
                :min="12" :max="36" :step="1" controls-position="right" />
            </el-form-item>
          </el-space>
          <!-- 背景色 colorpicker -->
          <el-form-item label="背景颜色" prop="sprite_custom_backgroundColor">
            <el-color-picker @change="handleCustomBackgroundColorChange"
              v-model="shark.rule.sprite_custom_backgroundColor" />
          </el-form-item>

          <!-- 背景图片 input -->
          <el-form-item label="背景图片" prop="sprite_custom_backgroundImage">
            <el-input style="max-width: 160px" @change="handleCustomBackgroundImageChange"
              v-model="shark.rule.sprite_custom_backgroundImage" placeholder="请输入背景图片URL" />
          </el-form-item>

          <div>
            <el-space size="small">
              <el-form-item label="背景滤镜">
                <el-button @click="addCustomBackgroundFilter" type="primary" size="small">添加滤镜</el-button>
                <el-button @click="removeCustomBackgroundFilter" type="danger" size="small">删除滤镜</el-button>
              </el-form-item>
            </el-space>
          </div>

          <div v-for="(bgfilter, index) in shark.rule.sprite_custom_backgroundFilter" :key="index">
            <!-- 背景滤镜 select 单选 -->
            <el-form-item :label="`背景滤镜${index + 1}`" prop="sprite_custom_backgroundFilter">
              <el-select @change="handleCustomBackgroundFilterChange" clearable style="width: 160px"
                v-model="bgfilter.filter" placeholder="请选择">
                <el-option v-for="item in backgroundFilterOptions" :key="item.value" :label="item.label"
                  :value="item.value">
                </el-option>
              </el-select>
            </el-form-item>

            <!-- 滤镜参数 inputnumber string -->
            <el-form-item :label="`滤镜参数${index + 1}`" prop="sprite_custom_backgroundFilterParam">
              <el-input-number style="width: 160px" :min="0" :max="360" :step="0.1"
                @change="handleCustomBackgroundFilterChange" v-model="bgfilter.param" placeholder="请输入" />
            </el-form-item>
          </div>
        </div>

        <!-- 字体颜色设置 checkbox -->
        <el-form-item label="字体颜色" prop="sprite_custom_color">
          <el-color-picker style="max-width: 200px" @change="handleCustomColorChange"
            v-model="shark.rule.sprite_custom_color" />
        </el-form-item>

        <!-- 字体设置 select -->
        <el-form-item label="字体设置" prop="sprite_custom_font">
          <el-select @change="handleCustomFontChange" clearable style="width: 160px"
            v-model="shark.rule.sprite_custom_font" placeholder="请选择">
            <el-option v-for="item in fontOptions" :key="item.value" :label="item.label" :value="item.value">
            </el-option>
          </el-select>
        </el-form-item>

        <!-- 表单标签宽度 inputnumber -->
        <el-form-item label="表单标签宽度" prop="sprite_custom_labelWidth">
          <el-input-number style="width: 160px" v-model="shark.rule.sprite_custom_labelWidth" :min="10" :max="300"
            :step="10" controls-position="right" />
        </el-form-item>

        <!-- 插件停运时间 datepicker -->
        <el-form-item label="周四停运时间" prop="sprite_custom_disableTime">
          <el-time-picker v-model="shark.rule.sprite_custom_disableTime" is-range range-separator="To"
          format="HH:mm:ss" value-format="HH:mm:ss" start-placeholder="Start time" end-placeholder="End time" />
        </el-form-item>
      </el-form>
    </el-tab-pane>
    <el-tab-pane label="赞助催更">
      <el-form style="margin-top: 10px" label-position="left" :label-width="shark.rule.sprite_custom_labelWidth">
        <!-- 收款码 -->
        <el-form-item label="支付宝打赏" prop="sprite_custom_qrcode">
          <el-image style="width: 100px; height: 100px"
            src="https://img.imgos.cn/cdn/20260321/95c828d0512b10b7970627788ad881bd.jpg" :fit="fit" />
        </el-form-item>

        <el-form-item label="微信打赏" prop="sprite_custom_qrcode">
          <el-image style="width: 100px; height: 100px"
            src="https://img.imgos.cn/cdn/20260322/bb6aaefca0a5291b31ccbd423a9bc8ea.jpg" :fit="fit" />
        </el-form-item>

        <!-- VIP权益 -->
        <el-form-item prop="sprite_vip">
          <template #label>
            <span class="custom-text">VIP权益</span>
            <el-popover title="VIP权益说明" :width="200" trigger="hover"
              content="新用户享受三天的试用VIP，后续可以使用激活码激活。VIP享受字体、字号、背景设置等UI个性化功能。">
              <template #reference>
                <i @click.prevent.stop data-v-58697b5c="" class="el-icon-tips"><svg data-v-58697b5c=""
                    xmlns="http://www.w3.org/2000/svg" viewBox="0 0 1024 1024">
                    <path fill="currentColor"
                      d="M512 64a448 448 0 1 1 0 896.064A448 448 0 0 1 512 64m67.2 275.072c33.28 0 60.288-23.104 60.288-57.344s-27.072-57.344-60.288-57.344c-33.28 0-60.16 23.104-60.16 57.344s26.88 57.344 60.16 57.344M590.912 699.2c0-6.848 2.368-24.64 1.024-34.752l-52.608 60.544c-10.88 11.456-24.512 19.392-30.912 17.28a12.99 12.99 0 0 1-8.256-14.72l87.68-276.992c7.168-35.136-12.544-67.2-54.336-71.296-44.096 0-108.992 44.736-148.48 101.504 0 6.784-1.28 23.68.064 33.792l52.544-60.608c10.88-11.328 23.552-19.328 29.952-17.152a12.8 12.8 0 0 1 7.808 16.128L388.48 728.576c-10.048 32.256 8.96 63.872 55.04 71.04 67.84 0 107.904-43.648 147.456-100.416z">
                    </path>
                  </svg></i>
              </template>
            </el-popover>
          </template>
          <span class="custom-text">{{ license?.type === 'trial' ? '试用版' : license?.type === 'permanent' ? '永久版' :
            '无'
            }}</span>
        </el-form-item>

        <!-- LICENSE -->
        <el-form-item label="LICENSE" prop="sprite_custom_license">
          <span class="custom-text">{{ license?.code || '无' }}</span>
        </el-form-item>

        <!-- 激活时间 -->
        <el-form-item label="激活时间" prop="sprite_custom_licenseTime">
          <span class="custom-text">{{ license?.activeAt ? formatTimestamp(Number(license?.activeAt)) : '未激活' }}</span>
        </el-form-item>

        <!-- 剩余时间 -->
        <el-form-item label="剩余时间" prop="sprite_custom_licenseExpireTime">
          <span class="custom-text">{{ getLicenseExpireTime(license) }}</span>
        </el-form-item>

        <!-- 使用激活码 -->
        <el-form-item label="使用激活码" prop="sprite_custom_licenseCode">
          <el-space size="small">
            <el-input placeholder="请输入激活码" v-model="activateCode" />
            <el-button type="primary" @click="activeLicense({ code: activateCode }, playerUin)">激活</el-button>
          </el-space>
        </el-form-item>

        <!-- 更新激活码状态 -->
        <el-form-item prop="sprite_custom_licenseStatus">
          <template #label>
            <span class="custom-text">刷新激活码</span>
            <el-popover title="VIP权益说明" :width="200" trigger="hover" content="VIP信息显示异常时，点击刷新激活码可以重新获取VIP信息">
              <template #reference>
                <i @click.prevent.stop data-v-58697b5c="" class="el-icon-tips"><svg data-v-58697b5c=""
                    xmlns="http://www.w3.org/2000/svg" viewBox="0 0 1024 1024">
                    <path fill="currentColor"
                      d="M512 64a448 448 0 1 1 0 896.064A448 448 0 0 1 512 64m67.2 275.072c33.28 0 60.288-23.104 60.288-57.344s-27.072-57.344-60.288-57.344c-33.28 0-60.16 23.104-60.16 57.344s26.88 57.344 60.16 57.344M590.912 699.2c0-6.848 2.368-24.64 1.024-34.752l-52.608 60.544c-10.88 11.456-24.512 19.392-30.912 17.28a12.99 12.99 0 0 1-8.256-14.72l87.68-276.992c7.168-35.136-12.544-67.2-54.336-71.296-44.096 0-108.992 44.736-148.48 101.504 0 6.784-1.28 23.68.064 33.792l52.544-60.608c10.88-11.328 23.552-19.328 29.952-17.152a12.8 12.8 0 0 1 7.808 16.128L388.48 728.576c-10.048 32.256 8.96 63.872 55.04 71.04 67.84 0 107.904-43.648 147.456-100.416z">
                    </path>
                  </svg></i>
              </template>
            </el-popover>
          </template>
          <el-button type="primary" @click="refreshLicense(playerUin)">刷新</el-button>
        </el-form-item>
      </el-form>
    </el-tab-pane>
  </el-tabs>
</template>
<style>
/* 精灵模块共用个性化样式（panel 与 rule 共享） */
.sprite-panel {
  position: relative;
}

.sprite-panel::after {
  content: '';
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
.sprite-panel .custom-text {
  color: var(--custom-label-text-color) !important;
  font-family: var(--custom-label-font-family) !important;
}

.sprite-panel .el-form-item__label,
.sprite-panel .custom-text {
  font-size: var(--custom-label-text-size) !important;
}

.sprite-panel .el-icon-tips {
  font-size: 16px;
  margin: 2px 4px 0 0;
  width: 16px;
}

.sprite-panel-popover {
  white-space: pre-wrap !important;
}

/* rule.vue 专属样式 */
.sprite-tabs {
  height: calc(100vh - 16px) !important;
}

.sprite-tabs .el-date-editor {
  max-width: 140px;
}
</style>
