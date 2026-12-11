import { createHash } from 'node:crypto';
import { readFileSync } from 'node:fs';
import { join } from 'node:path';
import { fileURLToPath } from 'node:url';
import { Script } from 'node:vm';
import { calculateCrystallizationProperties } from '../workers/modules/dreamArena.js';

export const arenaDir = '梦幻竞技场[戒]@1.3.2';
const root = process.env.QQHELPER_SHARK ?? fileURLToPath(new URL('../../../../_shark/', import.meta.url));
const hashes = {
  simpleCrypto: '590c7889ca16a94a27f560ccdee5a7e3ab7c452ceccdcb57ad251275ba31b9c9',
  utils: '8d68b67ad3060ff9c9552fbe952fee743aac4029d16345b5fe07c06e629f9e84',
  'src/miningTime': '68068a29d1567732e4b76f764a0477f50aa390d06bc3e7ecd0962eade0b690c2',
};
const modules = new Map<string, string>();

export function arenaDonationImage() {
  const page = readFileSync(join(root, arenaDir, 'rule.vue'));
  if (
    createHash('sha256').update(page).digest('hex') !==
    '4d2e341c2450e10e1324b2cf8eb099ad5c73ea6cee11100149abef43e721faa3'
  )
    throw Error('原包规则页校验失败');
  const png = page.toString().match(/data:image\/png;base64,([A-Za-z0-9+/=]+)/)?.[1];
  if (!png) throw Error('原包缺少赞赏图片');
  return Buffer.from(png, 'base64');
}

// 只读取固定版本保留的函数体。规则值和账号响应始终作为数据传入。
function member(name: keyof typeof hashes, signature: string) {
  let text = modules.get(name);
  if (!text) {
    const bytes = readFileSync(join(root, arenaDir, name + '.jsc'));
    if (createHash('sha256').update(bytes).digest('hex') !== hashes[name]) throw Error('竞技场原包校验失败');
    text = bytes.map((b) => b ^ 123).toString();
    modules.set(name, text);
  }
  const at = text.indexOf(signature);
  const end = text.indexOf('\n}', at);
  if (at < 0 || end < at) throw Error('竞技场原包缺少所需函数');
  return text.slice(at, end + 2);
}
let verifier: Script | undefined;
export async function arenaAuthorized(code: unknown, qq: string, seconds: number): Promise<boolean> {
  if (typeof code !== 'string' || code.length < 10 || !qq) return false;
  verifier ??= new Script(
    [
      member('simpleCrypto', 'class SimpleCrypto'),
      member('utils', 'async function checkAuth('),
      'checkAuth(code)',
    ].join('\n'),
  );
  const silent = () => {};
  return (
    (await verifier.runInNewContext(
      {
        code,
        player: { uin: qq },
        timestamp: () => seconds,
        logger: { info: silent, error: silent, log: silent },
      },
      { timeout: 1000 },
    )) === true
  );
}

let mining: Script | undefined;
export interface MiningRow {
  [key: string]: string | number | null;
}
export async function arenaMining(options: {
  qq: string;
  code: unknown;
  now: () => number;
  type: string;
  miners: string;
  gear: string;
  index: () => Promise<unknown>;
  xml: (...path: (string | Record<string, string>)[]) => unknown;
  log: (msg: string) => void;
  coefficients: number[];
}): Promise<{ teamList: MiningRow[]; uin: string }> {
  const o = options;
  mining ??= new Script(
    ['getMiningTime', 'equipmentAttributes', 'findMinerInfo', 'findEquipInfo']
      .map((name) => member('src/miningTime', 'async function ' + name + '('))
      .concat('getMiningTime(miners,gear,type)')
      .join('\n'),
  );
  const levels = [
    ['5_2', '5_8', '5_21', '5_46'],
    ['5_22|4_2', '5_48|4_8', '5_81|4_21', '5_146|4_46'],
    ['5_2', '5_8', '5_21', '5_46'],
    ['2_4', '2_16', '2_42', '2_92'],
    ['2_6', '2_24', '2_62', '2_140'],
  ];
  const context = {
    player: { uin: o.qq, rule: { encrypted: o.code } },
    checkAuth: () => arenaAuthorized(o.code, o.qq, o.now()),
    getMinerInfo: o.index,
    utils: { getXmlConfigElement: o.xml },
    logger: { log: o.log, error: o.log },
    miners: o.miners,
    gear: o.gear,
    type: o.type,
    xsList: o.coefficients,
    calculateCrystallizationProperties,
    zyMap: [0, 0.2, 0.4, 0.6, 0.8, 1],
    skillMap: { 2: 'rate', 4: 'v', 5: 'max_load' },
    jnMap: new Map(
      ['pk', 'rate', 'power', 'v', 'max_load', 'criticalHit', 'hit', 'dodge', 'toughness', 'bloodReturn'].map(
        (v, i) => [i + 1, v],
      ),
    ),
    jiejingQhMap: {
      601: { 0: '5' },
      602: { 0: '5', 3: '4' },
      603: { 2: '5' },
      604: { 0: '2', 3: '2' },
      605: { 0: '2', 3: '2' },
    },
    jiejingLvMap: Object.fromEntries(
      levels.map((items, i) => [601 + i, Object.fromEntries(items.map((v, j) => [j + 1, v]))]),
    ),
  };
  const result = await mining.runInNewContext(context);
  if (!result) throw Error('竞技场授权无效或已过期');
  o.coefficients.splice(0, 4, ...context.xsList);
  return result;
}
