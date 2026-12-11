import { useEffect, useRef, useState } from 'react';
import { NumericRule } from './NumericRule';

const pluginId = '牧_功能_番茄_0_0_1';
const overviewGroups = [
  ['aqua','aq_','养殖'], ['hall','hf_','饲养大厅'], ['bird','bd_','栖息大树'],
  ['show','pf_','表演场'],
] as const;
const groups = [...overviewGroups,['steal','st_','好友产物']] as const;
type OptionValue = string | number;
type Rule = Record<string, boolean | string | number | OptionValue[] | null>;
type Field = {key: string; def: Rule[string]; desc: string};
type PickerRow = {id:OptionValue; name:string; house?:string; cLevel?:number; researchcost?:number; researchtime?:number; rank?:number; lv?:number; sale_type_tip?:string};
type BookRow = {isMaxLv:boolean; islightUp:boolean; compoundId: string; keyName: string; animal_name: string; harvest: number; release: number; backpack: number};
type State = {ok:boolean|null; running: boolean; lastTime: number; nextTime: number; summary: string; direction: string; logs: string[]};
type OverviewGroup = typeof overviewGroups[number][0];
type Overview = Partial<Record<OverviewGroup,{info?: Record<string, unknown>; tree?: Record<string, unknown>; tableData: Record<string, unknown>[]}>> & {syncTime?:number};
const columns: Record<string,string[]> = {
  aqua:['serial','name','house','newName','nextName','time'],hall:['name','status','food','product','time'],
  bird:['name','rank','lv','tip','time'], show:['opt_id','status','performeNum','time'],
};
const labels: Record<string,string> = {
  nick:'昵称',money:'金币',coupon:'点券',goldDiamond:'金钻',animalFood:'牧草',houseLv:'窝等级',shedLv:'棚等级',goldHouse:'金窝位',goldShed:'金棚位',
  freeTili:'免费体力',vt2279:'道具体力',spriteCount:'上阵数',cellNum:'舞台位',freepkNum:'已用免费PK',power:'精力',birdCount:'飞鸟数',
  serial:'栏位',name:'名称',house:'家',newName:'当前阶段',nextName:'下一阶段',time:'剩余',status:'状态',food:'食物',product:'产品',
  rank:'阶级',lv:'产出',tip:'状态',opt_id:'精灵编号',performeNum:'表演次数',
};
const bounds: Record<string, [number,number]> = {
  aq_interval:[5,120], hf_interval:[5,120], bd_interval:[5,120], pf_interval:[5,120], st_interval:[10,120],
  aq_food_min:[0,9999], aq_canned_threshold:[0,86400], aq_gold_card_min:[0,999], bd_work_time:[600,86400],
  bd_uplv_max:[110,410], pf_pk_max:[1,2], pf_warehouse_uplv:[0,15], pf_sell_keep:[0,999],
};
const birdTypes = ['金钻','经验','金币','精力','点券','奇遇币'];
const steps: Record<string,number> = {aq_food_min:100,aq_canned_threshold:600,bd_work_time:600,bd_uplv_max:10};
const requires: Record<string,string> = {
  aq_canned_id:'aq_canned',aq_canned_threshold:'aq_canned',aq_canned_book_only:'aq_canned',aq_canned_ids:'aq_canned',
  aq_animals:'aq_release',aq_gold_card_min:'aq_gold_card',aq_gold_card_mature:'aq_gold_card',
  hf_feed_ids:'hf_feed',hf_food_buy:'hf_feed',hf_magic_ids:'hf_magic',bd_uplv_max:'bd_uplv',bd_help_types:'bd_help',
  pf_pk_max:'pf_pk',pf_secret_six:'pf_secret_box',pf_sell_keep:'pf_sell',
};
function visibleField(key:string, rule:Rule) {
  if (key==='aq_house_id' || key==='aq_shed_id') return rule.aq_release && rule.aq_animals===2;
  if (key==='aq_release_ids') return rule.aq_release && rule.aq_animals===0;
  if (key==='aq_gold_card_book_only') return rule.aq_gold_card && rule.aq_gold_card_mature;
  return !requires[key] || rule[requires[key]];
}
const lists: Record<string, [OptionValue,string][]> = {
  aq_props: [[248,'双倍经验卡(7天)'],[250,'中级幼崽卡(7天)'],[251,'高级幼崽卡(7天)']],
  aq_jingzuan: [[1,'招财猫 · 200点券'],[4,'富贵竹 · 200点券'],[2,'经验蝴蝶 · 300经验'],[5,'经验蘑菇 · 300经验'],
    [3,'金蟾 · 400金币'],[6,'招财树 · 400金币'],[7,'金钱龟 · 500金钻'],[8,'貔貅 · 500金钻']],
  aq_animal_priority: [[1,'欢心企鹅'],[2,'图鉴兑换'],[3,'普通动物']],
  bd_dispatch: ['金币','经验','金钻','精力','点券','奇遇币'].map((label,i)=>[String(i+1),label]), bd_help_types: birdTypes.map((label,i)=>[String(i+1),label]),
};
const pickerHints: Record<string,string> = {
  aq_house_research:'按位置循环开科研', aq_shed_research:'按位置循环开科研',
  bd_dispatch_ids:'不选则按类型派遣', aq_animal_priority:'按选择顺序执行，默认: 企鹅→图鉴→普通',
};

