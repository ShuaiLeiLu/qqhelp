import { HelperRuleEditor, type HelperRuleEdit } from './HelperRuleEditor';
import { useState, useEffect, useRef } from 'react';
import { api, type SharkRuleState } from '../api';
import { helperChoices, helperVersions } from '../data/farmHelperChoices';
import { describeWeekOrder, newOrderLines, readWeekOrders } from '../data/farmHelperOrders';

const plugin = '农场助手_毛巴马_0_7_5';
type Row = Record<string, unknown>;
type Choice = [string | number, string];
const names: Record<string, string> = {
  farm_enable: '启用普通种植',
  money_coupon_change: '每日金币换点券',
  farm_judge_score: '领取农场评价奖励',
  farm_yingyangye_task: '领取营养液任务奖励',
  farm_yingyangye_freebuy: '领取免费营养液',
  vip_buy_fertilizer: 'VIP 免费补满普通肥',
  coupon_buy_fertilizer: '购买高速肥礼包的库存阈值',
  seed_lock: '锁定种子编号',
  fruit_lock: '锁定果实编号',
  fruit_sale: '售出果实编号',
  reclaim_upgrade_land: '开地与升级',
  keep_health: '除虫、除草和浇水',
  farm_exp_mode: '牧草刷经验',
  farm_buy_seed: '缺种时购买',
  scarify_refuse: '禁止铲地',
  harvest_refuse: '禁止收获',
  harvest_delay: '延迟收获（秒）',
  farm_use_bronzeglove: '使用青铜手套',
  farm_use_goldglove: '使用黄金手套',
  glove_use_plan: '手套使用日',
  farm_plant: '普通地种植规则',
  farm_fertilize: '普通地阶段施肥',
  farm_preharvest_fertilize: '普通地收前施肥',
  vip_plant: 'VIP 地种植规则',
  vip_fertilize: 'VIP 地阶段施肥',
  vip_preharvest_fertilize: 'VIP 地收前施肥',
  friend_farm_enable: '启用好友农场',
  friend_farm_scan_modes: '扫描范围',
  friend_farm_friends: '指定好友 QQ',
  friend_farm_interval: '扫描间隔（秒）',
  friend_farm_show_all: '显示全量好友选项',
  garden_enable: '启用迷人藤花园',
  garden_lands: '种植地块',
  garden_old_lands: '延时保留地块',
  garden_left_day_use_time_tool: '剩余多少天使用延时药水',
  garden_use_time_tool_until_ml: '停止延时的魅力值',
  garden_auto_calculate: '精养模式',
  garden_max_count: '每株药水次数上限',
  garden_use_land_tool: '使用土地药水',
  garden_land_tool_id: '土地药水',
  garden_use_speed_tool: '使用加速药水',
  garden_use_leaf_tool: '使用花叶药水',
  garden_use_cd_tool: '使用冷却药水',
  garden_leaf_tool_id: '花叶药水',
  garden_auto_show: '展示高魅力花藤',
  garden_auto_sale: '自动出售花藤',
  garden_save_amount: '仓库保留数量',
  garden_sale_max_ml: '保留魅力值达到此数的花藤',
  garden_auto_upgrade: '升级花园',
  garden_upgrade_level_max: '花园等级上限',
  garden_save_vcoin_amount: '升级后保留 V 币',
  garden_debug: '花园调试日志',
  jieqi_enable: '启用节气',
  seed_daily: '领取每日节气种子',
  score_reward: '领取积分奖励',
  steal_seed: '偷取好友节气种子',
  steal_friend: '优先好友 QQ',
  steal_fallback_hour: '兜底开始时间（时）',
  tool_exchange: '阳光商店兑换',
  tool_exchange_when: '兑换时间',
  skill_upgrade: '升级技能组',
  score_limit: '积分上限',
  special_order: '特殊订单类型',
  normal_order: '普通订单条件',
  order_submit_limit: '每日提交上限',
  order_abandon_when: '库存不足时放弃订单的时点',
  steal_way: '偷种策略',
  xiaoxian_enable: '启用小仙',
  xiaoxian_modules: '执行项目（按勾选顺序）',
  xiaoxian_dedicate: '供奉顺序',
  xiaoxian_add_friends: '推荐好友筛选',
  xiaoxian_delete_friend: '对方不承认好友关系时删除',
  xiaoxian_interval: '推荐扫描间隔（秒）',
};
const groups: Record<string, string[]> = {
  普通农田: [
    'farm_enable',
    'farm_plant',
    'farm_buy_seed',
    'keep_health',
    'farm_exp_mode',
    'reclaim_upgrade_land',
    'harvest_refuse',
    'scarify_refuse',
    'harvest_delay',
    'farm_use_bronzeglove',
    'farm_use_goldglove',
    'glove_use_plan',
    'farm_fertilize',
    'farm_preharvest_fertilize',
  ],
  仓库与日常: [
    'seed_lock',
    'fruit_lock',
    'fruit_sale',
    'farm_judge_score',
    'farm_yingyangye_task',
    'farm_yingyangye_freebuy',
    'money_coupon_change',
    'vip_buy_fertilizer',
  ],
  'VIP 普通地': ['vip_plant', 'vip_fertilize', 'vip_preharvest_fertilize'],
  好友农场: [
    'friend_farm_enable',
    'friend_farm_show_all',
    'friend_farm_scan_modes',
    'friend_farm_friends',
    'friend_farm_interval',
  ],
  迷人藤花园: Object.keys(names).filter((k) => k.startsWith('garden_')),
  节气: [
    'jieqi_enable',
    'seed_daily',
    'score_reward',
    'steal_seed',
    'steal_friend',
    'steal_fallback_hour',
    'tool_exchange',
    'tool_exchange_when',
    'skill_upgrade',
  ],
  小仙: Object.keys(names).filter((k) => k.startsWith('xiaoxian_')),
};
const fromNames = (items: string[]): Choice[] => items.map((s, i) => [i + 1, s]);
const immortals = fromNames(['小仙女', '土地公', '财神爷', '仙皇']);
const plots: Choice[] = [1, 2, 3, 4, 9, 5, 6, 7, 8, 10].map(v => [v, '土地' + v]);
const tagFields = new Set(['reclaim_upgrade_land', 'glove_use_plan', 'friend_farm_scan_modes',
  'tool_exchange', 'skill_upgrade', 'xiaoxian_modules', 'xiaoxian_dedicate', 'xiaoxian_add_friends']);
