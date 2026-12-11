import type { CgiClient, CgiReply } from '../qq/cgi.js';
import { timeYardBlocked, timeYardReply, timeYardWriteUnknown } from '../workers/modules/timeYard.js';

type Rule = Record<string, unknown>;

interface SkillContext {
  cgi: Pick<CgiClient, 'callShark'>;
  now: () => number;
  owner: () => { qq: string; uid: string };
  delay?: (ms: number) => Promise<void>;
  onAction: (message: string) => void;
}

interface SkillResult {
  upgraded: number;
  summary: string;
  stopped?: CgiReply;
}

const checkInterval = 1800;
const actionDelay = 2000;
const defaultCap = 30;
const defaultCost = 100;
const seedActivity = 'cgi_farm_seedhb';

function skillTargets(rule: Rule): Array<{ id: number; cap: number }> {
  const groups = Array.isArray(rule.keji_ids) ? rule.keji_ids : [];
  const ids = groups.flatMap((group) => String(group).split(',')).map(Number)
    .filter((id) => id >= 1 && id <= 24);
  const caps = String(rule.keji_lv || defaultCap).split(';').map((text) => {
    const value = Number(text);
    return value || defaultCap;
  });
  // The original applies each cap after flattening the selected skill groups.
  return ids.map((id, index) => ({ id, cap: caps[index] ?? defaultCap }));
}

function skillLevel(row: unknown): number | undefined {
  if (row && typeof row === 'object') return Number((row as Record<string, unknown>).lv);
}

/** main.jsc 3091 and plantEngine.jsc 165282 use a skill clock independent of farmland. */
export class SharkJieqiSkillRunner {
  private lastCheckedAt?: number;
  private pending = false;
  private readonly delay: (ms: number) => Promise<void>;

  constructor(private readonly context: SkillContext) {
    this.delay = context.delay ?? ((ms) => new Promise((resolve) => setTimeout(resolve, ms)));
  }

  resetClock(): void { this.lastCheckedAt = undefined; }

  get busy(): boolean { return this.pending; }

  async check(rule: Rule): Promise<SkillResult | undefined> {
    if (rule.enable_time === false || this.pending) return;
    const now = this.context.now();
    if (this.lastCheckedAt !== undefined && now - this.lastCheckedAt < checkInterval) return;
    this.lastCheckedAt = now;
    const targets = skillTargets(rule);
    if (!targets.length) return;
    this.pending = true;
    try { return await this.upgrade(targets); }
    finally { this.pending = false; }
  }

  private async upgrade(targets: ReturnType<typeof skillTargets>): Promise<SkillResult> {
    const { cgi, owner, onAction } = this.context;
    const { qq, uid } = owner();
    const fields = { uinY: qq, uIdx: uid, pays: 0 };
    const query = await cgi.callShark('nc', seedActivity, { act: 6, ...fields });
    const info = timeYardReply(query);
    if (!info) return { upgraded: 0, summary: `节气技能查询未确认 · ${query.message}`, stopped: timeYardBlocked(query) ? query : undefined };
    if (!Array.isArray(info.skillList) || !info.skillList.length) return { upgraded: 0, summary: '节气技能列表为空' };

    const levels = info.skillList.map(skillLevel);
    let points = Number(info.yinyangDian) || 0;
    let upgraded = 0;
    for (let pass = 0; pass <= 200 && points > 0; pass++) {
      let acted = false;
      for (const { id, cap } of targets) {
        if (points <= 0) break;
        const level = levels[id - 1];
        if (level === undefined || level >= cap) continue;
        const reply = await cgi.callShark('nc', seedActivity, { act: 7, ...fields, skillid: id });
        if (timeYardBlocked(reply) || timeYardWriteUnknown(reply)) {
          return { upgraded, summary: `节气技能 ${id} 升级未确认 · ${reply.message}`, stopped: reply };
        }
        const changed = timeYardReply(reply);
        if (!changed) {
          await this.delay(actionDelay);
          return { upgraded, summary: `节气技能 ${id} 升级被拒绝 · ${reply.message}` };
        }
        points = changed.yinyangDian == null ? points - defaultCost : Number(changed.yinyangDian) || 0;
        levels[id - 1] = level + 1;
        upgraded++;
        acted = true;
        onAction(`节气技能：技能${id}升到${level + 1}级，剩余节气点${points}`);
        await this.delay(actionDelay);
      }
      if (!acted) break;
    }
    return { upgraded, summary: upgraded > 0 ? `节气技能本轮升级 ${upgraded} 次` : '节气技能本轮无升级' };
  }
}
