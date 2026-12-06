/**
 * 1:1 完整复刻 QQHelper_1547.exe 原版设置结构（来自 _unpacked/rsrc.bin 二进制 DFM 解析）：
 *   - TNCOptionForm（农场设置）：11 个一级页签 + 基本设置下 7 个二级页签 + 250+ 项设置
 *   - TMCOptionForm（牧场设置）：7 个一级页签 + 90+ 项设置
 *   - 一键设置预设（默认 / 秒偷 / 安全）
 */

export type FieldKind =
  | 'switch'
  | 'switch_num'
  | 'switch_range'
  | 'switch_select'
  | 'switch_text'
  | 'select'
  | 'number'
  | 'text'
  | 'chips';

export interface SettingField {
  kind: FieldKind;
  key: string;
  label: string;
  desc?: string;
  numKey?: string;
  numKey2?: string;
  selectKey?: string;
  textKey?: string;
  prefix?: string;
  unit?: string;
  unit2?: string;
  min?: number;
  max?: number;
  step?: number;
  options?: Array<{ value: string; label: string }>;
  chipItems?: string[];
  accentGreen?: boolean;
}

export interface SettingGroup {
  id: string;
  title: string;
  fields: SettingField[];
}

export interface SettingSubTab {
  id: string;
  label: string;
  groups: SettingGroup[];
}

export interface SettingTab {
  id: string;
  label: string;
  subTabs?: SettingSubTab[];
  groups?: SettingGroup[];
}

const opt = (arr: string[]) => arr.map((v) => ({ value: v, label: v }));

export const FAMILY_XIANBI_ITEMS = [
  '黑魔晶', '科技点', '星星石', '朱雀1阶', '速度种子', '深海蓝晶石', '深海绿晶石', '深海黄晶石',
  '青龙1阶', '白虎1阶', '玄武1阶', '精良战士戒指', '精良战士饰品', '精良狂战斧', '精良狂战盔甲',
  '精良狂战戒指', '精良战士盔甲', '精良战士长剑', '史诗战士戒指', '史诗狂战刃甲', '高级暴击碎片',
  '高级格挡碎片', '史诗战士饰品', '史诗狂战斧', '史诗狂战戒指', '史诗狂战饰品', '高级闪避碎片',
  '高级吸血碎片', '特级暴击碎片', '特级闪避碎片', '史诗战士护甲', '特级吸血碎片', '特级强力碎片',
  '特级格挡碎片', '高级强力碎片', '精良狂战饰品', '史诗战士长剑', '炫彩魔瓶', '三色精华',
  '特级体力种子', '特级经验种子', '天命种子', '普通忘尘丹', '高级忘尘丹', '特级忘尘丹',
];

export const QT_EXCHANGE_ITEMS = [
  '初级零件', '中级零件', '高级零件', '超级零件', '抵御碎片', '加速碎片', '探索碎片', '节能碎片',
  '白色营养液', '黄色营养液', '红色营养液', '红晶石', '蓝晶石', '绿晶石', '黄晶石', '掠夺碎片',
  '三色精华', '七彩精华', '改装晶块',
];

export const MP_EXCHANGE_ITEMS = [
  '暴击碎片', '闪避碎片', '吸血碎片', '防御碎片', '高级暴击碎片', '高级闪避碎片', '高级吸血碎片',
  '高级防御碎片', '白色营养液', '黄色营养液', '红色营养液', '中级体力果', '高级体力果', '中级经验果',
  '高级经验果', '中级洗练果', '七彩精华', '三色精华', '星星石', '普通忘尘丹', '高级忘尘丹',
  '特级忘尘丹', '精良战士护甲', '精良战士长剑', '精良战士戒指', '精良战士饰品',
];

const PLANT_STRATEGIES = opt([
  '背包内最赚钱种子', '列表打钩种子', '订单缺少果实种子', '加工坊秘方果实',
  '最赚点券', '最赚金币', '最高经验', '点亮图鉴', '急速点亮(收获一季挖掉)', '点亮3星图鉴', '节气种子',
]);

const PLANT_FALLBACKS = opt([
  '订单缺少果实种子', '加工坊秘方果实', '最赚点券', '最赚金币', '最高经验',
]);

const SYSTEM_GROUP: SettingGroup = {
  id: 'sys',
  title: '防封 / 休息 / 定时控制（System）',
  fields: [
    {
      kind: 'switch_num',
      key: 'scanFriendRest',
      numKey: 'scanFriendEvery',
      label: '翻阅好友定时休息',
      desc: '每翻阅指定数量好友后自动停顿休息，防止请求过快',
      prefix: '每翻阅',
      unit: '人',
      min: 5,
      max: 500,
      accentGreen: true,
    },
    {
      kind: 'switch_range',
      key: 'scanFriendRest',
      numKey: 'scanFriendRestLow',
      numKey2: 'scanFriendRestHigh',
      label: '翻阅休息随机时长',
      unit: '秒',
      min: 1,
      max: 600,
    },
    {
      kind: 'switch_range',
      key: 'scanFriendRest',
      numKey: 'scanFriendDelayLow',
      numKey2: 'scanFriendDelayHigh',
      label: '扫描好友间隔延时',
      unit: '毫秒',
      min: 50,
      max: 10000,
    },
    {
      kind: 'switch_num',
      key: 'checkServerTime',
      numKey: 'checkServerTimeMinutes',
      label: '自动校对服务器时间',
      prefix: '间隔',
      unit: '分钟',
      min: 10,
      max: 1440,
      accentGreen: true,
    },
    {
      kind: 'switch_range',
      key: 'restDelay',
      numKey: 'workMinutes',
      numKey2: 'restDelayMinutes',
      label: '循环工作与自动休息（工作 / 休息）',
      desc: '每连续工作左值分钟后，自动休息右值分钟',
      unit: '分钟',
      min: 5,
      max: 1440,
      accentGreen: true,
    },
    {
      kind: 'switch_num',
      key: 'workUntil',
      numKey: 'workUntilMinutes',
      label: '累计工作定时停止',
      prefix: '工作',
      unit: '分钟后执行动作',
      min: 10,
      max: 10000,
    },
    {
      kind: 'select',
      key: 'workUntilAction',
      label: '定时到达动作',
      options: opt(['退出程序', '关闭电脑']),
    },
    { kind: 'switch', key: 'onlyOneTime', label: '定时停止仅本次有效' },
    { kind: 'switch', key: 'closeIsMin', label: '关闭时最小化' },
  ],
};

