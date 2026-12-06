import React, { useCallback, useEffect, useMemo, useRef, useState } from 'react';
import { api } from '../api';
import { IconArchive, IconLock, IconRefresh } from './Icons';
import { EmptyState, SearchField, SegmentedControl, TablePager, usePagination } from './MacControls';

interface StorageViewProps {
  id: number;
  domain?: 'NC' | 'MC';
  embedded?: boolean;
}

type StorageTab = 'crop' | 'fish' | 'made' | 'stone' | 'product';
type SortKey = 'level' | 'num' | 'price' | 'id';

interface StorageRow {
  id: number;
  name: string;
  num: number;
  price: number;
  level?: number;
  state: string;
  depth?: string;
  area?: string;
  desc?: string;
}

const TABS: Record<StorageTab, string> = {
  crop: '农场作物',
  fish: '农场成鱼',
  made: '加工坊成品',
  stone: '深海矿石',
  product: '牧场副产品',
};

export function StorageView({ id, domain, embedded }: StorageViewProps) {
  const defaultTab: StorageTab = domain === 'MC' ? 'product' : 'crop';
  const [tab, setTab] = useState<StorageTab>(defaultTab);
  const [rows, setRows] = useState<StorageRow[]>([]);
  const [search, setSearch] = useState('');
  const [sortKey, setSortKey] = useState<SortKey>('level');
  const [sortDir, setSortDir] = useState<'asc' | 'desc'>('asc');
  const [loading, setLoading] = useState(false);
  const [msg, setMsg] = useState('');
  const reqSeqRef = useRef(0);

  useEffect(() => {
    setTab(domain === 'MC' ? 'product' : 'crop');
  }, [domain]);

  const load = useCallback(async (targetTab: StorageTab) => {
    const seq = ++reqSeqRef.current;
    setLoading(true);
    try {
      const r = await api.storage(id, targetTab);
      if (seq !== reqSeqRef.current) return;
      setRows(Array.isArray(r.items) ? r.items : []);
      if (r.error) setMsg(r.error);
      else setMsg('');
    } catch (e) {
      if (seq !== reqSeqRef.current) return;
      setMsg(String(e));
    } finally {
      if (seq === reqSeqRef.current) setLoading(false);
    }
  }, [id]);

  useEffect(() => {
    void load(tab);
  }, [load, tab]);

  const toggleSort = (k: SortKey) => {
    if (sortKey === k) {
      setSortDir((d) => (d === 'asc' ? 'desc' : 'asc'));
    } else {
      setSortKey(k);
      setSortDir(k === 'level' || k === 'id' ? 'asc' : 'desc');
    }
  };

  const sortArrow = (k: SortKey) => (sortKey === k ? (sortDir === 'asc' ? ' ↑' : ' ↓') : '');

  const filtered = useMemo(() => {
    const q = search.trim();
    const list = q
      ? rows.filter(
          (r) =>
            r.name.includes(q) ||
            String(r.id).includes(q) ||
            String(r.level ?? '').includes(q) ||
            (r.desc ?? '').includes(q),
        )
      : [...rows];
    const mul = sortDir === 'asc' ? 1 : -1;
    list.sort((a, b) => {
      const av = sortKey === 'level' ? (a.level ?? 0) : a[sortKey];
      const bv = sortKey === 'level' ? (b.level ?? 0) : b[sortKey];
      if (av !== bv) return (av - bv) * mul;
      return (a.id - b.id) * mul;
    });
    return list;
  }, [rows, search, sortKey, sortDir]);

  const pager = usePagination(filtered, 20, `${id}|${domain ?? 'all'}|${tab}|${search}|${sortKey}|${sortDir}`);

  const tabOptions =
    domain === 'NC'
      ? [
          { value: 'crop' as const, label: '农场作物', badge: tab === 'crop' && rows.length ? rows.length : undefined },
          { value: 'fish' as const, label: '农场成鱼', badge: tab === 'fish' && rows.length ? rows.length : undefined },
          { value: 'made' as const, label: '加工成品', badge: tab === 'made' && rows.length ? rows.length : undefined },
          { value: 'stone' as const, label: '深海矿石', badge: tab === 'stone' && rows.length ? rows.length : undefined },
        ]
      : domain === 'MC'
        ? [{ value: 'product' as const, label: '牧场副产品', badge: rows.length ? rows.length : undefined }]
        : [
            { value: 'crop' as const, label: '农场作物', badge: tab === 'crop' && rows.length ? rows.length : undefined },
            { value: 'fish' as const, label: '农场成鱼', badge: tab === 'fish' && rows.length ? rows.length : undefined },
            { value: 'made' as const, label: '加工成品', badge: tab === 'made' && rows.length ? rows.length : undefined },
            { value: 'stone' as const, label: '深海矿石', badge: tab === 'stone' && rows.length ? rows.length : undefined },
            { value: 'product' as const, label: '牧场副产品', badge: tab === 'product' && rows.length ? rows.length : undefined },
          ];

  return (
    <div className={embedded ? 'mac-embedded-stack' : 'mac-stage-scroll'}>
      <div className="mac-subbar">
        <SegmentedControl
          value={tab}
          onChange={setTab}
          options={tabOptions}
        />

        <div className="mac-subbar-group">
          <SearchField
            value={search}
            onChange={setSearch}
            placeholder={`搜索${TABS[tab]}名称、等级或编号…`}
            style={{ width: 210 }}
          />
          <button
            type="button"
            className="mac-btn mac-btn--sm"
            onClick={() => void load(tab)}
            disabled={loading}
          >
            <IconRefresh size={12} />
            <span>{loading ? '同步中…' : '刷新'}</span>
          </button>
          {(tab === 'crop' || tab === 'fish') && (
            <button
              type="button"
              className="mac-btn mac-btn--sm"
              disabled={loading}
              onClick={async () => {
                setLoading(true);
                try {
                  const res = await api.nativeAction(id, 'storage_lock', 'lock_jieqi');
                  setMsg(`批量锁定：${res.result.message}`);
                  await load(tab);
                } catch (e) {
                  setMsg(`批量锁定失败：${String(e)}`);
                } finally {
                  setLoading(false);
                }
              }}
            >
              一键锁定节气/规则项
            </button>
          )}
          {tab !== 'stone' && (
            <button
              type="button"
              className="mac-btn mac-btn--sm mac-btn--danger"
              onClick={async () => {
                if (!window.confirm(`确定要出售仓库中所有未锁定的${TABS[tab]}吗？(锁定的无法卖出)`)) return;
                try {
                  const res = await api.sellStorage(id, tab);
                  setMsg(res.message);
                  await load(tab);
                } catch (e) {
                  setMsg(`出售失败：${String(e)}`);
                }
              }}
            >
              出售当前分类
            </button>
          )}
        </div>
      </div>

      {msg && (
        <div className="mac-notice mac-notice--warn">
          <span>{msg}</span>
          <button type="button" className="mac-btn mac-btn--ghost mac-btn--sm" onClick={() => setMsg('')}>
            知道了
          </button>
        </div>
      )}

      <div className="mac-table-wrap">
        <table className="mac-table mac-table--compact" style={{ tableLayout: 'fixed' }}>
          <thead>
            <tr>
              <th style={{ width: '10%', cursor: 'pointer' }} onClick={() => toggleSort('id')} title="点击按编号排序">
                编号{sortArrow('id')}
              </th>
              <th style={{ width: tab === 'stone' ? '28%' : '30%' }}>名称</th>
              <th style={{ width: '11%', cursor: 'pointer' }} onClick={() => toggleSort('level')} title="点击按等级排序">
                等级{sortArrow('level')}
              </th>
              <th style={{ width: '14%', cursor: 'pointer' }} onClick={() => toggleSort('num')} title="点击按数量排序">
                数量{sortArrow('num')}
              </th>
              {tab === 'stone' ? (
                <>
                  <th style={{ width: '17%' }}>深度 / 海域</th>
                  <th style={{ width: '20%' }}>说明</th>
                </>
              ) : (
                <>
                  <th style={{ width: '12%', cursor: 'pointer' }} onClick={() => toggleSort('price')} title="点击按单价排序">
                    单价{sortArrow('price')}
                  </th>
                  <th style={{ width: '12%' }}>状态</th>
                  <th style={{ width: '11%', textAlign: 'right' }}>锁定</th>
                </>
              )}
            </tr>
          </thead>
          <tbody>
            {pager.pageItems.map((item) => {
              const isLocked = item.state === '已锁定';
              return (
                <tr key={`${tab}-${item.id}`} title={item.desc || undefined}>
                  <td className="mono">{item.id}</td>
                  <td style={{ fontWeight: 500, overflow: 'hidden', textOverflow: 'ellipsis' }}>
                    {item.name}
                    {tab === 'made' && item.desc && (
                      <span style={{ marginLeft: 8, fontSize: 11.5, fontWeight: 400, color: 'var(--text-tertiary)' }}>
                        {item.desc}
                      </span>
                    )}
                  </td>
                  <td className="tabular">Lv.{item.level ?? 0}</td>
                  <td className="tabular">{item.num.toLocaleString()}</td>
                  {tab === 'stone' ? (
                    <>
                      <td style={{ color: 'var(--text-secondary)' }}>{item.depth || '—'} · {item.area || '深海'}</td>
                      <td style={{ color: 'var(--text-tertiary)', overflow: 'hidden', textOverflow: 'ellipsis' }}>{item.desc || '—'}</td>
                    </>
                  ) : (
                    <>
                      <td className="tabular">{item.price > 0 ? item.price.toLocaleString() : '—'}</td>
                      <td>
                        <span className={`mac-pill ${isLocked ? 'mac-pill--resting' : 'mac-pill--working'}`}>
                          {item.state}
                        </span>
                      </td>
                      <td style={{ textAlign: 'right' }}>
                        <button
                          type="button"
                          className="mac-btn mac-btn--sm"
                          onClick={async () => {
                            try {
                              const r = await api.toggleStorageLock(id, tab, item.id, !isLocked);
                              setMsg(r.message);
                              await load(tab);
                            } catch (e) {
                              setMsg(`操作失败：${String(e)}`);
                            }
                          }}
                        >
                          <IconLock size={11} />
                          <span>{isLocked ? '解锁' : '锁定'}</span>
                        </button>
                      </td>
                    </>
                  )}
                </tr>
              );
            })}
            {filtered.length === 0 && (
              <tr>
                <td colSpan={tab === 'stone' ? 6 : 7} className="mac-empty-cell">
                  <EmptyState
                    icon={<IconArchive size={18} />}
                    title={loading ? `正在同步${TABS[tab]}库存…` : `暂无${TABS[tab]}库存`}
                    desc={`登录后由原版 CGI 实时拉取您的仓库「${TABS[tab]}」列表。`}
                  />
                </td>
              </tr>
            )}
          </tbody>
        </table>
      </div>
      <TablePager pagination={pager} />
    </div>
  );
}
