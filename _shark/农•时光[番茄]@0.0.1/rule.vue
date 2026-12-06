<template>
  <div class="fc-layout">
    <!-- ===== 顶部导航栏（单版块插件：仅保留「农•时光」版块） ===== -->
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
<!-- ============================== 时光 ============================== -->
        <!-- 基础设置 -->
        <div v-if="activeTab === 'time' && activeSubTab === 'basic'" class="fc-page">
          <div class="fr-row">
            <span class="fr-label">时光农场开关</span>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.enable_time" size="small" inline-prompt
                style="--el-switch-on-color: #13ce66; --el-switch-off-color: #909399;" active-text="开启" inactive-text="关闭" />
              <span class="fr-hint">时光农场大版块总开关：关闭后时光引擎及全部时光功能停止（还需插件总开关打开）</span>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">兜底扫描间隔</span>
            <div class="fr-ctrl">
              <el-input-number v-model="shark.rule.time_interval" :min="1" :max="1440" :step="10" size="small" />
              <span class="fr-hint">分钟 · 有作物时按成熟/阶段边界自动唤醒，其余按此间隔兜底扫描</span>
            </div>
          </div>
          <div class="fr-row fr-row-top">
            <span class="fr-label">时光指定种植</span>
            <div class="fr-ctrl">
              <el-input v-model="shark.rule.time_planting_rules" type="textarea" :rows="2" size="small"
                placeholder="示例：1-6=#1|7-10=6085（#1=背包内时光种子）" style="width: 420px" />
              <span class="fr-hint">格式同经典农场：土地范围=种子ID或#方案</span>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">查找作物ID</span>
            <div class="fr-ctrl">
              <el-input v-model="cropKeyword" size="small" placeholder="作物名称" style="width: 220px" @keyup.enter="findCrop" />
              <el-button type="primary" size="small" @click="findCrop">查询</el-button>
              <span v-if="cropResult" class="fr-query-result">{{ cropResult }}</span>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">时光种植方案</span>
            <div class="fr-ctrl">
              <el-select v-model="shark.rule.time_scheme" size="small" clearable placeholder="请选择种植方案" style="width: 360px">
                <el-option v-for="s in timeSchemes" :key="s.value" :label="`#${s.num} ${s.name}`" :value="String(s.num)" />
              </el-select>
              <span class="fr-hint">#1时光种子，#2节气，#3时光种子&节气，#4起同经典农场方案</span>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">兜底种子ID</span>
            <div class="fr-ctrl">
              <el-input v-model.number="shark.rule.time_default_seed" size="small" placeholder="0=不使用" style="width: 120px" />
              <span class="fr-hint">指定种植/方案都没匹配到种子时自动购入并种植</span>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">自动出售水稻</span>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.auto_sell_rice" size="small" inline-prompt
                style="--el-switch-on-color: #13ce66; --el-switch-off-color: #909399;" active-text="开启" inactive-text="关闭" />
              <span class="fr-hint">每天0点后自动卖一次仓库里未锁定的水稻（ID6085，银币结算）</span>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">自动购买时光种子</span>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.auto_buy_time_seed" size="small" inline-prompt
                style="--el-switch-on-color: #13ce66; --el-switch-off-color: #909399;" active-text="开启" inactive-text="关闭" />
              <span class="fr-hint">每日0点刷新后自动把时光商店种子一次买满（银币支付）</span>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">自动领取节气种子</span>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.getJieQiSeed" size="small" inline-prompt
                style="--el-switch-on-color: #13ce66; --el-switch-off-color: #909399;" active-text="开启" inactive-text="关闭" />
              <span class="fr-hint">当期节气种子可领取时自动领取</span>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">自动应答NPC问答</span>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.auto_answer_npc" size="small" inline-prompt
                style="--el-switch-on-color: #13ce66; --el-switch-off-color: #909399;" active-text="开启" inactive-text="关闭" />
              <span class="fr-hint">每天12点后自动答题一次，答错次日自动换下一个选项（每周一题）</span>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">自动领取任务奖励</span>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.auto_claim_task" size="small" inline-prompt
                style="--el-switch-on-color: #13ce66; --el-switch-off-color: #909399;" active-text="开启" inactive-text="关闭" />
              <span class="fr-hint">每轮时光扫描动作结束后自动查询并领取已完成进度的任务奖励（种植/收获/挖地等进度即做即领）</span>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">自动开垦土地</span>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.auto_reclaim_land" size="small" inline-prompt
                style="--el-switch-on-color: #13ce66; --el-switch-off-color: #909399;" active-text="开启" inactive-text="关闭" />
              <span class="fr-hint">等级/银币/能量满足开垦条件时自动开垦新时光土地</span>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">自动升级土地</span>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.auto_upgrade_land" size="small" inline-prompt
                style="--el-switch-on-color: #13ce66; --el-switch-off-color: #909399;" active-text="开启" inactive-text="关闭" />
              <span class="fr-hint">银币/能量充足时自动把各级时光土地逐级升级</span>
            </div>
          </div>
          <div class="fr-row fr-row-top">
            <span class="fr-label">星钻购买节气种子</span>
            <div class="fr-ctrl fr-ctrl-col">
              <div class="fr-ctrl">
                <el-switch v-model="shark.rule.purchaseJieQi" size="small" inline-prompt
                  style="--el-switch-on-color: #13ce66; --el-switch-off-color: #909399;" active-text="开启" inactive-text="关闭" />
                <span class="fr-hint">手动开启并设置数量后才会购买，每种每期只买一次（星钻支付，按本周顺序）</span>
              </div>
              <div class="fr-ctrl jq-nums">
                <div v-for="i in 4" :key="i" class="jq-num-item">
                  <span class="jq-num-label">种子{{ i }}</span>
                  <el-input-number v-model="shark.rule.purchaseJieQiNums[i - 1]" :min="0" :max="30" :step="1" size="small" />
                </div>
              </div>
            </div>
          </div>
        </div>

        <!-- 施肥配置（时光） -->
        <div v-if="activeTab === 'time' && activeSubTab === 'fertilize'" class="fc-page">
          <div class="fr-row">
            <span class="fr-label">秒熟时光作物</span>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.time_auto_ripen" size="small" inline-prompt
                style="--el-switch-on-color: #13ce66; --el-switch-off-color: #909399;" active-text="开启" inactive-text="关闭" />
              <span class="fr-hint">用有机化肥催熟(下项选择道具)</span>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">秒熟化肥类型</span>
            <div class="fr-ctrl">
              <el-select v-model="shark.rule.time_ripen_tool" size="small" clearable placeholder="请选择有机肥" style="width: 300px">
                <el-option v-for="t in fertilizerTools.filter(x => x.tName && x.tName.includes('有机'))" :key="t.tId" :label="`${t.tName}（-${t.cut}）`" :value="t.tId" />
              </el-select>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">施肥模式</span>
            <div class="fr-ctrl">
              <el-radio-group v-model="shark.rule.time_fertilizeMode" size="small">
                <el-radio-button value="stage">按阶段施肥</el-radio-button>
                <el-radio-button value="time">按时间间隔施肥</el-radio-button>
                <el-radio-button value="seed">按种子ID施肥</el-radio-button>
              </el-radio-group>
            </div>
          </div>
          <div class="fr-row" v-if="shark.rule.time_fertilizeMode === 'seed'">
            <span class="fr-label">施肥种子ID</span>
            <div class="fr-ctrl">
              <el-input v-model="shark.rule.time_fertilize_seed_ids" type="textarea" :rows="2" size="small"
                placeholder="多个种子ID用,分隔，例如：6085,1234" style="width: 420px" />
              <span class="fr-hint">选择默认化肥或第一/二季各阶段</span>
            </div>
          </div>
          <template v-if="shark.rule.time_fertilizeMode === 'time'">
            <div class="fr-row">
              <span class="fr-label">施肥间隔</span>
              <div class="fr-ctrl">
                <el-input-number v-model="shark.rule.time_fertilizeInterval" :min="1" :max="1440" :step="10" size="small" />
                <span class="fr-hint">分钟（同一地块两次施肥最小间隔）</span>
              </div>
            </div>
            <div class="fr-row">
              <span class="fr-label">化肥类型</span>
              <div class="fr-ctrl">
                <el-select v-model="shark.rule.time_fertilizeToolId" size="small" clearable placeholder="请选择化肥类型" style="width: 300px">
                  <el-option v-for="t in fertilizerTools" :key="t.tId" :label="`${t.tName}（-${t.cut}）`" :value="t.tId" />
                </el-select>
              </div>
            </div>
          </template>
          <template v-else>
            <div class="fr-row">
              <span class="fr-label">默认化肥</span>
              <div class="fr-ctrl">
                <el-select v-model="shark.rule.time_toolId" size="small" clearable placeholder="未配置阶段时使用" style="width: 300px">
                  <el-option v-for="t in fertilizerTools" :key="t.tId" :label="`${t.tName}（-${t.cut}）`" :value="t.tId" />
                </el-select>
              </div>
            </div>
            <div class="fr-row" v-for="f in stageFields" :key="'time_' + f.key">
              <span class="fr-label">{{ f.label }}</span>
              <div class="fr-ctrl">
                <el-select v-model="shark.rule['time_' + f.key]" size="small" clearable placeholder="请选择化肥类型" style="width: 300px">
                  <el-option v-for="t in fertilizerTools" :key="t.tId" :label="`${t.tName}（-${t.cut}）`" :value="t.tId" />
                </el-select>
              </div>
            </div>
          </template>
        </div>

        <!-- 时光庭院 -->
        <div v-if="activeTab === 'time' && activeSubTab === 'yard'" class="fc-page">
          <div class="fr-row">
            <span class="fr-label">自动供奉</span>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.yard_auto_gongfeng" size="small" inline-prompt
                style="--el-switch-on-color: #13ce66; --el-switch-off-color: #909399;" active-text="开启" inactive-text="关闭" />
              <el-checkbox v-model="shark.rule.yard_auto_gongfeng_lj">包含蕙肴兰藉（耗6263作物x12）</el-checkbox>
              <span class="fr-hint">背包神作物自动供奉换珍品（酒神/食神/茶神）</span>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">自动访客任务</span>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.yard_auto_visitor_tasks" size="small" inline-prompt
                style="--el-switch-on-color: #13ce66; --el-switch-off-color: #909399;" active-text="开启" inactive-text="关闭" />
              <span class="fr-hint">住店/珍品/完成/出售稻米/闲聊/小摊/供奉等全类型任务自动处理</span>
            </div>
          </div>
          <div class="fr-row fr-row-top">
            <span class="fr-label">放弃指定任务</span>
            <div class="fr-ctrl">
              <el-input v-model="shark.rule.yard_abandon_tasks" type="textarea" :rows="2" size="small"
                placeholder="关键词用逗号分隔，命中即放弃（含'住店3日'的任务不放弃）" style="width: 420px" />
              <span class="fr-hint">留空=不放弃任何任务</span>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">自动送礼</span>
            <div class="fr-ctrl">
              <el-select v-model="shark.rule.yard_gift_giving_rule" size="small" style="width: 200px">
                <el-option :value="0" label="关闭" />
                <el-option :value="1" label="仅住店NPC" />
                <el-option :value="2" label="含闲逛NPC" />
              </el-select>
              <span class="fr-hint">9点后执行（13点前只送住店），按爱好/角色喜好送库存珍品</span>
            </div>
          </div>
          <div class="fr-row fr-row-top">
            <span class="fr-label">保留珍品</span>
            <div class="fr-ctrl">
              <el-input v-model="shark.rule.yard_keep_treasures" size="small" placeholder="珍品名称，逗号分隔" style="width: 300px" />
              <span class="fr-hint">送礼时命中的珍品不赠送、小摊配对跳过（保留库存）</span>
            </div>
          </div>
          <div class="fr-row fr-row-top">
            <span class="fr-label">禁止NPC名单</span>
            <div class="fr-ctrl">
              <el-input v-model="shark.rule.yard_forbidden_npcs" size="small" placeholder="NPC ID 逗号分隔，如 1001,1003" style="width: 300px" />
              <span class="fr-hint">这些NPC不做住店任务、不送礼</span>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">固定房间入住</span>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.yard_fixed_room_check_in" size="small" inline-prompt
                style="--el-switch-on-color: #13ce66; --el-switch-off-color: #909399;" active-text="开启" inactive-text="关闭" />
              <span class="fr-hint">住店任务按NPC固定房间安排入住（无固定房或被占则跳过）</span>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">好感度达标奖励</span>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.yard_auto_claim_favor" size="small" inline-prompt
                style="--el-switch-on-color: #13ce66; --el-switch-off-color: #909399;" active-text="开启" inactive-text="关闭" />
              <span class="fr-hint">NPC好感度达到档位后自动领取奖励</span>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">繁荣度徽章奖励</span>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.yard_auto_claim_badge" size="small" inline-prompt
                style="--el-switch-on-color: #13ce66; --el-switch-off-color: #909399;" active-text="开启" inactive-text="关闭" />
              <span class="fr-hint">繁荣度徽章可领取时自动领取（银子结算）</span>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">秘宝寻珍·探宝</span>
            <div class="fr-ctrl">
              <el-checkbox v-model="shark.rule.yard_treasure_ten">十连探宝</el-checkbox>
              <el-checkbox v-model="shark.rule.yard_treasure_single">单次探宝</el-checkbox>
              <span class="fr-hint">消耗司南，按剩余数量自动探完（先十连后单次）</span>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">探宝次数上限</span>
            <div class="fr-ctrl">
              <el-input-number v-model="shark.rule.yard_treasure_max" :min="0" :max="100000" :step="100" size="small" />
              <span class="fr-hint">累计探宝达到上限后停止（0=不限）</span>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">探宝累计奖励</span>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.yard_auto_claim_treasure_reward" size="small" inline-prompt
                style="--el-switch-on-color: #13ce66; --el-switch-off-color: #909399;" active-text="开启" inactive-text="关闭" />
              <span class="fr-hint">累计100/300/600/1000次达成奖励自动领取</span>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">物华天宝提交</span>
            <div class="fr-ctrl">
              <el-checkbox-group v-model="shark.rule.yard_submit_treasures">
                <el-checkbox :value="3">蓝色</el-checkbox>
                <el-checkbox :value="4">紫色</el-checkbox>
                <el-checkbox :value="5">金色</el-checkbox>
                <el-checkbox :value="6">暗金</el-checkbox>
              </el-checkbox-group>
              <span class="fr-hint">勾选质量的奇珍凑满15个自动提交图鉴（消耗奇珍）</span>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">自动出售富余奇珍</span>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.yard_auto_sell_treasure" size="small" inline-prompt
                style="--el-switch-on-color: #13ce66; --el-switch-off-color: #909399;" active-text="开启" inactive-text="关闭" />
              <span class="fr-hint">同ID奇珍>=15个且有余量部分自动转银子（秘宝所需奇珍除外）</span>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">自动奇珍兑换</span>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.yard_auto_exchange_treasure" size="small" inline-prompt
                style="--el-switch-on-color: #13ce66; --el-switch-off-color: #909399;" active-text="开启" inactive-text="关闭" />
              <span class="fr-hint">5星奇珍富余部分按配方自动兑换秘宝道具（每奇珍每日限10次）</span>
            </div>
          </div>
        </div>

        <!-- 节气控分 -->
        <div v-if="activeTab === 'time' && activeSubTab === 'jieqi'" class="fc-page">
          <div class="fr-row">
            <span class="fr-label">节气控分总开关</span>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.jq_score_enable" size="small" inline-prompt
                style="--el-switch-on-color: #13ce66; --el-switch-off-color: #909399;" active-text="开启" inactive-text="关闭" />
              <span class="fr-hint">按周目标自动提交/放弃节气订单，控制阳光值进度</span>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">提交方案</span>
            <div class="fr-ctrl">
              <el-select v-model="shark.rule.jq_plan" size="small" style="width: 260px">
                <el-option value="a" label="方案A（自定义手动配置）" />
                <el-option value="b" label="方案B（每日20种子）" />
                <el-option value="c" label="方案C（每日领14+偷10）" />
              </el-select>
              <span class="fr-hint">{{ planHint }}</span>
            </div>
          </div>
          <!-- 方案A：自定义手动配置（简单设置，直接用主配置） -->
          <template v-if="shark.rule.jq_plan === 'a'">
            <div class="fr-row">
              <span class="fr-label">每天提交上限</span>
              <div class="fr-ctrl">
                <el-input-number v-model="shark.rule.jq_task_limit" :min="0" :max="100" :step="1" size="small" />
                <span class="fr-hint">尽可能每天都提交特殊单提交太多会导致积分提高太快推荐30，填0=不处理节气订单）</span>
              </div>
            </div>
            <div class="fr-row">
              <span class="fr-label">特殊订单处理</span>
              <div class="fr-ctrl">
                <el-select v-model="shark.rule.jq_special" size="small" style="width: 220px">
                  <el-option :value="0" label="不处理（放弃特殊单）" />
                  <el-option :value="1" label="仅金币" />
                  <el-option :value="2" label="仅点券" />
                  <el-option :value="3" label="仅节气点" />
                  <el-option :value="4" label="金币+点券" />
                  <el-option :value="5" label="金币+节气点" />
                  <el-option :value="6" label="点券+节气点" />
                  <el-option :value="7" label="全部" />
                </el-select>
                <span class="fr-hint">与所选类型不符的特殊订单会被放弃</span>
              </div>
            </div>
            <div class="fr-row">
              <span class="fr-label">四周目标分数</span>
              <div class="fr-ctrl jq-nums">
                <div v-for="i in 4" :key="i" class="jq-num-item">
                  <span class="jq-num-label">第{{ CN_WEEK[i - 1] }}周</span>
                  <el-select v-model="shark.rule.jq_week_scores[i - 1]" size="small" style="width: 120px">
                    <el-option v-for="s in jqScoreOptions" :key="s" :value="s" :label="`${s}积分`" />
                  </el-select>
                </div>
              </div>
            </div>
            <div class="fr-row">
              <span class="fr-label">溢值最大值</span>
              <div class="fr-ctrl">
                <el-input-number v-model="shark.rule.jq_exceed" :min="0" :max="9" :step="1" size="small" />
                <span class="fr-hint">普通订单需求数-积分×10 超过该值就放弃（0-9）库存充足可增加一点推荐<=5</span>
              </div>
            </div>
            <div class="fr-row">
              <span class="fr-label">分界值</span>
              <div class="fr-ctrl">
                <el-input-number v-model="shark.rule.jq_threshold" :min="0" :max="9999" :step="10" size="small" />
                <span class="fr-hint">订单需求数大于该值且库存不足时放弃订单推荐100~300之间数字避免卡单</span>
              </div>
            </div>
          </template>
          <!-- 方案B/C：分周配置表（各自独立副本，切换方案只显示当前方案这一套） -->
          <template v-else-if="planBind">
            <div class="fr-row fr-row-top">
              <span class="fr-label">分周提交配置</span>
              <div class="fr-ctrl jq-week-conf">
                <div class="jq-preset">
                  <el-button size="small" @click="resetPlan()">恢复方案默认</el-button>
                  <span class="fr-hint">{{ planHint }}</span>
                </div>
                <div class="jq-week-row jq-week-head">
                  <span>周</span><span>目标分</span><span>特殊订单提交设置</span><span>普通订单提交设置</span><span>总订单数量上限</span><span>几点后放弃果实不足单</span>
                </div>
                <div v-for="i in 4" :key="i" class="jq-week-row">
                  <span class="jq-week-label">第{{ CN_WEEK[i - 1] }}周</span>
                  <el-select v-model="planBind.jq_week_scores[i - 1]" size="small" style="width: 100%">
                    <el-option v-for="s in jqScoreOptions" :key="s" :value="s" :label="`${s}分`" />
                  </el-select>
                  <el-input v-model="planBind.jq_special_set[i - 1]" size="small" placeholder="1-7=1-3" />
                  <el-input v-model="planBind.jq_normal_set[i - 1]" size="small" placeholder="1-7=光:12,分:2" />
                  <el-input v-model="planBind.jq_order_limit[i - 1]" size="small" placeholder="1-2=12|3=50|4-7=12" />
                  <el-input v-model="planBind.jq_giveup_time[i - 1]" size="small" placeholder="4-7=17|1-3=14" />
                </div>
                <span class="fr-hint">按天段配置：1-7=周一到周日，可用 "1-2=X|3=Y|4-7=Z"；特殊订单 "1-3"=金币/点券/节气点，"2,3"=点券/节气点；普通订单按奖励筛选，光=阳光、分=节气分；当天未配置回退该方案全局字段</span>
              </div>
            </div>
          </template>
          <div class="fr-row">
            <span class="fr-label">积分奖励领取</span>
            <div class="fr-ctrl">
              <el-select v-model="shark.rule.jq_reward_time" size="small" style="width: 220px">
                <el-option value="10/10" label="可领即领（任意时间）" />
                <el-option value="3/0" label="周三任意时间" />
                <el-option value="3/20" label="周三20点开始" />
                <el-option value="8/0" label="不领取" />
              </el-select>
              <span class="fr-hint">200/600/1000/1500/2500/5000/8000分档位奖励</span>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">兑换奖励</span>
            <div class="fr-ctrl">
              <el-select v-model="shark.rule.jq_exchange" multiple collapse-tags collapse-tags-tooltip size="small" placeholder="可不选" style="width: 200px">
                <el-option v-for="(n, i) in jqShopNames" :key="i + 1" :value="i + 1" :label="n" />
              </el-select>
              <el-select v-model="shark.rule.jq_exchange_time" size="small" style="width: 170px">
                <el-option value="10/0" label="可兑即兑（任意时间）" />
                <el-option value="3/0" label="周三任意时间" />
                <el-option value="3/20" label="周三20点开始" />
                <el-option value="8/0" label="不兑换" />
              </el-select>
              <span class="fr-hint">前面的换到上限才换下一项，每项每日9次</span>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">升级技能的ID</span>
            <div class="fr-ctrl">
              <el-select v-model="shark.rule.keji_ids" multiple collapse-tags collapse-tags-tooltip placeholder="可不填" style="width: 260px">
                <el-option v-for="s in kejiIdOptions" :key="s.value" :label="s.name" :value="s.value" />
              </el-select>
              <span class="fr-hint">节气技能升级（消耗节气点），每30分钟检查一轮</span>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">技能等级上限</span>
            <div class="fr-ctrl">
              <el-input v-model="shark.rule.keji_lv" size="small" placeholder="不填默认30级" class="keji-lv-input" style="width: 140px" />
              <span class="fr-hint">配套类型间用;隔开，如 3;5;10 = 一类升到3级、二类5级、三类10级 默认30级</span>
            </div>
          </div>
        </div>

        <!-- 偷节气种子 -->
        <div v-if="activeTab === 'time' && activeSubTab === 'steal'" class="fc-page">
          <div class="fr-row">
            <span class="fr-label">偷节气种子开关</span>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.jq_steal_enable" size="small" inline-prompt
                style="--el-switch-on-color: #13ce66; --el-switch-off-color: #909399;" active-text="开启" inactive-text="关闭" />
              <span class="fr-hint">自动偷取好友农场成熟的节气种子（每15分钟左右扫描一轮，监视到点即时偷）</span>
            </div>
          </div>
          <div class="fr-row fr-row-top">
            <span class="fr-label">偷取数量说明</span>
            <div class="fr-ctrl">
              <div class="steal-help">{{ stealHelpText }}</div>
            </div>
          </div>
          <div class="fr-row fr-row-top">
            <span class="fr-label">分周偷取计划</span>
            <div class="fr-ctrl fr-ctrl-col steal-plans">
              <div v-for="i in 4" :key="i" class="jq-num-item">
                <span class="jq-num-label">第{{ CN_WEEK[i - 1] }}周</span>
                <el-input v-model="shark.rule.jq_steal_plans[i - 1]" size="small" style="width: 420px"
                  placeholder="留空=默认逻辑，示例：4-2=4,2,2,2|3=0,5,3,2" />
              </div>
              <span class="fr-hint">周序号与节气控分的第1~4周一致（按本期4种节气种子计数判定），第1周即新种子解锁当周</span>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">指定好友</span>
            <div class="fr-ctrl">
              <el-input v-model="shark.rule.jq_steal_friends" size="small" placeholder="用英文逗号,分隔" style="width: 300px" />
              <span class="fr-hint">这些好友的成熟节气种子随时偷（优先），留空=不指定</span>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">偷其他好友时间</span>
            <div class="fr-ctrl">
              <el-input-number v-model="shark.rule.jq_steal_other_hour" :min="0" :max="23" :step="1" size="small" />
              <span class="fr-hint">非指定好友每天几点后开始偷：0=任意时间，清空=不偷其他好友（只偷指定好友）</span>
            </div>
          </div>
        </div>

      </div>
    </div>
  </div>