/** 1:1 农场设置（不含 2.0 系统；许愿树/蜂巢/订单/加工坊/精华/小摊/魔法池/深海探险统一归入 FARM_20_SETTINGS_TABS） */
export const FARM_SETTINGS_TABS: SettingTab[] = [
  {
    id: 'Base',
    label: '基本设置',
    subTabs: [
      {
        id: 'MyFarmPage',
        label: '我的农场',
        groups: [
          {
            id: 'GroupBox_Farm',
            title: '普通农地',
            fields: [
              {
                kind: 'switch_num',
                key: 'refreshMyFarm',
                numKey: 'refreshMyFarmMinutes',
                label: '定时刷新我的农场（防掉线）',
                prefix: '每',
                unit: '分钟',
                min: 15,
                max: 120,
                accentGreen: true,
              },
              { kind: 'switch', key: 'myHelp', label: '自动除草、除虫、浇水', accentGreen: true },
              {
                kind: 'select',
                key: 'fertilizeRule',
                label: '施肥规则',
                options: [
                  { value: 'none', label: '不施肥' },
                  { value: 'beforeHarvest', label: '收获前施肥' },
                  { value: 'everyStage', label: '每阶段施肥' },
                  { value: 'normal', label: '普通化肥' },
                  { value: 'high', label: '高级化肥' },
                  { value: 'speed', label: '高速化肥' },
                  { value: 'super', label: '飞速化肥' },
                ],
              },
              {
                kind: 'switch_select',
                key: 'fertilizeFirst',
                selectKey: 'firstToolPriority',
                label: '优先施肥（指定化肥种类）',
                options: opt(['普通化肥', '高速化肥', '极速化肥', '有机化肥', '飞速化肥']),
              },
              {
                kind: 'select',
                key: 'fishFoodRule',
                label: '鱼食规则',
                options: [
                  { value: 'none', label: '不喂食' },
                  { value: 'beforeHarvest', label: '收获前喂食' },
                  { value: 'everyStage', label: '每阶段喂食' },
                  { value: 'normal', label: '普通鱼食' },
                  { value: 'high', label: '高级鱼食' },
                ],
              },
              { kind: 'switch', key: 'useDqTool', label: '使用点券肥' },
              { kind: 'switch', key: 'useDqFish', label: '使用点券鱼食' },
              { kind: 'switch', key: 'autoFreshExpOnly', label: '挖地后刷经验（刷完按设置播种）', accentGreen: true },
              { kind: 'switch', key: 'autoFreshExp', label: '每天自动刷经验（最后一块地只种牧草）', accentGreen: true },
              {
                kind: 'switch_num',
                key: 'noHarvest',
                numKey: 'noHarvestMinutes',
                label: '延迟收获（适合小号）',
                prefix: '延迟',
                unit: '分钟',
                min: 1,
                max: 2880,
              },
              { kind: 'switch', key: 'openLand', label: '自动扩地（普通土地）', accentGreen: true },
              {
                kind: 'number',
                key: 'autoUpgradeLevel',
                label: '土地自动升级目标等级上限（0 表示不限）',
                unit: '级',
                min: 0,
                max: 99,
              },
              { kind: 'switch', key: 'openRedLand', label: '自动升红土地' },
              { kind: 'switch', key: 'openBlackLand', label: '自动升黑土地' },
              { kind: 'switch', key: 'openGlodLand', label: '自动升金土地' },
              { kind: 'switch', key: 'openPurpleLand', label: '自动升紫晶地' },
              { kind: 'switch', key: 'openBlueLand', label: '自动升蓝晶地' },
              { kind: 'switch', key: 'openBlackGoldLand', label: '自动升黑晶地' },
              { kind: 'switch', key: 'openViPLand', label: '自动升 VIP 土地' },
            ],
          },
          {
            id: 'GroupBox_Other',
            title: '杂项',
            fields: [
              {
                kind: 'switch_num',
                key: 'autoBuy25Tool',
                numKey: 'autoBuy25ToolLow',
                label: '【高速肥】不足时用点券买【高速肥礼包】',
                prefix: '少于',
                unit: '个',
                min: 0,
                max: 99999,
              },
              {
                kind: 'switch_num',
                key: 'autoBuy25FishTool',
                numKey: 'autoBuy25FishToolLow',
                label: '【高级鱼食】不足时用点券买【高级鱼食礼包】',
                prefix: '少于',
                unit: '个',
                min: 0,
                max: 99999,
              },
              { kind: 'switch', key: 'autoYearTool', label: '【年黄钻|VIP】领满【普通肥】', accentGreen: true },
              { kind: 'switch', key: 'closeLoginSign', label: '关闭自动签到' },
              {
                kind: 'switch_num',
                key: 'autoExchangeDq',
                numKey: 'autoExchangeDqLow',
                label: '点券不足时自动兑换',
                prefix: '点券＜',
                unit: '千万',
                min: 0,
                max: 9999,
              },
              {
                kind: 'select',
                key: 'autoExchangeDqTarget',
                label: '点券不足兑换目标',
                options: opt(['点券', '金币转点券', '金钻转点券']),
              },
              { kind: 'switch', key: 'noFullBag', label: '不开福袋' },
              { kind: 'switch', key: 'beikeExchangeYouji', label: '贝壳自动兑换有机肥', accentGreen: true },
            ],
          },
          {
            id: 'GroupBox_TimeFarm',
            title: '时光农地',
            fields: [
              { kind: 'switch', key: 'openTimeLand', label: '自动扩地（时光农地）' },
              { kind: 'switch', key: 'autoFreshTimeExpOnly', label: '挖地后刷经验（刷完按设置播种）' },
              { kind: 'switch', key: 'open1Land', label: '自动升 1 级土地' },
              { kind: 'switch', key: 'open2Land', label: '自动升 2 级土地' },
              { kind: 'switch', key: 'open3Land', label: '自动升 3 级土地' },
              { kind: 'switch', key: 'open4Land', label: '自动升 4 级土地' },
              { kind: 'switch', key: 'timeAutoTool', label: '节气种子最后阶段施肥' },
            ],
          },
        ],
      },
      {
        id: 'FriendFarmPage',
        label: '好友农场',
        groups: [
          {
            id: 'friend_farm_main',
            title: '好友互动与偷取策略',
            fields: [
              { kind: 'switch', key: 'friendHelp', label: '自动除草、除虫、浇水', accentGreen: true },
              {
                kind: 'switch_num',
                key: 'helpScan',
                numKey: 'helpScanMinutes',
                label: '刷新可偷 / 可帮忙小手列表',
                prefix: '每',
                unit: '分钟',
                min: 10,
                max: 999,
                step: 5,
                accentGreen: true,
              },
              {
                kind: 'switch_range',
                key: 'scroungeDelay',
                numKey: 'scroungeDelayLow',
                numKey2: 'scroungeDelayHigh',
                label: '偷取随机延时区间',
                unit: '毫秒',
                min: 0,
                max: 10000,
                accentGreen: true,
              },
              {
                kind: 'switch_num',
                key: 'lowLevel',
                numKey: 'lowLevelValue',
                label: '不偷取低等级好友',
                prefix: '低于',
                unit: '级',
                min: 0,
                max: 999,
              },
              {
                kind: 'switch_num',
                key: 'noStealByValue',
                numKey: 'noStealByValueMin',
                label: '按作物价值阈值偷取（有狗也偷）',
                prefix: '高于',
                unit: '金币',
                min: 0,
                max: 9999999,
              },
              { kind: 'switch', key: 'isDog', label: '有狗粮不偷' },
              { kind: 'switch', key: 'noScrounge', label: '不偷取果实' },
              { kind: 'switch', key: 'noFish', label: '不偷取鱼' },
              { kind: 'switch', key: 'onlyDqFish', label: '只偷点券鱼' },
              { kind: 'switch', key: 'noRedLand', label: '不偷红土地' },
              { kind: 'switch', key: 'alwaysGrass', label: '必须偷牧草' },
              { kind: 'switch', key: 'always20', label: '必须偷 2.0 运输机和加工坊果实' },
              { kind: 'switch', key: 'alwaysDq', label: '必须偷点券作物' },
              { kind: 'switch', key: 'autoBad', label: '自动放杂草', accentGreen: true },
              { kind: 'switch', key: 'noWish', label: '不帮祝福' },
              { kind: 'switch', key: 'shangGong', label: '给仙皇小仙等上供' },
              { kind: 'switch', key: 'onlyXianHuang', label: '仅上供仙皇' },
              { kind: 'switch', key: 'onlyTuDiGong', label: '仅上供土地公' },
            ],
          },
        ],
      },
      {
        id: 'GroupBox_Family',
        label: '家族',
        groups: [
          {
            id: 'family_base',
            title: '家族日常与管理',
            fields: [
              {
                kind: 'switch_select',
                key: 'jzExchange',
                selectKey: 'jzExchangeItem',
                label: '自动用贡献兑换',
                options: opt(['红色营养液', '黄色营养液', '白色营养液', '红色&白色营养液', '黄色&白色营养液']),
              },
              { kind: 'switch', key: 'autoFamilySignJs', label: '自动签到', accentGreen: true },
              { kind: 'switch', key: 'autoJoinFamily', label: '自动申请加入家族' },
              { kind: 'switch', key: 'autoAcceptFamily', label: '族长/长老：自动审核农场 50 级以上家族申请' },
              { kind: 'switch', key: 'autoOutFamily', label: '族长/长老：自动踢出连续三天 0 贡献成员' },
            ],
          },
          {
            id: 'family_shop',
            title: '自动用仙币兑换（45 项可选）',
            fields: [
              { kind: 'chips', key: 'familyXianBiExchange', label: '勾选需要自动兑换的仙币道具', chipItems: FAMILY_XIANBI_ITEMS },
            ],
          },
        ],
      },
      {
        id: 'Friends_Pages',
        label: '好友增删',
        groups: [
          {
            id: 'friends_mgr',
            title: '好友清理与通过申请',
            fields: [
              {
                kind: 'select',
                key: 'autoDelFriendsActive',
                label: '自动删除不活跃好友',
                options: opt([
                  '不删除任何好友',
                  '删除12个月没收种菜好友',
                  '删除6个月没收种菜好友',
                  '删除3个月没收种菜好友',
                  '删除1个月没收种菜好友',
                ]),
              },
              { kind: 'switch', key: 'autoAcceptFriends', label: '自动通过加好友请求', accentGreen: true },
            ],
          },
        ],
      },
      {
        id: 'HandBook_Pages',
        label: '节气系统',
        groups: [
          {
            id: 'hb_main',
            title: '节气订单、商店与祝福',
            fields: [
              {
                kind: 'select',
                key: 'hbOrderKeep',
                label: '保留订单类型',
                options: opt(['点券和节气订单', '点券和金币订单', '金币和节气订单', '金币订单', '点券订单', '节气订单', '所有订单']),
              },
              { kind: 'switch', key: 'autoHbOrderCommit', label: '自动提交特殊订单', accentGreen: true },
              { kind: 'switch', key: 'hbSpOrderMust', label: '必交符合条件特殊订单' },
              { kind: 'switch', key: 'autoHbCommitLastDay', label: '当期最后一天自动提交所有订单', accentGreen: true },
              { kind: 'switch', key: 'hbOrderExcept', label: '特殊订单未完也提交普通单' },
              { kind: 'switch', key: 'hbOnlyWeekSeed', label: '只偷【周种子】', accentGreen: true },
              { kind: 'switch', key: 'hbNoScroungeSeed', label: '不偷取节气种子' },
              {
                kind: 'switch_num',
                key: 'hbOrderLastOne',
                numKey: 'hbOrderLastOneMax',
                label: '提交普通订单果实数量个位数限制',
                prefix: '个位数≤',
                unit: '个',
                min: 0,
                max: 9,
              },
              {
                kind: 'switch_num',
                key: 'hbOrderSunRadio',
                numKey: 'hbOrderSunRadioMin',
                label: '提交普通订单阳光系数限制',
                prefix: '系数≥',
                unit: '',
                min: 9,
                max: 14,
              },
              {
                kind: 'switch_num',
                key: 'hbWeekScoreLimit',
                numKey: 'hbWeekScoreLimitMax',
                label: '本周积分上限禁止提交所有订单',
                prefix: '积分≥',
                unit: '分',
                min: 100,
                max: 99999,
              },
              { kind: 'switch', key: 'hbFirstWeekScoreLimit', label: '第一周积分≥2500 禁止提交所有订单' },
              {
                kind: 'switch_num',
                key: 'hbTodayOrderLimit',
                numKey: 'hbTodayOrderLimitMax',
                label: '今日提交订单上限（含特殊）',
                prefix: '达到',
                unit: '单后停止',
                min: 1,
                max: 999,
              },
              {
                kind: 'switch_select',
                key: 'hbAutoShopBuy',
                selectKey: 'hbAutoShopBuyItem',
                label: '阳光商店自动兑换',
                options: opt(['节气点', '有机化肥', '黄金手套', '三色精华', '七色精华', '深海红晶石', '深海蓝晶石', '深海绿晶石', '深海黄晶石', '白色营养液', '红色营养液', '黄色营养液']),
                accentGreen: true,
              },
              {
                kind: 'switch_select',
                key: 'hbWishSkill',
                selectKey: 'hbWishSkillItem',
                label: '节气祝福自动升级',
                options: opt(['收获果实数量增加', '铲地获得种子概率', '铲地可能获得节气点数量', '铲地获得节气点概率', '成长速度', '收获经验']),
                accentGreen: true,
              },
              { kind: 'switch', key: 'hbOnlyWedGift', label: '只在周三领取向日葵奖励', accentGreen: true },
              {
                kind: 'switch_select',
                key: 'hbFirstSeed',
                selectKey: 'hbFirstSeedIdx',
                label: '优先播种指定序号节气种子',
                options: opt(['1', '2', '3', '4']),
                accentGreen: true,
              },
              {
                kind: 'select',
                key: 'jqPlan',
                label: '节气控分提交方案',
                options: [
                  { value: 'a', label: '方案A（自定义手动配置）' },
                  { value: 'b', label: '方案B（每日20种子分周配置）' },
                  { value: 'c', label: '方案C（每日领14+偷10冲量）' },
                ],
              },
              {
                kind: 'switch_num',
                key: 'jqStealEnable',
                numKey: 'jqStealOtherHour',
                label: '自动偷取好友成熟节气种子（非指定好友开始小时）',
                prefix: '几点起',
                unit: '点',
                min: 0,
                max: 23,
                accentGreen: true,
              },
              { kind: 'text', key: 'jqStealFriends', label: '偷节气种子优先好友 QQ（逗号分隔）', prefix: '留空=全部好友' },
            ],
          },
        ],
      },
      {
        id: 'TimeFarm_Pages',
        label: '时光农场',
        groups: [
          {
            id: 'tf_main',
            title: '时光农场与情谊录',
            fields: [
              { kind: 'switch', key: 'autoTimeLimitedSeed', label: '每日处理限购时光种子（买、种、仅卖稻子）' },
              { kind: 'switch', key: 'timeAutoBuySeed', label: '时光种子不足自动银币购买', accentGreen: true },
              { kind: 'switch', key: 'timeAutoRipen', label: '时光作物有机肥秒熟' },
              { kind: 'switch', key: 'timeAutoDigExpired', label: '自动铲除已过期节气时光作物' },
              { kind: 'switch', key: 'timeAutoSellRice', label: '每日自动出售未锁定水稻（银币结算）', accentGreen: true },
              { kind: 'switch', key: 'timeAutoAnswerNpc', label: '每日自动应答 NPC 问答', accentGreen: true },
              { kind: 'switch', key: 'timeAutoClaimTask', label: '自动领取时光农场任务奖励', accentGreen: true },
              { kind: 'switch', key: 'autoTimeFriend', label: '情谊录给 NPC 送礼' },
              { kind: 'switch', key: 'timeOnlyInRoom', label: '仅给住店 NPC 送心愿', accentGreen: true },
              { kind: 'switch', key: 'timeStopGift', label: '不做访客的 5 次赠礼' },
              { kind: 'switch', key: 'timeOnlyTopLand', label: '时光种子只种最高级土地' },
            ],
          },
          {
            id: 'tf_yard_ext',
            title: '时光庭院与 VIP 花园（迷人藤）',
            fields: [
              { kind: 'switch', key: 'yardAutoGongfeng', label: '庭院神作物自动供奉换珍品', accentGreen: true },
              { kind: 'switch', key: 'yardAutoVisitorTasks', label: '自动处理庭院访客任务', accentGreen: true },
              { kind: 'switch', key: 'yardFixedRoomCheckIn', label: '住店任务固定房间入住', accentGreen: true },
              { kind: 'switch', key: 'yardTreasureSingle', label: '秘宝寻珍单次探宝（耗司南）' },
              { kind: 'switch', key: 'yardTreasureTen', label: '秘宝寻珍十连探宝（耗司南×10）' },
              { kind: 'switch', key: 'yardAutoSellTreasure', label: '自动出售富余奇珍转银子', accentGreen: true },
              { kind: 'switch', key: 'yardAutoExchangeTreasure', label: '自动 5 星奇珍兑换秘宝道具', accentGreen: true },
              { kind: 'switch', key: 'vipGardenEnable', label: 'VIP 花园（迷人藤）自动种植管理', accentGreen: true },
              { kind: 'switch', key: 'vipGardenSmartMode', label: 'VIP 花园精养模式（V币不足不续种）' },
              { kind: 'switch', key: 'vipGardenAutoUpgrade', label: '自动升级 VIP 花园' },
              { kind: 'switch', key: 'vipGardenAutoSale', label: '自动出售迷人藤花藤' },
            ],
          },
        ],
      },
    ],
  },
  {
    id: 'FarmsPage',
    label: '播种设置',
    groups: [
      {
        id: 'NormalLandsTab',
        title: '普通土地播种与收获策略',
        fields: [
          { kind: 'switch', key: 'autoPlantSeed', label: '自动播种（普通土地）', accentGreen: true },
          { kind: 'select', key: 'landPlantStrategy', label: '优先播种策略', options: PLANT_STRATEGIES },
          { kind: 'select', key: 'landPlantFallback', label: '无符合时备选策略', options: PLANT_FALLBACKS },
          { kind: 'switch', key: 'landSameToPre', label: '套用上一块地设置' },
          { kind: 'text', key: 'plantingRules', label: '逐地指定种植规则（例 1-6=8|7-10=#3）', prefix: '1-6=8|7-10=#3' },
          { kind: 'switch', key: 'autoBuySeeds', label: '指定/方案种子不足自动购买', accentGreen: true },
          { kind: 'switch', key: 'priorityMissingFruit', label: '运输机/加工坊方案优先种植缺少果实' },
          {
            kind: 'select',
            key: 'fertilizeMode',
            label: '施肥模式',
            options: [
              { value: 'stage', label: '按生长阶段施肥' },
              { value: 'time', label: '按时间间隔施肥' },
            ],
          },
          { kind: 'number', key: 'fertilizeInterval', label: '时间间隔模式最小施肥间隔', unit: '分钟', min: 1, max: 1440 },
          { kind: 'text', key: 'fertilizePreHarvestRules', label: '收获前施肥规则（土地:季数=化肥ID）', prefix: '如 1-20:1=32' },
          { kind: 'text', key: 'fertilizeVipRules', label: 'VIP 土地施肥规则', prefix: '如 1-10:1:5=32' },
          {
            kind: 'select',
            key: 'gloveHarvestType',
            label: '手套收获策略',
            options: [
              { value: 'none', label: '不使用手套' },
              { value: 'bronze', label: '青铜手套 (148)' },
              { value: 'gold', label: '黄金手套 (85)' },
            ],
          },
          { kind: 'switch', key: 'gloveHarvestJieqiOnly', label: '节气作物全熟即使用手套收获' },
          { kind: 'switch', key: 'instantCookedJieqi', label: '当期第一天节气自动秒熟' },
          { kind: 'switch', key: 'instantCookedSecondSeason', label: '第二季作物自动秒熟' },
          { kind: 'switch', key: 'yingyangyeTask', label: '自动领取营养液任务完成奖励', accentGreen: true },
          { kind: 'switch', key: 'yingyangyeFreeBuy', label: '每日免费购买一次营养液', accentGreen: true },
          { kind: 'switch', key: 'xiaoxianEnable', label: '自动供奉小仙与收取俸禄' },
          { kind: 'chips', key: 'xiaoxianTargets', label: '供奉小仙对象', chipItems: ['小仙女', '土地公', '财神爷', '仙皇'] },
        ],
      },
      {
        id: 'TimeLandsTab',
        title: '时光土地播种策略',
        fields: [
          { kind: 'switch', key: 'autoPlantTimeSeed', label: '自动播种（时光土地）', accentGreen: true },
          { kind: 'select', key: 'timeLandPlantStrategy', label: '优先播种策略', options: PLANT_STRATEGIES },
          { kind: 'select', key: 'timeLandPlantFallback', label: '无符合时备选策略', options: PLANT_FALLBACKS },
          { kind: 'switch', key: 'timeLandSameToPre', label: '套用上一块地设置' },
          { kind: 'text', key: 'timePlantingRules', label: '时光土地指定种植规则（例 1-6=#1|7-10=6085）', prefix: '1-6=#1|7-10=6085' },
        ],
      },
    ],
  },
  {
    id: 'FishTab',
    label: '鱼塘设置',
    groups: [
      {
        id: 'fish_main',
        title: '鱼苗放养与珍珠蚌',
        fields: [
          { kind: 'switch', key: 'autoBuyFish', label: '自动放养鱼苗', accentGreen: true },
          { kind: 'switch', key: 'fishBagFirst', label: '背包优先放养', accentGreen: true },
          { kind: 'select', key: 'fishStockMode', label: '放养选鱼策略', options: opt(['放养最赚点券', '放养最赚金币', '只下面打钩的鱼苗']) },
          { kind: 'switch', key: 'mustDouble', label: '自动配对' },
          { kind: 'switch', key: 'levelUpPool', label: '自动升级鱼塘' },
          { kind: 'switch', key: 'noHarvestFish', label: '不收获【稀有】成鱼用于配对', accentGreen: true },
          { kind: 'switch', key: 'autoMussels', label: '自动处理珍珠蚌', accentGreen: true },
          {
            kind: 'switch_select',
            key: 'autoExchangeMussel',
            selectKey: 'autoExchangeMusselItem',
            label: '自动用珍珠兑换',
            options: opt(['白色营养液', '黄色营养液', '升级所需稀有鱼碎片', '白色&黄色营养液', '白色&黄色营养液和升级所需稀有鱼碎片', '未三星鱼碎片']),
          },
        ],
      },
    ],
  },
  {
    id: 'Sale',
    label: '出售设置',
    groups: [
      {
        id: 'sale_crops',
        title: '果实自动出售',
        fields: [
          { kind: 'switch', key: 'saleOnlyIHave', label: '仅显示仓库有的', accentGreen: true },
          {
            kind: 'switch_num',
            key: 'autoSaleCrops',
            numKey: 'autoSaleCropsKeep',
            label: '自动卖出并保留果实个数',
            prefix: '保留',
            unit: '个',
            min: 0,
            max: 999999,
          },
          { kind: 'switch', key: 'saleExceptMill', label: '不卖牧场能用到的作物', accentGreen: true },
          { kind: 'switch', key: 'saleExceptShop', label: '不卖出 2.0 加工坊和订单的果实', accentGreen: true },
        ],
      },
      {
        id: 'sale_seeds',
        title: '种子与成鱼自动出售',
        fields: [
          { kind: 'switch', key: 'saleOnlyIHaveSeeds', label: '仅显示背包有的', accentGreen: true },
          {
            kind: 'switch_num',
            key: 'autoSaleSeeds',
            numKey: 'autoSaleSeedsKeep',
            label: '自动卖出并保留种子个数',
            prefix: '保留',
            unit: '个',
            min: 0,
            max: 999999,
          },
          { kind: 'switch', key: 'saleExceptMillSeeds', label: '不卖农场 2.0 加工坊能用到的种子', accentGreen: true },
          { kind: 'switch', key: 'autoSaleFishes', label: '自动出售所有成鱼（上锁的无法卖出）' },
        ],
      },
      {
        id: 'storage_auto_lock',
        title: '仓库作物与成鱼分类锁定 / 解锁（周四 14 点后自动巡检）',
        fields: [
          { kind: 'switch', key: 'autoLockJieqiCrop', label: '自动锁定本期节气作物果实（防误卖）', accentGreen: true },
          {
            kind: 'select',
            key: 'storageLockJieqiCurr',
            label: '本期节气作物果实锁定/解锁',
            options: [{ value: '0', label: '不操作' }, { value: '1', label: '锁定' }, { value: '2', label: '解锁' }],
          },
          {
            kind: 'select',
            key: 'storageLockJieqiPast',
            label: '往期节气作物果实解锁（含 "-" 且 0 级 1000 价）',
            options: [{ value: '0', label: '不操作' }, { value: '2', label: '解锁' }],
          },
          {
            kind: 'select',
            key: 'storageLockFoodFest',
            label: '舌尖上的美食活动作物果实（31 项）',
            options: [{ value: '0', label: '不操作' }, { value: '1', label: '锁定' }, { value: '2', label: '解锁' }],
          },
          {
            kind: 'select',
            key: 'storageLockPlaneOrder',
            label: '农场运输机订单作物果实（71 项）',
            options: [{ value: '0', label: '不操作' }, { value: '1', label: '锁定' }, { value: '2', label: '解锁' }],
          },
          {
            kind: 'select',
            key: 'storageLockXiaotan',
            label: '农场小摊作物果实（6 项）',
            options: [{ value: '0', label: '不操作' }, { value: '1', label: '锁定' }, { value: '2', label: '解锁' }],
          },
          {
            kind: 'select',
            key: 'storageLockWorkshop',
            label: '农场加工坊作物果实（74 项）',
            options: [{ value: '0', label: '不操作' }, { value: '1', label: '锁定' }, { value: '2', label: '解锁' }],
          },
          {
            kind: 'select',
            key: 'storageLockOrderHouse',
            label: '农场订单小屋作物果实与成鱼（73 作物 + 20 成鱼）',
            options: [{ value: '0', label: '不操作' }, { value: '1', label: '锁定' }, { value: '2', label: '解锁' }],
          },
          {
            kind: 'select',
            key: 'storageLockGrass',
            label: '农场牧草（ID 40）',
            options: [{ value: '0', label: '不操作' }, { value: '1', label: '锁定' }, { value: '2', label: '解锁' }],
          },
          {
            kind: 'select',
            key: 'storageLockOtherUnlock',
            label: '特殊情况以外的作物果实与成鱼解锁',
            options: [
              { value: '0', label: '不操作' },
              { value: '2', label: '解锁特殊情况以外的作物果实和成鱼' },
              { value: '3', label: '只解锁特殊情况以外的作物果实' },
              { value: '4', label: '只解锁特殊情况以外的成鱼' },
            ],
          },
          { kind: 'text', key: 'autoLockCropIds', label: '自定义额外锁定果实 ID（逗号分隔）', prefix: '如 6085,6102' },
          { kind: 'text', key: 'autoLockFishIds', label: '自定义额外锁定成鱼 ID（逗号分隔）', prefix: '如 1001,1005' },
        ],
      },
    ],
  },
  {
    id: 'WhiteList',
    label: '白名单',
    groups: [
      {
        id: 'nc_white',
        title: '白名单好友保护规则（名单可在左侧「好友名单」维护）',
        fields: [
          { kind: 'switch', key: 'ncWhiteNoScrounge', label: '白名单好友不偷', accentGreen: true },
          { kind: 'switch', key: 'ncWhiteNoHelp', label: '白名单好友不除草、除虫和浇水', accentGreen: true },
          { kind: 'switch', key: 'ncWhiteNoBad', label: '白名单好友不放杂草', accentGreen: true },
        ],
      },
    ],
  },
  {
    id: 'System',
    label: '系统设置',
    groups: [SYSTEM_GROUP],
  },
];

