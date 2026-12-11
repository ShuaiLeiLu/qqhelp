import { useEffect, useRef, useState } from 'react';
import { NumericRule } from './NumericRule';
import { landPlantVersions } from '../data/landPlantVersions';
import { api, type PlantPanelRow, type SharkRuleState } from '../api';

const plugin = '农场土地种植_戒_1_6_3';
const schemes = [['back_ids','背包内除节气、高级、时光种子外种子'],['jgf_ids','加工坊'],['sjms_ids','美食节'],['ysj_ids','运输机'],
  ['ysj_jgf_ids','运输机&&加工坊'],['jieqi','节气'],['xiaotan','路边小摊'],['xiaowu_ids','订单小屋当前等级作物'],
  ...[1,3,4,5,6].map(n => ['xiaowu'+n+'_ids','订单小屋'+n+'级作物'])];
const fertilizer = [[1,'普通'],[2,'高速'],[3,'极速'],[7,'飞速'],[30,'普通有机'],[31,'高速有机'],
  [32,'极速有机'],[33,'飞速有机'],[36,'高速点券'],[37,'极速点券'],[38,'飞速点券']] as const;
const upgrades: [string,string][] = [['cgi_farm_reclaimpay','开土地'],['cgi_farm_upgrade','红土地'],['cgi_farm_upgrade_black','黑土地'],
  ['cgi_farm_upgrade_gold_land','金土地'],['cgi_farm_upgrade_zi','紫晶土地'],['cgi_farm_upgrade_lan','蓝晶土地'],['cgi_farm_upgrade_newblack','黑晶土地']];
const weekdays = ['一','二','三','四','五','六','天'].map((v,i) => [(i+1)%7,'周'+v] as const);
function clock(seconds: number) {
  const s = Number.isFinite(seconds) ? Math.max(0, Math.floor(seconds)) : 0;
  return [Math.floor(s/3600), Math.floor(s%3600/60), s%60].map(x => String(x).padStart(2,'0')).join(':');
}

function SwitchRule({raw, label, onChange}: {raw:unknown; label:string; onChange:(value:boolean)=>void}) {
  const modelValue = raw === '' || raw === 'model-value' ? true : raw;
  // ElSwitch resets a mounted legacy value outside its boolean options. Missing keys use the prop default.
  useEffect(() => {
    if (modelValue !== undefined && typeof modelValue !== 'boolean') onChange(false);
  }, [modelValue,onChange]);
  return <label><input type="checkbox" checked={modelValue === true}
    onChange={event => onChange(event.target.checked)} />{label}</label>;
}

