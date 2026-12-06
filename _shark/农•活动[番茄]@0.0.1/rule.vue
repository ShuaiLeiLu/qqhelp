<template>
  <div class="fc-layout">
    <!-- ===== 顶部导航栏（7大版块+图标，无开关） ===== -->
    <div class="fc-topnav">
      <div
        v-for="nav in navList"
        :key="nav.key"
        class="fc-nav-item"
        :class="{ 'is-active': activeTab === nav.key }"
        @click="switchTab(nav.key)"
      >
        <span class="fc-nav-icon">{{ nav.icon }}</span>
        <span class="fc-nav-text">{{ nav.name }}</span>
      </div>
    </div>

    <!-- ===== 主体：左侧子导航 + 右侧内容 ===== -->
    <div class="fc-body">
      <!-- 左侧子导航 -->
      <div class="fc-sidebar">
        <div
          v-for="sub in currentSubTabs"
          :key="sub.key"
          class="fc-sub-item"
          :class="{ 'is-active': activeSubTab === sub.key }"
          @click="activeSubTab = sub.key"
        >
          <span class="fc-sub-icon">{{ sub.icon }}</span>
          <span class="fc-sub-text">{{ sub.name }}</span>
        </div>
      </div>

      <!-- 右侧内容区 -->
      <div class="fc-content">
        <!-- ============================== 活动 - 矿山/农场/牧场 ============================== -->
        <div v-if="activeTab === 'activity' && ACT_TABS[activeSubTab]" class="fc-page">
          <div class="fc-plant-bar">
            <el-switch v-model="shark.rule.enable_activity" size="small" inline-prompt
              style="--el-switch-on-color: #13ce66; --el-switch-off-color: #909399;" active-text="活动总开关" inactive-text="已停用" />
            <el-divider direction="vertical" style="height: 20px;" />
            <el-button size="small" type="primary" plain @click="toggleActList(true)">一键全选</el-button>
            <el-button size="small" type="danger" plain @click="toggleActList(false)">一键取消</el-button>
            <span class="fr-hint">每天6点和16点各执行一轮,活动失败每1小时重试一次(失败2次本场不再重试),周活动自动兑换时间为活动最后一天晚上8点,默认兑换顺序大包>中包>小包,状态见面板</span>
          </div>
          <div v-for="(m, i) in actWeekly" :key="m.keys[0]" class="act-item">
            <span class="act-name">{{ i + 1 }}. {{ m.name }}</span>
            <template v-for="k in m.keys" :key="k">
              <el-input v-if="ACT_STR_KEYS[k]" v-model="shark.rule[k]" size="small"
                :placeholder="ACT_STR_KEYS[k]" style="width: 200px" clearable />
              <el-input v-else-if="ACT_ARR_KEYS.includes(k)" :model-value="(shark.rule[k] || []).join(',')"
                @update:model-value="(v) => setActArr(k, v)" size="small"
                :placeholder="actKeyLabel(k) + '(编号,逗号分隔)'" style="width: 170px" clearable />
              <el-checkbox v-else v-model="shark.rule[k]" :label="actKeyLabel(k)" />
            </template>
          </div>
          <div v-if="actWeekly.length && actOthers.length" class="act-divider"></div>
          <div v-for="(m, i) in actOthers" :key="m.keys[0]" class="act-item">
            <span class="act-name">{{ i + 1 }}. {{ m.name }}</span>
            <!-- 矿山工具转换器：开关同1-19排在名字后，开启后才显示配置框 -->
            <template v-if="m.keys[0] === 'app_farm_partConversion'">
              <el-checkbox v-model="shark.rule.app_farm_partConversion" label="开启自动兑换" />
              <div v-if="(shark.rule.app_farm_partConversion || []).includes('开启自动兑换')" class="ptc-wrap">
                <div class="ptc-timerow">
                  <span class="ptc-label">最后一天兑换时间：</span>
                  <el-input v-model="shark.rule.app_farm_partConversion_exTime" size="small" style="width: 100px"
                    placeholder="如 21:00" clearable />
                  <span class="fr-hint">活动最后一天到点后自动按顺序兑换，未到点只记录日志</span>
                </div>
                <div class="ptc-cols">
                  <div v-for="(g, gi) in ptcGroups" :key="g.toolsKey" class="ptc-col">
                    <div class="ptc-colname">{{ g.name }}</div>
                    <div class="ptc-selectbox" @click="openPtcTools(gi)">
                      <span v-if="(shark.rule[g.toolsKey] || []).length" class="ptc-selected">{{ (shark.rule[g.toolsKey] || []).join('、') }}</span>
                      <span v-else class="ptc-placeholder">点击框可以选物品名</span>
                    </div>
                  </div>
                </div>
                <div class="ptc-cols">
                  <div v-for="(g, gi) in ptcGroups" :key="g.orderKey" class="ptc-col">
                    <div class="ptc-colname">{{ g.orderLabel }}</div>
                    <div class="ptc-selectbox" @click="openPtcOrder(gi)">
                      <span v-if="String(shark.rule[g.orderKey] || '').trim()" class="ptc-selected">{{ shark.rule[g.orderKey] }}</span>
                      <span v-else class="ptc-placeholder">点击框可选兑换物品名，点好后按顺序兑换</span>
                    </div>
                  </div>
                </div>
              </div>
            </template>
            <!-- 矿山宝石抽奖：开关同1-19排在名字后，开启后才显示配置框 -->
            <template v-else-if="m.keys[0] === 'kaikaile_enable'">
              <el-checkbox v-model="shark.rule.kaikaile_enable" label="开启抽奖" />
              <div v-if="shark.rule.kaikaile_enable" class="ptc-wrap">
                <div class="ptc-timerow">
                  <el-input v-model="shark.rule.kaikaile_method" size="small"
                    placeholder="抽奖方式 1,1=单抽 1,10=十连" style="width: 200px" clearable />
                  <el-input v-model="shark.rule.kaikaile_open_count" size="small"
                    placeholder="目标总抽数" style="width: 130px" clearable />
                  <el-input v-model="shark.rule.kaikaile_exchange_list" size="small"
                    placeholder="兑换奖品序号1-6,逗号分隔" style="width: 200px" clearable />
                  <el-input v-model="shark.rule.kaikaile_ticket_target" size="small"
                    placeholder="奖券达此数停抽,0不停" style="width: 160px" clearable />
                  <el-input v-model="shark.rule.kaikaile_reserve_baoshi" size="small"
                    placeholder="保留宝石下限" style="width: 130px" clearable />
                  <el-checkbox v-model="shark.rule.kaikaile_the_last_day" label="仅最后一天兑换" />
                </div>
              </div>
            </template>
            <template v-else>
              <template v-for="k in m.keys" :key="k">
                <el-input v-if="ACT_STR_KEYS[k]" v-model="shark.rule[k]" size="small"
                  :placeholder="ACT_STR_KEYS[k]" style="width: 200px" clearable />
                <el-input v-else-if="ACT_ARR_KEYS.includes(k)" :model-value="(shark.rule[k] || []).join(',')"
                  @update:model-value="(v) => setActArr(k, v)" size="small"
                  :placeholder="actKeyLabel(k) + '(编号,逗号分隔)'" style="width: 170px" clearable />
                <el-checkbox v-else v-model="shark.rule[k]" :label="actKeyLabel(k)" />
              </template>
            </template>
          </div>
          <div v-if="!actList.length" class="fc-log-empty">无匹配活动</div>
          <!-- 矿山工具转换器 - 转换物品弹窗 -->
          <el-dialog v-model="ptcToolVis" :title="'选择转换物品 - ' + ptcGroups[ptcToolIdx].name" width="380px" append-to-body>
            <el-checkbox-group v-model="shark.rule[ptcGroups[ptcToolIdx].toolsKey]" class="ptc-toolgroup">
              <el-checkbox v-for="(n, i) in ptcToolNames(ptcToolIdx)" :key="i" :label="n" />
            </el-checkbox-group>
            <div class="ptc-label" style="margin-top: 6px;">勾选的物品才会被转换为积分，都不勾则不转换</div>
            <template #footer>
              <el-button size="small" type="primary" @click="ptcToolVis = false">确定</el-button>
            </template>
          </el-dialog>
          <!-- 矿山工具转换器 - 兑换顺序弹窗 -->
          <el-dialog v-model="ptcOrderVis" :title="ptcGroups[ptcOrderIdx].orderLabel + ' - 按顺序点击物品'" width="440px" append-to-body>
            <div class="ptc-label" style="margin-bottom: 8px;">按顺序点击下面的物品，点好的顺序显示在下方；再点一次可取消</div>
            <div class="ptc-chips">
              <div v-for="(n, i) in ptcExNames(ptcOrderIdx)" :key="i" class="ptc-chip"
                :class="{ picked: ptcOrderPick.includes(i + 1) }" @click="togglePtcPick(i + 1)">
                <span class="ptc-chipnum">{{ i + 1 }}</span>{{ n }}
              </div>
            </div>
            <div class="ptc-orderseq">当前顺序：{{ ptcOrderPick.length ? ptcOrderPick.join(' → ') : '未选择' }}</div>
            <template #footer>
              <el-button size="small" @click="ptcOrderPick = []">清空</el-button>
              <el-button size="small" type="primary" @click="savePtcOrder">确定</el-button>
            </template>
          </el-dialog>
        </div>

        <!-- ============================== 活动 - 浮生若梦 ============================== -->
        <div v-if="activeTab === 'activity' && activeSubTab === 'fsrm'" class="fc-page">
          <div class="act-note act-note-top">每天早上10点后开始自动处理</div>
          <div class="fr-row">
            <span class="fr-label">开关:</span>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.fsrm.enable" size="small" inline-prompt
                style="--el-switch-on-color: #13ce66; --el-switch-off-color: #909399;" active-text="开启" inactive-text="关闭" />
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">自动搜寻:</span>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.fsrm.auto_search" :disabled="!shark.rule.fsrm.enable" size="small" inline-prompt
                style="--el-switch-on-color: #13ce66; --el-switch-off-color: #909399;" active-text="开启" inactive-text="关闭" />
            </div>
          </div>
          <div class="act-note">同意所有: 所有邀请你的,能同意就同意.<br/>只限邀请: 只同意邀请列表里的,其他的不处理.<br/>拒绝非邀: 只同意邀请列表里的,其他的自动拒绝</div>
          <div class="fr-row">
            <span class="fr-label">接受模式:</span>
            <div class="fr-ctrl">
              <el-select v-model="shark.rule.fsrm.agree_model" :disabled="!shark.rule.fsrm.enable" size="small" style="width: 150px">
                <el-option label="同意所有" :value="0" />
                <el-option label="只限邀请" :value="1" />
                <el-option label="拒绝非邀" :value="2" />
              </el-select>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">邀请列表:</span>
            <div class="fr-ctrl" style="flex: 1; min-width: 0;">
              <el-input v-model="shark.rule.fsrm.invite_qq_list" type="textarea" :rows="8" :disabled="!shark.rule.fsrm.enable"
                placeholder="请输入被邀请的QQ号, 可使用任意符号分隔" style="width: 100%" />
            </div>
          </div>
        </div>

        <!-- ============================== 活动 - 鱼跃龙门 ============================== -->
        <div v-if="activeTab === 'activity' && activeSubTab === 'yylm'" class="fc-page">
          <div class="act-note act-note-top">每天早上10点后开始自动处理</div>
          <div class="fr-row">
            <span class="fr-label">开关:</span>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.yylm.enable" size="small" inline-prompt
                style="--el-switch-on-color: #13ce66; --el-switch-off-color: #909399;" active-text="开启" inactive-text="关闭" />
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">自动跳跃:</span>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.yylm.auto_jump" :disabled="!shark.rule.yylm.enable" size="small" inline-prompt
                style="--el-switch-on-color: #13ce66; --el-switch-off-color: #909399;" active-text="开启" inactive-text="关闭" />
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">领取高度奖励:</span>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.yylm.auto_get" :disabled="!shark.rule.yylm.enable" size="small" inline-prompt
                style="--el-switch-on-color: #13ce66; --el-switch-off-color: #909399;" active-text="开启" inactive-text="关闭" />
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">领取助力排行榜奖励:</span>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.yylm.auto_get_rank_gift" :disabled="!shark.rule.yylm.enable" size="small" inline-prompt
                style="--el-switch-on-color: #13ce66; --el-switch-off-color: #909399;" active-text="开启" inactive-text="关闭" />
            </div>
          </div>
          <div class="act-note">同意所有: 所有邀请你的,能同意就同意.<br/>只限邀请: 只同意邀请列表里的,其他的不处理.<br/>拒绝非邀: 只同意邀请列表里的,其他的自动拒绝</div>
          <div class="fr-row">
            <span class="fr-label">接受模式:</span>
            <div class="fr-ctrl">
              <el-select v-model="shark.rule.yylm.agree_model" :disabled="!shark.rule.yylm.enable" size="small" style="width: 150px">
                <el-option label="同意所有" :value="0" />
                <el-option label="只限邀请" :value="1" />
                <el-option label="拒绝非邀" :value="2" />
              </el-select>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">邀请列表:</span>
            <div class="fr-ctrl" style="flex: 1; min-width: 0;">
              <el-input v-model="shark.rule.yylm.invite_qq_list" type="textarea" :rows="8" :disabled="!shark.rule.yylm.enable"
                placeholder="请输入被邀请的QQ号, 可使用任意符号分隔" style="width: 100%" />
            </div>
          </div>
        </div>

        <!-- ============================== 活动 - 舌尖美食 ============================== -->
        <div v-if="activeTab === 'activity' && activeSubTab === 'sjms'" class="fc-page">
          <div class="act-note act-note-top">此活动不会自动种植,请先自行种植所需材料!<br/>活动最后一天晚上8点后会随缘提交与刷新,<br/>如有更高要求,请在最后一天晚上8点前手动处理!!</div>
          <div class="fr-row">
            <span class="fr-label">开关:</span>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.sjms.enable" size="small" inline-prompt
                style="--el-switch-on-color: #13ce66; --el-switch-off-color: #909399;" active-text="开启" inactive-text="关闭" />
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">领取体力智慧点:</span>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.sjms.free" :disabled="!shark.rule.sjms.enable" size="small" inline-prompt
                style="--el-switch-on-color: #13ce66; --el-switch-off-color: #909399;" active-text="开启" inactive-text="关闭" />
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">制作美食:</span>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.sjms.cook" :disabled="!shark.rule.sjms.enable" size="small" inline-prompt
                style="--el-switch-on-color: #13ce66; --el-switch-off-color: #909399;" active-text="开启" inactive-text="关闭" />
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">领取点亮礼包:</span>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.sjms.map" :disabled="!shark.rule.sjms.enable" size="small" inline-prompt
                style="--el-switch-on-color: #13ce66; --el-switch-off-color: #909399;" active-text="开启" inactive-text="关闭" />
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">领取美食礼包:</span>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.sjms.meishi" :disabled="!shark.rule.sjms.enable" size="small" inline-prompt
                style="--el-switch-on-color: #13ce66; --el-switch-off-color: #909399;" active-text="开启" inactive-text="关闭" />
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">兑换勋章礼盒:</span>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.sjms.xunzhang" :disabled="!shark.rule.sjms.enable" size="small" inline-prompt
                style="--el-switch-on-color: #13ce66; --el-switch-off-color: #909399;" active-text="开启" inactive-text="关闭" />
            </div>
          </div>
          <div class="act-note">由于活动可领体力大于所有菜谱所需体力,<br/>而且后期重复菜谱多,很难刷到没做过的,<br/>导致智慧点刷完了,体力还有很多的情况,<br/>所以需要重复提交低体力菜谱来当刷新.<br/>因为每个菜谱所需体力为[区域+1],<br/>所以推荐使用前面几个区域来重复提交</div>
          <div class="fr-row">
            <span class="fr-label">可重复提交:</span>
            <div class="fr-ctrl">
              <el-checkbox v-for="pid in 7" :key="pid" :label="pid" :disabled="!shark.rule.sjms.enable"
                :model-value="(shark.rule.sjms.cook_area || []).includes(pid)"
                @update:model-value="(v) => toggleActArea(shark.rule.sjms, pid, v)" />
            </div>
          </div>
        </div>

      </div>
    </div>
  </div>
