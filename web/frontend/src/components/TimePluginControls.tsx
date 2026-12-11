import { useEffect, useRef, useState } from 'react';
import { api, type Land, type Status, type TimePluginSettings, type TimePluginStatus } from '../api';

import { startTimePanelPolling, type TimePanelAction } from './timePluginPolling';

function YardTable({ title, columns, rows }: { title: string; columns: string[]; rows: (string | number | undefined)[][] }) {
  if (!rows.length) return null;
  return <table><caption>{title}</caption>
    <thead><tr>{columns.map(column => <th key={column}>{column}</th>)}</tr></thead>
    <tbody>{rows.map((row, index) => <tr key={index}>{row.map((value, i) => <td key={columns[i]}>{value}</td>)}</tr>)}</tbody>
  </table>;
}

const labels: Record<string, string> = {
  enable_time: '时光农场自动巡检', time_interval: '扫描间隔（分钟）', time_planting_rules: '逐块种植规则',
  time_scheme: '种植方案（1–15）', time_default_seed: '兜底种子 ID', auto_buy_time_seed: '银币购买时光种子',
  time_auto_ripen: '自动秒熟', time_ripen_tool: '秒熟有机肥 ID（30–33）',
  time_fertilizeMode: '施肥模式', time_fertilize_seed_ids: '施肥种子 ID',
  time_fertilizeInterval: '施肥间隔（分钟）', time_fertilizeToolId: '间隔施肥道具 ID', time_toolId: '默认阶段肥 ID',
  getJieQiSeed: '领取当期种子', purchaseJieQi: '星钻购买节气种子', purchaseJieQiNums: '四种节气种子购买量（每种 0–30）',
  auto_sell_rice: '出售未锁水稻', auto_answer_npc: '午后问答', auto_claim_task: '领取任务奖励',
  auto_reclaim_land: '开垦土地', auto_upgrade_land: '升级土地', yard_auto_gongfeng: '自动供奉',
  yard_auto_gongfeng_lj: '供奉蕙肴兰藉', yard_auto_visitor_tasks: '处理访客任务', yard_abandon_tasks: '放弃任务关键词',
  yard_gift_giving_rule: '赠礼范围（0 关闭、1 住店、2 全部）', yard_forbidden_npcs: '禁止住店及收礼 NPC',
  yard_fixed_room_check_in: '固定房间', yard_auto_claim_favor: '领好感奖励', yard_auto_claim_badge: '领繁荣徽章',
  yard_treasure_single: '单次探宝', yard_treasure_ten: '十连探宝', yard_treasure_max: '累计探宝上限（0 不限）',
  yard_auto_claim_treasure_reward: '领探宝奖励', yard_submit_treasures: '提交奇珍品质（3–6）',
  yard_auto_sell_treasure: '出售富余奇珍', yard_auto_exchange_treasure: '兑换富余奇珍', yard_keep_treasures: '保留珍品名称',
  jq_score_enable: '节气控分', jq_plan: '控分方案（a / b / c）', jq_plan_b: 'B 分周规则', jq_plan_c: 'C 分周规则',
  jq_task_limit: '每日订单上限', jq_special: '特殊订单种类（0–7）', jq_exceed: '普通订单最大溢值',
  jq_week_scores: '四周目标分数', jq_threshold: '库存不足放弃分界', jq_reward_time: '奖励领取时间',
  jq_exchange: '阳光兑换顺序', jq_exchange_time: '兑换时间', jq_steal_enable: '自动偷节气种子',
  jq_steal_plans: '四周每日偷种配额', jq_steal_friends: '优先好友', jq_steal_other_hour: '其他好友开始小时（空为关闭）',
  keji_ids: '技能分组', keji_lv: '技能等级上限',
};

