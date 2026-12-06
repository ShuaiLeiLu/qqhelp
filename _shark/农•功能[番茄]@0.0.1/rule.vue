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
        <!-- ============================== 种植 ============================== -->
        <!-- 基础设置 -->
        <div v-if="activeTab === 'other' && activeSubTab === 'pkg'" class="fc-page">
          <div class="fr-row">
            <span class="fr-label">自动开启</span>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.pkg_auto_open" size="small" inline-prompt
                style="--el-switch-on-color: #13ce66; --el-switch-off-color: #909399;" active-text="开启" inactive-text="关闭" />
              <el-input-number v-model="shark.rule.pkg_interval_hour" :min="1" :step="1" size="small" style="width: 90px; margin: 0 6px" />
              <span class="fr-hint">小时每查询一次，数量大于0就全部打开</span>
            </div>
          </div>
          <div class="fr-row fr-row-top">
            <span class="fr-label">选择包裹</span>
            <div class="fr-ctrl">
              <el-checkbox-group v-model="shark.rule.pkg_ids">
                <el-checkbox v-for="pkg in pkgList" :key="pkg.id" :value="pkg.id">{{ pkg.name }}({{ pkg.id }})</el-checkbox>
              </el-checkbox-group>
            </div>
          </div>
        </div>
        <!-- 商店统计（只查询不消耗） -->
        <div v-if="activeTab === 'other' && activeSubTab === 'shopstat'" class="fc-page">
          <div class="fr-row">
            <span class="fr-label">开启开关</span>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.enable_stat" size="small" inline-prompt
                style="--el-switch-on-color: #13ce66; --el-switch-off-color: #909399;" active-text="开启" inactive-text="关闭" />
              <span class="fr-hint">需插件总开关与下方开启开关同时打开才会工作；只查询记录，不消耗任何资源</span>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">手动同步</span>
            <div class="fr-ctrl">
              <el-button type="primary" size="small" :loading="shopStat.loading" @click="shopStatAct()">立即同步勾选模块</el-button>
              <el-button size="small" @click="loadShopStat()">刷新状态</el-button>
              <span class="fr-hint">{{ shopStat.msg || `累计同步 ${shopStat.syncCount} 个时段 · 上次完成 ${shopStat.lastUpdate || '尚未同步'}` }}</span>
            </div>
          </div>
          <div class="fr-row" v-for="m in statModules" :key="m.key">
            <span class="fr-label">{{ m.name }}</span>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule[m.enable]" size="small" inline-prompt
                style="--el-switch-on-color: #13ce66; --el-switch-off-color: #909399;" active-text="开启" inactive-text="关闭" />
              <span class="fr-hint" style="margin-left: 8px">每天</span>
              <el-input-number v-model.number="shark.rule[m.hours[0]]" :min="0" :max="23" size="small" style="width: 80px" />
              <template v-if="m.hours.length > 1">
                <span class="fr-hint">点和</span>
                <el-input-number v-model.number="shark.rule[m.hours[1]]" :min="0" :max="23" size="small" style="width: 80px" />
              </template>
              <span class="fr-hint">点各查询一次</span>
            </div>
          </div>
        </div>

        <!-- 运输机 -->
        <div v-if="activeTab === 'other' && activeSubTab === 'transport'" class="fc-page">
          <div class="fr-row">
            <span class="fr-label">开启开关</span>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.enable_transport" size="small" inline-prompt
                style="--el-switch-on-color: #13ce66; --el-switch-off-color: #909399;" active-text="开启" inactive-text="关闭" />
              <el-input-number v-model="shark.rule.om_interval" :min="1" :step="1" size="small" style="width: 90px; margin: 0 6px" />
              <span class="fr-hint">分钟每扫描一次</span>
            </div>
          </div>
          <div class="fr-row fr-row-top">
            <span class="fr-label">提交订单级别</span>
            <div class="fr-ctrl">
              <el-select v-model="shark.rule.om_type" multiple size="small" style="width: 280px" placeholder="默认全部">
                <el-option v-for="o in omTypeOptions" :key="o.value" :label="o.name" :value="o.value" />
              </el-select>
            </div>
          </div>
          <div class="fr-row fr-row-top">
            <span class="fr-label">奖励类型</span>
            <div class="fr-ctrl">
              <el-select v-model="shark.rule.om_currency" multiple size="small" style="width: 280px" placeholder="默认全部">
                <el-option v-for="o in omCurrencyOptions" :key="o.value" :label="o.name" :value="o.value" />
              </el-select>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">固定订单限制</span>
            <div class="fr-ctrl">
              <el-checkbox v-model="shark.rule.om_fixedlimit">固定订单每日仅提交一次</el-checkbox>
              <el-checkbox v-model="shark.rule.om_refresh_enough">不满足条件自动刷新订单</el-checkbox>
              <el-checkbox v-model="shark.rule.om_refresh_material">材料不足也刷新订单</el-checkbox>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">免费刷新卡</span>
            <div class="fr-ctrl">
              <el-checkbox v-model="shark.rule.om_freecd">使用免费刷新卡</el-checkbox>
              <el-checkbox v-model="shark.rule.om_freecd_last">仅对最后一个订单使用</el-checkbox>
            </div>
          </div>
        </div>

        <!-- 种子精华（不提取节气/加工坊/运输机/美食/未点亮图鉴的种子） -->
        <div v-if="activeTab === 'other' && activeSubTab === 'zzjh'" class="fc-page">
          <div class="fr-row">
            <span class="fr-label">开启开关</span>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.enable_sfm" size="small" inline-prompt
                style="--el-switch-on-color: #13ce66; --el-switch-off-color: #909399;" active-text="开启" inactive-text="关闭" />
              <el-input-number v-model="shark.rule.sfm_interval" :min="1" :step="1" size="small" style="width: 90px; margin: 0 6px" />
              <span class="fr-hint">分钟每扫描一次</span>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">保留精华</span>
            <div class="fr-ctrl">
              <el-input-number v-model.number="shark.rule.sfm_essence_sale" :min="0" :step="1000" size="small" style="width: 150px" />
              <span class="fr-hint">超出保留部分自动售出</span>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">提取数量阈值</span>
            <div class="fr-ctrl">
              <span class="fr-hint">未指定种子时，只提取数量超过</span>
              <el-input-number v-model.number="shark.rule.sfm_seed_exceeded" :min="0" :step="1" size="small" style="width: 90px" />
              <span class="fr-hint">的种子</span>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">指定提取种子</span>
            <div class="fr-ctrl">
              <el-input v-model="shark.rule.sfm_seed_select" size="small" placeholder="名称或ID(多个用,分隔)" style="width: 280px" clearable />
            </div>
          </div>
        </div>

        <!-- 蜂巢（默认保留1w点券不自动升级蜂巢） -->
        <div v-if="activeTab === 'other' && activeSubTab === 'bee'" class="fc-page">
          <div class="fr-row">
            <span class="fr-label">开启开关</span>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.enable_bee" size="small" inline-prompt
                style="--el-switch-on-color: #13ce66; --el-switch-off-color: #909399;" active-text="开启" inactive-text="关闭" />
              <el-input-number v-model="shark.rule.hive_interval" :min="1" :step="1" size="small" style="width: 90px; margin: 0 6px" />
              <span class="fr-hint">分钟每扫描一次</span>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">自动收取派出</span>
            <div class="fr-ctrl">
              <el-checkbox v-model="shark.rule.hive_auto">自动派出和收取蜜蜂</el-checkbox>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">加速休息</span>
            <div class="fr-ctrl">
              <el-checkbox v-model="shark.rule.hive_pollen_use">自动喂食花粉加速</el-checkbox>
              <el-checkbox v-model="shark.rule.hive_money_use">花粉不足用金币加速</el-checkbox>
              <span class="fr-hint">剩余休息大于30分钟才执行</span>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">蜂蜜处理</span>
            <div class="fr-ctrl">
              <el-select v-model="shark.rule.hive_honey_sell" size="small" style="width: 200px">
                <el-option label="保留" :value="0" />
                <el-option label="出售(40点券/蜂蜜)" :value="1" />
                <el-option label="升级蜜蜂(优先最低级)" :value="2" />
              </el-select>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">升级蜂巢</span>
            <div class="fr-ctrl">
              <span class="fr-hint">自动升级蜂巢到</span>
              <el-input-number v-model.number="shark.rule.hive_upgrade" :min="0" :step="1" size="small" style="width: 90px" />
              <span class="fr-hint">级（0=不升级；点券保留1万不消耗）</span>
            </div>
          </div>
        </div>

        <!-- 路边小摊 -->
        <div v-if="activeTab === 'other' && activeSubTab === 'xiaotan'" class="fc-page">
          <div class="fr-row">
            <span class="fr-label">开启开关</span>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.enable_xiaotan" size="small" inline-prompt
                style="--el-switch-on-color: #13ce66; --el-switch-off-color: #909399;" active-text="开启" inactive-text="关闭" />
              <el-input-number v-model="shark.rule.tsm_interval" :min="1" :step="1" size="small" style="width: 90px; margin: 0 6px" />
              <span class="fr-hint">分钟每扫描一次</span>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">摊位与货架</span>
            <div class="fr-ctrl">
              <el-checkbox v-model="shark.rule.tsm_upgrade">自动升级小摊</el-checkbox>
              <el-checkbox v-model="shark.rule.tsm_shelf_unlock">自动解锁货架</el-checkbox>
              <el-checkbox v-model="shark.rule.tsm_shelf_level">自动升级货架</el-checkbox>
              <el-checkbox v-model="shark.rule.tsm_shelf_stage">满级后提升品质</el-checkbox>
              <el-checkbox v-model="shark.rule.tsm_advertise">自动打广告</el-checkbox>
            </div>
          </div>
          <div class="fr-row fr-row-top">
            <span class="fr-label">自动上架果实</span>
            <div class="fr-ctrl">
              <el-select v-model="shark.rule.tsm_up_crop" multiple filterable size="small" style="width: 340px" placeholder="不选则不上架">
                <el-option label="加工坊材料" :value="999990" />
                <el-option label="运输机材料" :value="999991" />
                <el-option v-for="c in xtCropOptions" :key="c.id" :label="`${c.id}-${c.name}`" :value="c.id" />
              </el-select>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">上架价格</span>
            <div class="fr-ctrl">
              <el-select v-model="shark.rule.tsm_up_price" size="small" style="width: 110px">
                <el-option label="最小值" :value="1" />
                <el-option label="最大值" :value="2" />
              </el-select>
              <el-select v-model="shark.rule.tsm_up_type" size="small" style="width: 110px">
                <el-option label="金币" :value="1" />
                <el-option label="点券" :value="2" />
              </el-select>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">提交NPC</span>
            <div class="fr-ctrl">
              <el-select v-model="shark.rule.tsm_npc" size="small" style="width: 130px">
                <el-option label="不提交" :value="0" />
                <el-option label="换取金币" :value="1" />
                <el-option label="换取点券" :value="2" />
              </el-select>
              <el-select v-model="shark.rule.tsm_npc_way" size="small" style="width: 150px">
                <el-option label="不足时不提交" :value="0" />
                <el-option label="不足时提交一颗" :value="1" />
              </el-select>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">自动购买</span>
            <div class="fr-ctrl">
              <el-select v-model="shark.rule.tsm_buy" multiple size="small" style="width: 200px" placeholder="不选则不购买">
                <el-option label="好友摊" :value="1" />
                <el-option label="陌生人摊" :value="2" />
              </el-select>
              <el-select v-model="shark.rule.tsm_buy_type" multiple size="small" style="width: 160px" placeholder="币种默认不限">
                <el-option label="金币" :value="1" />
                <el-option label="点券" :value="2" />
              </el-select>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">购买设置</span>
            <div class="fr-ctrl">
              <el-input v-model="shark.rule.tsm_buy_friend" size="small" placeholder="仅从指定QQ号购买(逗号分隔)" style="width: 220px" clearable />
              <span class="fr-hint">在售数量少于</span>
              <el-input-number v-model.number="shark.rule.tsm_buy_num" :min="10" :max="60" :step="1" size="small" style="width: 90px" />
              <span class="fr-hint">颗不买</span>
            </div>
          </div>
          <div class="fr-row fr-row-top">
            <span class="fr-label">购买果实</span>
            <div class="fr-ctrl">
              <el-select v-model="shark.rule.tsm_buy_crop" multiple filterable size="small" style="width: 340px" placeholder="默认运输机+加工坊材料">
                <el-option label="加工坊材料" :value="999990" />
                <el-option label="运输机材料" :value="999991" />
                <el-option v-for="c in xtCropOptions" :key="c.id" :label="`${c.id}-${c.name}`" :value="c.id" />
              </el-select>
            </div>
          </div>
        </div>

        <!-- 加工坊 -->
        <div v-if="activeTab === 'other' && activeSubTab === 'sm'" class="fc-page">
          <div class="fr-row">
            <span class="fr-label">开启开关</span>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.enable_sm" size="small" inline-prompt
                style="--el-switch-on-color: #13ce66; --el-switch-off-color: #909399;" active-text="开启" inactive-text="关闭" />
              <el-input-number v-model="shark.rule.sm_interval" :min="1" :step="1" size="small" style="width: 90px; margin: 0 6px" />
              <span class="fr-hint">分钟每扫描一次</span>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">升级与配方</span>
            <div class="fr-ctrl">
              <el-checkbox v-model="shark.rule.sm_upgrade">自动升级加工坊</el-checkbox>
              <el-checkbox v-model="shark.rule.sm_unlock">自动解锁配方</el-checkbox>
              <el-checkbox v-model="shark.rule.sm_freecd">使用免费加速卡</el-checkbox>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">赠送次数</span>
            <div class="fr-ctrl">
              <el-checkbox v-model="shark.rule.sm_present">自动赠送好友工作次数（每日10次）</el-checkbox>
              <el-input v-model="shark.rule.sm_friend" size="small" placeholder="指定好友QQ号(逗号分隔)" style="width: 200px" clearable />
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">出售产品</span>
            <div class="fr-ctrl">
              <span class="fr-hint">每种产品保留</span>
              <el-input-number v-model.number="shark.rule.sm_sale" :min="-1" :step="1" size="small" style="width: 100px" />
              <span class="fr-hint">个（超出售出换点券，-1=不出售）</span>
            </div>
          </div>
          <div class="fr-row fr-row-top">
            <span class="fr-label">指定加工产品</span>
            <div class="fr-ctrl">
              <el-select v-model="shark.rule.sm_formula" multiple size="small" style="width: 380px" placeholder="不选则不加工">
                <el-option label="加工库存少于N个的产品" :value="999993" />
                <el-option label="加工库存少于3个的产品" :value="999990" />
                <el-option label="加工运输机订单缺少的产品" :value="999991" />
                <el-option label="加工每日点券收益最高的产品" :value="999992" />
                <el-option label="加工库存最少且材料充足的产品" :value="999994" />
                <el-option v-for="f in formulaOptions" :key="f.id" :label="`${f.id}-${f.name}(lv${f.unlock_level})`" :value="f.id" />
              </el-select>
              <el-input-number v-if="(shark.rule.sm_formula || []).includes(999993)" v-model.number="shark.rule.sm_formula_quantity" :min="0" :step="1" size="small" style="width: 100px" />
            </div>
          </div>
        </div>

        <!-- 许愿树 -->
        <div v-if="activeTab === 'other' && activeSubTab === 'wish'" class="fc-page">
          <div class="fr-row">
            <span class="fr-label">开启开关</span>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.enable_wish" size="small" inline-prompt
                style="--el-switch-on-color: #13ce66; --el-switch-off-color: #909399;" active-text="开启" inactive-text="关闭" />
              <el-input-number v-model="shark.rule.wish_interval" :min="1" :step="1" size="small" style="width: 90px; margin: 0 6px" />
              <span class="fr-hint">分钟每扫描一次</span>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">好友祝福</span>
            <div class="fr-ctrl">
              <el-checkbox v-model="shark.rule.wish_helpfriend">帮好友祝福（每日12次）</el-checkbox>
              <span class="fr-hint">自己也每日自动祝福10次（开启开关即生效）</span>
            </div>
          </div>
          <div class="fr-row fr-row-top">
            <span class="fr-label">许愿物品</span>
            <div class="fr-ctrl fr-ctrl-col">
              <div>
                <el-checkbox-group v-model="shark.rule.wish_list">
                  <el-checkbox v-for="w in wishOptions" :key="w.value" :value="w.value">{{ w.name }}</el-checkbox>
                </el-checkbox-group>
              </div>
              <span class="fr-hint">勾选后自动许愿（许愿栏位数随星等级增长，1~5栏）；免费摘星随开关自动执行</span>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">魔法棒</span>
            <div class="fr-ctrl">
              <el-checkbox v-model="shark.rule.wish_magicwand">使用魔法棒一键摘星</el-checkbox>
              <span class="fr-hint">背包有魔法棒且星星未满10颗时自动摘满</span>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">许愿星</span>
            <div class="fr-ctrl">
              <el-select v-model.number="shark.rule.wish_vstar" size="small" style="width: 220px">
                <el-option label="不使用" :value="0" />
                <el-option label="自动升阶（星阶<15）" :value="1" />
                <el-option label="许愿池抽奖（每日3次）" :value="2" />
              </el-select>
              <span class="fr-hint">消耗背包许愿星</span>
            </div>
          </div>
        </div>

        <!-- 订单小屋（种植走种植引擎方案#10~#14） -->
        <div v-if="activeTab === 'other' && activeSubTab === 'xiaowu'" class="fc-page">
          <div class="fr-row">
            <span class="fr-label">开启开关</span>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.enable_xiaowu" size="small" inline-prompt
                style="--el-switch-on-color: #13ce66; --el-switch-off-color: #909399;" active-text="开启" inactive-text="关闭" />
              <el-input-number v-model="shark.rule.xiaowu_interval" :min="1" :step="1" size="small" style="width: 90px; margin: 0 6px" />
              <span class="fr-hint">分钟每扫描一次</span>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">提交订单</span>
            <div class="fr-ctrl">
              <el-checkbox-group v-model="shark.rule.xiaowu_orders">
                <el-checkbox :value="0">普通订单</el-checkbox>
                <el-checkbox :value="1">钻石订单</el-checkbox>
              </el-checkbox-group>
              <span class="fr-hint">材料齐即自动提交（每日上限8单，钻石优先），不勾=全部提交</span>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">自动刷新</span>
            <div class="fr-ctrl">
              <el-checkbox v-model="shark.rule.xiaowu_refresh">订单超过3天且无钻石订单时自动刷新</el-checkbox>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">补货种植</span>
            <div class="fr-ctrl">
              <span class="fr-hint">使用「农•经典-种植方案」#10订单小屋当前等级作物（或#11~#14指定等级），材料不足自动补种</span>
            </div>
          </div>
        </div>

        <!-- 兑换 -->
        <div v-if="activeTab === 'other' && activeSubTab === 'exchange'" class="fc-page">
          <div class="fr-row">
            <span class="fr-label">开启开关</span>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.enable_exchange" size="small" inline-prompt
                style="--el-switch-on-color: #13ce66; --el-switch-off-color: #909399;" active-text="开启" inactive-text="关闭" />
              <el-input-number v-model="shark.rule.exchange_interval" :min="1" :step="1" size="small" style="width: 90px; margin: 0 6px" />
              <span class="fr-hint">分钟每扫描一次</span>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">金币换点券</span>
            <div class="fr-ctrl">
              <el-select v-model.number="shark.rule.exchangeCoupon" size="small" style="width: 220px">
                <el-option label="不兑换" :value="0" />
                <el-option label="档位1" :value="1" />
                <el-option label="档位2" :value="2" />
                <el-option label="档位3" :value="3" />
                <el-option label="档位4" :value="4" />
              </el-select>
              <span class="fr-hint">每日一次，档位对应游戏内兑换选项</span>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">VIP兑换</span>
            <div class="fr-ctrl">
              <el-checkbox v-model="shark.rule.exchangeFertilizer">VIP兑换普通化肥（背包补到99999）</el-checkbox>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">每日点券商城</span>
            <div class="fr-ctrl">
              <el-checkbox v-model="shark.rule.coupon_exchange_fertilizer_20">化肥包x20</el-checkbox>
              <el-checkbox v-model="shark.rule.coupon_exchange_yushi_20">鱼食包x20</el-checkbox>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">自动开福袋</span>
            <div class="fr-ctrl">
              <el-checkbox v-model="shark.rule.copperLuckyBags">铜福袋</el-checkbox>
              <el-checkbox v-model="shark.rule.silverLuckyBag">银福袋</el-checkbox>
              <el-checkbox v-model="shark.rule.goldenLuckyBag">金福袋</el-checkbox>
            </div>
          </div>
          <div class="fr-row fr-row-top">
            <span class="fr-label">捕鱼商店</span>
            <div class="fr-ctrl fr-ctrl-col">
              <div>
                <el-checkbox-group v-model="shark.rule.buyu_buy">
                  <el-checkbox v-for="item in buyuItems" :key="item.value" :value="item.value">{{ item.name }}</el-checkbox>
                </el-checkbox-group>
              </div>
              <span class="fr-hint">用贝壳自动兑换勾选的商店物品（每日补偿领取在 农•活动-农场捕鱼补领）</span>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">土地评级</span>
            <div class="fr-ctrl">
              <el-checkbox v-model="shark.rule.landRating">每日领取土地评级奖励</el-checkbox>
            </div>
          </div>
        </div>

        <!-- 鱼塘 -->
        <div v-if="activeTab === 'other' && activeSubTab === 'fish'" class="fc-page">
          <div class="fr-row">
            <span class="fr-label">开启开关</span>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.enable_fish" size="small" inline-prompt
                style="--el-switch-on-color: #13ce66; --el-switch-off-color: #909399;" active-text="开启" inactive-text="关闭" />
              <el-input-number v-model="shark.rule.fish_interval" :min="1" :step="1" size="small" style="width: 90px; margin: 0 6px" />
              <span class="fr-hint">分钟每扫描一次</span>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">购买放养</span>
            <div class="fr-ctrl">
              <el-select v-model.number="shark.rule.fish_feed" size="small" style="width: 200px">
                <el-option v-for="item in buyFishOptions" :key="item.value" :label="item.name" :value="item.value" />
              </el-select>
              <span class="fr-hint">塘有空位时按余额购买放养</span>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">背包鱼苗</span>
            <div class="fr-ctrl">
              <el-checkbox-group v-model="shark.rule.bagfish_first">
                <el-checkbox :value="1">优先放养背包鱼苗</el-checkbox>
                <el-checkbox :value="2">不放养稀有鱼苗</el-checkbox>
              </el-checkbox-group>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">阶段鱼食</span>
            <div class="fr-ctrl">
              <el-select v-model.number="shark.rule.fishFood" size="small" style="width: 200px" clearable>
                <el-option v-for="item in fishFoodOptions" :key="item.value" :label="item.name" :value="item.value" />
              </el-select>
              <span class="fr-hint">每个生长阶段自动使用一次（需背包有货）</span>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">有性鱼配对</span>
            <div class="fr-ctrl">
              <el-checkbox-group v-model="shark.rule.xyfish_pair">
                <el-checkbox :value="3">成熟期配对</el-checkbox>
                <el-checkbox :value="4">收获期配对</el-checkbox>
              </el-checkbox-group>
              <span class="fr-hint">配对中的鱼不收获</span>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">珍珠蚌</span>
            <div class="fr-ctrl">
              <el-checkbox-group v-model="shark.rule.mussel_hungry">
                <el-checkbox :value="1">自动喂食/治疗</el-checkbox>
                <el-checkbox :value="285">蚌食不足自动购买普通蚌食</el-checkbox>
              </el-checkbox-group>
              <span class="fr-hint">收获珍珠/满经验自动升级常开</span>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">商店兑换</span>
            <div class="fr-ctrl">
              <el-select v-model="shark.rule.shop_exchange" multiple collapse-tags size="small" style="width: 320px"
                placeholder="选择珍珠兑换项">
                <el-option v-for="item in fishExchangeOptions" :key="item.value" :label="item.name" :value="item.value" />
              </el-select>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">仓库成鱼</span>
            <div class="fr-ctrl">
              <el-checkbox v-model="shark.rule.fish_sell">自动出售成鱼</el-checkbox>
              <el-checkbox v-model="shark.rule.piece_compose">鱼苗碎片自动合成</el-checkbox>
              <el-checkbox disabled>免费珍珠抽奖每日自动（内置）</el-checkbox>
            </div>
          </div>
        </div>

        <!-- 小仙 -->
        <div v-if="activeTab === 'other' && activeSubTab === 'xiaoxian'" class="fc-page">
          <div class="fr-row">
            <span class="fr-label">开启开关</span>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.enable_xiaoxian" size="small" inline-prompt
                style="--el-switch-on-color: #13ce66; --el-switch-off-color: #909399;" active-text="开启" inactive-text="关闭" />
              <el-input-number v-model="shark.rule.xiaoxian_interval" :min="1" :step="1" size="small" style="width: 90px; margin: 0 6px" />
              <span class="fr-hint">分钟每扫描一次</span>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">收取供奉</span>
            <div class="fr-ctrl">
              <el-checkbox v-model="shark.rule.getMoney">自动收取供奉金币</el-checkbox>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">供奉小仙</span>
            <div class="fr-ctrl">
              <el-checkbox-group v-model="shark.rule.gongFdelect">
                <el-checkbox :value="1">小仙女</el-checkbox>
                <el-checkbox :value="2">土地公</el-checkbox>
                <el-checkbox :value="3">财神爷</el-checkbox>
                <el-checkbox :value="4">仙皇</el-checkbox>
              </el-checkbox-group>
              <span class="fr-hint">每日一轮：遍历好友，供奉其对应类型的守护小仙（上限50个）</span>
            </div>
          </div>
          <div class="fr-row fr-row-top">
            <span class="fr-label">添加好友</span>
            <div class="fr-ctrl fr-ctrl-col">
              <div>
                <el-checkbox-group v-model="shark.rule.xiaoxian_addfris">
                  <el-checkbox :value="1">小仙女</el-checkbox>
                  <el-checkbox :value="2">土地公</el-checkbox>
                  <el-checkbox :value="3">财神爷</el-checkbox>
                  <el-checkbox :value="4">仙皇</el-checkbox>
                  <el-checkbox :value="5">无条件</el-checkbox>
                </el-checkbox-group>
              </div>
              <span class="fr-hint">扫描好友推荐列表，对方持有对应守护小仙时自动发送好友申请（同号当日只申请一次）</span>
            </div>
          </div>
        </div>

        <!-- 潜艇（深海探险） -->
        <div v-if="activeTab === 'other' && activeSubTab === 'qt'" class="fc-page">
          <div class="fr-row">
            <span class="fr-label">开启开关</span>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.enable_qt" size="small" inline-prompt
                style="--el-switch-on-color: #13ce66; --el-switch-off-color: #909399;" active-text="开启" inactive-text="关闭" />
              <el-input-number v-model="shark.rule.qt_interval" :min="5" :step="5" size="small" style="width: 90px; margin: 0 6px" />
              <span class="fr-hint">分钟每扫描一次</span>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">开油桶</span>
            <div class="fr-ctrl">
              <el-checkbox v-model="shark.rule.freeWrench">免费扳手</el-checkbox>
              <el-checkbox v-model="shark.rule.wrench">付费扳手</el-checkbox>
              <el-input-number v-model="shark.rule.wrenchLimit" :min="0" :step="1" size="small" style="width: 90px" />
              <span class="fr-hint">付费扳手保留数量</span>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">探险订单</span>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.orderEnable" size="small" inline-prompt active-text="交单" inactive-text="停用" />
              <span class="fr-hint" style="margin: 0 6px">金币≥</span>
              <el-input-number v-model="shark.rule.orderMoneyLimit" :min="0" :step="100" size="small" style="width: 80px" />
              <span class="fr-hint" style="margin: 0 6px">经验≥</span>
              <el-input-number v-model="shark.rule.orderExpLimit" :min="0" :step="10" size="small" style="width: 80px" />
              <span class="fr-hint" style="margin: 0 6px">矿物≥</span>
              <el-input-number v-model="shark.rule.orderItemLimit" :min="0" :step="1" size="small" style="width: 70px" />
              <span class="fr-hint" style="margin: 0 6px">种；库存前</span>
              <el-input-number v-model="shark.rule.orderOreTopN" :min="0" :step="1" size="small" style="width: 70px" />
              <span class="fr-hint" style="margin-left: 6px">种矿物的单矿订单才交(0=不限)，不满足自动刷新</span>
            </div>
          </div>
          <div class="fr-row fr-row-top">
            <span class="fr-label">潜艇派遣</span>
            <div class="fr-ctrl fr-ctrl-col">
              <div>
                <el-switch v-model="shark.rule.sendEnable" size="small" inline-prompt active-text="派遣" inactive-text="停用"
                  style="margin-right: 10px" />
                <el-button size="small" @click="addQtSub">新增配置位</el-button>
                <el-button size="small" @click="delQtSub">删除末位</el-button>
                <span class="fr-hint" style="margin-left: 8px">自动选择潜艇=深度最大者；自动选择海域=按库存矿物匹配度</span>
              </div>
              <div v-for="(sub, i) in shark.rule.submarines" :key="i" style="margin-top: 4px">
                <el-select v-model="sub.index" size="small" style="width: 150px">
                  <el-option v-for="item in qtShips" :key="item.value" :label="item.name" :value="item.value" />
                </el-select>
                <span class="fr-hint" style="margin: 0 6px">前往</span>
                <el-select v-model="sub.areaid" size="small" style="width: 210px">
                  <el-option v-for="item in qtAreas" :key="item.value" :label="item.name" :value="item.value" />
                </el-select>
              </div>
            </div>
          </div>
          <div class="fr-row">
            <span class="fr-label">潜艇升级</span>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.upgradeEnable" size="small" inline-prompt active-text="升级" inactive-text="停用" />
              <el-select v-model.number="shark.rule.upgradeSubmarine.index" size="small" style="width: 140px; margin: 0 6px" clearable>
                <el-option v-for="item in qtShips" :key="item.value" :label="item.name" :value="item.value" />
              </el-select>
              <span class="fr-hint" style="margin: 0 6px">目标等级</span>
              <el-input-number v-model="shark.rule.upgradeSubmarine.targetLevel" :min="0" :max="100" :step="1" size="small" style="width: 80px" />
              <el-radio-group v-model="shark.rule.upgradeSubmarine.type" size="small" style="margin-left: 10px">
                <el-radio :value="1">坚固</el-radio>
                <el-radio :value="2">武装</el-radio>
                <el-radio :value="3">闪避</el-radio>
                <el-radio :value="4">幸运</el-radio>
                <el-radio :value="5">深度</el-radio>
              </el-radio-group>
            </div>
          </div>
          <div class="fr-row fr-row-top">
            <span class="fr-label">潜艇商店</span>
            <div class="fr-ctrl fr-ctrl-col">
              <div>
                <el-switch v-model="shark.rule.shopEnable" size="small" inline-prompt active-text="购买" inactive-text="停用" />
                <span class="fr-hint" style="margin-left: 8px">每12小时一轮，金币不足自动跳过</span>
              </div>
              <el-checkbox-group v-model="shark.rule.shopItemIds" style="margin-top: 4px">
                <el-checkbox v-for="item in qtGoodsList" :key="item.value" :value="item.value">{{ item.name }}</el-checkbox>
              </el-checkbox-group>
            </div>
          </div>
        </div>

      </div>
    </div>
  </div>