</template>

<script setup>
import { inject, ref, reactive, computed, onMounted, onUnmounted } from 'vue';

const shark = inject('shark');

// ===== 版块联动：规则页切换版块时记录，面板页打开时自动跳转到同版块 =====
const UI_TAB_KEY = 'ncsg_ui_tab';

// ===== 顶部导航栏配置 =====
const navList = [
  { key: 'time', name: '时光农场', icon: '⏰' },
];

// ===== 左侧子导航配置 =====
const subTabsMap = {
  time: [
    { key: 'basic', name: '基础设置', icon: '⚙️' },
    { key: 'fertilize', name: '施肥配置', icon: '🧪' },
    { key: 'yard', name: '时光庭院', icon: '🏡' },
    { key: 'jieqi', name: '节气控分', icon: '🧮' },
    { key: 'steal', name: '偷节气种子', icon: '🎯' },
  ],
};

const activeTab = ref('time');
const activeSubTab = ref('basic');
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


// 时光农场专用方案（#1时光种子 #2节气为时光专属，#3 起沿用经典农场方案；num 对应后端方案序号）
const timeSchemes = [
  { num: 1, value: 'time_ids', name: '时光种子' },
  { num: 2, value: 'jieqi', name: '节气' },
  { num: 3, value: 'time_jieqi_ids', name: '时光种子&节气' },
  { num: 4, value: 'back_ids', name: '背包内除节气、高级、时光种子外种子' },
  { num: 5, value: 'sjms_ids', name: '美食节' },
  { num: 6, value: 'ysj_ids', name: '运输机' },
  { num: 7, value: 'jgf_ids', name: '加工坊' },
  { num: 8, value: 'ysj_jgf_ids', name: '运输机&&加工坊' },
  { num: 9, value: 'xiaotan', name: '路边小摊' },
  { num: 10, value: 'xiaowu_ids', name: '订单小屋当前等级作物' },
  { num: 11, value: 'xiaowu1_ids', name: '订单小屋1级作物' },
  { num: 12, value: 'xiaowu3_ids', name: '订单小屋3级作物' },
  { num: 13, value: 'xiaowu4_ids', name: '订单小屋4级作物' },
  { num: 14, value: 'xiaowu5_ids', name: '订单小屋5级作物' },
  { num: 15, value: 'xiaowu6_ids', name: '订单小屋6级作物' },
];