const BIRD_REWARDS = ['金钻', '金币', '经验', '精力', '点券', '奇遇币'];

/** 1:1 原版 TMCOptionForm（牧场设置 · 7 个页签） */
export const RANCH_SETTINGS_TABS: SettingTab[] = [
  {
    id: 'Base',
    label: '基本设置',
    groups: [
      {
        id: 'MyPasture',
        title: '我的牧场',
        fields: [
          {
            kind: 'switch_num',
            key: 'refreshMyPasture',
            numKey: 'refreshMyPastureMinutes',
            label: '定时刷新我的牧场（防掉线）',
            prefix: '每',
            unit: '分钟',
            min: 30,
            max: 120,
            accentGreen: true,
          },
          { kind: 'switch', key: 'myHelp', label: '自动打蚊子和收集便便', accentGreen: true },
          { kind: 'switch', key: 'myPost', label: '赶动物生产', accentGreen: true },
          { kind: 'switch', key: 'upWo', label: '自动升级窝' },
          { kind: 'switch', key: 'upPe', label: '自动升级棚' },
          {
            kind: 'switch_num',
            key: 'autoBuyFood',
            numKey: 'autoBuyFoodLow',
            label: '牧草低于阈值时自动加满',
            prefix: '小于',
            unit: '棵',
            min: 10,
            max: 6600,
            step: 10,
            accentGreen: true,
          },
          { kind: 'switch', key: 'autoBuy', label: '牧草不足花钱购买' },
          { kind: 'switch', key: 'useTool', label: '可赶产前智能喂罐头立即赶产收获' },
          { kind: 'switch', key: 'autoFreshExp', label: '每天自动刷经验（窝动物刷肉鸡）' },
          { kind: 'switch', key: 'autoFreshExpOnly', label: '收获动物后刷经验（刷完按设置放养）' },
          { kind: 'switch', key: 'closeLoginSign', label: '关闭自动签到' },
          {
            kind: 'switch_num',
            key: 'noHarvest',
            numKey: 'noHarvestMinutes',
            label: '延迟收获副产品（适合小号）',
            prefix: '延迟',
            unit: '分钟',
            min: 1,
            max: 120,
          },
          { kind: 'switch', key: 'noMcFullBag', label: '不开福袋' },
          { kind: 'switch', key: 'autoXunBao', label: '自动寻宝', accentGreen: true },
        ],
      },
      {
        id: 'FriendPasture',
        title: '好友牧场',
        fields: [
          { kind: 'switch', key: 'friendHelp', label: '自动打蚊子和收集便便', accentGreen: true },
          {
            kind: 'switch_num',
            key: 'helpScan',
            numKey: 'helpScanMinutes',
            label: '刷新可偷 / 可打蚊子小手列表',
            prefix: '每',
            unit: '分钟',
            min: 10,
            max: 999,
            step: 5,
            accentGreen: true,
          },
          {
            kind: 'switch_range',
            key: 'scroungeDelay',
            numKey: 'scroungeDelayLow',
            numKey2: 'scroungeDelayHigh',
            label: '偷取随机延时区间',
            unit: '毫秒',
            min: 0,
            max: 10000,
            accentGreen: true,
          },
          {
            kind: 'switch_num',
            key: 'lowLevel',
            numKey: 'lowLevelValue',
            label: '不扫描低等级好友',
            prefix: '低于',
            unit: '级',
            min: 0,
            max: 999,
          },
          { kind: 'switch', key: 'isHunter', label: '有工资不偷' },
          { kind: 'switch', key: 'friendPost', label: '赶动物生产', accentGreen: true },
          { kind: 'switch', key: 'fullPost', label: '满经验也赶产', accentGreen: true },
          { kind: 'switch', key: 'autoFeed', label: '赶产时好友牧草不足帮其添加' },
          { kind: 'switch', key: 'noScrounge', label: '不偷取副产品' },
        ],
      },
    ],
  },
  {
    id: 'Animals',
    label: '动物设置',
    groups: [
      {
        id: 'HouseWo',
        title: '窝动物放养策略',
        fields: [
          { kind: 'switch', key: 'woAutoStock', label: '自动放养窝动物', accentGreen: true },
          {
            kind: 'select',
            key: 'woSelect',
            label: '窝动物选种方式',
            options: [
              { value: 'bag', label: '只放养打钩的幼崽' },
              { value: 'topLevel', label: '放养最高级动物' },
              { value: 'topMoney', label: '放养最多金钱动物' },
              { value: 'topExp', label: '放养最多经验动物' },
              { value: 'bagFirst', label: '背包内幼崽（按等级高到低）' },
            ],
          },
          { kind: 'switch', key: 'woBagFirst', label: '窝内优先放养背包幼崽', accentGreen: true },
        ],
      },
      {
        id: 'HousePe',
        title: '棚动物放养策略',
        fields: [
          { kind: 'switch', key: 'peAutoStock', label: '自动放养棚动物', accentGreen: true },
          {
            kind: 'select',
            key: 'peSelect',
            label: '棚动物选种方式',
            options: [
              { value: 'bag', label: '只放养打钩的幼崽' },
              { value: 'topLevel', label: '放养最高级动物' },
              { value: 'topMoney', label: '放养最多金钱动物' },
              { value: 'topExp', label: '放养最多经验动物' },
              { value: 'bagFirst', label: '背包内幼崽（按等级高到低）' },
            ],
          },
          { kind: 'switch', key: 'peBagFirst', label: '棚内优先放养背包幼崽', accentGreen: true },
        ],
      },
      {
        id: 'AnimalBooks',
        title: '图鉴与金钻窝棚',
        fields: [
          { kind: 'switch', key: 'mcBookAnimal', label: '点亮图鉴' },
          { kind: 'switch', key: 'lightAllAnimals', label: '点亮 3 星' },
          { kind: 'switch', key: 'autoGoldAnimal', label: '自动放养金钻窝棚动物' },
          { kind: 'switch', key: 'mchBookAnimal', label: '点亮金钻窝棚图鉴' },
          { kind: 'switch', key: 'mcAutoBookExchange', label: '图鉴自动兑换放养与领取星级奖励' },
          {
            kind: 'switch_num',
            key: 'mcAutoGoldCard',
            numKey: 'mcGoldCardMin',
            label: '自动使用黄金动物卡（数量超过阈值触发）',
            prefix: '保留',
            unit: '张',
            min: 0,
            max: 999,
          },
          { kind: 'switch', key: 'mcGoldCardMature', label: '黄金动物卡生效期间罐头自动秒熟全部动物' },
          { kind: 'switch', key: 'mcAutoLuckyBag', label: '自动开启牧场福袋', accentGreen: true },
          { kind: 'switch', key: 'mcStealHelpProduce', label: '偷好友产物时帮抓动物生产并精准回偷', accentGreen: true },
        ],
      },
    ],
  },
  {
    id: 'Sale',
    label: '出售设置',
    groups: [
      {
        id: 'Product_Page',
        title: '动物与副产品出售',
        fields: [
          { kind: 'switch', key: 'mcSaleOnlyIHave', label: '仅显示仓库有的', accentGreen: true },
          {
            kind: 'switch_num',
            key: 'mcAutoSale',
            numKey: 'mcAutoSaleKeep',
            label: '自动卖出并保留动物或副产品数量',
            prefix: '保留',
            unit: '个',
            min: 0,
            max: 999999,
          },
        ],
      },
      {
        id: 'Cub_Page',
        title: '幼崽出售',
        fields: [
          { kind: 'switch', key: 'mcCubOnlyIHave', label: '仅显示背包有的', accentGreen: true },
          {
            kind: 'switch_num',
            key: 'mcAutoCubSale',
            numKey: 'mcAutoCubSaleKeep',
            label: '自动卖出并保留幼崽数量',
            prefix: '保留',
            unit: '个',
            min: 0,
            max: 999999,
          },
        ],
      },
    ],
  },
  {
    id: 'WhiteList',
    label: '白名单',
    groups: [
      {
        id: 'mc_white',
        title: '白名单好友保护规则（名单可在左侧「好友名单」维护）',
        fields: [
          { kind: 'switch', key: 'mcWhiteNoHelp', label: '不赶产、不打蚊子、不收集粪便和不抚摸高级动物', accentGreen: true },
          { kind: 'switch', key: 'mcWhiteNoScrounge', label: '不偷', accentGreen: true },
          { kind: 'switch', key: 'mcWhiteGift', label: '不送礼', accentGreen: true },
        ],
      },
    ],
  },
  {
    id: 'System',
    label: '系统设置',
    groups: [SYSTEM_GROUP],
  },
];

