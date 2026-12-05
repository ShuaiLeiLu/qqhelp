/**
 * 选项模型 —— 逐项对照原软件 TNCOptionForm / TMCOptionForm / 全局设置。
 * 默认值照抄原 DFM（Text/Value 属性），不增不改。
 * 证据: docs/QQ农牧助手_逆向分析与网页开发文档.md §7.2 §7.3 §10
 */

/** 农场设置（TNCOptionForm） */
export interface FarmOptions {
  // 普通农地 GroupBox_Farm
  refreshMyFarm: boolean;          // 每[N]分钟刷新我的农场（防掉线）
  refreshMyFarmMinutes: number;    // 默认 30，Max 120，Min 1
  myHelp: boolean;                 // 帮助（农场侧）
  openLand: boolean;               // 开地（普通）
  openRedLand: boolean;            // 红土地
  openBlackLand: boolean;          // 黑土地
  openGlodLand: boolean;           // 金土地
  openPurpleLand: boolean;         // 紫晶地
  openBlueLand: boolean;           // 蓝晶地
  openBlackGoldLand: boolean;      // 黑晶地
  openViPLand: boolean;            // VIP土地
  fertilizeRule: FertilizeRule;    // 施肥规则 AutoToolCmb（不施肥/普通化肥/高级化肥…）
  fertilizeFirst: boolean;         // 优先施肥（NCToolFirst/FirstToolBox）
  fishFoodRule: FishFoodRule;      // 鱼食规则 AutoFishToolCmb（不喂食…）
  autoUpgradeLevel: number;        // 自动升级（AutoUpgradeText + ScroungeDelayClick）
  autoFreshExpOnly: boolean;       // 挖地后刷经验(刷完按设置播种)
  autoFreshExp: boolean;           // 每天自动刷经验（最后一块地只种牧草）
  noHarvest: boolean;              // 延迟[N]分钟收获(适合小号)
  noHarvestMinutes: number;        // 默认 30，Max 2880，Min 1
  useDqTool: boolean;              // 使用点券工具
  useDqFish: boolean;              // 使用点券鱼食
  // 许愿树 GroupBox_WishTree
  wishGift: WishGift;              // WishGiftBox（优先化肥/高级化肥/…）
  noMakeWish: boolean;             // 不许愿
  noToSelfWish: boolean;           // 不给自己许愿
  noAllStars: boolean;             // 不摘星
  wishPool: WishPool;              // WishPoolEdt（优先许愿余下进阶/…）
  // 蜂巢 GroupBox_Hive
  autoHiveUpgrade: boolean;        // 升级蜂巢到[N]级
  autoHiveUpgradeLevel: number;    // 默认 2，Max 25
  autoFeedHive: boolean;           // 自动喂（花粉）
  noPayFeed: boolean;              // 付费喂
  noPayFeedButFree: boolean;       // 只喂免费的
  autoSellHoney: SellHoney;        // AutoSellHoneyBox（保留/卖出）
}

export type FertilizeRule = 'none' | 'normal' | 'high' | 'speed' | 'super';   // 不施肥/普通/高级/…
export type FishFoodRule = 'none' | 'normal' | 'high';                        // 不喂食/…
export type WishGift = 'fertilizerFirst' | 'highFertilizer' | 'money' | 'exp' | 'other';
export type WishPool = 'restFirst' | 'allWish' | 'selfFirst' | 'none';
export type SellHoney = 'keep' | 'sell';

/** 牧场设置（TMCOptionForm） */
export interface RanchOptions {
  // 我的牧场 MyPasture
  refreshMyPasture: boolean;       // 每[N]分钟刷新我的牧场（防掉线）
  refreshMyPastureMinutes: number; // 默认 30，30..120
  myHelp: boolean;                 // 自动打蚊子和收集便便（我的）
  upWo: boolean;                   // 自动升级窝
  upPe: boolean;                   // 自动升级棚
  myPost: boolean;                 // 赶动物生产
  autoBuyFood: boolean;            // 当牧草小于[N]棵时加满
  autoBuyFoodLow: number;          // 默认 100，10..6600，步长 10
  autoBuy: boolean;                // 牧草不足花钱购买
  useTool: boolean;                // 可赶产前智能喂罐头立即赶产收获
  autoFreshExp: boolean;           // 每天自动刷经验（窝动物刷肉鸡）
  autoFreshExpOnly: boolean;       // 收获动物后刷经验(刷完按设置放养)
  closeLoginSign: boolean;         // 关闭自动签到
  noHarvest: boolean;              // 延迟[N]分钟收获副产品(适合小号)
  noHarvestMinutes: number;        // 默认 30，1..120
  noMcFullBag: boolean;            // 不开福袋
  autoXunBao: boolean;             // 自动寻宝
  // 好友牧场 FriendPasture
  helpScanMinutes: number;         // [N]分钟刷新可偷、可打蚊子列表（小手）
  friendHelp: boolean;             // 自动打蚊子和收集便便（好友）
  lowLevel: boolean;               // 不扫描等级低于[N]级的好友
  lowLevelValue: number;           // 默认 0
  scroungeDelay: boolean;          // 偷取延时
  scroungeDelayLow: number;        // 默认 100 毫秒
  scroungeDelayHigh: number;       // 毫秒上限
  friendPost: boolean;             // 好友赶产
  fullPost: boolean;               // 满产赶
  autoFeed: boolean;               // 自动喂
  noScrounge: boolean;             // 不偷
  isHunter: boolean;               //  Hunter 模式
  // 动物选择（Animals / HouseWo / HousePe）
  woSelect: WoSelect;              // WoBag/WoBagFirst/TopLevel/TopMoney/TopExp
  peSelect: PeSelect;              // 棚动物策略
  woBagFirst: boolean;             // 背包优先
}