function RuleList({field, value, rows, onOpen, onChange}: {
  field: Field; value: Rule[string]; rows?: PickerRow[]; onOpen: () => void; onChange: (v: OptionValue[]) => void;
}) {
  const {key, desc} = field;
  const [filter,setFilter] = useState('');
  const selected = Array.isArray(value) ? value : [];
  const options = rows?.map(row => {
    const rank = row.rank == null ? '' : (['','C','B','A','S'][row.rank] || row.rank);
    const label = key === 'bd_dispatch_ids' ? row.name+'('+rank+(row.lv ?? '')+') ['+(row.sale_type_tip ?? '')+'] ID:'+row.id
      : (row.name || '动物'+row.id)+' (Lv.'+row.cLevel+')';
    return {id:row.id, label, tip:row.researchcost == null ? '' : '科研成本: '+row.researchcost+'，科研时间: '+row.researchtime+'s'};
  }) ?? (lists[key] ?? []).map(([id,label])=>({id,label,tip:''}));
  // Older local saves used numbers for the two string-valued bird checkbox groups.
  const same = (a: OptionValue,b: OptionValue) => key==='bd_dispatch' || key==='bd_help_types' ? String(a)===String(b) : a===b;
  const remove = (index: number) => onChange(selected.filter((_,i)=>i!==index));
  const controls = options.filter(o=>!rows || o.label.toLowerCase().includes(filter.toLowerCase())).map(o=>{
    const index = selected.findIndex(v=>same(v,o.id));
    return <label key={o.id} title={o.tip}><input type="checkbox" checked={index>=0}
      disabled={key==='aq_animal_priority' && selected.length>=3 && index<0}
      onChange={()=>index>=0 ? remove(index) : onChange([...selected,o.id])}/>{o.label} </label>;
  });
  return <fieldset data-rule={key}><legend>{desc}</legend>
    {pickerHints[key] ? <>
      {selected.length ? <><ol>{selected.map((v,i)=>{
        const label = options.find(o=>same(v,o.id))?.label ?? String(v);
        return <li key={i}>{label} <button type="button" aria-label={'移除 '+label} onClick={()=>remove(i)}>移除</button></li>;
      })}</ol><button type="button" onClick={()=>onChange([])}>清空选择</button></> : <span>{pickerHints[key]}</span>}
      <details onToggle={e=>{if (e.currentTarget.open) onOpen(); else setFilter('');}}>
        <summary>选择{desc}</summary>
        {rows && <label>筛选候选 <input value={filter} onChange={e=>setFilter(e.target.value)}/></label>}
        {controls}
      </details>
    </> : controls}
  </fieldset>;
}
const bookModes: [string,string][] = [['','关闭'],['1','点亮'],['2','全三星'],['3','第一章三星'],['4','第二章三星'],['5','第三章三星'],['6','第四章三星'],['7','直接放养背包图鉴动物']];
const selectValues: Record<string, [number|string,string][]> = {
  aq_book_house:bookModes, aq_book_shed:bookModes,
  aq_animals:[[0,'按背包顺序'],[1,'库存从大到小'],[3,'库存从小到大'],[4,'等级从大到小'],[5,'等级从小到大'],[2,'指定动物（不足自动购买）']],
  aq_canned_id:[[0,'自动选择'],[1,'普通'],[2,'高速'],[3,'极速'],[4,'迷你'],[30,'迷你有机'],[31,'普通有机'],[32,'高速有机'],[33,'极速有机'],[36,'工坊有机']],
};
async function json(url: string, method = 'GET', body?: unknown) {
  const res = await fetch(url, {method, headers: {'Content-Type':'application/json'}, body: JSON.stringify(body)});
  if (!res.ok) throw Error('请求失败 ' + res.status);
  return res.json();
}