/** 原版一键设置预设（OneKeySet: 默认 / 秒偷 / 安全） */
export const ONE_KEY_PRESETS: Record<'默认' | '秒偷' | '安全', Record<string, unknown>> = {
  默认: {
    oneKeyPreset: '默认',
    scroungeDelay: true,
    scroungeDelayLow: 100,
    scroungeDelayHigh: 1000,
    helpScan: true,
    helpScanMinutes: 60,
    scanFriendRest: true,
    scanFriendEvery: 30,
    scanFriendRestLow: 15,
    scanFriendRestHigh: 20,
    scanFriendDelayLow: 500,
    scanFriendDelayHigh: 1000,
    restDelay: true,
    workMinutes: 120,
    restDelayMinutes: 30,
  },
  秒偷: {
    oneKeyPreset: '秒偷',
    scroungeDelay: false,
    scroungeDelayLow: 0,
    scroungeDelayHigh: 100,
    helpScan: true,
    helpScanMinutes: 15,
    scanFriendRest: false,
    scanFriendDelayLow: 100,
    scanFriendDelayHigh: 300,
    restDelay: false,
  },
  安全: {
    oneKeyPreset: '安全',
    scroungeDelay: true,
    scroungeDelayLow: 500,
    scroungeDelayHigh: 2000,
    helpScan: true,
    helpScanMinutes: 90,
    scanFriendRest: true,
    scanFriendEvery: 20,
    scanFriendRestLow: 20,
    scanFriendRestHigh: 40,
    scanFriendDelayLow: 800,
    scanFriendDelayHigh: 1800,
    restDelay: true,
    workMinutes: 90,
    restDelayMinutes: 30,
  },
};

