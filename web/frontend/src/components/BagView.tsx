import React, { useCallback, useEffect, useState } from 'react';
import { api } from '../api';
import { IconBag, IconLock, IconPaw, IconRefresh, IconSparkles } from './Icons';
import { EmptyState, SegmentedControl, TablePager, usePagination } from './MacControls';

interface BagRow {
  id: number;
  name: string;
  level: number;
  num: number;
  lockPlant: boolean;
  lockSell: boolean;
}

interface BagToolRow {
  id: number;
  name: string;
  num: number;
  desc: string;
}

interface McCubRow {
  id: number;
  name: string;
  house: string;
  level: number;
  num: number;
  lock: boolean;
  price: number;
}

interface BagViewProps {
  id: number;
  domain: 'NC' | 'MC';
  embedded?: boolean;
}

type FarmBagTab = 'seeds' | 'tools' | 'fishtools';
type RanchBagTab = 'cubs' | 'mctools';

export function BagView({ id, domain, embedded = false }: BagViewProps) {
  const [rows, setRows] = useState<BagRow[]>([]);
  const [tools, setTools] = useState<BagToolRow[]>([]);
  const [fishtools, setFishtools] = useState<BagToolRow[]>([]);
  const [cubs, setCubs] = useState<McCubRow[]>([]);
  const [mcTools, setMcTools] = useState<BagToolRow[]>([]);
  const [sel, setSel] = useState<Set<number>>(new Set());
  const [cubSel, setCubSel] = useState<Set<number>>(new Set());
  const [msg, setMsg] = useState('');
  const [loading, setLoading] = useState(false);
  const [farmTab, setFarmTab] = useState<FarmBagTab>('seeds');
  const [ranchTab, setRanchTab] = useState<RanchBagTab>('cubs');

  const loadFarm = useCallback(async () => {
    setLoading(true);
    try {
      const r = await api.bag(id);
      const s = r.seeds;
      let arr: BagRow[] = [];
      if (Array.isArray(s)) {
        arr = s.map((x, i) => {
          const rec = (x ?? {}) as Record<string, unknown>;
          return {
            id: Number(rec.id ?? rec.seedId ?? i + 1),
            name: String(rec.name ?? rec.seedName ?? ''),
            level: Number(rec.level ?? 0),
            num: Number(rec.num ?? rec.count ?? 0),
            lockPlant: Boolean(rec.lockPlant),
            lockSell: Boolean(rec.lockSell),
          };
        });
        arr.sort((a, b) => (a.level - b.level) || (a.id - b.id));
      }
      setRows(arr);
      setTools(Array.isArray(r.tools) ? r.tools : []);
      setFishtools(Array.isArray(r.fishtools) ? r.fishtools : []);
      setSel(new Set());
    } catch (e) {
      setMsg(String(e));
    } finally {
      setLoading(false);
    }
  }, [id]);

  const loadRanch = useCallback(async () => {
    setLoading(true);
    try {
      const r = await api.mcBag(id);
      setCubs(Array.isArray(r.cubs) ? r.cubs : []);
      setMcTools(Array.isArray(r.tools) ? r.tools : []);
      setCubSel(new Set());
    } catch (e) {
      setMsg(String(e));
    } finally {
      setLoading(false);
    }
  }, [id]);

  useEffect(() => {
    setMsg('');
    if (domain === 'NC') void loadFarm();
    else void loadRanch();
  }, [domain, loadFarm, loadRanch]);

  // 农场种子操作
  const totalSeeds = rows.filter((r) => sel.has(r.id)).reduce((a, r) => a + r.num, 0);
  const toggleAllSeeds = () => setSel(new Set(rows.map((r) => r.id)));
  const invertSeeds = () => setSel(new Set(rows.filter((r) => !sel.has(r.id)).map((r) => r.id)));

  const sellSelectedSeeds = async () => {
    if (!sel.size) { setMsg('请先勾选要卖出的种子'); return; }
    const res = await api.sell(id, [...sel].map((i) => ({ id: i, num: 1 })));
    setMsg(res.message);
    await loadFarm();
  };

  const lockSelectedSeeds = async (kind: 'plant' | 'sell') => {
    if (!sel.size) { setMsg('请先勾选要锁定的种子'); return; }
    const res = await api.lock(id, kind, [...sel]);
    setMsg(res.message);
    await loadFarm();
  };

  // 牧场幼崽操作
  const totalCubs = cubs.filter((c) => cubSel.has(c.id)).reduce((a, c) => a + c.num, 0);
  const toggleAllCubs = () => setCubSel(new Set(cubs.map((c) => c.id)));
  const invertCubs = () => setCubSel(new Set(cubs.filter((c) => !cubSel.has(c.id)).map((c) => c.id)));

  const sellSelectedCubs = async (saleAll = false) => {
    if (!saleAll && !cubSel.size) { setMsg('请先勾选要卖出的幼崽'); return; }
    if (saleAll && !window.confirm('确定要一键出售牧场背包中所有未锁定的幼崽吗？')) return;
    const items = cubs.filter((c) => cubSel.has(c.id)).map((c) => ({ id: c.id, num: c.num }));
    const res = await api.mcSellCub(id, items, saleAll);
    setMsg(res.message);
    await loadRanch();
  };

  const lockSelectedCubs = async (lock: boolean) => {
    if (!cubSel.size) { setMsg('请先勾选幼崽'); return; }
    let last = '';
    for (const cid of cubSel) {
      const r = await api.toggleStorageLock(id, 'cub', cid, lock);
      last = r.message;
    }
    setMsg(last || '操作完成');
    await loadRanch();
  };

  const raiseOneCub = async (c: McCubRow) => {
    const res = await api.mcRaiseCub(id, c.id, 1);
    setMsg(res.message);
    await loadRanch();
  };

  const farmToolsList = farmTab === 'tools' ? tools : fishtools;
  const seedsPager = usePagination(rows, 20, `seeds|${id}`);
  const farmToolsPager = usePagination(farmToolsList, 20, `farmTools|${farmTab}|${id}`);
  const cubsPager = usePagination(cubs, 20, `cubs|${id}`);
  const mcToolsPager = usePagination(mcTools, 20, `mcTools|${id}`);

  return (
    <div className={embedded ? 'mac-embedded-stack' : 'mac-stage-scroll'}>
      {domain === 'NC' ? (
        <>
          <div className="mac-subbar">
            <SegmentedControl
              ariaLabel="农场背包分类"
              value={farmTab}
              onChange={setFarmTab}
              options={[
                { value: 'seeds', label: '我的种子', badge: rows.length || undefined },
                { value: 'tools', label: '我的工具', badge: tools.length || undefined },
                { value: 'fishtools', label: '我的鱼食', badge: fishtools.length || undefined },
              ]}
            />
            <div className="mac-subbar-group">
              {farmTab === 'seeds' && (
                <>
                  <span className="mac-pill mac-pill--accent tabular">选中种子数：{totalSeeds}</span>
                  <button type="button" className="mac-btn mac-btn--sm" onClick={toggleAllSeeds}>全选</button>
                  <button type="button" className="mac-btn mac-btn--sm" onClick={invertSeeds}>反选</button>
                  <button type="button" className="mac-btn mac-btn--sm" onClick={() => void lockSelectedSeeds('plant')}>
                    <IconLock size={12} /><span>锁（种植）</span>
                  </button>
                  <button type="button" className="mac-btn mac-btn--sm" onClick={() => void lockSelectedSeeds('sell')}>
                    <IconLock size={12} /><span>锁（出售）</span>
                  </button>
                  <button type="button" className="mac-btn mac-btn--sm mac-btn--danger" onClick={() => void sellSelectedSeeds()}>
                    卖出
                  </button>
                </>
              )}
              {farmTab === 'tools' && (
                <button
                  type="button"
                  className="mac-btn mac-btn--sm mac-btn--primary"
                  onClick={async () => {
                    const r = await api.action(id, '年费黄钻|VIP领满化肥', 'farm');
                    setMsg(r.message || '已执行年费黄钻|VIP领满化肥');
                    await loadFarm();
                  }}
                >
                  <IconSparkles size={12} />
                  <span>年费黄钻|VIP领满化肥</span>
                </button>
              )}
              <button type="button" className="mac-btn mac-btn--sm" onClick={() => void loadFarm()} disabled={loading}>
                <IconRefresh size={12} />
                <span>{loading ? '同步中…' : '刷新'}</span>
              </button>
            </div>
          </div>

          {msg && (
            <div className="mac-notice">
              <span>{msg}</span>
              <button type="button" className="mac-btn mac-btn--ghost mac-btn--sm" onClick={() => setMsg('')}>关闭</button>
            </div>
          )}

          {farmTab === 'seeds' ? (
            <>
            <div className="mac-table-wrap">
              <table className="mac-table mac-table--compact" style={{ tableLayout: 'fixed' }}>
                <thead>
                  <tr>
                    <th style={{ width: '5%' }}>
                      <input
                        type="checkbox"
                        aria-label="全选所有种子"
                        checked={rows.length > 0 && sel.size === rows.length}
                        onChange={(e) => (e.target.checked ? toggleAllSeeds() : setSel(new Set()))}
                        style={{ accentColor: 'var(--accent)' }}
                      />
                    </th>
                    <th style={{ width: '10%' }}>编号</th>
                    <th style={{ width: '31%' }}>名称</th>
                    <th style={{ width: '11%' }}>等级</th>
                    <th style={{ width: '15%' }}>数量</th>
                    <th style={{ width: '14%' }}>锁种植</th>
                    <th style={{ width: '14%' }}>锁出售</th>
                  </tr>
                </thead>
                <tbody>
                  {seedsPager.pageItems.map((r) => {
                    const isSel = sel.has(r.id);
                    return (
                      <tr key={r.id} className={isSel ? 'is-selected' : ''}>
                        <td>
                          <input
                            type="checkbox"
                            checked={isSel}
                            aria-label={`选择 ${r.name || r.id}`}
                            style={{ accentColor: 'var(--accent)' }}
                            onChange={(e) => {
                              const next = new Set(sel);
                              if (e.target.checked) next.add(r.id);
                              else next.delete(r.id);
                              setSel(next);
                            }}
                          />
                        </td>
                        <td className="mono">{r.id}</td>
                        <td style={{ fontWeight: 500 }}>{r.name || '—'}</td>
                        <td className="tabular">Lv.{r.level}</td>
                        <td className="tabular">{r.num}</td>
                        <td>
                          {r.lockPlant ? (
                            <span className="mac-pill mac-pill--resting"><IconLock size={11} /><span>已锁</span></span>
                          ) : <span style={{ color: 'var(--text-quaternary)' }}>—</span>}
                        </td>
                        <td>
                          {r.lockSell ? (
                            <span className="mac-pill mac-pill--resting"><IconLock size={11} /><span>已锁</span></span>
                          ) : <span style={{ color: 'var(--text-quaternary)' }}>—</span>}
                        </td>
                      </tr>
                    );
                  })}
                  {rows.length === 0 && (
                    <tr>
                      <td colSpan={7} className="mac-empty-cell">
                        <EmptyState icon={<IconBag size={18} />} title="暂无背包种子数据" desc="点击右上角「刷新」同步农场背包种子列表。" />
                      </td>
                    </tr>
                  )}
                </tbody>
              </table>
            </div>
            <TablePager pagination={seedsPager} />
            </>
          ) : (
            <>
            <div className="mac-table-wrap">
              <table className="mac-table mac-table--compact" style={{ tableLayout: 'fixed' }}>
                <thead>
                  <tr>
                    <th style={{ width: '12%' }}>编号</th>
                    <th style={{ width: '32%' }}>名称</th>
                    <th style={{ width: '16%' }}>数量</th>
                    <th style={{ width: '40%' }}>说明</th>
                  </tr>
                </thead>
                <tbody>
                  {farmToolsPager.pageItems.map((t) => (
                    <tr key={t.id}>
                      <td className="mono">{t.id}</td>
                      <td style={{ fontWeight: 500 }}>{t.name}</td>
                      <td className="tabular">{t.num.toLocaleString()}</td>
                      <td style={{ color: 'var(--text-secondary)', overflow: 'hidden', textOverflow: 'ellipsis' }}>{t.desc || '—'}</td>
                    </tr>
                  ))}
                  {farmToolsList.length === 0 && (
                    <tr>
                      <td colSpan={4} className="mac-empty-cell">
                        <EmptyState icon={<IconBag size={18} />} title={farmTab === 'tools' ? '暂无农场工具/化肥' : '暂无鱼食库存'} desc="点击右上角「刷新」同步背包库存。" />
                      </td>
                    </tr>
                  )}
                </tbody>
              </table>
            </div>
            <TablePager pagination={farmToolsPager} />
            </>
          )}
        </>
      ) : (
        <>
          <div className="mac-subbar">
            <SegmentedControl
              ariaLabel="牧场背包分类"
              value={ranchTab}
              onChange={setRanchTab}
              options={[
                { value: 'cubs', label: '牧场幼崽', badge: cubs.length || undefined },
                { value: 'mctools', label: '牧场道具', badge: mcTools.length || undefined },
              ]}
            />
            <div className="mac-subbar-group">
              {ranchTab === 'cubs' && (
                <>
                  <span className="mac-pill mac-pill--accent tabular">选中幼崽数：{totalCubs}</span>
                  <button type="button" className="mac-btn mac-btn--sm" onClick={toggleAllCubs}>全选</button>
                  <button type="button" className="mac-btn mac-btn--sm" onClick={invertCubs}>反选</button>
                  <button type="button" className="mac-btn mac-btn--sm" onClick={() => void lockSelectedCubs(true)}>
                    <IconLock size={12} /><span>锁定</span>
                  </button>
                  <button type="button" className="mac-btn mac-btn--sm" onClick={() => void lockSelectedCubs(false)}>
                    解锁
                  </button>
                  <button type="button" className="mac-btn mac-btn--sm mac-btn--danger" onClick={() => void sellSelectedCubs(false)}>
                    卖出选中
                  </button>
                  <button type="button" className="mac-btn mac-btn--sm mac-btn--danger" onClick={() => void sellSelectedCubs(true)}>
                    一键售未锁
                  </button>
                </>
              )}
              <button type="button" className="mac-btn mac-btn--sm" onClick={() => void loadRanch()} disabled={loading}>
                <IconRefresh size={12} />
                <span>{loading ? '同步中…' : '刷新'}</span>
              </button>
            </div>
          </div>

          {msg && (
            <div className="mac-notice">
              <span>{msg}</span>
              <button type="button" className="mac-btn mac-btn--ghost mac-btn--sm" onClick={() => setMsg('')}>关闭</button>
            </div>
          )}

          {ranchTab === 'cubs' ? (
            <>
            <div className="mac-table-wrap">
              <table className="mac-table mac-table--compact" style={{ tableLayout: 'fixed' }}>
                <thead>
                  <tr>
                    <th style={{ width: '5%' }}>
                      <input
                        type="checkbox"
                        aria-label="全选幼崽"
                        checked={cubs.length > 0 && cubSel.size === cubs.length}
                        onChange={(e) => (e.target.checked ? toggleAllCubs() : setCubSel(new Set()))}
                        style={{ accentColor: 'var(--accent)' }}
                      />
                    </th>
                    <th style={{ width: '10%' }}>编号</th>
                    <th style={{ width: '26%' }}>幼崽名称</th>
                    <th style={{ width: '11%' }}>窝 / 棚</th>
                    <th style={{ width: '11%' }}>等级</th>
                    <th style={{ width: '11%' }}>数量</th>
                    <th style={{ width: '12%' }}>状态</th>
                    <th style={{ width: '14%', textAlign: 'right' }}>操作</th>
                  </tr>
                </thead>
                <tbody>
                  {cubsPager.pageItems.map((c) => {
                    const isSel = cubSel.has(c.id);
                    return (
                      <tr key={c.id} className={isSel ? 'is-selected' : ''}>
                        <td>
                          <input
                            type="checkbox"
                            checked={isSel}
                            aria-label={`选择 ${c.name}`}
                            style={{ accentColor: 'var(--accent)' }}
                            onChange={(e) => {
                              const next = new Set(cubSel);
                              if (e.target.checked) next.add(c.id);
                              else next.delete(c.id);
                              setCubSel(next);
                            }}
                          />
                        </td>
                        <td className="mono">{c.id}</td>
                        <td style={{ fontWeight: 500 }}>{c.name}</td>
                        <td><span className="mac-pill"><IconPaw size={11} /><span>{c.house === 'pe' ? '棚' : '窝'}</span></span></td>
                        <td className="tabular">Lv.{c.level}</td>
                        <td className="tabular">{c.num}</td>
                        <td>
                          {c.lock ? (
                            <span className="mac-pill mac-pill--resting"><IconLock size={11} /><span>已锁</span></span>
                          ) : <span className="mac-pill mac-pill--working">可售</span>}
                        </td>
                        <td style={{ textAlign: 'right' }}>
                          <button type="button" className="mac-btn mac-btn--sm mac-btn--primary" onClick={() => void raiseOneCub(c)}>
                            放养
                          </button>
                        </td>
                      </tr>
                    );
                  })}
                  {cubs.length === 0 && (
                    <tr>
                      <td colSpan={8} className="mac-empty-cell">
                        <EmptyState icon={<IconPaw size={18} />} title="暂无牧场幼崽库存" desc="可在「牧场商店」购买幼崽，或点击「刷新」同步背包。" />
                      </td>
                    </tr>
                  )}
                </tbody>
              </table>
            </div>
            <TablePager pagination={cubsPager} />
            </>
          ) : (
            <>
            <div className="mac-table-wrap">
              <table className="mac-table mac-table--compact" style={{ tableLayout: 'fixed' }}>
                <thead>
                  <tr>
                    <th style={{ width: '12%' }}>编号</th>
                    <th style={{ width: '32%' }}>名称</th>
                    <th style={{ width: '16%' }}>数量</th>
                    <th style={{ width: '40%' }}>说明</th>
                  </tr>
                </thead>
                <tbody>
                  {mcToolsPager.pageItems.map((t) => (
                    <tr key={t.id}>
                      <td className="mono">{t.id}</td>
                      <td style={{ fontWeight: 500 }}>{t.name}</td>
                      <td className="tabular">{t.num.toLocaleString()}</td>
                      <td style={{ color: 'var(--text-secondary)', overflow: 'hidden', textOverflow: 'ellipsis' }}>{t.desc || '—'}</td>
                    </tr>
                  ))}
                  {mcTools.length === 0 && (
                    <tr>
                      <td colSpan={4} className="mac-empty-cell">
                        <EmptyState icon={<IconPaw size={18} />} title="暂无牧场道具/罐头" desc="点击右上角「刷新」同步牧场背包道具。" />
                      </td>
                    </tr>
                  )}
                </tbody>
              </table>
            </div>
            <TablePager pagination={mcToolsPager} />
            </>
          )}
        </>
      )}
    </div>
  );
}
