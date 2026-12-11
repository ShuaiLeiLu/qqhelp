// Emit ordinary local functions from the pinned package at development time. Production
// imports the generated module and never evaluates bytecode, strings or user settings.
import { createHash } from 'node:crypto';
import { readFileSync, readdirSync, writeFileSync } from 'node:fs';
import { readFunctions, moduleConstants } from './shark-bytecode-functions.mjs';

const dir = new URL('../../../_shark/农•活动[番茄]@0.0.1/src/activities/', import.meta.url);
const digest = createHash('sha256');
for (const file of readdirSync(dir).filter(f => f.endsWith('.jsc')).sort()) {
  digest.update(file + '\0').update(createHash('sha256').update(readFileSync(new URL(file, dir))).digest());
}
if (digest.digest('hex') !== 'f02aed4e5171754f6feafb7abdd179a6a7af4e0f01f05f88fa11c4c11fe32b2b') throw Error('活动包摘要不符');

const ids = `ActivityFuShengRuoMeng ActivitySheJianMeiShi ActivityYuYueLongMen AppFarm30XingKongQiYuan
AppFarmXiaoFeiXIngZuanLi AppFarmYueDuChongZhiFanLi Farm30HuanLeFuDai Farm30HuoYueLiBao Farm30ShenHaiZhuanZhuanLe
Farm30TanSuoTaoHuaYuan Farm30TongNianJiYi Farm30XianHuangDianJiang Farm30XinCunHongBao Farm30XinXiangShiCheng
Farm30ZhaoCaiMao FarmFriend FarmMuGuang FarmPartConversion FarmSpring FarmWuHuaMiXin FarmYanLingChouKa
FarmYanLingSign MineActivitymineunearth MineCaiBi MineKaoGuShiDai MineTangGuo PastureBaoHuHuanJing
PastureChristmasLuckGift PastureHuanLeBiaoYanJi PastureHuoYueLiBao PastureJingLingMiBao PastureJingLingQiYu
PastureJuBaoPeng PastureKouQinDeMoLi PastureKuangHuanLi PastureLiangPiaoYueKa PastureLianHuan PastureShenMiDeTaoGuan
PastureShouHuoShiGuang PastureSpringFestival PastureSSJingLing PastureSuperRaceWeek PastureTianZiWeiLie PastureVipGift
PastureXinCunHongBao PastureXingYunXiaoHaiXing PastureXingZuoXingYunZhu PastureYouYuanXunBao`.split(/\s+/);

const output = ['// 由 scripts/shark-activity-programs.mjs 从番茄 0.0.1 固定版本生成。', ''];
const localNames = { FarmWuHuaMiXin: ['activityData', 'activityInfo', 'drawList', 'gift'], FarmPartConversion: ['CONVERTER_DEFS'],
  FarmYanLingChouKa: ['flagList'], PastureChristmasLuckGift: ['successThresholds'], PastureYouYuanXunBao: ['exchangeNeedItem'] };
for (const id of ids) {
  const parsed = readFunctions(readFileSync(new URL(id + '.jsc', dir)));
  const all = [...new Set(parsed.rows.map(row => row.source).filter(s => /^(?:async )?function /.test(s)))];
  const bodies = all.filter(body => !all.some(other => other !== body && other.includes(body)));
  let body = bodies.join('\n\n');
  if (id === 'FarmPartConversion') {
    // The helper merges only existing fields. Require the server's redeemed count
    // to advance before issuing another identical exchange from the same response.
    const call = 'await echangeItem(pos, can, item.tips, item.jifen * can, data, def.name);';
    if (!body.includes(call)) throw Error('转换器兑换调用已变化');
    body = body.replace(call, 'const before = remaining;\n            ' + call)
      .replace('remaining = (item.limit || 0) - (data[`ex${pos}`] || 0);\n        }',
        'remaining = (item.limit || 0) - (data[`ex${pos}`] || 0);\n            if (remaining >= before) throw new Error("转换器兑换回执未推进次数");\n        }');
    if (!body.includes('remaining >= before')) throw Error('转换器次数检查未接入');
  }
  // Keep licensed draws and accumulated task gifts available when a purchase requires the game client.
  const offer = {
    FarmYanLingChouKa: ['activityData_zk.limit1 === 0', '2400002'],
    FarmMuGuang: ['activityScData.limit1 == 0', '2406002'],
    AppFarm30XingKongQiYuan: ['!time.isToday(activityData.b1)', 'xkqy_buy'],
  }[id];
  if (offer) {
    const check = 'if (' + offer[0] + ')';
    if (!body.includes(check)) throw Error(id + ' 免费礼包条件已变化');
    body = body.replace(check, 'if (' + offer[0] + " && allowFreeOffer('" + offer[1] + "'))");
  }
  const names = [...new Set(['activityName', 'activityType', 'activityId', 'allowFreeOffer', ...parsed.imports.map(x => x.name)].filter(k => new RegExp('\\b' + k + '\\b').test(body)))];
  const values = moduleConstants(parsed).slice(3);
  const locals = localNames[id] ?? (body.includes('activityMainInfo') ? ['activityMainInfo'] : []);
  if (locals.length !== values.length) throw Error(id + ' 模块常量数不符 ' + JSON.stringify(values));
  output.push('export async function ' + id + '({ ' + names.join(', ') + ' }) {');
  locals.forEach((name, i) => output.push('  ' + (id === 'FarmWuHuaMiXin' ? 'let' : 'const') + ' ' + name + ' = ' + JSON.stringify(values[i]) + ';'));
  // The original uses the host local time for converter exchange eligibility.
  output.push(body.replaceAll('Date.now()', 'timestamp() * 1000').split('\n').map(l => l ? '  ' + l.trimEnd() : '').join('\n'),
    '  return activityLogic();', '}', '');
  if (body.includes('Date.now()') && !names.includes('timestamp')) {
    const index = output.findIndex(line => line.startsWith('export async function ' + id + '('));
    output[index] = output[index].replace('{ ', '{ timestamp, ');
  }
}
const file = new URL('../src/shark/activityPrograms.js', import.meta.url);
const result = output.join('\n');
if (process.argv.includes('--check')) {
  if (readFileSync(file, 'utf8').replaceAll('\r\n', '\n') !== result) throw Error('活动执行模块需更新');
} else writeFileSync(file, result);