const clearableText: Record<string, string> = {
  seed_lock: '种子id(多个用,分隔)', fruit_lock: '种子id(多个用,分隔)', fruit_sale: '种子id(多个用,分隔)',
  friend_farm_friends: 'QQ号（多个用非数字分隔）',
};
const numericFields = new Set(['harvest_delay', 'friend_farm_interval', 'xiaoxian_interval', 'score_limit',
  'garden_left_day_use_time_tool', 'garden_use_time_tool_until_ml', 'garden_max_count', 'garden_upgrade_level_max',
  'garden_save_vcoin_amount', 'garden_save_amount', 'garden_sale_max_ml']);
const choices: Record<string, Choice[]> = {
  ...helperChoices,
  garden_lands: plots,
  garden_old_lands: plots,
  farm_exp_mode: [
    ['off', '关闭'],
    ['last_land', '铲除末地作物后刷经验'],
    ['after_scarify', '铲地后刷经验'],
  ],
  reclaim_upgrade_land: [
    [99, '新地'],
    [1, '红土'],
    [2, '黑土'],
    [4, '金土'],
    [8, '紫晶'],
    [16, '蓝晶'],
    [32, '黑晶'],
  ],
  friend_farm_scan_modes: [
    ['priority', '指定'],
    ['operable', '可操作'],
    ['all', '全量'],
  ],
  tool_exchange_when: [
    ['1', '周三 20 时后'],
    ['2', '活动末日 20 时后'],
  ],
  steal_fallback_hour: [18, 19, 20, 21, 22].map((h) => [h, h + ' 点起不限品种']),
  skill_upgrade: fromNames(['收获数量', '铲地得种概率', '节气点数量', '节气点概率', '成长速度', '收获经验']),
  xiaoxian_modules: fromNames(['供奉小仙', '收取俸禄']),
  xiaoxian_dedicate: immortals,
  xiaoxian_add_friends: [[0, '不添加'], ...immortals],
  steal_way: fromNames(['均衡 4/2/2/2', '本周优先 7/1/1/1', '仅本周 10', '自定义']),
};
const weekFields = [
  'score_limit',
  'special_order',
  'normal_order',
  'order_submit_limit',
  'order_abandon_when',
  'steal_way',
];
const weekKeys = ['week1', 'week2', 'week3', 'week4'];
const moduleSwitch: Record<string,string> = {
  普通农田:'farm_enable', 仓库与日常:'farm_enable', 'VIP 普通地':'farm_enable',
  好友农场:'friend_farm_enable', 迷人藤花园:'garden_enable', 节气:'jieqi_enable', 小仙:'xiaoxian_enable',
};
const title: Record<string, string> = {
  farm: '普通地',
  garden: '迷人藤',
  vip: 'VIP 普通地',
  jieqi: '节气',
  xiaoxian: '小仙',
  id: '编号',
  name: '名称',
  level: '等级',
  lv: '星级',
  rate: '加成',
  validTime: '有效期',
  season: '季',
  status: '状态',
  crop: '作物',
  fertilize: '施肥',
  index: '地块',
  ml: '魅力',
  sum_tool: '变异次数',
  price: '价格',
  count: '数量',
  harvest: '收获时间',
  tool_time: '药水冷却',
  color: '颜色',
  name1: '项目',
  value1: '数值',
  name2: '项目',
  value2: '数值',
  owner: '占用',
  cropId: '作物编号',
  remain: '剩余',
  no: '商品号',
  sun: '阳光',
  score: '积分',
  jieqidian: '节气点',
  totalspecial: '特殊单额度',
  finishcount: '已完成',
  specialcount: '特殊单数',
  ratio: '倍率',
  inventory: '库存',
  reward: '奖励',
  excnum: '兑换进度',
  buff: '效果',
  baseDatas: '基础',
  landDatas: '土地',
  gardenDatas: '花园',
  repDatas: '仓库',
  toolDatas: '工具',
  shopDatas: '星星商店',
  orderData: '订单',
  skillData: '技能',
  toolData: '商店',
  info: '当前小仙',
  tableData: '明细',
};