</template>

<script setup>import { inject, ref, computed, onMounted, onUnmounted } from 'vue';

const shark = inject('shark');

// ===== 版块联动：规则页切换版块时记录，面板页打开时自动跳转到同版块 =====
const UI_TAB_KEY = 'nchd_ui_tab';

// ===== 顶部导航栏配置（单版块插件：只保留「农•活动」版块） =====
const navList = [
  { key: 'activity', name: '农•活动', icon: '🎉' },
];

// ===== 左侧子导航配置 =====
const subTabsMap = {
  activity: [
    { key: 'farm', name: '农场', icon: '🌱' },
    { key: 'mine', name: '矿山', icon: '⛏️' },
    { key: 'pasture', name: '牧场', icon: '🐑' },
    { key: 'fsrm', name: '浮生若梦', icon: '🌸' },
    { key: 'yylm', name: '鱼跃龙门', icon: '🐟' },
    { key: 'sjms', name: '舌尖美食', icon: '🍚' },
  ],
};

const activeTab = ref('activity');
const activeSubTab = ref('farm');

const currentNav = computed(() => navList.find((n) => n.key === activeTab.value));
const currentSubTabs = computed(() => subTabsMap[activeTab.value] || []);

function switchTab(key) {
  activeTab.value = key;
  const subs = subTabsMap[key] || [];
  activeSubTab.value = subs.length ? subs[0].key : '';
  try { localStorage.setItem(UI_TAB_KEY, key); } catch {}
}