/** 农场 2.0 系统专属设置（统一放在「2.0系统 → 农场 2.0 → 2.0设置」页面） */
export const FARM_20_SETTINGS_TABS: SettingTab[] = [
  {
    id: 'WishTree',
    label: '许愿树',
    groups: [
      {
        id: 'GroupBox_WishTree',
        title: '许愿树',
        fields: [
          { kind: 'switch', key: 'noMakeWish', label: '不许愿' },
          {
            kind: 'select',
            key: 'wishGift',
            label: '许愿礼物优先级',
            options: [
              { value: 'random', label: '随机许愿' },
              { value: 'fertilizerFirst', label: '优先化肥' },
              { value: 'fishFoodFirst', label: '优先鱼食' },
              { value: 'seedFirst', label: '优先种子' },
              { value: 'expFirst', label: '优先经验' },
              { value: 'crystalFirst', label: '优先晶石、扳手' },
            ],
          },
          { kind: 'switch', key: 'noToSelfWish', label: '不祝福自家许愿树' },
          { kind: 'switch', key: 'noAllStars', label: '使用魔法棒' },
          {
            kind: 'select',
            key: 'wishPool',
            label: '幸运星策略',
            options: [
              { value: 'restFirst', label: '优先许愿余下进阶' },
              { value: 'allWish', label: '幸运星用于许愿' },
              { value: 'advanceOnly', label: '幸运星用于进阶' },
              { value: 'keepOnly', label: '幸运星用于保留' },
            ],
          },
        ],
      },
    ],
  },
  {
    id: 'Hive',
    label: '蜂巢',
    groups: [
      {
        id: 'GroupBox_Hive',
        title: '蜂巢',
        fields: [
          {
            kind: 'switch_num',
            key: 'autoHiveUpgrade',
            numKey: 'autoHiveUpgradeLevel',
            label: '升级蜂巢到指定等级',
            prefix: '升级到',
            unit: '级',
            min: 2,
            max: 25,
            accentGreen: true,
          },
          { kind: 'switch', key: 'autoFeedHive', label: '花粉不足用金币加速', accentGreen: true },
          { kind: 'switch', key: 'noPayFeed', label: '用光付费花粉' },
          { kind: 'switch', key: 'noPayFeedButFree', label: '免费花粉不足用付费补足' },
          {
            kind: 'select',
            key: 'autoSellHoney',
            label: '蜂蜜处理方式',
            options: [
              { value: 'keep', label: '保留' },
              { value: 'sell', label: '出售' },
              { value: 'upgrade', label: '升级蜂箱' },
            ],
          },
        ],
      },
    ],
  },
  {
    id: 'Order',
    label: '运输机订单',
    groups: [
      {
        id: 'GroupBox_Order',
        title: '运输机（订单）',
        fields: [
          {
            kind: 'select',
            key: 'autoCommitFlyId',
            label: '自动提交订单类型',
            options: opt(['点券订单', '点券和金币订单', '点券和经验订单', '金币订单', '金币和经验订单', '经验订单', '所有订单(不换单)']),
          },
          {
            kind: 'switch_select',
            key: 'autoUseFlyTool',
            selectKey: 'autoUseFlyToolEdt',
            label: '能提交时使用刷新卡',
            options: opt(['免费刷新卡', '免费和付费刷新卡']),
          },
          {
            kind: 'select',
            key: 'autoFreshFlyEdt',
            label: '刷新加速方式',
            options: opt(['用免费刷新卡加速', '不加速']),
          },
          { kind: 'switch', key: 'autoCommit24', label: '固定提交' },
          { kind: 'switch', key: 'noWorkOrder', label: '换掉劣质订单（只对省级及以上订单有效）' },
          { kind: 'switch', key: 'autoCommit1', label: '允许提交：村级订单' },
          { kind: 'switch', key: 'autoCommit3', label: '允许提交：区级订单' },
          { kind: 'switch', key: 'autoCommit5', label: '允许提交：市级订单' },
          { kind: 'switch', key: 'autoCommit6', label: '允许提交：省级订单' },
          { kind: 'switch', key: 'autoCommit7', label: '允许提交：国家级订单' },
          { kind: 'switch', key: 'autoCommit8', label: '允许提交：洲际订单' },
        ],
      },
    ],
  },
  {
    id: 'Work',
    label: '加工坊',
    groups: [
      {
        id: 'work_main',
        title: '加工坊升级与生产',
        fields: [
          {
            kind: 'switch_num',
            key: 'autoWorkUpgrade',
            numKey: 'autoWorkUpgradeLevel',
            label: '自动升级加工坊',
            prefix: '升级到',
            unit: '级',
            min: 1,
            max: 20,
            accentGreen: true,
          },
          {
            kind: 'switch_num',
            key: 'autoWorkRecipe',
            numKey: 'autoWorkRecipeCount',
            label: '自动加工',
            prefix: '每次',
            unit: '个',
            min: 1,
            max: 2,
            accentGreen: true,
          },
          { kind: 'select', key: 'workStrategy', label: '加工策略', options: opt(['每个都加工达到库存N个', '加工够材料中最赚点券的', '加工下面打钩的']) },
          { kind: 'number', key: 'workStockTarget', label: '加工目标库存数量', unit: '个', min: 1, max: 999 },
          { kind: 'switch', key: 'autoSaleRecipe', label: '出售加工成品' },
          { kind: 'switch', key: 'workUseCdTool', label: '材料足够时使用冷却剂' },
          { kind: 'switch', key: 'noPayWorkTool', label: '使用付费冷却剂' },
          { kind: 'switch', key: 'forZjOrder', label: '为洲际订单备货（等级≥14）' },
        ],
      },
    ],
  },
  {
    id: 'SeedFuse',
    label: '种子精华',
    groups: [
      {
        id: 'fuse_main',
        title: '提取与出售种子精华',
        fields: [
          { kind: 'switch', key: 'autoFuse', label: '自动提取种子精华', accentGreen: true },
          {
            kind: 'select',
            key: 'fuseMode',
            label: '提取选种规则',
            options: opt(['只下面打钩的种子', '等级最低种子', '数量最多种子', '成熟时间最长种子', '只用已3星种子']),
          },
          {
            kind: 'switch_num',
            key: 'autoSaleFuse',
            numKey: 'autoSaleFuseKeep',
            label: '自动出售并保留精华个数',
            prefix: '保留',
            unit: '个',
            min: 0,
            max: 99999,
          },
        ],
      },
    ],
  },
  {
    id: 'XiaoTan',
    label: '路边小摊',
    groups: [
      {
        id: 'xt_npc',
        title: 'NPC 收购与上架出售',
        fields: [
          {
            kind: 'switch_select',
            key: 'autoSaleNpc',
            selectKey: 'autoSaleNpcCurrency',
            label: '自动出售给老伯和小妞',
            options: opt(['点券', '金币']),
          },
          { kind: 'switch', key: 'xtNoFull', label: '库存不足时不出售' },
          {
            kind: 'switch_select',
            key: 'xtSaleMoney',
            selectKey: 'xtSaleCurrency',
            label: '自动上架出售币种',
            options: opt(['点券', '金币']),
          },
          { kind: 'select', key: 'xtPriceMode', label: '上架定价方式', options: opt(['最大', '最小']) },
          { kind: 'switch', key: 'xtLevelUpShelf', label: '升级货架' },
          { kind: 'switch', key: 'xtLevelUpQuality', label: '满级时升级品质' },
          { kind: 'switch', key: 'xtAutoAd', label: '打广告' },
        ],
      },
      {
        id: 'xt_buy',
        title: '买入设置（好友小摊 / 广告小摊）',
        fields: [
          {
            kind: 'switch_select',
            key: 'buyFromFri',
            selectKey: 'xtFriendType',
            label: '购买好友小摊',
            options: opt(['任意好友', '指定好友']),
          },
          { kind: 'switch_text', key: 'buyFromFri', textKey: 'xtQqNum', label: '指定好友 QQ 号' },
          { kind: 'select', key: 'buyFriMoneyType', label: '好友小摊币种', options: opt(['任意', '点券', '金币']) },
          { kind: 'select', key: 'buyFriCropType', label: '好友小摊作物范围', options: opt(['任意', '指定']) },
          {
            kind: 'switch_select',
            key: 'buyFromAd',
            selectKey: 'buyAdMoneyType',
            label: '购买广告小摊',
            options: opt(['任意', '点券', '金币']),
          },
          { kind: 'switch', key: 'xtBuyOrder', label: '购买订单缺少果实' },
          { kind: 'switch', key: 'xtBuyWork', label: '购买加工缺少果实' },
          { kind: 'switch', key: 'xtBuyLeast', label: '购买库存最少果实' },
        ],
      },
    ],
  },
  {
    id: 'MagicPool',
    label: '魔法池',
    groups: [
      {
        id: 'mp_base',
        title: '魔法池种植、守卫与通天塔',
        fields: [
          { kind: 'switch', key: 'autoMagicPool', label: '自动处理魔法池（拾取奖励和收获果实）', accentGreen: true },
          { kind: 'switch', key: 'mpOpenLand', label: '自动开垦' },
          { kind: 'switch', key: 'mpUpgradeLand', label: '自动升级土地' },
          {
            kind: 'switch_range',
            key: 'mpAutoPlant',
            numKey: 'mpLowHpLands',
            numKey2: 'mpLowXlLands',
            label: '自动播种（体力果实块数 / 洗练果实块数，其余种经验果实）',
            unit: '块',
            min: 0,
            max: 24,
          },
          { kind: 'switch', key: 'mpOnlyBag', label: '只种背包内种子（不购买）' },
          { kind: 'switch', key: 'mpSpeedFirst', label: '【速度种子】必种' },
          { kind: 'switch', key: 'mpDestinyFirst', label: '【天命种子】必种' },
          {
            kind: 'switch_select',
            key: 'mpUseTool',
            selectKey: 'mpToolTarget',
            label: '自动给守卫使用经验果',
            options: opt(['最低级', '最高级']),
          },
          { kind: 'switch', key: 'mpAddFood', label: '自动补充体力' },
          { kind: 'switch', key: 'mpAutoPk', label: '自动匹配挑战', accentGreen: true },
          {
            kind: 'switch_select',
            key: 'autoMpTower',
            selectKey: 'autoMpTowerSquad',
            label: '自动处理通天塔（自动上下阵）',
            options: opt(['全上', '1个', '2个', '3个', '4个']),
          },
          {
            kind: 'switch_num',
            key: 'autoDown5',
            numKey: 'autoDown5Floor',
            label: '到达指定层时下降五层',
            prefix: '到达第',
            unit: '层',
            min: 1,
            max: 200,
          },
          { kind: 'switch', key: 'onlyBoss', label: '打完 BOSS 立即上楼' },
          {
            kind: 'switch_num',
            key: 'autoDown5Blood',
            numKey: 'autoDown5BloodPct',
            label: '我方战斗损血超过阈值时下降五层',
            prefix: '损血≥',
            unit: '%',
            min: 1,
            max: 100,
          },
          { kind: 'switch', key: 'mpNoUp', label: '打完通天塔不再上阵魔法池（适合误升级守不住）' },
          { kind: 'switch', key: 'mpTowerNoFeed', label: '刷塔中不加体力（有吸血技能才选，慎重）' },
          { kind: 'switch', key: 'mpSpGreenExp', label: '神奇绿液秒熟【特级经验种子】' },
          { kind: 'switch', key: 'mpSpGreenHp', label: '神奇绿液秒熟【特级体力种子】' },
          { kind: 'switch', key: 'mpSpGreenXl', label: '神奇绿液秒熟【高级洗练种子】' },
          {
            kind: 'switch_num',
            key: 'mpSpGreenXuanYuan',
            numKey: 'mpXuanYuanFirstCount',
            label: '神奇绿液秒熟【玄元种子】',
            prefix: '保留',
            unit: '个',
            min: 0,
            max: 999,
          },
          { kind: 'switch', key: 'noZhuZao', label: '不自动神铸灵宝（每日免费依然会铸造）' },
        ],
      },
      {
        id: 'mp_exchange',
        title: '自动用晶石兑换（26 项可选）',
        fields: [
          { kind: 'chips', key: 'mpExchangeItems', label: '勾选需要自动兑换的晶石道具', chipItems: MP_EXCHANGE_ITEMS },
        ],
      },
      {
        id: 'mp_ext_systems',
        title: '宝石合成 / 守卫装备 / 言灵 / 梦幻竞技场 / 牧野争霸',
        fields: [
          {
            kind: 'switch_num',
            key: 'mpAutoGemSynth',
            numKey: 'mpGemTargetLevel',
            label: '自动宝石合成（目标等级 1~9 级，达标即停）',
            prefix: '最高',
            unit: '级',
            min: 1,
            max: 9,
            accentGreen: true,
          },
          {
            kind: 'chips',
            key: 'mpGemTypes',
            label: '自动合成宝石类型（武器红玛瑙/护甲蓝水晶/戒指绿翡翠/饰品虎眼石）',
            chipItems: ['红玛瑙', '绿翡翠', '蓝水晶', '虎眼石'],
          },
          { kind: 'number', key: 'mpGemRoundGap', label: '宝石合成两轮间隔（默认12，最大24）', unit: '小时', min: 1, max: 24 },
          {
            kind: 'switch_num',
            key: 'mpGemEmbedOn',
            numKey: 'mpGemEmbedLv',
            label: '合成后自动逐孔镶嵌（只填空孔，最低宝石等级）',
            prefix: '最低',
            unit: '级',
            min: 1,
            max: 9,
            accentGreen: true,
          },
          { kind: 'number', key: 'mpGemUngemThreshold', label: '卸载阈值等级（仅卸低于该等级宝石）', unit: '级', min: 1, max: 9 },
          { kind: 'switch', key: 'mpGemFallbackLowLv', label: '高等级专属宝石耗尽时允许降级镶嵌低级宝石' },
          { kind: 'text', key: 'mpGemPriorityHeroes', label: '自动镶嵌优先守卫编号（heroIndex 逗号分隔）', prefix: '例 1,2,3' },
          { kind: 'text', key: 'mpGemIgnoreEquipNames', label: '宝石镶嵌/卸载忽略装备关键词（逗号分隔）', prefix: '留空=不忽略' },
          { kind: 'switch', key: 'mpAutoGuardEquip', label: '自动同步守卫与装备穿戴状态', accentGreen: true },
          {
            kind: 'chips',
            key: 'mpGuardEquipExcludeQualities',
            label: '守卫装备穿戴排除品质（卸下不受影响）',
            chipItems: ['普通', '精良', '史诗'],
          },
          {
            kind: 'switch_select',
            key: 'mpAutoYanling',
            selectKey: 'mpYanlingMode',
            label: '言灵自动升星与资质培养',
            options: [
              { value: 'both', label: '升星与资质培养全部执行' },
              { value: 'star', label: '仅言灵升星' },
              { value: 'level', label: '仅资质培养升级' },
              { value: 'none', label: '仅执行下方指定规则' },
            ],
            accentGreen: true,
          },
          { kind: 'text', key: 'mpYanlingRules', label: '指定言灵规则（id=等级 / ids=星级，按序推进，如 1=30,1s=8）', prefix: '例 1=30,1s=8,2=20' },
          { kind: 'text', key: 'mpYanlingIgnore', label: '忽略言灵 ID（逗号或 | 分隔）', prefix: '留空=不忽略' },
          {
            kind: 'switch_num',
            key: 'mpDreamArenaEnable',
            numKey: 'mpDreamArenaMaxPower',
            label: '梦幻竞技场自动挑战（跳过战力高于此值对手，0=不限）',
            prefix: '战力≤',
            min: 0,
            max: 99999999,
            accentGreen: true,
          },
          { kind: 'switch', key: 'mpDreamArenaAutoUnset', label: '梦幻竞技场自动下阵防守队伍' },
          { kind: 'switch', key: 'mpPastureBattleEnable', label: '启用牧野争霸自动巡检（3队×13人）', accentGreen: true },
          {
            kind: 'select',
            key: 'mpPastureBattleTeamMode',
            label: '牧野争霸参赛组队方式',
            options: [
              { value: '0', label: '无（不改动队伍）' },
              { value: '1', label: '按守卫战力高低自动组队（含自动言灵）' },
              { value: '2', label: '队伍全下阵（含清空言灵）' },
              { value: '5', label: '手动配置守卫与言灵组队' },
            ],
          },
          { kind: 'text', key: 'mpPastureBattleTeam1', label: '牧野手动队伍 1 守卫 index（逗号分隔，0=空）', prefix: '最多13人' },
          { kind: 'text', key: 'mpPastureBattleTeam2', label: '牧野手动队伍 2 守卫 index（逗号分隔，0=空）', prefix: '最多13人' },
          { kind: 'text', key: 'mpPastureBattleTeam3', label: '牧野手动队伍 3 守卫 index（逗号分隔，0=空）', prefix: '最多13人' },
          { kind: 'number', key: 'mpPastureBattleYanling1', label: '牧野队伍 1 言灵 ID（0=无/101应龙/102凤凰/103鲲鹏/104诸怀/105涂山）', min: 0, max: 999 },
          { kind: 'number', key: 'mpPastureBattleYanling2', label: '牧野队伍 2 言灵 ID', min: 0, max: 999 },
          { kind: 'number', key: 'mpPastureBattleYanling3', label: '牧野队伍 3 言灵 ID', min: 0, max: 999 },
          { kind: 'switch', key: 'mpPastureBattleTeamJoin', label: '12 点后自动提交牧野争霸报名队伍', accentGreen: true },
          { kind: 'switch', key: 'mpPastureBattleShareGift', label: '自动领取牧野争霸分享礼与助威礼', accentGreen: true },
          { kind: 'switch', key: 'mpPastureBattleJifenGift', label: '8 点后自动领取战斗/个人积分/家族积分/结算奖励', accentGreen: true },
          { kind: 'switch', key: 'mpPastureBattleAchieveGift', label: '自动领取牧野争霸成就奖励', accentGreen: true },
          { kind: 'switch', key: 'mpPastureBattleShop', label: '玉虚宝阁自动兑换（day≥8 且 8 点后）' },
          { kind: 'text', key: 'mpPastureBattleZxtcExc', label: '紫霄天藏兑换编号（1~13 逗号分隔）', prefix: '例 9,10,11' },
          { kind: 'text', key: 'mpPastureBattleXgmgExc', label: '玄光秘阁兑换编号（1~11 逗号分隔）', prefix: '例 1,2,4' },
          { kind: 'text', key: 'mpPastureBattleQmbzExc', label: '青冥宝斋兑换编号（1~22 逗号分隔）', prefix: '例 9,10,13' },
        ],
      },
      {
        id: 'mp_plant_xuanyuan',
        title: '魔法池玄元种植与排期（自动 / 手动 4 周排期 / 优先级与秒熟）',
        fields: [
          { kind: 'switch', key: 'mpPlantEnable', label: '启用魔法池玄元与优先级种植引擎', accentGreen: true },
          { kind: 'number', key: 'mpPlantHarvestDelay', label: '收获延迟时间（0=无延迟）', unit: '秒', min: 0, max: 60 },
          {
            kind: 'select',
            key: 'mpPlantXuanyuanMode',
            label: '玄元种植模式',
            options: [
              { value: '0', label: '0 - 关闭' },
              { value: '1', label: '1 - 自动模式（按目标周积分自动核算每日颗数）' },
              { value: '2', label: '2 - 手动模式（按 4 周×7 天排期表执行）' },
            ],
          },
          { kind: 'number', key: 'mpPlantScoreTarget', label: '自动模式目标周积分档位（0/500/800/1200/1400/1600）', min: 0, max: 5000 },
          { kind: 'switch', key: 'mpPlantXuanyuanRequireGreenTea', label: '要求有神奇绿液才种玄元', accentGreen: true },
          { kind: 'number', key: 'mpPlantGreenTeaPerSeed', label: '每颗玄元消耗绿液瓶数', unit: '瓶', min: 1, max: 10 },
          { kind: 'switch', key: 'mpPlantUseAdvSeed', label: '当日普通≥21颗后自动补种高级玄元种子' },
          { kind: 'switch', key: 'mpPlantAutoGetRewards', label: '自动领取玄元日常(5/10/15)与周积分(500~1600)奖励', accentGreen: true },
          { kind: 'text', key: 'mpPlantPlanWeek1', label: '手动模式第 1 周排期（周四~周三 7 个数字逗号分隔）', prefix: '例 21,21,21,21,21,21,21' },
          { kind: 'text', key: 'mpPlantPlanWeek2', label: '手动模式第 2 周排期（7 个数字）', prefix: '留空=不种' },
          { kind: 'text', key: 'mpPlantPlanWeek3', label: '手动模式第 3 周排期（7 个数字）', prefix: '留空=不种' },
          { kind: 'text', key: 'mpPlantPlanWeek4', label: '手动模式第 4 周排期（7 个数字）', prefix: '留空=不种' },
          { kind: 'text', key: 'mpPlantPlanScoreTarget', label: '4 周积分目标（4 个数字逗号分隔，默认 1000）', prefix: '例 1200,1200,1200,1200' },
          { kind: 'number', key: 'mpPlantAdvSeedThreshold', label: '手动模式补种高级玄元阈值（当日计划>N）', min: 0, max: 100 },
          { kind: 'text', key: 'mpPlantAdvSeedDays', label: '高级玄元种植日（0~6 逗号分隔，空=每天）', prefix: '0=周四..6=周三' },
          { kind: 'number', key: 'mpPlantSkipPeriods', label: '隔期种植（0=每期都种 / 1=隔1期 / 2=隔2期）', min: 0, max: 4 },
          { kind: 'number', key: 'mpPlantPeriodSeedThreshold', label: '当期启动种子门槛（0=不限）', min: 0, max: 9999 },
          { kind: 'number', key: 'mpPlantWeekSeedThreshold', label: '当周启动种子门槛（0=不限）', min: 0, max: 9999 },
          { kind: 'switch', key: 'mpPlantCountUnlimited', label: '普通优先级种植无上限（有多少空地种多少）', accentGreen: true },
          {
            kind: 'chips',
            key: 'mpPlantPriority',
            label: '普通播种优先级种子列表',
            chipItems: ['exp_mid', 'exp_high', 'exp_super', 'stamina_mid', 'stamina_high', 'stamina_super', 'refine_mid', 'refine_high', 'speed', 'destiny'],
          },
          {
            kind: 'chips',
            key: 'mpPlantDisabledSeeds',
            label: '禁用种子列表（最高优先级，选中即不种）',
            chipItems: ['exp_normal', 'exp_mid', 'exp_high', 'exp_super', 'stamina_normal', 'stamina_mid', 'stamina_high', 'stamina_super', 'refine_normal', 'refine_mid', 'refine_high', 'speed', 'destiny', 'xuanyuan', 'adv_xuanyuan'],
          },
          { kind: 'number', key: 'mpPlantAllocExpNormal', label: '土地分配：普通经验果实块数', unit: '块', min: 0, max: 24 },
          { kind: 'number', key: 'mpPlantAllocStaminaNormal', label: '土地分配：普通体力果实块数', unit: '块', min: 0, max: 24 },
          { kind: 'number', key: 'mpPlantAllocRefineNormal', label: '土地分配：普通洗练果实块数', unit: '块', min: 0, max: 24 },
          { kind: 'switch', key: 'mpPlantExpNormalBuy', label: '自动购买普通经验种子（每次×36）' },
          { kind: 'switch', key: 'mpPlantStaminaNormalBuy', label: '自动购买普通体力种子（每次×36）' },
          { kind: 'switch', key: 'mpPlantRefineNormalBuy', label: '自动购买普通洗练种子（每次×36）' },
          { kind: 'number', key: 'mpPlantMatureRemainRatio', label: '普通作物绿液秒熟剩余比例阈值（0=禁用）', unit: '%', min: 0, max: 100 },
          {
            kind: 'chips',
            key: 'mpPlantMatureSpecifyCrop',
            label: '指定绿液秒熟作物类别',
            chipItems: ['exp_all', 'stamina_all', 'refine_all', 'exp_super', 'stamina_super', 'refine_high', 'speed', 'destiny'],
          },
        ],
      },
    ],
  },
  {
    id: 'DeepSea',
    label: '深海探险',
    groups: [
      {
        id: 'qt_main',
        title: '潜艇探险与矿石订单',
        fields: [
          { kind: 'switch', key: 'qtAuto', label: '自动处理深海探险', accentGreen: true },
          { kind: 'switch', key: 'qtAutoGo', label: '自动探险', accentGreen: true },
          { kind: 'switch', key: 'qtAutoOil', label: '缺油使用付费扳手领油' },
          { kind: 'switch', key: 'qtAutoUnlockQt', label: '自动解锁潜艇' },
          { kind: 'switch', key: 'qtAutoUnlockOrder', label: '自动解锁订单' },
          {
            kind: 'switch_num',
            key: 'qtAutoOrder',
            numKey: 'qtAutoOrderLow',
            label: '自动提交矿石订单',
            prefix: '矿石种类≥',
            unit: '种',
            min: 1,
            max: 10,
          },
          { kind: 'switch', key: 'qtAutoOrderMuch', label: '订单出现库存量前 2 名的矿石必交（消耗库存太多的矿石）' },
          {
            kind: 'switch_range',
            key: 'qtAutoLevelUpDeep',
            numKey: 'qtAutoLevelUpNumb',
            numKey2: 'qtAutoLevelUpToDeep',
            label: '自动升级潜艇并加深度（潜艇号 / 目标深度）',
            unit: '级',
            min: 1,
            max: 50,
          },
          {
            kind: 'switch_text',
            key: 'qtBanNumb',
            textKey: 'qtBanNumbList',
            label: '禁止探险的潜艇号（多个潜艇用 / 隔开）',
          },
        ],
      },
      {
        id: 'qt_shop',
        title: '商店自动购买（19 项可选）',
        fields: [
          { kind: 'chips', key: 'qtExchangeItems', label: '勾选商店自动购买项', chipItems: QT_EXCHANGE_ITEMS },
        ],
      },
      {
        id: 'qt_auto_engine',
        title: '潜艇自动化全套引擎（智能油桶 / 技能装卸合升 / 重置 / 海域与派遣）',
        fields: [
          {
            kind: 'select',
            key: 'qtRunMode',
            label: '潜艇运行模式',
            options: [
              { value: '1', label: '1 - 全自动派遣模式（推荐：自动买零件/碎片、升艇、合装技能、解锁与高海域派遣）' },
              { value: '2', label: '2 - 手动精细规则模式（按下方配置逐项执行）' },
            ],
          },
          { kind: 'switch', key: 'qtUseFreeWrench', label: '使用免费扳手开启智能五油桶', accentGreen: true },
          { kind: 'switch', key: 'qtUsePaidWrench', label: '使用付费扳手开启智能五油桶' },
          { kind: 'number', key: 'qtKeepPaidWrench', label: '保留付费扳手数量', unit: '个', min: 0, max: 9999 },
          {
            kind: 'select',
            key: 'qtOresLength',
            label: '深海订单提交策略',
            options: [
              { value: '0', label: '0 - 不处理订单' },
              { value: '1', label: '1 - 矿石足够即提交（不足刷新）' },
              { value: '2', label: '2 - 满足最低金币/经验/矿石种类门槛才提交' },
            ],
          },
          { kind: 'number', key: 'qtOrderMinCoin', label: '订单最低金币门槛', min: 0, max: 999999 },
          { kind: 'number', key: 'qtOrderMinExp', label: '订单最低经验门槛', min: 0, max: 999999 },
          { kind: 'number', key: 'qtOrderMinOre', label: '订单最少矿石种类数', unit: '种', min: 1, max: 10 },
          { kind: 'number', key: 'qtKeepCoin', label: '解锁潜艇/订单时保留深海金币', min: 0, max: 9999999 },
          { kind: 'switch', key: 'qtAutoResetShip', label: '属性加偏(>5)时消耗改装晶块自动重置潜艇' },
          { kind: 'switch', key: 'qtAutoSkill', label: '碎片满 100 自动合成技能，满 level×50 自动升级（至 10 级）', accentGreen: true },
          { kind: 'switch', key: 'qtAutoInstallSkill', label: '自动卸抵御/掠夺与低级技能，优先装探险/节能/加速', accentGreen: true },
          {
            kind: 'select',
            key: 'qtAutoUnlockArea',
            label: '自动解锁海域条件（需对应地图碎片×10）',
            options: [
              { value: '0', label: '0 - 不自动解锁' },
              { value: '1', label: '1 - 全艇深度达到新海域最低深度即解锁' },
              { value: '2', label: '2 - 全艇深度达到新海域最大深度才解锁' },
            ],
          },
          { kind: 'text', key: 'qtGoodsIds', label: '商店自定义购买 goodsId 列表（逗号分隔，如 1574,1573,2471）', prefix: '详见商品ID' },
          { kind: 'switch', key: 'qtAutoSelectShip', label: '自动筛选可派遣潜艇（勾选后忽略指定潜艇列表）', accentGreen: true },
          { kind: 'number', key: 'qtMinShipDepth', label: '自动筛选潜艇最低有效深度（含探险技能加成）', min: 0, max: 300 },
          { kind: 'text', key: 'qtShipIds', label: '手动指定派出潜艇号（1~15 逗号分隔）', prefix: '例 6,7,8' },
          {
            kind: 'select',
            key: 'qtAutoSelectArea',
            label: '自动选择探险海域策略',
            options: [
              { value: '0', label: '0 - 手动指定探险海域' },
              { value: '1', label: '1 - 能派遣的最高海域' },
              { value: '2', label: '2 - 能挖全矿石的最高海域' },
              { value: '3', label: '3 - 所需库存最少矿石对应海域' },
            ],
          },
          { kind: 'text', key: 'qtAreaIds', label: '手动指定探险海域号（1~10 逗号分隔）', prefix: '例 8,9,10' },
          { kind: 'number', key: 'qtUpgradeShipId', label: '升级潜艇编号（-1=自动选最深未满118潜艇，0=不升级，1~15=指定）', min: -1, max: 15 },
          { kind: 'number', key: 'qtUpgradeDepth', label: '指定潜艇目标探险深度', min: 0, max: 250 },
        ],
      },
    ],
  },
  {
    id: 'Mine',
    label: '矿山',
    groups: [
      {
        id: 'mine_main',
        title: '矿山自动化与矿工装备组套',
        fields: [
          { kind: 'switch', key: 'mineAutoEnable', label: '启用矿山自动巡检与托管', accentGreen: true },
          { kind: 'switch', key: 'mineAutoDispatch', label: '经典矿山 / 梦幻矿山自动派遣矿工', accentGreen: true },
          { kind: 'switch', key: 'mineAutoUpgrade', label: '自动升级矿山、矿洞与矿山仓库' },
          { kind: 'switch', key: 'mineAutoEgg', label: '自动砸开化石蛋', accentGreen: true },
          { kind: 'switch', key: 'mineAutoFurnace', label: '每日免费开启青铜/秘银熔炉', accentGreen: true },
          { kind: 'switch', key: 'mineAutoCooperation', label: '自动参与矿山合作社贡献', accentGreen: true },
          {
            kind: 'switch_num',
            key: 'mineAutoEquipSuit',
            numKey: 'mineEquipSuitCount',
            label: '矿工装备自动组套（目标套数，0=不限按最大部位数自动组套）',
            prefix: '目标',
            unit: '套',
            min: 0,
            max: 999,
          },
          {
            kind: 'chips',
            key: 'mineEquipExcludeQualities',
            label: '装备组套排除品质（勾选品质不参与组套）',
            chipItems: ['优质', '精良', '史诗', '传说', '神话'],
          },
          {
            kind: 'text',
            key: 'mineEquipIgnoreIdx',
            label: '装备组套忽略指定实例号 idx（逗号分隔）',
            prefix: '留空=不忽略',
          },
        ],
      },
    ],
  },
  {
    id: 'LingBao',
    label: '灵宝',
    groups: [
      {
        id: 'lingbao_main',
        title: '灵宝抽奖、分解与守卫装配',
        fields: [
          { kind: 'switch', key: 'lingbaoAutoEnable', label: '启用灵宝自动处理', accentGreen: true },
          { kind: 'switch', key: 'lingbaoAutoLottery', label: '常驻 / 特选灵宝自动免费抽奖', accentGreen: true },
          { kind: 'switch', key: 'lingbaoAutoDecompose', label: '自动分解低星未锁定灵宝为灵粹' },
          { kind: 'switch', key: 'lingbaoKeepLocked', label: '保护已锁定灵宝不被分解', accentGreen: true },
          { kind: 'switch', key: 'lingbaoAutoEquip', label: '自动为守卫替换高星更优灵宝' },
        ],
      },
    ],
  },
  {
    id: 'Family',
    label: '家族',
    groups: [
      {
        id: 'family_tech_beast',
        title: '家族科技升级与神兽材料供奉',
        fields: [
          {
            kind: 'switch_num',
            key: 'familyTechAutoUpgrade',
            numKey: 'familyTechKeepPoints',
            label: '家族科技自动升级（保留科技点下限）',
            prefix: '保留',
            unit: '点',
            min: 0,
            max: 999999,
            accentGreen: true,
          },
          { kind: 'text', key: 'familyTechPriority', label: '优先升级科技（支持 科技名=目标等级，如 远征攻击=30,家族生命=20；留空按序全升）', prefix: '例 远征攻击=30,家族生命' },
          {
            kind: 'switch_num',
            key: 'familyBeastAutoDonate',
            numKey: 'familyBeastKeepCount',
            label: '神兽材料自动供奉（总保留材料数，全部神兽取十位合计）',
            prefix: '总保留',
            unit: '个',
            min: 0,
            max: 999999,
            accentGreen: true,
          },
          { kind: 'number', key: 'familyBeastDonateLimit', label: '供奉总次数上限（-1无限自动限100 / 0不供奉 / 1-999）', unit: '次', min: -1, max: 999 },
          { kind: 'number', key: 'familyBeastStartThreshold', label: '供奉启动门槛（总材料取十位 - 总保留 ≥ 门槛才开始）', unit: '个', min: 0, max: 99999 },
          { kind: 'switch', key: 'familyBeastZhenlingStop', label: '供奉获得真灵后立即停止本轮' },
          { kind: 'text', key: 'familyBeastZhuqueCounts', label: '朱雀供奉次数（魂-牙-羽-血，0=默认10次）', prefix: '例 10-0-5-20' },
          { kind: 'text', key: 'familyBeastQinglongCounts', label: '青龙供奉次数（魂-牙-羽-血）', prefix: '例 10-0-5-20' },
          { kind: 'text', key: 'familyBeastBaihuCounts', label: '白虎供奉次数（魂-牙-羽-血）', prefix: '例 10-0-5-20' },
          { kind: 'text', key: 'familyBeastXuanwuCounts', label: '玄武供奉次数（魂-牙-羽-血）', prefix: '例 10-0-5-20' },
          { kind: 'text', key: 'familyBeastZhuqueKeep', label: '朱雀单材料保留（魂-牙-羽-血）', prefix: '留空=不保留' },
          { kind: 'text', key: 'familyBeastQinglongKeep', label: '青龙单材料保留（魂-牙-羽-血）', prefix: '留空=不保留' },
          { kind: 'text', key: 'familyBeastBaihuKeep', label: '白虎单材料保留（魂-牙-羽-血）', prefix: '留空=不保留' },
          { kind: 'text', key: 'familyBeastXuanwuKeep', label: '玄武单材料保留（魂-牙-羽-血）', prefix: '留空=不保留' },
          { kind: 'number', key: 'familyBeastRoundGap', label: '神兽供奉两轮间隔', unit: '小时', min: 1, max: 168 },
        ],
      },
    ],
  },
  {
    id: 'Activities',
    label: '限时活动',
    groups: [
      {
        id: 'activities_main',
        title: '农场 / 牧场 / 矿山限时活动中心',
        fields: [
          { kind: 'switch', key: 'activityAutoEnable', label: '启用定时自动扫描与领取限时/常驻活动', accentGreen: true },
          { kind: 'switch', key: 'activityAutoLottery', label: '活动免费抽奖自动执行', accentGreen: true },
          { kind: 'switch', key: 'activityAutoExchange', label: '活动积分/代币自动兑换奖励' },
          { kind: 'switch', key: 'activityLastDayOnly', label: '仅活动最后一天执行积分兑换', accentGreen: true },
        ],
      },
    ],
  },
];

