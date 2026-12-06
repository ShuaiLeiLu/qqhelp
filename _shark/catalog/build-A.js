// Build A.json (+A2.json) feature catalog for 4 farm shark plugins.
const fs = require('fs');
const path = require('path');
const BASE = 'C:/workspace/qqhelper/_shark';
function loadRule(rel) {
  const txt = fs.readFileSync(path.join(BASE, rel), 'utf8');
  const obj = eval('(' + txt + ')'); // json5/js object literal
  return obj['default-rule'] || {};
}
const R = {
  zz: loadRule('农场土地种植[戒]@1.6.3/shark.json5'),
  fs2: loadRule('农场助手[毛巴马]@0.7.5/shark.json5'),
  sg: loadRule('农•时光[番茄]@0.0.1/shark.json5'),
  ck: loadRule('农场仓库作物果实锁定、解锁[朝暮夕阳]@5.0/shark.json5'),
};
function k(rule, key, desc) { return { key, default: (key in rule) ? rule[key] : null, desc }; }
function f(id, name, desc, keys, canonical, merged) {
  return { id, name, desc, canonical: canonical !== false, merged: merged || [], keys: keys || [] };
}
function mod(id, name, features) { return { id, name, features }; }

// ============ 1. 农场土地种植[戒] ============
const zz = {
  plugin: '农场土地种植', author: '戒', version: '1.6.3', domain: 'farm',
  description: '全新版本。经典农地种植引擎：种植方案/指定种植（逐地范围控制）/自动购买种子/节气种子领取与购买/阶段·间隔施肥/手套收获/延迟收获/秒熟/除草浇水除虫/土地开垦升级。',
  modules: [
    mod('plant-engine', '种植引擎（自动种植）', [
      f('auto-plant', '自动种植', '插件总开关与自动种植开关，开启后按方案/指定种植规则自动播种。',
        [k(R.zz, 'enable', '插件总开关（框架），关闭则主循环退出'),
         k(R.zz, 'planting', '自动种植开关')]),
      f('plant-scheme', '种植方案', '选择种植方案（13种）：back_ids背包内除节气/高级/时光种子外种子、jgf_ids加工坊、sjms_ids美食节、ysj_ids运输机、ysj_jgf_ids运输机&&加工坊、jieqi节气、xiaotan路边小摊、xiaowu_ids订单小屋当前等级、xiaowu1/3/4/5/6_ids订单小屋1/3/4/5/6级作物。',
        [k(R.zz, 'priorityPlanting', '种植方案选择（plantTools 13 种方案 id）')]),
      f('plant-rules', '指定种植', '指定种植规则（逐地控制）：土地范围=种子，如 1-6=8|7-10=9|11-20=#3；#1背包种子 #2加工坊 #3美食节 #4运输机 #5运输机&&加工坊 #6节气 #7路边小摊 #8订单小屋当前等级 #9~#13订单小屋1/3/4/5/6级。',
        [k(R.zz, 'planting_rules', '指定种植规则文本（土地范围=种子ID或#方案，|分段）'),
         k(R.fs2, 'farm_plant', '农场助手：普通土地种植规则（土地范围=种子ID列表，按优先级播种）'),
         k(R.fs2, 'vip_plant', '农场助手：VIP土地种植规则（土地范围=种子ID列表，按优先级播种）')], true,
        ['农场助手: 种植规则 farm_plant/vip_plant（土地范围=种子ID列表按优先级播种，支持#1时光种子/#2本期节气/#3美食材料/#4加工坊/#5运输机/#6本期高级种子/#8未点亮分类键）']),
      f('auto-buy-seeds', '自动购买种子', '指定种植/方案种子不足时自动购买（消耗金币或点券），请保证余额充足。',
        [k(R.zz, 'autoBuySeeds', '自动购买种子开关'),
         k(R.fs2, 'farm_buy_seed', '农场助手：自动购买种子（日常维护区开关）')], true,
        ['农场助手: 自动购买种子 farm_buy_seed']),
      f('priority-transport-fruit', '优先运输机订单', '运输机/运输机&&加工坊方案时，订单缺少某种果子优先种植该果子。',
        [k(R.zz, 'priorityMissingFruit', '缺少果实优先种植开关')]),
      f('crop-id-search', '查找作物ID', '按作物名称查询作物ID（纯UI查询，无配置键）。', []),
    ]),
    mod('jieqi-seed', '节气种子', [
      f('get-jieqi-seed', '自动领取节气种子', '种植方案为节气时，自动领取当期节气种子。',
        [k(R.zz, 'getJieQiSeed', '自动领取节气种子开关')]),
      f('buy-jieqi-seed', '购买节气种子', '节气种子不足时自动购买（优先购买第一个种子）。',
        [k(R.zz, 'purchaseJieQi', '不足时自动购买节气种子开关'),
         k(R.zz, 'purchaseJieQiLimit', '购买数量上限 1-100')]),
      f('eradicate-prev-jieqi', '铲除上期节气', '自动铲除上期节气作物以腾地补种。',
        [k(R.zz, 'eradicate', '铲除上期节气开关')]),
    ]),
    mod('fertilize', '施肥', [
      f('fertilize-mode', '施肥模式', '按阶段施肥（每块地每生长阶段施肥一次）或按时间间隔施肥（每隔N分钟施肥一次），两者互斥。',
        [k(R.zz, 'fertilizeMode', '施肥模式 stage=按阶段 / time=按时间间隔（规则页 onMounted 默认 stage）'),
         k(R.zz, 'fertilizeInterval', '时间间隔模式：两次施肥最小间隔（分钟）1-1440（规则页 onMounted 默认 30）'),
         k(R.zz, 'fertilizeToolId', '时间间隔模式所用化肥ID'),
         k(R.fs2, 'farm_fertilize', '农场助手：按阶段施肥规则数组（格式 土地:季数:阶段=化肥id，如 1-20:1,2:5=32）')], true,
        ['农场助手: 按阶段施肥规则 farm_fertilize（土地:季数:阶段=化肥id，含普通/VIP土地两页）']),
      f('stage-fertilize', '每阶段/分季分阶段施肥', '每阶段施肥默认化肥 + 一季度/二季度 × 第一~五阶段共10个分阶段化肥配置（未配置阶段用默认）。化肥可选普通/高速/极速/飞速、有机、点券系列（id 1/2/3/7/30/31/32/33/36/37/38）。',
        [k(R.zz, 'toolId', '每阶段施肥默认化肥'),
         k(R.zz, 'toolId_0_0', '一季度一阶段施肥化肥'), k(R.zz, 'toolId_0_1', '一季度二阶段施肥化肥'),
         k(R.zz, 'toolId_0_2', '一季度三阶段施肥化肥'), k(R.zz, 'toolId_0_3', '一季度四阶段施肥化肥'),
         k(R.zz, 'toolId_0_4', '一季度五阶段施肥化肥'),
         k(R.zz, 'toolId_1_0', '二季度一阶段施肥化肥'), k(R.zz, 'toolId_1_1', '二季度二阶段施肥化肥'),
         k(R.zz, 'toolId_1_2', '二季度三阶段施肥化肥'), k(R.zz, 'toolId_1_3', '二季度四阶段施肥化肥'),
         k(R.zz, 'toolId_1_4', '二季度五阶段施肥化肥')]),
    ]),
    mod('harvest', '收获', [
      f('delay-harvest', '延迟收获', '延迟收获秒数；启用手套收获时自动停用。',
        [k(R.zz, 'delayHarvest', '延迟收获秒数 0-9999')]),
      f('glove-harvest', '手套收获', '等当前土地所有作物成熟后使用手套收获：青铜手套(148)/黄金手套(85)，可配置使用日期与"节气全熟就使用手套"。',
        [k(R.zz, 'gloveHarvest', '手套收获（148=青铜手套 85=黄金手套，最多选1）'),
         k(R.zz, 'gloveHarvestDate', '手套使用日期（周几多选）'),
         k(R.zz, 'gloveHarvestJie', '节气全熟就使用手套开关')]),
    ]),
    mod('land', '土地管理', [
      f('operate-land', '除草、浇水、除虫', '自动除草、浇水、除虫。',
        [k(R.zz, 'operateLand', '除草浇水除虫开关')]),
      f('upgrade-land', '自动升级土地', '自动升级土地（多选）：开土地/红土地/黑土地/金土地/紫晶土地/蓝晶土地/黑晶土地（对应 cgi_farm_reclaimpay / cgi_farm_upgrade 等）。',
        [k(R.zz, 'upgradeTheLand', '自动升级土地类型（cgi url 多选）')]),
    ]),
    mod('ripen', '秒熟', [
      f('instant-cooked', '节气/第二季秒熟', '当期第一天节气自动秒熟；秒熟第二季（可配秒熟日期）。',
        [k(R.zz, 'instantCooked', '当期第一天节气秒熟开关'),
         k(R.zz, 'instantCookedTwo', '秒熟第二季开关'),
         k(R.zz, 'instantCookedTwoDate', '秒熟日期（周几多选）')]),
    ]),
    mod('panel', '面板操作（panel.vue 纯UI）', [
      f('panel-land-table', '农场土地状态表', '面板显示每块土地/等级/作物/状态倒计时，单地块秒熟、铲除（确认弹窗）。', []),
      f('panel-batch-ops', '批量秒熟/铲除', '一键秒熟农场作物、一键铲除农场作物、铲除时光作物/秒熟时光作物（可选全部或第1~30块地）。', []),
    ]),
    mod('misc', '其它', [
      f('ui-options', '界面显示与激活', '显示不重要功能开关（重要提示/部分开关的可见性）与打赏激活码。',
        [k(R.zz, 'visible', '显示不重要功能'),
         k(R.zz, 'encrypted', '激活码（打赏激活，规则页 activate 校验）')]),
    ]),
  ],
  dedupNotes: '经典农地种植引擎 canonical：本插件 rule.vue（288KB，逐地控制）比农场助手详细，吸收农场助手的种植类键 farm_plant/vip_plant→指定种植、farm_buy_seed→自动购买种子、farm_fertilize→施肥模式（并入 keys，desc 标"农场助手："）。手套收获/延迟收获两插件均有但规则2示例列为农场助手独有功能，故农场助手侧保留 canonical，仅在此注明重叠（本插件 gloveHarvest 系列多"节气全熟就使用手套"与日期控制）。农场助手独有：收获前施肥 farm_preharvest_fertilize、VIP土地施肥 vip_fertilize/vip_preharvest_fertilize（本插件无收获前/VIP施肥概念，不并入）。default-rule 未声明的键 default=null（fertilizeMode/fertilizeInterval 为规则页 onMounted 运行时默认 stage/30）。',
};