</template>

<script setup>import { inject, ref, reactive, computed, onMounted, onUnmounted } from 'vue';

const shark = inject('shark');

// ===== 版块联动：规则页切换版块时记录，面板页打开时自动跳转到同版块 =====
// 单版块插件专用页签联动键，避免与其它插件互相覆盖记住的页签。
const UI_TAB_KEY = 'ncgn_ui_tab';

// ===== 顶部导航栏配置（单版块插件：只保留农•功能版块） =====
const navList = [
  { key: 'other', name: '农•功能', icon: '📦' },
];

// ===== 左侧子导航配置 =====
const subTabsMap = {
  other: [
    { key: 'exchange', name: '兑换', icon: '🔄' },
    { key: 'xiaoxian', name: '小仙', icon: '🧚' },
    { key: 'bee', name: '蜂巢', icon: '🐝' },
    { key: 'fish', name: '鱼塘', icon: '🐟' },
    { key: 'qt', name: '潜艇', icon: '🚢' },
    { key: 'wish', name: '许愿树', icon: '🌟' },
    { key: 'sm', name: '加工坊', icon: '🏭' },
    { key: 'transport', name: '运输机', icon: '🚚' },
    { key: 'xiaowu', name: '订单小屋', icon: '🏠' },
    { key: 'xiaotan', name: '路边小摊', icon: '🛒' },
    { key: 'zzjh', name: '种子精华', icon: '⚗️' },
    { key: 'pkg', name: '包裹管理', icon: '📦' },
    { key: 'shopstat', name: '商店统计', icon: '📊' },
  ],
};

