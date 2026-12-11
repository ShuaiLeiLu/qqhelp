import assert from 'node:assert/strict';
import { mkdirSync, mkdtempSync, readFileSync, writeFileSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { join } from 'node:path';
import test from 'node:test';
import { deflateSync } from 'node:zlib';
import { FARM_DEFAULTS, GLOBAL_DEFAULTS, RANCH_DEFAULTS, nativeOptionRangeError } from '../src/config.ts';
import { getAccount, getAccountById, loadOptions, openDb, saveOptions, upsertAccount } from '../src/db.ts';
import { decodeDesktopPlantingSettings, discoverDesktopPlantingSettings, importDesktopPlantingSettings,
  readDesktopPlantingSettings } from '../src/desktopPlantingImport.ts';
import { resolveFarmPlantingPlots } from '../src/workers/modules/desktopFarmPlanting.ts';
import { restoreDesktopFarmOptions } from '../src/desktopOptionDefaults.ts';
import { EMPTY_SEED_LOCKS } from '../src/workers/modules/seedBagLocks.ts';
import { EMPTY_FRIEND_LISTS } from '../src/friendLists.ts';

const zipped = (object) => deflateSync(JSON.stringify(object));

test('旧档老板键用于首次建号和显式导入，缺键时保留网页设置', () => {
  const directory = mkdtempSync(join(tmpdir(), 'qqhelper-hotkey-'));
  const db = openDb(directory);
  const decode = fields => decodeDesktopPlantingSettings(zipped(fields));
  const global = id => loadOptions(id, 'global', GLOBAL_DEFAULTS);
  try {
    const first = upsertAccount('910091', '', 0, '', '', '', decode({ HotKey: 'Shift+PgUp' }));
    const other = upsertAccount('910092');
    assert.equal(global(first.id).bossKey, 'Shift+PgUp');
    saveOptions(first.id, 'global', { ...global(first.id), autoWorkAfterLogin: false });
    importDesktopPlantingSettings(first.id, decode({ HotKey: 'Ctrl+Del' }));
    for (const fields of [{}, { HotKey: 42 }]) importDesktopPlantingSettings(first.id, decode(fields));
    assert.equal(global(first.id).bossKey, 'Ctrl+Del');
    assert.equal(global(first.id).autoWorkAfterLogin, false);
    assert.equal(global(other.id).bossKey, GLOBAL_DEFAULTS.bossKey);
    importDesktopPlantingSettings(first.id, decode({ HotKey: '' }));
    assert.equal(global(first.id).bossKey, 'Ctrl+Alt+Q');
  } finally { db.close(); }
});

test('农场 BeatBeast 旧档部分导入、重开数据库及单账号还原', () => {
  const directory = mkdtempSync(join(tmpdir(), 'qqhelper-beast-import-'));
  let db = openDb(directory);
  const decode = fields => decodeDesktopPlantingSettings(zipped(fields));
  const flags = id => {
    const farm = loadOptions(id, 'farm', FARM_DEFAULTS);
    return [farm.ncMyBeatBeast, farm.ncFriendBeatBeast];
  };
  try {
    const initial = decode({ NCMyBeatBeast: false, NCFriendBeatBeast: true });
    const account = upsertAccount('910071', '旧档', 0, '', '', '', initial);
    const other = upsertAccount('910072', '隔离', 0, '', '', '', initial);
    importDesktopPlantingSettings(account.id, decode({ NCFriendBeatBeast: false }));
    db.close();
    db = openDb(directory);
    assert.deepEqual(flags(account.id), [false, false]);
    assert.deepEqual(flags(other.id), [false, true]);
    saveOptions(account.id, 'farm', restoreDesktopFarmOptions(loadOptions(account.id, 'farm', FARM_DEFAULTS)));
    db.close();
    db = openDb(directory);
    assert.deepEqual(flags(account.id), [true, true]);
    assert.deepEqual(flags(other.id), [false, true]);
  } finally { db.close(); }
});

test('节气、魔法池和农场自动售出控件的保存范围与旧档导入一致', () => {
  const fields = [
    ['HBWeekSocreLimitEdt', 'hbWeekScoreLimitMax', 200, 10000],
    ['MPLowHP', 'mpLowHpLands', 0, 36], ['MPLowXL', 'mpLowXlLands', 0, 36],
    ['MPXuanYuanFirstEdt', 'mpXuanYuanFirstCount', 0, 99],
    ['KeepLow', 'autoSaleCropsKeep', 0, 99999], ['SeedsKeepLow', 'autoSaleSeedsKeep', 0, 99999],
  ];
  for (const [key, field, min, max] of fields) {
    for (const value of [min - 1, min, max, max + 1]) {
      const valid = value === min || value === max;
      const imported = decodeDesktopPlantingSettings(zipped({ [key]: value })).farmOptions;
      assert.deepEqual(imported, valid ? { [field]: value } : {}, key);
      assert.equal(nativeOptionRangeError('farm', { [field]: value }, {}) === undefined, valid, field);
    }
  }
});

test('好友上供总开关与仙皇、土地公筛选分别迁移', () => {
  for (const enabled of [true, false]) {
    const result = decodeDesktopPlantingSettings(zipped({
      ShangGong: enabled, OnlyXianHuang: !enabled, OnlyTuDiGong: true,
    }));
    assert.deepEqual(result.farmOptions, { shangGong: enabled, onlyXianHuang: !enabled, onlyTuDiGong: true });
  }
  assert.deepEqual(decodeDesktopPlantingSettings(zipped({ OnlyXianHuang: true })).farmOptions, { onlyXianHuang: true });
  assert.deepEqual(decodeDesktopPlantingSettings(zipped({ ShangGong: 'false', OnlyXianHuang: 0, OnlyTuDiGong: '0' })).farmOptions,
    { shangGong: true, onlyXianHuang: false, onlyTuDiGong: true });
  assert.deepEqual(decodeDesktopPlantingSettings(zipped({ ShangGong: null, OnlyTuDiGong: '' })).farmOptions,
    { shangGong: false, onlyTuDiGong: false });
});

test('原版兑换开关读取 JSON 布尔值，非空文本包括 "false" 均开启', () => {
  for (const [value, enabled] of [[true, true], [false, false], [null, false], [0, false], [2, true],
    [-0.5, true], ['', false], ['false', true], ['0', true], [' ', true], [{}, true], [[], true]]) {
    assert.deepEqual(decodeDesktopPlantingSettings(zipped({ AutoExchangeDQ: value })).farmOptions,
      { autoExchangeDq: enabled });
  }
  assert.deepEqual(decodeDesktopPlantingSettings(zipped({})).farmOptions, {});
});

test('原版兑换档位从零编号，负索引恢复首档，缺键保留现值', () => {
  for (const [index, target] of [[-1, '1'], [0, '1'], [1, '2'], [2, '3'], [3, '4'], [4, '5'], [7, '8'],
    [null, '1'], [true, '2'], [1.5, '3'], [2.5, '3'], ['2', '3'], ['$4', '5'], ['-$1', '1'],
    ['无效', '1'], [JSON.rawJSON('9007199254740993'), '9007199254740994']]) {
    assert.deepEqual(decodeDesktopPlantingSettings(zipped({ AutoExchangeDQBox: index })).farmOptions,
      { autoExchangeDqTarget: target });
  }
  assert.deepEqual(decodeDesktopPlantingSettings(zipped({})).farmOptions, {});
});

test('优先肥按完整整数匹配工具编号，不能用超大编号的低位匹配', () => {
  for (const [value, expected] of [['007', '7'], ['$a', '10'], [2.5, '2'], [1.5, '2'], [true, '1']]) {
    assert.deepEqual(decodeDesktopPlantingSettings(zipped({ FirstToolBox: value })).farmOptions,
      { firstToolPriority: expected });
  }
  for (const value of [null, 0, -1, '4294967303', JSON.rawJSON('9007199254740999')]) {
    assert.deepEqual(decodeDesktopPlantingSettings(zipped({ FirstToolBox: value })).farmOptions, {});
  }
});

test('鱼食和施肥的阶段索引按原版整数读取后取低 32 位', () => {
  for (const [value, rule] of [[null, 'none'], ['$1', 'beforeHarvest'], [2.5, 'everyStage'],
    [JSON.rawJSON('9007199254740993'), 'beforeHarvest'], ['4294967298', 'everyStage']]) {
    const result = decodeDesktopPlantingSettings(zipped({ AutoFishToolCmb: value, AutoToolCmb: value }));
    assert.deepEqual(result.farmOptions, { fishFoodRule: rule, fertilizeRule: rule });
  }
  for (const fields of [{}, { AutoFishToolCmb: -1, AutoToolCmb: 3 }]) {
    assert.deepEqual(decodeDesktopPlantingSettings(zipped(fields)).farmOptions, {});
  }
});

test('农场旧设置保留显式关闭、数值文本和下拉框索引', () => {
  const { farmOptions } = decodeDesktopPlantingSettings(zipped({
    OnlyDQFish: false, AutoYearTool: false, AlwaysGrass: true, AutoExchangeDQEdt: '005',
    AutoFishToolCmb: 2, AutoDelFriends_Active: 4, NOStealByValueEdt: 0, AutoBuy25ToolEdt: '100000',
  }));
  assert.deepEqual(farmOptions, { onlyDqFish: false, autoYearTool: false, alwaysGrass: true,
    autoExchangeDqLow: 5, fishFoodRule: 'everyStage', autoDelFriendsActive: '删除1个月没收种菜好友', noStealByValueMin: 0, autoBuy25ToolLow: 100000 });
});

test('原版高速肥和高级鱼食库存门槛八位，好友作物售价门槛四位', () => {
  for (const [key, field, max] of [['AutoBuy25ToolEdt', 'autoBuy25ToolLow', 99999999],
    ['AutoBuy25FishToolEdt', 'autoBuy25FishToolLow', 99999999], ['NOStealByValueEdt', 'noStealByValueMin', 9999]]) {
    assert.deepEqual(decodeDesktopPlantingSettings(zipped({ [key]: String(max) })).farmOptions, { [field]: max });
    assert.deepEqual(decodeDesktopPlantingSettings(zipped({ [key]: String(max + 1) })).farmOptions, {});
    assert.equal(nativeOptionRangeError('farm', { [field]: max }, FARM_DEFAULTS), undefined);
    assert.ok(nativeOptionRangeError('farm', { [field]: max + 1 }, FARM_DEFAULTS));
  }
});

test('农牧导入共用定时设置并保留仅本次有效、定时结束与两个原版动作的独立值', () => {
  for (const [index, action] of ['退出程序', '关闭电脑'].entries()) {
    for (const once of [true, false]) {
      const { ranchOptions, farmOptions } = decodeDesktopPlantingSettings(zipped({
        WorkUntil: true, OnlyOneTime: once, WaitTimeDoApp: '45', DoTypeApp: index, CloseIsMin: false,
      }));
      assert.deepEqual(farmOptions, ranchOptions);
      assert.deepEqual(ranchOptions, { workUntil: true, onlyOneTime: once, workUntilMinutes: 45,
        workUntilAction: action, closeIsMin: false });
    }
  }
  assert.deepEqual(decodeDesktopPlantingSettings(zipped({ OnlyOneTime: 1, WorkUntil: 'false',
    WaitTimeDoApp: '-5', DoTypeApp: 2 })).ranchOptions, { onlyOneTime: true, workUntil: true });
  for (const [work, once, enabled, oneTime] of [[0, '0', false, true], ['0', '', true, false], [null, 0, false, false]]) {
    const { farmOptions, ranchOptions } = decodeDesktopPlantingSettings(zipped({ WorkUntil: work, OnlyOneTime: once }));
    assert.deepEqual(ranchOptions, { workUntil: enabled, onlyOneTime: oneTime });
    assert.deepEqual(farmOptions, ranchOptions);
  }
  assert.deepEqual(decodeDesktopPlantingSettings(zipped({ MCCheckServerTimeNum: '000', MCWorkTime: '009',
    MCRestTime: '0001', WaitTimeDoApp: '9999' })).ranchOptions,
    { checkServerTimeMinutes: 0, workMinutes: 9, workUntilMinutes: 9999 });
});

test('定时动作按原版控件索引恢复，保留长整数的低位', () => {
  for (const [token, action] of [
    ['"00"', '退出程序'], ['"01"', '关闭电脑'], ['"+$1"', '关闭电脑'],
    ['0.5', '退出程序'], ['true', '关闭电脑'], ['9007199254740993', '关闭电脑'], ['2', undefined],
  ]) {
    const { ranchOptions, farmOptions } = decodeDesktopPlantingSettings(deflateSync(`{"DoTypeApp":${token}}`));
    const expected = action === undefined ? {} : { workUntilAction: action };
    assert.deepEqual(ranchOptions, expected);
    assert.deepEqual(farmOptions, expected);
  }
});

test('金钻购买罐头按原版设置值恢复，缺键的导入保留现有选项', () => {
  assert.equal(Object.hasOwn(decodeDesktopPlantingSettings(zipped({})).ranchOptions, 'jzBuyTools'), false);
  for (const [value, expected] of [[false, false], [true, true], [null, false], [0, false],
    [-1, true], [0.4, true], ['', false], ['0', true], ['false', true], [[], true], [{}, true]]) {
    assert.equal(decodeDesktopPlantingSettings(zipped({ JZBuyTools: value })).ranchOptions.jzBuyTools, expected);
  }
});

test('压缩牧场设置迁移双币种、窝棚后备、飞鸟、科研与两份独立出售名单', () => {
  const { farmOptions, ranchOptions } = decodeDesktopPlantingSettings(zipped({
    CoinsBuyFeed: true, DQBuyFeed: true, AutoBuyFeed: false, AutoBuyFoodLow: 500,
    WoBagFirst: true, TopExpWoAnimal: true, WoAnimalID: 35, PeBag: true, TopLevelPeAnimal: true,
    WoResearchID: 0, PeResearchID: 1605, AutoBuyToyJB: false, AutoBuyToyJZ: true,
    BirdJZ: true, BirdDQ: false, LevelUpQYB: true, MCWorkTime: '70', MCRestTime: 10,
    'MC.Sale': '01100=0,"1100=1",32=0,31=1,0035=1,32=1', MCAutoSale: true, MCKeepLow: '70',
    'MC.CubSale': '', MCCubAutoSale: false, MCCubKeepLow: 0,
  }));
  assert.deepEqual(farmOptions, {});
  assert.deepEqual(ranchOptions, {
    highFeedBuyMode: '金币优先，失败时用点券', autoBuy: false, autoBuyFoodLow: 500,
    woBagFirst: true, woSelect: 'bagFirstTopExp', woAnimalId: 35, peSelect: 'bag',
    woResearchTarget: '0', peResearchTarget: '1605', autoBuyToyJb: false, autoBuyToyJz: true,
    birdDispatchRewards: ['金钻'], birdLevelUpRewards: ['奇遇币'], workMinutes: 70, restDelayMinutes: 10,
    mcSaleProductIds: '1100,31', mcAutoSale: true, mcAutoSaleKeep: 70,
    mcCubSaleIds: '', mcAutoCubSale: false, mcAutoCubSaleKeep: 0,
  });
  assert.deepEqual(decodeDesktopPlantingSettings(zipped({ MCAutoSale: true, 'MC.Sale': '31=1,?', MCKeepLow: -1,
    AutoBuyFoodLow: '99', WoResearchID: -3, BirdDQ: 'false', CoinsBuyFeed: '1' })).ranchOptions,
    { mcSaleProductIds: '31', mcAutoSale: true, mcAutoSaleKeep: -1,
      autoBuyFoodLow: 99, highFeedBuyMode: '金币购买饲料', birdDispatchRewards: ['点券'] });
  assert.deepEqual(decodeDesktopPlantingSettings(zipped({ CoinsBuyFeed: '', DQBuyFeed: '0' })).ranchOptions,
    { highFeedBuyMode: '点券购买饲料' });
  assert.deepEqual(decodeDesktopPlantingSettings(zipped({ AutoFeedHigh: 0, CoinsBuyFeed: null, DQBuyFeed: 0 })).ranchOptions,
    { autoFeedHigh: false, highFeedBuyMode: '不购买' });
});

test('牧场两份出售名单独立按逗号文本读取，匹配同名首项和完整值', () => {
  const decoded = decodeDesktopPlantingSettings(zipped({
    'MC.Sale': '31=0,?,31=1,"注释,88=1",32=1,"33=""1""",33=1,,34=1\0,35=1',
    'MC.CubSale': '31=1\t32=1;33=1\r"35=1" 036=1,36=1',
  })).ranchOptions;
  assert.deepEqual(decoded, { mcSaleProductIds: '32,34', mcCubSaleIds: '31,35,36' });
  for (const scalar of [null, false, 32]) {
    assert.deepEqual(decodeDesktopPlantingSettings(zipped({ 'MC.Sale': scalar })).ranchOptions,
      { mcSaleProductIds: '' });
  }
});

test('牧场出售开关可单独导入，两种保留量分别保存前导零和空值', () => {
  const directory = mkdtempSync(join(tmpdir(), 'qqhelper-ranch-sale-reserves-'));
  let db = openDb(directory);
  try {
    const account = upsertAccount('920097');
    const apply = fields => importDesktopPlantingSettings(account.id, decodeDesktopPlantingSettings(zipped(fields)));
    apply({ 'MC.Sale': '31=1', 'MC.CubSale': '32=1', MCKeepLow: '00020', MCCubKeepLow: '' });
    apply({ MCAutoSale: true, MCCubAutoSale: true });
    db.close();
    db = openDb(directory);
    const saved = loadOptions(account.id, 'ranch', RANCH_DEFAULTS);
    assert.deepEqual([saved.mcAutoSale, saved.mcSaleProductIds, saved.mcAutoSaleKeep], [true, '31', '00020']);
    assert.deepEqual([saved.mcAutoCubSale, saved.mcCubSaleIds, saved.mcAutoCubSaleKeep], [true, '32', 0]);
    for (const field of ['mcAutoSaleKeep', 'mcAutoCubSaleKeep']) {
      assert.equal(nativeOptionRangeError('ranch', { [field]: '00007' }, saved), undefined);
      assert.ok(nativeOptionRangeError('ranch', { [field]: '000007' }, saved));
    }
  } finally { db.close(); }
});

test('补草阈值在打开设置前按完整整数保存在账号库', () => {
  const directory = mkdtempSync(join(tmpdir(), 'qqhelper-ranch-grass-import-'));
  let db = openDb(directory);
  try {
    const account = upsertAccount('920057');
    const settings = decodeDesktopPlantingSettings(deflateSync('{"AutoBuyFoodLow":9007199254741027}'));
    importDesktopPlantingSettings(account.id, settings);
    db.close();
    db = openDb(directory);
    assert.equal(loadOptions(account.id, 'ranch', RANCH_DEFAULTS).autoBuyFoodLow, '9007199254741027');
    const previous = loadOptions(account.id, 'ranch', RANCH_DEFAULTS);
    for (const accepted of [10, 35, 6600, previous.autoBuyFoodLow]) {
      assert.equal(nativeOptionRangeError('ranch', { autoBuyFoodLow: accepted }, previous), undefined);
    }
    for (const invalid of [9, 6601, 35.5, '35', null]) {
      assert.match(nativeOptionRangeError('ranch', { autoBuyFoodLow: invalid }, previous), /10 至 6600/);
    }
  } finally {
    db.close();
  }
});

test('窝棚指定与科研编号按完整整数匹配，文本编号恢复，超范围不误选低位物种', () => {
  const settings = decodeDesktopPlantingSettings(zipped({ WoAnimalID: '0035', PeAnimalID: '+$24',
    WoResearchID: '1100', PeResearchID: '0' }));
  assert.deepEqual(settings.ranchOptions, { woAnimalId: 35, peAnimalId: 36, woResearchTarget: '1100', peResearchTarget: '0' });
  assert.deepEqual(decodeDesktopPlantingSettings(zipped({ WoAnimalID: '4294967331', PeResearchID: -1,
    PeAnimalID: 'bad', WoResearchID: null })).ranchOptions, {});
  const longIds = deflateSync('{"WoAnimalID":18446744073709551616,"PeResearchID":18446744073709551651}');
  assert.deepEqual(decodeDesktopPlantingSettings(longIds).ranchOptions, {});
});

test('窝棚各自导入指定物种与后备排行，明确零值可关闭自动补栏', () => {
  for (const house of ['Wo', 'Pe']) {
    const field = house.toLowerCase();
    const document = { [house + 'Animal']: 0, [house + 'BagFirst']: '0', [house + 'Bag']: 'false',
      ['TopLevel' + house + 'Animal']: 1, ['TopMoney' + house + 'Animal']: 1, ['TopExp' + house + 'Animal']: 1 };
    for (const [key, expected] of [[house + 'Bag', 'bag'], ['TopLevel' + house + 'Animal', 'bagFirstTopLevel'],
      ['TopMoney' + house + 'Animal', 'bagFirstTopMoney'], ['TopExp' + house + 'Animal', 'bagFirstTopExp']]) {
      const { ranchOptions } = decodeDesktopPlantingSettings(zipped(document));
      assert.deepEqual(ranchOptions, { [field + 'AutoStock']: false, [field + 'BagFirst']: true, [field + 'Select']: expected });
      document[key] = 0;
    }
  }
});

test('飞鸟派遣与升级各自导入六种奖励，缺组保留、显式全关清空', () => {
  const rewards = { JZ: '金钻', JB: '金币', JY: '经验', JL: '精力', DQ: '点券', QYB: '奇遇币' };
  for (const [prefix, field] of [['Bird', 'birdDispatchRewards'], ['LevelUp', 'birdLevelUpRewards']]) {
    const disabled = Object.fromEntries(Object.keys(rewards).map(key => [prefix + key, 0]));
    assert.deepEqual(decodeDesktopPlantingSettings(zipped(disabled)).ranchOptions, { [field]: [] });
    for (const [key, reward] of Object.entries(rewards)) {
      const input = { ...disabled, [prefix + key]: '0' };
      assert.deepEqual(decodeDesktopPlantingSettings(zipped(input)).ranchOptions, { [field]: [reward] });
    }
  }
});

test('牧场原版保存的多项出售名单经压缩导入、重开后保持次序和类别', () => {
  const directory = mkdtempSync(join(tmpdir(), 'qqhelper-ranch-sale-import-'));
  const settings = decodeDesktopPlantingSettings(zipped({
    'MC.Sale': '32=1,205=1,7=1', 'MC.CubSale': '32=1,1605=1,83=1',
  }));
  let db = openDb(directory);
  try {
    const account = upsertAccount('920059');
    importDesktopPlantingSettings(account.id, settings);
    db.close();
    db = openDb(directory);
    const options = loadOptions(account.id, 'ranch', RANCH_DEFAULTS);
    assert.equal(options.mcSaleProductIds, '32,205,7');
    assert.equal(options.mcCubSaleIds, '32,1605,83');
    assert.equal(options.mcAutoSale, false);
    assert.equal(options.mcAutoCubSale, false);
    for (const [key, productIds, cubIds] of [
      ['MC.Sale', '', '32,1605,83'], ['MC.CubSale', '32,205,7', ''],
    ]) {
      importDesktopPlantingSettings(account.id, settings);
      importDesktopPlantingSettings(account.id, decodeDesktopPlantingSettings(zipped({ [key]: '' })));
      db.close();
      db = openDb(directory);
      const restored = loadOptions(account.id, 'ranch', RANCH_DEFAULTS);
      assert.equal(restored.mcSaleProductIds, productIds);
      assert.equal(restored.mcCubSaleIds, cubIds);
    }
  } finally {
    db.close();
  }
});

test('果实和种子按各自出售名单、保留量和开关迁移', () => {
  const { farmOptions, ranchOptions } = decodeDesktopPlantingSettings(zipped({
    'NC.Sale': '"47=1",23=0,47=0', KeepLow: '00012', AutoSale: true, ExceptShop: false, ExceptMill: true,
    'NC.SeedsSale': '23=1', SeedsKeepLow: 99999, SeedsAutoSale: false, ExceptMillSeeds: false, AutoSaleFishes: true,
  }));
  assert.deepEqual(farmOptions, { autoSaleFruitIds: '47', autoSaleCropsKeep: '00012', autoSaleCrops: true, saleExceptShop: false,
    saleExceptMill: true, autoSaleSeedIds: '23', autoSaleSeedsKeep: 99999, autoSaleSeeds: false, saleExceptMillSeeds: false,
    autoSaleFishes: true });
  assert.deepEqual(ranchOptions, {});
  for (const enabled of [true, false]) {
    assert.deepEqual(decodeDesktopPlantingSettings(zipped({ AutoSale: enabled, SeedsAutoSale: !enabled })).farmOptions,
      { autoSaleCrops: enabled, autoSaleSeeds: !enabled });
  }
  const invalid = decodeDesktopPlantingSettings(zipped({ 'NC.Sale': 'bad', KeepLow: -1, AutoSale: true,
    'NC.SeedsSale': '', SeedsKeepLow: '0', SeedsAutoSale: true }));
  assert.deepEqual(invalid.farmOptions, { autoSaleFruitIds: '', autoSaleCrops: true, autoSaleSeedIds: '', autoSaleSeedsKeep: 0, autoSaleSeeds: true });
});

test('种子精华提取按运行分支顺序选策略，保留显式全关与零留存', () => {
  const keys = ['FuseSelected', 'FuseMax', 'FuseLevelLow', 'FuseLongGrow', 'FuseOnlyAllStars'];
  const names = ['只下面打钩的种子', '数量最多种子', '等级最低种子', '成熟时间最长种子', '只用已3星种子'];
  for (let mask = 0; mask < 32; mask++) {
    const flags = keys.map((key, index) => [key, Boolean(mask & (1 << index))]);
    const settings = decodeDesktopPlantingSettings(zipped({ ...Object.fromEntries(flags), AutoFuse: true,
      FuseSeed: 150, AutoSaleFuse: false, AutoSaleFuseEdt: 0 }));
    assert.deepEqual(settings.farmOptions, { fuseMode: names[flags.findIndex(([, enabled]) => enabled)] ?? '',
      autoFuse: true, fuseSeedId: 150, autoSaleFuse: false, autoSaleFuseKeep: 0 });
    assert.deepEqual(settings.ranchOptions, {});
  }
  assert.deepEqual(decodeDesktopPlantingSettings(zipped({ FuseMax: 'false', FuseSeed: -3, AutoSaleFuseEdt: 100000 })).farmOptions,
    { fuseMode: '数量最多种子' });
});

test('小摊逐格导入使用零基键，跳过缓存并保留同格及其他货架未提供的设置', t => {
  const db = openDb(mkdtempSync(join(tmpdir(), 'qqhelper-shelves-')));
  t.after(() => db.close());
  const account = upsertAccount('920055');
  saveOptions(account.id, 'farm', { xtShelfSales: { 1: { fallbackCrops: '31/12', upgrade: true }, 3: { cropId: 80 } } });
  const settings = decodeDesktopPlantingSettings(zipped({ '0.XTSaleMoney': false, '0.XTSaleEdt': 1, '0.XTMoneyEdt': 0,
    '0.CropID': 25, '1.XTAutoAD': true, '1.XTLevelUpQuality': false, '0.cache.XTLevelUpShelf': false, '2.XTSaleEdt': 9 }));
  importDesktopPlantingSettings(account.id, settings);
  assert.deepEqual(loadOptions(account.id, 'farm', FARM_DEFAULTS).xtShelfSales, {
    1: { fallbackCrops: '31/12', upgrade: true, enabled: false, currency: '金币', priceMode: '最大', cropId: 25 },
    2: { advertise: true, upgradeQuality: false }, 3: { cropId: 80 },
  });
});

test('小摊备选果实和两个购买名单分别保持顺序，空数组单独清除', () => {
  const read = doc => decodeDesktopPlantingSettings(zipped(doc)).farmOptions;
  assert.deepEqual(read({ '0.XTSaleCrops': [19, 3, 19, 2], '1.XTSaleCrops': [], '0.cache.XTSaleCrops': [21],
    XTFriCrops: [7, 11], XTADCrops: [11, 7] }), {
    xtShelfSales: { 1: { fallbackCrops: '19/3/2' }, 2: { fallbackCrops: '' } }, friCrops: '7/11', xtAdCrops: '11/7',
  });
  assert.deepEqual(read({ '0.XTSaleCrops': [1, null], XTFriCrops: [], XTADCrops: '4/7' }), { friCrops: '' });
});

test('小摊分别导入好友、广告和 NPC 的币种及购买条件', () => {
  const settings = decodeDesktopPlantingSettings(zipped({ AutoSaleNPC: false, XTNOFull: true, AutoSaleNPCEdt: 1,
    BuyFromFri: true, BuyFromAD: false, FriendType: 1, XTQQNumEdt: '9007199254740993',
    BuyFriMoneyType: 2, BuyADMoneyType: 1, BuyFriCropType: 1, XTBuyOrder: false, XTBuyWork: true, XTBuyLeast: false }));
  assert.deepEqual(settings.farmOptions, { autoSaleNpc: false, xtNoFull: true, autoSaleNpcCurrency: '金币',
    buyFromFri: true, buyFromAd: false, xtFriendType: '指定好友', xtQqNum: '9007199254740993',
    buyFriMoneyType: '金币', buyAdMoneyType: '点券', buyFriCropType: '指定', xtBuyOrder: false, xtBuyWork: true, xtBuyLeast: false });
  assert.deepEqual(settings.ranchOptions, {});
  assert.deepEqual(decodeDesktopPlantingSettings(zipped({ XTQQNumEdt: '', FriendType: 2, BuyADMoneyType: '0' })).farmOptions,
    { xtQqNum: '', buyAdMoneyType: '任意' });
});

test('部分兑换旧档仅更新有效的独立商品开关，重复导入保留结果', t => {
  const db = openDb(mkdtempSync(join(tmpdir(), 'qqhelper-exchange-')));
  t.after(() => db.close());
  const account = upsertAccount('920056');
  saveOptions(account.id, 'farm', { mpExchangeItems: ['闪避碎片', '吸血碎片'], qtExchangeItems: ['初级零件'],
    familyXianBiExchange: ['黑魔晶', '科技点'] });
  const settings = decodeDesktopPlantingSettings(zipped({ MPExchange_BJ: true, MPExchange_SB: false,
    MPExchange_XX: 'bad', QTExchange_GZJK: true, MP_XB_HMJ: false }));
  for (let attempt = 0; attempt < 2; attempt++) {
    importDesktopPlantingSettings(account.id, settings);
    const farm = loadOptions(account.id, 'farm', FARM_DEFAULTS);
    assert.deepEqual(farm.mpExchangeItems, ['吸血碎片', '暴击碎片']);
    assert.deepEqual(farm.qtExchangeItems, ['初级零件', '改装晶块']);
    assert.deepEqual(farm.familyXianBiExchange, ['科技点']);
  }
});

test('家族旧设置独立恢复成员操作、贡献兑换及仙币商品', () => {
  const choices = ['红色营养液', '黄色营养液', '白色营养液', '红色&白色营养液', '黄色&白色营养液'];
  for (const [idx, item] of choices.entries()) {
    const { farmOptions, ranchOptions } = decodeDesktopPlantingSettings(zipped({ JZExchange: false, JZExchangeCmb: idx,
      AutoAcceptFamily: true, AutoJoinFamily: false, AutoOutFamily: false, AutoFamilySignJS: true,
      MP_XB_ZQ: true, MP_XB_HMJ: false, MP_XB_TJWCD: true, MPExchange_BJ: true }));
    assert.deepEqual(farmOptions, { jzExchange: false, jzExchangeItem: item, autoAcceptFamily: true,
      autoJoinFamily: false, autoOutFamily: false, autoFamilySignJs: true, familyXianBiExchange: ['朱雀1阶', '特级忘尘丹'],
      mpExchangeItems: ['暴击碎片'] });
    assert.deepEqual(ranchOptions, {});
  }
  assert.deepEqual(decodeDesktopPlantingSettings(zipped({ MP_XB_HMJ: false, JZExchangeCmb: 5 })).farmOptions, { familyXianBiExchange: [] });
});

test('深海探险恢复禁派艇号、升级边界与独立兑换名单', () => {
  const { farmOptions, ranchOptions } = decodeDesktopPlantingSettings(zipped({ QTAuto: true, QTAutoOil: false,
    QTAutoGo: true, QTBanNumb: true, QTBanNumbEdt: '1/12/15', QTAutoLevelUpNumb: 15, QTAutoLevelUpToDeep: 118,
    QTAutoOrderLow: 2, QTAutoOrder_Much: false, QTExchange_CJLJ: true, QTExchange_GZJK: true,
    QTExchange_3se: false, MPExchange_BJ: true }));
  assert.deepEqual(farmOptions, { qtAuto: true, qtAutoOil: false, qtAutoGo: true, qtBanNumb: true, qtBanNumbList: '1/12/15',
    qtAutoLevelUpNumb: 15, qtAutoLevelUpToDeep: 118, qtAutoOrderLow: 2, qtAutoOrderMuch: false,
    qtExchangeItems: ['初级零件', '改装晶块'], mpExchangeItems: ['暴击碎片'] });
  assert.deepEqual(ranchOptions, {});
  assert.deepEqual(decodeDesktopPlantingSettings(zipped({ QTAutoLevelUpToDeep: 4, QTAutoOrderLow: 7,
    QTAutoLevelUpNumb: 16, QTExchange_GZJK: false, QTBanNumbEdt: '' })).farmOptions, { qtExchangeItems: [], qtBanNumbList: '' });
});

test('魔法池地块、守卫、绿液和兑换名单从独立原版键恢复', () => {
  const { farmOptions, ranchOptions } = decodeDesktopPlantingSettings(zipped({ AutoMagicPool: true, MPAutoPK: false,
    MPLowHP: 0, MPLowXL: 36, MPXuanYuanFirstEdt: 99, MPSPGreen_XuanYuan: true, MPToolBox: 1,
    MPExchange_BJ: true, MPExchange_XX: false, MPExchange_JLZSSP: true }));
  assert.deepEqual(farmOptions, { autoMagicPool: true, mpAutoPk: false, mpLowHpLands: 0, mpLowXlLands: 36,
    mpXuanYuanFirstCount: 99, mpSpGreenXuanYuan: true, mpToolTarget: '最高级', mpExchangeItems: ['暴击碎片', '精良战士饰品'] });
  assert.deepEqual(ranchOptions, {});
  assert.deepEqual(decodeDesktopPlantingSettings(zipped({ MPExchange_Red: false })).farmOptions, { mpExchangeItems: [] });
  assert.deepEqual(decodeDesktopPlantingSettings(zipped({ MPLowHP: 37, MPToolBox: 2, MPExchange_BJ: 'true' })).farmOptions, {});
});

test('通天塔设置恢复阵容、绝对损血值、退层门槛及独立开关', () => {
  for (const [idx, squad] of ['全上', '1个', '2个', '3个', '4个'].entries()) {
    const level = idx ? 999 : 6, blood = idx ? 99999 : 1;
    const { farmOptions, ranchOptions } = decodeDesktopPlantingSettings(zipped({ AutoMPTowerCmb: idx, AutoMPTower: true,
      AutoDown5Edt: level, AutoDown5BloodEdt: blood, MPNOUP: false, MPTowerNOFeed: true,
      AutoDown5: false, AutoDown5Blood: true, OnlyBoss: false, NOZhuZao: true }));
    assert.deepEqual(farmOptions, { autoMpTowerSquad: squad, autoMpTower: true, autoDown5Floor: level,
      autoDown5BloodPct: blood, mpNoUp: false, mpTowerNoFeed: true, autoDown5: false, autoDown5Blood: true,
      onlyBoss: false, noZhuZao: true });
    assert.deepEqual(ranchOptions, {});
  }
  assert.deepEqual(decodeDesktopPlantingSettings(zipped({ AutoMPTowerCmb: 5, AutoDown5Edt: 1000,
    AutoDown5BloodEdt: 0, OnlyBoss: 'true' })).farmOptions, { onlyBoss: true });
});

test('节气设置恢复原版拼写、订单边界与零基种子、商店、祝福索引', () => {
  const { farmOptions, ranchOptions } = decodeDesktopPlantingSettings(zipped({ HBFirstSeedEdt: 3, HBWeekSocreLimit: false,
    HBFirstWeekSocreLimit: true, HBNoScrougeSeed: true, HBAutoShopBuyEdt: 11, HBWishSkillEdt: 5, HBWishSkill: false,
    HBOrderKeepCmb: 6, HBOrderLastOneEdt: 0, HBOrderSunRadioEdt: 14, HBWeekSocreLimitEdt: 10000, HBTodayOrderLimitEdt: 1 }));
  assert.deepEqual(farmOptions, { hbFirstSeedIdx: '4', hbWeekScoreLimit: false, hbFirstWeekScoreLimit: true,
    hbNoScroungeSeed: true, hbAutoShopBuyItem: '黄色营养液', hbWishSkillItem: '收获经验', hbWishSkill: false,
    hbOrderKeep: '所有订单', hbOrderLastOneMax: 0, hbOrderSunRadioMin: 14, hbWeekScoreLimitMax: 10000, hbTodayOrderLimitMax: 1 });
  assert.deepEqual(ranchOptions, {});
  assert.deepEqual(decodeDesktopPlantingSettings(zipped({ HBFirstSeedEdt: 4, HBOrderSunRadioEdt: 8,
    HBWeekSocreLimitEdt: 199, HBAutoShopBuyEdt: 12, HBWishSkillEdt: '1', HBOrderLastOneEdt: 10 })).farmOptions,
    { hbWishSkillItem: '铲地获得种子概率' });
});

test('许愿树礼物与幸运星策略按两份独立的原版下拉索引恢复', () => {
  const gifts = ['random', 'fertilizerFirst', 'fishFoodFirst', 'seedFirst', 'expFirst', 'crystalFirst'];
  const pools = ['restFirst', 'allWish', 'advanceOnly', 'keepOnly'];
  for (const [g, wishGift] of gifts.entries()) {
    for (const [p, wishPool] of pools.entries()) {
      const settings = decodeDesktopPlantingSettings(zipped({ WishGiftBox: g, WishPoolEdt: p }));
      assert.deepEqual(settings.farmOptions, { wishGift, wishPool });
      assert.deepEqual(settings.ranchOptions, {});
    }
  }
  assert.deepEqual(decodeDesktopPlantingSettings(zipped({ WishGiftBox: 6, WishPoolEdt: 3 })).farmOptions, { wishPool: 'keepOnly' });
  assert.deepEqual(decodeDesktopPlantingSettings(zipped({ WishGiftBox: '1', WishPoolEdt: -1 })).farmOptions,
    { wishGift: 'fertilizerFirst' });
});

test('鱼塘导入按原版优先级处理八种选鱼组合并保留鱼苗与珍珠兑换', () => {
  const rewards = ['白色营养液', '黄色营养液', '升级所需稀有鱼碎片', '白色&黄色营养液', '白色&黄色营养液和升级所需稀有鱼碎片', '未三星鱼碎片'];
  for (let mask = 0; mask < 8; mask++) {
    const selected = Boolean(mask & 4), coins = Boolean(mask & 2), coupons = Boolean(mask & 1);
    const { farmOptions, ranchOptions } = decodeDesktopPlantingSettings(zipped({ SelectedFish: selected, TopMoneyFish: coins,
      TopDQFish: coupons, FishID: mask, AutoExchangeMussleEdt: mask % 6, AutoBuyFish: selected, FishBag: coins,
      NOHarvestFish: coupons, AutoMussles: !selected, AutoExchangeMussle: !coins, MustDouble: !coupons, LevelUpPool: selected }));
    assert.deepEqual(farmOptions, { fishStockMode: selected ? '只下面打钩的鱼苗' : coins ? '放养最赚金币' : '放养最赚点券',
      fishStockId: mask, autoExchangeMusselItem: rewards[mask % 6], autoBuyFish: selected, fishBagFirst: coins,
      noHarvestFish: coupons, autoMussels: !selected, autoExchangeMussel: !coins, mustDouble: !coupons, levelUpPool: selected });
    assert.deepEqual(ranchOptions, {});
  }
  assert.deepEqual(decodeDesktopPlantingSettings(zipped({ FishID: -1, AutoExchangeMussleEdt: 6, SelectedFish: 'false' })).farmOptions,
    { fishStockMode: '只下面打钩的鱼苗' });
  assert.deepEqual(decodeDesktopPlantingSettings(zipped({ TopMoneyFish: true })).farmOptions, { fishStockMode: '放养最赚金币' });
});

test('加工坊旧设置保留库存、秘方、产量、等级及三个策略', () => {
  const strategies = ['每个都加工达到库存N个', '加工够材料中最赚点券的', '加工下面打钩的'];
  for (const [index, strategy] of strategies.entries()) {
    const id = [0, 53, 107][index], level = [1, 10, 20][index], count = [1, 2, 1][index], stock = [1, 34, 99][index];
    const { farmOptions, ranchOptions } = decodeDesktopPlantingSettings(zipped({
      AutoWorkUpgrade: index === 0, AutoWorkRecipe: index === 1, WorkUseCDTool: index === 2, AutoSaleRecipe: index !== 0,
      AutoWorkUpgradeEdt: level, AutoWorkRecipeEdt: count, RadioGroup_WorkEdt: stock, WorkChooseID: id, RadioGroup_Work: index,
    }));
    assert.deepEqual(farmOptions, { autoWorkUpgrade: index === 0, autoWorkRecipe: index === 1, workUseCdTool: index === 2,
      autoSaleRecipe: index !== 0, autoWorkUpgradeLevel: level, autoWorkRecipeCount: count, workStockTarget: stock,
      workSelectedRecipeId: id, workStrategy: strategy });
    assert.deepEqual(ranchOptions, {});
  }
  assert.deepEqual(decodeDesktopPlantingSettings(zipped({ AutoWorkUpgradeEdt: 21, AutoWorkRecipeEdt: 3,
    RadioGroup_WorkEdt: 100, WorkChooseID: -1, RadioGroup_Work: '1' })).farmOptions,
    { workSelectedRecipeId: -1, workStrategy: strategies[1] });
  for (const [text, level] of [['1', 1], ['02', 2], ['20', 20]]) {
    assert.deepEqual(decodeDesktopPlantingSettings(zipped({ AutoWorkUpgradeEdt: text })).farmOptions,
      { autoWorkUpgradeLevel: level });
  }
  for (const text of ['', '0', '21', '002', '1.5']) {
    assert.deepEqual(decodeDesktopPlantingSettings(zipped({ AutoWorkUpgradeEdt: text })).farmOptions, {});
  }
});

test('运输设置迁移独立读取订单过滤、刷新卡和换单开关', () => {
  const types = ['点券订单', '点券和金币订单', '点券和经验订单', '金币订单', '金币和经验订单', '经验订单', '所有订单(不换单)'];
  for (const [index, type] of types.entries()) {
    const paid = index % 2 === 1;
    const options = decodeDesktopPlantingSettings(zipped({ AutoCommitFlyID: index, AutoUseFlyToolEdt: Number(paid),
      AutoFreshFlyEdt: Number(!paid), AutoUseFlyTool: paid, NOWorkOrder: !paid }));
    assert.deepEqual(options.farmOptions, { autoCommitFlyId: type, autoUseFlyToolEdt: paid ? '免费和付费刷新卡' : '免费刷新卡',
      autoFreshFlyEdt: paid ? '用免费刷新卡加速' : '不加速', autoUseFlyTool: paid, noWorkOrder: !paid });
    assert.deepEqual(options.ranchOptions, {});
  }
  assert.deepEqual(decodeDesktopPlantingSettings(zipped({ AutoCommitFlyID: 7, AutoFreshFlyEdt: -1, AutoUseFlyToolEdt: '1' })).farmOptions,
    { autoUseFlyToolEdt: '免费和付费刷新卡' });
});

test('蜂巢迁移使用原版蜂蜜下拉顺序、等级边界和独立花粉开关', () => {
  for (const [index, mode] of ['keep', 'sell', 'upgrade'].entries()) {
    const level = [2, 14, 25][index];
    const stored = { AutoSellHoneyBox: index, AutoHiveUpgradeEdt: level, AutoHiveUpgrade: index === 0,
      AutoFeedHive: index === 1, NOPayFeed: index === 2, NOPayFeedButFree: index !== 1 };
    const { farmOptions, ranchOptions } = decodeDesktopPlantingSettings(zipped(stored));
    assert.deepEqual(farmOptions, { autoSellHoney: mode, autoHiveUpgradeLevel: level, autoHiveUpgrade: index === 0,
      autoFeedHive: index === 1, noPayFeed: index === 2, noPayFeedButFree: index !== 1 });
    assert.deepEqual(ranchOptions, {});
  }
  for (const [value, expected] of [[-1, { autoSellHoney: 'keep' }], [26, { autoSellHoney: 'keep' }],
    ['2', { autoHiveUpgradeLevel: 2, autoSellHoney: 'upgrade' }], [null, { autoSellHoney: 'keep' }]]) {
    assert.deepEqual(decodeDesktopPlantingSettings(zipped({ AutoHiveUpgradeEdt: value, AutoSellHoneyBox: value })).farmOptions, expected);
  }
});

test('压缩农场设置逐项迁移祝福、庭院、订单及加工开关', () => {
  const pairs = [
    ['NOWish', 'noWish'], ['NOMakeWish', 'noMakeWish'], ['NOToSelfWish', 'noToSelfWish'], ['NOAllStars', 'noAllStars'],
    ['AutoTimeFriend', 'autoTimeFriend'], ['TimeStopGift', 'timeStopGift'], ['TimeOnlyInRoom', 'timeOnlyInRoom'],
    ['NOPayWorkTool', 'noPayWorkTool'], ['ForZJOrder', 'forZjOrder'],
    ...[1, 24, 3, 5, 6, 7, 8].map(i => [`AutoCommit${i}`, `autoCommit${i}`]),
  ];
  for (const [key, field] of pairs) {
    for (const value of [true, false, 'false', 1]) {
      const settings = decodeDesktopPlantingSettings(zipped({ [key]: value }));
      assert.deepEqual(settings.farmOptions, { [field]: Boolean(value) }, key);
      assert.deepEqual(settings.ranchOptions, {}, key);
    }
  }
});

test('原版好友名单保留未加引号的相邻长 UID，独立导入农牧排除开关', () => {
  const settings = decodeDesktopPlantingSettings(deflateSync('{"WhiteList":[{"uId":9007199254740992},'
    + '{"uId":9007199254740993},{"uId":9007199254740993},{"uId":"9223372036854775807"}],'
    + '"NCWhiteNoScrounge":true,"NCWhiteNoHelp":false,"NCWhiteNOBad":true,"MCWhiteNoScrounge":false,"MCWhiteNoHelp":true}'));
  assert.deepEqual(settings.whiteList, ['9007199254740992', '9007199254740993', '9223372036854775807']);
  assert.deepEqual(settings.farmOptions, { ncWhiteNoScrounge: true, ncWhiteNoHelp: false, ncWhiteNoBad: true });
  assert.deepEqual(settings.ranchOptions, { mcWhiteNoScrounge: false, mcWhiteNoHelp: true });
  assert.equal(decodeDesktopPlantingSettings(zipped({ WhiteList: [{ uId: 'bad' }] })).whiteList, undefined);
  const mixed = decodeDesktopPlantingSettings(deflateSync('{"WhiteList":[{"uin":31},{"uId":"","uin":9007199254740993},'
    + '{"uId":"41","uin":51},{"uId":"31"}],"WishList":[{"uin":31}]}'));
  assert.deepEqual(mixed.whiteList, ['31', '9007199254740993', '41']);
  assert.equal(mixed.wishList, undefined);
  const emptyRows = [{}, { uId: '', uin: '' }];
  assert.deepEqual(decodeDesktopPlantingSettings(zipped({ WhiteList: [
    { uId: '31' }, ...emptyRows, { uin: '32' },
  ] })).whiteList, ['31', '32']);
  assert.deepEqual(decodeDesktopPlantingSettings(zipped({ WhiteList: emptyRows })).whiteList, []);
  assert.equal(decodeDesktopPlantingSettings(zipped({ WishList: emptyRows })).wishList, undefined);
});

test('农场工作与休息按三位编辑框导入，独立于牧场设置', () => {
  const { farmOptions, ranchOptions } = decodeDesktopPlantingSettings(zipped({
    WorkRest: false, WorkTime: '005', RestTime: 999, MCWorkRest: true, MCWorkTime: '030', MCRestTime: '007',
  }));
  assert.deepEqual(farmOptions, { restDelay: false, workMinutes: 5, restDelayMinutes: 999 });
  assert.deepEqual(ranchOptions, { restDelay: true, workMinutes: 30, restDelayMinutes: 7 });
  assert.deepEqual(decodeDesktopPlantingSettings(zipped({ WorkTime: 0, RestTime: '000' })).farmOptions,
    { workMinutes: 0, restDelayMinutes: 0 });
  for (const value of ['0001', '', -1, 1000, 1.5]) {
    assert.deepEqual(decodeDesktopPlantingSettings(zipped({ WorkTime: value, RestTime: value })).farmOptions, {});
  }
});

test('农场校时保留关闭状态和独立分钟，兼容保存文本与默认整数', () => {
  for (const [stored, expected] of [['005', 5], [120, 120], ['0', 0], ['999', 999]]) {
    const settings = decodeDesktopPlantingSettings(zipped({
      CheckTime: false, CheckServerTimeNum: stored, MCCheckTime: true, MCCheckServerTimeNum: '240',
    }));
    assert.deepEqual(settings.farmOptions, { checkServerTime: false, checkServerTimeMinutes: expected });
    assert.deepEqual(settings.ranchOptions, { checkServerTime: true, checkServerTimeMinutes: 240 });
  }
  for (const invalid of ['', '2.5', '1000', -1]) {
    assert.deepEqual(decodeDesktopPlantingSettings(zipped({ CheckServerTimeNum: invalid })).farmOptions, {});
  }
});

test('牧场工作休息和校时从旧值分别恢复，关闭开关仍保存分钟数', () => {
  for (const [work, sync, workEnabled, syncEnabled] of [
    [0, 'false', false, true], ['0', '', true, false], [null, 0, false, false],
  ]) {
    const { ranchOptions, farmOptions } = decodeDesktopPlantingSettings(zipped({
      MCWorkRest: work, MCCheckTime: sync, MCWorkTime: '030', MCRestTime: '007', MCCheckServerTimeNum: '240',
    }));
    assert.deepEqual(ranchOptions, { restDelay: workEnabled, checkServerTime: syncEnabled,
      workMinutes: 30, restDelayMinutes: 7, checkServerTimeMinutes: 240 });
    assert.deepEqual(farmOptions, {});
  }
});

test('原版共享 CloseIsMin 同时导入两页，缺键保留旧设置', () => {
  for (const value of [true, false, undefined, 'false', '0', '', 1, 0, null]) {
    const settings = decodeDesktopPlantingSettings(zipped({ CloseIsMin: value }));
    const expected = value === undefined ? {} : { closeIsMin: Boolean(value) };
    assert.deepEqual(settings.farmOptions, expected);
    assert.deepEqual(settings.ranchOptions, expected);
  }
});

test('共用的窗口设置随账号入库，重开后仍可用数值零关闭', () => {
  const dir = mkdtempSync(join(tmpdir(), 'qqhelper-ranch-close-'));
  const decode = fields => decodeDesktopPlantingSettings(zipped(fields));
  let db = openDb(dir);
  try {
    const account = upsertAccount('910191', '', 0, '', '', '', decode({ CloseIsMin: 'false' }));
    const other = upsertAccount('910192', '', 0, '', '', '', decode({ CloseIsMin: true }));
    const flags = id => [loadOptions(id, 'farm', FARM_DEFAULTS).closeIsMin, loadOptions(id, 'ranch', RANCH_DEFAULTS).closeIsMin];
    importDesktopPlantingSettings(account.id, decode({}));
    db.close();
    db = openDb(dir);
    assert.deepEqual(flags(account.id), [true, true]);
    importDesktopPlantingSettings(account.id, decode({ CloseIsMin: 0 }));
    assert.deepEqual(flags(account.id), [false, false]);
    assert.deepEqual(flags(other.id), [true, true]);
  } finally { db.close(); }
});

test('牧场一键档位取整数低位，导入时保留独立保存的偷取延时', () => {
  for (const [token, preset] of [['"00"', '默认'], ['9007199254740993', '秒偷'], ['"+$2"', '安全'],
    ['1.5', '安全'], ['true', '秒偷'], ['3', undefined]]) {
    const { farmOptions, ranchOptions } = decodeDesktopPlantingSettings(deflateSync(
      `{"MCOneKeySet":${token},"MCScroungeDelay":true,"NCOneKeySet":0}`));
    assert.deepEqual(farmOptions, { oneKeyPreset: '默认' });
    assert.deepEqual(ranchOptions, { scroungeDelay: true, ...(preset === undefined ? {} : { oneKeyPreset: preset }) });
  }
  assert.deepEqual(decodeDesktopPlantingSettings(zipped({})).ranchOptions, {});
});

test('分别迁移农牧巡检开关、原版数字文本、固定下限和模式', () => {
  const settings = decodeDesktopPlantingSettings(zipped({
    FriendHelp: false, LowLevel: true, LowLevelNum: '031', ScroungeDelay: true, ScroungeDelayH: 99999,
    isDog: true, HelpScan: false, HelpScanNum: 63, NCNoScrounge: true, NoFish: false,
    NoRedLand: true, AutoBad: false, ScanFriendRest: true, ScanFriendNum: '17', ScanFriendRestH: 20,
    ScanFriendDelayH: 1700, NCOneKeySet: 2,
    MCFriendHelp: true, MCLowLevel: false, MCLowLevelNum: 54, MCScroungeDelay: false, MCScroungeDelayH: 520,
    isHunter: false, MCHelpScan: true, MCHelpScanNum: 10, MCNoScrounge: false, FriendPost: true,
    FullPost: false, AutoFeed: true, MCScanFriendRest: false, MCScanFriendNum: 36, MCScanFriendRestH: 45,
    MCScanFriendDelayH: 10000, MCOneKeySet: 1,
    ScroungeDelayL: 200, MCScanFriendRestL: 19, ScanFriendDelayL: 600,
  }));
  assert.deepEqual(settings.farmOptions, {
    friendHelp: false, lowLevel: true, lowLevelValue: 31, scroungeDelay: true, scroungeDelayLow: 100, scroungeDelayHigh: 99999,
    isDog: true, helpScan: false, helpScanMinutes: 63, noScrounge: true, noFish: false, noRedLand: true, autoBad: false,
    scanFriendRest: true, scanFriendEvery: 17, scanFriendRestLow: 15, scanFriendRestHigh: 20,
    scanFriendDelayLow: 500, scanFriendDelayHigh: 1700, oneKeyPreset: '安全',
  });
  assert.deepEqual(settings.ranchOptions, {
    friendHelp: true, lowLevel: false, lowLevelValue: 54, scroungeDelay: false, scroungeDelayLow: 100, scroungeDelayHigh: 520,
    isHunter: false, helpScan: true, helpScanMinutes: 10, noScrounge: false, friendPost: true,
    fullPost: false, autoFeed: true, scanFriendRest: false, scanFriendEvery: 36, scanFriendRestLow: 15, scanFriendRestHigh: 45,
    scanFriendDelayLow: 500, scanFriendDelayHigh: 10000, oneKeyPreset: '秒偷',
  });
  const invalid = decodeDesktopPlantingSettings(zipped({ HelpScanNum: 9, ScanFriendRestH: 14, ScanFriendNum: '0',
    MCHelpScanNum: '10', MCLowLevelNum: '4.3', MCScroungeDelayH: 100000, MCScanFriendRestH: 46, MCOneKeySet: 3 }));
  assert.deepEqual(invalid.farmOptions, { scanFriendEvery: 0 });
  assert.deepEqual(invalid.ranchOptions, {});
});

test('原版逐地键按零基菜地、VIP 分界和一基时光编号读出，保留正式设置并忽略缓存键', () => {
  const input = Buffer.concat([
    Buffer.from('{"Ignored":"', 'ascii'), Buffer.from([0xb2, 0xe2, 0xca, 0xd4]),
    Buffer.from('","0.AutoPlant":true,"29.LandSetCmb":10,"30.LandSetCmb":1,"30.SeedID":6,"30.cache.SeedID":9,'
      + '"32.AutoPlant":true,"32.SameToPre":true,"32.LandSetCmb":1,"32.SeedID":6,"32.LandSetCmbTwo":5,"32.SeedIDTwo":12,'
      + '"32.TimeAutoPlant":true,"32.TimeSameToPre":true,"32.TimeLandSetCmb":9,"32.TimeSeedID":14,'
      + '"31.TimeSameToPre":true,"33.TimeLandSetCmb":-1,"38.AutoPlant":true,"0.TimeAutoPlant":true,"5.cache.AutoPlant":true,'
      + '"SeedsLock":[{"cId":8}],"SeedsSaleLock":[]}', 'ascii'),
  ]);
  const settings = decodeDesktopPlantingSettings(deflateSync(input));
  assert.deepEqual(Object.keys(settings.farmPlotRules), ['1', '30', 'V1', 'V3']);
  assert.equal(settings.farmPlotRules[1].enabled, true);
  assert.equal(settings.farmPlotRules[30].primary, '节气种子');
  assert.equal(settings.farmPlotRules.V1.primarySeedId, 6);
  assert.equal(settings.farmPlotRules.V1.enabled, false);
  assert.deepEqual(settings.farmPlotRules.V3, { enabled: true, inheritPrevious: true, inheritanceSaved: true,
    primary: '列表打钩种子', primarySeedId: 6, fallback: '列表打钩种子', fallbackSeedId: 12 });
  assert.deepEqual(settings.timeLandRules[32], { enabled: true, inheritPrevious: true, inheritanceSaved: true,
    primary: '点亮3星图鉴', primarySeedId: 14, fallback: '订单缺少果实种子', fallbackSeedId: 0 });
  assert.equal(settings.timeLandRules[31].inheritPrevious, false);
  assert.deepEqual(settings.locks, { SeedsLock: [{ cId: 8 }], SeedsSaleLock: [] });
  assert.equal(settings.skippedPlots, 3);
  assert.throws(() => decodeDesktopPlantingSettings(zipped([])), /JSON 对象/);
});

test('时光地作业逐字段回退到无编号键，地块显式关闭和零值优先', () => {
  const settings = decodeDesktopPlantingSettings(zipped({
    TimeAutoPlant: true, TimeSameToPre: true, TimeLandSetCmb: 1, TimeSeedID: 67,
    TimeLandSetCmbTwo: 5, TimeSeedIDTwo: 68, '32.TimeAutoPlant': false, '32.TimeSeedID': 0,
    '32.cache.TimeSeedIDTwo': 90, '31.TimeSeedID': 12, '1.SeedID': 11,
  }));
  assert.deepEqual(settings.timeLandRules[32], { enabled: false, inheritPrevious: true, inheritanceSaved: true,
    primary: '列表打钩种子', primarySeedId: 0, fallback: '列表打钩种子', fallbackSeedId: 68 });
  assert.equal(settings.timeLandRules[31].enabled, true);
  assert.equal(settings.timeLandRules[31].inheritPrevious, false);
  assert.equal(settings.farmPlotRules[2].enabled, false);
});

test('按原版存储类型读取施肥和日常作业，共用延迟设置同时进入农场与牧场', () => {
  const decoded = decodeDesktopPlantingSettings(zipped({
    AutoToolCmb: 1, FirstToolBox: 7, UseDQTool: true, UseDQFishTool: false,
    NOHarvest: true, NOHarvestEdt: 150, AutoNCFreshExp: false, AutoNCFreshExpOnly: true,
    AutoMCFreshExp: false, AutoMCFreshExpOnly: true,
    RefreshMyFarm: false, RefreshMyFarmNum: 15, RefreshMyPasture: true, RefreshMyPastureNum: 45,
    MyHelp: false, MyMCHelp: true, OpenGlodLand: true, OpenVIPLand: false, Open4Land: true,
    AutoFreshTimeExpOnly: true, TimeAutoTool: true, TimeOnlyTopLand: false,
    NCLoginSign: true, MCLoginSign: false, timeAutoTool: false, Open2Land: 'true',
  }));
  assert.deepEqual(decoded.farmOptions, {
    fertilizeRule: 'beforeHarvest', firstToolPriority: '7', useDqTool: true, useDqFish: false,
    noHarvest: true, noHarvestMinutes: 150, autoFreshExp: false, autoFreshExpOnly: true,
    refreshMyFarm: false, refreshMyFarmMinutes: 15, myHelp: false, openGlodLand: true,
    openViPLand: false, open2Land: true, open4Land: true, autoFreshTimeExpOnly: true, timeAutoTool: true,
    timeOnlyTopLand: false, closeLoginSign: true,
  });
  assert.deepEqual(decoded.ranchOptions, {
    noHarvest: true, noHarvestMinutes: 150, autoFreshExp: false, autoFreshExpOnly: true,
    refreshMyPasture: true, refreshMyPastureMinutes: 45, myHelp: true, closeLoginSign: false,
  });
  const unsupported = decodeDesktopPlantingSettings(zipped({ AutoToolCmb: 3, FirstToolBox: -1,
    RefreshMyFarmNum: 14, RefreshMyPastureNum: 121, NOHarvestEdt: 2881, NOHarvest: 1 }));
  assert.deepEqual(unsupported.farmOptions, { noHarvest: true });
  assert.deepEqual(unsupported.ranchOptions, { noHarvest: true });
  const switches = { MCUseTool: 0, NOHarvest: '', AutoMCFreshExp: '0', AutoMCFreshExpOnly: null };
  assert.deepEqual(decodeDesktopPlantingSettings(zipped(switches)).ranchOptions, {
    useTool: false, noHarvest: false, autoFreshExp: true, autoFreshExpOnly: false,
  });
});

test('有版本的农场主档按原版顺序覆盖旧值，备份读取保留保存值', () => {
  const fields = { WishGiftBox: 2, FriendHelp: false, TimeStopGift: true, OpenTimeLand: false };
  const read = version => decodeDesktopPlantingSettings(zipped({ ...fields, version })).farmOptions;
  assert.equal(read(1542).wishGift, 'fishFoodFirst');
  assert.equal(read(1541).wishGift, 'fertilizerFirst');
  assert.equal(read(1541).friendHelp, false);
  assert.deepEqual(read(1540), { wishGift: 'fertilizerFirst', friendHelp: true, timeStopGift: true, openTimeLand: false,
    jzExchangeItem: '红色&白色营养液', autoBad: false, beikeExchangeYouji: true, autoExchangeDqLow: 1 });
  assert.equal(read(1539).timeStopGift, true);
  assert.equal(read(1538).timeStopGift, false);
  assert.equal(read(1537).timeStopGift, true);
  assert.equal(read(1536).openTimeLand, false);
  assert.equal(read(1535).openTimeLand, true);
  const root = mkdtempSync(join(tmpdir(), 'qqhelper-versioned-backup-'));
  const path = join(root, 'setting.dat');
  writeFileSync(path + '.bak', zipped({ ...fields, version: 1538 }));
  assert.deepEqual(readDesktopPlantingSettings(path).settings.farmOptions, read(undefined));
});

test('主档 JSON 截断时对恢复的备份执行版本迁移，直接读取备份保留保存值', () => {
  const path = join(mkdtempSync(join(tmpdir(), 'qqhelper-json-recovery-')), 'setting.dat');
  const broken = deflateSync('{"version":');
  const backup = zipped({ version: 1538, TimeStopGift: true });
  writeFileSync(path, broken);
  writeFileSync(path + '.bak', backup);
  const recovered = readDesktopPlantingSettings(path);
  assert.equal(recovered.source, path + '.bak');
  assert.equal(recovered.settings.farmOptions.timeStopGift, false);
  assert.equal(readDesktopPlantingSettings(path + '.bak').settings.farmOptions.timeStopGift, true);
  assert.deepEqual(readFileSync(path), broken);
  assert.deepEqual(readFileSync(path + '.bak'), backup);
});

test('1535 主档重写时光地的原始键 0 至 29，保留 30 号地', () => {
  const saved = { '0.TimeAutoPlant': false, '19.TimeSeedID': 77, '20.TimeSeedID': 88, '30.TimeSeedID': 99 };
  const rules = (version, source) => decodeDesktopPlantingSettings(zipped({ version, ...saved }), source).timeLandRules;
  const upgraded = rules(1535, 'primary');
  assert.equal(upgraded[0], undefined);
  assert.equal(upgraded[19].primary, '节气种子');
  assert.equal(upgraded[19].primarySeedId, 0);
  assert.equal(upgraded[20].primary, '订单缺少果实种子');
  assert.equal(upgraded[20].primarySeedId, 0);
  assert.deepEqual(upgraded[29], upgraded[20]);
  assert.equal(upgraded[30].primarySeedId, 99);
  assert.equal(rules(1536, 'primary')[19].primarySeedId, 77);
  assert.deepEqual(rules(1535, 'backup'), rules(1536, 'primary'));
});

test('原版按有符号整数比较版本，负版本主档进入全部升级分支', () => {
  const read = (version, source) => decodeDesktopPlantingSettings(zipped({
    version, '19.TimeSeedID': 77, MPExchangeCmb: 1, FriendHelp: false,
  }), source);
  for (const version of [-1, -4294967296]) {
    assert.deepEqual(read(version, 'primary'), read(0, 'primary'));
    assert.deepEqual(read(version, 'backup'), read(undefined, 'backup'));
  }
  assert.equal(read(-1, 'primary').timeLandRules[19].primarySeedId, 0);
  assert.deepEqual(read(-1, 'primary').farmOptions.mpExchangeItems, ['黄色营养液']);
  assert.equal(read(-1, 'primary').farmOptions.friendHelp, true);
});

test('旧主档的节气、好友与深海升级分别以保存版本为门槛', () => {
  const read = version => decodeDesktopPlantingSettings(zipped({ version })).farmOptions;
  for (const [version, values] of [
    [1535, { hbAutoShopBuy: true, hbWishSkill: true, hbAutoShopBuyItem: '节气点', hbWishSkillItem: '收获果实数量增加' }],
    [1534, { hbOnlyWeekSeed: true }],
    [1533, { hbOrderKeep: '点券和节气订单', autoHbOrderCommit: true, autoHbCommitLastDay: true }],
    [1478, { autoAcceptFriends: true }],
    [1476, { qtAutoUnlockOrder: true, qtAutoLevelUpNumb: 1, qtAutoLevelUpToDeep: 5 }],
    [1475, { qtAutoLevelUpDeep: true }],
    [1474, { qtAutoOrderLow: 2, qtExchangeItems: ['初级零件', '中级零件', '高级零件', '超级零件'] }],
    [1473, { qtAutoOrder: true }],
    [1472, { qtAuto: true, qtAutoOil: true, qtAutoGo: true }],
  ]) {
    const before = read(version - 1);
    const at = read(version);
    for (const [key, value] of Object.entries(values)) {
      assert.deepEqual(before[key], value, key);
      assert.equal(at[key], undefined, key);
    }
  }
});

test('版本 1471 以前的魔法池兑换按旧索引启用相应营养液', () => {
  for (const [choice, expected] of [[undefined, ['白色营养液']], [0, ['白色营养液']], [1, ['黄色营养液']],
    [2, ['白色营养液', '黄色营养液']], [3, undefined]]) {
    const read = version => decodeDesktopPlantingSettings(zipped({ version, MPExchangeCmb: choice })).farmOptions;
    assert.deepEqual(read(1470).mpExchangeItems, expected);
    assert.equal(read(1471).mpExchangeItems, undefined);
  }
});

test('设置优先读有效原件，主件损坏后使用备份，两份都失效时拒绝导入', () => {
  const directory = mkdtempSync(join(tmpdir(), 'qqhelper-desktop-planting-source-'));
  const path = join(directory, 'setting.dat');
  const primary = zipped({ '2.SeedID': 6 });
  const backup = zipped({ '2.SeedID': 8 });
  writeFileSync(path, primary);
  writeFileSync(`${path}.bak`, backup);
  assert.equal(readDesktopPlantingSettings(path).settings.farmPlotRules[3].primarySeedId, 6);
  writeFileSync(path, Buffer.from('incomplete'));
  const recovered = readDesktopPlantingSettings(path);
  assert.equal(recovered.source, `${path}.bak`);
  assert.equal(recovered.settings.farmPlotRules[3].primarySeedId, 8);
  assert.deepEqual(readFileSync(`${path}.bak`), backup);
  writeFileSync(`${path}.bak`, Buffer.from('incomplete'));
  assert.throws(() => readDesktopPlantingSettings(path), /无法读取原版/);
});

test('从原版目录按完整 QQ 号发现本账号设置，仅有备份时也可以迁移', () => {
  const root = mkdtempSync(join(tmpdir(), 'qqhelper-desktop-user-dirs-'));
  const other = join(root, '91001');
  const own = join(root, '910010');
  mkdirSync(other);
  mkdirSync(own);
  writeFileSync(join(root, 'setting.dat'), zipped({ '2.SeedID': 8 }));
  writeFileSync(join(other, 'setting.dat'), zipped({ '2.SeedID': 9 }));
  const backup = join(own, 'setting.dat.bak');
  writeFileSync(backup, zipped({ '2.SeedID': 10 }));
  assert.equal(discoverDesktopPlantingSettings(root, '910010').source, backup);
  assert.equal(discoverDesktopPlantingSettings(root, '910010').settings.farmPlotRules[3].primarySeedId, 10);
  assert.equal(discoverDesktopPlantingSettings(root, '91001').settings.farmPlotRules[3].primarySeedId, 9);
  assert.equal(discoverDesktopPlantingSettings(root, '91002'), undefined);
  assert.throws(() => discoverDesktopPlantingSettings(root, '../910010'), /数字 QQ 号/);
});

test('首次建立账号时在同一事务内应用原版已保存规则和锁，重新授权时沿用网页设置', () => {
  const directory = mkdtempSync(join(tmpdir(), 'qqhelper-desktop-planting-bootstrap-'));
  const database = openDb(directory);
  try {
    const settings = decodeDesktopPlantingSettings(zipped({
      '1.AutoPlant': true, '1.SameToPre': true, '1.LandSetCmb': 1, '1.SeedID': 8,
      '32.TimeAutoPlant': true, '32.TimeLandSetCmb': 1, '32.TimeSeedID': 14,
      AutoToolCmb: 1, MyMCHelp: false,
      SeedsLock: [{ cId: 9 }, { cId: 9 }], WhiteList: [{ uId: '9007199254740993' }],
    }));
    database.exec("CREATE TEMP TRIGGER reject_farm_bootstrap BEFORE INSERT ON settings WHEN NEW.section = 'farm' BEGIN SELECT RAISE(ABORT, 'fixture'); END");
    assert.throws(() => upsertAccount('910011', '启动设置', 0, 'fixture', '', '', settings), /fixture/);
    assert.equal(getAccount('910011'), undefined);
    assert.equal(database.prepare('SELECT count(*) AS count FROM settings').get().count, 0);
    database.exec('DROP TRIGGER reject_farm_bootstrap');
    const account = upsertAccount('910011', '启动设置', 0, 'fixture', '', '', settings);
    const farm = loadOptions(account.id, 'farm', FARM_DEFAULTS);
    assert.deepEqual(farm.farmPlotRules, settings.farmPlotRules);
    assert.deepEqual(farm.timeLandRules, settings.timeLandRules);
    assert.equal(farm.autoPlantTimeSeed, false);
    assert.equal(farm.fertilizeRule, 'beforeHarvest');
    assert.equal(loadOptions(account.id, 'ranch', RANCH_DEFAULTS).myHelp, false);
    assert.deepEqual(loadOptions(account.id, 'seedBagLocks', EMPTY_SEED_LOCKS), { SeedsLock: [{ cId: 9 }], SeedsSaleLock: [] });
    assert.deepEqual(loadOptions(account.id, 'friends', EMPTY_FRIEND_LISTS).white, ['9007199254740993']);

    saveOptions(account.id, 'farm', { ...farm, farmPlotRules: { 1: { enabled: false } } });
    saveOptions(account.id, 'friends', { ...EMPTY_FRIEND_LISTS, white: [910099] });
    upsertAccount(account.qq, '二次授权', 0, 'another fixture', '', '', settings);
    assert.deepEqual(loadOptions(account.id, 'farm', FARM_DEFAULTS).farmPlotRules, { 1: { enabled: false } });
    assert.deepEqual(loadOptions(account.id, 'friends', EMPTY_FRIEND_LISTS).white, [910099]);
    assert.equal(getAccount(account.qq).nickname, '二次授权');
  } finally {
    database.close();
  }
});

test('导入仅更新目标账号的地块和有提供的锁名单，失败时一起回滚', () => {
  const directory = mkdtempSync(join(tmpdir(), 'qqhelper-desktop-planting-db-'));
  let database = openDb(directory);
  try {
    const account = upsertAccount('910001', '首个测试账号', 0, 'fixture');
    const other = upsertAccount('910002', '另一个账号', 0);
    const original = { ...FARM_DEFAULTS, autoBuySeeds: false, farmPlotRules: { 9: { enabled: true } } };
    saveOptions(account.id, 'farm', original);
    saveOptions(account.id, 'global', { ...GLOBAL_DEFAULTS, autoWorkAfterLogin: false });
    saveOptions(account.id, 'seedBagLocks', { SeedsLock: [{ cId: 9 }], SeedsSaleLock: [{ cId: 10 }] });
    saveOptions(account.id, 'friends', { white: [910099, '9007199254740992'], bless: [910098], gift: [910097] });
    const settings = decodeDesktopPlantingSettings(zipped({
      '1.SameToPre': true, '1.AutoPlant': true, '1.LandSetCmb': 1, '1.SeedID': 8,
      '31.TimeAutoPlant': false, AutoToolCmb: 2, MyMCHelp: false, SeedsLock: [], WhiteList: [{ uId: '9007199254740993' }], token: 'ignored',
    }));
    database.exec("CREATE TEMP TRIGGER reject_friends BEFORE INSERT ON settings WHEN NEW.section = 'friends' BEGIN SELECT RAISE(ABORT, 'fixture'); END");
    assert.throws(() => importDesktopPlantingSettings(account.id, settings), /fixture/);
    assert.deepEqual(loadOptions(account.id, 'farm', FARM_DEFAULTS), original);
    assert.equal(loadOptions(account.id, 'ranch', RANCH_DEFAULTS).myHelp, true);
    assert.deepEqual(loadOptions(account.id, 'friends', EMPTY_FRIEND_LISTS).white, [910099, '9007199254740992']);
    assert.deepEqual(loadOptions(account.id, 'seedBagLocks', EMPTY_SEED_LOCKS).SeedsLock, [{ cId: 9 }]);
    database.exec('DROP TRIGGER reject_friends');
    assert.deepEqual(importDesktopPlantingSettings(account.id, settings), {
      farmPlots: 1, timePlots: 1, lockLists: 1, cubLockLists: 0, farmOptions: 1, ranchOptions: 1, whiteListEntries: 1, skippedPlots: 0,
    });
    database.close();
    database = openDb(directory);
    assert.deepEqual(loadOptions(account.id, 'friends', EMPTY_FRIEND_LISTS), {
      white: [910099, '9007199254740993'], bless: [910098], gift: [910097],
    });
    assert.deepEqual(loadOptions(other.id, 'friends', EMPTY_FRIEND_LISTS), EMPTY_FRIEND_LISTS);
    importDesktopPlantingSettings(account.id, decodeDesktopPlantingSettings(zipped({ WhiteList: [] })));
    assert.deepEqual(loadOptions(account.id, 'friends', EMPTY_FRIEND_LISTS).white, [910099]);
    const wishes = decodeDesktopPlantingSettings(deflateSync('{"WishList":[{"uId":9007199254740993,"uin":123},{"uId":8,"uin":123},{"uId":"8","uin":456}]}'));
    importDesktopPlantingSettings(account.id, wishes);
    importDesktopPlantingSettings(account.id, decodeDesktopPlantingSettings(zipped({ WishList: [{ uin: 'invalid' }] })));
    database.close();
    database = openDb(directory);
    assert.deepEqual(loadOptions(account.id, 'friends', EMPTY_FRIEND_LISTS), {
      white: [910099], bless: ['uid:9007199254740993', 'uid:8'], gift: [910097],
    });
    assert.deepEqual(loadOptions(other.id, 'friends', EMPTY_FRIEND_LISTS), EMPTY_FRIEND_LISTS);
    importDesktopPlantingSettings(account.id, decodeDesktopPlantingSettings(zipped({ WishList: [] })));
    assert.deepEqual(loadOptions(account.id, 'friends', EMPTY_FRIEND_LISTS).bless, []);

    const farm = loadOptions(account.id, 'farm', FARM_DEFAULTS);
    assert.equal(farm.autoBuySeeds, false);
    assert.equal(farm.fertilizeRule, 'everyStage');
    assert.equal(loadOptions(account.id, 'ranch', RANCH_DEFAULTS).myHelp, false);
    assert.deepEqual(farm.farmPlotRules[9], { enabled: true });
    assert.equal(resolveFarmPlantingPlots([{ slot: 2, vip: false }], farm)[0].plan.primarySeedId, 8);
    assert.deepEqual(farm.timeLandRules, { 31: { enabled: false, inheritPrevious: false,
      primary: '背包内最赚钱种子', primarySeedId: 0, fallback: '订单缺少果实种子', fallbackSeedId: 0 } });
    assert.deepEqual(loadOptions(account.id, 'seedBagLocks', EMPTY_SEED_LOCKS), { SeedsLock: [], SeedsSaleLock: [{ cId: 10 }] });
    assert.deepEqual(loadOptions(other.id, 'seedBagLocks', EMPTY_SEED_LOCKS), EMPTY_SEED_LOCKS);
    assert.equal(loadOptions(other.id, 'ranch', RANCH_DEFAULTS).myHelp, true);
    assert.equal(loadOptions(other.id, 'farm', FARM_DEFAULTS).farmPlotRules[2].primarySeedId, undefined);
    assert.equal(getAccountById(account.id).cookie, 'fixture');
    assert.equal(loadOptions(account.id, 'global', GLOBAL_DEFAULTS).autoWorkAfterLogin, false);
  } finally {
    database.close();
  }
});

test('原版幼崽锁按账号导入，缺少或损坏的名单保留，显式空名单清除', () => {
  const database = openDb(mkdtempSync(join(tmpdir(), 'qqhelper-cub-import-')));
  const decode = data => decodeDesktopPlantingSettings(zipped(data));
  try {
    const initial = decode({ AnimalsLock: [{ aId: 8 }, { aId: 8 }], AnimalsSaleLock: [{ aId: 9 }] });
    const account = upsertAccount('920031', '测试', 0, '', '', '', initial);
    const other = upsertAccount('920032', '隔离', 0, '', '', '', initial);
    const read = id => loadOptions(id, 'cubBagLocks', { AnimalsLock: [], AnimalsSaleLock: [] });
    const expected = { AnimalsLock: [{ aId: 8 }], AnimalsSaleLock: [{ aId: 9 }] };
    assert.deepEqual(read(account.id), expected);
    const result = importDesktopPlantingSettings(account.id, decode({ AnimalsLock: [], AnimalsSaleLock: [{ aId: -1 }] }));
    assert.equal(result.cubLockLists, 1);
    assert.deepEqual(read(account.id), { ...expected, AnimalsLock: [] });
    assert.deepEqual(read(other.id), expected);
  } finally { database.close(); }
});

test('农场旧档出售名单逐条按编号查找，夹杂无关项仍保留有效选择', () => {
  const { farmOptions } = decodeDesktopPlantingSettings(zipped({
    'NC.Sale': 'bad,6=1,"说明,10=1",9=bad,9=1,006=1,"13=1",40=0',
    'NC.SeedsSale': '2=0 2=1 "3=1" "说明""文字,8=1",4=1',
  }));
  assert.equal(farmOptions.autoSaleFruitIds, '6,13');
  assert.equal(farmOptions.autoSaleSeedIds, '3,4');
});

test('出售保留量分别读取显式空值与桌面整数文本，部分导入保留未提供的设置', () => {
  for (const [fruit, seed, expectedFruit, expectedSeed] of [
    ['', null, 0, 0], ['  +12', '$10', 12, 16], [99999, '0x1', 99999, 1],
  ]) {
    const { farmOptions } = decodeDesktopPlantingSettings(zipped({ KeepLow: fruit, SeedsKeepLow: seed }));
    assert.equal(farmOptions.autoSaleCropsKeep, expectedFruit);
    assert.equal(farmOptions.autoSaleSeedsKeep, expectedSeed);
  }
  const { farmOptions } = decodeDesktopPlantingSettings(zipped({ KeepLow: 100000, SeedsKeepLow: -2 }));
  assert.equal(farmOptions.autoSaleCropsKeep, undefined);
  assert.equal(farmOptions.autoSaleSeedsKeep, undefined);
});

test('出售开关和排除规则按原版布尔读取器导入，缺键不覆盖', () => {
  for (const [value, expected] of [[false, false], [true, true], [null, false], [0, false], [2, true],
    [-0.5, true], ['', false], ['false', true], ['0', true], [' ', true], [{}, true], [[], true]]) {
    const doc = Object.fromEntries(['AutoSale', 'SeedsAutoSale', 'AutoSaleFishes', 'ExceptShop', 'ExceptMill', 'ExceptMillSeeds']
      .map(key => [key, value]));
    const { farmOptions } = decodeDesktopPlantingSettings(zipped(doc));
    assert.deepEqual(farmOptions, { autoSaleCrops: expected, autoSaleSeeds: expected, autoSaleFishes: expected,
      saleExceptShop: expected, saleExceptMill: expected, saleExceptMillSeeds: expected });
  }
  assert.deepEqual(decodeDesktopPlantingSettings(zipped({ AutoSale: '0' })).farmOptions, { autoSaleCrops: true });
});

test('农场设置窗体读取到的布尔字段支持旧档非布尔值，局部导入只修改提供的键', () => {
  const { farmOptions } = decodeDesktopPlantingSettings(zipped({
    QTAuto: 'false', AutoMagicPool: [], AutoHiveUpgrade: 0, AutoFuse: null,
    AutoHBOrderCommit: {}, RefreshMyFarm: '', AutoBuyFish: 2, AutoDown5: false,
  }));
  assert.deepEqual(farmOptions, {
    qtAuto: true, autoMagicPool: true, autoHiveUpgrade: false, autoFuse: false,
    autoHbOrderCommit: true, refreshMyFarm: false, autoBuyFish: true, autoDown5: false,
  });
});

test('时光设置的十二个字节按各自原版键读取，缺键保留现有值', () => {
  const doc = { OpenTimeLand: null, AutoTimeLimitedSeed: false, AutoFreshTimeExpOnly: true,
    TimeStopGift: 0, AutoTimeFriend: 3, TimeOnlyInRoom: -1, TimeAutoTool: '', TimeOnlyTopLand: 'false',
    Open1Land: '0', Open2Land: ' ', Open3Land: [], Open4Land: {} };
  assert.deepEqual(decodeDesktopPlantingSettings(zipped(doc)).farmOptions, {
    openTimeLand:false, autoTimeLimitedSeed:false, autoFreshTimeExpOnly:true, timeStopGift:false,
    autoTimeFriend:true, timeOnlyInRoom:true, timeAutoTool:false, timeOnlyTopLand:true,
    open1Land:true, open2Land:true, open3Land:true, open4Land:true,
  });
  assert.deepEqual(decodeDesktopPlantingSettings(zipped({ Open3Land: 0 })).farmOptions, { open3Land:false });
});

test('版本迁移按桌面整数读取文本版本，低版本兑换选项只取低 32 位', () => {
  const read = (version, source = 'primary') => decodeDesktopPlantingSettings(zipped({
    version, TimeStopGift:true, FriendHelp:false, MPExchangeCmb:'4294967297',
  }), source).farmOptions;
  assert.equal(read('01538').timeStopGift, false);
  assert.equal(read('$602').timeStopGift, false);
  assert.equal(read('1537').timeStopGift, true);
  assert.equal(read('01538', 'backup').timeStopGift, true);
  assert.equal(read(JSON.rawJSON('9223372036854775807')).friendHelp, false);
  assert.deepEqual(read(JSON.rawJSON('-9223372036854775808')).mpExchangeItems, ['黄色营养液']);
});

test('1535 迁移边界之外的时光地按原版类型读取自身与候补字段', () => {
  const doc = { version:'1535', '29.TimeSeedID':'$66', '30.TimeAutoPlant':'0',
    '30.TimeSameToPre':0, '30.TimeLandSetCmb':'01', '30.TimeSeedID':'4294967313',
    TimeLandSetCmbTwo:'05', TimeSeedIDTwo:'$20' };
  const main = decodeDesktopPlantingSettings(zipped(doc));
  assert.equal(main.timeLandRules[29].primarySeedId, 0);
  assert.deepEqual(main.timeLandRules[30], { enabled:true, inheritPrevious:false,
    primary:'列表打钩种子', primarySeedId:17, fallback:'列表打钩种子', fallbackSeedId:32 });
  const backup = decodeDesktopPlantingSettings(zipped(doc), 'backup');
  assert.equal(backup.timeLandRules[29].primarySeedId, 102);
  assert.deepEqual(backup.timeLandRules[30], main.timeLandRules[30]);
});