// ============ 2. 农场助手[毛巴马] ============
const fs2 = {
  plugin: '农场助手', author: '毛巴马', version: '0.7.5', domain: 'farm',
  description: '综合农场助手：农场种植（每日任务/种子与果实/日常维护/收获设置/施肥规则/种植设置）、VIP花园（迷人藤）、节气系统、好友农场、小仙。种植/节气/庭院类与 农场土地种植、农•时光 去重合并。',
  modules: [
    mod('farm-daily', '每日任务', [
      f('farm-module-enable', '农场种植总开关', '农场种植模块总开关（关闭则每日任务/种子与果实/日常维护/收获/施肥/种植全部停用）。',
        [k(R.fs2, 'farm_enable', '农场种植总开关')]),
      f('judge-score', '领取每日农场评价奖励', '自动领取每日农场评价奖励。',
        [k(R.fs2, 'farm_judge_score', '领取每日农场评价奖励')]),
      f('yingyangye-task', '领取营养液任务完成奖励', '自动领取营养液任务完成奖励。',
        [k(R.fs2, 'farm_yingyangye_task', '领取营养液任务完成奖励')]),
      f('yingyangye-freebuy', '免费购买一次营养液', '每天免费购买一次营养液。',
        [k(R.fs2, 'farm_yingyangye_freebuy', '免费购买一次营养液')]),
      f('money-coupon-change', '每日金币兑换点券', '每日金币兑换点券档位（选项来自游戏配置 coupon_money_change，空=关）。',
        [k(R.fs2, 'money_coupon_change', '金币兑换点券档位值（id,money,coupon 拼接，空=关）')]),
      f('vip-buy-fertilizer', '[年黄钻|VIP] 领满普通肥料', '年黄钻/VIP 领满普通肥料（VIP兑换）。',
        [k(R.fs2, 'vip_buy_fertilizer', '领满普通肥料开关')]),
      f('coupon-buy-fertilizer', '点券购买肥料', '点券购买肥料数量（default-rule 声明，规则页未见对应控件）。',
        [k(R.fs2, 'coupon_buy_fertilizer', '点券购买肥料数量')]),
      f('misc', '其它', '规则版本标记。',
        [k(R.fs2, 'version', '规则版本号（default-rule 声明）')]),
    ]),
    mod('farm-seed', '种子与果实', [
      f('seed-lock', '锁定种子', '锁定种子（仓库不出售/不被摘），种子id多个用逗号分隔。',
        [k(R.fs2, 'seed_lock', '锁定种子 id 串（多个用,分隔）')]),
      f('fruit-lock', '锁定果实', '锁定果实，种子id多个用逗号分隔。',
        [k(R.fs2, 'fruit_lock', '锁定果实 id 串')]),
      f('fruit-sale', '售出果实', '售出果实，种子id多个用逗号分隔。',
        [k(R.fs2, 'fruit_sale', '售出果实 id 串')]),
      f('reclaim-upgrade-land', '土地扩建和升级', '土地扩建和升级（多选）：开新地/升红/升黑/升金/升紫晶/升蓝晶/升黑晶。',
        [k(R.fs2, 'reclaim_upgrade_land', '土地扩建和升级选项（99开新地/1升红/2升黑/4升金/8升紫晶/16升蓝晶/32升黑晶）')]),
    ]),
    mod('farm-maintain', '日常维护', [
      f('keep-health', '自动除虫、除草和浇水', '自动除虫、除草和浇水（与农场土地种植 operateLand 重叠，保留本侧）。',
        [k(R.fs2, 'keep_health', '自动除虫除草浇水开关')]),
      f('exp-mode', '牧草刷经验', '牧草刷经验：最后一块土地刷经验=强制铲除最后一块作物后循环种植牧草；挖地后刷经验=铲除残茬后循环种植牧草。',
        [k(R.fs2, 'farm_exp_mode', '牧草刷经验模式 off/last_land/after_scarify')]),
      f('scarify-refuse', '禁止铲地', '禁止铲地（铲地后会清除土地上的作物）。',
        [k(R.fs2, 'scarify_refuse', '禁止铲地开关')]),
      f('harvest-refuse', '禁止收获', '禁止收获（开启后手套收获和延迟收获将停用）。',
        [k(R.fs2, 'harvest_refuse', '禁止收获开关')]),
    ]),
    mod('farm-harvest', '收获设置', [
      f('glove-harvest', '节气种子使用手套收获', '启用后仅当所有节气种子成熟才使用手套收获（与延迟收获互斥）：青铜手套/黄金手套 + 使用日程（不选=每天）。',
        [k(R.fs2, 'farm_use_bronzeglove', '青铜手套收割节气种子'),
         k(R.fs2, 'farm_use_goldglove', '黄金手套收割节气种子'),
         k(R.fs2, 'glove_use_plan', '手套使用日程（周一~周日多选，不选=每天）')]),
      f('delay-harvest', '延迟收获', '延迟收获秒数（启用手套收获时自动停用）。',
        [k(R.fs2, 'harvest_delay', '延迟收获秒数')]),
    ]),
    mod('farm-fertilize', '施肥规则', [
      f('fert-stage', '按阶段施肥规则（已并入农场土地种植）', '按阶段施肥规则（土地:季数:阶段=化肥id），键已并入 农场土地种植·施肥模式。', [], false),
      f('fert-preharvest', '收获前施肥规则', '收获前施肥（土地:季数=化肥id，触发条件：剩余时间<=化肥缩时效果），农场土地种植无此机制，保留。',
        [k(R.fs2, 'farm_preharvest_fertilize', '收获前施肥规则数组')]),
      f('fert-vip', 'VIP土地施肥规则', 'VIP土地按阶段/收获前施肥规则（普通/VIP两页签），农场土地种植无VIP施肥，保留。',
        [k(R.fs2, 'vip_fertilize', 'VIP土地按阶段施肥规则数组'),
         k(R.fs2, 'vip_preharvest_fertilize', 'VIP土地收获前施肥规则数组')]),
    ]),
    mod('farm-plant', '种植设置', [
      f('plant-rules', '种植规则（已并入农场土地种植）', '种植规则（土地范围=种子按优先级，普通/VIP两页签，种子分类#1~#8），键已并入 农场土地种植·指定种植。', [], false),
    ]),
    mod('garden', 'VIP花园（迷人藤）— 并入农•时光庭院', [
      f('garden-plant', 'VIP土地种植（迷人藤）（已并入）', 'VIP土地种植迷人藤 + 精养模式（V币不足以支撑药水费用时不续种新藤）。键已并入 农•时光·VIP花园（迷人藤）。', [], false),
      f('garden-old-vine', '不老藤冲榜（已并入）', '不老藤冲榜（新手勿开）：指定土地 + 还剩几天用延时药水 + 魅力值多少不用延时药水。键已并入。', [], false),
      f('garden-tools', '药水使用（已并入）', '药水使用次数与土地/花叶/加速/冷却药水选择。键已并入。', [], false),
      f('garden-upgrade', '自动升级花园（已并入）', '自动升级花园至N级、升级后有效V币至少保留。键已并入。', [], false),
      f('garden-show', '自动展示迷人藤（已并入）', '自动展示魅力值最高的迷人藤（新手别开）。键已并入。', [], false),
      f('garden-sale', '自动出售花藤（已并入）', '自动出售花藤：保留数量、魅力值高于多少不出售。键已并入。', [], false),
      f('garden-debug', '调试（已并入）', '打印诊断日志。键已并入。', [], false),
    ]),
    mod('friend-farm', '好友农场', [
      f('friend-farm', '自动为好友除虫、除草和浇水', '扫描好友农场并除虫除草浇水：扫描范围（指定好友/可操作好友/全量好友）、指定好友QQ、扫描间隔、显示全量好友。',
        [k(R.fs2, 'friend_farm_enable', '自动为好友除虫除草浇水开关'),
         k(R.fs2, 'friend_farm_scan_modes', '扫描范围 priority指定好友/operable可操作好友/all全量好友'),
         k(R.fs2, 'friend_farm_friends', '指定好友QQ（多个用非数字分隔）'),
         k(R.fs2, 'friend_farm_interval', '扫描间隔（秒）'),
         k(R.fs2, 'friend_farm_show_all', '显示全量好友（开发者）')]),
    ]),
    mod('jieqi', '节气系统 — 并入农•时光', [
      f('jieqi-enable', '节气系统总开关（已并入）', '节气系统总开关。键已并入 农•时光·节气控分总开关。', [], false),
      f('jieqi-daily', '基础设置（已并入）', '领取每日节气种子 seed_daily、领取积分奖励 score_reward。键已并入 农•时光。', [], false),
      f('jieqi-week', '周配置（已并入）', '第1~4周配置：积分上限/特殊订单/普通订单/提交上限/防卡单时间/偷取策略。键 weekset 已并入 农•时光·节气控分。', [], false),
      f('jieqi-steal', '偷种子（已并入）', '偷节气种子：优先好友、兜底时间、偷取数量。键已并入 农•时光·偷节气种子。', [], false),
      f('jieqi-shop', '商店兑换（已并入）', '节气商店道具兑换（16种道具）与兑换时机（每周三20:00/活动结束当天20:00）。键已并入 农•时光·阳光商店兑换。', [], false),
      f('jieqi-skill', '技能升级（已并入）', '节气技能组升级（收获果实数量/铲地得种子概率/铲地得节气点数量/概率/成长速度/收获经验 6组）。键已并入 农•时光·节气技能升级。', [], false),
    ]),
    mod('xiaoxian', '小仙', [
      f('xiaoxian', '小仙供奉/俸禄/加好友', '小仙模块：供奉小仙、收取俸禄、供奉哪些小仙（小仙女/土地公/财神爷/仙皇）、添加好友策略、添加间隔、异常好友自动删除。',
        [k(R.fs2, 'xiaoxian_enable', '小仙模块开关'),
         k(R.fs2, 'xiaoxian_modules', '功能选择 1供奉小仙/2收取俸禄'),
         k(R.fs2, 'xiaoxian_dedicate', '供奉哪些小仙 1小仙女/2土地公/3财神爷/4仙皇'),
         k(R.fs2, 'xiaoxian_add_friends', '添加好友策略 0不添加/1~4按小仙类型'),
         k(R.fs2, 'xiaoxian_interval', '添加间隔时间（秒）'),
         k(R.fs2, 'xiaoxian_delete_friend', '供奉提示非互为好友时自动删除该好友')]),
    ]),
    mod('panel', '面板（panel.vue 纯UI）', [
      f('panel-farm', '农场土地状态表+查询种子', '面板显示土地/等级/种子/季数/阶段状态/施肥状态，按id或名称查询种子。', []),
      f('panel-garden', 'VIP花园数据视图', '花园基础/土地/花园/仓库/工具/商店视图，免费刷新商店与道具兑换。', []),
      f('panel-vip-land', 'VIP普通种植状态表', 'VIP土地/等级/作物/状态表。', []),
      f('panel-jieqi', '节气订单/商店/技能视图', '阳光值/节气点/向日葵积分/特殊订单/已提交统计，订单表、商店表、技能表。', []),
      f('panel-xiaoxian', '小仙状态+刷小仙', '小仙名称/等级/加成/到期时间、星级列表，手动刷小仙（指定小仙女/土地公/财神爷/仙皇）。', []),
      f('panel-developer', '开发者中心', '各模块功能开关、好友农场扫描间隔/显示全量好友、节气订单原始输入框、展开全部/收缩全部。', []),
    ]),
  ],
  dedupNotes: '规则1（种植引擎）：farm_plant/vip_plant→农场土地种植·指定种植、farm_buy_seed→自动购买种子、farm_fertilize→施肥模式（键已移入对方 keys，本侧对应 feature 标 canonical:false 且 keys 置空）。规则2（节气/时光/庭院）：jieqi_enable/seed_daily/score_reward/weekset/steal_seed/steal_way/steal_list/steal_friend/steal_fallback_hour/tool_exchange/tool_exchange_when/skill_upgrade→农•时光（键移入）；garden_* 21键→农•时光·VIP花园（迷人藤）（键移入）。独有保留 canonical：营养液（yingyangye_task/freebuy）、金币兑换点券、VIP领肥（vip_buy_fertilizer/coupon_buy_fertilizer）、种子/果实锁定与售出、reclaim_upgrade_land 土地开垦升级（与农场土地种植 upgradeTheLand 类别重叠但保留本侧）、牧草刷经验、禁止铲地/收获、手套收获与延迟收获（与农场土地种植重叠，规则2示例列为独有）、收获前施肥与VIP施肥、好友农场、小仙。',
};

