import { useEffect, useRef, useState, type MouseEvent } from 'react';
import { api } from '../api';
import { ActivityInviteMode } from './ActivityInviteMode';
import { converters, labels, tomatoGroups, weeklyKeys } from '../data/tomatoActivityControls';

type Rule = Record<string, unknown>;
type State = Awaited<ReturnType<typeof api.tomatoActivity>>;
const tabs = { status: '活动状态', config: '活动配置', mine: '矿山', farm: '农场', pasture: '牧场',
  fsrm: '浮生若梦', yylm: '鱼跃龙门', sjms: '舌尖美食' };
const captions: Record<string, string> = { enable: '开启', auto_search: '自动搜寻', agree_model: '接受模式',
  invite_qq_list: '邀请列表', auto_jump: '自动跳跃', auto_get: '领取高度奖励', auto_get_rank_gift: '领取助力排行榜奖励',
  free: '领取体力和智慧点', cook: '制作美食', cook_area: '可重复提交区域', map: '点亮礼包', meishi: '美食礼包', xunzhang: '兑换勋章',
  kaikaile_method: '奖池和每批抽数', kaikaile_open_count: '目标总抽数', kaikaile_exchange_list: '兑换顺序',
  kaikaile_ticket_target: '奖券目标', kaikaile_reserve_baoshi: '保留宝石', app_farm_partConversion_exTime: '兑换时间',
  pasture_shouhuo_shiguang_list: '兑换物品编号' };