const fertilizerNames: Record<string, string> = {
  '': '未选择', 1: '普通化肥（-1小时）', 2: '高速化肥（-2.5小时）', 3: '极速化肥（-5.5小时）', 7: '飞速化肥（-8小时）',
  30: '普通有机化肥（-1小时·可多次）', 31: '高速有机化肥（-2.5小时·可多次）',
  32: '极速有机化肥（-5.5小时·可多次）', 33: '飞速有机化肥（-8小时·可多次）',
  36: '高速点券化肥（-2.5小时）', 37: '极速点券化肥（-5.5小时）', 38: '飞速点券化肥（-8小时）',
};
const choices: Record<string, Record<string, string>> = {
  time_fertilizeMode: { stage: '按阶段', time: '按时间间隔', seed: '按种子 ID' },
  time_scheme: { '': '未选择', 1: '时光种子', 2: '当期节气', 3: '先时光、再节气', 4: '背包非当期及上期节气种子',
    5: '美食节', 6: '运输机', 7: '加工坊', 8: '运输机及加工坊', 9: '路边小摊', 10: '当前等级订单小屋',
    11: '1 级订单小屋', 12: '3 级订单小屋', 13: '4 级订单小屋', 14: '5 级订单小屋', 15: '6 级订单小屋' },
  jq_plan: { a: 'A 自定义', b: 'B 每日 20 种', c: 'C 每日领 14、偷 10' },
  jq_reward_time: { '10/10': '可领即领（任意时间）', '3/0': '周三任意时间', '3/20': '周三20点开始', '8/0': '不领取' },
  jq_exchange_time: { '10/0': '可兑即兑（任意时间）', '3/0': '周三任意时间', '3/20': '周三20点开始', '8/0': '不兑换' },
  jq_special: { 0: '关闭', 1: '金币', 2: '点券', 3: '节气点', 4: '金币及点券', 5: '金币及节气点', 6: '点券及节气点', 7: '全部' },
  yard_gift_giving_rule: { 0: '关闭', 1: '仅住客', 2: '含闲逛 NPC' },
  time_ripen_tool: Object.fromEntries(['', '30', '31', '32', '33'].map(key => [key, fertilizerNames[key]])),
  time_fertilizeToolId: fertilizerNames, time_toolId: fertilizerNames,
};

const sunlightGoods = ['节气点*100', '节气点*500', '节气点*2000', '节气点*10000',
  '极速有机化肥*5', '飞速有机化肥*5', '黄金手套*1', '三色精华*50', '七彩精华*50',
  '深海红晶石*10', '深海蓝晶石*10', '深海绿晶石*10', '深海黄晶石*10', '白色营养液*50', '红色营养液*50', '黄色营养液*50'];

const weeklyColumns = [
  ['jq_week_scores', '目标分'], ['jq_special_set', '特殊订单提交设置'], ['jq_normal_set', '普通订单提交设置'],
  ['jq_order_limit', '总订单数量上限'], ['jq_giveup_time', '几点后放弃果实不足单'],
] as const;
const scoreOptions = [0, 200, 600, 1000, 1500, 2500, 5000, 6000, 8000, 10000];
const skillGroups: Record<string, string> = {
  '3,13,16,22': '收获果实数量增加', '2,7,12,17': '收获经验增加', '1,8,18,23': '成长速度加快',
  '4,6,19,21': '铲地获得种子的概率', '9,11,14,20': '铲地获得节气点的概率', '5,10,15,24': '铲地获得节气点的数量',
};

function WeekScore({ week, value, change }: { week: number; value: string | number; change: (value: number) => void }) {
  return <select aria-label={`第 ${week + 1} 周目标分`} value={value} onChange={e => change(Number(e.target.value))}>
    {!scoreOptions.some(score => score === value) && <option value={value}>{value}</option>}
    {scoreOptions.map(score => <option key={score} value={score}>{score}分</option>)}</select>;
}

function WeeklyPlan({ values, update }: { values: Record<string, unknown>; update: (next: Record<string, unknown>) => void }) {
  return <table aria-label="分周提交配置"><thead><tr><th>周</th>
    {weeklyColumns.map(([key, name]) => <th key={key}>{name}</th>)}</tr></thead>
    <tbody>{[0, 1, 2, 3].map(week => <tr key={week}><th>第 {week + 1} 周</th>{weeklyColumns.map(([key, name]) => {
      const column = values[key];
      const entries = Array.isArray(column) ? column : [];
      const value = entries[week] ?? '';
      const label = `第 ${week + 1} 周${name}`;
      const change = (next: string | number) => {
        const copy = [...entries];
        copy[week] = next;
        update({ ...values, [key]: copy });
      };
      return <td key={key}>{key === 'jq_week_scores'
        ? <WeekScore week={week} value={value} change={change} />
        : <input aria-label={label} value={value} onChange={e => change(e.target.value)} />}</td>;
    })}</tr>)}</tbody></table>;
}