// 版块联动（双向）：面板页切换版块时，规则页实时跟随
function onStorageTab(e) {
  if (e.key === UI_TAB_KEY && e.newValue && navList.some((n) => n.key === e.newValue) && e.newValue !== activeTab.value) {
    switchTab(e.newValue);
  }
}

// ===== 活动汇总（111个活动模块，执行调度见 src/activity.js） =====
// ===== 活动模块清单（由 registry.json + 模块体扫描生成） =====
const ACTIVITY_MODULES = [
  // ===== 矿山（按记事本顺序） =====
  { name: "矿山周礼包", type: "mine", keys: ["app_farm_zhoulibao"] },
  { name: "矿山通行证", type: "mine", keys: ["app_farm_passport_master", "app_farm_passport_master_final", "app_farm_passport_normal", "app_farm_passport_normal_final"] },
  { name: "矿山大富翁", type: "mine", keys: ["app_farm_dafuweng", "app_farm_dafuweng_exchange"] },
  { name: "矿山幸运彩币", type: "mine", keys: ["app_farm_caibi"] },
  { name: "矿山星空祈愿", type: "mine", keys: ["app_farm_xingkongqiyuan", "app_farm_xingkongqiyuan_exchange"] },
  { name: "矿山星爵福利", type: "mine", keys: ["app_farm_xingjue"] },
  { name: "矿山新年矿工", type: "mine", keys: ["app_farm_xinniankuanggong", "app_farm_xinniankuanggong_get", "app_farm_xinniankuanggong_time_get"] },
  { name: "矿山礼包特卖", type: "mine", keys: ["app_farm_libaotemai"] },
  { name: "矿山矿工糖果", type: "mine", keys: ["app_farm_tangguo"] },
  { name: "矿山矿工合成", type: "mine", keys: ["app_farm_kuanggonghecheng"] },
  { name: "矿山考古时代", type: "mine", keys: ["app_farm_kaogushidai"] },
  { name: "矿山更新礼包", type: "mine", keys: ["app_farm_update_gift"] },
  { name: "矿山消费星钻礼", type: "mine", keys: ["app_farm_xfshl"] },
  { name: "矿山限时分享礼", type: "mine", keys: ["app_farm_activitymineunearth", "app_farm_activitymineunearthChange"] },
  { name: "矿山十四日签到", type: "mine", keys: ["app_farm_fourteenqiandao"] },
  { name: "矿山全服积分礼", type: "mine", keys: ["app_farm_goldvein"] },
  { name: "矿山全额返利购", type: "mine", keys: ["app_farm_fanligou"] },
  { name: "矿山七日祈愿礼", type: "mine", keys: ["app_farm_qiriqiyuanli"] },
  { name: "矿山竞技场礼包", type: "mine", keys: ["app_farm_jingjichang_gift"] },
  { name: "矿山新年的一封信", type: "mine", keys: ["app_farm_newyear"] },
  { name: "矿山隐秘的铂金矿洞", type: "mine", keys: ["app_farm_bojinmine", "farm_jingzuanmijing_exchange"] },
  { name: "矿山金鼎精气大爆发", type: "mine", keys: ["app_farm_jingding"] },
  { name: "矿山星钻月度充值返利", type: "mine", keys: ["app_farm_ydczfl", "app_farm_ydczfl_7000"] },
  { name: "矿山宝石抽奖", type: "mine", keys: ["kaikaile_enable", "kaikaile_method", "kaikaile_open_count", "kaikaile_exchange_list", "kaikaile_ticket_target", "kaikaile_reserve_baoshi", "kaikaile_the_last_day"] },
  { name: "矿山工具转换器", type: "mine", keys: ["app_farm_partConversion", "app_farm_partConversion_exTime", "app_farm_partConversion_order_xsmpy", "app_farm_partConversion_order_gjsp", "app_farm_partConversion_order_cjjj", "app_farm_partConversion_tools_xsmpy", "app_farm_partConversion_tools_gjsp", "app_farm_partConversion_tools_cjjj"] },
  // ===== 农场（按名字长度升序） =====
  { name: "农场摩天轮", type: "farm", keys: ["farm_motianlun"] },
  { name: "农场放烟花", type: "farm", keys: ["farm_fangyanhua", "farm_fangyanhua_exchange"] },
  { name: "农场放天灯", type: "farm", keys: ["farm_fangtiandeng", "farm_fangtiandeng_exchange"] },
  { name: "农场周口令", type: "farm", keys: ["farm_zhoukouling"] },
  { name: "农场招财猫", type: "farm", keys: ["farm_zhaocaimao"] },
  { name: "农场通行证", type: "farm", keys: ["farm_passport_master", "farm_passport_master_final", "farm_passport_normal", "farm_passport_normal_final"] },
  { name: "农场周一翻牌", type: "farm", keys: ["farm_zhouyifanpai"] },
  { name: "农场捕鱼补领", type: "farm", keys: ["farm_buyubuling"] },
  { name: "农场奖励补领", type: "farm", keys: ["farm_jianglibuling"] },
  { name: "农场月度签到", type: "farm", keys: ["farm_month_signin"] },
  { name: "农场等级礼包", type: "farm", keys: ["farm_dengjilibao"] },
  { name: "农场晶钻月卡", type: "farm", keys: ["farm_jingzuanyueka"] },
  { name: "农场神兵现世", type: "farm", keys: ["farm_shenbingxianshi"] },
  { name: "农场守卫培养", type: "farm", keys: ["farm_shouweipeiyang"] },
  { name: "农场黄钻礼包", type: "farm", keys: ["farm_yellow_gift"] },
  { name: "农场月度礼包", type: "farm", keys: ["farm_yuedulibao"] },
  { name: "农场丰收好礼", type: "farm", keys: ["farm_fengshouhaoli", "farm_fengshouhaoli_exchange"] },
  { name: "农场欢乐福袋", type: "farm", keys: ["farm_huanlefudai", "farm_huanlefudai_exchange"] },
  { name: "农场山海洪荒", type: "farm", keys: ["farm_showweijinjie3", "farm_showweijinjie3_exchange"] },
  { name: "农场童年记忆", type: "farm", keys: ["farm_tongnianjiyi", "farm_tongnianjiyi_exchange"] },
  { name: "农场仙皇点将", type: "farm", keys: ["farm_xianhuangdianjiang", "farm_xianhuangdianjiang_bet", "farm_xianhuangdianjiang_exchange"] },
  { name: "农场新春红包", type: "farm", keys: ["farm_xincunhongbao", "farm_xincunhongbao_exchange"] },
  { name: "农场新想饰成", type: "farm", keys: ["farm_xinxiangshicheng", "farm_xinxiangshicheng_exchange"] },
  { name: "农场七日签到", type: "farm", keys: ["farm_sevenqiandao"] },
  { name: "农场物华弥新", type: "farm", keys: ["farm_wuhuamixin", "farm_wuhuamixin_exchange"] },
  { name: "农场唤友重聚", type: "farm", keys: ["farm_friend", "farm_friend_no"] },
  { name: "农场言灵抽卡", type: "farm", keys: ["farm_yanlingchouka", "farm_yanlingchouka_exchange", "farm_yanlingchouka_free"] },
  { name: "农场春节礼包", type: "farm", keys: ["farm_spring"] },
  { name: "农场晶池聚韵", type: "farm", keys: ["farm_jingzuanmijing", "farm_jingzuanmijing_exchange"] },
  { name: "农场喜迎周年", type: "farm", keys: ["farm_lingshi"] },
  { name: "农场暮光传记", type: "farm", keys: ["farm_muguang", "farm_muguang_exchange", "farm_muguang_gongde", "farm_muguang_dianji"] },
  { name: "农场言灵签到", type: "farm", keys: ["farm_yanling"] },
  { name: "农场感恩回馈", type: "farm", keys: ["farm_backgift"] },
  { name: "农场新微端礼包", type: "farm", keys: ["farm_weiduan_week_gift"] },
  { name: "农场活跃大礼包", type: "farm", keys: ["farm_huoyuelibao"] },
  { name: "农场全民礼包一", type: "farm", keys: ["farm_buchanggift"] },
  { name: "农场全民礼包二", type: "farm", keys: ["farm_buchanggift2"] },
  { name: "农场VIP礼包", type: "farm", keys: ["farm_vipgift"] },
  { name: "农场元旦腊梅香", type: "farm", keys: ["farm_lameixiang", "farm_lameixiang_exchange"] },
  { name: "农场深海转转乐", type: "farm", keys: ["farm_zhuanzhuanle", "farm_zhuanzhuanle_exchange", "farm_zhuanzhuanle_exchangeon20"] },
  { name: "农场守卫进阶一", type: "farm", keys: ["farm_showweijinjie"] },
  { name: "农场守卫进阶二", type: "farm", keys: ["farm_showweijinjie2", "farm_showweijinjie2_exchange"] },
  { name: "农场探索桃花源", type: "farm", keys: ["farm_tansuotaohuayuan", "farm_tansuotaohuayuan_exchange"] },
  { name: "农场VIP每日礼包", type: "farm", keys: ["farm_vipdaygift"] },
  // ===== 牧场（按名字长度升序） =====
  { name: "牧场聚宝盆", type: "pasture", keys: ["pasture_jubaopeng"] },
  { name: "牧场敲罐子", type: "pasture", keys: ["pasture_qiaoguanzi"] },
  { name: "牧场风云录", type: "pasture", keys: ["pasture_qinlaomuchangzhu"] },
  { name: "牧场狂欢礼", type: "pasture", keys: ["pasture_kuanghuanli"] },
  { name: "牧场月度签到", type: "pasture", keys: ["pasture_month_signin"] },
  { name: "牧场微端礼包", type: "pasture", keys: ["pasture_weiduan_gift"] },
  { name: "牧场全民礼包", type: "pasture", keys: ["pasture_buchanggift"] },
  { name: "牧场冰雪钓鱼", type: "pasture", keys: ["pasture_bingxuediaoyu", "pasture_bingxuediaoyu_exchange"] },
  { name: "牧场游园寻宝", type: "pasture", keys: ["pasture_youyuanxunbao", "pasture_youyuanxunbao_exchange"] },
  { name: "牧场保护环境", type: "pasture", keys: ["pasture_baohuhuanjing", "pasture_baohuhuanjing_exchange"] },
  { name: "牧场周年庆典", type: "pasture", keys: ["pasture_zhounianqingdian"] },
  { name: "牧场精灵秘宝", type: "pasture", keys: ["pasture_jinglingmibao", "pasture_jinglingmibao_exchange"] },
  { name: "牧场收获时光", type: "pasture", keys: ["pasture_shouhuo_shiguang", "pasture_shouhuo_shiguang_exchange", "pasture_shouhuo_shiguang_list", "pasture_shouhuo_shiguang_lp"] },
  { name: "牧场精灵联欢", type: "pasture", keys: ["pasture_lian_huan"] },
  { name: "牧场精灵奇遇", type: "pasture", keys: ["jing_ling_qi_yu_raffle", "pasture_jing_ling_qi_yu", "pasture_jing_ling_qi_yu_exchange"] },
  { name: "牧场天子围猎", type: "pasture", keys: ["pasture_tianziweilie"] },
  { name: "牧场御灵领主", type: "pasture", keys: ["pasture_yulinglingzhu"] },
  { name: "牧场精灵宝库", type: "pasture", keys: ["pasture_jinglingbaoku"] },
  { name: "牧场SS精灵", type: "pasture", keys: ["pasture_yuedu"] },
  { name: "牧场花灵秘境", type: "pasture", keys: ["farm_hualingmijing", "farm_jingzuanmijing_exchange"] },
  { name: "牧场新春活动", type: "pasture", keys: ["pasture_springfestival", "pasture_springfestival_exchange"] },
  { name: "牧场黄钻礼包", type: "pasture", keys: ["pasture_yellow_gift"] },
  { name: "牧场幸运九宫格", type: "pasture", keys: ["pasture_jiugongge_signin"] },
  { name: "牧场星座幸运珠", type: "pasture", keys: ["pasture_xingzuoxingyunzhu", "pasture_xingzuoxingyunzhu_exchange"] },
  { name: "牧场活跃大礼包", type: "pasture", keys: ["pasture_huoyuelibao"] },
  { name: "牧场口琴的魔力", type: "pasture", keys: ["pasture_kuoqindemoli", "pasture_kuoqindemoli_exchange"] },
  { name: "牧场神秘的陶罐", type: "pasture", keys: ["pasture_shenmitaoguan", "pasture_shenmitaoguan_exchange"] },
  { name: "牧场集福送好礼", type: "pasture", keys: ["pasture_xincunhongbao", "pasture_xincunhongbao_exchange"] },
  { name: "牧场幸运小海星", type: "pasture", keys: ["pasture_xingyunxiaohaixing", "pasture_xingyunxiaohaixing_exchange"] },
  { name: "牧场VIP礼包", type: "pasture", keys: ["pasture_vipgift"] },
  { name: "牧场冰雪好运礼", type: "pasture", keys: ["pasture_christmas_luck_gift", "pasture_christmas_luck_gift_exchange"] },
  { name: "牧场全额返利购", type: "pasture", keys: ["pasture_quanefanli"] },
  { name: "牧场欢乐表演季", type: "pasture", keys: ["pasture_biaoyanentrance"] },
  { name: "牧场超级比赛周", type: "pasture", keys: ["pasture_superraceweek"] },
  { name: "牧场表演体力月卡", type: "pasture", keys: ["pasture_biaoyanyueka"] },
  { name: "牧场VIP幸运礼", type: "pasture", keys: ["pasture_vipxingyunli"] },
  { name: "牧场每日VIP礼包", type: "pasture", keys: ["pasture_vipdaygift"] },
  { name: "牧场粮票月卡", type: "pasture", keys: ["pasture_liangpiaoyueka"] },
];