const activeTab = ref('other');
const activeSubTab = ref('exchange');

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

// ===== 包裹管理（仅开关配置；统计信息见面板-其它） =====
const pkgList = [
  { id: 105, name: '神兽材料随机包' },
  { id: 171, name: '应龙包裹' },
  { id: 31, name: '铂金红包' },
];
// ===== 商店统计（仅开关配置；明细统计见面板-其它） =====
const statModules = [
  { key: 'charm', name: '魅力之星', enable: 'stat_charm', hours: ['stat_charm_hour'] },
  { key: 'surprise', name: '惊喜商城', enable: 'stat_surprise', hours: ['stat_surprise_hour'] },
  { key: 'family', name: '家族贡献', enable: 'stat_family', hours: ['stat_family_hour_1', 'stat_family_hour_2'] },
  { key: 'fish', name: '捕鱼补偿', enable: 'stat_fish', hours: ['stat_fish_hour'] },
  { key: 'mbfamily', name: '手农家族', enable: 'stat_mbfamily', hours: ['stat_mbfamily_hour'] },
  { key: 'seed', name: '种子精华', enable: 'stat_seed', hours: ['stat_seed_hour'] },
  { key: 'pasture', name: '牧场九宫格', enable: 'stat_pasture', hours: ['stat_pasture_hour'] },
  { key: 'pfamtask', name: '牧场家族任务', enable: 'stat_pfamtask', hours: ['stat_pfamtask_hour'] },
  { key: 'wishstar', name: '许愿星', enable: 'stat_wishstar', hours: ['stat_wishstar_hour'] },
];
const shopStat = reactive({ loading: false, msg: '', syncCount: 0, lastUpdate: '' });

