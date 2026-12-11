import { execFileSync } from 'node:child_process';
import { readdirSync, readFileSync, writeFileSync } from 'node:fs';
import { dirname, join, relative, resolve } from 'node:path';
import { fileURLToPath } from 'node:url';
import ts from 'typescript';
import { replaceRanchAudit } from './ranch-audit-section.mjs';

const repo = resolve(dirname(fileURLToPath(import.meta.url)), '../../..');
const config = join(repo, 'web/backend/src/config.ts');
const schema = join(repo, 'web/frontend/src/data/settingsSchema.ts');
const workers = join(repo, 'web/backend/src/workers');
const report = join(repo, 'docs/QQHelper_1547_Option_Audit.md');
const catalog = JSON.parse(execFileSync(process.execPath, [join(repo, 'tools/qqhelper-dfm-inventory.mjs'), '--json'], {
  encoding: 'utf8', maxBuffer: 8 * 1024 * 1024,
}));

// 仅登记已通过 DFM 或对应源码字段确认的异名，其他相似名称留给人工核查。
const sharedSystemAliases = {
  OneKeySet: 'oneKeyPreset', ScanFriendEdt: 'scanFriendEvery',
  ScanFriendRestL: 'scanFriendRestLow', ScanFriendRestH: 'scanFriendRestHigh',
  ScanFriendDelayL: 'scanFriendDelayLow', ScanFriendDelayH: 'scanFriendDelayHigh',
};
const checkedControls = {
  farm: {
    RefreshMyFarm: '0x766b1e 检查农场定时刷新开关，0x766b3a 读取分钟数，乘 60000 后设置主窗体 +0x414 的定时器',
    AutoFreshExp: '0x766a6c 登录、0x732898 分时读取 AutoNCFreshExp，启用时按每日规则选择地块',
    AutoFreshExpOnly: '0x6fb7df、0x6fbdb8 读取 AutoNCFreshExpOnly；普通地、VIP 地进入逐地训练，0x7075b9 区分传入地号与自动选地',
    ShangGong: '[识别第 31 槽神像后读取上贡总开关](../_decomp/functions/0x6f1c78.c#L63)，键名位于 0x6f1ec4',
    OnlyXianHuang: '[选中后匹配仙皇 92004](../_decomp/functions/0x6f1c78.c#L77)，与土地公选项可同时启用',
    OnlyTuDiGong: '[选中后匹配土地公 92002](../_decomp/functions/0x6f1c78.c#L83)，两个筛选均关闭时接受全部四种已识别神像',
    NoFish: '0x6ef771 开启时退出好友取鱼，0x6f375b 在鱼塘到期检查中也跳过候选。',
    OnlyDQFish: '0x6ef848 和 0x6f381c 在开关启用时检查鱼种目录 +0x64 的点券标记；[网页取鱼及到期筛选共用资格判断](../web/backend/src/workers/modules/fishHarvest.ts#L87)。',
    MyHelp: '[自家自动照料先读取 MyHelp](../_decomp/functions/0x6eda1c.c#L61)，按普通地的草、虫、缺水状态分别组批。零经验好友数大于三时采用提前结束分支。见[自家与好友照料](QQHelper_1547_Function_Parity.md#逐项验收)。',
    FriendHelp: '[好友分支独立读取 FriendHelp，随后检查帮忙经验上限](../_decomp/functions/0x6eda1c.c#L73)。除虫与浇水前再次检查上限，普通地按原地号组批。见[自家与好友照料](QQHelper_1547_Function_Parity.md#逐项验收)。',
    NoScrounge: '[普通偷取调度读取 NCNoScrounge](../_decomp/functions/0x6f2e74.c#L155)。禁普通偷取时，0x6ee42e 仍独立检查节气开关、三次上限和本周种子选项。[网页普通与节气筛选](../web/backend/src/workers/modules/friendCrops.ts#L112)。',
    LowLevel: '[首次翻阅在批次休息后检查等级，等于门槛时继续](../_decomp/functions/0x6fdffc.c#L189)，[到期选择也跳过低于门槛的好友](../_decomp/functions/0x6f2e74.c#L131)。网页首次翻阅与到期选择使用严格小于判断。',
    ScanFriendRest: '[首次翻阅检查批次计数，等待后再判断好友等级](../_decomp/functions/0x6fdffc.c#L121)。[网页按固定下限 15 秒、上限不含端点取整秒](../web/backend/src/workers/modules/desktopFriendPacing.ts)。',
    ScroungeDelay: '0x6ef9f0–0x6efa37 在好友批量偷取前执行等待，取 100 加 Random(上限减 100) 毫秒。[网页在批量提交前读取开关](../web/backend/src/workers/farmEngine.ts#L1693)。',
    HelpScan: '0x769bf1 到期先推进时钟，再检查休息、档位、帮助上限及开关。[网页周期小手](../web/backend/src/workers/farmEngine.ts#L1507)独立于首次翻阅。',
    AutoBad: '0x6ef33b 在 AutoBad 开启时进入放草；0x6f3c54–0x6f3d06 检查余量、白名单，再取首块合格普通地。[动作 251 的余量回包](../_decomp/functions/0x6d2aac.c#L3371)。',
    NoRedLand: '[红土地 bitmap2=1 的排除先于作物优先条件](../_decomp/functions/0x6eded0.c#L47)',
    AlwaysDQ: '[点券作物按目录标志放行](../_decomp/functions/0x6eded0.c#L78)',
    Always20: '[两个目录标志任一成立即放行](../_decomp/functions/0x6eded0.c#L85)',
    AlwaysGrass: '[读取开关后又独立放行编号 40](../_decomp/functions/0x6eded0.c#L92)，两种勾选状态均保留牧草优先规则',
    NOStealByValue: '[开关启用时比较目录售价，等于门槛即放行](../_decomp/functions/0x6eded0.c#L116)',
    isDog: '[价值门槛关闭时才检查是否有喂饱的狗](../_decomp/functions/0x6eded0.c#L103)，不覆盖先前已放行的作物',
    NCWhiteNoHelp: '0x6ee589 读取开关，启用且好友匹配白名单时跳过帮助',
    NCWhiteNOBad: '0x6f3c6c 开启时检查同一白名单，匹配后提前返回放杂草流程',
    NCWhiteNoScrounge: '[开关开启后调用 0x6f1f18 检查白名单](../_decomp/functions/0x6f2e74.c#L110)，匹配后退出；鱼塘路径 0x6f3725 也读取同一键',
    UseDQTool: '0x768dc8 读取开关，关闭时跳过点券肥巡检；普通肥使用先前独立分支。见[菜地施肥](../web/backend/src/workers/modules/desktopFarmFertilizer.ts#L106)',
    AutoAcceptFriends: '[原版先检查 AutoAcceptFriends，再检查好友数量及入站申请](../_decomp/functions/0x7400f4.c#L71)',
    RestDelay: '0x766c34 检查 WorkRest，0x761acb 与 0x761b4f 分别读取 WorkTime、RestTime；[网页按当前场景独立计算下个切换时点](../web/backend/src/workers/scheduler.ts#L2959)',
    CheckServerTime: '[农场加载时读取 CheckTime](../_decomp/functions/0x670830.c#L1643)，0x66d660–0x66d667 保存开关。主窗体在 0x75dce0 设固定两小时间隔，网页按此周期调度；全局首页取时是网页扩展。',
    WorkUntil: '[加载农场设置时读取 WorkUntil，若仅本次有效则显示为关闭](../_decomp/functions/0x670830.c#L1666)。保存时在 0x66d7cd / 0x66d7ef 启停共享定时器。[网页计时到期停止当前账号工作](../web/backend/src/workers/scheduler.ts#L2935)，原版到期动作可退出程序或关闭电脑。',
    OnlyOneTime: '[加载原版设置时，勾选仅本次有效会清除定时结束复选框](../_decomp/functions/0x670830.c#L1665)；网页在打开设置时按此规则显示',
    AutoBuy25Tool: '[原版先检查开关，再比较高速肥库存与门槛](../_decomp/functions/0x70ab18.c#L70)，不足时购买一个 9107 礼包',
    AutoBuy25FishTool: '[原版先检查开关，再比较高级鱼食库存与门槛](../_decomp/functions/0x7322a8.c#L70)，不足时购买一个 9201 礼包',
    AutoExchangeDQ: '[点券低于设定值乘以一千万时按所选档位兑换](../_decomp/functions/0x70b704.c#L67)',
    AutoYearTool: '[符合会员条件时，自动入口读取开关，按 99999 与普通肥总库存的差额领取](../_decomp/functions/0x705280.c#L69)',
    BeikeExchangeYouji: '[开启后读取贝壳商店并筛选有机肥](../_decomp/functions/0x74ca24.c#L78)',
    AutoFuse: '[原版工作台刷新后按开关调用提取例程](../_decomp/functions/0x715b10.c#L241)',
    AutoSaleFuse: '[独立读取出售开关与保留量](../_decomp/functions/0x715b10.c#L248)，[差额小于 1 时返回](../_decomp/functions/0x721088.c#L58)',
    AutoSaleSeeds: '[原版种子出售读取 SeedsAutoSale](../_decomp/functions/0x708870.c#L58)，0x7088ab 检查开关，随后读取 NC.SeedsSale 品种名单',
    AutoSaleFishes: '0x70f9ec 读取 AutoSaleFishes，关闭时跳过成鱼出售',
    NOFullBag: '农场登录 0x766927、分时 0x7327ae 均在未勾选时派发农场福袋',
    AutoMagicPool: '[首页检查魔法池自动处理开关](../_decomp/functions/0x7297d8.c#L139)',
    MPOpenLand: '[开垦判断](../_decomp/functions/0x7297d8.c#L165)',
    MPUpgradeLand: '[第一组升级](../_decomp/functions/0x726050.c#L179)和[第二组升级](../_decomp/functions/0x726050.c#L221)都读取该开关',
    MPAutoPlant: '[常规自动播种分支](../_decomp/functions/0x7297d8.c#L597)',
    MPOnlyBag: '[只用库存种子的判断](../_decomp/functions/0x7297d8.c#L593)',
    MPDestinyFirst: '[优先播种天命种子](../_decomp/functions/0x7297d8.c#L471)',
    MPSpeedFirst: '[天命分支后处理速度种子](../_decomp/functions/0x7297d8.c#L536)',
    MPUseTool: '[守卫使用经验果的判断](../_decomp/functions/0x7297d8.c#L303)',
    MPAddFood: '[魔法池补充体力判断](../_decomp/functions/0x7297d8.c#L240)',
    MPAutoPK: '[竞技场的自动匹配挑战](../_decomp/functions/0x72d6d0.c#L139)',
    AutoMPTower: '[通天塔自动工作开关](../_decomp/functions/0x732d28.c#L82)',
    AutoDown5: '[指定楼层降五层](../_decomp/functions/0x732d28.c#L179)',
    AutoDown5Blood: '[战斗损血触发降层](../_decomp/functions/0x733410.c#L556)',
    MPTowerNOFeed: '[刷塔期间补体力的开关](../_decomp/functions/0x732d28.c#L189)',
    OnlyBoss: '[打完首领后的上楼判断](../_decomp/functions/0x735ce8.c#L48)',
    MPNOUP: '[退出时跳过守卫重新上阵魔法池](../_decomp/functions/0x7359cc.c#L107)',
    NOZhuZao: '[每日免费铸造后才检查是否继续铸造](../_decomp/functions/0x7551b8.c#L120)',
    AutoHBOrderCommit: '0x7424a4、0x7425e8、0x742730 检查特殊订单自动提交',
    AutoHBCommitLastDay: '0x741f72、0x7421b8 将最后一天开关与活动结束时间条件合并',
    HBOrderLastOne: '0x74231f 检查普通订单数量尾数筛选开关',
    HBOrderSunRadio: '0x742380 检查普通订单阳光比值开关',
    HBTodayOrderLimit: '0x741f8f 检查当天完成单数上限',
    HBOrderExcept: '0x742406 检查存在特殊订单时是否允许交普通订单',
    HBSPOrderMust: '0x74203c、0x7422b5 检查特殊订单对周积分上限的例外',
    HBWishSkill: '0x74493f 检查节气祝福自动升级开关',
    HBOnlyWedGift: '[领奖前读取仅周三领取开关](../_decomp/functions/0x743860.c#L84)',
    HBAutoShopBuy: '[节气商店读取自动购买开关](../_decomp/functions/0x743cfc.c#L114)',
    HBFirstSeed: '[普通地优先品种](../_decomp/functions/0x6fa518.c#L47)与[时光地优先品种](../_decomp/functions/0x74792c.c#L46)',
    HBOnlyWeekSeed: '[好友节气作物的本周品种筛选](../_decomp/functions/0x6eded0.c#L68)',
    QTAuto: '[首页自动处理开关](../_decomp/functions/0x73a8b0.c#L219)，0x73bccb 在潜艇调度入口再次读取',
    QTAutoOil: '0x73bba0 缺油时检查是否允许用付费扳手，[免费与付费库存分支](QQHelper_1547_Function_Parity.md#desktop-deepsea-fuel-cache)',
    QTAutoGo: '0x73bd7b 检查出航开关，[网页派遣条件](../web/backend/src/workers/modules/deepSea.ts#L422)',
    QTAutoOrder: '0x73d1c1、0x73da95 分别检查自动订单开关',
    QTAutoUnlockQT: '[解锁潜艇前读取开关](../_decomp/functions/0x73e45c.c#L63)',
    QTAutoUnlockOrder: '[解锁订单槽前读取开关](../_decomp/functions/0x73e770.c#L63)',
    QTAutoOrderLow: '0x73db15、0x740063 读取矿石数量门槛，[网页订单筛选](../web/backend/src/workers/modules/deepSea.ts#L590)',
    QTAutoLevelUpDeep: '0x73bcfe 检查自动升级深度开关，[网页升级条件](../web/backend/src/workers/modules/deepSea.ts#L173)',
    QTAutoLevelUpNumb: '0x73bd2b 读取升级用艇号，[网页目标艇号](../web/backend/src/workers/modules/deepSea.ts#L171)',
    QTAutoLevelUpToDeep: '0x73bd16 读取升级目标深度，[网页目标深度](../web/backend/src/workers/modules/deepSea.ts#L172)',
    QTBanNumb: '0x73ba53 开启后检查禁用艇号，[网页派遣名单](../web/backend/src/workers/modules/deepSea.ts#L427)',
    AutoCommitFlyID: '[奖励编号 39、6、30 与七种模式；第七种直接通过](../_decomp/functions/0x716a58.c#L38)',
    NOWorkOrder: '[奖励模式通过后，仅六档及以上检查高品质订单标记](../_decomp/functions/0x716a58.c#L77)',
    AutoUseFlyTool: '0x714f84 检查自动交单用卡开关，[网页提交冷却处理](../web/backend/src/workers/modules/transportOrders.ts#L316)',
    AutoUseFlyToolEdt: '0x71513b 读取交单卡种选项计算可用卡数，[网页免费与付费库存](../web/backend/src/workers/modules/transportOrders.ts#L316)',
    AutoFreshFlyEdt: '0x714ea3 读取换单加速模式，非零跳过，[网页换单冷却处理](../web/backend/src/workers/modules/transportOrders.ts#L317)',
    AutoWorkUpgrade: '0x7110fd 检查自动升级，0x711122 读取目标等级',
    AutoWorkRecipe: '0x711708 检查自动加工，关闭后退出本次加工分支',
    AutoSaleRecipe: '[成品数量减去保留量后调用出售](../_decomp/functions/0x714080.c#L104)',
    WorkUseCDTool: '[冷却中检查开关、状态和剩余次数](../_decomp/functions/0x7114fc.c#L56)',
    NOPayWorkTool: '[开启时把付费库存计入可用冷却剂](../_decomp/functions/0x7149f8.c#L85)',
    ForZJOrder: '[备货模式检查洲际开关及已加载订单数](../_decomp/functions/0x716f94.c#L33)',
    AutoCommit1: '[村订单，档位 1](../_decomp/functions/0x716f94.c#L49)',
    AutoCommit24: '[固定订单，档位 2](../_decomp/functions/0x716f94.c#L56) 与[档位 4](../_decomp/functions/0x716f94.c#L70)共用此开关',
    AutoCommit3: '[区订单，档位 3](../_decomp/functions/0x716f94.c#L63)',
    AutoCommit5: '[市订单，档位 5](../_decomp/functions/0x716f94.c#L77)',
    AutoCommit6: '[省订单，档位 6](../_decomp/functions/0x716f94.c#L84)',
    AutoCommit7: '[国家订单，档位 7](../_decomp/functions/0x716f94.c#L91)',
    AutoCommit8: '[洲际订单，档位 8](../_decomp/functions/0x716f94.c#L98)',
    NOMakeWish: '[自家首页读取开关后决定是否创建新愿望](../_decomp/functions/0x6f568c.c#L449)，[网页创建条件](../web/backend/src/workers/modules/wishTree.ts#L320)',
    NOToSelfWish: '[新愿望成功后决定是否立即自祝](../_decomp/functions/0x6f6c24.c#L85)，0x7685f4 起的定时自祝亦检查该项',
    NOAllStars: '0x76853c 读取魔法棒开关，[网页按活动状态和魔法棒库存选择摘星方式](../web/backend/src/workers/modules/wishTree.ts#L188)',
    NOWish: '0x6eea06、0x6fee32 读取好友祝福开关，勾选时跳过祝福；[网页好友祝福条件](../web/backend/src/workers/farmEngine.ts#L787)',
    AutoFreshTimeExpOnly: '[开关装入 +6](../_decomp/functions/0x655150.c#L22)，[自动训练检查当日上限并保存原始地号](../_decomp/functions/0x74b304.c#L41)',
    TimeAutoTool: '[开关装入 +10](../_decomp/functions/0x655150.c#L30)，[节气末段施肥与独立的任务施肥](QQHelper_1547_Function_Parity.md#desktop-time-farm-task-fertilizer)',
    AutoTimeLimitedSeed: '[限时种子开关 +5](../_decomp/functions/0x655150.c#L20)，[选种分支](../_decomp/functions/0x748d70.c#L163)',
    TimeOnlyTopLand: '[选地开关 +0xb](../_decomp/functions/0x655150.c#L32)，[候选地块筛选](../_decomp/functions/0x748d70.c#L319)',
    AutoTimeFriend: '[赠礼总开关 +8](../_decomp/functions/0x655150.c#L26)，[关闭后退出](../_decomp/functions/0x752694.c#L120)',
    TimeStopGift: '[访客五次赠礼开关 +7](../_decomp/functions/0x655150.c#L24)，[关闭且次数低于五时退出心愿赠礼](../_decomp/functions/0x752694.c#L126)',
    TimeOnlyInRoom: '[仅住店开关 +9](../_decomp/functions/0x655150.c#L28)，[关闭才进入非住客分支](../_decomp/functions/0x752694.c#L405)',
    OpenTimeLand: '[读取扩地开关至 +4](../_decomp/functions/0x655150.c#L18)，[关闭时跳过扩地报价](../_decomp/functions/0x74a6d0.c#L88)',
    Open1Land: '[读取一级开关至 +0xc](../_decomp/functions/0x655150.c#L34)，[筛选 target=1](../_decomp/functions/0x753e94.c#L294)',
    Open2Land: '[读取二级开关至 +0xd](../_decomp/functions/0x655150.c#L36)，[筛选 target=2](../_decomp/functions/0x753e94.c#L241)',
    Open3Land: '[读取三级开关至 +0xe](../_decomp/functions/0x655150.c#L38)，[筛选 target=4](../_decomp/functions/0x753e94.c#L188)',
    Open4Land: '[读取四级开关至 +0xf](../_decomp/functions/0x655150.c#L40)，[筛选 target=8](../_decomp/functions/0x753e94.c#L135)',
    OpenVIPLand: '[控制已有 VIP 地升级](../_decomp/functions/0x72c294.c#L81)，[按会员容量扩建](../_decomp/functions/0x72c644.c#L79)独立执行',
    OpenLand: '[开地前检查地块数量并查询条件](../_decomp/functions/0x700b90.c#L81)，网页在 24 块时切换到经验门槛，30 块时停止查询',
    OpenRedLand: '[红地等级、数量、报价和确认](../_decomp/functions/0x7010d0.c#L68)',
    OpenBlackLand: '[黑地检查 40 级与红地数量](../_decomp/functions/0x704d7c.c#L74)，网页按等级、地色与报价确认',
    OpenGlodLand: '[金地检查等级与土地颜色](../_decomp/functions/0x706ee8.c#L74)，网页按等级、地色与报价确认',
    OpenPurpleLand: '[紫晶地统计土地颜色后查询](../_decomp/functions/0x70bc58.c#L71)，网页按等级、地色与报价确认',
    OpenBlueLand: '[蓝晶地先查询再确认](../_decomp/functions/0x7212c4.c#L64)，网页按 op=0、1 查询及确认',
    OpenBlackGoldLand: '[黑晶地先查询再确认](../_decomp/functions/0x7215e8.c#L63)，网页按 op=0、1 查询及确认',
    NOPayFeed: '0x70c1da–0x70c219 优先比较免费与付费花粉合计，[桌面花粉选择](../web/backend/src/workers/modules/hive.ts#L97)',
    NOPayFeedButFree: '0x70c225–0x70c264 先要求免费花粉大于零，再比较两类合计，[桌面花粉选择](../web/backend/src/workers/modules/hive.ts#L97)',
    AutoFeedHive: '0x70c28b–0x70c2af 未选中花粉时读取金币开关，[桌面金币选择](../web/backend/src/workers/modules/hive.ts#L98)',
    AutoHiveUpgrade: '0x70d72f 读取升级开关，随后读取目标等级，[桌面升级循环](../web/backend/src/workers/modules/hive.ts#L211)',
    XTSaleMoney: '0x71b70e 拼接货架号与 .XTSaleMoney，对应逐格 enabled',
    XTAutoAD: '0x71c7d0 拼接货架号与 .XTAutoAD，对应逐格 advertise',
    XTLevelUpShelf: '[逐格升级开关](../_decomp/functions/0x71d180.c#L74)，对应逐格 upgrade',
    XTLevelUpQuality: '[15 级普通货架的品质开关](../_decomp/functions/0x71d180.c#L102)，对应逐格 upgradeQuality',
    BuyFromFri: '[小摊首页派发好友扫描](../_decomp/functions/0x71a284.c#L649)',
    BuyFromAD: '[广告购买及最低库存开关](../_decomp/functions/0x6ff420.c#L224)',
    BuyFriMoneyType: '[好友货架币种](../_decomp/functions/0x71db40.c#L174)',
    BuyFriCropType: '[好友货架选果方式](../_decomp/functions/0x71db40.c#L183)',
    BuyADMoneyType: '[广告货架币种](../_decomp/functions/0x71db40.c#L216)',
    XTBuyOrder: '[订单缺果分支](../_decomp/functions/0x71db40.c#L227)',
    XTBuyWork: '[加工缺果分支](../_decomp/functions/0x71db40.c#L246)',
    XTBuyLeast: '[最低库存分支](../_decomp/functions/0x71db40.c#L265)',
    AutoSaleNPC: '[NPC 收购开关](../_decomp/functions/0x71a284.c#L439)',
    XTNOFull: '[库存足量分支](../_decomp/functions/0x71a284.c#L443)',
    JZExchange: '[贡献兑换开关及每日上限](../_decomp/functions/0x7381d4.c#L89)',
    AutoJoinFamily: '[原版申请开关](../_decomp/functions/0x737094.c#L121)',
    AutoOutFamily: '[原版成员清理开关](../_decomp/functions/0x737094.c#L235)',
    AutoAcceptFamily: '[原版申请审批开关](../_decomp/functions/0x737094.c#L242)',
    AutoFamilySignJS: '[家族签到检查两个开关](../_decomp/functions/0x737808.c#L53)',
    CloseLoginSign: '[农场读取并反转 NCLoginSign](../_decomp/functions/0x670830.c#L109)',
    NOHarvest: '[普通地延迟判断](../_decomp/functions/0x709284.c#L96)',
    AutoBuyFish: '[自动放养开关和容量判断](../_decomp/functions/0x7037b8.c#L94)',
    MustDouble: '0x702f9f 调用[自动配对](../_decomp/functions/0x718d50.c)',
    LevelUpPool: '0x702f25 调用[常规升级](../_decomp/functions/0x719df0.c)',
    NOHarvestFish: '[稀有鱼过滤](../_decomp/functions/0x7037b8.c#L333)',
  },
  ranch: {
    RefreshMyPasture: '0x7675f0 检查开关后设置主窗体 +0x46c 的定时器。已安装的刷新按原间隔运行；[回调按当前分钟数判断操作频率](QQHelper_1547_Ranch_Parity.md#牧场防掉线刷新与设置保存)。',
    MyPost: '0x6a229e 在自家牧场工作中检查 MyPost，满足赶产条件时派发；网页按首个可赶产动物判断',
    UseTool: '维护计时器 0x769db6 读取 MCUseTool，0x769ecf 喂食；[独立时钟与回读](QQHelper_1547_Function_Parity.md#desktop-ranch-can-clock)',
    MyHelp: '[自家清理读取 MyMCHelp，关闭即返回](../_decomp/functions/0x69b2a0.c#L69)',
    FriendHelp: '[好友清理独立读取 MCFriendHelp，随后判断白名单](../_decomp/functions/0x69b2a0.c#L80)',
    LowLevel: '[首次翻阅读取 MCLowLevel，等级等于门槛时可继续](../_decomp/functions/0x6a5e20.c#L142)',
    ScanFriendRest: '[首次翻阅先按人数休息，再检查等级](../_decomp/functions/0x6a5e20.c#L120)',
    ScroungeDelay: '[窗体保存牧场偷取延时；已追踪的普通偷取链没有读取这个开关](QQHelper_1547_Function_Parity.md#desktop-friend-scan-settings-import)',
    isHunter: '0x69b918–0x69b92d 在守卫打击时间非零时跳过偷取；[定时补草另查守卫名称](QQHelper_1547_Function_Parity.md#desktop-ranch-cached-feed)',
    HelpScan: '[周期到点推进时钟，再按休息、档位、上限和 MCHelpScan 判断](QQHelper_1547_Function_Parity.md#desktop-ranch-periodic-small-hand)',
    FriendPost: '0x69b9c8 读取 FriendPost，关闭时绕过普通赶产；[定时赶产另走缓存分支](QQHelper_1547_Function_Parity.md#desktop-ranch-cached-whitelist-post)',
    FullPost: '0x69b9da 检查打蚊经验上限，已满时 0x69b9f2 才读取 FullPost。普通好友仍须开启赶产。',
    AutoFeed: '[定时补草在 0x69eba2 读取 AutoFeed，提交后回读好友牧场](QQHelper_1547_Function_Parity.md#desktop-ranch-cached-feed)',
    NoScrounge: '0x69b8d5–0x69b8e1 检查 MCNoScrounge，开启时跳过普通偷取并继续判断帮忙',
    MCWhiteNoHelp: '[清理的白名单门槛](../_decomp/functions/0x69b2a0.c#L88)，[定时赶产的白名单例外](QQHelper_1547_Function_Parity.md#desktop-ranch-cached-whitelist-post)',
    MCWhiteNoScrounge: '0x69b8f1 检查开关，开启后调用 0x69cd5c，命中名单即跳过偷取',
    MCWhiteGift: '[原版保留白名单送礼设置，送礼入口提前跳过发送分支](QQHelper_1547_Function_Parity.md#desktop-friend-gifts-disabled)',
    CheckServerTime: '[设置窗读取 MCCheckTime 和分钟数](../_decomp/functions/0x68c840.c#L521)。0x68c80c 切换分钟框的启用状态。直接引用中只见设置读写和还原默认；主窗体校时计时器固定为两小时。',
    WorkUntil: '[仅本次有效时窗体清除定时结束勾选](../_decomp/functions/0x68c840.c#L543)。0x76781b 读取 WorkUntil，开启时读取分钟乘 60 并启用主窗体 +0x488 计时器。网页到期动作作用于当前账号。',
    AutoFreshExp: '0x6a2e7f 读取 AutoMCFreshExp 并决定补栏后的每日训练派发',
    AutoFreshExpOnly: '0x6a2da8、0x6a2de0 读取 AutoMCFreshExpOnly，普通窝补栏时按剩余空位准备训练',
    AutoXunBao: '0x6b9a39 检查开关，关闭时跳过寻宝工作；完整自家牧场仍可通过 0x6b812c 读取网格',
    SpritePlayGame: '0x6b661b 检查精灵玩耍和比赛总开关，关闭时跳过自动处理；[网页精灵花园入口](../web/backend/src/workers/ranchEngine.ts#L966)',
    RestDelay: '0x767706 检查 MCWorkRest，0x761cf3 与 0x761d77 分别读取 MCWorkTime、MCRestTime；[网页按当前场景独立计算下个切换时点](../web/backend/src/workers/scheduler.ts#L2959)',
    OnlyOneTime: '[加载原版设置时，勾选仅本次有效会清除定时结束复选框](../_decomp/functions/0x68c840.c#L543)；网页在打开设置时按此规则显示',
    NOMCFullBag: '牧场登录 0x767472、分时 0x6b9d9f 均在未勾选时派发牧场福袋',
    AutoBuyFood: '[自家补草入口读取总开关](../_decomp/functions/0x6a66b8.c#L74)',
    AutoBuyFoodLow: '[当前草量小于或等于阈值才读包并计算容量缺口](../_decomp/functions/0x6a66b8.c#L82)',
    AutoBuy: '[窗体读取原版键 AutoBuyFeed](../_decomp/functions/0x68c840.c#L94)，[不允许购买时将数量限制为背包库存](../_decomp/functions/0x6a66b8.c#L108)',
    AutoFeedHigh: '[自家高级动物饲养分支](../_decomp/functions/0x6af230.c#L78)，0x6b3de8 在定时检查中读取同一开关',
    AutoSaleHigh: '[开启后逐条检查 cubJson 出售副产品](../_decomp/functions/0x69f248.c#L470)',
    AutoHighTool: '0x6af45b、0x6af4de 检查魔力棒开关，[首槽与新喂首槽的免费加速条件](../web/backend/src/workers/modules/ranchHighHall.ts#L143)',
    JZBuyTools: '设置窗加载后缺键为关闭，登录与分时购买读取同一配置值，[设置与购买入口回放](../tools/qqhelper-ranch-gold-can-setting-replay.py)',
    UpWo: '[窝低于 8 级时查询升级条件](../_decomp/functions/0x6a6fa4.c#L71)',
    UpPe: '[棚低于 8 级时查询升级条件](../_decomp/functions/0x6a6fa4.c#L112)',
    AutoBuyToyJB: '[金币买 400 号玩具，支付类型 1，最多四次](../_decomp/functions/0x6b7bd0.c#L20)',
    AutoBuyToyJZ: '[金币分支结束后检查金钻开关，支付类型 2，最多四次](../_decomp/functions/0x6b7bd0.c#L30)',
    WoResearch: '[窝内自动科研](../_decomp/functions/0x6a8ae4.c#L187)',
    PeResearch: '[棚内自动科研](../_decomp/functions/0x6a8ae4.c#L297)',
    UpWoKY: '[窝科研槽升级](../_decomp/functions/0x6a6fa4.c#L74)',
    UpPeKY: '[棚科研槽升级](../_decomp/functions/0x6a6fa4.c#L115)',
    MCBookAnimal: '0x6a2500–0x6a255e 检查开关后进入[普通图鉴选种](../_decomp/functions/0x6aca88.c)',
    LightAllAnimals: '[普通图鉴三星后备选择](../_decomp/functions/0x6aca88.c#L252)',
    AutoGoldAnimal: '[金钻窝棚放养](../_decomp/functions/0x6a1c7c.c#L39)',
    MCHBookAnimal: '[金钻图鉴](../_decomp/functions/0x6bb070.c#L112)',
    AutoCallFlyHelp: '[飞鸟求助开关](../_decomp/functions/0x6af940.c#L542)',
    AutoSaleFly: '[飞鸟果实出售](../_decomp/functions/0x6b26fc.c#L286)',
    CloseLoginSign: '[牧场直接读取 MCLoginSign](../_decomp/functions/0x68c840.c#L124)',
    NOHarvest: '[牧场设置读取](../_decomp/functions/0x68c840.c#L104)，副产品延迟判断位于 0x6a219a',
  },
};
const aliases = {
  farm: {
    ...sharedSystemAliases,
    RefreshMyFarmEdt: 'refreshMyFarmMinutes', NOHarvestEdt: 'noHarvestMinutes',
    CheckServerTimeEdt: 'checkServerTimeMinutes', WorkEdt: 'workMinutes', RestDelayEdt: 'restDelayMinutes',
    TimeEdt: 'workUntilMinutes', DoType: 'workUntilAction',
    HelpScanEdt: 'helpScanMinutes', AutoHiveUpgradeEdt: 'autoHiveUpgradeLevel',
    NCToolFirst: 'fertilizeFirst', FirstToolBox: 'firstToolPriority', AutoToolCmb: 'fertilizeRule',
    AutoFishToolCmb: 'fishFoodRule', UseDQFishTool: 'useDqFish',
    FishView: 'fishStockId', FishBag: 'fishBagFirst',
    TopDQFish: 'fishStockMode', TopMoneyFish: 'fishStockMode', SelectedFish: 'fishStockMode',
    WishGiftBox: 'wishGift', WishPoolEdt: 'wishPool', AutoSellHoneyBox: 'autoSellHoney',
    AutoBuy25ToolEdt: 'autoBuy25ToolLow', AutoBuy25FishToolEdt: 'autoBuy25FishToolLow',
    TimeLandIdxCmb: 'timeLandRules', AutoPlantTimeSeed: 'timeLandRules', TimeSameToPre: 'timeLandRules',
    TimeLandSetCmb: 'timeLandRules', TimeLandSetCmbTwo: 'timeLandRules', TimeSeedsView: 'timeLandRules',
    AutoExchangeDQEdt: 'autoExchangeDqLow', AutoExchangeDQBox: 'autoExchangeDqTarget',
    LowLevelEdt: 'lowLevelValue', ScroungeDelayL: 'scroungeDelayLow', ScroungeDelayH: 'scroungeDelayHigh',
    NOStealByValueEdt: 'noStealByValueMin', JZExchangeCmb: 'jzExchangeItem',
    QTBanNumbEdt: 'qtBanNumbList', QTAutoOrder_Much: 'qtAutoOrderMuch', AutoDelFriends_Active: 'autoDelFriendsActive',
    HBOrderKeepCmb: 'hbOrderKeep', HBOrderLastOneEdt: 'hbOrderLastOneMax', HBWeekSocreLimit: 'hbWeekScoreLimit',
    HBWeekSocreLimitEdt: 'hbWeekScoreLimitMax', HBNoScrougeSeed: 'hbNoScroungeSeed', HBAutoShopBuyEdt: 'hbAutoShopBuyItem',
    AutoWorkUpgradeEdt: 'autoWorkUpgradeLevel', AutoWorkRecipeEdt: 'autoWorkRecipeCount',
    WorkView: 'workSelectedRecipeId', RadioGroup_Work: 'workStrategy', RadioGroup_WorkEdt: 'workStockTarget',
    FuseView: 'fuseSeedId', FuseSelected: 'fuseMode', FuseLevelLow: 'fuseMode', FuseMax: 'fuseMode',
    FuseLongGrow: 'fuseMode', FuseOnlyAllStars: 'fuseMode', AutoSaleFuseEdt: 'autoSaleFuseKeep',
    AutoMPTowerCmb: 'autoMpTowerSquad', AutoDown5Edt: 'autoDown5Floor', AutoDown5BloodEdt: 'autoDown5BloodPct',
    NCSave: 'autoSaleFruitIds', NCSale: 'autoSaleFruitIds', SeedsSave: 'autoSaleSeedIds', SeedsSale: 'autoSaleSeedIds',
    AutoSale: 'autoSaleCrops', LowEdt: 'autoSaleCropsKeep', LowEdtSeeds: 'autoSaleSeedsKeep',
    OnlyIHave: 'saleOnlyIHave', OnlyIHaveSeeds: 'saleOnlyIHaveSeeds', ExceptMill: 'saleExceptMill',
    ExceptShop: 'saleExceptShop', ExceptMillSeeds: 'saleExceptMillSeeds',
    FriendType: 'xtFriendType', XTQQNumEdt: 'xtQqNum', XTFriListView: 'friCrops', XTADListView: 'xtAdCrops',
    AutoSaleNPCEdt: 'autoSaleNpcCurrency', XTMoneyEdt: 'xtPriceMode', XTSaleEdt: 'xtSaleCurrency',
    ShelfIDEdt: 'xtShelfSales', XTCropView: 'xtShelfSales', XTCropViewBak: 'xtShelfSales',
    HBOrderSunRadioEdt: 'hbOrderSunRadioMin', HBTodayOrderLimitEdt: 'hbTodayOrderLimitMax',
    HBWishSkillEdt: 'hbWishSkillItem', HBFirstSeedEdt: 'hbFirstSeedIdx', HBFirstWeekSocreLimit: 'hbFirstWeekScoreLimit',
    AutoMussles: 'autoMussels', AutoExchangeMussle: 'autoExchangeMussel', AutoExchangeMussleEdt: 'autoExchangeMusselItem',
    MPLowHP: 'mpLowHpLands', MPLowXL: 'mpLowXlLands', MPToolBox: 'mpToolTarget',
    MPSPGreen_EXP: 'mpSpGreenExp', MPSPGreen_HP: 'mpSpGreenHp', MPSPGreen_XL: 'mpSpGreenXl',
    MPSPGreen_XuanYuan: 'mpSpGreenXuanYuan', MPXuanYuanFirstEdt: 'mpXuanYuanFirstCount',
  },
  ranch: {
    ...sharedSystemAliases,
    LowLevelEdt: 'lowLevelValue', ScroungeDelayL: 'scroungeDelayLow', ScroungeDelayH: 'scroungeDelayHigh',
    RefreshMyPastureEdt: 'refreshMyPastureMinutes', NOHarvestEdt: 'noHarvestMinutes',
    CheckServerTimeEdt: 'checkServerTimeMinutes', WorkEdt: 'workMinutes', RestDelayEdt: 'restDelayMinutes',
    TimeEdt: 'workUntilMinutes', DoType: 'workUntilAction',
    HelpScanEdt: 'helpScanMinutes',
    WoAnimal: 'woAutoStock', PeAnimal: 'peAutoStock',
    MCSave: 'mcSaleProductIds', MCSale: 'mcSaleProductIds', OnlyIHave: 'mcSaleOnlyIHave',
    AutoSale: 'mcAutoSale', LowEdt: 'mcAutoSaleKeep',
    MCCubSave: 'mcCubSaleIds', MCCubSale: 'mcCubSaleIds', CubOnlyIHave: 'mcCubOnlyIHave',
    AutoCubSale: 'mcAutoCubSale', LowCubEdt: 'mcAutoCubSaleKeep',
    WoAnimalsView: 'woAnimalId', PeAnimalsView: 'peAnimalId',
    WoBag: 'woSelect', WoBagFirst: 'woSelect', TopLevelWoAnimal: 'woSelect', TopMoneyWoAnimal: 'woSelect', TopExpWoAnimal: 'woSelect',
    PeBag: 'peSelect', PeBagFirst: 'peSelect', TopLevelPeAnimal: 'peSelect', TopMoneyPeAnimal: 'peSelect', TopExpPeAnimal: 'peSelect',
    WoResearchList: 'woResearchTarget', PeResearchList: 'peResearchTarget',
    CoinsBuyFeed: 'highFeedBuyMode', DQBuyFeed: 'highFeedBuyMode',
    BirdJZ: 'birdDispatchRewards', BirdJB: 'birdDispatchRewards', BirdJY: 'birdDispatchRewards',
    BirdJL: 'birdDispatchRewards', BirdDQ: 'birdDispatchRewards', BirdQYB: 'birdDispatchRewards',
    LevelUpJZ: 'birdLevelUpRewards', LevelUpJB: 'birdLevelUpRewards', LevelUpJY: 'birdLevelUpRewards',
    LevelUpJL: 'birdLevelUpRewards', LevelUpDQ: 'birdLevelUpRewards', LevelUpQYB: 'birdLevelUpRewards',
  },
};