// ===== 化肥道具 =====
const fertilizerTools = [
  { tId: 1, tName: '普通化肥', cut: '1小时' },
  { tId: 2, tName: '高速化肥', cut: '2.5小时' },
  { tId: 3, tName: '极速化肥', cut: '5.5小时' },
  { tId: 7, tName: '飞速化肥', cut: '8小时' },
  { tId: 30, tName: '普通有机化肥', cut: '1小时·可多次' },
  { tId: 31, tName: '高速有机化肥', cut: '2.5小时·可多次' },
  { tId: 32, tName: '极速有机化肥', cut: '5.5小时·可多次' },
  { tId: 33, tName: '飞速有机化肥', cut: '8小时·可多次' },
  { tId: 36, tName: '高速点券化肥', cut: '2.5小时' },
  { tId: 37, tName: '极速点券化肥', cut: '5.5小时' },
  { tId: 38, tName: '飞速点券化肥', cut: '8小时' },
];

// ===== 分阶段施肥字段 =====
const CN_NUM = ['一', '二', '三', '四', '五'];
const stageFields = [];
for (const season of [0, 1]) {
  for (const stage of [0, 1, 2, 3, 4]) {
    stageFields.push({ key: `toolId_${season}_${stage}`, label: `第${CN_NUM[season]}季·第${CN_NUM[stage]}阶段施肥` });
  }
}