// 读取累计同步概要（内存即时返回）
async function loadShopStat() {
  try {
    const ret = await shark.invoke('getShopStat');
    if (ret) {
      shopStat.syncCount = ret.syncCount || 0;
      shopStat.lastUpdate = ret.lastUpdate || '';
    }
  } catch {}
}

// 立即同步（后台执行，随后自动补拉概要）
async function shopStatAct() {
  shopStat.loading = true;
  try {
    const ret = await shark.invoke('shopStatAct', { action: 'sync' });
    shopStat.msg = ret?.msg || (ret?.ok ? '执行成功' : '执行失败');
  } catch (e) {
    shopStat.msg = (e && e.message) || e;
  }
  shopStat.loading = false;
  setTimeout(loadShopStat, 5000);
  setTimeout(loadShopStat, 15000);
  setTimeout(loadShopStat, 30000);
}

onMounted(() => {
  const r = shark.rule;
  // 版块联动：打开规则页时跟随面板当前版块，之后实时跟随面板切换
  let savedTab = null;
  try { savedTab = localStorage.getItem(UI_TAB_KEY); } catch {}
  if (savedTab && navList.some((n) => n.key === savedTab) && savedTab !== activeTab.value) switchTab(savedTab);
  window.addEventListener('storage', onStorageTab);
  // 包裹管理字段兜底（间隔已改小时制，旧 pkg_interval 分钟值自动换算）
  if (!Array.isArray(r.pkg_ids)) r.pkg_ids = [];
  // 其它版块功能模块字段兜底（旧规则数据缺字段）
  if (!Array.isArray(r.om_type)) r.om_type = [-1];
  if (!Array.isArray(r.om_currency)) r.om_currency = [-1];
  if (!Array.isArray(r.tsm_up_crop)) r.tsm_up_crop = [];
  if (!Array.isArray(r.tsm_buy)) r.tsm_buy = [];
  if (!Array.isArray(r.tsm_buy_crop)) r.tsm_buy_crop = [];
  if (!Array.isArray(r.tsm_buy_type)) r.tsm_buy_type = [];
  if (!Array.isArray(r.sm_formula)) r.sm_formula = [];
  if (!Array.isArray(r.wish_list)) r.wish_list = [];
  if (!Array.isArray(r.xiaowu_orders)) r.xiaowu_orders = [];
  // 批次3（鱼塘/小仙/潜艇）字段兜底
  if (!Array.isArray(r.bagfish_first)) r.bagfish_first = [];
  if (!Array.isArray(r.xyfish_pair)) r.xyfish_pair = [];
  if (!Array.isArray(r.mussel_hungry)) r.mussel_hungry = [];
  if (!Array.isArray(r.shop_exchange)) r.shop_exchange = [];
  if (!Array.isArray(r.gongFdelect)) r.gongFdelect = [];
  if (!Array.isArray(r.shopItemIds)) r.shopItemIds = [];
  if (!Array.isArray(r.submarines)) r.submarines = [{ index: 0, areaid: 0 }];
  if (!r.upgradeSubmarine || typeof r.upgradeSubmarine !== 'object') {
    r.upgradeSubmarine = { index: 0, targetLevel: 0, type: 0 };
  }
  // 包裹开启间隔（小时制换算兜底）
  {
    let h = Number(r.pkg_interval_hour);
    if (!(Number.isFinite(h) && h > 0)) {
      const m = Number(r.pkg_interval);
      h = Number.isFinite(m) && m > 0 ? Math.max(1, Math.round(m / 60)) : 24;
    }
    r.pkg_interval_hour = h;
  }
  // 商店统计字段兜底（旧规则数据缺字段）
  const STAT_HOURS = { stat_charm_hour: 1, stat_surprise_hour: 2, stat_family_hour_1: 3, stat_family_hour_2: 13, stat_fish_hour: 4, stat_mbfamily_hour: 5, stat_seed_hour: 6, stat_pasture_hour: 7, stat_pfamtask_hour: 8, stat_wishstar_hour: 9 };
  for (const hk of Object.keys(STAT_HOURS)) {
    const h = Math.floor(Number(r[hk]));
    if (!(Number.isFinite(h) && h >= 0 && h <= 23)) r[hk] = STAT_HOURS[hk];
  }
});

