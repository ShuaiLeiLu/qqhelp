<template>
  <div class="fc-layout">
    <!-- ===== 顶部导航栏（单版块插件） ===== -->
    <div class="fc-topnav">
      <div class="fc-nav-item is-active">
        <span class="fc-nav-icon">🐑</span>
        <span class="fc-nav-text">牧•功能</span>
      </div>
    </div>

    <!-- ===== 主体：左侧子导航 + 右侧规则 ===== -->
    <div class="fc-body">
      <div class="fc-sidebar">
        <div
          v-for="sub in subTabs"
          :key="sub.key"
          class="fc-sub-item"
          :class="{ 'is-active': activeSub === sub.key }"
          @click="activeSub = sub.key"
        >
          <span class="fc-sub-icon">{{ sub.icon }}</span>
          <span class="fc-sub-text">{{ sub.name }}</span>
        </div>
      </div>

      <div class="fc-content">
        <!-- ============================== 养殖 ============================== -->
        <div v-if="activeSub === 'aqua'" class="fc-page">
          <div class="fr-row">
            <div class="fr-label">养殖</div>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.enable_aqua" />
              <span class="fr-hint">建筑升级/科研/补牧草/清理/罐头/放养/图鉴/金钻/福袋/黄金卡</span>
            </div>
          </div>
          <div class="fr-row">
            <div class="fr-label">扫描间隔（分钟）</div>
            <div class="fr-ctrl">
              <el-input-number v-model="shark.rule.aq_interval" :min="5" :max="120" />
              <span class="fr-hint">动物成熟或科研到期会自动提前执行</span>
            </div>
          </div>

          <div class="fr-divider">建筑与科研</div>
          <div class="fr-row">
            <div class="fr-label">自动升级窝建筑</div>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.aq_upgrade_house" />
              <span class="fr-hint">每轮最多升1级，需牧场等级达标且金币充足</span>
            </div>
          </div>
          <div class="fr-row">
            <div class="fr-label">自动升级棚建筑</div>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.aq_upgrade_shed" />
              <span class="fr-hint">每轮最多升1级，需牧场等级达标且金币充足</span>
            </div>
          </div>
          <div class="fr-row fr-row-top">
            <div class="fr-label">窝科研</div>
            <div class="fr-ctrl fr-ctrl-col">
              <el-select v-model="shark.rule.aq_house_research" multiple clearable filterable placeholder="按位置循环开科研" style="width: 240px" @visible-change="(v) => v && loadResearch()">
                <el-option v-for="item in houseResearchList" :key="item.id" :label="`${item.name} (Lv.${item.level})`" :value="item.id" :title="`科研成本: ${item.researchcost}，科研时间: ${item.researchtime}s`" />
              </el-select>
              <span class="fr-hint">科研完成后自动收获并开下一轮（消耗金币）</span>
            </div>
          </div>
          <div class="fr-row fr-row-top">
            <div class="fr-label">棚科研</div>
            <div class="fr-ctrl fr-ctrl-col">
              <el-select v-model="shark.rule.aq_shed_research" multiple clearable filterable placeholder="按位置循环开科研" style="width: 240px" @visible-change="(v) => v && loadResearch()">
                <el-option v-for="item in shedResearchList" :key="item.id" :label="`${item.name} (Lv.${item.level})`" :value="item.id" :title="`科研成本: ${item.researchcost}，科研时间: ${item.researchtime}s`" />
              </el-select>
            </div>
          </div>

          <div class="fr-divider">牧草与清理</div>
          <div class="fr-row">
            <div class="fr-label">自动补牧草</div>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.aq_food_buy" />
              <span class="fr-hint">牧草低于下方阈值时自动补（购买消耗金币）</span>
            </div>
          </div>
          <div class="fr-row">
            <div class="fr-label">牧草阈值</div>
            <div class="fr-ctrl">
              <el-input-number v-model="shark.rule.aq_food_min" :min="0" :max="9999" :step="100" />
              <span class="fr-hint">低于该值自动补到阈值（不高于牧场VIP持有上限）</span>
            </div>
          </div>
          <div class="fr-row">
            <div class="fr-label">自动拍蚊/扫便</div>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.aq_clean" />
            </div>
          </div>

          <div class="fr-divider">罐头加速</div>
          <div class="fr-row">
            <div class="fr-label">罐头自动加速</div>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.aq_canned" />
              <span class="fr-hint">每个成长阶段使用一次罐头（消耗道具）</span>
            </div>
          </div>
          <div class="fr-row" v-if="shark.rule.aq_canned">
            <div class="fr-label">使用哪种罐头</div>
            <div class="fr-ctrl">
              <el-select v-model="shark.rule.aq_canned_id" clearable placeholder="自动（浪费最小）" style="width: 220px">
                <el-option v-for="item in CANNED" :key="item.tId" :label="item.tName" :value="item.tId" :title="item.tDesc" />
              </el-select>
            </div>
          </div>
          <div class="fr-row" v-if="shark.rule.aq_canned">
            <div class="fr-label">剩余时间门槛</div>
            <div class="fr-ctrl">
              <el-input-number v-model="shark.rule.aq_canned_threshold" :min="0" :max="86400" :step="600" />
              <span class="fr-hint">只对剩余≤该秒数的动物喂（0=不限制）</span>
            </div>
          </div>
          <div class="fr-row" v-if="shark.rule.aq_canned">
            <div class="fr-label">只对图鉴动物</div>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.aq_canned_book_only" />
              <span class="fr-hint">只对金钻图鉴内收录的动物使用罐头</span>
            </div>
          </div>
          <div class="fr-row" v-if="shark.rule.aq_canned">
            <div class="fr-label">指定动物cId</div>
            <div class="fr-ctrl">
              <el-input v-model="shark.rule.aq_canned_ids" placeholder="动物cId逗号分隔，空=不限" style="width: 280px" />
            </div>
          </div>

          <div class="fr-divider">放养补位</div>
          <div class="fr-row">
            <div class="fr-label">自动放养补空位</div>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.aq_release" />
              <span class="fr-hint">从背包投放动物到空窝/棚</span>
            </div>
          </div>
          <div class="fr-row" v-if="shark.rule.aq_release">
            <div class="fr-label">放养模式</div>
            <div class="fr-ctrl">
              <el-select v-model="shark.rule.aq_animals" style="width: 280px">
                <el-option label="按背包顺序" :value="0" />
                <el-option label="库存从大到小" :value="1" />
                <el-option label="库存从小到大" :value="3" />
                <el-option label="等级从大到小" :value="4" />
                <el-option label="等级从小到大" :value="5" />
                <el-option label="指定动物（不足自动购买）" :value="2" />
              </el-select>
            </div>
          </div>
          <div class="fr-row" v-if="shark.rule.aq_release && shark.rule.aq_animals === 2">
            <div class="fr-label">指定窝动物tId</div>
            <div class="fr-ctrl">
              <el-input v-model="shark.rule.aq_house_id" placeholder="窝动物tId（不足自动购买，消耗金币）" style="width: 280px" />
            </div>
          </div>
          <div class="fr-row" v-if="shark.rule.aq_release && shark.rule.aq_animals === 2">
            <div class="fr-label">指定棚动物tId</div>
            <div class="fr-ctrl">
              <el-input v-model="shark.rule.aq_shed_id" placeholder="棚动物tId（不足自动购买，消耗金币）" style="width: 280px" />
            </div>
          </div>
          <div class="fr-row" v-if="shark.rule.aq_release && shark.rule.aq_animals === 0">
            <div class="fr-label">优先放养tId</div>
            <div class="fr-ctrl">
              <el-input v-model="shark.rule.aq_release_ids" placeholder="动物tId逗号分隔，空=按背包顺序" style="width: 280px" />
            </div>
          </div>
          <div class="fr-row">
            <div class="fr-label">优先放养欢心企鹅</div>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.aq_happy_penguin" />
              <span class="fr-hint">背包有欢心企鹅(2439)时优先投满空窝</span>
            </div>
          </div>
          <div class="fr-row fr-row-top">
            <div class="fr-label">放养优先级</div>
            <div class="fr-ctrl fr-ctrl-col">
              <el-select v-model="shark.rule.aq_animal_priority" multiple :multiple-limit="3" clearable placeholder="按选择顺序执行，默认: 企鹅→图鉴→普通" style="width: 320px">
                <el-option label="欢心企鹅" :value="1" />
                <el-option label="图鉴兑换" :value="2" />
                <el-option label="普通动物" :value="3" />
              </el-select>
            </div>
          </div>

          <div class="fr-divider">图鉴兑换与奖励</div>
          <div class="fr-row fr-row-top">
            <div class="fr-label">窝图鉴放养</div>
            <div class="fr-ctrl fr-ctrl-col">
              <el-select v-model="shark.rule.aq_book_house" clearable placeholder="关闭" style="width: 280px">
                <el-option v-for="item in BOOK_MODES" :key="item.id" :label="item.name" :value="item.id" />
              </el-select>
              <span class="fr-hint">材料不足会兑换（消耗玛瑙/钻石等，绿色玛瑙可自动补）</span>
            </div>
          </div>
          <div class="fr-row fr-row-top">
            <div class="fr-label">棚图鉴放养</div>
            <div class="fr-ctrl fr-ctrl-col">
              <el-select v-model="shark.rule.aq_book_shed" clearable placeholder="关闭" style="width: 280px">
                <el-option v-for="item in BOOK_MODES" :key="item.id" :label="item.name" :value="item.id" />
              </el-select>
            </div>
          </div>
          <div class="fr-row">
            <div class="fr-label">绿玛瑙不足自动兑</div>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.aq_green_mn" />
              <span class="fr-hint">图鉴兑换时绿色玛瑙不足自动用金钻补</span>
            </div>
          </div>
          <div class="fr-row">
            <div class="fr-label">自动领图鉴奖励</div>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.aq_claim_book" />
              <span class="fr-hint">点亮(3/5/10只)与星级(10/20/30星)礼包自动领取</span>
            </div>
          </div>

          <div class="fr-divider">金钻动物与兑换</div>
          <div class="fr-row">
            <div class="fr-label">金钻动物补位</div>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.aq_gold_animal" />
              <span class="fr-hint">金钻窝/棚自动购买金动物补满（2001棚/2002窝，消耗金钻）</span>
            </div>
          </div>
          <div class="fr-row fr-row-top">
            <div class="fr-label">金钻兑换</div>
            <div class="fr-ctrl fr-ctrl-col">
              <el-checkbox-group v-model="shark.rule.aq_jingzuan">
                <el-checkbox v-for="item in JINGZUAN" :key="item.type" :label="item.type">{{ item.name }}</el-checkbox>
              </el-checkbox-group>
              <span class="fr-hint">按勾选顺序兑换，失败即停（消耗点券/经验/金币/金钻）</span>
            </div>
          </div>

          <div class="fr-divider">福袋 / 道具 / 黄金卡</div>
          <div class="fr-row">
            <div class="fr-label">自动开福袋</div>
            <div class="fr-ctrl">
              <el-input v-model="shark.rule.aq_lucky_bag" placeholder="福袋道具id逗号分隔（350简单/351一般/352挑战/353随机），空=不开" style="width: 500px" />
            </div>
          </div>
          <div class="fr-row fr-row-top">
            <div class="fr-label">自动使用道具</div>
            <div class="fr-ctrl fr-ctrl-col">
              <el-checkbox-group v-model="shark.rule.aq_props">
                <el-checkbox v-for="item in PROPS" :key="item.id" :label="item.id">{{ item.name }}</el-checkbox>
              </el-checkbox-group>
              <span class="fr-hint">使用背包里的对应道具（黄金卡单独控制）</span>
            </div>
          </div>
          <div class="fr-row">
            <div class="fr-label">自动使用黄金卡</div>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.aq_gold_card" />
              <span class="fr-hint">黄金动物卡(10分钟)：成熟动物收获翻倍</span>
            </div>
          </div>
          <div class="fr-row" v-if="shark.rule.aq_gold_card">
            <div class="fr-label">数量超过才使用</div>
            <div class="fr-ctrl">
              <el-input-number v-model="shark.rule.aq_gold_card_min" :min="0" :max="999" />
              <span class="fr-hint">背包黄金卡数量超过该值才用1张</span>
            </div>
          </div>
          <div class="fr-row" v-if="shark.rule.aq_gold_card">
            <div class="fr-label">生效期秒熟动物</div>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.aq_gold_card_mature" />
              <span class="fr-hint">黄金卡生效期间用罐头贪心秒熟未成熟动物</span>
            </div>
          </div>
          <div class="fr-row" v-if="shark.rule.aq_gold_card && shark.rule.aq_gold_card_mature">
            <div class="fr-label">只秒熟图鉴动物</div>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.aq_gold_card_book_only" />
            </div>
          </div>

          <div class="fr-divider">小工具</div>
          <div class="fr-row">
            <div class="fr-label">查找动物ID</div>
            <div class="fr-ctrl">
              <el-input v-model="animalName" placeholder="输入动物名称" style="width: 180px" @keyup.enter="findAnimalId" />
              <el-button type="primary" plain @click="findAnimalId">查询</el-button>
              <span class="fr-hint" v-if="animalId">ID: {{ animalId }}</span>
            </div>
          </div>
        </div>

        <!-- ============================== 饲养大厅 ============================== -->
        <div v-if="activeSub === 'hall'" class="fc-page">
          <div class="fr-row">
            <div class="fr-label">饲养大厅</div>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.enable_hall" />
              <span class="fr-hint">投喂/收获/魔力棒/售产品/抚摸好友</span>
            </div>
          </div>
          <div class="fr-row">
            <div class="fr-label">扫描间隔（分钟）</div>
            <div class="fr-ctrl">
              <el-input-number v-model="shark.rule.hf_interval" :min="5" :max="120" />
            </div>
          </div>
          <div class="fr-row">
            <div class="fr-label">自动投喂</div>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.hf_feed" />
            </div>
          </div>
          <div class="fr-row" v-if="shark.rule.hf_feed">
            <div class="fr-label">指定投喂动物</div>
            <div class="fr-ctrl">
              <el-input v-model="shark.rule.hf_feed_ids" placeholder="动物aid逗号分隔（1金鸡/2奶牛/3绵羊），空=全部" style="width: 340px" />
            </div>
          </div>
          <div class="fr-row" v-if="shark.rule.hf_feed">
            <div class="fr-label">食物不足时购买</div>
            <div class="fr-ctrl">
              <el-radio-group v-model="shark.rule.hf_food_buy">
                <el-radio label="0">不买</el-radio>
                <el-radio label="1">金币</el-radio>
                <el-radio label="2">点券</el-radio>
              </el-radio-group>
            </div>
          </div>
          <div class="fr-row">
            <div class="fr-label">自动收获</div>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.hf_harvest" />
            </div>
          </div>
          <div class="fr-row">
            <div class="fr-label">魔力棒自动加速</div>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.hf_magic" />
              <span class="fr-hint">按生产剩余时间与 cd_times 计算用量（消耗道具）</span>
            </div>
          </div>
          <div class="fr-row" v-if="shark.rule.hf_magic">
            <div class="fr-label">指定魔力棒动物</div>
            <div class="fr-ctrl">
              <el-input v-model="shark.rule.hf_magic_ids" placeholder="动物aid逗号分隔，空=全部" style="width: 280px" />
            </div>
          </div>
          <div class="fr-row">
            <div class="fr-label">自动售出产品</div>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.hf_sale" />
              <span class="fr-hint">收获的产品全部售出换金钻</span>
            </div>
          </div>
          <div class="fr-row">
            <div class="fr-label">自动抚摸好友</div>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.hf_help" />
              <span class="fr-hint">上限按牧场VIP表自动读取，无VIP每日5次（+牧草x100/次）</span>
            </div>
          </div>
        </div>

        <!-- ============================== 栖息大树 ============================== -->
        <div v-if="activeSub === 'bird'" class="fc-page">
          <div class="fr-row">
            <div class="fr-label">栖息大树</div>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.enable_bird" />
              <span class="fr-hint">飞鸟派遣/收获/升级/大树升级/售果实</span>
            </div>
          </div>
          <div class="fr-row">
            <div class="fr-label">扫描间隔（分钟）</div>
            <div class="fr-ctrl">
              <el-input-number v-model="shark.rule.bd_interval" :min="5" :max="120" />
            </div>
          </div>
          <div class="fr-row">
            <div class="fr-label">工作时长（秒）</div>
            <div class="fr-ctrl">
              <el-input-number v-model="shark.rule.bd_work_time" :min="600" :max="86400" :step="600" />
              <span class="fr-hint">飞鸟单次工作时长，状态不准时在此校准</span>
            </div>
          </div>
          <div class="fr-row fr-row-top">
            <div class="fr-label">派遣类型</div>
            <div class="fr-ctrl fr-ctrl-col">
              <el-checkbox-group v-model="shark.rule.bd_dispatch">
                <el-checkbox label="1">金币</el-checkbox>
                <el-checkbox label="2">经验</el-checkbox>
                <el-checkbox label="3">金钻</el-checkbox>
                <el-checkbox label="4">精力</el-checkbox>
                <el-checkbox label="5">点券</el-checkbox>
                <el-checkbox label="6">奇遇币</el-checkbox>
              </el-checkbox-group>
              <span class="fr-hint">空=不派遣（下方指定飞鸟优先于按类型派遣）</span>
            </div>
          </div>
          <div class="fr-row fr-row-top">
            <div class="fr-label">指定派遣飞鸟</div>
            <div class="fr-ctrl fr-ctrl-col">
              <el-select v-model="shark.rule.bd_dispatch_ids" multiple clearable filterable placeholder="不选则按类型派遣" style="width: 460px" @visible-change="(v) => v && loadBirds()">
                <el-option v-for="bird in ownedBirdList" :key="bird.id" :label="`${bird.name}(${RANK_DESC[bird.rank] || bird.rank}${bird.lv}) [${bird.sale_type_tip}] ID:${bird.id}`" :value="bird.id" />
              </el-select>
            </div>
          </div>
          <div class="fr-row">
            <div class="fr-label">自动升级飞鸟</div>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.bd_uplv" />
              <span class="fr-hint">按品种表校准神羽/碎片，足够时自动升级（消耗道具）</span>
            </div>
          </div>
          <div class="fr-row" v-if="shark.rule.bd_uplv">
            <div class="fr-label">升级上限</div>
            <div class="fr-ctrl">
              <el-input-number v-model="shark.rule.bd_uplv_max" :min="110" :max="410" :step="10" />
              <span class="fr-hint">阶+级复合值（410=4阶10级封顶）</span>
            </div>
          </div>
          <div class="fr-row">
            <div class="fr-label">自动升级大树</div>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.bd_tree_uplv" />
              <span class="fr-hint">精力点足够时升级（按 flybirdtree 表校准）</span>
            </div>
          </div>
          <div class="fr-row">
            <div class="fr-label">自动售果实</div>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.bd_sale_fruit" />
              <span class="fr-hint">仓库内的果实全部售出</span>
            </div>
          </div>
          <div class="fr-row">
            <div class="fr-label">好友飞鸟帮助</div>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.bd_help" />
              <span class="fr-hint">请求好友最高级飞鸟来帮忙（消耗金钻10/次，上限按VIP表）</span>
            </div>
          </div>
          <div class="fr-row fr-row-top" v-if="shark.rule.bd_help">
            <div class="fr-label">帮助飞鸟类型</div>
            <div class="fr-ctrl fr-ctrl-col">
              <el-checkbox-group v-model="shark.rule.bd_help_types">
                <el-checkbox label="1">金钻</el-checkbox>
                <el-checkbox label="2">经验</el-checkbox>
                <el-checkbox label="3">金币</el-checkbox>
                <el-checkbox label="4">精力</el-checkbox>
                <el-checkbox label="5">点券</el-checkbox>
                <el-checkbox label="6">奇遇币</el-checkbox>
              </el-checkbox-group>
              <span class="fr-hint">只请求这些产出的好友飞鸟（空=不筛选）</span>
            </div>
          </div>
        </div>

        <!-- ============================== 表演场 ============================== -->
        <div v-if="activeSub === 'show'" class="fc-page">
          <div class="fr-row">
            <div class="fr-label">表演场</div>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.enable_show" />
              <span class="fr-hint">上阵表演/收取/PK/仓库/神秘礼盒</span>
            </div>
          </div>
          <div class="fr-row">
            <div class="fr-label">扫描间隔（分钟）</div>
            <div class="fr-ctrl">
              <el-input-number v-model="shark.rule.pf_interval" :min="5" :max="120" />
            </div>
          </div>
          <div class="fr-row">
            <div class="fr-label">体力模式</div>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.pf_tili_free_only" active-text="仅免费" inactive-text="可用道具" />
            </div>
          </div>
          <div class="fr-row">
            <div class="fr-label">留家精灵</div>
            <div class="fr-ctrl">
              <el-input v-model="shark.rule.pf_sprite_home" placeholder="精灵opt_id逗号分隔，按顺序上舞台0；空=按战力自动补位" style="width: 420px" />
            </div>
          </div>
          <div class="fr-row">
            <div class="fr-label">外派精灵</div>
            <div class="fr-ctrl">
              <el-input v-model="shark.rule.pf_sprite_away" placeholder="精灵opt_id逗号分隔，自动找好友家空闲舞台" style="width: 320px" />
            </div>
          </div>
          <div class="fr-row">
            <div class="fr-label">踢台精灵</div>
            <div class="fr-ctrl">
              <el-input v-model="shark.rule.pf_kick_id" placeholder="上阵后立即下阵的精灵opt_id，空=不踢" style="width: 280px" />
            </div>
          </div>
          <div class="fr-row">
            <div class="fr-label">保留最后一次收获</div>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.pf_keep_last" />
              <span class="fr-hint">留家精灵演满3次不收取，保证连续派遣（需填留家精灵）</span>
            </div>
          </div>
          <div class="fr-row">
            <div class="fr-label">自动PK</div>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.pf_pk" />
              <span class="fr-hint">选我方-对方表演值差>100 且舞台等级最低的目标</span>
            </div>
          </div>
          <div class="fr-row" v-if="shark.rule.pf_pk">
            <div class="fr-label">每日PK上限</div>
            <div class="fr-ctrl">
              <el-input-number v-model="shark.rule.pf_pk_max" :min="1" :max="2" />
            </div>
          </div>
          <div class="fr-row">
            <div class="fr-label">仓库扩容目标</div>
            <div class="fr-ctrl">
              <el-input-number v-model="shark.rule.pf_warehouse_uplv" :min="0" :max="15" />
              <span class="fr-hint">仓库等级低于该值时按配置表自动扩容（0=不扩容）</span>
            </div>
          </div>
          <div class="fr-row">
            <div class="fr-label">自动开神秘礼盒</div>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.pf_secret_box" />
              <span class="fr-hint">消耗仓库幸运礼盒+礼券</span>
            </div>
          </div>
          <div class="fr-row" v-if="shark.rule.pf_secret_box">
            <div class="fr-label">仅6连开</div>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.pf_secret_six" />
              <span class="fr-hint">不足6盒+5券不开</span>
            </div>
          </div>
          <div class="fr-row">
            <div class="fr-label">自动出售道具</div>
            <div class="fr-ctrl">
              <el-input v-model="shark.rule.pf_sell" placeholder="仓库道具tcId逗号分隔，空=不出售" style="width: 280px" />
            </div>
          </div>
          <div class="fr-row" v-if="shark.rule.pf_sell">
            <div class="fr-label">保留数量</div>
            <div class="fr-ctrl">
              <el-input-number v-model="shark.rule.pf_sell_keep" :min="0" :max="999" />
              <span class="fr-hint">每种道具保留数量，超出部分售出换荣誉</span>
            </div>
          </div>
        </div>

        <!-- ============================== 偷好友产物 ============================== -->
        <div v-if="activeSub === 'steal'" class="fc-page">
          <div class="fr-row">
            <div class="fr-label">偷好友产物</div>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.enable_steal" />
              <span class="fr-hint">预筛直偷 + 待落地精准回偷（含防风控节奏）</span>
            </div>
          </div>
          <div class="fr-row">
            <div class="fr-label">扫描间隔（分钟）</div>
            <div class="fr-ctrl">
              <el-input-number v-model="shark.rule.st_interval" :min="10" :max="120" />
              <span class="fr-hint">有"待落地"预约时会提前到点执行</span>
            </div>
          </div>
          <div class="fr-row">
            <div class="fr-label">帮好友抓生产</div>
            <div class="fr-ctrl">
              <el-switch v-model="shark.rule.st_help_produce" />
              <span class="fr-hint">好友动物待抓时帮抓去生产，约16秒后产物落地可精准回偷</span>
            </div>
          </div>
          <div class="fr-row">
            <div class="fr-label">说明</div>
            <div class="fr-ctrl">
              <span class="fr-hint">日限自动熔断（次日恢复）；保底/失败好友分别冷却30/10分钟；随机顺序+抖动防风控</span>
            </div>
          </div>
        </div>
      </div>
    </div>
  </div>