function parse(path) {
  return ts.createSourceFile(path, readFileSync(path, 'utf8'), ts.ScriptTarget.Latest, true);
}

function walk(node, visit) {
  visit(node);
  ts.forEachChild(node, (child) => walk(child, visit));
}

function at(node) {
  const file = node.getSourceFile();
  return { path: relative(repo, file.fileName).replaceAll('\\', '/'), line: file.getLineAndCharacterOfPosition(node.getStart()).line + 1 };
}

function ref(location) {
  const { path, line } = location;
  return `[${path.split('/').at(-1)}:${line}](../${path}#L${line})`;
}

function* sourceFiles(path) {
  for (const entry of readdirSync(path, { withFileTypes: true }).sort((a, b) => a.name.localeCompare(b.name, 'en'))) {
    const child = join(path, entry.name);
    if (entry.isDirectory()) yield* sourceFiles(child);
    else if (entry.name.endsWith('.ts')) yield child;
  }
}

function scalar(node) {
  if (node.kind === ts.SyntaxKind.TrueKeyword) return true;
  if (node.kind === ts.SyntaxKind.FalseKeyword) return false;
  if (ts.isStringLiteralLike(node)) return node.text;
  if (ts.isNumericLiteral(node)) return Number(node.text);
}

function add(map, key, location) {
  const items = map.get(key) ?? [];
  items.push(location);
  map.set(key, items);
}