// ===== 节气控分 =====
const CN_WEEK = ['一', '二', '三', '四'];
const jqScoreOptions = [0, 200, 600, 1000, 1500, 2500, 5000, 6000, 8000, 10000];

// 节气技能升级选项（value=该类型的技能id组）
const kejiIdOptions = [
  { name: '收获果实数量增加', value: '3,13,16,22' },
  { name: '收获经验增加', value: '2,7,12,17' },
  { name: '成长速度加快', value: '1,8,18,23' },
  { name: '铲地获得种子的概率', value: '4,6,19,21' },
  { name: '铲地获得节气点的概率', value: '9,11,14,20' },
  { name: '铲地获得节气点的数量', value: '5,10,15,24' },
];
const jqShopNames = [
  '节气点*100', '节气点*500', '节气点*2000', '节气点*10000',
  '极速有机化肥*5', '飞速有机化肥*5', '黄金手套*1', '三色精华*50',
  '七彩精华*50', '深海红晶石*10', '深海蓝晶石*10', '深海绿晶石*10',
  '深海黄晶石*10', '白色营养液*50', '红色营养液*50', '黄色营养液*50',
];

// ===== 偷节气种子 =====
const stealHelpText = `每天对4种节气种子的偷取数量格式：周几=数量1,数量2,数量3,数量4（数量用英文逗号,分隔）
多段配置用 | 分隔，可对一周内不同天设置不同偷取数量
周几编号：1=周一、2=周二、3=周三、4=周四、5=周五、6=周六、7=周日；区间 x-y 表示从周x连续到周y
（按周四→周三的循环顺序，可跨周，如 4-2 表示周四到周二，4-3 表示整周）
示例1：4-2=4,2,2,2|3=0,5,3,2 → 周四至周二每天偷4,2,2,2，周三偷0,5,3,2
示例2：4-7=4,2,2,2|1-3=0,5,3,2 → 周四至周日每天偷4,2,2,2，周一至周三每天偷0,5,3,2
未配置到的天当天不偷；输入框留空则按默认逻辑执行（数量最多的种子偷4个、其余2个）`;
const STEAL_PLAN_DEFAULTS = ['4-2=4,2,2,2|3=0,5,3,2', '4-2=0,5,3,2|3=0,0,8,2', '4-2=0,0,8,2|3=0,0,0,10', '4-3=0,0,0,10'];