const gardenTables = ['baseDatas','landDatas','gardenDatas','repDatas','toolDatas','shopDatas'];
const seasonalTables = ['orderData','toolData','skillData'];
const columns: Record<string, string[]> = {
  farm: ['id','level','crop','season','status','fertilize'],
  vip: ['id','level','crop','status'],
  baseDatas: ['name1','value1','name2','value2'],
  landDatas: ['index','name','ml','sum_tool'],
  gardenDatas: ['index','name','ml','price'],
  repDatas: ['name','ml','price'],
  toolDatas: ['name','price','count'],
  shopDatas: ['name','price','status'],
  orderData: ['id','crop','status','ratio','inventory','reward'],
  toolData: ['id','name','price','excnum'],
  skillData: ['id','name','level','buff'],
  info: ['name','lv','rate','validTime'],
  tableData: ['name','lv','rate'],
};
function immortalStars(level: unknown) {
  const count = typeof level === 'string' ? level.length : Number(level);
  if (!Number.isSafeInteger(count) || count <= 0) return '';
  return count <= 1000 ? '⭐'.repeat(count) : '⭐ × ' + count;
}
function DataTable({ rows, kind, exchange, expanded, onExpand }: {
  rows: Row[]; kind: string; exchange?: (n: number) => void; expanded?: string[]; onExpand?: (id: string) => void;
}) {
  if (!rows.length) return <p>暂无记录</p>;
  const keys = columns[kind];
  return (
    <table className="mac-table">
      <thead>
        <tr>
          {keys.map((k) => (
            <th key={k}>{title[k] || k}</th>
          ))}
          {exchange && <th>操作</th>}
          {onExpand && <th>时间</th>}
        </tr>
      </thead>
      <tbody>
        {rows.map((r, i) => (
          <tr key={String(r.index ?? r.no ?? i)}>
            {keys.map((k) => (
              <td key={k}>{k === 'fertilize' && !r[k] ? '-' : k === 'lv' && kind === 'tableData'
                ? immortalStars(r[k]) : String(r[k] ?? '')}</td>
            ))}
            {exchange && (
              <td>
                <details>
                  <summary>操作</summary>
                  <button type="button" disabled={Number(r.status) === 1} onClick={event => {
                    const menu = event.currentTarget.closest('details');
                    if (menu) menu.open = false;
                    exchange(Number(r.no));
                  }}>兑换</button>
                </details>
              </td>
            )}
            {onExpand && <td>
              <button type="button" aria-expanded={expanded?.includes(String(r.index))}
                onClick={() => onExpand(String(r.index))}>查看时间</button>
              {expanded?.includes(String(r.index)) && <div>药水冷却时间 {String(r.tool_time ?? '')}<br />
                作物收获时间 {String(r.harvest ?? '')}</div>}
            </td>}
          </tr>
        ))}
      </tbody>
    </table>
  );
}

const panelViews = ['farm', 'garden', 'vip', 'jieqi', 'xiaoxian'];