function encode(value: unknown) {
  return value === null ? '' : typeof value === 'object' ? JSON.stringify(value, null, 2) : String(value);
}

const numberLimits: Record<string, { min: number; max: number; step: number }> = {
  time_interval: { min: 1, max: 1440, step: 10 }, time_fertilizeInterval: { min: 1, max: 1440, step: 10 },
  yard_treasure_max: { min: 0, max: 100000, step: 100 }, jq_task_limit: { min: 0, max: 100, step: 1 },
  jq_exceed: { min: 0, max: 9, step: 1 }, jq_threshold: { min: 0, max: 9999, step: 10 },
  jq_steal_other_hour: { min: 0, max: 23, step: 1 },
};

function decode(key: string, text: string, def: unknown) {
  if (def === null || typeof def === 'number') {
    if (text.trim() === '' && (def === null || key === 'jq_steal_other_hour')) return null;
    if (!text.trim() || !Number.isSafeInteger(Number(text))) throw Error('请输入整数');
    const limits = numberLimits[key];
    if (limits) return Math.min(limits.max, Math.max(limits.min, Number(text)));
    return Number(text);
  }
  if (typeof def === 'boolean') return text === 'true';
  if (typeof def !== 'object') return text;
  const parsed: unknown = JSON.parse(text);
  if (!parsed || typeof parsed !== 'object' || Array.isArray(parsed) !== Array.isArray(def)) throw Error('格式与该规则不匹配');
  return parsed;
}

function group(key: string) {
  if (key.startsWith('yard_')) return '庭院';
  if (key.startsWith('jq_steal')) return '偷种';
  if (/^(jq_|keji_)/.test(key)) return '节气控分与技能';
  if (/fertilize|toolId|ripen/.test(key)) return '施肥与秒熟';
  return '农地与种子';
}

interface TimePanelProps {
    id: number; loggedIn: boolean; lands: Land[]; onStatus?: (status: Status) => void; onLands?: (lands: Land[]) => void;
}

export function TimePluginControls(props: TimePanelProps) {
  return <AccountTimePanel key={props.id + ':' + props.loggedIn} {...props} />;
}