</template>

<script setup>import { inject, ref, onMounted } from 'vue';

const shark = inject('shark');

// ===== 子导航 =====
const subTabs = [
  { key: 'aqua', name: '养殖', icon: '🐄' },
  { key: 'hall', name: '饲养大厅', icon: '🏛️' },
  { key: 'bird', name: '栖息大树', icon: '🌳' },
  { key: 'show', name: '表演场', icon: '🎭' },
  { key: 'steal', name: '偷产物', icon: '🥷' },
];
const activeSub = ref('aqua');

// ===== 常量 =====
// 金钻兑换 type 映射
const JINGZUAN = [
  { type: 1, name: '招财猫(棚,200点券)' },
  { type: 4, name: '富贵竹(窝,200点券)' },
  { type: 2, name: '经验蝴蝶(棚,300经验)' },
  { type: 5, name: '经验蘑菇(窝,300经验)' },
  { type: 3, name: '金蟾(棚,400金币)' },
  { type: 6, name: '招财树(窝,400金币)' },
  { type: 7, name: '金钱龟(棚,500金钻)' },
  { type: 8, name: '貔貅(窝,500金钻)' },
];

// 图鉴放养七模式
const BOOK_MODES = [
  { id: '1', name: '自动点亮图鉴' },
  { id: '2', name: '自动点亮三星金钻图鉴' },
  { id: '3', name: '自动三星第一章节图鉴' },
  { id: '4', name: '自动三星第二章节图鉴' },
  { id: '5', name: '自动三星第三章节图鉴' },
  { id: '6', name: '自动三星第四章节图鉴' },
  { id: '7', name: '自动养殖背包图鉴动物' },
];