// ============ 3. 农•时光[番茄] ============
const sg = {
  plugin: '农•时光', author: '番茄', version: '0.0.1', domain: 'farm',
  description: '时光农场：时光土地自动化（种植/收获/秒熟/铲除）/阶段·间隔施肥/时光庭院/节气控分/偷节气种子，各动作独立开关。',
  modules: [
    mod('time-farm', '时光农场（基础/种植）', [
      f('time-master', '时光农场总开关与扫描', '插件总开关 + 时光农场大版块总开关（时光引擎及全部扩展功能）+ 兜底扫描间隔。',
        [k(R.sg, 'enable', '插件总开关，关闭则主循环退出'),
         k(R.sg, 'enable_time', '时光农场大版块总开关（时光引擎及全部扩展功能）'),
         k(R.sg, 'time_interval', '兜底扫描间隔（分钟）：无生长期作物（或开启秒熟）时按此间隔扫描；有作物时按成熟/阶段边界唤醒')]),
      f('time-plant', '时光种植', '空地自动播种时光种子/指定种植/时光种植方案（#1时光种子 #2节气 #3时光种子&节气 #4起沿用经典农场方案）/兜底种子/自动购买时光种子/经典方案自动购买种子。',
        [k(R.sg, 'enable_time_plant', '已固化：总开关开启后空地即自动播种时光种子'),
         k(R.sg, 'time_planting_rules', '指定种植：1-6=#1|7-10=6085（#1=背包内时光种子）'),
         k(R.sg, 'time_scheme', '时光种植方案：#1时光种子 #2节气 #3时光种子&节气 #4起沿用经典农场方案'),
         k(R.sg, 'time_scheme_v2', '方案编号标记v2（旧规则缺此字段时自动迁移一次）'),
         k(R.sg, 'time_scheme_v3', '方案编号标记v3'),
         k(R.sg, 'time_scheme_v4', '方案编号标记v4（新增#3时光种子&节气，原#3起顺延一位）'),
         k(R.sg, 'time_default_seed', '兜底种子ID（0=不使用）：指定种植/方案都没匹配到时自动购入并种植'),
         k(R.sg, 'auto_buy_time_seed', '播种前按空地缺口自动从时光商店银币购买（缺多少买多少）'),
         k(R.sg, 'autoBuySeeds', '经典方案（#4~#15）种子不足时自动购买（消耗金币/点券）')]),
      f('time-jieqi-seed', '节气种子领取与购买', '自动领取当期节气种子；星钻购买节气种子（手动开启+设置数量才会买，每种上限30）。',
        [k(R.sg, 'getJieQiSeed', '自动领取当期节气种子（act=10）'),
         k(R.sg, 'purchaseJieQi', '星钻购买节气种子总开关（手动开启+设置数量才会买）'),
         k(R.sg, 'purchaseJieQiNums', '本轮4种节气种子各自购买数量（每种上限30，0=不买；保存规则后按已购数补差买齐）'),
         k(R.fs2, 'seed_daily', '农场助手：领取每日节气种子')], true,
        ['农场助手: 领取每日节气种子 seed_daily']),
      f('time-extend', '扩展功能', '自动出售水稻/自动应答NPC问答/自动领取时光农场任务奖励/时光土地自动开垦/自动升级。',
        [k(R.sg, 'auto_sell_rice', '自动出售水稻（ID6085，每天0点后卖一次仓库未锁定部分，银币结算）'),
         k(R.sg, 'auto_answer_npc', '自动应答NPC问答（每天12点后一答，答错次日换选项，周题历史跨天累计）'),
         k(R.sg, 'auto_claim_task', '自动领取时光农场任务奖励（每轮引擎动作结束后机会式查询，status==2 逐个领取，10分钟节流）'),
         k(R.sg, 'auto_reclaim_land', '时光土地自动开垦（等级/银币/能量满足条件时自动 newland）'),
         k(R.sg, 'auto_upgrade_land', '时光土地自动升级（银币/能量充足时按位图等级逐级 landup）')]),
      f('time-ripen-dig', '秒熟与铲除', '秒熟时光作物（须选有机肥才执行）+ 自动铲除已过期的节气时光作物（枯萎作物始终自动铲除以腾地补种）。',
        [k(R.sg, 'time_auto_ripen', '秒熟时光作物（开启且下项选了有机肥才会执行）'),
         k(R.sg, 'time_ripen_tool', '秒熟化肥类型（须选择有机肥，未选则不秒熟）'),
         k(R.sg, 'time_auto_dig', '自动铲除已过期的节气时光作物（枯萎作物始终自动铲除以腾地补种）')]),
    ]),
    mod('time-fertilize', '时光施肥', [
      f('time-fertilize-mode', '施肥模式（阶段/时间间隔/种子ID）', '时光施肥模式：stage按阶段/time按时间间隔/seed按种子ID（cgi_farm_time_space act=fertilize）。',
        [k(R.sg, 'time_fertilizeMode', '时光施肥模式 stage=按阶段 time=按时间间隔 seed=按种子ID'),
         k(R.sg, 'time_fertilize_seed_ids', '时光按种子ID施肥：种子ID逗号分隔，时光土地上有这些种子就按阶段规则施肥'),
         k(R.sg, 'time_fertilizeInterval', '时光间隔模式：两次施肥最小间隔（分钟）'),
         k(R.sg, 'time_fertilizeToolId', '时光间隔模式所用化肥ID')]),
      f('time-stage-fertilize', '阶段施肥矩阵', '时光阶段模式默认化肥 + time_toolId_季(0基)_阶段(0基) 10个矩阵配置。',
        [k(R.sg, 'time_toolId', '时光阶段模式默认化肥（未配置对应阶段时使用）'),
         k(R.sg, 'time_toolId_0_0', '时光第1季第1阶段施肥化肥'), k(R.sg, 'time_toolId_0_1', '时光第1季第2阶段施肥化肥'),
         k(R.sg, 'time_toolId_0_2', '时光第1季第3阶段施肥化肥'), k(R.sg, 'time_toolId_0_3', '时光第1季第4阶段施肥化肥'),
         k(R.sg, 'time_toolId_0_4', '时光第1季第5阶段施肥化肥'),
         k(R.sg, 'time_toolId_1_0', '时光第2季第1阶段施肥化肥'), k(R.sg, 'time_toolId_1_1', '时光第2季第2阶段施肥化肥'),
         k(R.sg, 'time_toolId_1_2', '时光第2季第3阶段施肥化肥'), k(R.sg, 'time_toolId_1_3', '时光第2季第4阶段施肥化肥'),
         k(R.sg, 'time_toolId_1_4', '时光第2季第5阶段施肥化肥')]),
    ]),
    mod('time-yard', '时光庭院', [
      f('yard-gongfeng', '自动供奉', '背包神作物自动供奉换珍品（酒神/食神/茶神，excrop），可包含蕙肴兰藉（额外耗6263作物12个）。',
        [k(R.sg, 'yard_auto_gongfeng', '自动供奉（背包神作物自动换珍品，excrop）'),
         k(R.sg, 'yard_auto_gongfeng_lj', '供奉包含蕙肴兰藉（额外耗6263作物12个）')]),
      f('yard-visitor-tasks', '自动访客任务', '住店/珍品/完成/稻米/闲聊/小摊/供奉等全类型访客任务自动处理；可放弃指定任务；住店任务固定房间入住。',
        [k(R.sg, 'yard_auto_visitor_tasks', '自动做访客任务（住店/珍品/完成/稻米/闲聊/小摊/供奉等全类型）'),
         k(R.sg, 'yard_abandon_tasks', '放弃指定任务关键词（逗号分隔，含"住店3日"的任务不放弃）'),
         k(R.sg, 'yard_fixed_room_check_in', '住店任务固定房间入住（NPC无固定房或被占则不安排）')]),
      f('yard-gift', '自动送礼', '自动送礼规则（关/仅住店NPC/含闲逛NPC，9点后执行13点前只送住店）；禁止NPC名单；保留珍品（送礼命中不赠送、小摊配对跳过）。',
        [k(R.sg, 'yard_gift_giving_rule', '自动送礼规则 0关/1仅住店NPC/2含闲逛NPC（9点后执行，13点前只送住店）'),
         k(R.sg, 'yard_forbidden_npcs', '禁止住店和送礼的NPC ID（逗号分隔）'),
         k(R.sg, 'yard_keep_treasures', '保留珍品（名称逗号分隔，送礼时命中名称的珍品不赠送、保留库存）')]),
      f('yard-rewards', '奖励领取', '自动领取好感度达标奖励（drawfavor）与繁荣度徽章奖励（drawsilver type=2）。',
        [k(R.sg, 'yard_auto_claim_favor', '自动领取好感度达标奖励（drawfavor）'),
         k(R.sg, 'yard_auto_claim_badge', '自动领取繁荣度徽章奖励（drawsilver type=2）')]),
      f('yard-treasure', '秘宝寻珍', '单次/十连探宝（消耗司南，先十连后单次按剩余数量自动探完）、探宝累计次数上限、自动领取探宝累计奖励（100/300/600/1000档）。',
        [k(R.sg, 'yard_treasure_single', '秘宝寻珍单次探宝（消耗司南）'),
         k(R.sg, 'yard_treasure_ten', '秘宝寻珍十连探宝（消耗司南x10）'),
         k(R.sg, 'yard_treasure_max', '探宝累计次数上限（0=不限，仅单次/十连开启时生效）'),
         k(R.sg, 'yard_auto_claim_treasure_reward', '自动领取探宝累计奖励（100/300/600/1000档）')]),
      f('yard-treasure-manage', '奇珍管理', '物华天宝自动提交奇珍（3蓝/4紫/5金/6暗金，凑满15个提交未启用部分）、自动出售富余奇珍（同ID>=15且有余量转银子）、自动奇珍兑换（5星奇珍富余凑配方换秘宝道具，每日每奇珍限10次）。',
        [k(R.sg, 'yard_submit_treasures', '物华天宝自动提交的奇珍质量（3蓝/4紫/5金/6暗金，凑满15个提交未启用部分）'),
         k(R.sg, 'yard_auto_sell_treasure', '自动出售富余奇珍（同ID>=15个且有余量部分转银子）'),
         k(R.sg, 'yard_auto_exchange_treasure', '自动奇珍兑换（5星奇珍富余凑配方换秘宝道具，每日每奇珍限10次）')]),
      f('yard-vip-garden', 'VIP花园（迷人藤）·农场助手并入', '农场助手 VIP花园：迷人藤种植/精养模式、不老藤冲榜、药水使用、自动升级花园、自动展示、自动出售花藤、调试。庭院花园类，并入本插件时光庭院版块。',
        [k(R.fs2, 'garden_enable', '农场助手：VIP花园启用'),
         k(R.fs2, 'garden_lands', '农场助手：VIP土地种植（迷人藤）土地1-10'),
         k(R.fs2, 'garden_auto_calculate', '农场助手：精养模式（V币不足以支撑药水费用时不续种新藤）'),
         k(R.fs2, 'garden_old_lands', '农场助手：不老藤冲榜土地'),
         k(R.fs2, 'garden_left_day_use_time_tool', '农场助手：还剩几天就要用延时药水'),
         k(R.fs2, 'garden_use_time_tool_until_ml', '农场助手：魅力值多少才不用延时药水'),
         k(R.fs2, 'garden_max_count', '农场助手：药水使用次数（0=不限制）'),
         k(R.fs2, 'garden_use_land_tool', '农场助手：使用土地药水'),
         k(R.fs2, 'garden_land_tool_id', '农场助手：土地药水道具（-1随机颜色/-2顺序使用/具体itemid）'),
         k(R.fs2, 'garden_use_speed_tool', '农场助手：使用加速药水'),
         k(R.fs2, 'garden_use_cd_tool', '农场助手：使用冷却药水（达60次且冷却超收获时间时保证只用一次）'),
         k(R.fs2, 'garden_use_leaf_tool', '农场助手：使用花叶药水'),
         k(R.fs2, 'garden_leaf_tool_id', '农场助手：花叶药水道具（-2顺序使用/具体itemid）'),
         k(R.fs2, 'garden_auto_upgrade', '农场助手：自动升级花园'),
         k(R.fs2, 'garden_upgrade_level_max', '农场助手：花园升级至N级'),
         k(R.fs2, 'garden_save_vcoin_amount', '农场助手：升级后有效V币至少保留（有效V币=持有+土地可收获+仓库可卖出）'),
         k(R.fs2, 'garden_auto_show', '农场助手：自动展示魅力值最高的迷人藤（新手别开）'),
         k(R.fs2, 'garden_auto_sale', '农场助手：自动出售花藤'),
         k(R.fs2, 'garden_save_amount', '农场助手：出售花藤保留数量'),
         k(R.fs2, 'garden_sale_max_ml', '农场助手：魅力值高于多少不出售'),
         k(R.fs2, 'garden_debug', '农场助手：打印诊断日志')], false),
    ]),
    mod('time-jieqi-score', '节气控分', [
      f('jq-score', '节气控分总开关', '按周目标自动提交/放弃节气订单，控制阳光值进度。',
        [k(R.sg, 'jq_score_enable', '节气控分总开关'),
         k(R.fs2, 'jieqi_enable', '农场助手：节气系统总开关')], true,
        ['农场助手: 节气系统总开关 jieqi_enable']),
      f('jq-plan', '提交方案选择', '提交方案 a=方案A(自定义手动配置) b=方案B(每日20种子,分周配置) c=方案C(每日领14+偷10,分周配置)。',
        [k(R.sg, 'jq_plan', '提交方案 a/b/c')]),
      f('jq-plan-a', '方案A自定义配置', '方案A（自定义手动配置）：每天提交总订单上限/特殊订单处理/普通订单溢值/四周目标分数/分界值。',
        [k(R.sg, 'jq_task_limit', '每天提交总订单上限（0=不处理节气订单）'),
         k(R.sg, 'jq_special', '特殊订单处理 0不处理/1金币/2点券/3节气点/4金币+点券/5金币+节气点/6点券+节气点/7全部'),
         k(R.sg, 'jq_exceed', '普通订单溢值最大值(0-9)：需求数-积分*10 超过该值就放弃'),
         k(R.sg, 'jq_week_scores', '第一~四周提交分数目标（0=该周不提交）'),
         k(R.sg, 'jq_threshold', '分界值：订单需求数大于该值且库存不足时放弃，避免卡单')]),
      f('jq-plan-b', '方案B独立配置', '方案B（每日20种子）独立配置副本：提交上限/特殊订单/溢值/阈值/分周目标分/分周特殊订单/分周普通订单/分周订单上限/分周放弃时间。',
        [k(R.sg, 'jq_plan_b', '方案B独立配置对象')]),
      f('jq-plan-c', '方案C独立配置', '方案C（每日领取14+偷10，后两周冲量）独立配置副本，字段同方案B。',
        [k(R.sg, 'jq_plan_c', '方案C独立配置对象')]),
      f('jq-weekset', '分周订单配置·农场助手并入', '农场助手节气周配置 weekset：第1~4周各自的积分上限/特殊订单提交条件/普通订单提交条件/订单提交数量上限/防卡单时间/偷取策略（steal_way/steal_list）。',
        [k(R.fs2, 'weekset', '农场助手：第1~4周节气订单与偷取周配置对象')], false),
      f('jq-reward', '积分奖励领取', '积分奖励领取时间门控（可领即领/周三任意/周三20点起/不领取），200/600/1000/1500/2500/5000/8000分档位奖励。',
        [k(R.sg, 'jq_reward_time', '积分奖励领取 10/10可领即领 3/0周三任意 3/20周三20点起 8/0不领取'),
         k(R.fs2, 'score_reward', '农场助手：领取积分奖励')], true,
        ['农场助手: 领取积分奖励 score_reward']),
      f('jq-exchange', '阳光商店兑换', '阳光商店兑换优先级（1-16项，前面的换到上限才换下一项，每项每日9次）与兑换时间门控。',
        [k(R.sg, 'jq_exchange', '阳光商店兑换优先级（1-16，前面的换到上限才换下一项，每项每日9次）'),
         k(R.sg, 'jq_exchange_time', '兑换时间门控 10/0可兑即兑 3/0周三任意 3/20周三20点起 8/0不兑换'),
         k(R.fs2, 'tool_exchange', '农场助手：商店道具兑换（16种道具多选）'),
         k(R.fs2, 'tool_exchange_when', '农场助手：兑换时机 1每周三20:00/2活动结束当天20:00')], true,
        ['农场助手: 商店道具兑换 tool_exchange/tool_exchange_when']),
      f('jq-skill', '节气技能升级', '节气技能升级（消耗节气点，每30分钟检查一轮）：技能id组多选 + 技能等级上限（类型间用;分隔，缺省30）。',
        [k(R.sg, 'keji_ids', '节气技能升级的id组（多选，每项为该类型的技能id逗号串）'),
         k(R.sg, 'keji_lv', '技能等级上限，类型间用;分隔（3;5;10=第一类升到3级第二类5级…），缺省30'),
         k(R.fs2, 'skill_upgrade', '农场助手：升级技能组 1收获果实数量/2铲地得种子概率/3铲地得节气点数量/4铲地得节气点概率/5成长速度/6收获经验')], true,
        ['农场助手: 技能升级 skill_upgrade']),
    ]),
    mod('time-steal', '偷节气种子', [
      f('jq-steal-enable', '偷节气种子开关', '自动偷取好友农场成熟的节气种子（每15分钟左右扫描一轮，监视到点即时偷；23点停偷优先保障订单）。',
        [k(R.sg, 'jq_steal_enable', '偷节气种子总开关（自动偷取好友农场成熟的节气种子）'),
         k(R.fs2, 'steal_seed', '农场助手：偷节气种子')], true,
        ['农场助手: 偷节气种子 steal_seed']),
      f('jq-steal-plans', '分周偷取计划', '第1~4周每日偷取计划（周几=数量1~4，|分段，按周四→周三循环；留空=默认逻辑计数最多的种子偷4其余2）；农场助手 steal_list/steal_way 并入。',
        [k(R.sg, 'jq_steal_plans', '第1~4周每日偷取计划：周几=数量1,数量2,数量3,数量4（|分段，按周四→周三循环；留空=默认逻辑计数最多的种子偷4其余2，未配置的天不偷）'),
         k(R.fs2, 'steal_list', '农场助手：偷取数量 {seed1~seed4}'),
         k(R.fs2, 'steal_way', '农场助手：偷取策略 1均衡(本周4其他各2)/2本周优先(本周7其他各1)/3激进(仅本周10)/4自定义')], true,
        ['农场助手: 偷种子数量与策略 steal_list/steal_way']),
      f('jq-steal-targets', '偷取对象与时间', '指定好友uin（随时偷，优先）；非指定好友每天几点后开始偷（0=任意时间，清空=不偷其他好友）。',
        [k(R.sg, 'jq_steal_friends', '指定好友uin（英文逗号分隔，随时偷；留空=不指定）'),
         k(R.sg, 'jq_steal_other_hour', '非指定好友每天几点后开始偷（0=任意时间，清空=不偷其他好友）'),
         k(R.fs2, 'steal_friend', '农场助手：优先好友QQ（多个用非数字分隔）'),
         k(R.fs2, 'steal_fallback_hour', '农场助手：兜底时间（18~22点起不限品种）')], true,
        ['农场助手: 优先好友 steal_friend / 兜底时间 steal_fallback_hour']),
    ]),
    mod('panel', '面板（panel.vue 纯UI）', [
      f('panel-time-lands', '地块管理', '时光地块表（土地/等级/作物/状态倒计时），刷新数据、一键秒熟/一键收获/一键铲除、单地块秒熟/铲除。', []),
      f('panel-yard-state', '庭院状态总览', '繁荣度/银子/司南/探宝累计/小摊统计，NPC（住店/闲逛）、今日任务、路边小摊、珍品库存表，手动刷新。', []),
      f('panel-jieqi-run', '节气控分立即执行', '积分/节气点/阳光值/今日提交/特殊单/作物统计，方案分周配置展示，订单表与阳光商店已换次数，立即执行按钮。', []),
      f('panel-steal-run', '偷种子立即执行', '已偷/剩余配额/扫描好友/监视作物统计，今日计划与执行日志，立即执行按钮。', []),
      f('panel-logs', '运行日志', '时光引擎执行记录日志框。', []),
    ]),
  ],
  dedupNotes: '节气/时光/庭院 canonical：本插件为 canonical，吸收农场助手 jieqi_*（jieqi_enable/seed_daily/score_reward）、weekset、steal_seed/steal_way/steal_list/steal_friend/steal_fallback_hour、tool_exchange/tool_exchange_when、skill_upgrade（键移入本插件对应 feature 的 keys，desc 标"农场助手："），以及 garden_* 21键→yard-vip-garden（VIP花园·迷人藤，庭院花园类）。农场助手独有（不并入本插件）：手套glove、营养液yingyangye、好友农场friend_farm、VIP兑换（vip_buy_fertilizer/coupon_buy_fertilizer）、reclaim_upgrade_land、果实/种子锁定、收获延迟、小仙等（见农场助手 dedupNotes）。time_scheme_v2/v3/v4 为方案编号迁移标记；enable_time_plant/time_auto_dig 仅 default-rule 声明、规则页无控件。',
};