// ===== 其它版块-功能模块（运输机/种子精华/蜂巢/小摊） =====
const otherState = reactive({ transport: null, sfm: null, bee: null, xiaotan: null });

async function refreshOther() {
  try {
    const ret = await shark.invoke('getOtherData');
    if (ret) Object.assign(otherState, ret);
  } catch {}
}

async function runOther(key) {
  try {
    await shark.invoke('runOtherModule', { module: key });
  } catch {}
  setTimeout(refreshOther, 3000);
  setTimeout(refreshOther, 10000);
}

const otherTimer = setInterval(refreshOther, 15000);
onUnmounted(() => clearInterval(otherTimer));

// 小摊/精华可选果实（运输机+加工坊材料全集）
const xtCropOptions = ref([]);
async function loadXtCrops() {
  try {
    const list = await shark.invoke('getOtherCropOptions');
    xtCropOptions.value = Array.isArray(list) ? list : [];
  } catch {}
}
loadXtCrops();

// 运输机订单级别/奖励类型选项
const omTypeOptions = [
  { name: '全部', value: -1 },
  { name: '固定-栗子', value: 102 },
  { name: '固定-金桔', value: 104 },
  { name: '村级', value: 1 },
  { name: '区级', value: 2 },
  { name: '市级', value: 3 },
  { name: '省级', value: 4 },
  { name: '国家级', value: 5 },
  { name: '洲际级', value: 6 },
  { name: '世界级', value: 7 },
];
const omCurrencyOptions = [
  { name: '全部', value: -1 },
  { name: '经验', value: 30 },
  { name: '金币', value: 6 },
  { name: '点券', value: 39 },
];

