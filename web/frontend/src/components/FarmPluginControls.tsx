import { useEffect, useRef, useState } from 'react';
import { choices, bounds } from '../data/farmPluginFields';
import { api } from '../api';
import { NumericRule } from './NumericRule';

const groups: Record<string, [string, string]> = {
  exchange:['兑换','enable_exchange'], xiaoxian:['小仙','enable_xiaoxian'], bee:['蜂巢','enable_bee'],
  fish:['鱼塘','enable_fish'], qt:['潜艇','enable_qt'], wish:['许愿树','enable_wish'],
  square:['加工坊','enable_sm'], transport:['运输机','enable_transport'], xiaowu:['订单小屋','enable_xiaowu'],
  xiaotan:['路边小摊','enable_xiaotan'], sfm:['种子精华','enable_sfm'], pkg:['包裹管理','pkg_auto_open'], stat:['商店统计','enable_stat'],
};
const stores:Record<string,string> = {charm:'魅力之星',surprise:'惊喜商城',family:'家族贡献',fish:'捕鱼补偿',
  mbfamily:'手农家族',seed:'种子精华',pasture:'牧场九宫格',pfamtask:'牧场家族任务',wishstar:'许愿星'};
type PoolRow = {name:string;value:number|string;min:number|string;max:number|string;seen:number;first:string;last:string};
interface Snapshot {
  alerts:string[];
  states:Record<string,{running:boolean;ok:boolean|null;lastTime:number;summary:string;direction:string;logs:string[]}>;
  pkg:{items:{id:number;name:string;num:number}[];lastQuery:string;lastOpen:string;lastResult:string;totalOpened:number;logs:string[]};
  stat:{lastUpdate:string;syncCount:number;running:boolean;stores:Record<string,{ok:boolean;queried:boolean;count:number;note:string}>};
  pool:{pools:Record<string,PoolRow[]>;total:number;syncCount:number;lastUpdate:string};
}
const headings = ['模块','物品','价格/进度','最低','最高','出现次数','首次记录','最近记录'];
const columns = (row:PoolRow) => [row.name,row.value,row.min,row.max,row.seen,row.first,row.last];
function download(pool:Snapshot['pool'], selection:string, all:boolean) {
  const rows:(string|number)[][] = [headings];
  const seen = new Set<string>();
  for (const [key,label] of Object.entries(stores)) {
    if (!all && selection !== key) continue;
    for (const row of pool.pools[key] ?? []) {
      if (seen.has(row.name)) continue;
      seen.add(row.name);
      rows.push([label,...columns(row)]);
    }
  }
  if (!seen.size) return '暂无统计数据可导出';
  const csv = rows.map(row=>row.map(value=>{
    let text = String(value ?? '');
    if (typeof value === 'string' && /^[=+@\-\t\r]/.test(text)) text = "'"+text;
    return /[",\r\n]/.test(text) ? '"'+text.replaceAll('"','""')+'"' : text;
  }).join(',')).join('\r\n');
  const link = document.createElement('a');
  link.href = URL.createObjectURL(new Blob(['\ufeff'+csv],{type:'text/csv;charset=utf-8'}));
  const now=new Date();
  const stamp=[now.getMonth()+1,now.getDate(),now.getHours(),now.getMinutes(),now.getSeconds()].map(n=>String(n).padStart(2,'0')).join('');
  link.download = '商店统计_'+(all?'全部':stores[selection])+'_'+stamp+'.csv';
  try { link.click(); }
  finally { setTimeout(()=>URL.revokeObjectURL(link.href),1000); }
  return '已导出 CSV（'+seen.size+' 条，已去重），双击用 Excel 打开';
}
type Settings = Awaited<ReturnType<typeof api.farmPlugin>>;
const statusModules=['transport','sfm','bee','xiaotan','square','wish','xiaowu','exchange','fish','xiaoxian','qt'];
const checkboxGroups=new Set(['pkg_ids','wish_list','xiaowu_orders','buyu_buy','bagfish_first','xyfish_pair',
  'mussel_hungry','gongFdelect','xiaoxian_addfris','shopItemIds']);
const clearableText:Record<string,string>={
  sfm_seed_select:'名称或ID(多个用,分隔)',tsm_buy_friend:'仅从指定QQ号购买(逗号分隔)',sm_friend:'指定好友QQ号(逗号分隔)',
};
function statusText(state:Snapshot['states'][string] | undefined,pending:boolean) {
  if(pending || state?.running) return '执行中';
  return state?.ok===true?'成功':state?.ok===false?'失败':'未执行';
}
function lastRunTime(seconds?:number) {
  if(!seconds) return '-';
  const date=new Date(seconds*1000);
  const [month,day,hour,minute,second]=[date.getMonth()+1,date.getDate(),date.getHours(),date.getMinutes(),date.getSeconds()]
    .map(n=>String(n).padStart(2,'0'));
  return month+'-'+day+' '+hour+':'+minute+':'+second;
}
export function FarmPluginControls({id,loggedIn}:{id:number;loggedIn:boolean}) {
  const [settings,setSettings] = useState<Settings>();
  const [draft,setDraft] = useState<Record<string,string>>({});
  const [enabled,setEnabled] = useState(false);
  const [group,setGroup] = useState('exchange');
  const [panel,setPanel] = useState<'status'|'pkg'|'stat'>('status');
  const [logModule,setLogModule] = useState('transport');
  const [store,setStore] = useState('charm');
  const [snapshot,setSnapshot] = useState<Snapshot>();
  const [notice,setNotice] = useState('');
  const [busy,setBusy] = useState(false);
  const [running,setRunning] = useState<string[]>([]);
  const [open,setOpen] = useState(false);
  const statusVisible = panel==='status';
  const viewingStatus = useRef(statusVisible);
  const refreshTimers = useRef(new Set<number>());
  const mounted = useRef(false);
  useEffect(()=>{
    mounted.current=true;
    return ()=>{
      mounted.current=false;
      for(const timer of refreshTimers.current) window.clearTimeout(timer);
      refreshTimers.current.clear();
    };
  },[]);
  async function readStates() {
    const data=await api.farmPluginAction<Snapshot>(id,'status');
    if(mounted.current) setSnapshot(previous=>previous ? {...previous,states:data.states} : data);
  }
  useEffect(()=>{
    const entered=statusVisible && !viewingStatus.current;
    viewingStatus.current=statusVisible;
    if(entered && open && loggedIn) void readStates().catch(()=>{});
  },[statusVisible,open,loggedIn,id]);
  useEffect(()=>{
    let current=true;
    api.farmPlugin(id).then(data=>{if(current){setSettings(data);setEnabled(data.enabled);}}).catch(e=>{if(current)setNotice(String(e));});
    return ()=>{current=false;};
  },[id]);
  useEffect(()=>{
    if(!open || !loggedIn) return;
    let current=true,timer:number|undefined,ticks=0;
    async function initialize(){
      try{const data=await api.farmPluginAction<Snapshot>(id,'status');if(current)setSnapshot(data);}
      catch{ /* Background reads keep the previous snapshot. */ }
      if(current)timer=window.setInterval(()=>{
        if(viewingStatus.current && ++ticks===5){
          ticks=0;
          void api.farmPluginAction<Snapshot>(id,'status').then(data=>{
            if(current)setSnapshot(previous=>previous ? {...previous,states:data.states} : data);
          }).catch(()=>{});
        }
      },1000);
    }
    void initialize();return ()=>{current=false;window.clearInterval(timer);};
  },[id,open,loggedIn]);
  async function perform(fn:()=>Promise<string|void>) {
    setBusy(true);
    try{setNotice((await fn()) || '已完成');}
    catch(e){setNotice(String(e));}finally{setBusy(false);}
  }
  function action(name:string,key?:string){void perform(async()=>{
    if(name==='status'){
      const data=await api.farmPluginAction<Snapshot>(id,'status');
      setSnapshot(previous=>{
        if(!previous)return data;
        if(panel==='pkg')return {...previous,pkg:data.pkg};
        if(panel==='stat')return {...previous,stat:data.stat,pool:data.pool,alerts:data.alerts};
        return {...previous,states:data.states};
      });
      return;
    }
    try {
      const reply = await api.farmPluginAction<{ok?:boolean;summary?:string;message?:string;msg?:string}>(id,name,key);
      if(name==='clearPool' && reply.ok){
        setSnapshot(previous=>previous && {...previous,pool:{...previous.pool,pools:{},total:0}});
        return '统计已清空';
      }
      return reply.msg || reply.summary || reply.message;
    } finally {
      if(name==='sync' && mounted.current) for(const ms of [5000,15000,30000]){
        const timer=window.setTimeout(()=>{
          refreshTimers.current.delete(timer);
          void api.farmPluginAction<Snapshot>(id,'status').then(data=>{
            if(mounted.current)setSnapshot(previous=>previous ? {...previous,stat:data.stat,alerts:data.alerts} : data);
          }).catch(()=>{});
        },ms);
        refreshTimers.current.add(timer);
      }
    }
  });}
  async function runModule(key:string) {
    setRunning(previous=>[...previous,key]);
    try {
      const result=await api.farmPluginAction<{started?:boolean;summary?:string;msg?:string}>(id,'run',key,true);
      if(!mounted.current)return;
      if(result.started) {
        setLogModule(key);
        setNotice('已开始执行，稍后自动刷新状态');
        for(const ms of [3000,8000]){
          const timer=window.setTimeout(()=>{
            refreshTimers.current.delete(timer);
            void readStates().catch(()=>{});
          },ms);
          refreshTimers.current.add(timer);
        }
      } else {
        await readStates();
        setNotice(result.msg || result.summary || '已完成');
      }
    } catch(e) {setNotice(String(e));}
    finally {setRunning(previous=>previous.filter(k=>k!==key));}
  }
  function field(key:string,text:string){setDraft(prev=>({...prev,[key]:text}));}
  function value(key:string){const v=settings?.rule[key];return draft[key] ?? (typeof v==='object'?JSON.stringify(v):String(v));}
  const formulas:unknown=draft.sm_formula===undefined?settings?.rule.sm_formula:JSON.parse(draft.sm_formula);
  const keys:string[]=[];
  let section='';
  for(const k of Object.keys(settings?.defaults ?? {})){
    section=Object.entries(groups).find(([,g])=>g[1]===k)?.[0] ?? section;
    if(k==='stat_error_alert') continue; // Manifest-only setting in 0.0.1.
    if(k==='sm_formula_quantity' && !(Array.isArray(formulas) && formulas.includes(999993))) continue;
    if(section===group)keys.push(k);
  }
  const [catalogs,setCatalogs]=useState<Partial<Record<'crops'|'formulas',[number,string][]>>>({});
  const [cropSearch,setCropSearch]=useState<Record<string,string>>({});
  useEffect(()=>{
    if(!open || !loggedIn)return;
    let current=true;
    setCatalogs({});
    async function read(kind:'crops'|'formulas'){
      try{
        const rows=await api.farmPluginAction<{id:number;name:string;unlock_level?:number}[]>(id,kind);
        if(!current)return;
        const options:[number,string][]=Array.isArray(rows)?rows.map(r=>[
          r.id,r.id+'-'+r.name+(kind==='formulas'?'(lv'+r.unlock_level+')':''),
        ]):[];
        setCatalogs(previous=>({...previous,[kind]:options}));
      }catch{ /* The original rule page keeps this catalog unchanged on failure. */ }
    }
    void read('crops');
    void read('formulas');
    return ()=>{current=false;};
  },[id,open,loggedIn]);
  function select(k:string,selected:unknown,update:(v:unknown)=>void) {
    const multiple=Array.isArray(selected);
    const items=[...(choices[k] ?? [])];
    if(k==='fishFood') items.unshift([0,'不使用']);
    if(k==='sm_formula')items.push(...(catalogs.formulas ?? []));
    if(k==='tsm_buy_crop' || k==='tsm_up_crop')items.push(...(catalogs.crops ?? []));
    if(!multiple){
      const exact=items.find(([v])=>v===selected);
      return <select aria-label={k} value={exact ? String(exact[0]) : '__saved__'} onChange={e=>{
        const item=items.find(([v])=>String(v)===e.target.value);
        if(item)update(item[0]);
      }}>
        {!exact && <option value="__saved__" disabled>{selected==null?'':String(selected)}</option>}
        {items.map(([v,label])=><option key={v} value={v}>{label}</option>)}
      </select>;
    }
    const values:unknown[]=selected;
    const searchable=k==='tsm_up_crop' || k==='tsm_buy_crop';
    const filter=(cropSearch[k] || '').trim().toLowerCase();
    const visible=items.filter(([id,label])=>!filter || String(id).includes(filter) || label.toLowerCase().includes(filter));
    const remove=(index:number)=>update(values.filter((_,i)=>i!==index));
    const picked=values.map((v,i)=>{
      const label=items.find(([id])=>id===v)?.[1] ?? String(v);
      return <li key={i}>{label} <button type="button" aria-label={'移除 '+label} onClick={()=>remove(i)}>移除</button></li>;
    });
    return <fieldset><legend>{settings?.labels[k] ?? k}</legend>
      {k==='shop_exchange' && values.length>1
        ? <><ol>{picked[0]}</ol><details><summary>另有 {values.length-1} 项</summary><ol start={2}>{picked.slice(1)}</ol></details></>
        : !!values.length && <ol>{picked}</ol>}
      {searchable && <input type="search" aria-label={k==='tsm_up_crop'?'筛选上架果实':'筛选购买果实'}
      placeholder="按果实名或 ID 筛选" value={cropSearch[k] || ''} onChange={e=>setCropSearch({...cropSearch,[k]:e.target.value})}/>}
      <details><summary>选择{settings?.labels[k] ?? k}</summary>
        {visible.map(([id,label])=><label key={id}><input type="checkbox" checked={values.includes(id)}
          onChange={e=>e.target.checked ? update([...values,id]) : remove(values.indexOf(id))}/>{label} </label>)}
      </details></fieldset>;
  }
  function control(k:string){
    const def=settings!.defaults[k];
    if(typeof def==='boolean')return <input type="checkbox" aria-label={k} checked={value(k)==='true'} onChange={e=>field(k,String(e.target.checked))}/>;
    let parsed:unknown=settings!.rule[k];
    if(draft[k]!==undefined)try{parsed=JSON.parse(draft[k]);}catch{parsed=def;}
    if(choices[k])return select(k,parsed,v=>field(k,JSON.stringify(v)));
    if(k==='submarines' && Array.isArray(parsed)){
      return parsed.map((item,i)=><fieldset key={i}><legend>派遣配置 {i+1}</legend>{['index','areaid'].map(prop=><label key={prop}>
        {prop==='index'?'潜艇':'前往海域'} {select('sub.'+prop,item?.[prop],
          v=>field(k,JSON.stringify(parsed.map((row,j)=>j===i?{...row,[prop]:v}:row))))}</label>)}</fieldset>);
    }
    if(k==='upgradeSubmarine'){
      const obj=(parsed ?? {}) as Record<string,unknown>;
      const change=(prop:string,v:unknown)=>field(k,JSON.stringify({...obj,[prop]:v}));
      return <fieldset><legend>{settings!.labels[k] ?? '潜艇升级'}</legend>
        <label>升级潜艇 {select(k+'.index',obj.index,v=>change('index',v))}</label>
        {obj.index!=null && obj.index!=='' && <button type="button" onClick={()=>change('index',undefined)}>清空升级潜艇</button>}
        <NumericRule raw={obj.targetLevel ?? null} label="目标等级" min={0} max={100} onChange={v=>change('targetLevel',v)}/>
        <fieldset><legend>升级属性</legend>{choices[k+'.type'].map(([id,name])=><label key={id}>
          <input type="radio" name={k+'.type'} checked={obj.type===id} onChange={()=>change('type',id)}/>{name}
        </label>)}</fieldset>
      </fieldset>;
    }
    if(k in clearableText)return <><input aria-label={k} type="text" placeholder={clearableText[k]} value={value(k)}
      onChange={e=>field(k,e.target.value)}/>{value(k)!=='' && <button type="button" aria-label={'清空'+(settings!.labels[k] ?? k)}
        onClick={()=>field(k,'')}>清空</button>}</>;
    const range=bounds[k] ?? (k.startsWith('stat_')?{min:0,max:23}:{});
    return <input aria-label={k} type={typeof def==='number'?'number':'text'} {...range} value={value(k)} onChange={e=>field(k,e.target.value)}/>;
  }
  const selectedLogs=snapshot?.states[logModule]?.logs ?? [];
  const [pkgSort,setPkgSort]=useState(0);
  const [poolSort,setPoolSort]=useState(0);
  const nextSort=(order:number)=>order===0?1:order===1?-1:0;
  const packages=[...(snapshot?.pkg.items ?? [])];
  const poolRows=[...(snapshot?.pool.pools[store] ?? [])];
  if(pkgSort) packages.sort((a,b)=>pkgSort*(a.num-b.num));
  if(poolSort) poolRows.sort((a,b)=>poolSort*(a.seen-b.seen));
  const writeDisabled=busy || !loggedIn || !settings?.enabled;
  return <details onToggle={e=>{if(e.target===e.currentTarget)setOpen(e.currentTarget.open);}}><summary>番茄 · 农场功能与规则</summary>
    {settings && <>
      <label><input aria-label="enable" type="checkbox" checked={enabled} onChange={e=>setEnabled(e.target.checked)}/>启用插件</label>
      <select aria-label="功能模块" value={group} onChange={e=>setGroup(e.target.value)}>{Object.entries(groups).map(([k,[label]])=><option key={k} value={k}>{label}</option>)}</select>
      <fieldset><legend>{groups[group][0]}规则</legend>
        {keys.map(k=>{
          const range=bounds[k] ?? (k.startsWith('stat_') && k.includes('_hour') ? {min:0,max:23,step:1} : undefined);
          if(range && typeof settings.defaults[k]==='number')return <div key={k} data-rule={k}><NumericRule
            label={settings.labels[k] ?? k} raw={draft[k]===undefined ? settings.rule[k] : JSON.parse(draft[k])}
            min={range.min ?? 0} max={range.max ?? Infinity} increment={range.step}
            onChange={n=>field(k,JSON.stringify(n))}/></div>;
          if(k==='upgradeSubmarine' || k==='submarines' || (Array.isArray(settings.defaults[k]) && !checkboxGroups.has(k)))return <div key={k}>{control(k)}</div>;
          if(!checkboxGroups.has(k)) return <div key={k}><label>{settings.labels[k] ?? k} {control(k)}</label></div>;
          const stored= draft[k]===undefined ? settings.rule[k] : JSON.parse(draft[k]);
          const selected:unknown[]=Array.isArray(stored)?stored:[];
          return <fieldset key={k} aria-label={k}><legend>{settings.labels[k] ?? k}</legend>
            {choices[k].map(([id,label])=><label key={id}><input type="checkbox" checked={selected.includes(id)}
              onChange={e=>field(k,JSON.stringify(e.target.checked?[...selected,id]:selected.filter(v=>v!==id)))}/>
              {k==='pkg_ids'?label+'('+id+')':label} </label>)}
          </fieldset>;
        })}
        {group==='stat' && snapshot && <>
          <button disabled={writeDisabled || snapshot.stat.running} onClick={()=>action('sync')}>立即同步勾选模块</button>
          <button disabled={busy} onClick={()=>void perform(async()=>{
            const data=await api.farmPluginAction<Snapshot>(id,'status');
            setSnapshot(previous=>previous?{...previous,stat:data.stat}:data);
          })}>刷新统计状态</button>
          <span>累计同步 {snapshot.stat.syncCount} 个时段 · 上次完成 {snapshot.stat.lastUpdate || '尚未同步'}</span>
        </>}
        {group==='qt' && ['新增配置位','删除末位'].map((label,i)=><button key={label} onClick={()=>{try{
          const list=JSON.parse(value('submarines')); if(!Array.isArray(list))throw Error('派遣配置应为数组');
          field('submarines',JSON.stringify(i?list.slice(0,-1):[...list,{index:0,areaid:0}]));
        }catch(e){setNotice(String(e));}}}>{label}</button>)}
        <button disabled={busy} onClick={()=>void perform(async()=>{
          const rule:Record<string,unknown>={enable:enabled};
          for(const [k,text] of Object.entries(draft)){
            const def=settings.defaults[k];
            try{
              const decoded=typeof def==='string'?text:JSON.parse(text);
              if(typeof def==='number' && (bounds[k] || (k.startsWith('stat_') && k.includes('_hour')))){
                if(decoded!==null && (typeof decoded!=='number' || !Number.isFinite(decoded)))throw Error();
                rule[k]=decoded;
                continue;
              }
              if(typeof decoded!==typeof def || decoded===null || Array.isArray(decoded)!==Array.isArray(def))throw Error();
              const range=bounds[k] ?? (k.startsWith('stat_')?{min:0,max:23}:{});
              if(typeof decoded==='number' && (!Number.isSafeInteger(decoded) || decoded<(range.min??-Infinity) || decoded>(range.max??Infinity)))throw Error();
              rule[k]=decoded;
            }catch{throw Error('规则格式有误：'+k);}
          }
          const {state}=await api.saveSharkRule(id,settings.pluginId,{enabled,rule});
          setSettings({...settings,...state});setDraft({});return '已保存';
        })}>保存规则</button>
      </fieldset>
      <nav aria-label="农场功能面板">{(['status','pkg','stat'] as const).map((key,i)=>
        <button key={key} aria-pressed={panel===key} onClick={()=>setPanel(key)}>{['功能状态','包裹管理','商店统计'][i]}</button>)}</nav>
      {panel==='status' && <button disabled={busy || !loggedIn} onClick={()=>action('status')}>刷新状态</button>}
      {panel==='status' && snapshot && <section aria-label="功能状态总览">
        <p>{['成功','失败','执行中','未执行'].map(label=>label+' '+statusModules
          .filter(key=>statusText(snapshot.states[key],running.includes(key))===label).length).join(' · ')}</p>
        <table><thead><tr><th>功能</th><th>状态</th><th>上次执行</th><th>最近结果</th><th>操作</th></tr></thead>
          <tbody>{statusModules.map(key=>{
            const st=snapshot.states[key], pending=running.includes(key);
            return <tr key={key} onClick={()=>setLogModule(key)}>
              <td><button aria-pressed={logModule===key} onClick={()=>setLogModule(key)}>{groups[key][0]}</button></td>
              <td>{statusText(st,pending)}</td><td>{lastRunTime(st?.lastTime)}</td>
              <td>{st?.summary || '尚未执行'} {st?.direction}</td>
              <td><button disabled={writeDisabled || st?.running || pending} onClick={e=>{
                e.stopPropagation(); void runModule(key);
              }}>{st?.running || pending?'执行中':'立即执行'}</button></td></tr>;
          })}</tbody></table>
        {selectedLogs.length ? <><h4>{groups[logModule][0]} · 运行日志（最近{selectedLogs.length}条）</h4><pre>{selectedLogs.join('\n')}</pre></>
          : <p>{Object.keys(snapshot.states).length?'所选功能暂无运行日志':'暂无状态数据：插件未运行，或各功能开关未开启、尚未到执行时间'}</p>}
      </section>}
      {panel==='pkg' && snapshot && <><p>累计开启 {snapshot.pkg.totalOpened} · 上次查询 {snapshot.pkg.lastQuery} · 上次打开 {snapshot.pkg.lastOpen}</p>
        <button disabled={busy} onClick={()=>action('status')}>刷新</button>
        {snapshot.pkg.lastResult && <p>最近结果：{snapshot.pkg.lastResult}</p>}
        {packages.length ? <table><thead><tr><th>ID</th><th>包裹</th><th aria-sort={pkgSort>0?'ascending':pkgSort<0?'descending':'none'}><button onClick={()=>setPkgSort(nextSort)}>数量</button></th><th>已勾选自动开启</th></tr></thead>
          <tbody>{packages.map(item=><tr key={item.id}><td>{item.id}</td><td>{item.name}</td><td>{item.num}</td><td>{Array.isArray(settings.rule.pkg_ids) && settings.rule.pkg_ids.includes(item.id)?'是':'否'}</td></tr>)}</tbody></table>
          : <p>暂无包裹数据，点「刷新」查询（自动开启请到规则页配置）</p>}
        {!!snapshot.pkg.logs.length && <><h4>运行日志</h4><pre>{snapshot.pkg.logs.join('\n')}</pre></>}</>}
      {panel==='stat' && snapshot && <><select value={store} onChange={e=>setStore(e.target.value)}>{Object.entries(stores).map(([k,label])=><option key={k} value={k}>{label}</option>)}</select>
        <button disabled={busy} onClick={()=>action('status')}>刷新</button>
        {[false,true].map(all=><button key={String(all)} onClick={()=>{
          try { setNotice(download(snapshot.pool,store,all)); }
          catch(e) { setNotice('导出失败['+(e instanceof Error ? e.message : String(e))+']'); }
        }}>{all?'导出全部CSV':'导出当前模块CSV'}</button>)}
        <button disabled={writeDisabled} onClick={()=>action('clearPool')}>清空统计</button>
        <p role="alert" style={{color:"var(--red-text, #a22)"}}>{snapshot.alerts?.filter(s=>s.includes("商店统计")).at(-1)}</p>
        <p>{snapshot.pool.syncCount ? '累计同步 '+snapshot.pool.syncCount+' 个时段 · 上次 '+(snapshot.pool.lastUpdate || '-') : '尚未同步'} {snapshot.stat.stores[store]?.note}</p>
        <table><thead><tr><th>#</th>{headings.slice(1).map(h=>h==='出现次数'?<th key={h} aria-sort={poolSort>0?'ascending':poolSort<0?'descending':'none'}><button onClick={()=>setPoolSort(nextSort)}>{h}</button></th>:<th key={h}>{h}</th>)}</tr></thead>
          <tbody>{poolRows.map((row,index)=><tr key={row.name}><td>{index+1}</td>{columns(row).map((cell,i)=><td key={i}>{i>=1 && i<=3 && cell===''?'-':cell}</td>)}</tr>)}</tbody></table>
        {!poolRows.length && <p>暂无统计数据，等待自动同步或到规则页点「立即同步」</p>}</>}
    </>}
    {notice && <p role="status">{notice}</p>}
  </details>;
}