// 子页key → 活动type映射（矿山=app类活动）
const ACT_TABS = { mine: 'mine', farm: 'farm', pasture: 'pasture' };

// 字符串型规则键（渲染为输入框，值为提示文案）
const ACT_STR_KEYS = {
  pasture_shouhuo_shiguang_list: '兑换物品编号1-13,逗号分隔',
  kaikaile_method: '抽奖方式 1,1=单抽 1,10=十连',
  kaikaile_open_count: '目标总抽数',
  kaikaile_exchange_list: '兑换奖品序号1-6,逗号分隔',
  kaikaile_ticket_target: '奖券达此数停抽,0不停',
  kaikaile_reserve_baoshi: '保留宝石下限',
};

// 数组型规则键（渲染为编号输入框，逗号分隔）
const ACT_ARR_KEYS = ['app_farm_partConversion', 'app_farm_partConversionExchange'];

// 特殊键标签（后缀映射覆盖不到的）
const ACT_KEY_LABELS = {
  farm_friend_no: '不做260分唤友任务',
  app_farm_activitymineunearthChange: '自动开随机包裹',
  jing_ling_qi_yu_raffle: '自动抽奖',
  pasture_shouhuo_shiguang_lp: '跳过粮票物品(1-6)',
  app_farm_xinniankuanggong_get: '领取奖励',
  app_farm_xinniankuanggong_time_get: '限时奖励',
  app_farm_ydczfl_7000: '7000档礼包',
  kaikaile_enable: '开启抽奖',
  kaikaile_the_last_day: '仅最后一天兑换',
};