// 罐头表
const CANNED = [
  { tId: 1, tName: '普通罐头', tDesc: '每阶段一次，减3小时' },
  { tId: 2, tName: '高速罐头', tDesc: '每阶段一次，减8小时' },
  { tId: 3, tName: '极速罐头', tDesc: '每阶段一次，减12小时' },
  { tId: 4, tName: '迷你罐头', tDesc: '每阶段一次，减1小时' },
  { tId: 30, tName: '迷你有机罐头', tDesc: '可多次，减1小时' },
  { tId: 31, tName: '普通有机罐头', tDesc: '可多次，减3小时' },
  { tId: 32, tName: '高速有机罐头', tDesc: '可多次，减8小时' },
  { tId: 33, tName: '极速有机罐头', tDesc: '可多次，减12小时' },
  { tId: 36, tName: '工坊有机罐头', tDesc: '可多次，减1分钟' },
];

// 可自动使用的道具
const PROPS = [
  { id: 248, name: '双倍经验卡(7天)' },
  { id: 250, name: '中级幼崽卡(7天)' },
  { id: 251, name: '高级幼崽卡(7天)' },
];

const RANK_DESC = { 1: 'C', 2: 'B', 3: 'A', 4: 'S' };

// ===== 科研动物列表（窝/棚，来自科研动物表接口） =====
const houseResearchList = ref([]);
const shedResearchList = ref([]);
let researchLoading = false;