function Contents({ id }: { id: number }) {
  const [state, setState] = useState<SharkRuleState>();
  const [rows, setRows] = useState<PlantPanelRow[]>([]);
  const [ticks, setTicks] = useState(0);
  const [message, setMessage] = useState(''), [busy, setBusy] = useState(false);
  const [saving,setSaving] = useState(false);
  const [ruleMessage,setRuleMessage] = useState('');
  const [reading,setReading] = useState(false);
  const [readNotice,setReadNotice] = useState('');
  const readNoticeTimer = useRef<ReturnType<typeof setTimeout>>();
  const active = useRef(false);
  const [query,setQuery] = useState('');
  const [matches,setMatches] = useState<string | Awaited<ReturnType<typeof api.landPluginCrops>>['items']>('');
  const [timeAction,setTimeAction] = useState<'ripe'|'dig'>('ripe');
  const timeDialog = useRef<HTMLDialogElement>(null);
  const landChoice = useRef<HTMLSelectElement>(null);
  const timeVerb = timeAction === 'dig' ? '铲除' : '秒熟';
  function chooseTimeLand(kind:'ripe'|'dig') {
    if (!timeDialog.current || !landChoice.current) return;
    setTimeAction(kind);
    landChoice.current.value = 'all';
    timeDialog.current.returnValue = '';
    timeDialog.current.showModal();
  }
  const [tipsExpanded,setTipsExpanded] = useState(false);
  const [version,setVersion] = useState(landPlantVersions[landPlantVersions.length-1]);
  const acceptRows = (list: PlantPanelRow[]) => {
    setRows(list); setTicks(0);
  };
  async function refreshRows() {
    setReading(true);
    try {
      const result=await api.landPlantPanel(id,'show');
      if(!active.current)return;
      if(!result.rows){
        if(!result.ok)setReading(false);
        clearTimeout(readNoticeTimer.current);
        setReadNotice(result.summary || '还未同步数据, 稍后再刷新试试!');
        readNoticeTimer.current=setTimeout(()=>setReadNotice(''),2000);
        return;
      }
      acceptRows(result.rows);
      setReading(false);
    } catch {
      if(active.current)setReading(false);
    }
  }
  useEffect(() => {
    if (!rows.length) return;
    const timer = setInterval(() => setTicks(value => value + 1), 1000);
    return () => clearInterval(timer);
  }, [rows]);
  useEffect(() => {
    let current = true;
    active.current=true;
    api.sharkRules(id).then(({ config }) => {
      if (!current) return;
      setState(config[plugin]);
    }).catch(e => { if (current) setRuleMessage(String(e)); });
    void refreshRows();
    return () => { current=false; active.current=false; clearTimeout(readNoticeTimer.current); };
  }, [id]);
  const r = state?.rule ?? {};
  const mode = r.fertilizeMode || 'stage';
  const scheme = schemes.find(([key])=>key===r.priorityPlanting);
  const legacyScheme = !scheme && r.priorityPlanting != null && r.priorityPlanting !== '';
  const gloves: unknown[] = Array.isArray(r.gloveHarvest) ? r.gloveHarvest : [];
  const change = (key: string, value: unknown) => setState(s => s && ({ ...s, rule: { ...s.rule, [key]:value } }));
  const toggle = (key:string,label:string) => <SwitchRule key={key} label={label} raw={r[key]} onChange={value=>change(key,value)} />;
  const num = (key:string,label:string,defaultValue:number,min:number,max:number,increment=1) =>
    <NumericRule raw={r[key] === undefined ? defaultValue : r[key]} label={label} min={min} max={max} increment={increment} stepLabel={increment===5?'五分钟':undefined} onChange={v=>change(key,v)} />;
  const fert = (key:string,label:string) => {
    const raw = r[key];
    const known = fertilizer.find(([id]) => id === raw);
    const legacy = !known && raw != null && raw !== '';
    return <label key={key}>{label} <select aria-label={label} value={known?.[0] ?? (legacy ? 'saved' : '')}
      onChange={e=>change(key, e.target.value === '' ? null : Number(e.target.value))}>
      <option value="">未指定</option>
      {legacy && <option value="saved" disabled>{String(raw)}</option>}
      {fertilizer.map(([id,name])=><option key={id} value={id}>{name}化肥</option>)}</select></label>;
  };
  const multiple = (key:string, label:string, choices:ReadonlyArray<readonly [string|number,string]>) => {
    const values = Array.isArray(r[key]) ? r[key] as unknown[] : [];
    const remove = (index: number) => change(key,values.filter((_,i)=>i!==index));
    return <fieldset><legend>{label}</legend>
      {choices.map(([v,name])=><label key={v}><input type="checkbox" checked={values.includes(v)}
        onChange={e=>e.target.checked ? change(key,[...values,v]) : remove(values.indexOf(v))} />{name}</label>)}
      {values.map((value,index)=>{
        const name = choices.find(([id])=>id===value)?.[1] ?? String(value);
        return <button type="button" key={index} aria-label={'移除「'+name+'」'} onClick={()=>remove(index)}>{name} ×</button>;
      })}
      <button type="button" disabled={!values.length} onClick={()=>change(key,[])}>清空{label}</button>
    </fieldset>;
  };
  async function perform(work:()=>Promise<void>) {
    setBusy(true); try { await work(); } catch(e) { setMessage(String(e)); } finally { setBusy(false); }
  }
  async function action(kind:'show'|'ripe'|'dig', time=false, land?:number) {
    if(kind==='show'){await refreshRows();return;}
    const confirmed = time || window.confirm('确定'+(kind==='dig'?'铲除':'使用有机化肥秒熟')+'农场'+
      (land===undefined?'全部土地':'第 '+land+' 块土地')+'的作物？');
    if (!confirmed) {
      setMessage('已取消'+(kind==='dig'?'铲除':time?'秒熟':'有机化肥秒熟')+(time?'时光作物':'作物'));
      return;
    }
    await perform(async()=>{
      const res = await api.landPlantPanel(id,kind,time,land,confirmed);
      if(!active.current)return;
      if (res.rows) acceptRows(res.rows);
      else if (res.refreshPanel ?? res.ok) await refreshRows();
      if(active.current)setMessage(time && res.ok ? '已'+timeVerb+(land===undefined?'全部':'第'+land+'块')+'时光作物' : res.summary);
    });
  }
  const search = async () => {
    if (!query) { setMatches(''); return; }
    try {
      const result = await api.landPluginCrops(query);
      if(active.current)setMatches(Array.isArray(result?.items) && result.items.length ? result.items : '未找到该作物');
    } catch { if(active.current)setMatches('查询出错'); }
  };
  async function saveRules(){
    if(!state || saving)return;
    setSaving(true);
    setRuleMessage('');
    try {
      const res=await api.saveSharkRule(id,plugin,state);
      if(active.current){setState(res.state);setRuleMessage('规则已保存');}
    } catch(e){if(active.current)setRuleMessage(String(e));}
    finally {if(active.current)setSaving(false);}
  }
  return <div className="land-plugin-content"><fieldset disabled={saving || !state}><legend>种植规则</legend>
    <label><input type="checkbox" checked={Boolean(state?.enabled)} onChange={e=>setState(s=>s && ({ ...s,enabled:e.target.checked }))}/>启用插件</label>
    {toggle('visible','显示不重要功能')}
    {Boolean(r.visible) && <div>
      <button type="button" aria-expanded={tipsExpanded} onClick={()=>setTipsExpanded(value=>!value)}>重要提示</button>
      <div hidden={!tipsExpanded}>请开启自动种植。逐地指定优先，其次为运输机缺果，再按所选方案种植。</div>
    </div>}
    {Boolean(r.visible) && toggle('planting','自动种植')}
    <label>种植方案 <select aria-label="种植方案" value={scheme?.[0] ?? (legacyScheme ? 'saved' : '')} onChange={e=>change('priorityPlanting',e.target.value)}>
      <option value="">未指定</option>{legacyScheme && <option value="saved" disabled>{String(r.priorityPlanting)}</option>}
      {schemes.map(([k,v])=><option key={k} value={k}>{v}</option>)}</select></label>
    <label>指定种植 <textarea rows={2} value={String(r.planting_rules??'')} placeholder="示例: 1-6=8|7-10=9|11-20=#2"
      title={schemes.map(([,name],i)=>'#'+(i+1)+' '+name).join('，')}
      onChange={e=>change('planting_rules',e.target.value)}/></label>
    <details><summary>指定种植填写说明</summary>
      <p>用竖线分隔地块范围。<code>1-6=8|7-10=9|11-20=#3</code> 表示前六块地种作物 8，第七至十块种作物 9，第十一至二十块按美食节方案种植。</p>
      <p>{schemes.map(([,name],i)=>'#'+(i+1)+' '+name).join('，')}</p>
      <p>开启自动购买后，补种可能消耗金币或点券。</p>
    </details>
    {toggle('autoBuySeeds','缺种时购买（金币或点券）')}
    {['ysj_ids','ysj_jgf_ids'].includes(String(r.priorityPlanting)) && toggle('priorityMissingFruit','优先运输机缺果')}
    {r.priorityPlanting==='jieqi' && <>{toggle('getJieQiSeed','领取节气种子')}{Boolean(r.visible) && toggle('purchaseJieQi','不足时用星钻购买')}</>}
    {Boolean(r.purchaseJieQi) && num('purchaseJieQiLimit','节气累计购买上限',1,1,100)}
    {Boolean(r.visible) && <>{toggle('eradicate','铲除上期节气')}{toggle('instantCooked','当期第一天节气秒熟')}</>}
    <label>查找作物 ID <input value={query} placeholder="请输入作物名称" onChange={e=>setQuery(e.target.value)} onKeyUp={e=>{if(e.key==='Enter')void search();}}/></label>
    <button onClick={search}>查询</button>
    {Array.isArray(matches) ? <output aria-label="作物查询结果" style={{display:'block',maxHeight:200,overflowY:'auto'}}>
      {matches.map((crop,index)=><div key={index}><strong>{crop.name}</strong> - ID: {crop.id}
        {crop.isRed && <span> 🌟红土地作物</span>}</div>)}
    </output> : matches && <output>{matches}</output>}
    <fieldset><legend>施肥</legend><fieldset><legend>施肥模式</legend>
      <label><input type="radio" name={'fertilizeMode-'+id} checked={mode==='stage'} onChange={()=>change('fertilizeMode','stage')}/>按阶段施肥</label>
      <label><input type="radio" name={'fertilizeMode-'+id} checked={mode==='time'} onChange={()=>change('fertilizeMode','time')}/>按时间间隔施肥</label>
    </fieldset>
      {r.fertilizeMode==='time' ? <>{num('fertilizeInterval','间隔（分钟）',30,1,1440,5)}{fert('fertilizeToolId','间隔化肥')}</>
        : <>{Boolean(r.visible) && fert('toolId','每阶段默认')}{Array.from({length:10},(_,i)=>fert('toolId_'+Math.floor(i/5)+'_'+i%5,
          (Math.floor(i/5)+1)+'季 '+(i%5+1)+'阶段'))}</>}
    </fieldset>
    {toggle('operateLand','除草、浇水、除虫')}{multiple('upgradeTheLand','自动开垦与升级',upgrades)}
    {num('delayHarvest','延迟收获（秒）',0,0,9999)}
    <fieldset><legend>收获手套</legend>{([[148,'青铜手套'],[85,'黄金手套']] as const).map(([id,name])=>{
      const index=gloves.indexOf(id);
      return <label key={id}><input type="checkbox" checked={index>=0} disabled={gloves.length>=1 && index<0}
        onChange={e=>change('gloveHarvest', e.target.checked ? [...gloves,id] : gloves.filter((_,i)=>i!==index))}/>{name}</label>;
    })}</fieldset>
    {Boolean(r.gloveHarvest) && <>{multiple('gloveHarvestDate','手套使用日期',weekdays)}
      {toggle('gloveHarvestJie','本期节气全熟即用')}</>}
    {toggle('instantCookedTwo','秒熟第二季')}{Boolean(r.instantCookedTwo) && multiple('instantCookedTwoDate','秒熟日期',weekdays)}
    <button onClick={()=>void saveRules()}>保存规则</button>
    {ruleMessage && <output aria-live="polite">{ruleMessage}</output>}
  </fieldset>
  <fieldset disabled={busy}><legend>土地操作</legend>
    <button onClick={()=>action('show')}>刷新土地</button><button onClick={()=>action('ripe')}>一键秒熟农场作物</button>
    <button onClick={()=>action('dig')}>一键铲除农场作物</button>
    <button onClick={()=>chooseTimeLand('ripe')}>秒熟时光作物</button>
    <button onClick={()=>chooseTimeLand('dig')}>铲除时光作物</button>
    <dialog ref={timeDialog} aria-label={timeVerb+'时光作物'} onClose={()=>{
      if (timeDialog.current?.returnValue !== 'confirm') { setMessage('已取消'+timeVerb+'时光作物'); return; }
      const value = landChoice.current?.value;
      if (!value) { setMessage('未选择土地'); return; }
      void action(timeAction,true,value==='all'?undefined:Number(value));
    }}>
      <form method="dialog"><label>请选择要{timeVerb}的土地
        <select aria-label="时光地块" ref={landChoice}><option value="all">全部</option>
          {Array.from({length:30},(_,i)=><option key={i} value={i+1}>第{i+1}块</option>)}</select></label>
        <button value="confirm">确定</button><button value="cancel">取消</button></form>
    </dialog>
    {reading && <p role="status">正在读取土地…</p>}
    {readNotice && <p role="alert">{readNotice}</p>}
    <table><thead><tr>{['土地','等级','作物','阶段与剩余时间','操作'].map(t=><th key={t}>{t}</th>)}</tr></thead>
    <tbody>{rows.map(row=><tr key={row.land}><td>{row.land}</td><td>{row.level}</td><td>{row.crop}</td>
      <td>{row.stage} {clock(row.seconds-ticks)}</td><td>
      <button onClick={()=>action('ripe',false,row.land)}>秒熟</button><button onClick={()=>action('dig',false,row.land)}>铲除</button></td></tr>)}</tbody></table>
  </fieldset><output aria-live="polite">{message}</output>
  <section aria-label="原包更新日志"><h3>原包更新日志</h3>
    <label>版本 <select aria-label="版本" value={version.version} onChange={e=>setVersion(landPlantVersions[e.target.selectedIndex])}>
      {landPlantVersions.map(v=><option key={v.version} value={v.version}>{v.version} ({v.date})</option>)}</select></label>
    <h4>{version.version} - {version.date}</h4>
    <ul>{version.logs.map(line=><li key={line}>{line}</li>)}</ul></section>
  <details><summary>支持原作者「戒」</summary><p>微信扫码自愿打赏。如需激活码，请向原作者备注联系 QQ。</p>
    <img loading="lazy" src="/shark-land-plant-author.png" width="200" height="200" alt="原作者微信赞赏码"/></details>
  </div>;
}
export function LandPlantPanel({id}:{id:number}) {
  const [activated,setActivated] = useState(false);
  return <details onToggle={e=>{if (e.currentTarget.open) setActivated(true);}}><summary>农场土地种植 · 规则与地块操作</summary>
    {activated && <Contents key={id} id={id}/>}</details>;
}