export type WoSelect = 'bagFirst' | 'topLevel' | 'topMoney' | 'topExp' | 'bag';
export type PeSelect = 'topLevel' | 'topMoney' | 'topExp' | 'bag';

/** 全局/系统（主窗体 + 关闭提示 + 登录） */
export interface GlobalOptions {
  autoWorkAfterLogin: boolean;     // 登录后自动工作（AutoWork）
  loginFarm: boolean;              // NC 农场
  loginRanch: boolean;             // MC 牧场
  safeMode: boolean;               // 安全模式不监控成熟倒计时，防止被检测
  serverTimeSync: boolean;         // 自动校验服务器时间
  bossKey: string | null;          // 老板键（THotKeyForm，如 Ctrl+Alt+Q）
  autoShutdownSeconds: number;     // 自动关机倒计时秒（CloseTipsFrm）
  antiFreqGuard: boolean;          // 操作频率过快保护（防降级自动退出）
}

export const FARM_DEFAULTS: FarmOptions = {
  refreshMyFarm: true, refreshMyFarmMinutes: 30,
  myHelp: false,
  openLand: true, openRedLand: false, openBlackLand: false, openGlodLand: false,
  openPurpleLand: false, openBlueLand: false, openBlackGoldLand: false, openViPLand: false,
  fertilizeRule: 'none', fertilizeFirst: false,
  fishFoodRule: 'none',
  autoUpgradeLevel: 0,
  autoFreshExpOnly: false, autoFreshExp: false,
  noHarvest: false, noHarvestMinutes: 30,
  useDqTool: false, useDqFish: false,
  wishGift: 'fertilizerFirst', noMakeWish: false, noToSelfWish: false, noAllStars: false,
  wishPool: 'restFirst',
  autoHiveUpgrade: false, autoHiveUpgradeLevel: 2,
  autoFeedHive: false, noPayFeed: false, noPayFeedButFree: true,
  autoSellHoney: 'keep',
};

export const RANCH_DEFAULTS: RanchOptions = {
  refreshMyPasture: true, refreshMyPastureMinutes: 30,
  myHelp: false, upWo: false, upPe: false, myPost: false,
  autoBuyFood: false, autoBuyFoodLow: 100, autoBuy: false,
  useTool: false,
  autoFreshExp: false, autoFreshExpOnly: false,
  closeLoginSign: false,
  noHarvest: false, noHarvestMinutes: 30,
  noMcFullBag: false, autoXunBao: false,
  helpScanMinutes: 30, friendHelp: false,
  lowLevel: false, lowLevelValue: 0,
  scroungeDelay: false, scroungeDelayLow: 100, scroungeDelayHigh: 300,
  friendPost: false, fullPost: false, autoFeed: false, noScrounge: false, isHunter: false,
  woSelect: 'bagFirst', peSelect: 'topLevel', woBagFirst: true,
};

export const GLOBAL_DEFAULTS: GlobalOptions = {
  autoWorkAfterLogin: true,
  loginFarm: true, loginRanch: true,
  safeMode: false, serverTimeSync: true,
  bossKey: null, autoShutdownSeconds: 0,
  antiFreqGuard: true,
};

/** 合并默认值与存储值（损坏/缺键回退默认 —— 对应"配置文件损坏，重新初始化配置"） */
export function mergeOptions<T extends object>(defaults: T, stored?: Partial<T> | null): T {
  if (!stored || typeof stored !== 'object') return { ...defaults };
  const out = { ...defaults } as T;
  for (const k of Object.keys(defaults) as (keyof T)[]) {
    const v = (stored as Record<string, unknown>)[k as string];
    if (v !== undefined && v !== null && typeof v === typeof defaults[k]) {
      (out as Record<string, unknown>)[k as string] = v;
    }
  }
  return out;
}