// 规则键展示标签：按后缀语义映射
function actKeyLabel(k) {
  if (ACT_KEY_LABELS[k]) return ACT_KEY_LABELS[k];
  if (ACT_STR_KEYS[k]) return '兑换列表';
  if (ACT_ARR_KEYS.includes(k)) return k.endsWith('Exchange') ? '转换物品' : '兑换道具';
  const suffixMap = [
    [/passport_normal_final$/, '普通终末'],
    [/passport_master_final$/, '高级终末'],
    [/passport_normal$/, '普通'],
    [/passport_master$/, '高级'],
    [/exchangeon20$/, '20点后兑换'],
    [/exchange_500$/, '兑换500档'],
    [/exchange$/, '自动兑换'],
    [/_bet$/, '自动下注'],
    [/_free$/, '免费领取'],
  ];
  for (const [re, label] of suffixMap) {
    if (re.test(k)) return label;
  }
  return '自动执行';
}

const actList = computed(() => {
  const type = ACT_TABS[activeSubTab.value];
  if (!type) return [];
  return ACTIVITY_MODULES.filter((m) => m.type === type);
});

// 周活动主键集合（模块内使用 isExchangeTime 门控：带兑换商店，最后一天晚上8点后清兑换）
const ACT_WEEKLY = new Set([
  'app_farm_xingkongqiyuan', 'farm_fangtiandeng', 'farm_fangyanhua', 'farm_fengshouhaoli',
  'farm_huanlefudai', 'farm_lameixiang', 'farm_showweijinjie2', 'farm_showweijinjie3',
  'farm_tansuotaohuayuan', 'farm_tongnianjiyi', 'farm_xianhuangdianjiang', 'farm_xincunhongbao',
  'farm_xinxiangshicheng', 'app_farm_caibi', 'app_farm_kaogushidai',
  'app_farm_tangguo', 'pasture_baohuhuanjing', 'pasture_bingxuediaoyu', 'pasture_christmas_luck_gift',
  'pasture_biaoyanentrance', 'pasture_jinglingmibao', 'pasture_jing_ling_qi_yu', 'pasture_kuoqindemoli',
  'pasture_lian_huan', 'pasture_yuedu', 'pasture_shenmitaoguan', 'pasture_shouhuo_shiguang',
  'pasture_springfestival', 'pasture_xincunhongbao', 'pasture_xingyunxiaohaixing',
  'pasture_xingzuoxingyunzhu', 'pasture_youyuanxunbao',
]);
const isWeeklyAct = (m) => m.keys.some((k) => ACT_WEEKLY.has(k));
const actWeekly = computed(() => actList.value.filter(isWeeklyAct));
const actOthers = computed(() => actList.value.filter((m) => !isWeeklyAct(m)));