const nestedKeys: Record<string, string[]> = {
  fsrm: ['enable', 'auto_search', 'agree_model', 'invite_qq_list'],
  yylm: ['enable', 'auto_jump', 'auto_get', 'auto_get_rank_gift', 'agree_model', 'invite_qq_list'],
  sjms: ['enable', 'free', 'cook', 'map', 'meishi', 'xunzhang', 'cook_area'],
};
const textFields: Record<string, string> = {
  app_farm_partConversion_exTime: '例如 21:00',
  kaikaile_method: '1,1 单抽，1,10 十连',
  kaikaile_open_count: '目标总抽数',
  kaikaile_exchange_list: '奖品序号 1–6，用逗号分隔',
  kaikaile_ticket_target: '达到目标即停抽，0 表示不限',
  kaikaile_reserve_baoshi: '保留宝石下限',
  pasture_shouhuo_shiguang_list: '物品编号 1–13，用逗号分隔',
};
function caption(key: string) {
  return labels[key] || captions[key] || Object.entries({ master_final: '高级终末', normal_final: '普通终末', master: '高级',
    normal: '普通', exchangeon20: '20点后兑换', exchange_500: '兑换500档', exchange: '自动兑换', free: '免费领取', bet: '自动下注' })
    .find(([suffix]) => key.endsWith('_' + suffix))?.[1] || '自动执行';
}
function dismissOnBackdrop(event: MouseEvent<HTMLDialogElement>, close: () => void) {
  if(event.target!==event.currentTarget)return;
  const box=event.currentTarget.getBoundingClientRect();
  if(event.clientX<box.left || event.clientX>box.right || event.clientY<box.top || event.clientY>box.bottom)close();
}
function ActivityConfigs({ visible }: { visible: boolean }) {
  const [search, setSearch] = useState('');
  const [query, setQuery] = useState({ search: '', source: 'all', onlyActive: false, page: 1, field: 0, refresh: false });
  const { source, onlyActive, page, field } = query;
  const [data, setData] = useState<Extract<Awaited<ReturnType<typeof api.activityConfigs>>, {isok:true}>>(), [error, setError] = useState('');
  const [loading, setLoading] = useState(true);
  const [detail, show] = useState<Rule>();
  const dialog = useRef<HTMLDialogElement>(null);
  useEffect(() => {
    const element = dialog.current;
    if (!detail || !visible || !element) return;
    element.showModal();
    return () => element.close();
  }, [detail, visible]);
  const timer = useRef<ReturnType<typeof setTimeout>>();
  const attempted = useRef(false), loaded = useRef(false), pending = useRef(false);
  const lifetime = useRef(0);
  useEffect(() => () => { lifetime.current++; clearTimeout(timer.current); }, []);
  useEffect(() => {
    if (visible && attempted.current && !loaded.current && !pending.current)
      setQuery(q => ({ ...q, refresh: false }));
  }, [visible]);
  function searchChanged(value: string) {
    setSearch(value);
    clearTimeout(timer.current);
    timer.current = setTimeout(() => setQuery(q => ({ ...q, search: value, page: 1, refresh: false })), 400);
  }
  function load(change: Partial<typeof query>) {
    setQuery({ ...query, search, refresh: false, ...change });
  }
  useEffect(() => {
    const generation = lifetime.current;
    attempted.current = pending.current = true;
    setLoading(true);
    setError('');
    const q = new URLSearchParams({ search: query.search, source: query.source, onlyActive: String(query.onlyActive),
      page: String(query.page), pageSize: '50', refresh: String(query.refresh), sortAsc: 'false',
      sortField: ['start_time', 'expire_time', 'name'][query.field] });
    const offline = '插件未运行，请先开启总开关';
    api.activityConfigs(q).then(r => {
      if (generation !== lifetime.current) return;
      if (r.isok === false) { setError(r.msg || offline); return; }
      loaded.current = true;
      setData(r);
    }, () => { if (generation === lifetime.current) setError(offline); })
      .finally(() => { if (generation === lifetime.current) { pending.current = false; setLoading(false); } });
  }, [query]);
  const pageCount = Math.max(1, Math.ceil((data?.total ?? 0) / 50));
  const firstMiddle = Math.max(2, Math.min(page - 2, pageCount - 5));
  const pages = Array.from({length: Math.min(5, Math.max(0, pageCount - 2))}, (_, i) => firstMiddle + i);
  const pageButton = (n: number) => <button key={n} aria-label={`第 ${n} 页`} aria-current={page === n ? 'page' : undefined}
    onClick={() => { if (page !== n) load({page:n}); }}>{n}</button>;
  return <section hidden={!visible}>
    <input aria-label="搜索配置任意字段" placeholder="搜索ID/名称/任意字段" value={search} onChange={e => searchChanged(e.target.value)} />
    {search && <button type="button" onClick={() => searchChanged('')}>清空配置搜索</button>}
    <select aria-label="配置来源" value={source} onChange={e => load({ page: 1, source: e.target.value })}>
      <option value="all">全部</option><option value="farm">农场</option><option value="ranch">牧场</option></select>
    <label><input type="checkbox" checked={onlyActive} onChange={e => load({ page: 1, onlyActive: e.target.checked, refresh: e.target.checked })} />只看进行中</label>
    <button onClick={() => load({ page: 1, field: (field + 1) % 3 })}>{['开始时间', '结束时间', '活动名称'][field]} ↓</button>
    <button disabled={loading} onClick={() => load({ page: 1, refresh: true })}>刷新</button> 共 {data?.total ?? 0} 条
    <table><thead><tr>{['来源', '名称', '模块', '玩法', '开始', '结束', '操作'].map(c => <th key={c}>{c}</th>)}</tr></thead>
      <tbody>{data?.rows.map((r, i) => <tr key={i}>{['source', 'name', 'module', 'playType', 'start_time', 'expire_time'].map(k => <td key={k}>{String(r[k] ?? '')}</td>)}
        <td><button onClick={() => show(r)}>详情</button></td></tr>)}</tbody></table>
    <nav aria-label="活动配置分页">
      <button disabled={page === 1} onClick={() => load({ page: page - 1 })}>上一页</button>
      {pageButton(1)}
      {firstMiddle > 2 && <button aria-label="向前五页" onClick={() => load({page:Math.max(1,page-5)})}>…</button>}
      {pages.map(pageButton)}
      {pageCount > 7 && firstMiddle + 5 < pageCount && <button aria-label="向后五页" onClick={() => load({page:Math.min(pageCount,page+5)})}>…</button>}
      {pageCount > 1 && pageButton(pageCount)}
      <button disabled={page >= pageCount} onClick={() => load({ page: page + 1 })}>下一页</button>
    </nav>
    {!loading && !data?.rows.length && <p role={error ? 'alert' : undefined}>{error || '暂无数据，点「刷新」加载游戏活动配置'}</p>}
    {detail && visible && <dialog ref={dialog} aria-label={String(detail.name || detail.abname || detail.module || detail.id || '记录')+' - 详情'}
      onCancel={e=>{e.preventDefault();show(undefined);}} onClick={e=>dismissOnBackdrop(e,()=>show(undefined))}>
      <h4>{String(detail.name || detail.abname || detail.module || detail.id || '记录')} - 详情</h4>
      <button onClick={() => show(undefined)}>关闭详情</button><pre style={{ whiteSpace: 'pre-wrap' }}>{JSON.stringify(detail, null, 2)}</pre>
    </dialog>}
  </section>;
}