export function FarmHelperPanel({ id, debug = false }: { id: number; debug?: boolean }) {
  const [saved, setSaved] = useState<SharkRuleState>(),
    [draft, setDraft] = useState<SharkRuleState>();
  const [open, setOpen] = useState(false),
    [busy, setBusy] = useState(false),
    [message, setMessage] = useState('');
  const [week, setWeek] = useState('week1'),
    [view, setView] = useState('farm'),
    [snapshots, setSnapshots] = useState<Record<string, unknown>>({});
  const [loading, setLoading] = useState(false);
  const [refreshRound, setRefreshRound] = useState(0);
  const manualPending = useRef(false);
  const gardenReady = useRef(false);
  const data = snapshots[view];
  const [keyword, setKeyword] = useState(''),
    [found, setFound] = useState<Row[] | null>(null),
    [target, setTarget] = useState(92004);
  const [gardenTab, setGardenTab] = useState('baseDatas');
  const [seasonTab, setSeasonTab] = useState('orderData');
  const [expandedLands, setExpandedLands] = useState<string[]>([]);
  useEffect(() => {
    if (found === null) return;
    const timer = setTimeout(() => setFound(null), 3000);
    return () => clearTimeout(timer);
  }, [found]);
  const [expanded, setExpanded] = useState<string[]>(['普通农田']);
  const [rawOrders, setRawOrders] = useState(false);
  const [orderCards, setOrderCards] = useState<Record<string, string[]> | null>(null);
  const [edit, setEdit] = useState<HelperRuleEdit | null>(null);
  const [catalog, setCatalog] = useState<Awaited<ReturnType<typeof api.farmHelperRuleCatalog>>>();
  useEffect(() => {
    if (!open) return;
    let live = true;
    api.farmHelperRuleCatalog().then(result => { if (live) setCatalog(result); })
      .catch(() => { if (live) setCatalog(undefined); });
    return () => { live = false; };
  }, [open]);
  useEffect(() => {
    if (!open || saved) return;
    let current = true;
    api
      .sharkRules(id)
      .then(({ config }) => {
        if (current) {
          setSaved(config[plugin]);
          setDraft(config[plugin]);
        }
      })
      .catch((e) => {
        if (current) setMessage(String(e));
      });
    return () => {
      current = false;
    };
  }, [open, id, saved]);
  const rule = draft?.rule ?? {},
    weeks = (rule.weekset ?? {}) as Record<string, Row>,
    current = weeks[week] ?? {};
  const cards = orderCards ?? readWeekOrders(current);
  function saveWeekCards(key: string, lines: string[]) {
    const updated = { ...cards, [key]: lines };
    setOrderCards(updated);
    const fields = Object.fromEntries(Object.entries(updated).map(([name, rows]) => [name, rows.join('|')]));
    patch('weekset', { ...weeks, [week]: { ...current, ...fields } });
  }
  function patch(key: string, value: unknown, weekly = false) {
    setDraft(
      (s) =>
        s && {
          ...s,
          rule: weekly
            ? { ...s.rule, weekset: { ...weeks, [week]: { ...current, [key]: value } } }
            : { ...s.rule, [key]: value },
        },
    );
  }
  async function perform(fn: () => Promise<void>) {
    if (manualPending.current) return;
    manualPending.current = true;
    setBusy(true);
    setMessage('');
    try {
      await fn();
    } catch (e) {
      setMessage(String(e));
    } finally {
      manualPending.current = false;
      setBusy(false);
    }
  }
  async function read(which: string) {
    const r = await api.farmHelperPanel(id, which);
    if (!r.ok) throw Error(r.summary);
    setSnapshots(previous => ({ ...previous, [which]: r.rows }));
  }
  useEffect(() => {
    if (!open) {
      gardenReady.current = false;
      setSnapshots({});
      return;
    }
    let live = true;
    let timer: ReturnType<typeof setTimeout>;
    async function load(views: string[]) {
      if (manualPending.current) {
        timer = setTimeout(() => void load(views), 1000);
        return;
      }
      setLoading(true);
      let pendingGarden = false;
      try {
        for (const which of views) {
          try {
            const r = await api.farmHelperPanel(id, which);
            if (!live) return;
            if (r.ok) {
              if (which !== 'farm' || r.rows) setSnapshots(previous => ({ ...previous, [which]: r.rows }));
            } else if (r.blocked) { setMessage(r.summary); return; }
            else if (!r.pending) setMessage(r.summary);
            if (which === 'garden') {
              if (r.ok && r.rows != null) gardenReady.current = true;
              pendingGarden = !gardenReady.current;
            }
          } catch (e) {
            if (!live) return;
            if (which === 'garden') pendingGarden = !gardenReady.current;
            setMessage(String(e));
          }
        }
        if (pendingGarden) timer = setTimeout(() => void load(['garden']), 1000);
      } finally {
        if (live) setLoading(false);
      }
    }
    void load(panelViews);
    return () => {
      live = false;
      clearTimeout(timer);
    };
  }, [open, id, refreshRound]);
  function action(which: string, input?: unknown) {
    void perform(async () => {
      const r = await api.farmHelperPanel(id, which, input);
      if (!r.ok) throw Error(r.summary);
      if (which === 'refreshXiaoxian') setSnapshots(previous => ({ ...previous, xiaoxian: r.rows }));
      else setRefreshRound(previous => previous + 1);
      setMessage(r.summary);
    });
  }
  const dirty = draft !== saved;
  const developer = debug || String(rule.version ?? '').includes('-beta');
  function field(k: string, weekly = false) {
    if (k === 'garden_debug' && !debug) return null;
    if (['friend_farm_interval', 'friend_farm_show_all'].includes(k) && !developer) return null;
    if (k === 'friend_farm_friends' && !(Array.isArray(rule.friend_farm_scan_modes) && rule.friend_farm_scan_modes.includes('priority'))) return null;
    if ((k === 'garden_save_amount' || k === 'garden_sale_max_ml') && !rule.garden_auto_sale) return null;
    const glove = !!(rule.farm_use_goldglove || rule.farm_use_bronzeglove);
    if (k === 'glove_use_plan' && !glove) return null;
    if (rule.harvest_refuse && ['glove_use_plan','farm_use_goldglove','farm_use_bronzeglove','harvest_delay'].includes(k)) return null;
    const maxTools = Number(rule.garden_max_count);
    const disabled = (k === 'harvest_delay' && glove) ||
      (k === 'garden_land_tool_id' && !rule.garden_use_land_tool) ||
      (k === 'garden_leaf_tool_id' && !rule.garden_use_leaf_tool) ||
      (k === 'garden_save_vcoin_amount' && !rule.garden_auto_upgrade) ||
      (k === 'garden_use_cd_tool' && (!rule.garden_use_speed_tool || (maxTools > 0 && maxTools <= 60)));
    const min = k.endsWith('_interval') ? 60 : k === 'garden_left_day_use_time_tool' ? 1 :
      k === 'garden_use_time_tool_until_ml' ? 300 : 0;
    const value = (weekly ? current : rule)[k],
      opts = catalog?.choices[k] ?? choices[k],
      set = (v: unknown) => patch(k, v, weekly);
    if (k in clearableText)
      return <div key={k}>
        <label>{names[k]} <input value={String(value ?? '')} placeholder={clearableText[k]} onChange={e => set(e.target.value)} /></label>
        {String(value ?? '') !== '' && <button type="button" aria-label={'清空' + names[k]} onClick={() => set('')}>清空</button>}
      </div>;
    if (tagFields.has(k)) {
      const selected: unknown[] = Array.isArray(value) ? value : [];
      const available = opts.filter(([v]) => k !== 'friend_farm_scan_modes' || v !== 'all' || rule.friend_farm_show_all);
      const remove = (index: number) => set(selected.filter((_, i) => i !== index));
      return <fieldset key={k}>
        <legend>{names[k]}</legend>
        {selected.map((item, i) => {
          const label = available.find(([v]) => v === item)?.[1] ?? String(item);
          return <button type="button" key={i} aria-label={'移除 ' + label} onClick={() => remove(i)}>{label} ×</button>;
        })}
        {available.map(([v, label]) => (
          <label key={v}><input type="checkbox" checked={selected.includes(v)} onChange={e =>
            e.target.checked ? set([...selected, v]) : remove(selected.indexOf(v))} />{label} </label>
        ))}
      </fieldset>;
    }
    if (k === 'garden_lands' || k === 'garden_old_lands') {
      const selected = Array.isArray(value) ? value : [];
      return (
        <fieldset key={k}>
          <legend>{names[k]}</legend>
          {opts.map(([v, label]) => (
              <label key={v}>
                <input
                  type="checkbox"
                  checked={selected.includes(v)}
                  disabled={k === 'garden_old_lands' && !(Array.isArray(rule.garden_lands) && rule.garden_lands.includes(v))}
                  onChange={(e) => set(e.target.checked ? [...selected, v] : selected.filter((x) => x !== v))}
                />
                {label}{' '}
              </label>
            ))}
        </fieldset>
      );
    }
    if ((Array.isArray(value) && !opts) || k in newOrderLines) {
      const lines = weekly ? cards[k] : Array.isArray(value)
        ? value
        : String(value ?? '')
            .split('|')
            .filter(Boolean);
      const saveLines = (list: string[]) => weekly ? saveWeekCards(k, list) : set(list);
      return (
        <fieldset key={k}>
          <legend>{names[k]}</legend>
          {weekly && typeof value === 'string' && value && <p>{value.split('|').map(line => describeWeekOrder(k, line)).join('；')}</p>}
          {lines.map((line, i) => (
            <div key={i}>
              <code>{String(line)}</code>{' '}
              <button onClick={() => setEdit({ key: k, index: i, line: String(line), weekly })}>编辑</button>
              <button onClick={() => saveLines(lines.filter((_, j) => i !== j))}>删除</button>
            </div>
          ))}
          {weekly && rawOrders && (
            <label>
              原始{names[k]} <input value={String(value ?? '')} onChange={e => {
                setOrderCards(cards);
                set(e.target.value);
              }} />
            </label>
          )}
          <button
            onClick={() =>
              setEdit({
                key: k,
                index: -1,
                weekly,
                line:
                  newOrderLines[k] ??
                  (k.endsWith('_plant')
                    ? k.startsWith('vip_')
                      ? '1-10='
                      : '1-24='
                    : (k.startsWith('vip_') ? '1-10' : '1-24') + (k.includes('preharvest') ? ':1=32' : ':1:5=32')),
              })
            }
          >
            添加规则
          </button>
        </fieldset>
      );
    }
    if (!opts && !numericFields.has(k) && typeof value === 'boolean')
      return (
        <label key={k}>
          <input type="checkbox" checked={value} disabled={disabled} onChange={(e) => set(e.target.checked)} />
          {names[k]}
          {k === 'garden_auto_sale' && <small>（0.7.5：关闭仅隐藏出售条件。补种、补药或升级缺 V 币时，仍可能按已保存的条件出售仓库花藤。）</small>}
        </label>
      );
    if (opts) {
      const selected = opts.findIndex(([v]) => v === value);
      return (
        <label key={k}>
          {names[k]}{' '}
          <select
            disabled={disabled}
            value={selected < 0 ? '__unmatched__' : String(opts[selected][0])}
            onChange={(e) => set(opts.find(([v]) => String(v) === e.target.value)?.[0])}
          >
            {selected < 0 && <option disabled value="__unmatched__">{value == null || typeof value === 'object' ? '' : String(value)}</option>}
            {opts.map(([v, label]) => (
              <option value={v} key={v}>
                {label}
              </option>
            ))}
          </select>
        </label>
      );
    }
    const numeric = numericFields.has(k);
    const whole = numeric && k !== 'score_limit' && k !== 'xiaoxian_interval';
    return (
      <label key={k}>
        {names[k]}{' '}
        <input
          type={numeric ? 'number' : 'text'}
          value={String(value ?? '')}
          min={min}
          disabled={disabled}
          step={numeric && !whole ? 'any' : undefined}
          onBlur={numeric && value != null && value !== '' ? () => {
            const n = Number(value);
            const bounded = Number.isFinite(n) ? Math.max(min, whole ? Math.round(n) : n) : null;
            if (bounded !== value) set(bounded);
          } : undefined}
          onChange={(e) => set(numeric
            ? (e.target.value === '' ? (k === 'harvest_delay' ? 0 : null) : e.target.valueAsNumber)
            : e.target.value)}
        />
      </label>
    );
  }
  const renderTable = (key: string, rows: Row[]) => (
    <section key={key}>
      <h4>{title[key] || key}</h4>
      <DataTable rows={rows} kind={key} exchange={key === 'shopDatas' ? (n) => action('exchange', n) : undefined}
        expanded={expandedLands} onExpand={key === 'landDatas' ? land => setExpandedLands(prior =>
          prior.includes(land) ? prior.filter(v => v !== land) : [...prior, land]) : undefined} />
    </section>
  );
  const panel = (data ?? {}) as Row;
  const selectedTable = view === 'garden' ? gardenTab : seasonTab;
  const tableRows = (key: string) => Array.isArray(panel[key]) ? panel[key] as Row[] : [];
  return (
    <details className="panel" onToggle={(e) => setOpen(e.currentTarget.open)}>
      <summary>农场助手 · 毛巴马 0.7.5</summary>
      <fieldset disabled={busy || !draft}>
        <legend>运行与规则</legend>
        <label>
          <input
            type="checkbox"
            checked={!!draft?.enabled}
            onChange={(e) => setDraft((s) => s && { ...s, enabled: e.target.checked })}
          />
          启用插件
        </label>{' '}
        <button
          disabled={!dirty || !!edit}
          onClick={() =>
            void perform(async () => {
              if (draft) {
                const r = await api.saveSharkRule(id, plugin, draft);
                setDraft(r.state);
                setSaved(r.state);
                setMessage('已保存');
              }
            })
          }
        >
          保存
        </button>
        <button
          disabled={!dirty}
          onClick={() => {
            setDraft(saved);
            setOrderCards(null);
            setEdit(null);
          }}
        >
          取消修改
        </button>
        <button
          disabled={dirty || !!edit}
          onClick={() =>
            void perform(async () => {
              setMessage((await api.runSharkRule(id, plugin)).result.summary);
            })
          }
        >
          执行已保存规则
        </button>
        <button onClick={() => setExpanded(Object.keys(groups))}>展开全部</button>
        <button onClick={() => setExpanded([])}>收缩全部</button>
        {draft &&
          Object.entries(groups).map(([group, keys]) => (
            <section key={group}>
              <button
                aria-expanded={expanded.includes(group)}
                onClick={() =>
                  setExpanded(
                    expanded.includes(group) ? expanded.filter((s) => s !== group) : [...expanded, group],
                  )
                }
              >
                {group}
              </button>
              {expanded.includes(group) && (
                <div style={{ display: 'grid', gap: 6, padding: '8px 0' }}>
                  {keys.filter(k => k === moduleSwitch[group] || rule[moduleSwitch[group]] ||
                    (developer && ['friend_farm_interval','friend_farm_show_all'].includes(k))).map(k => field(k))}
                  {group === '节气' && !!rule.jieqi_enable && (
                    <fieldset>
                      <legend>按周配置</legend>
                      {developer && <label>
                        <input
                          type="checkbox"
                          checked={rawOrders}
                          onChange={(e) => setRawOrders(e.target.checked)}
                        />
                        显示订单原始输入
                      </label>}
                      <details>
                        <summary>周配置用法</summary>
                        <p>
                          特殊订单类型 1 为金币，2 为点券，3
                          为节气点。普通订单在特殊单提交完后按条件保留。光为阳光系数（9 至
                          14），分为果实需求数量的末位（0 至 9），量为最低需求数量。积分上限为 0 时跳过订单处理。
                        </p>
                      </details>
                      <details>
                        <summary>偷种说明</summary>
                        <p>每天最多 10 颗。指定好友优先，兜底时起不限品种，23 点停止。</p>
                      </details>
                      <select value={week} onChange={e => { setOrderCards(null); setWeek(e.target.value); }}>
                        {weekKeys.map((w, i) => (
                          <option key={w} value={w}>
                            第 {i + 1} 周
                          </option>
                        ))}
                      </select>
                      {weekFields.map((k) => (
                        <div key={k}>{field(k, true)}</div>
                      ))}
                      {current.steal_way === 4 &&
                        fromNames(['后稷', '神农', '羲和', '雨师']).map(([v, label]) => (
                          <label key={v}>
                            {label}
                            <input
                              type="number"
                              min="0"
                              value={Number((current.steal_list as Row)?.['seed' + v] ?? 0)}
                              onChange={(e) =>
                                patch(
                                  'steal_list',
                                  { ...(current.steal_list as Row), ['seed' + v]: Number(e.target.value) },
                                  true,
                                )
                              }
                            />
                          </label>
                        ))}
                      <details>
                      <summary>复制周配置</summary>
                      {[...weekKeys.filter((w) => w !== week), 'all'].map((w) => (
                        <button
                          key={w}
                          onClick={() => {
                            const targets = w === 'all' ? weekKeys.filter(key => key !== week) : [w];
                            if (window.confirm('将第 ' + week.slice(-1) + ' 周配置复制到第 ' +
                              targets.map(key => key.slice(-1)).join('、') + ' 周并覆盖其配置？')) {
                              const seedList = current.steal_list as Row;
                              patch('weekset', {
                                ...weeks,
                                ...Object.fromEntries(
                                  targets.map(key => [key, {
                                    ...Object.fromEntries(weekFields.map(field => [field, current[field]])),
                                    steal_list: Object.fromEntries(['seed1','seed2','seed3','seed4'].map(seed => [seed, seedList?.[seed] ?? 0])),
                                  }]),
                                ),
                              });
                              if (w === 'all') setMessage('批量复制成功');
                            }
                          }}
                        >
                          复制到{w === 'all' ? '全部' : '第 ' + w.slice(-1) + ' 周'}
                        </button>
                      ))}
                      </details>
                    </fieldset>
                  )}
                </div>
              )}
            </section>
          ))}
      </fieldset>
      {edit && (
        <HelperRuleEditor
          crops={catalog?.crops ?? []}
          key={edit.key + edit.index}
          edit={edit}
          label={names[edit.key]}
          onCancel={() => setEdit(null)}
          onSave={(line, destination = edit.key) => {
            if (destination !== edit.key) {
              setDraft(state => {
                if (!state) return state;
                const from = state.rule[edit.key], to = state.rule[destination];
                const existing = Array.isArray(to) ? to : [];
                // The merged editor lists stage rules before preharvest rules.
                const prepend = edit.index >= 0 && destination.includes('preharvest');
                return { ...state, rule: { ...state.rule,
                  [edit.key]: Array.isArray(from) ? from.filter((_, i) => i !== edit.index) : [],
                  [destination]: prepend ? [line, ...existing] : [...existing, line],
                } };
              });
              setEdit(null);
              return;
            }
            const before = edit.weekly ? cards[edit.key] : rule[edit.key];
            const list = Array.isArray(before)
              ? [...before]
              : String(before ?? '')
                  .split('|')
                  .filter(Boolean);
            list[edit.index < 0 ? list.length : edit.index] = line;
            if (edit.weekly) saveWeekCards(edit.key, list);
            else patch(edit.key, list);
            setEdit(null);
          }}
        />
      )}
      <fieldset disabled={busy || loading}>
        <legend>状态与操作</legend>
        <label>
          查看{' '}
          <select
            aria-label="查看"
            value={view}
            onChange={(e) => {
              setView(e.target.value);
            }}
          >
            {panelViews.map((v) => (
              <option key={v} value={v}>
                {title[v]}
              </option>
            ))}
          </select>
        </label>
        {view !== 'farm' && <button onClick={() => view === 'jieqi'
          ? void perform(() => read('jieqi')) : setRefreshRound(previous => previous + 1)}>刷新</button>}
        {(view === 'garden' || view === 'jieqi') && <label>
          {view === 'garden' ? '花园数据' : '节气数据'}
          <select value={selectedTable} onChange={e => view === 'garden' ? setGardenTab(e.target.value) : setSeasonTab(e.target.value)}>
            {(view === 'garden' ? gardenTables : seasonalTables).map(k => <option key={k} value={k}>{title[k]}</option>)}
          </select>
        </label>}
        {view === 'garden' && gardenTab === 'shopDatas' && <button onClick={() => action('refreshShop')}>免费刷新商店</button>}
        {view === 'xiaoxian' && (
          <>
            <select aria-label="目标小仙" value={target} onChange={(e) => setTarget(Number(e.target.value))}>
              {immortals.map(([v, label]) => (
                <option key={v} value={92000 + Number(v)}>
                  {label}
                </option>
              ))}
            </select>
            <button onClick={() => action('refreshXiaoxian', target)}>刷小仙</button>
          </>
        )}
        {(view === 'farm' || view === 'vip') && <DataTable rows={Array.isArray(data) ? data : []} kind={view} />}
        {view === 'jieqi' && <p>阳光值 {String(panel.sun ?? '--')} · 节气点 {String(panel.jieqidian ?? '--')} ·
          向日葵积分 {String(panel.score ?? '--')} · 特殊订单 {String(panel.specialcount ?? 0)}/{String(panel.totalspecial ?? 12)} ·
          已提交 {String(panel.finishcount ?? 0)}/100</p>}
        {(view === 'garden' || view === 'jieqi') && renderTable(selectedTable, tableRows(selectedTable))}
        {view === 'xiaoxian' && (
          <>
            {!!panel.info && renderTable('info', [panel.info as Row])}
            {renderTable('tableData', tableRows('tableData'))}
          </>
        )}
        {view === 'farm' && <>
        <label>
          种子编号或名称 <input value={keyword} placeholder="id或名称(多个用,分隔)" onChange={(e) => setKeyword(e.target.value)} />
        </label>
        {keyword && <button onClick={() => setKeyword('')}>清空查询</button>}
        <button
          disabled={keyword === ''}
          onClick={() =>
            void perform(async () => {
              const r = await api.farmHelperPanel(id, 'search', keyword);
              if (!r.ok) throw Error(r.summary);
              setFound(r.rows as Row[]);
            })
          }
        >
          查询种子
        </button>
        </>}
        {found && <div role="status">
          {found.length ? found.map(row => <div key={String(row.id)}>{String(row.name)}: {String(row.id)}</div>) : '查询无果!'}
          <button onClick={() => setFound(null)}>关闭查询结果</button>
        </div>}
      </fieldset>
      <details>
        <summary>更新日志</summary>
        {helperVersions.map((v) => (
          <section key={v.version}>
            <h4>
              {v.version} · {v.date}
              {v.version === 'v0.7.5' ? ' · 191' : ''}
            </h4>
            <ul>
              {v.notes.map((note, i) => (
                <li key={i}>{note}</li>
              ))}
            </ul>
          </section>
        ))}
      </details>
      {message && <p role="status">{message}</p>}
    </details>
  );
}