// 矿山工具转换器：三转换器分组（列头/兑换顺序键/转换物品键），点击框弹窗选择
const ptcGroups = [
  {
    name: '小生命瓶转换器', match: '小生命瓶', orderKey: 'app_farm_partConversion_order_xsmpy', orderLabel: '生命物品兑换顺序',
    toolsKey: 'app_farm_partConversion_tools_xsmpy',
    toolsFallback: ['红色招聘券', '绿色招聘券', '小勇气瓶', '小生命瓶'],
    exFallback: ['财宝山碎片1级', '炼金石', '四星碎片选择包', '宝石', '财宝币', '铂金'],
  },
  {
    name: '工具碎片转换器', match: '工具碎片', orderKey: 'app_farm_partConversion_order_gjsp', orderLabel: '工具物品兑换顺序',
    toolsKey: 'app_farm_partConversion_tools_gjsp',
    toolsFallback: ['工具碎片', '钉子', '木板', '钉锤'],
    exFallback: ['物品1', '物品2', '物品3', '物品4', '物品5', '物品6'],
  },
  {
    name: '赤晶结晶转换器', match: '赤晶结晶', orderKey: 'app_farm_partConversion_order_cjjj', orderLabel: '赤晶物品兑换顺序',
    toolsKey: 'app_farm_partConversion_tools_cjjj',
    toolsFallback: ['炼金石', '钛矿山碎片1级', '财宝山碎片', '赤晶结晶'],
    exFallback: ['物品1', '物品2', '物品3', '物品4', '物品5', '物品6'],
  },
];