// 加工坊配方选项（config_other formula 段，只读配置查询）
const formulaOptions = ref([]);
async function loadFormulaOptions() {
  try {
    const list = await shark.invoke('getFormulaOptions');
    formulaOptions.value = Array.isArray(list) ? list : [];
  } catch {}
}
loadFormulaOptions();

// ===== 鱼塘选项 =====
const buyFishOptions = [
  { name: '不放养', value: 0 },
  { name: '订单小屋所需鱼', value: 99999 },
  { name: '小丑鱼[650金币]', value: 2 }, { name: '蝶鱼[940金币]', value: 4 },
  { name: '皇家丝鲈[1100金币]', value: 5 }, { name: '鹦鹉鱼[1340金币]', value: 6 },
  { name: '蓝唐王鱼[741金币]', value: 7 }, { name: '孔雀鱼[1450金币]', value: 8 },
  { name: '虎皮鱼[1200金币]', value: 9 }, { name: '绿海龟[2025金币]', value: 10 },
  { name: '彩虹鱼[1550金币]', value: 11 }, { name: '宽带蝴蝶鱼[1070金币]', value: 12 },
  { name: '蝠鲼[4800金币]', value: 13 }, { name: '金鱼[1500金币]', value: 17 },
  { name: '斗鱼[2000金币]', value: 18 }, { name: '接吻鱼[3800金币]', value: 19 },
  { name: '虎头金鱼[6000金币]', value: 30 }, { name: '狐狸鱼[6000金币]', value: 31 },
  { name: '黄三角倒吊[6000金币]', value: 32 }, { name: '彩粉鱼[6000金币]', value: 33 },
  { name: '文种金鱼[6000金币]', value: 34 }, { name: '燕尾鱼[6000金币]', value: 35 },
  { name: '花罗汉[24点券]', value: 50 }, { name: '金花鲈[26点券]', value: 51 },
  { name: '埃及神仙[90点券]', value: 102 }, { name: '宝莲灯[120点券]', value: 103 },
  { name: '短翅蝙蝠[140点券]', value: 104 }, { name: '土耳其神仙[160点券]', value: 105 },
  { name: '七彩神仙[180点券]', value: 106 }, { name: '火兔灯[180点券]', value: 107 },
  { name: 'VIP皇冠[200点券]', value: 225 },
];
const fishFoodOptions = [
  { name: '普通鱼食(-2小时)', value: 1 }, { name: '高级鱼食(-5小时)', value: 2 },
  { name: '超级鱼食(-8小时)', value: 3 }, { name: '普通点券鱼食(-2小时)', value: 5 },
  { name: '高级点券鱼食(-5小时)', value: 6 }, { name: '超级点券鱼食(-8小时)', value: 7 },
];
const XZ_NAMES = ['水瓶座', '双鱼座', '白羊座', '金牛座', '双子座', '巨蟹座', '狮子座', '处女座', '天枰座', '天蝎座', '射手座', '魔羯座'];
const fishExchangeOptions = [
  { name: '全部星座鱼苗碎片', value: 1 }, { name: '升级鱼塘鱼苗碎片', value: 2 },
  { name: '白色营养液', value: 3 }, { name: '红色营养液', value: 4 }, { name: '黄色营养液', value: 5 },
  ...Array.from({ length: 12 }, (_, i) => ({ name: `${XZ_NAMES[i]}碎片`, value: 192 + i })),
];