async function loadResearch() {
  if (researchLoading) return;
  researchLoading = true;
  try {
    const list = await shark.invoke('getAScientificAnimal');
    if (Array.isArray(list)) {
      const house = [];
      const shed = [];
      for (const item of list) {
        const cfg = await shark.invoke('@getXmlConfigElement', 'config_mc_animal_info', 'main', 'animals', { id: String(item.cId) });
        const houseType = cfg && cfg.attributes ? cfg.attributes.house : '';
        const data = { id: item.cId, name: item.cName || (cfg && cfg.attributes && cfg.attributes.name) || `动物${item.cId}`, level: item.cLevel, researchcost: item.researchcost, researchtime: item.researchtime };
        if (houseType === '窝' || houseType === '金钻窝') house.push(data);
        else if (houseType === '棚' || houseType === '金钻棚') shed.push(data);
      }
      houseResearchList.value = house;
      shedResearchList.value = shed;
    }
  } catch (e) { /* 插件未运行时保持空列表 */ } finally {
    researchLoading = false;
  }
}

// ===== 已拥有飞鸟列表（指定派遣下拉） =====
const ownedBirdList = ref([]);

async function loadBirds() {
  try {
    const birds = await shark.invoke('getOwnedBirdList');
    ownedBirdList.value = Array.isArray(birds) ? birds : [];
  } catch (e) {
    ownedBirdList.value = [];
  }
}