// 弹窗状态与实时物品名缓存（ptcInfo 通道查询，失败时用静态兜底名）
const ptcToolVis = ref(false);
const ptcToolIdx = ref(0);
const ptcOrderVis = ref(false);
const ptcOrderIdx = ref(0);
const ptcOrderPick = ref([]);
const ptcLive = ref(null);

function ptcLiveOf(gi) {
  const g = ptcGroups[gi];
  return (ptcLive.value && ptcLive.value[g.match]) || null;
}
function ptcToolNames(gi) {
  const live = ptcLiveOf(gi);
  return (live && live.tools && live.tools.length) ? live.tools : ptcGroups[gi].toolsFallback;
}
function ptcExNames(gi) {
  const live = ptcLiveOf(gi);
  return (live && live.exItems && live.exItems.length) ? live.exItems : ptcGroups[gi].exFallback;
}
async function ensurePtcLive() {
  if (ptcLive.value) return;
  try {
    const res = await shark.invoke('ptcInfo');
    if (res && res.ok && Array.isArray(res.list) && res.list.length) {
      const map = {};
      for (const info of res.list) {
        const tips = (info.tools || []).join(',');
        for (const g of ptcGroups) {
          if (tips.includes(g.match)) map[g.match] = info;
        }
      }
      ptcLive.value = map;
    }
  } catch (e) { /* 查询失败用静态兜底 */ }
}
async function openPtcTools(gi) {
  ptcToolIdx.value = gi;
  await ensurePtcLive();
  ptcToolVis.value = true;
}
async function openPtcOrder(gi) {
  ptcOrderIdx.value = gi;
  await ensurePtcLive();
  const cur = String(shark.rule[ptcGroups[gi].orderKey] || '').trim();
  ptcOrderPick.value = cur ? cur.split(/[,，\s]+/).map(Number).filter((n) => !isNaN(n)) : [];
  ptcOrderVis.value = true;
}
function togglePtcPick(num) {
  const arr = ptcOrderPick.value;
  const i = arr.indexOf(num);
  if (i >= 0) arr.splice(i, 1);
  else arr.push(num);
}
function savePtcOrder() {
  shark.rule[ptcGroups[ptcOrderIdx.value].orderKey] = ptcOrderPick.value.join(',');
  ptcOrderVis.value = false;
}

// 本页批量开关（字符串/数组键除外）
function toggleActList(on) {
  for (const m of actList.value) {
    for (const k of m.keys) {
      if (typeof shark.rule[k] !== 'string' && !Array.isArray(shark.rule[k])) shark.rule[k] = on;
    }
  }
}

function toggleActArea(obj, pid, on) {
  if (!Array.isArray(obj.cook_area)) obj.cook_area = [];
  const i = obj.cook_area.indexOf(pid);
  if (on && i < 0) obj.cook_area.push(pid);
  if (!on && i >= 0) obj.cook_area.splice(i, 1);
}

function setActArr(k, v) {
  shark.rule[k] = String(v || '').split(/[,，\s]+/).filter((s) => s !== '').map(Number);
}

onMounted(() => {
  // 版块联动：打开规则页时跟随面板当前版块，之后实时跟随面板切换
  let savedTab = null;
  try { savedTab = localStorage.getItem(UI_TAB_KEY); } catch {}
  if (savedTab && navList.some((n) => n.key === savedTab) && savedTab !== activeTab.value) switchTab(savedTab);
  window.addEventListener('storage', onStorageTab);
  // 活动嵌套配置兜底（浮生若梦/鱼跃龙门/舌尖美食，旧规则数据可能缺整块对象）
  {
    const r = shark.rule;
    const actDft = {
      fsrm: { enable: false, auto_search: false, agree_model: 0, invite_qq_list: '' },
      yylm: { enable: false, auto_jump: false, auto_get: false, auto_get_rank_gift: false, agree_model: 0, invite_qq_list: '' },
      sjms: { enable: false, free: false, cook: false, cook_area: [], map: false, meishi: false, xunzhang: false },
    };
    for (const key of Object.keys(actDft)) {
      if (!r[key] || typeof r[key] !== 'object') { r[key] = JSON.parse(JSON.stringify(actDft[key])); continue; }
      for (const sk of Object.keys(actDft[key])) {
        if (r[key][sk] === undefined) r[key][sk] = actDft[key][sk];
      }
    }
    if (!Array.isArray(r.sjms.cook_area)) r.sjms.cook_area = [];
    if (!Array.isArray(r.app_farm_partConversion)) r.app_farm_partConversion = [];
    if (!Array.isArray(r.app_farm_partConversionExchange)) r.app_farm_partConversionExchange = [];
  }
});