// ===== 查找作物ID =====
const cropKeyword = ref('');
const cropResult = ref('');
async function findCrop() {
  const kw = cropKeyword.value.trim();
  cropResult.value = '';
  if (!kw) return;
  const list = await shark.invoke('findCropId', kw);
  if (!Array.isArray(list) || !list.length) { cropResult.value = '未找到匹配作物'; return; }
  cropResult.value = list.slice(0, 10).map((c) => `${c.name}=ID${c.id}`).join('，');
}


onMounted(() => {
  const r = shark.rule;
  // 版块联动：打开规则页时跟随面板当前版块，之后实时跟随面板切换
  let savedTab = null;
  try { savedTab = localStorage.getItem(UI_TAB_KEY); } catch {}
  if (savedTab && navList.some((n) => n.key === savedTab) && savedTab !== activeTab.value) switchTab(savedTab);
  window.addEventListener('storage', onStorageTab);
  // 时光方案旧编号一次性迁移（旧#3时光&&节气→新#1，旧#4-#15→新#2-#13，旧#1/#2→#1）
  if (!r.time_scheme_v2) {
    const schemeMap = { 1: '1', 2: '1', 3: '1', 4: '2', 5: '3', 6: '4', 7: '5', 8: '6', 9: '7', 10: '8', 11: '9', 12: '10', 13: '11', 14: '12', 15: '13' };
    const old = Number(r.time_scheme);
    if (schemeMap[old] !== undefined) r.time_scheme = schemeMap[old];
    r.time_scheme_v2 = true;
  }
  // 时光方案v3/v4顺延迁移（新增#1时光种子、#2节气、#3时光种子&节气，原经典方案整体后移）
  if (!r.time_scheme_v3) {
    // 老规则（旧编号）一步跳到新编号：老#1时光&&节气 → 新#3，其余顺延
    const v24Map = { 1: '3', 2: '4', 3: '5', 4: '6', 5: '7', 6: '8', 7: '9', 8: '10', 9: '11', 10: '12', 11: '13', 12: '14', 13: '15' };
    const old3 = Number(r.time_scheme);
    if (v24Map[old3] !== undefined) r.time_scheme = v24Map[old3];
    r.time_scheme_v3 = true;
    r.time_scheme_v4 = true;
  }
  if (!r.time_scheme_v4) {
    // 已按v3编号保存过的规则：#1时光种子/#2节气不变，其余顺延一位
    const v4Map = { 1: '1', 2: '2', 3: '4', 4: '5', 5: '6', 6: '7', 7: '8', 8: '9', 9: '10', 10: '11', 11: '12', 12: '13', 13: '14', 14: '15' };
    const old4 = Number(r.time_scheme);
    if (v4Map[old4] !== undefined) r.time_scheme = v4Map[old4];
    r.time_scheme_v4 = true;
  }
  if (r.time_fertilizeMode !== 'stage' && r.time_fertilizeMode !== 'time' && r.time_fertilizeMode !== 'seed') r.time_fertilizeMode = 'stage';
  if (!Number.isFinite(Number(r.time_fertilizeInterval))) r.time_fertilizeInterval = 30;
  if (!(Number(r.time_ripen_tool) > 0)) r.time_ripen_tool = null; // 旧数据0值转空，显示占位提示
  // 庭院字段兜底（旧规则数据缺字段）
  if (!Array.isArray(r.yard_submit_treasures)) r.yard_submit_treasures = [];
  if (!Number.isFinite(Number(r.yard_gift_giving_rule))) r.yard_gift_giving_rule = 0;
  if (!Number.isFinite(Number(r.yard_treasure_max))) r.yard_treasure_max = 0;
  // 节气控分字段兜底
  if (!Array.isArray(r.jq_week_scores)) r.jq_week_scores = [0, 0, 0, 0];
  if (!Array.isArray(r.jq_exchange)) r.jq_exchange = [];
  if (!r.jq_exchange_time) r.jq_exchange_time = '10/0';
  if (!r.jq_reward_time) r.jq_reward_time = '8/0';
  if (!r.jq_plan) r.jq_plan = 'a';
  // 节气技能字段兜底（旧规则数据缺字段）
  if (!Array.isArray(r.keji_ids)) r.keji_ids = [];
  if (!r.keji_lv) r.keji_lv = '30';
  // 偷节气种子字段兜底（旧规则数据缺字段；其他好友时间 null=已清空不偷，保留）
  if (!Array.isArray(r.jq_steal_plans) || r.jq_steal_plans.length !== 4) r.jq_steal_plans = [...STEAL_PLAN_DEFAULTS];
  if (r.jq_steal_friends === undefined) r.jq_steal_friends = '';
  if (r.jq_steal_other_hour === undefined || r.jq_steal_other_hour === '' || !Number.isFinite(Number(r.jq_steal_other_hour))) r.jq_steal_other_hour = 12;
  // 方案B/C 独立配置副本兜底（缺字段时按文档默认值初始化）
  const JQ_PLAN_DEFAULTS = {
    b: {
      jq_task_limit: 100, jq_special: 6, jq_exceed: 3, jq_threshold: 100,
      jq_week_scores: [2500, 5000, 5000, 10000],
      jq_special_set: ['1-7=2,3', '1-7=2,3', '1-7=2,3', '1-7=2,3'],
      jq_normal_set: ['1-7=光:12,分:2', '1-7=光:12,分:2', '1-7=光:12,分:2', '1-2=光:12,分:2|3=分:6|4-7=光:12,分:2'],
      jq_order_limit: ['1-2=12|3=50|4-7=12', '1-2=32|3=60|4-7=32', '1-2=32|3=60|4-7=32', '1-2=80|3=100|4-7=40'],
      jq_giveup_time: ['4-7=17|1-3=14', '1-7=12', '1-7=12', '1-7=12'],
    },
    c: {
      jq_task_limit: 100, jq_special: 6, jq_exceed: 3, jq_threshold: 100,
      jq_week_scores: [2500, 2500, 8000, 10000],
      jq_special_set: ['1-7=2,3', '1-7=2,3', '1-7=2,3', '1-7=2,3'],
      jq_normal_set: ['1-7=光:12,分:2', '1-7=光:12,分:2', '1-2=光:12,分:4|3=分:6|4-7=光:12,分:4', '1-2=光:10,分:6|3=分:9|4-7=光:12,分:4'],
      jq_order_limit: ['1-2=12|3=50|4-7=12', '1-2=12|3=60|4-7=12', '1-2=50|3=100|4-7=50', '1-2=70|3=100|4-7=50'],
      jq_giveup_time: ['4-7=17|1-3=14', '4-7=17|1-3=14', '1-7=12', '1-7=12'],
    },
  };
  for (const pk of ['b', 'c']) {
    const key = `jq_plan_${pk}`;
    if (!r[key] || typeof r[key] !== 'object') r[key] = JSON.parse(JSON.stringify(JQ_PLAN_DEFAULTS[pk]));
    const p = r[key];
    for (const fk of ['jq_special_set', 'jq_normal_set', 'jq_order_limit', 'jq_giveup_time']) {
      if (!Array.isArray(p[fk])) p[fk] = [...JQ_PLAN_DEFAULTS[pk][fk]];
      while (p[fk].length < 4) p[fk].push('');
    }
    if (!Array.isArray(p.jq_week_scores) || p.jq_week_scores.length !== 4) p.jq_week_scores = [...JQ_PLAN_DEFAULTS[pk].jq_week_scores];
    if (!Number.isFinite(Number(p.jq_task_limit))) p.jq_task_limit = JQ_PLAN_DEFAULTS[pk].jq_task_limit;
    if (!Number.isFinite(Number(p.jq_special))) p.jq_special = JQ_PLAN_DEFAULTS[pk].jq_special;
    if (!Number.isFinite(Number(p.jq_exceed))) p.jq_exceed = JQ_PLAN_DEFAULTS[pk].jq_exceed;
    if (!Number.isFinite(Number(p.jq_threshold))) p.jq_threshold = JQ_PLAN_DEFAULTS[pk].jq_threshold;
  }
});