/** 牧场 2.0 系统专属设置（统一放在「2.0系统 → 牧场 2.0 → 2.0设置」页面） */
export const RANCH_20_SETTINGS_TABS: SettingTab[] = [
  {
    id: 'Research',
    label: '科研设置',
    groups: [
      {
        id: 'WoResearchBox',
        title: '窝科研设置',
        fields: [
          { kind: 'switch_text', key: 'woResearch', textKey: 'woResearchTarget', label: '自动窝科研（可指定目标动物或留默认）', accentGreen: true },
          { kind: 'switch', key: 'upWoKy', label: '自动升级窝科研' },
        ],
      },
      {
        id: 'PeResearchBox',
        title: '棚科研设置',
        fields: [
          { kind: 'switch_text', key: 'peResearch', textKey: 'peResearchTarget', label: '自动棚科研（可指定目标动物或留默认）', accentGreen: true },
          { kind: 'switch', key: 'upPeKy', label: '自动升级棚科研' },
        ],
      },
    ],
  },
  {
    id: 'HighAinmalsTree',
    label: '大厅 | 大树 | 花园',
    groups: [
      {
        id: 'HighAinmals',
        title: '饲养大厅',
        fields: [
          { kind: 'switch', key: 'autoFeedHigh', label: '自动饲养高级动物', accentGreen: true },
          { kind: 'switch', key: 'autoSaleHigh', label: '自动出售高级动物副产品', accentGreen: true },
          { kind: 'select', key: 'highFeedBuyMode', label: '饲料购买方式', options: opt(['金币购买饲料', '点券购买饲料']) },
          { kind: 'switch', key: 'autoHighTool', label: '自动使用魔力棒（只用于第一个槽）', accentGreen: true },
          { kind: 'switch', key: 'jzBuyTools', label: '金钻购买罐头', accentGreen: true },
        ],
      },
      {
        id: 'Tree',
        title: '栖息大树',
        fields: [
          { kind: 'switch', key: 'autoCallFlyHelp', label: '自动求助最高级飞鸟协助', accentGreen: true },
          { kind: 'switch', key: 'autoSaleFly', label: '自动出售果实', accentGreen: true },
          { kind: 'chips', key: 'birdDispatchRewards', label: '自动派遣哪种奖励的飞鸟觅食', chipItems: BIRD_REWARDS },
          { kind: 'chips', key: 'birdLevelUpRewards', label: '自动升级哪种奖励的飞鸟', chipItems: BIRD_REWARDS },
        ],
      },
      {
        id: 'Sprite',
        title: '精灵花园与表演场',
        fields: [
          { kind: 'switch', key: 'spritePlayGame', label: '自动玩耍和比赛（无法玩耍时才比赛）', accentGreen: true },
          { kind: 'switch', key: 'autoBuyToyJz', label: '自动购买玩具：金钻', accentGreen: true },
          { kind: 'switch', key: 'autoBuyToyJb', label: '自动购买玩具：金币', accentGreen: true },
          { kind: 'switch', key: 'spriteGoldTree', label: '自动收取与升级精灵花园金钻树', accentGreen: true },
          { kind: 'switch', key: 'spriteLordDailyGift', label: '自动领取精灵花园领主每日礼包', accentGreen: true },
          { kind: 'switch', key: 'spritePerformHome', label: '表演场精灵留家自动派遣', accentGreen: true },
          { kind: 'switch', key: 'spritePerformAway', label: '表演场精灵外派派遣' },
          { kind: 'switch', key: 'spritePerformKeepLast', label: '留家精灵演满 3 次保留最后一次收获' },
          {
            kind: 'switch_num',
            key: 'spritePerformAutoPk',
            numKey: 'spritePerformPkMax',
            label: '表演场自动 PK（每日次数上限）',
            prefix: '上限',
            unit: '次',
            min: 1,
            max: 20,
          },
          { kind: 'switch', key: 'spriteSecretBox', label: '自动开启表演场仓库神秘礼盒' },
          { kind: 'switch', key: 'spriteSecretBoxSixOnly', label: '神秘礼盒仅 6 连开' },
          { kind: 'number', key: 'spriteWarehouseUpLv', label: '表演场仓库自动扩容目标等级（0=不扩）', unit: '级', min: 0, max: 50 },
          { kind: 'switch', key: 'spriteAutoSellWarehouse', label: '表演场仓库富余道具自动出售' },
        ],
      },
    ],
  },
  {
    id: 'RanchFamily',
    label: '牧场家族',
    groups: [
      {
        id: 'ranch_family_main',
        title: '牧场家族签到、任务与商店',
        fields: [
          { kind: 'switch', key: 'mcFamilyEnable', label: '启用牧场家族自动托管', accentGreen: true },
          {
            kind: 'select',
            key: 'mcFamilySignMode',
            label: '牧场家族签到方式',
            options: [
              { value: 'normal', label: '普通签到' },
              { value: 'ticket', label: '粮票签到' },
            ],
          },
          { kind: 'switch', key: 'mcFamilyAutoTask', label: '自动完成并领取牧场家族任务奖励', accentGreen: true },
          { kind: 'text', key: 'mcFamilyShopItems', label: '家族商店自动兑换物品名（逗号分隔）', prefix: '如 结义帖,玄铁石' },
          { kind: 'switch', key: 'mcFamilySponsorBox', label: '自动收取精灵表演场赞助箱', accentGreen: true },
        ],
      },
    ],
  },
  {
    id: 'Dreamland',
    label: '老农梦境',
    groups: [
      {
        id: 'dreamland_main',
        title: '老农梦境全自动托管',
        fields: [
          { kind: 'switch', key: 'dreamlandEnable', label: '启用老农梦境自动巡检', accentGreen: true },
          { kind: 'switch', key: 'dreamlandAutoGift', label: '自动领取每日礼包、森林/丰收礼与任务奖励', accentGreen: true },
          { kind: 'switch', key: 'dreamlandAutoUpgrade', label: '自动升级大殿、军营与学院建筑' },
          { kind: 'switch', key: 'dreamlandAutoStudy', label: '自动研习兵法与学院课程' },
          { kind: 'switch', key: 'dreamlandAutoForge', label: '自动锻造装备与自动补兵' },
          { kind: 'switch', key: 'dreamlandAutoArena', label: '自动挑战老农梦境竞技场' },
        ],
      },
    ],
  },
];