onUnmounted(() => {
  window.removeEventListener('storage', onStorageTab);
});
</script>

<style scoped>
.fc-layout { display: flex; flex-direction: column; height: 100%; }

/* ===== 顶部导航栏 ===== */
.fc-topnav { display: flex; gap: 2px; border-bottom: 2px solid var(--el-border-color); padding-bottom: 0; flex-shrink: 0; }
@media (max-width: 720px) { .fc-topnav { overflow-x: auto; } }
.fc-nav-item {
  display: flex; align-items: center; gap: 5px;
  padding: 8px 14px; cursor: pointer; user-select: none;
  border-bottom: 2px solid transparent; margin-bottom: -2px;
  transition: all 0.2s ease; border-radius: 4px 4px 0 0;
}
.fc-nav-item:hover { background: var(--el-fill-color-light); }
.fc-nav-item.is-active { border-bottom-color: #409eff; }
.fc-nav-icon { font-size: 18px; line-height: 1; }
.fc-nav-text { font-size: 14px; font-weight: bold; color: var(--el-text-color-regular); }
.fc-nav-item.is-active .fc-nav-text { color: #409eff; }

/* ===== 主体布局 ===== */
.fc-body { display: flex; flex: 1; overflow: hidden; }

/* ===== 左侧子导航 ===== */
.fc-sidebar {
  width: 70px; flex-shrink: 0;
  border-right: 1px solid var(--el-border-color);
  overflow-y: auto; padding: 6px 0;
}
@media (max-width: 720px) { .fc-sidebar { width: 56px; } }
.fc-sub-item {
  display: flex; align-items: center; justify-content: center;
  padding: 10px 0; cursor: pointer; user-select: none;
  transition: all 0.15s ease; border-left: 3px solid transparent;
}
.fc-sub-item:hover { background: var(--el-fill-color-light); }
.fc-sub-item.is-active { border-left-color: #13ce66; background: var(--el-fill-color-light); }
.fc-sub-icon { display: none; }
.fc-sub-text { font-size: 13px; color: var(--el-text-color-regular); white-space: nowrap; }
.fc-sub-item.is-active .fc-sub-text { color: #13ce66; font-weight: bold; }

/* ===== 右侧内容区 ===== */
.fc-content { flex: 1; overflow-y: auto; padding: 12px 16px; }
.fc-page { display: flex; flex-direction: column; }

/* ===== 表单行 ===== */
.fr-row {
  display: flex; flex-direction: row; align-items: center;
  min-height: 40px; border-bottom: 1px solid var(--el-border-color-lighter);
}
.fr-row-top { align-items: flex-start; padding-top: 8px; }
.fr-label { width: 160px; flex-shrink: 0; font-size: 14px; color: var(--el-text-color-primary); }
.fr-ctrl { display: flex; align-items: center; gap: 10px; flex-wrap: wrap; }
.fr-ctrl-col { flex-direction: column; align-items: flex-start; gap: 6px; }

.fr-row-top .fr-ctrl { padding-bottom: 8px; }
.fr-hint { font-size: 12px; color: var(--el-text-color-secondary); }

@media (max-width: 720px) { .fr-label { width: 110px; font-size: 13px; } }


/* ===== 活动配置 ===== */
.act-note {
  color: var(--el-text-color-secondary); font-size: 12px; line-height: 1.7;
  padding: 4px 10px;
}
.act-note-top { padding-top: 8px; }
.act-divider { height: 1px; background: var(--el-border-color-lighter); margin: 6px 0; }
/* 矿山工具转换器两行三列布局 */
.ptc-wrap { flex-basis: 100%; display: flex; flex-direction: column; gap: 8px; }
.ptc-timerow { display: flex; align-items: center; gap: 8px; flex-wrap: wrap; }
.ptc-label { font-size: 12px; color: var(--el-text-color-secondary); }
.ptc-cols { display: flex; gap: 16px; flex-wrap: wrap; }
.ptc-col { display: flex; flex-direction: column; gap: 6px; min-width: 185px; flex: 1; max-width: 260px; }
.ptc-colname { font-size: 13px; font-weight: 600; color: var(--el-text-color-primary); }
.ptc-selectbox { height: 24px; padding: 0 8px; border: 1px solid var(--el-border-color);
  border-radius: 4px; cursor: pointer; display: flex; align-items: center; background: var(--el-fill-color-lighter); }
.ptc-selectbox:hover { border-color: var(--el-border-color-darker); }
.ptc-placeholder { font-size: 12px; color: var(--el-text-color-secondary); white-space: nowrap; overflow: hidden; text-overflow: ellipsis; }
.ptc-selected { font-size: 12px; color: var(--el-text-color-primary); white-space: nowrap; overflow: hidden; text-overflow: ellipsis; display: block; width: 100%; }
.ptc-toolgroup { display: flex; flex-direction: column; align-items: flex-start; gap: 2px; }
.ptc-chips { display: flex; flex-wrap: wrap; gap: 8px; }
.ptc-chip { display: inline-flex; align-items: center; gap: 5px; padding: 4px 10px; font-size: 12px;
  border: 1px solid var(--el-border-color); border-radius: 14px; cursor: pointer; user-select: none; }
.ptc-chip:hover { border-color: var(--el-color-primary); }
.ptc-chip.picked { border-color: var(--el-color-primary); background: var(--el-color-primary-light-9); color: var(--el-color-primary); }
.ptc-chipnum { display: inline-flex; align-items: center; justify-content: center; width: 16px; height: 16px;
  border-radius: 50%; background: var(--el-fill-color-dark); font-size: 11px; }
.ptc-chip.picked .ptc-chipnum { background: var(--el-color-primary); color: #fff; }
.ptc-orderseq { margin-top: 10px; font-size: 13px; color: var(--el-text-color-primary); }
.act-item { display: flex; align-items: center; flex-wrap: wrap; gap: 2px 14px; padding: 2px 0 2px 10px; }
.act-name { display: inline-block; min-width: 130px; font-size: 13px; color: var(--el-text-color-regular); }
</style>