const defaults = { farm: new Map(), ranch: new Map() };
const fields = { farm: new Map(), ranch: new Map() };
const refs = { farm: new Map(), ranch: new Map() };
const groupedItems = new Map();
const groupedLists = [
  { path: '/GroupBox_Manager_shop/', list: 'FAMILY_XIANBI_ITEMS', key: 'familyXianBiExchange' },
  { path: '/QTExchange_GP/', list: 'QT_EXCHANGE_ITEMS', key: 'qtExchangeItems' },
  { path: '/MPExchange_GP/', list: 'MP_EXCHANGE_ITEMS', key: 'mpExchangeItems' },
];

walk(parse(config), (node) => {
  if (!ts.isVariableDeclaration(node) || !ts.isIdentifier(node.name) || !node.initializer || !ts.isObjectLiteralExpression(node.initializer)) return;
  const domain = { FARM_DEFAULTS: 'farm', RANCH_DEFAULTS: 'ranch' }[node.name.text];
  if (!domain) return;
  for (const property of node.initializer.properties) {
    if (!ts.isPropertyAssignment(property) || !property.name.text) continue;
    const value = ts.isArrayLiteralExpression(property.initializer) ? property.initializer.elements.map(scalar)
      : ts.isObjectLiteralExpression(property.initializer) && !property.initializer.properties.length ? {} : scalar(property.initializer);
    defaults[domain].set(property.name.text.toLowerCase(), { key: property.name.text, value, ...at(property) });
  }
});