// ===== 查找动物ID =====
const animalName = ref('');
const animalId = ref('');

async function findAnimalId() {
  if (!animalName.value) { animalId.value = ''; return; }
  try {
    const result = await shark.invoke('@getXmlConfigElement', 'config_mc_animal_info', 'main', 'animals', { name: animalName.value });
    animalId.value = result ? (result.attributes && result.attributes.id) || '未找到ID' : '未找到该动物';
  } catch (e) {
    animalId.value = '查询出错';
  }
}

onMounted(() => {
  loadResearch();
  loadBirds();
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

/* ===== 分组小标题 ===== */
.fr-divider {
  margin: 14px 0 4px; padding: 4px 10px;
  font-size: 13px; font-weight: bold; color: var(--el-color-primary);
  background: var(--el-fill-color-light); border-radius: 4px;
}

/* ===== 表单行 ===== */
.fr-row {
  display: flex; flex-direction: row; align-items: center;
  min-height: 40px; border-bottom: 1px solid var(--el-border-color-lighter);
}
.fr-row-top { align-items: flex-start; padding-top: 8px; }
.fr-row-top .fr-ctrl { padding-bottom: 8px; }
.fr-label { width: 160px; flex-shrink: 0; font-size: 14px; color: var(--el-text-color-primary); }
.fr-ctrl { display: flex; align-items: center; gap: 10px; flex-wrap: wrap; }
.fr-ctrl-col { flex-direction: column; align-items: flex-start; gap: 6px; }
.fr-hint { font-size: 12px; color: var(--el-text-color-secondary); }

@media (max-width: 720px) { .fr-label { width: 110px; font-size: 13px; } }
</style>