function TomatoSettings({ id }: { id: number }) {
  const [data, setData] = useState<State>(), [patch, setPatch] = useState<Rule>({});
  const [enabled, setEnabled] = useState<boolean>(), [tab, setTab] = useState<keyof typeof tabs>('status');
  const [visitedConfig, setVisitedConfig] = useState(false);
  const ruleOpened = useRef(false);
  const [notice, setNotice] = useState(''), [busy, setBusy] = useState(false), [revision, refresh] = useState(0);
  const [readingStatus,setReadingStatus] = useState(false);
  const initialized=useRef(false);
  const [domain, setDomain] = useState('all'), [search, setSearch] = useState(''), [direction, sort] = useState(0);
  const [picker, setPicker] = useState<{key: string; options: string[]; order: boolean; picked: string[]}>();
  const pickerDialog=useRef<HTMLDialogElement>(null);
  const pickerKey=picker?.key;
  useEffect(()=>{
    const element=pickerDialog.current;
    if(!element || !pickerKey)return;
    element.showModal();
    return ()=>element.close();
  },[pickerKey]);
  const converterNames = useRef<State['converters']>();
  useEffect(() => {
    let current = true;
    setReadingStatus(true);
    api.tomatoActivity(id).then(r => {
      if (!current) return;
      if (!initialized.current) setNotice('');
      initialized.current=true;
      setData(previous=>previous?{...previous,panel:r.panel}:r);
    }, e => { if (current && !initialized.current) setNotice(String(e)); })
      .finally(()=>{if(current)setReadingStatus(false);});
    return () => { current = false; };
  }, [id, revision]);
  if (!data) return <p>{notice || '正在读取活动设置…'} <button disabled={readingStatus} onClick={() => refresh(v => v + 1)}>刷新</button></p>;
  const rule = { ...data.rule, ...patch };
  const converterKey = 'app_farm_partConversion';
  const converterLabel = '开启自动兑换';
  const savedSelection = rule[converterKey];
  const converterSelection = Array.isArray(savedSelection) ? savedSelection : [];
  const converterEnabled = converterSelection.includes(converterLabel);
  const change = (key: string, value: unknown) => setPatch(p => ({ ...p, [key]: value }));
  const groups = tomatoGroups.filter(g => g.type === tab).sort((a, b) =>
    Number(b.keys.some(k => weeklyKeys.has(k))) - Number(a.keys.some(k => weeklyKeys.has(k))));
  const bulk = (on: boolean) => setPatch(p => ({ ...p, ...Object.fromEntries(groups.flatMap(g =>
    g.keys.filter(k => k !== converterKey && typeof rule[k] !== 'string' && !Array.isArray(rule[k])).map(k => [k, on]))) }));
  const save = async () => {
    setBusy(true);
    try {
      const r = await api.saveSharkRule(id, data.pluginId, { enabled, rule: patch });
      setData(previous => previous && ({ ...previous, ...r.state })); setPatch({}); setEnabled(undefined); setNotice('已保存');
    } catch (e) { setNotice(String(e)); } finally { setBusy(false); }
  };
  const control = (key: string, nested?: Rule) => {
    const value = (nested ?? rule)[key];
    const update = (v: unknown) => nested ? change(tab, { ...nested, [key]: v }) : change(key, v);
    if (key === converterKey) return <label key={key}><input type="checkbox" checked={converterEnabled}
      onChange={e => update(e.target.checked ? [...converterSelection, converterLabel] : converterSelection.filter(v => v !== converterLabel))} />{converterLabel}</label>;
    const converter = converters.find(c => c.orderKey === key || c.toolsKey === key);
    if (converter) {
      const order = key === converter.orderKey;
      const rawOrder = String(value || '').trim();
      const picked = order ? (rawOrder ? rawOrder.split(/[,，\s]+/).map(Number).filter(n => !Number.isNaN(n)).map(String) : [])
        : Array.isArray(value) ? value.map(String) : [];
      return <button key={key} onClick={async () => {
        if (!converterNames.current) {
          try {
            const { converters: names } = await api.tomatoActivity(id);
            if (names.length) converterNames.current = names;
          } catch { /* Use the rule page's fallback names until the next open. */ }
        }
        const live = converterNames.current?.filter(c => c.tools.join(',').includes(converter.match)).at(-1);
        const liveOptions = order ? live?.prizes : live?.tools;
        const options = liveOptions?.length ? liveOptions : order ? converter.exFallback : converter.toolsFallback;
        setPicker({ key, options, order, picked });
      }}>{converter.name} · {order ? '兑换顺序' : '转换物品'} {picked.join(', ')}</button>;
    }
    const disabled = Boolean(nested && key !== 'enable' && !nested.enable);
    if (key === 'invite_qq_list') return <label key={key}>{caption(key)} <textarea rows={8} disabled={disabled} placeholder="输入邀请的 QQ 号，可用任意符号分隔"
      value={String(value ?? '')} onChange={e => update(e.target.value)} /></label>;
    if (key === 'agree_model') return <ActivityInviteMode key={key} label={caption(key)} value={value}
      disabled={disabled} onChange={update}/>;
    if (key === 'cook_area') return <fieldset key={key}><legend>{caption(key)}</legend>{Array.from({length: 7}, (_, i) => i + 1).map(n => {
      const selected = Array.isArray(value) ? value : [];
      return <label key={n}><input type="checkbox" disabled={disabled} checked={selected.includes(n)}
        onChange={e => {
          const next = [...selected], index = next.indexOf(n);
          if (e.target.checked && index < 0) next.push(n);
          if (!e.target.checked && index >= 0) next.splice(index, 1);
          update(next);
        }} />{n}</label>;
    })}</fieldset>;
    if (Object.hasOwn(textFields, key)) return <div key={key}><label>{caption(key)} <input disabled={disabled}
      placeholder={textFields[key]} value={String(value ?? '')} onChange={e => update(e.target.value)} /></label>
      {String(value ?? '')!=='' && <button type="button" disabled={disabled} aria-label={'清空'+caption(key)} onClick={()=>update('')}>清空</button>}</div>;
    return <label key={key}><input disabled={disabled} type="checkbox" checked={Boolean(value)} onChange={e => update(e.target.checked)} />{caption(key)}</label>;
  };
  const ranks = new Map(['失败', '成功', '等待执行', '未启用', '活动未进行', '未知状态'].map((label, index) => [label, index]));
  const rows = data.panel.activities.filter(r => (domain === 'all' || r.type === domain) && r.name.toLowerCase().includes(search.trim().toLowerCase()));
  if (direction) {
    rows.sort((a, b) => (ranks.get(a.status) ?? 99) - (ranks.get(b.status) ?? 99));
    if (direction < 0) rows.reverse();
  }
  return <fieldset disabled={busy} style={{display: 'grid', gap: 8}}>
    <div><label><input type="checkbox" checked={enabled ?? data.enabled} onChange={e => setEnabled(e.target.checked)} />插件总开关</label>
      <label><input type="checkbox" checked={Boolean(rule.enable_activity)} onChange={e => change('enable_activity', e.target.checked)} />活动版块</label>
      <button disabled={enabled === undefined && !Object.keys(patch).length} onClick={save}>保存设置</button> <span role="status">{notice}</span></div>
    <select aria-label="番茄活动页" value={tab} onChange={e => {
      const next = e.target.value as keyof typeof tabs;
      setTab(next);
      if (tab === 'status') sort(0);
      if (next === 'config') setVisitedConfig(true);
      if (next !== 'status' && next !== 'config' && !ruleOpened.current) {
        ruleOpened.current = true;
        // rule.vue initializes both checkbox-array models on its first mount.
        const initial: Rule = {};
        if (!Array.isArray(savedSelection)) initial[converterKey] = converterSelection;
        if (!Array.isArray(rule.app_farm_partConversionExchange)) initial.app_farm_partConversionExchange = [];
        setPatch(p => ({...initial, ...p}));
      }
      setPicker(undefined);
    }}>
      {Object.entries(tabs).map(([k, v]) => <option key={k} value={k}>{v}</option>)}</select>
    {tab === 'status' && <section><p>{data.panel.running ? '今日周期执行中' : data.panel.lastTs ? '今日周期已结束' : '尚未启动'} · 共 {data.panel.activities.length} 个活动</p>
      <select aria-label="活动类型" value={domain} onChange={e => setDomain(e.target.value)}><option value="all">全部</option><option value="farm">农场</option><option value="pasture">牧场</option></select>
      <input aria-label="搜索活动" placeholder="搜索活动名称" value={search} onChange={e => setSearch(e.target.value)} />
      {search && <button type="button" onClick={()=>setSearch('')}>清空活动搜索</button>}
      <button disabled={readingStatus} onClick={() => refresh(v => v + 1)}>刷新</button>
      <table><thead><tr><th>#</th><th>活动</th><th>类型</th><th aria-sort={direction === 1 ? 'ascending' : direction === -1 ? 'descending' : 'none'}><button onClick={() => sort(direction === 0 ? 1 : direction === 1 ? -1 : 0)}>状态</button></th><th>配置进行中</th></tr></thead>
        <tbody>{rows.map((r, index) => <tr key={r.module}><td>{index + 1}</td><td>{r.name}</td><td>{r.type === 'farm' ? '农场' : '牧场'}</td><td>{r.status}</td><td>{r.configActive === true ? '进行中' : r.configActive === false ? '未进行' : '—'}</td></tr>)}</tbody></table>
      {!rows.length && <p>{data.panel.activities.length ? '没有匹配的活动' : '暂无数据，等活动周期启动后点「刷新」'}</p>}</section>}
    {visitedConfig && <ActivityConfigs visible={tab === 'config'} />}
    {groups.length > 0 && <div><button onClick={() => bulk(true)}>一键全选</button> <button onClick={() => bulk(false)}>一键取消</button></div>}
    {groups.map(g => <fieldset key={g.name}><legend>{g.name}</legend>
      {g.keys[0] === converterKey && <p>按原包规则，未勾选时保存的空列表也会进入兑换流程。末日到点且材料或积分充足时会消耗资源。</p>}
      {g.keys.filter((k, i) => i === 0 ||
      (g.keys[0] === converterKey ? converterEnabled : g.keys[0] !== 'kaikaile_enable' || rule.kaikaile_enable)).map(k => control(k))}</fieldset>)}
    {tab === 'yylm' && <p>当天 10 点前跳过处理，到点后的下一轮才会查询活动。</p>}
    {(tab === 'fsrm' || tab === 'yylm') && <p>接受邀请时按 QQ 号在名单文字中查找。「只限邀请」会保留未匹配的请求，「拒绝非邀」会拒绝这些请求。</p>}
    {tab === 'sjms' && <p>材料需自行种植。最后一天 20 点后可提交和刷新菜谱。重复提交一次消耗的体力为区域编号加 1。</p>}
    {nestedKeys[tab]?.map(k => control(k, (rule[tab] ?? {}) as Rule))}
    {picker && <dialog ref={pickerDialog} aria-label={picker.order ? '选择兑换顺序' : '选择转换物品'}
      onCancel={e=>{e.preventDefault();setPicker(undefined);}} onClick={e=>dismissOnBackdrop(e,()=>setPicker(undefined))}>
      <fieldset><legend>{picker.order ? '选择兑换顺序' : '选择转换物品'}</legend>
      {picker.order && <p>当前顺序：{picker.picked.join(' → ') || '未选择'}</p>}
      {picker.options.map((name, i) => { const v = picker.order ? String(i + 1) : name, rank = picker.picked.indexOf(v);
        return <button key={i} aria-pressed={rank >= 0} onClick={() => {
          const picked = [...picker.picked];
          if (rank < 0) picked.push(v);
          else picked.splice(rank, 1);
          if (!picker.order) change(picker.key, picked);
          setPicker({ ...picker, picked });
        }}>
          {rank >= 0 ? (picker.order ? String(rank + 1) + '. ' : '✓ ') : ''}{name}</button>; })}
      {picker.order && <button onClick={() => setPicker({ ...picker, picked: [] })}>清空</button>}
      <button onClick={() => { if (picker.order) change(picker.key, picker.picked.join(',')); setPicker(undefined); }}>确定</button>
      <button onClick={() => setPicker(undefined)}>{picker.order ? '取消' : '关闭'}</button></fieldset></dialog>}
  </fieldset>;
}
export function TomatoActivityPanel({ id }: { id: number }) {
  const [open, setOpen] = useState(false);
  return <details onToggle={e => setOpen(e.currentTarget.open)}><summary>农•活动［番茄］</summary>{open && <TomatoSettings key={id} id={id} />}</details>;
}