walk(parse(schema), (node) => {
  if (!ts.isVariableDeclaration(node) || !ts.isIdentifier(node.name) || !node.initializer) return;
  if (groupedLists.some(({ list }) => list === node.name.text) && ts.isArrayLiteralExpression(node.initializer)) {
    groupedItems.set(node.name.text, new Set(node.initializer.elements.map(scalar)));
  }
  const domain = { FARM_SETTINGS_TABS: 'farm', FARM_20_SETTINGS_TABS: 'farm', RANCH_SETTINGS_TABS: 'ranch', RANCH_20_SETTINGS_TABS: 'ranch' }[node.name.text];
  const domains = node.name.text === 'SYSTEM_GROUP' ? ['farm', 'ranch'] : domain ? [domain] : [];
  if (!domains.length) return;
  walk(node.initializer, (child) => {
    if (!ts.isPropertyAssignment(child) || !['key', 'numKey', 'numKey2', 'textKey', 'selectKey'].includes(child.name.text)) return;
    const key = scalar(child.initializer);
    if (typeof key === 'string') {
      for (const target of domains) add(fields[target], key, at(child));
    }
  });
});

for (const path of sourceFiles(workers)) {
  walk(parse(path), (node) => {
    if (path.endsWith('scheduler.ts') && ts.isVariableDeclaration(node) && node.initializer?.getText() === 'this[domain]') {
      // AccountWorker schedules farm and ranch using the same option reads.
      if (ts.isObjectBindingPattern(node.name)) {
        for (const field of node.name.elements) add(refs.ranch, (field.propertyName ?? field.name).getText(), at(field));
      } else if (ts.isIdentifier(node.name)) {
        const block = node.parent.parent.parent;
        if (ts.isBlock(block)) walk(block, child => {
          if (ts.isPropertyAccessExpression(child) && child.expression.getText() === node.name.text) {
            add(refs.ranch, child.name.text, at(child));
          }
        });
      }
    }
    if (!ts.isPropertyAccessExpression(node)) return;
    const receiver = node.expression.getText();
    if (path.endsWith('scheduler.ts') && receiver === 'this[domain]') add(refs.ranch, node.name.text, at(node));
    const nativeFarm = (path.endsWith('farmEngine.ts') && receiver === 'f')
      || (/(?:xiaotan(?:Sales|Upgrades)?|timePlanting|timeLandGrowth|desktopFarmFertilizer|transportOrders)\.ts$/.test(path) && receiver === 'options');
    const nativeRanch = (path.endsWith('ranchEngine.ts') && receiver === 'rc')
      || (/ranch(?:HighHall|BirdTree)\.ts$/.test(path) && receiver === 'options');
    if (nativeFarm || /(?:^|\.)farm$/.test(receiver)) add(refs.farm, node.name.text, at(node));
    if (nativeRanch || /(?:^|\.)ranch$/.test(receiver)) add(refs.ranch, node.name.text, at(node));
  });
}