// ===== 潜艇选项 =====
const qtShips = [
  { value: 0, name: '自动选择潜艇' },
  ...['初心者号', '探险家号', '勇气号', '阳光号', '挑战者号', '梦想号', '寻宝者号', '追光者号', '海恋号', '终结者号', '外星人号', '大鲨鱼号', '魔法球号', '三栖豪车', '土豪金号']
    .map((name, i) => ({ value: i + 1, name: `${i + 1}号-${name}` })),
];
const qtAreas = [
  { value: 0, name: '自动选择海域' },
  ...[9, 14, 20, 28, 38, 50, 64, 80, 98, 118].map((d, i) => ({ value: i + 1, name: `${i + 1}号海域(最大深度${d})` })),
];
const qtGoodsList = [
  { value: 1571, name: '初级零件' }, { value: 1572, name: '中级零件' }, { value: 1573, name: '高级零件' }, { value: 1574, name: '超级零件' },
  { value: 1551, name: '抵御碎片' }, { value: 1552, name: '加速碎片' }, { value: 1553, name: '探索碎片' }, { value: 1554, name: '节能碎片' }, { value: 1555, name: '掠夺碎片' },
  { value: 274, name: '红色营养液' }, { value: 275, name: '黄色营养液' }, { value: 276, name: '白色营养液' },
  { value: 1575, name: '深海红晶石' }, { value: 1576, name: '深海蓝晶石' }, { value: 1577, name: '深海绿晶石' }, { value: 1578, name: '深海黄晶石' },
  { value: 2173, name: '三色精华' }, { value: 2174, name: '七彩精华' }, { value: 2471, name: '改装晶块' },
  { value: 4276, name: '叉枝藻' }, { value: 4272, name: '粗枝软骨藻' }, { value: 4271, name: '鹅掌菜' }, { value: 4278, name: '海人草' },
  { value: 4275, name: '海蛇草' }, { value: 4277, name: '拟厚膜藻' }, { value: 4274, name: '石莼' }, { value: 4273, name: '小石花菜' },
];
function addQtSub() {
  shark.rule.submarines = shark.rule.submarines.concat({ index: 0, areaid: 0 });
}
function delQtSub() {
  shark.rule.submarines = shark.rule.submarines.slice(0, -1);
}