function remainingTime(group: string, value: unknown) {
  const seconds = Number(value);
  if (group === 'aqua' ? seconds < 0 : !(seconds > 0)) return '—';
  const whole = Math.floor(seconds || 0);
  return [Math.floor(whole / 3600), Math.floor(whole % 3600 / 60), whole % 60]
    .map(part => String(part).padStart(2,'0')).join(':');
}

function syncTime(date: Date) {
  const parts = [date.getMonth()+1,date.getDate(),date.getHours(),date.getMinutes(),date.getSeconds()]
    .map(n => String(n).padStart(2,'0'));
  return parts[0]+'-'+parts[1]+' '+parts.slice(2).join(':');
}

function moduleStatus(state?: State) {
  return state?.running ? '执行中' : state?.ok === true ? '成功' : state?.ok === false ? '失败' : '未执行';
}

export function PasturePanel({id}: {id: number}) {
  const base = '/api/accounts/' + id;
  const [fields, setFields] = useState<Field[]>([]);
  const [rule, setRule] = useState<Rule>({});
  const [enabled,setEnabled] = useState(false);
  const [online,setOnline] = useState(false);
  const [tab,setTab] = useState('功能状态');
  const activeTab = useRef(tab);
  const [selectedModule,setSelectedModule] = useState('');
  const [group,setGroup] = useState('aqua');
  const [states,setStates] = useState<Record<string,State>>({});
  const [overview,setOverview] = useState<Overview>({hall:{tableData:[]}, bird:{tableData:[]}});
  const [book,setBook] = useState<BookRow[]>([]);
  const [bookSyncTime,setBookSyncTime] = useState<Date | null>(null);
  const [selected,setSelected] = useState<string[]>([]);
  const [count,setCount] = useState(1);
  const quantity = useRef(1);
  const [name,setName] = useState('');
  const [animalId,setAnimalId] = useState('');
  const [message,setMessage] = useState('');
  const [choices,setChoices] = useState<Record<string,PickerRow[]>>({});
  const readingChoices = useRef(new Set<string>());
  const [busy,setBusy] = useState(false);
  const [readingViews,setReadingViews] = useState<string[]>([]);
  const lock = useRef(false);
  const mounted = useRef(true);
  const statusTimers = useRef(new Set<ReturnType<typeof setTimeout>>());
  async function invoke(action: string, args = {}) {
    const res = await json(base + '/pasture/' + action, 'POST', args);
    if (!res.ok) throw Error(res.summary);
    return res.data;
  }
  async function work(fn: () => Promise<void>) {
    if (lock.current) return;
    lock.current = true; setBusy(true); setMessage('');
    try { await fn(); } catch (e) { setMessage(String(e)); }
    finally { lock.current = false; setBusy(false); }
  }
  async function loadChoices(kind:'aqua'|'bird') {
    if (kind==='aqua') {
      if (readingChoices.current.has(kind)) return;
      readingChoices.current.add(kind);
    }
    try {
      const rows:PickerRow[] = await invoke(kind==='aqua'?'getAScientificAnimal':'getOwnedBirdList');
      if (!mounted.current || (kind==='aqua' && !Array.isArray(rows))) return;
      setChoices(previous=>({...previous,...(kind==='bird'?{bd_dispatch_ids:Array.isArray(rows)?rows:[]}:{
        aq_house_research:rows.filter(row=>row.house==='窝' || row.house==='金钻窝'),
        aq_shed_research:rows.filter(row=>row.house==='棚' || row.house==='金钻棚'),
      })}));
    } catch {
      if (mounted.current && kind==='bird') setChoices(previous=>({...previous,bd_dispatch_ids:[]}));
    } finally { readingChoices.current.delete(kind); }
  }
  async function findAnimal() {
    if (!name) { setAnimalId(''); return; }
    try {
      const result = await json('/api/gamedata/pasture/animal-id?name='+encodeURIComponent(name));
      if (mounted.current) setAnimalId(result.found ? String(result.id || '未找到ID') : '未找到该动物');
    } catch { if (mounted.current) setAnimalId('查询出错'); }
  }
  useEffect(()=>{
    if (online && tab==='规则') {
      void loadChoices('aqua').catch(()=>{});
      void loadChoices('bird').catch(()=>{});
    }
  },[online,tab,base]);
  useEffect(() => {
    mounted.current = true;
    let live = true;
    Promise.all([json('/api/shark/domain/ranch'),json(base + '/shark')]).then(([catalog,stored]) => {
      if (!live) return;
      const p = catalog.plugins.find((p: {id:string}) => p.id === pluginId);
      const s = stored.config[pluginId];
      setRule({...p.defaultRule, ...s?.rule}); setEnabled(!!s?.enabled); setOnline(!!s?.enabled);
      setFields(p.modules.flatMap((m: {features:{keys:Field[]}[]}) => m.features.flatMap(f => f.keys)).filter((f:Field) => Object.hasOwn(p.defaultRule,f.key)));
    }).catch(e => { if (live) setMessage(String(e)); });
    return () => {
      live = false; mounted.current = false;
      for (const timer of statusTimers.current) clearTimeout(timer);
      statusTimers.current.clear();
    };
  }, [base]);
  useEffect(() => {
    if (!online) return;
    let live = true, ticks = 0;
    const refresh = async () => {
      try { const data = await invoke('getPastureData'); if (live && data) setStates(data); }
      catch { /* Background status reads retain the last snapshot. */ }
    };
    void refresh();
    const timer = setInterval(() => {
      if (activeTab.current === '功能状态' && ++ticks === 5) {
        ticks = 0;
        void refresh();
      }
    }, 1000);
    return () => {live = false; clearInterval(timer);};
  }, [base, online]);
  async function load(view: string, refresh: boolean) {
    if (view === '功能状态') {
      const data = await invoke('getPastureData');
      if (mounted.current && data) setStates(data);
    }
    if (view === '概览') {
      const data = await invoke('getOverview',{refresh});
      if (!data?.isok) throw Error(data?.direction || '概览同步失败');
      if (mounted.current) setOverview(data);
    }
    if (view === '图鉴') {
      const data = await invoke('getIllustrated');
      if (!Array.isArray(data?.rows)) throw Error('图鉴同步失败');
      if (mounted.current) {
        setBook(data.rows);
        setBookSyncTime(new Date());
        setSelected([]);
      }
    }
  }
  async function refreshView(view: string) {
    setReadingViews(current => [...current, view]);
    setMessage('');
    try {
      await load(view, true);
    } catch (error) {
      if (mounted.current) setMessage(error instanceof Error ? error.message : String(error));
    } finally {
      if (mounted.current) setReadingViews(current => current.filter(item => item !== view));
    }
  }
  async function startModule(key: string) {
    await invoke('runPastureModule',{module:key});
    if (!mounted.current) return;
    setSelectedModule(key);
    setMessage('已开始执行，稍后自动刷新状态');
    for (const ms of [3000,8000]) {
      const timer = setTimeout(() => {
        statusTimers.current.delete(timer);
        void load('功能状态',false).catch(() => {});
      },ms);
      statusTimers.current.add(timer);
    }
  }
  async function save() {
    const values: Rule = {enable: enabled};
    for (const {key} of fields) if (key !== 'enable') values[key] = rule[key];
    await json(base + '/shark/' + pluginId, 'PUT', {enabled,rule:values});
    setRule(values); setOnline(enabled); setMessage('规则已保存');
  }
  async function exchange(ids: string[], single?: BookRow) {
    let submitted = 0;
    for (const compoundId of ids) {
      if (!mounted.current) return;
      let reply;
      try {
        const response = await json(base+'/pasture/exchangeIllustrated','POST',{compoundId,number:single ? 1 : quantity.current});
        reply = response.data;
      } catch {
        setMessage('插件未运行，请先开启总开关');
        return;
      }
      if (!reply) { setMessage('插件未运行，请先开启总开关'); return; }
      if (reply.ok) submitted++;
      else if (single) { setMessage(reply.msg || '兑换任务提交失败'); return; }
    }
    if (!submitted) setMessage('兑换任务提交失败');
    else if (single) setMessage('已提交兑换 ' + single.animal_name + '，结果见「功能状态」页养殖日志');
    else setMessage('已提交' + submitted + '项兑换任务，结果见「功能状态」页养殖日志');
  }
  function update(key: string, value: Rule[string]) { setRule(s=>({...s,[key]:value})); }
  const prefix = groups.find(g=>g[0] === group)![1];
  const totals = {成功:0,失败:0,执行中:0,未执行:0};
  for (const [key] of groups) {
    const state = states[key];
    totals[moduleStatus(state)]++;
  }
  return <section style={{overflow:'auto',padding:12}}>
    <h3>牧场功能 · 番茄</h3>
    <nav>{['功能状态','概览','图鉴','规则'].map(t=><button key={t} className="mac-btn" disabled={busy || t===tab} onClick={()=>{
      activeTab.current = t; setTab(t);
    }}>{t}</button>)}</nav>
    {message && <p role="status">{message}</p>}
    {tab !== '规则' && <button className="mac-btn" disabled={!online || readingViews.includes(tab)}
      onClick={()=>void refreshView(tab)}>刷新</button>}
    {!online && tab !== '规则' && <p>请在规则页启用插件并保存。</p>}
    {tab === '功能状态' && <p>{Object.entries(totals).map(([label,n])=>label+' '+n).join(' · ')}</p>}
    {tab === '功能状态' && <>
      <table><thead><tr>{['功能','状态','上次执行','内容信息','操作'].map(label=><th key={label}>{label}</th>)}</tr></thead>
      <tbody>{groups.map(([key,,title])=>{
        const s = states[key];
        return <tr key={key} onClick={()=>setSelectedModule(key)}>
          <td><button aria-pressed={selectedModule===key} onClick={()=>setSelectedModule(key)}>{title}</button></td>
          <td>{moduleStatus(s)}</td><td>{s?.lastTime ? syncTime(new Date(s.lastTime*1000)) : '-'}</td>
          <td>{s?.summary || '尚未执行'} {s?.direction}</td>
          <td><button className="mac-btn" disabled={!online || busy || s?.running}
            onClick={e=>{e.stopPropagation(); void work(()=>startModule(key));}}>{s?.running ? '执行中' : '立即执行'}</button></td>
        </tr>;
      })}</tbody></table>
      {states[selectedModule]?.logs?.length ? <section>
        <h4>{groups.find(([key])=>key===selectedModule)?.[2]} · 运行日志（最近{states[selectedModule].logs.length}条）</h4>
        {states[selectedModule].logs.map((line,i)=><div key={i}>{line}</div>)}
      </section> : <p>{!Object.keys(states).length ? '暂无状态数据：插件未运行，或各模块开关未开启' :
        selectedModule ? '所选模块暂无运行日志' : '点击表格行可查看该模块的运行日志'}</p>}
    </>}
    {tab === '概览' && (overview.syncTime ? <p>同步于 {syncTime(new Date(overview.syncTime*1000))}</p>
      : <p>暂无数据，点「刷新」同步</p>)}
    {tab === '概览' && overviewGroups.filter(([key])=>key==='aqua' || key==='show' ? overview[key]?.info : overview[key]).map(([key,,title])=><section key={key}><h4>{title}
      {key==='aqua' && '（'+String(overview.aqua?.info?.nick || '—')+'）'}
      {key==='bird' && overview.bird?.tree && '（lv'+String(overview.bird.tree.lv ?? '')+' · 精力'+String(overview.bird.tree.power ?? '')+' · '+String(overview.bird.tree.birdCount ?? '')+'只鸟）'}</h4>
      {key==='aqua' && <>
        {['money','coupon','goldDiamond','animalFood','houseLv','shedLv'].map(k=><span key={k}>{labels[k]} {String(overview.aqua?.info?.[k] ?? '—')}　</span>)}
        {!!overview.aqua?.info?.goldHouse && <span>金位 窝{String(overview.aqua.info.goldHouse)} · 棚{String(overview.aqua.info.goldShed ?? '')}</span>}
      </>}
      {key==='show' && <p>免费体力 {String(overview.show?.info?.freeTili ?? '—')} · 道具体力 {String(overview.show?.info?.vt2279 ?? '—')} ·
        上阵 {String(overview.show?.info?.spriteCount ?? '—')}/{String(overview.show?.info?.cellNum ?? '—')} · 免费PK {String(overview.show?.info?.freepkNum ?? '—')}</p>}
      <table><thead><tr>{columns[key].map(k=><th key={k}>{labels[k]}</th>)}</tr></thead>
      <tbody>{overview[key]?.tableData?.map((r,i)=><tr key={i}>{columns[key].map(k=><td key={k}>{k==='time' ? remainingTime(key,r[k]) : String(r[k] ?? '')}</td>)}</tr>)}</tbody></table></section>)}
    {tab === '图鉴' && <><p>{bookSyncTime ? `共 ${book.length} 项 · 同步于 ${syncTime(bookSyncTime)}` : '尚未同步'}</p>
      <label>每项数量 <input type="number" min={1} max={10} value={count} onChange={e=>{
        quantity.current = Number(e.target.value); setCount(quantity.current);
      }}/></label>
      <button className="mac-btn" disabled={busy || !selected.length || count<1 || count>10} onClick={()=>void work(()=>exchange(selected))}>兑换选中 ×{count}</button>
      <button className="mac-btn" disabled={!online || busy} onClick={()=>void work(async()=>{
        await invoke('instantMature'); setMessage('秒熟任务已开始，结果见养殖日志');
      })}>秒熟全部</button>
      <span>已选 {selected.length} 项</span>
      <table><thead><tr><th><input type="checkbox" aria-label="全选图鉴" disabled={!book.length}
        checked={book.length>0 && book.every(row=>selected.includes(row.compoundId))}
        ref={input=>{if (input) input.indeterminate = selected.length>0 && book.some(row=>!selected.includes(row.compoundId));}}
        onChange={e=>setSelected(e.target.checked ? [...new Set([...selected,...book.map(row=>row.compoundId)])] : [])}/></th>
        {['图鉴','动物','点亮/满星','收获','在养','背包','兑换'].map(k=><th key={k}>{k}</th>)}</tr></thead>
      <tbody>{book.map(r=><tr key={r.compoundId}><td><input type="checkbox" checked={selected.includes(r.compoundId)} aria-label={r.animal_name}
        onChange={e=>setSelected(s=>e.target.checked?[...s,r.compoundId]:s.filter(id=>id!==r.compoundId))}/></td><td>{r.keyName}</td><td>{r.animal_name}</td>
        <td>{r.isMaxLv?'满星':r.islightUp?'已点亮':'未点亮'}</td><td>{r.harvest}</td><td>{r.release}</td><td>{r.backpack}</td><td><button disabled={busy || !online} onClick={()=>void work(()=>exchange([r.compoundId],r))}>兑1只</button></td></tr>)}</tbody></table></>}
    {tab === '规则' && <><p><label><input type="checkbox" checked={enabled} onChange={e=>setEnabled(e.target.checked)}/>插件总开关</label>
      <button className="mac-btn" disabled={busy || !fields.length} onClick={()=>void work(save)}>保存规则</button></p>
      <label>模块 <select aria-label="模块" value={group} onChange={e=>setGroup(e.target.value)}>{groups.map(([k,,t])=><option key={k} value={k}>{t}</option>)}</select></label>
      {fields.filter(f=>(f.key==='enable_'+group || f.key.startsWith(prefix)) && visibleField(f.key,rule)).map(field=>{
        const {key,def,desc} = field;
        if (key==='hf_food_buy') return <fieldset key={key} data-rule={key}><legend>{desc}</legend>
          {['不买','金币','点券'].map((label,i)=><label key={i}><input type="radio" name={key} checked={rule[key]===String(i)}
            onChange={()=>update(key,String(i))}/>{label} </label>)}
        </fieldset>;
        if (typeof def==='number' && !selectValues[key]) {
          const [min,max] = bounds[key];
          return <div key={key} data-rule={key}><NumericRule raw={rule[key]} label={desc} min={min} max={max}
            increment={steps[key]} onChange={value=>update(key,value)}/></div>;
        }
        if (Array.isArray(def)) {
          const dynamic = ['bd_dispatch_ids','aq_house_research','aq_shed_research'].includes(key);
          return <RuleList key={key} field={field} value={rule[key]} rows={dynamic ? choices[key] ?? [] : undefined}
            onChange={v=>update(key,v)} onOpen={()=>{if (dynamic && online) void loadChoices(key==='bd_dispatch_ids'?'bird':'aqua');}}/>;
        }
        return <p key={key} data-rule={key}><label>{desc}　{typeof def==='boolean'
        ? <input type="checkbox" checked={rule[key]===true} onChange={e=>update(key,e.target.checked)}/>
        : selectValues[key] ? <select value={String(rule[key])} onChange={e=>update(key,typeof def==='number' ? Number(e.target.value) : e.target.value)}>{selectValues[key].map(([v,label])=><option key={v} value={v}>{label}</option>)}</select>
        : <input type="text" value={String(rule[key] ?? '')}
          onChange={e=>update(key,e.target.value)}/>}</label></p>;
      })}
      {group==='aqua' && <form onSubmit={e=>{e.preventDefault(); void findAnimal();}}>
        <label>动物名称 <input value={name} placeholder="输入动物名称" onChange={e=>setName(e.target.value)}/></label>
        <button type="submit">查询</button> {animalId && <output>ID: {animalId}</output>}
      </form>}
    </>}
  </section>;
}