function AccountTimePanel({ id, loggedIn, lands, onStatus, onLands }: TimePanelProps) {
  const statusListener = useRef(onStatus);
  statusListener.current = onStatus;
  const [settings, setSettings] = useState<TimePluginSettings>();
  const [enabled, setEnabled] = useState(false);
  const [draft, setDraft] = useState<Record<string, string>>({});
  const [busy, setBusy] = useState(false);
  const [notice, setNotice] = useState('');
  const [target, setTarget] = useState('');
  const polling = useRef<ReturnType<typeof startTimePanelPolling>>();
  const posting = useRef(new Set<string>());
  const [pendingActions, setPendingActions] = useState(new Set<string>());
  const landListener = useRef(onLands);
  landListener.current = onLands;
  const [snapshot, setSnapshot] = useState<TimePluginStatus>();
  useEffect(() => {
    if (!loggedIn || !settings?.enabled) { setSnapshot(undefined); return; }
    let active = true;
    const session = startTimePanelPolling(
      signal => api.timePluginStatus(id, AbortSignal.any([signal, AbortSignal.timeout(10000)])),
      (value, full) => {
        setSnapshot(prev => full || !prev ? value : { ...prev, running: value.running, nextWakeAt: value.nextWakeAt,
          round: value.round, logs: value.logs, steal: value.steal });
        if (full && value.homeAt !== undefined && value.lands) landListener.current?.(value.lands);
      },
      async () => {
        const reply = await api.timePluginAction(id, 'sync');
        if (active && !reply.result.ok) setNotice(reply.result.summary);
        return reply.result.ok;
      },
      error => setNotice(String(error)), Number(settings.rule.time_interval),
    );
    polling.current = session;
    return () => { active = false; session.stop(); polling.current = undefined; };
  }, [id, loggedIn, settings?.enabled, settings?.rule.time_interval]);
  const [query, setQuery] = useState('');
  const [matches, setMatches] = useState('');
  useEffect(() => {
    let current = true;
    api.timePlugin(id).then(data => {
      if (current) { setSettings(data); setEnabled(data.enabled); }
    }).catch(error => { if (current) setNotice(String(error)); });
    return () => { current = false; };
  }, [id, loggedIn]);

  function field(key: string, value: string) { setDraft(prev => ({ ...prev, [key]: value })); }
  async function save() {
    if (!settings) return;
    setBusy(true);
    try {
      const patch: Record<string, unknown> = {};
      for (const [key, text] of Object.entries(draft)) {
        try { patch[key] = decode(key, text, settings.defaults[key]); }
        catch (error) { throw Error(`${labels[key] ?? key}：${error}`); }
      }
      if (enabled !== settings.enabled) patch.enable = enabled;
      await api.saveSharkRule(id, settings.pluginId, { enabled, rule: patch });
      setSettings({ ...settings, rule: { ...settings.rule, ...patch }, enabled });
      setDraft({}); setNotice('已保存时光规则');
    } catch (error) { setNotice(String(error)); } finally { setBusy(false); }
  }
  function actionKey(action: TimePanelAction) {
    return (action === 'dig' || action === 'ripen') && target ? action + ':' + target : action;
  }
  async function run(action: TimePanelAction) {
    const session = polling.current;
    const key = actionKey(action);
    if (!session || posting.current.has(key)) return;
    const waitForStart = action === 'score' || action === 'steal';
    let locked = false;
    function lock() {
      posting.current.add(key);
      setPendingActions(new Set(posting.current));
      locked = true;
    }
    if (!waitForStart) lock();
    try {
      const landid = target && ['dig', 'ripen'].includes(action) ? Number(target) : undefined;
      const reply = await api.timePluginAction(id, action, landid);
      if (session.signal.aborted) return;
      if (waitForStart && reply.result.ok) lock();
      setNotice(reply.result.summary);
      if (reply.status.accountId === id) statusListener.current?.(reply.status);
      if (reply.result.ok && !(await session.after(action)) && !session.signal.aborted) {
        setNotice(reply.result.summary + ' · 回读已结束，尚未确认新快照');
      }
    } catch (error) { if (!session.signal.aborted) setNotice(String(error)); }
    finally {
      if (locked) {
        posting.current.delete(key);
        setPendingActions(new Set(posting.current));
      }
    }
  }
  async function search() {
    setMatches('');
    const name = query.trim();
    if (!name) return;
    try {
      const result = await api.timePluginCrops(name);
      setMatches(result.items.slice(0, 10).map(item => `${item.name}=ID${item.id}`).join('，') || '未找到匹配作物');
    } catch (error) { setMatches(String(error)); }
  }
  const plan = draft.jq_plan ?? settings?.rule.jq_plan;
  const fertilizerMode = draft.time_fertilizeMode ?? settings?.rule.time_fertilizeMode;
  const selected = lands.find(land => String(land.landId) === target);
  const exchangeIds = settings?.rule.jq_exchange;
  const selectedStage = selected?.timeStage ?? 0;
  const selectedCrop = selected?.timePanelCrop ?? selected?.seedName;
  const tools: [TimePanelAction, string][] = [['refresh', '刷新地块'], ['yard', '刷新庭院'], ['harvest', '一键收获'], ['score', '执行节气控分'], ['steal', '执行偷种']];
  return <section aria-label="农•时光插件">
    <details>
      <summary>农•时光插件规则</summary>
      {settings && <fieldset disabled={busy}>
        <label><input type="checkbox" checked={enabled} onChange={e => setEnabled(e.target.checked)} />启用农•时光插件</label>
        {['农地与种子', '施肥与秒熟', '庭院', '节气控分与技能', '偷种'].map(section => <details key={section}>
          <summary>{section}</summary>
          {Object.entries(settings.defaults).filter(([key]) => (labels[key] || /^time_toolId_/.test(key)) && group(key) === section)
            .map(([key, def]) => {
              if (key === 'jq_plan_b' || key === 'jq_plan_c') {
                if (key !== 'jq_plan_' + plan) return null;
                const values = draft[key] === undefined ? settings.rule[key] : JSON.parse(draft[key]);
                return <WeeklyPlan key={key} values={{ ...def as object, ...values as object }}
                  update={next => field(key, encode(next))} />;
              }
              if ((plan === 'b' || plan === 'c') && ['jq_task_limit', 'jq_special', 'jq_exceed', 'jq_week_scores', 'jq_threshold'].includes(key)) return null;
              const text = draft[key] ?? encode(settings.rule[key]);
              const matrix = key.match(/^time_toolId_(\d)_(\d)$/);
              if (key === 'time_fertilize_seed_ids' && fertilizerMode !== 'seed') return null;
              if ((key === 'time_fertilizeInterval' || key === 'time_fertilizeToolId') && fertilizerMode !== 'time') return null;
              if ((matrix || key === 'time_toolId') && fertilizerMode === 'time') return null;
              const options = matrix ? fertilizerNames : choices[key];
              const savedValue = settings.rule[key] ?? def;
              if (key === 'purchaseJieQiNums') {
                const amounts = draft[key] === undefined ? savedValue : JSON.parse(draft[key]);
                return <fieldset key={key}><legend>{labels[key]}</legend>
                  {[0,1,2,3].map(i => <label key={i}>种子 {i+1}
                    <input aria-label={`第 ${i+1} 种节气种子购买量`} type="number" min={0} max={30} step={1}
                      value={Array.isArray(amounts) ? amounts[i] ?? '' : ''} onChange={e => {
                        const next = Array.from({length:4}, (_, k) => Array.isArray(amounts) ? amounts[k] ?? null : null);
                        const value = e.target.valueAsNumber;
                        next[i] = Number.isFinite(value) ? Math.min(30, Math.max(0, Math.round(value))) : null;
                        field(key, encode(next));
                      }} /></label>)}
                </fieldset>;
              }
              if (key === 'yard_submit_treasures') {
                const selected: unknown[] = draft[key] === undefined ? (Array.isArray(savedValue) ? savedValue : []) : JSON.parse(draft[key]);
                return <fieldset key={key}><legend>物华天宝提交</legend>
                  {['蓝色', '紫色', '金色', '暗金'].map((name, i) => {
                    const quality = i + 3;
                    return <label key={quality}><input type="checkbox" value={quality} checked={selected.includes(quality)}
                      onChange={e => field(key, encode(e.target.checked ? [...selected, quality] : selected.filter(q => q !== quality)))} />{name}</label>;
                  })}
                  <small>按所选品质提交已有的未启用奇珍，每种图鉴最多启用 15 个。</small>
                </fieldset>;
              }
              if (key === 'keji_ids') {
                const groups: string[] = draft[key] === undefined ? (Array.isArray(savedValue) ? savedValue : []) : JSON.parse(draft[key]);
                return <fieldset key={key}><legend>技能分组</legend>
                  <select aria-label="添加技能分组" value="" onChange={e => field(key, encode([...groups, e.target.value]))}>
                    <option value="" disabled>选择技能分组</option>
                    {Object.entries(skillGroups).map(([ids, name]) =>
                      <option value={ids} key={ids} disabled={groups.includes(ids)}>{name}</option>)}
                  </select>
                  <ol>{groups.map((ids, i) => <li key={i}>{skillGroups[ids] ?? String(ids)}{' '}
                    <button type="button" aria-label={`移除第 ${i + 1} 个技能分组`}
                      onClick={() => field(key, encode(groups.filter((_, pos) => pos !== i)))}>移除</button>
                  </li>)}</ol>
                </fieldset>;
              }
              if (key === 'keji_lv') return <label key={key}>技能等级上限
                <input value={text} placeholder="默认 30 级" onChange={e => field(key, e.target.value)} />
                <small>按所选分组展开后的技能顺序填写，用英文分号分隔。未填写的位置按 30 级处理。</small></label>;
              if (key === 'jq_steal_plans' && Array.isArray(def)) {
                const initial = Array.isArray(savedValue) && savedValue.length === 4 ? savedValue : def;
                const plans = draft[key] === undefined ? initial : JSON.parse(draft[key]);
                return <fieldset key={key}><legend>分周偷取计划</legend>
                  {[0, 1, 2, 3].map(week => <label key={week}>第 {week + 1} 周
                    <input aria-label={`第 ${week + 1} 周偷取计划`} value={plans[week] ?? ''} placeholder="4-2=4,2,2,2|3=0,5,3,2"
                      onChange={e => {
                        const next = [...plans];
                        next[week] = e.target.value;
                        field(key, encode(next));
                      }} /></label>)}
                  <p>每段用四个数量对应四种种子。4-2 表示周四到周二，多段用 | 分隔。未覆盖的日期跳过；整周留空时，数量最多的种子取 4 个，其余各取 2 个。</p>
                </fieldset>;
              }
              if (key === 'jq_steal_other_hour') return <label key={key}>{labels[key]}
                <input type="number" min={0} max={23} step={1} value={text} onChange={e => field(key, e.target.value)} />
                <small>0 表示全天，留空时只查看指定好友。</small></label>;
              if (key === 'jq_steal_friends') return <label key={key}>{labels[key]}
                <input value={text} placeholder="多个好友用英文逗号分隔" onChange={e => field(key, e.target.value)} /></label>;
              if (key === 'jq_week_scores' && Array.isArray(savedValue)) {
                const scores = draft[key] === undefined ? savedValue : JSON.parse(draft[key]);
                return <fieldset key={key}><legend>四周目标分数</legend>{[0, 1, 2, 3].map(week =>
                  <label key={week}>第 {week + 1} 周 <WeekScore week={week} value={scores[week] ?? ''} change={score => {
                    const next = [...scores];
                    next[week] = score;
                    field(key, encode(next));
                  }} /></label>)}</fieldset>;
              }
              if (key === 'jq_exchange' && Array.isArray(savedValue)) {
                const selected: unknown[] = draft[key] === undefined ? savedValue : JSON.parse(draft[key]);
                return <fieldset key={key}>
                  <legend>阳光兑换顺序</legend>
                  <select aria-label="添加兑换商品" value="" onChange={e => field(key, encode([...selected, Number(e.target.value)]))}>
                    <option value="" disabled>选择商品</option>
                    {sunlightGoods.map((name, i) => <option key={i} value={i + 1} disabled={selected.includes(i + 1)}>{name}</option>)}
                  </select>
                  <ol>{selected.map((id, i) => <li key={i}>{sunlightGoods[Number(id) - 1] ?? 'id' + id}{' '}
                    <button type="button" aria-label={`移除第 ${i + 1} 项兑换商品`}
                      onClick={() => field(key, encode(selected.filter((_, pos) => pos !== i)))}>移除</button>
                  </li>)}</ol>
                  <small>前面的商品优先兑换，每项每日最多 9 次。</small>
                </fieldset>;
              }
              return <label key={key} style={{ display: 'block', margin: '5px 0' }}>
                {labels[key] ?? (matrix && `第 ${Number(matrix[1]) + 1} 季 · 阶段 ${Number(matrix[2]) + 1} 肥料 ID`)}{' '}
                {options ? <select value={text} onChange={e => field(key, e.target.value)}>
                  {(key === 'jq_exchange_time' || key === 'jq_reward_time') && !(text in options) && <option value={text}>{text}</option>}
                  {Object.entries(options).map(([value, name]) =>
                  <option key={value} value={value}>{name}</option>)}</select> : typeof def === 'boolean' ? <input type="checkbox" checked={text === 'true'} onChange={e => field(key, String(e.target.checked))} /> :
                  def && typeof def === 'object' ? <textarea aria-label={labels[key]} rows={Array.isArray(def) ? 3 : 8} value={text} onChange={e => field(key, e.target.value)} /> :
                  ['time_planting_rules','time_fertilize_seed_ids','yard_abandon_tasks'].includes(key)
                    ? <textarea rows={2} value={text} onChange={e => field(key, e.target.value)} />
                    : <input type={typeof def === 'number' || def === null ? 'number' : 'text'} {...numberLimits[key]}
                        value={text} onChange={e => field(key, e.target.value)} />}
              </label>;
            })}
          {section === '节气控分与技能' && (plan === 'b' || plan === 'c') && <button type="button" onClick={() => {
            const key = 'jq_plan_' + plan;
            field(key, encode({ ...settings.defaults[key] as object, jq_week_scores: plan === 'b' ? [2500,5000,5000,10000] : [2500,2500,8000,10000] }));
          }}>恢复方案默认</button>}
          {section === '农地与种子' && <div><input aria-label="作物名称" placeholder="作物名称" value={query} onChange={e => setQuery(e.target.value)}
            onKeyDown={e => { if (e.key === 'Enter') void search(); }} /><button type="button" onClick={() => void search()}>查询作物 ID</button> {matches}</div>}
        </details>)}
        <button type="button" onClick={() => void save()}>保存规则</button>
      </fieldset>}
    </details>
    <fieldset disabled={!loggedIn || !settings?.enabled || busy}>
      <legend>时光操作</legend>
      {tools.map(([action, label]) => <button className="mac-btn mac-btn--sm" type="button" key={action} disabled={pendingActions.has(action)} onClick={() => void run(action)}>{label}</button>)}
      <select aria-label="秒熟或铲除的地块" value={target} onChange={e => setTarget(e.target.value)}>
        <option value="">全部地块</option>{lands.map(land => <option key={land.landId} value={land.landId}>第 {land.landId} 块 · {land.timePanelCrop ?? land.seedName}</option>)}
      </select>
      <button className="mac-btn mac-btn--sm" type="button" disabled={pendingActions.has(actionKey('ripen')) || (!!target && !(selectedStage >= 1 && selectedStage <= 5))} onClick={() => void run('ripen')}>{target ? '秒熟' : '一键秒熟'}</button>
      <button className="mac-btn mac-btn--sm" type="button" disabled={pendingActions.has(actionKey('dig')) || (!!target && (!selectedCrop || selectedCrop === '空地'))} onClick={() => void run('dig')}>{target ? '铲除' : '一键铲除'}</button>
    </fieldset>
    <details>
      <summary>控分、偷种与执行日志</summary>
      {snapshot && <>
        <p>{snapshot.running ? '正在巡检' : '待巡检'}{snapshot.nextWakeAt ? ' · 下次扫描 ' + new Date(snapshot.nextWakeAt * 1000).toLocaleTimeString() : ''}</p>
        {snapshot.yard && <p>{snapshot.yard.ok === false
          ? <strong>庭院尚未同步 · {snapshot.yard.direction}</strong>
          : <>庭院等级 {snapshot.yard.level} · 银子 {snapshot.yard.silver}</>}
          {snapshot.yard.syncAt && <> · 同步于 {new Date(snapshot.yard.syncAt * 1000).toLocaleTimeString()}</>}
        </p>}
        {snapshot.yard?.ok && snapshot.yard.metrics && <p>
          繁荣度 {snapshot.yard.metrics.prosperity}/{snapshot.yard.metrics.prosperityMax || '?'} ·
          司南 {snapshot.yard.metrics.compasses} · 探宝累计 {snapshot.yard.metrics.draws} 次 ·
          小摊上架 {snapshot.yard.metrics.listings}/20 · 交换 {snapshot.yard.metrics.trades}/20
        </p>}
        {snapshot.yard?.visitors && <YardTable title="庭院住客与闲逛 NPC" columns={['NPC', '位置', '心愿类型', '今日送礼']}
          rows={snapshot.yard.visitors.npcs.map(npc => [npc.name, npc.where, npc.hobby, npc.gift])} />}
        {snapshot.yard?.lists && <>
          <YardTable title="今日任务" columns={['任务', '类型', '进度', '说明']}
            rows={snapshot.yard.lists.tasks.map(t => [t.name, t.type, t.progress, t.desc])} />
          <YardTable title="路边小摊" columns={['摊位', '上架珍品', '求购珍品', '状态']}
            rows={snapshot.yard.lists.stands.map(s => [s.stand, s.up, s.want, s.status])} />
          <YardTable title="珍品库存" columns={['珍品', '类别', '质量', '库存']}
            rows={snapshot.yard.lists.treasures.map(t => [t.name, t.type, t.quality, t.num])} />
        </>}
        {snapshot.score && <div>
          {snapshot.score.direction && <p role="status">节气控分：{snapshot.score.direction}</p>}
          <p>方案 {snapshot.score.plan} · 第 {snapshot.score.week} 周 · 积分 {snapshot.score.score}/{snapshot.score.target} ·
            今日提交 {snapshot.score.finished ?? '—'}/{snapshot.score.limit} · 特殊单 {snapshot.score.special ?? '—'} ·
            节气点 {snapshot.score.points ?? '—'} · 阳光 {snapshot.score.sun ?? '—'}</p>
          <p>库存 {snapshot.score.crops.map(item => '#' + item.id + ' × ' + (Number.isFinite(item.amount) ? item.amount : '—')).join('、')}</p>
          {snapshot.score.weekRule.some(Boolean) && <p>特殊单 / 普通单 / 上限 / 放弃时段：{snapshot.score.weekRule.join(' / ')}</p>}
          <YardTable title="节气订单" columns={['订单', '类型', '作物', '需求', '积分/额外', '状态']}
            rows={Array.from({length: 9}, (_, index) => {
              const row = snapshot.score!.orders.find(order => order.slot === index + 1);
              return [index + 1, ['普通', '金币', '点券', '节气'][row?.special ?? 0] ?? '普通',
                row?.cropid ? '#' + row.cropid : '—', row?.need ?? 0, row?.special ? row.score + '/' + (row.extra ?? 0) : row?.score ?? 0,
                row?.skipped ? 'CD中' : '等待提交'];
            })} />
          {snapshot.score.shop.length > 0 && <table aria-label="阳光商店">
            <caption>阳光商店（已配置的兑换项）</caption>
            <thead><tr><th>商品</th><th>价格</th><th>已换</th></tr></thead>
            <tbody>{snapshot.score.shop.filter(item => Array.isArray(exchangeIds) && exchangeIds.includes(item.id))
              .map((item, i) => <tr key={i}><td>{sunlightGoods[Number(item.id) - 1] ?? 'id' + item.id}</td><td>{item.price}</td><td>{item.bought}/9次</td></tr>)}</tbody>
          </table>}
        </div>}
        {snapshot.steal && (snapshot.steal.plan || snapshot.steal.direction || snapshot.steal.complete) && <p>今日已偷 {snapshot.steal.confirmed} · 剩余 {snapshot.steal.remaining.join('/') || '—'} · 已扫描 {snapshot.steal.scanned} · 监视 {snapshot.steal.watching}</p>}
        {snapshot.steal?.plan && <p>第 {snapshot.steal.plan.week} 周 · 周 {snapshot.steal.plan.day} · {snapshot.steal.plan.plan}</p>}
        {snapshot.steal?.direction && <p role="status">偷节气种子：{snapshot.steal.direction}</p>}
        {snapshot.steal && <div>{snapshot.steal.complete ? '当日偷取完成' : (snapshot.steal.plan && !snapshot.steal.direction) ? '偷种巡检中' : '尚未执行'}</div>}
        {snapshot.steal?.logs.map((line, index) => <div key={index}>{line}</div>)}
        <ul>{snapshot.logs.map((entry, index) => <li key={index}>{new Date(entry.at * 1000).toLocaleTimeString()} {entry.text}</li>)}</ul>
      </>}
    </details>
    {notice && <div role="status">{notice}</div>}
  </section>;
}