const prop = (node, name) => node.properties.find((candidate) => candidate.name === name)?.value;
const controlClass = /(?:CheckBox|CheckListBox|RadioButton|RadioGroup|ComboBox|Edit|Memo|TrackBar|UpDown|DateTimePicker|ColorBox|ListBox|HotKey|MaskEdit|SpinEdit|ListView)$/i;
const cell = (text) => String(text ?? '—').replaceAll('|', '&#124;').replaceAll('`', '&#96;').replaceAll('<', '&lt;').replaceAll('>', '&gt;').replaceAll(/[\x00-\x1F]/g, ' ').trim();
const sourceKeys = ['Checked', 'Value', 'ItemIndex', 'MinValue', 'MaxValue'];
const plotControls = {
  LandIdxCmb: '选择当前地块编号，作为 farmPlotRules 的索引',
  AutoPlantSeed: 'enabled（当前地块的 .AutoPlant，原版在 0x6fb072 读取）',
  LandSetCmb: 'primary', LandSetCmbTwo: 'fallback', SameToPre: 'inheritPrevious',
  SeedsView: '按种子选择入口写 primarySeedId 或 fallbackSeedId',
};
const forms = [
  { domain: 'farm', name: 'TNCOptionForm', count: 355 },
  { domain: 'ranch', name: 'TMCOptionForm', count: 108 },
].map((form) => {
  const nodes = catalog.find(({ className }) => className === form.name)?.nodes ?? [];
  const controls = nodes.filter(({ className }) => controlClass.test(className) && !/(?:RichEdit|StaticText)$/i.test(className));
  if (controls.length !== form.count) throw new Error(`${form.name} 的控件数为 ${controls.length}，预期 ${form.count}`);
  const rows = controls.map((node) => {
    const caption = prop(node, 'Caption');
    const plot = node.path.includes('/NormalLandsTab/') ? plotControls[node.name] : undefined;
    const friendList = node.path.endsWith('/WhiteList/WhiteListView') ? 'white'
      : node.path.endsWith('/GiftWish/Wish/WishListView') ? 'bless' : undefined;
    const group = form.domain === 'farm' ? groupedLists.find(({ path, list }) => node.path.includes(path) && groupedItems.get(list)?.has(caption)) : undefined;
    const alias = plot ? 'farmPlotRules' : aliases[form.domain][node.name] ?? group?.key;
    const local = defaults[form.domain].get((alias ?? node.name).toLowerCase());
    if (alias && !local) throw new Error(`${form.name}.${node.name} 的映射缺少本地配置 ${alias}`);
    const desktopOnly = node.name === 'CloseIsMin' && local?.key === 'closeIsMin';
    const evidence = desktopOnly
      ? '[网页保存设置，关闭到托盘属于 Windows 桌面行为](QQHelper_1547_Function_Parity.md#desktop-quick-actions)'
      : local && checkedControls[form.domain][node.name];
    const original = sourceKeys.flatMap((key) => {
      const value = prop(node, key);
      return value === undefined ? [] : [`${key}=${cell(JSON.stringify(value))}`];
    }).join(' · ');
    let diff = false;
    const value = group && Array.isArray(local?.value) ? local.value.includes(caption) : local?.value;
    if (typeof value === 'number' && prop(node, 'Value') !== undefined) diff = value !== prop(node, 'Value');
    if (typeof value === 'boolean' && prop(node, 'Checked') !== undefined) diff = value !== prop(node, 'Checked');
    return {
      node, original, diff, local, value, plot, friendList, evidence,
      mapping: friendList || plot ? '名单或逐块编辑' : group ? '组合选项' : alias ? '已核别名' : desktopOnly ? '桌面专用行为' : evidence ? '已核同名' : local ? '同名候选' : '未定位',
      fields: local ? fields[form.domain].get(local.key) ?? [] : [], refs: local ? refs[form.domain].get(local.key) ?? [] : [],
    };
  });
  return { ...form, rows };
});

