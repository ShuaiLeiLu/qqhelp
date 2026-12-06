import React, { useEffect, useMemo, useState } from 'react';
import { api } from '../api';
import { IconPaw, IconStore } from './Icons';
import { EmptyState, SearchField, SegmentedControl, TablePager, usePagination } from './MacControls';

interface ShopViewProps {
  id: number;
  domain: 'NC' | 'MC';
  embedded?: boolean;
}

interface McAnimalRow {
  id: number;
  name: string;
  house: 'wo' | 'pe';
  level?: number;
  price: number;
  produceMoney: number;
  produceExp: number;
  growHours: number;
}

interface McItemRow {
  id: number;
  name: string;
  price: number;
  desc: string;
}

export function ShopView({ id, domain, embedded = false }: ShopViewProps) {
  const [farmRows, setFarmRows] = useState<Array<Record<string, unknown>>>([]);
  const [farmTotal, setFarmTotal] = useState(0);
  const [mcAnimals, setMcAnimals] = useState<McAnimalRow[]>([]);
  const [mcItems, setMcItems] = useState<McItemRow[]>([]);
  const [mcSub, setMcSub] = useState<'animals' | 'items'>('animals');
  const [houseFilter, setHouseFilter] = useState<'all' | 'wo' | 'pe'>('all');
  const [q, setQ] = useState('');
  const [num, setNum] = useState(1);
  const [msg, setMsg] = useState('');
  const [loading, setLoading] = useState(false);

  useEffect(() => {
    let alive = true;
    setLoading(true);
    setMsg('');
    if (domain === 'NC') {
      api.shop(id, 0, 5000)
        .then((r) => {
          if (alive) {
            setFarmRows(r.rows ?? []);
            setFarmTotal(r.total ?? r.rows?.length ?? 0);
          }
        })
        .catch((e) => { if (alive) setMsg(String(e)); })
        .finally(() => { if (alive) setLoading(false); });
    } else {
      api.mcShop(id, 0, 5000)
        .then((r) => {
          if (alive) {
            setMcAnimals(r.rows ?? []);
            setMcItems(r.items ?? []);
          }
        })
        .catch((e) => { if (alive) setMsg(String(e)); })
        .finally(() => { if (alive) setLoading(false); });
    }
    return () => { alive = false; };
  }, [id, domain]);

  const filteredFarm = useMemo(() => {
    const term = q.trim().toLowerCase();
    if (!term) return farmRows;
    return farmRows.filter((row) =>
      `${String(row.id ?? '')} ${String(row.name ?? '')}`.toLowerCase().includes(term),
    );
  }, [farmRows, q]);

  const filteredAnimals = useMemo(() => {
    const term = q.trim().toLowerCase();
    return mcAnimals.filter((a) => {
      if (houseFilter !== 'all' && a.house !== houseFilter) return false;
      if (!term) return true;
      return `${a.id} ${a.name}`.toLowerCase().includes(term);
    });
  }, [mcAnimals, q, houseFilter]);

  const filteredItems = useMemo(() => {
    const term = q.trim().toLowerCase();
    if (!term) return mcItems;
    return mcItems.filter((it) => `${it.id} ${it.name} ${it.desc}`.toLowerCase().includes(term));
  }, [mcItems, q]);

  const farmPager = usePagination(filteredFarm, 20, `nc|${q}|${id}`);
  const animalsPager = usePagination(filteredAnimals, 20, `mc-animals|${houseFilter}|${q}|${id}`);
  const itemsPager = usePagination(filteredItems, 20, `mc-items|${q}|${id}`);

  const pagedFarm = farmPager.pageItems;
  const pagedAnimals = animalsPager.pageItems;
  const pagedItems = itemsPager.pageItems;

  const buySeed = async (seedId: number) => {
    try {
      const res = await api.buy(id, seedId, num);
      setMsg(res.message);
    } catch (e) { setMsg(String(e)); }
  };

  const buyAnimal = async (a: McAnimalRow) => {
    try {
      const res = await api.mcBuy(id, { cId: a.id, num, cType: a.house === 'pe' ? 2 : 1 });
      setMsg(res.message);
    } catch (e) { setMsg(String(e)); }
  };

  const buyItem = async (itemId: number) => {
    try {
      const res = await api.mcBuy(id, { itemId });
      setMsg(res.message);
    } catch (e) { setMsg(String(e)); }
  };

  return (
    <div className={embedded ? 'mac-embedded-stack' : 'mac-stage-scroll'}>
      <div className="mac-subbar">
        <div className="mac-subbar-group">
          {domain === 'MC' && (
            <SegmentedControl
              ariaLabel="牧场商店分类"
              value={mcSub}
              onChange={setMcSub}
              options={[
                { value: 'animals', label: '动物幼崽', badge: mcAnimals.length || undefined },
                { value: 'items', label: '牧场道具', badge: mcItems.length || undefined },
              ]}
            />
          )}
          {domain === 'MC' && mcSub === 'animals' && (
            <SegmentedControl
              ariaLabel="窝棚筛选"
              value={houseFilter}
              onChange={setHouseFilter}
              options={[
                { value: 'all', label: '全部' },
                { value: 'wo', label: '窝' },
                { value: 'pe', label: '棚' },
              ]}
            />
          )}
          <SearchField
            value={q}
            onChange={setQ}
            placeholder={domain === 'NC' ? '搜索编号 / 种子名称…' : '搜索编号 / 动物或道具名称…'}
            style={{ width: 220 }}
          />
          <label style={{ display: 'inline-flex', alignItems: 'center', gap: 6, fontSize: 12.5, color: 'var(--text-secondary)' }}>
            <span>购买数量</span>
            <input
              type="number"
              min={1}
              className="mac-input mac-input--num"
              value={num}
              onChange={(e) => setNum(Math.max(1, parseInt(e.target.value, 10) || 1))}
            />
          </label>
        </div>

        <div className="mac-subbar-group">
          <span className="mac-pill mac-pill--accent tabular">
            {domain === 'NC'
              ? (q.trim() ? `匹配 ${filteredFarm.length} / ${farmTotal} 种作物` : `共 ${farmTotal} 种作物`)
              : mcSub === 'animals'
                ? `共 ${filteredAnimals.length} / ${mcAnimals.length} 种动物`
                : `共 ${filteredItems.length} 种牧场道具`}
          </span>
        </div>
      </div>

      {msg && (
        <div className="mac-notice">
          <span>{msg}</span>
          <button type="button" className="mac-btn mac-btn--ghost mac-btn--sm" onClick={() => setMsg('')}>关闭</button>
        </div>
      )}

      {domain === 'NC' ? (
        <div className="mac-table-wrap">
          <table className="mac-table">
            <thead>
              <tr>
                <th style={{ width: 82 }}>编号</th>
                <th>种子名称</th>
                <th style={{ width: 96 }}>购价</th>
                <th style={{ width: 96 }}>售价</th>
                <th style={{ width: 90 }}>产量</th>
                <th style={{ width: 90 }}>经验</th>
                <th style={{ width: 88, textAlign: 'right' }}>操作</th>
              </tr>
            </thead>
            <tbody>
              {pagedFarm.map((row) => (
                <tr key={String(row.id)}>
                  <td className="mono">{String(row.id ?? '')}</td>
                  <td style={{ fontWeight: 500 }}>{String(row.name ?? '') || '—'}</td>
                  <td className="tabular">{String(row.seedPrice ?? '—')}</td>
                  <td className="tabular">{String(row.sellPrice ?? '—')}</td>
                  <td className="tabular">{String(row.output ?? '—')}</td>
                  <td className="tabular">{String(row.harvestExp ?? '—')}</td>
                  <td style={{ textAlign: 'right' }}>
                    <button type="button" className="mac-btn mac-btn--sm mac-btn--primary" onClick={() => void buySeed(Number(row.id))}>
                      购买
                    </button>
                  </td>
                </tr>
              ))}
              {pagedFarm.length === 0 && (
                <tr>
                  <td colSpan={7} className="mac-empty-cell">
                    <EmptyState icon={<IconStore size={18} />} title={loading ? '正在加载农场商店…' : '暂无匹配种子'} desc="尝试更换搜索关键词或清除筛选。" />
                  </td>
                </tr>
              )}
            </tbody>
          </table>
        </div>
      ) : mcSub === 'animals' ? (
        <div className="mac-table-wrap">
          <table className="mac-table">
            <thead>
              <tr>
                <th style={{ width: 82 }}>编号</th>
                <th>动物名称</th>
                <th style={{ width: 76 }}>窝 / 棚</th>
                <th style={{ width: 76 }}>等级</th>
                <th style={{ width: 92 }}>购价</th>
                <th style={{ width: 92 }}>产值</th>
                <th style={{ width: 84 }}>经验</th>
                <th style={{ width: 86 }}>生长(h)</th>
                <th style={{ width: 88, textAlign: 'right' }}>操作</th>
              </tr>
            </thead>
            <tbody>
              {pagedAnimals.map((a) => (
                <tr key={a.id}>
                  <td className="mono">{a.id}</td>
                  <td style={{ fontWeight: 500 }}>{a.name}</td>
                  <td><span className="mac-pill"><IconPaw size={11} /><span>{a.house === 'pe' ? '棚' : '窝'}</span></span></td>
                  <td className="tabular">Lv.{a.level ?? 0}</td>
                  <td className="tabular">{a.price}</td>
                  <td className="tabular">{a.produceMoney}</td>
                  <td className="tabular">{a.produceExp}</td>
                  <td className="tabular">{a.growHours}</td>
                  <td style={{ textAlign: 'right' }}>
                    <button type="button" className="mac-btn mac-btn--sm mac-btn--primary" onClick={() => void buyAnimal(a)}>
                      购买
                    </button>
                  </td>
                </tr>
              ))}
              {pagedAnimals.length === 0 && (
                <tr>
                  <td colSpan={9} className="mac-empty-cell">
                    <EmptyState icon={<IconPaw size={18} />} title={loading ? '正在加载牧场动物目录…' : '暂无匹配动物'} desc="尝试切换窝/棚筛选或更换搜索关键词。" />
                  </td>
                </tr>
              )}
            </tbody>
          </table>
        </div>
      ) : (
        <div className="mac-table-wrap">
          <table className="mac-table">
            <thead>
              <tr>
                <th style={{ width: 88 }}>编号</th>
                <th style={{ width: 200 }}>道具名称</th>
                <th style={{ width: 100 }}>价格</th>
                <th>说明</th>
                <th style={{ width: 88, textAlign: 'right' }}>操作</th>
              </tr>
            </thead>
            <tbody>
              {pagedItems.map((it) => (
                <tr key={it.id}>
                  <td className="mono">{it.id}</td>
                  <td style={{ fontWeight: 500 }}>{it.name}</td>
                  <td className="tabular">{it.price}</td>
                  <td style={{ color: 'var(--text-secondary)' }}>{it.desc || '—'}</td>
                  <td style={{ textAlign: 'right' }}>
                    <button type="button" className="mac-btn mac-btn--sm mac-btn--primary" onClick={() => void buyItem(it.id)}>
                      购买
                    </button>
                  </td>
                </tr>
              ))}
              {pagedItems.length === 0 && (
                <tr>
                  <td colSpan={5} className="mac-empty-cell">
                    <EmptyState icon={<IconStore size={18} />} title={loading ? '正在加载牧场道具…' : '暂无牧场道具数据'} desc="登录后实时同步牧场商店道具目录。" />
                  </td>
                </tr>
              )}
            </tbody>
          </table>
        </div>
      )}

      {domain === 'NC' ? (
        <TablePager pagination={farmPager} />
      ) : mcSub === 'animals' ? (
        <TablePager pagination={animalsPager} />
      ) : (
        <TablePager pagination={itemsPager} />
      )}
    </div>
  );
}