// ===== 节气控分：按方案动态绑定设置 =====
// 方案A=主配置（自定义手动配置），方案B/C=各自独立副本，切换方案只显示/生效对应那一套
const planBind = computed(() => {
  const r = shark.rule;
  if (r.jq_plan === 'b') return r.jq_plan_b || null;
  if (r.jq_plan === 'c') return r.jq_plan_c || null;
  return r;
});
const planHint = computed(() => {
  const p = shark.rule.jq_plan;
  if (p === 'b') return '方案B：每日20种子（2500+2×5000+8000），较极限建议手动交单';
  if (p === 'c') return '方案C：每日领取14+偷10（2×2500+2×8000），后两周冲量';
  return '方案A：自定义手动配置，下方设置直接生效（其余两套方案的配置互不影响）';
});

// 恢复当前方案B/C的默认配置
function resetPlan() {
  const r = shark.rule;
  const pk = r.jq_plan;
  if (pk !== 'b' && pk !== 'c') return;
  const defaults = {
    b: {
      jq_task_limit: 100, jq_special: 6, jq_exceed: 3, jq_threshold: 100,
      jq_week_scores: [2500, 5000, 5000, 10000],
      jq_special_set: ['1-7=2,3', '1-7=2,3', '1-7=2,3', '1-7=2,3'],
      jq_normal_set: ['1-7=光:12,分:2', '1-7=光:12,分:2', '1-7=光:12,分:2', '1-2=光:12,分:2|3=分:6|4-7=光:12,分:2'],
      jq_order_limit: ['1-2=12|3=50|4-7=12', '1-2=32|3=60|4-7=32', '1-2=32|3=60|4-7=32', '1-2=80|3=100|4-7=40'],
      jq_giveup_time: ['4-7=17|1-3=14', '1-7=12', '1-7=12', '1-7=12'],
    },
    c: {
      jq_task_limit: 100, jq_special: 6, jq_exceed: 3, jq_threshold: 100,
      jq_week_scores: [2500, 2500, 8000, 10000],
      jq_special_set: ['1-7=2,3', '1-7=2,3', '1-7=2,3', '1-7=2,3'],
      jq_normal_set: ['1-7=光:12,分:2', '1-7=光:12,分:2', '1-2=光:12,分:4|3=分:6|4-7=光:12,分:4', '1-2=光:10,分:6|3=分:9|4-7=光:12,分:4'],
      jq_order_limit: ['1-2=12|3=50|4-7=12', '1-2=12|3=60|4-7=12', '1-2=50|3=100|4-7=50', '1-2=70|3=100|4-7=50'],
      jq_giveup_time: ['4-7=17|1-3=14', '4-7=17|1-3=14', '1-7=12', '1-7=12'],
    },
  };
  r[`jq_plan_${pk}`] = JSON.parse(JSON.stringify(defaults[pk]));
}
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
.jq-nums { gap: 14px; }
.jq-num-item { display: flex; align-items: center; gap: 6px; }
.jq-num-label { font-size: 12px; color: var(--el-text-color-secondary); }

/* ===== 节气控分：方案B/C 分周提交配置 ===== */
.jq-week-conf { flex-direction: column; align-items: stretch; gap: 6px; min-width: 640px; }
.jq-preset { display: flex; align-items: center; gap: 8px; flex-wrap: wrap; }
.jq-week-row {
  display: grid; grid-template-columns: 52px 100px 1fr 1.4fr 1.3fr 1.2fr;
  gap: 6px; align-items: center;
}
.jq-week-head span { font-size: 12px; color: var(--el-text-color-secondary); }
.jq-week-label { font-size: 12px; color: var(--el-text-color-secondary); }
.keji-lv-input { width: 140px !important; }
.fr-row-top .fr-ctrl { padding-bottom: 8px; }
.fr-hint { font-size: 12px; color: var(--el-text-color-secondary); }
.fr-query-result { font-size: 13px; color: var(--el-color-primary); }

/* ===== 偷节气种子 ===== */
.steal-help {
  font-size: 12px; color: var(--el-text-color-secondary);
  line-height: 1.8; white-space: pre-line; max-width: 760px;
}
.steal-plans { gap: 6px; }

@media (max-width: 720px) { .fr-label { width: 110px; font-size: 13px; } }


</style>