const lines = [
  '# QQHelper 1.5.4.603 农牧设置逐控件核对', '',
  '以原版 [DFM 设置清单](QQHelper_1547_UI_Inventory.md#农牧设置页签) 为行来源，映射当前 Web 配置、设置页面字段与农牧 worker。', '',
  '- 已核别名有原版控件和本地配置键的对应线索。组合选项要求原版栏目和条目标题都能对应到 Web 多选字段。同名候选采用大小写无关的名称匹配，布尔正反义与执行逻辑需继续对照。',
  '- 原版值指资源明确写出的属性。序列化差异的加载及恢复行为见[原版还原默认设置](QQHelper_1547_Function_Parity.md#desktop-option-defaults)。',
  '- 农场「自动签到」的勾选值与 `closeLoginSign` 反向。牧场「关闭自动签到」直接读取该键。两个域的登录和分时入口见 [签到功能对照](QQHelper_1547_Function_Parity.md#desktop-signin)。',
  '- worker 栏列出该域常见访问形式的静态引用。间接读取、动态分派及其它命名形式仍需人工核对。',
  '- 未定位表示当前映射没有可靠对应键。列表、布局与数据选择控件可能沿用其他入口。', '',
  '生成命令 `node web/backend/scripts/audit-native-options.mjs`。加 `--check` 校验。', '',
  '| 窗体 | 控件数 | 已核别名 | 组合选项 | 名单或逐块编辑 | 已核同名 | 同名候选 | 桌面专用行为 | 未定位 | 有序列化差异 |',
  '|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|',
];
for (const form of forms) {
  const { name, rows } = form;
  const counts = ['已核别名', '组合选项', '名单或逐块编辑', '已核同名', '同名候选', '桌面专用行为', '未定位'].map((mapping) => rows.filter((row) => row.mapping === mapping).length);
  lines.push(`| ${name} | ${rows.length} | ${counts.join(' | ')} | ${rows.filter((row) => row.diff).length} |`);
}
for (const { name, rows } of forms) {
  lines.push('', `## ${name}`, '', '| 原版组件 | 标题 | 序列化值 | Web 配置与默认 | 网页设置 | worker 引用 |', '|---|---|---|---|---|---|');
  for (const row of rows) {
    const { node, original, mapping, diff, local } = row;
    const control = `${cell(node.path)} · \`0x${node.offset.toString(16).toUpperCase()}\``;
    const setting = row.friendList ? `账号好友名单 \`lists.${row.friendList}\``
      : local ? `\`${local.key}\` ${ref(local)} · ${row.plot ?? cell(JSON.stringify(row.value))} · ${mapping}${row.evidence ? ` · ${row.evidence}` : ''}${diff ? ' · **序列化差异**' : ''}` : mapping;
    const editor = row.friendList ? '[好友名单](../web/frontend/src/components/FriendsView.tsx)'
      : row.plot ? '[逐块设置](../web/frontend/src/components/LandPlantingSettings.tsx)' : row.fields.length ? ref(row.fields[0]) : '—';
    lines.push(`| ${control} | ${cell(prop(node, 'Caption') || prop(node, 'Hint'))} | ${original || '—'} | ${setting} | ${editor} | ${row.refs.length ? ref(row.refs[0]) : '—'} |`);
  }
}

const generated = `${lines.join('\n')}\n`;
const markdown = process.argv.includes('--ranch') ? replaceRanchAudit(readFileSync(report, 'utf8'), generated, 'TMCOptionForm') : generated;
if (process.argv.includes('--check')) {
  if (readFileSync(report, 'utf8').replaceAll('\r\n', '\n') !== markdown.replaceAll('\r\n', '\n')) throw new Error('设置核对文档已过期，请重新生成');
} else {
  writeFileSync(report, markdown, 'utf8');
}
