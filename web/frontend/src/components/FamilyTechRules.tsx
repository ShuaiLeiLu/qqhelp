import React, { useEffect, useRef, useState } from 'react';
import { api } from '../api';
import { NumericRule } from './NumericRule';

const plugin = '家族科技升级_佚名_1_0_0';
const techLimits = [
  '远征队伍 3、远征人口 10、远征精通 20、远征攻击 50、远征防御 50、远征生命 50、远征速度 50',
  '家族队伍 2、家族药剂 8、家族血瓶 10、家族人口 8、家族攻击 50、家族防御 50、家族生命 50、家族速度 50',
  '诛仙队伍 2、诛仙人口 5、诛仙补血 3、诛仙攻击 50、诛仙防御 50、诛仙生命 50、诛仙速度 50',
];

export function FamilyTechRules({ id }: { id: number }) {
  const [activated, setActivated] = useState(false);
  const [ready, setReady] = useState(false);
  const [enabled, setEnabled] = useState(false);
  const [techName, setTechName] = useState('');
  const [reserve, setReserve] = useState<number | null>(30000);
  const [busy, setBusy] = useState(false);
  const [dirty, setDirty] = useState(false);
  const [message, setMessage] = useState('');
  useEffect(() => {
    if (!activated || ready) return;
    let current = true;
    api.sharkRules(id).then(({ config }) => {
      if (!current) return;
      const saved = config[plugin];
      setEnabled(Boolean(saved?.enabled));
      setTechName(typeof saved?.rule.techName === 'string' ? saved.rule.techName : '');
      setReserve(Math.max(0, Number(saved?.rule.reservePoint) || 30000));
      setReady(true);
      setMessage('');
    }).catch(err => { if (current) setMessage(String(err)); });
    return () => { current = false; };
  }, [id, activated, ready]);

  const [snapshot, setSnapshot] = useState<Awaited<ReturnType<typeof api.familyTechStatus>>>();
  const statusQuery = useRef<{ refresh: () => Promise<void>; alive: boolean } | null>(null);
  useEffect(() => {
    if (!activated) return;
    let current = true;
    const query = {refresh, alive:false};
    statusQuery.current = query;
    async function refresh() {
      try {
        const data = await api.familyTechStatus(id, plugin);
        if (current && data) {
          setSnapshot(data);
          query.alive = true;
        }
      } catch {
        if (current) query.alive = false;
      }
    }
    void refresh();
    const timer = setInterval(() => { if (query.alive) void refresh(); }, 3000);
    return () => { current = false; statusQuery.current = null; clearInterval(timer); };
  }, [id, activated]);

  async function submit(run: boolean) {
    setBusy(true);
    try {
      if (run) {
        setMessage((await api.runSharkRule(id, plugin)).result.summary);
        void statusQuery.current?.refresh();
      } else {
        await api.saveSharkRule(id, plugin, { enabled, rule: { techName, reservePoint: reserve } });
        setDirty(false);
        setMessage('规则已保存');
      }
    } catch (err) {
      if (run && statusQuery.current) statusQuery.current.alive = false;
      setMessage(String(err));
    } finally {
      setBusy(false);
    }
  }

  return <details onToggle={event => { if (event.currentTarget.open) setActivated(true); }}>
    <summary>家族科技升级插件规则</summary>
    <form noValidate onChange={() => setDirty(true)} onSubmit={event => { event.preventDefault(); void submit(false); }}>
      <fieldset disabled={!ready || busy}>
        <label><input type="checkbox" checked={enabled} onChange={event => setEnabled(event.target.checked)} />启用自动升级</label>
        <label>科技名称 <input value={techName} placeholder="留空=按顺序升全部"
          onChange={event => setTechName(event.target.value)} /></label>
        {techName && <button type="button" className="mac-btn mac-btn--sm"
          onClick={() => { setTechName(''); setDirty(true); }}>清空科技名称</button>}
        <p>用逗号分隔科技，按填写顺序升级。例如「诛仙生命=1,远征攻击=20」。省略等级时升到满级，留空时依次检查全部 22 项。</p>
        <div aria-label="各科技等级上限">各科技等级上限
          {techLimits.map(group => <div key={group}>{group}</div>)}
        </div>
        <NumericRule label="保留科技点" raw={reserve} min={0} max={Infinity} controls={false}
          onChange={value => { setReserve(value); setDirty(true); }} />
        <button className="mac-btn mac-btn--sm" disabled={!dirty}>保存规则</button>
        <button type="button" className="mac-btn mac-btn--sm" disabled={dirty || snapshot?.status === 'running'} onClick={() => void submit(true)}>执行已保存规则</button>
      </fieldset>
    </form>
    {snapshot && <p>状态　{{ idle: '空闲', running: '升级中', done: '完成', error: '出错' }[snapshot.status]}
      {snapshot.lastResult && ` · ${snapshot.lastResult}`}</p>}
    {message && <p role="status">{message}</p>}
  </details>;
}