// ============ 4. 农场仓库作物果实锁定、解锁[朝暮夕阳] ============
const ck = {
  plugin: '农场仓库作物果实锁定、解锁', author: '朝暮夕阳', version: '5.0', domain: 'farm',
  description: '农场仓库作物果实锁定、解锁。此插件正处于测试中，介意者请勿使用。',
  modules: [
    mod('warehouse-lock', '仓库作物果实锁定/解锁', [
      f('lock-jieqi-current', '本期节气作物果实锁定/解锁', '本期节气作物果实：不操作/锁定/解锁。',
        [k(R.ck, 'isLock2', '本期节气作物果实 0不操作/1锁定/2解锁')]),
      f('lock-jieqi-prev', '往期节气作物果实解锁', '往期节气作物果实：不操作/解锁。',
        [k(R.ck, 'isLock3', '往期节气作物果实 0不操作/2解锁')]),
      f('lock-food-festival', '舌尖上的美食活动作物果实锁定/解锁', '舌尖上的美食活动作物果实：不操作/锁定/解锁。',
        [k(R.ck, 'isLock1', '舌尖上的美食活动作物果实 0不操作/1锁定/2解锁')]),
      f('lock-transport', '运输机订单作物果实锁定/解锁', '农场运输机订单作物果实：不操作/锁定/解锁。',
        [k(R.ck, 'isLock4', '农场运输机订单作物果实 0不操作/1锁定/2解锁')]),
      f('lock-xiaotan', '小摊作物果实锁定/解锁', '农场小摊作物果实：不操作/锁定/解锁。',
        [k(R.ck, 'isLock5', '农场小摊作物果实 0不操作/1锁定/2解锁')]),
      f('lock-jiafang', '加工坊作物果实锁定/解锁', '农场加工坊作物果实：不操作/锁定/解锁。',
        [k(R.ck, 'isLock6', '农场加工坊作物果实 0不操作/1锁定/2解锁')]),
      f('lock-xiaowu', '订单小屋作物果实和成鱼锁定/解锁', '农场订单小屋作物果实和成鱼：不操作/锁定/解锁。',
        [k(R.ck, 'isLock8', '农场订单小屋作物果实和成鱼 0不操作/1锁定/2解锁')]),
      f('lock-grass', '牧草锁定/解锁', '农场牧草：不操作/锁定/解锁。',
        [k(R.ck, 'isLock9', '农场牧草 0不操作/1锁定/2解锁')]),
      f('lock-other', '特殊情况以外的作物果实和成鱼解锁', '特殊情况（节气/美食/运输机/小摊/加工坊/订单小屋含成鱼/牧草）以外：不操作/解锁全部/只解锁作物果实/只解锁成鱼。',
        [k(R.ck, 'isLock7', '特殊情况以外 0不操作/2解锁作物果实和成鱼/3只解锁作物果实/4只解锁成鱼')]),
    ]),
  ],
  dedupNotes: 'default-rule 为空 {}：9 个 isLock 键（isLock1~isLock9）仅由 rule.vue 使用，default 记 null。与农场助手 seed_lock/fruit_lock 部分相关（助手按种子id锁定，本插件按活动/系统类别整体锁定/解锁），粒度不同不合并。',
};