// 许愿树愿望选项（type,itemId；虚拟类 itemid=0 按 type 匹配）
const wishOptions = [
  { name: '点券', value: '39,1' },
  { name: '金币', value: '6,0' },
  { name: '经验', value: '30,0' },
  { name: '珍珠', value: '88,0' },
  { name: '三色精华', value: '37,2173' },
  { name: '七彩精华', value: '37,2174' },
  { name: '深海红晶石', value: '37,1575' },
  { name: '深海蓝晶石', value: '37,1576' },
  { name: '深海绿晶石', value: '37,1577' },
  { name: '深海黄晶石', value: '37,1578' },
  { name: '扳手', value: '37,1580' },
  { name: '普通鱼食', value: '24,1' },
  { name: '高级鱼食', value: '24,2' },
  { name: '普通点券鱼食', value: '24,5' },
];

// 捕鱼商店兑换选项（值"itemtype,itemid"；虚拟类 itemid=0 按 type 匹配）
const buyuItems = [
  { name: 'v币', value: '114,0' },
  { name: '经验', value: '30,0' },
  { name: '金币', value: '6,0' },
  { name: '点券', value: '39,1' },
  { name: '珍珠', value: '88,0' },
  { name: '花粉', value: '37,80' },
  { name: '狗粮', value: '4,1' },
  { name: '加工冷却剂', value: '37,78' },
  { name: '运输机刷新卡', value: '37,79' },
  { name: '扳手', value: '37,1580' },
  { name: '深海红晶石', value: '37,1575' },
  { name: '深海蓝晶石', value: '37,1576' },
  { name: '红色营养液', value: '37,274' },
  { name: '三色精华', value: '37,2173' },
  { name: '七彩精华', value: '37,2174' },
  { name: '普通化肥', value: '3,1' },
  { name: '高速化肥', value: '3,2' },
  { name: '极速化肥', value: '3,3' },
  { name: '飞速化肥', value: '3,7' },
  { name: '普通有机肥', value: '3,30' },
  { name: '高速有机肥', value: '3,31' },
  { name: '极速有机肥', value: '3,32' },
  { name: '飞速有机肥', value: '3,33' },
  { name: '普通鱼食', value: '24,1' },
  { name: '高级鱼食', value: '24,2' },
  { name: '普通点券鱼食', value: '24,5' },
  { name: '高级点券鱼食', value: '24,6' },
  { name: '普通罐头', value: '7,1' },
  { name: '高速罐头', value: '7,2' },
  { name: '极速罐头', value: '7,3' },
  { name: '飞速罐头', value: '7,4' },
  { name: '普通经验种子', value: '97,1' },
];

onUnmounted(() => {
  window.removeEventListener('storage', onStorageTab);
});
onMounted(() => {
  loadShopStat(); // 商店统计概要（累计同步次数/上次完成时间）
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