// ============ validate & write ============
function collectKeys(pl) {
  const s = new Set();
  for (const m of pl.modules) for (const ft of m.features) for (const kk of ft.keys) s.add(kk.key);
  return s;
}
function report(pl) {
  let nf = 0, nk = 0;
  for (const m of pl.modules) { nf += m.features.length; for (const ft of m.features) nk += ft.keys.length; }
  return { modules: pl.modules.length, features: nf, keys: nk };
}
const plugins = [zz, fs2, sg, ck];
// validation: every default-rule key of each plugin must be in its catalog or moved to another plugin's catalog
const allKeys = new Set();
for (const pl of plugins) for (const x of collectKeys(pl)) allKeys.add(x);
const checks = [
  ['zz', zz, R.zz],
  ['fs2', fs2, R.fs2],
  ['sg', sg, R.sg],
  ['ck', ck, R.ck],
];
for (const [name, pl, rule] of checks) {
  const got = collectKeys(pl);
  const missing = Object.keys(rule).filter(x => !got.has(x) && !allKeys.has(x));
  const moved = Object.keys(rule).filter(x => !got.has(x) && allKeys.has(x));
  if (missing.length) console.log('MISSING', name, missing.join(','));
  else console.log('OK', name, 'keys=' + got.size, 'moved-out=' + moved.length);
}
for (const pl of plugins) console.log(pl.plugin, JSON.stringify(report(pl)));

const outDir = path.join(BASE, 'catalog');
fs.mkdirSync(outDir, { recursive: true });
fs.writeFileSync(path.join(outDir, 'A.json'), JSON.stringify({ plugins }));
console.log('written A.json', fs.statSync(path.join(outDir, 'A.json')).size, 'bytes');