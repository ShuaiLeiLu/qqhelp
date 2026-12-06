import React, { useEffect, useState } from 'react';
import { api } from '../api';
import { IconChevron, IconStore } from './Icons';
import { EmptyState, SearchField } from './MacControls';

interface ShopViewProps {
  id: number;
}

export function ShopView({ id }: ShopViewProps) {
  const [data, setData] = useState<{ total: number; page: number; rows: Array<Record<string, unknown>> } | null>(null);
  const [page, setPage] = useState(0);
  const [q, setQ] = useState('');
  const [num, setNum] = useState(1);
  const [msg, setMsg] = useState('');
  const [loading, setLoading] = useState(false);

  const pageSize = 50;

  useEffect(() => {
    let alive = true;
    setLoading(true);
    api
      .shop(id, page, pageSize)
      .then((r) => {
        if (alive) setData(r);
      })
      .catch((e) => {
        if (alive) setMsg(String(e));
      })
      .finally(() => {
        if (alive) setLoading(false);
      });
    return () => {
      alive = false;
    };
  }, [id, page]);

  const rows = (data?.rows ?? []).filter((row) => {
    if (!q) return true;
    const s = String(row.id ?? '') + String(row.name ?? '');
    return s.toLowerCase().includes(q.toLowerCase());
  });

  const totalPages = Math.max(1, Math.ceil((data?.total ?? 0) / pageSize));

  const buy = async (seedId: number) => {
    try {
      const res = await api.buy(id, seedId, num);
      setMsg(res.message);
    } catch (e) {
      setMsg(String(e));
    }
  };

  return (
    <div className="mac-stage-scroll">
      <div className="mac-subbar">
        <div className="mac-subbar-group">
          <SearchField
            value={q}
            onChange={setQ}
            placeholder="搜索编号 / 种子名称…"
            style={{ width: 220 }}
          />
          <label
            style={{
              display: 'inline-flex',
              alignItems: 'center',
              gap: 6,
              fontSize: 12.5,
              color: 'var(--text-secondary)',
            }}
          >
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
          <span className="mac-pill mac-pill--accent tabular">共 {data?.total ?? 0} 种作物</span>
        </div>
      </div>

      {msg && (
        <div className="mac-notice">
          <span>{msg}</span>
          <button type="button" className="mac-btn mac-btn--ghost mac-btn--sm" onClick={() => setMsg('')}>
            关闭
          </button>
        </div>
      )}

      <div className="mac-table-wrap">
        <table className="mac-table">
          <thead>
            <tr>
              <th style={{ width: 82 }}>编号</th>
              <th>名称</th>
              <th style={{ width: 96 }}>购价</th>
              <th style={{ width: 96 }}>售价</th>
              <th style={{ width: 90 }}>产量</th>
              <th style={{ width: 90 }}>经验</th>
              <th style={{ width: 88, textAlign: 'right' }}>操作</th>
            </tr>
          </thead>
          <tbody>
            {rows.map((row) => (
              <tr key={String(row.id)}>
                <td className="mono">{String(row.id ?? '')}</td>
                <td style={{ fontWeight: 500 }}>{String(row.name ?? '') || '—'}</td>
                <td className="tabular">{String(row.seedPrice ?? '—')}</td>
                <td className="tabular">{String(row.sellPrice ?? '—')}</td>
                <td className="tabular">{String(row.output ?? '—')}</td>
                <td className="tabular">{String(row.harvestExp ?? '—')}</td>
                <td style={{ textAlign: 'right' }}>
                  <button
                    type="button"
                    className="mac-btn mac-btn--sm mac-btn--primary"
                    onClick={() => void buy(Number(row.id))}
                  >
                    购买
                  </button>
                </td>
              </tr>
            ))}
            {rows.length === 0 && (
              <tr>
                <td colSpan={7} className="mac-empty-cell">
                  <EmptyState
                    icon={<IconStore size={18} />}
                    title={loading ? '正在加载商店目录…' : '暂无匹配种子'}
                    desc={loading ? '请稍候，正在读取官方作物目录。' : '尝试清空搜索框或翻页查看其他种子。'}
                  />
                </td>
              </tr>
            )}
          </tbody>
        </table>
      </div>

      <div className="mac-pager">
        <span style={{ fontSize: 12, color: 'var(--text-tertiary)' }} className="tabular">
          第 {page + 1} / {totalPages} 页 · 本页显示 {rows.length} 条
        </span>
        <div className="mac-subbar-group">
          <button
            type="button"
            className="mac-btn"
            disabled={page <= 0}
            onClick={() => setPage((p) => Math.max(0, p - 1))}
          >
            <IconChevron dir="left" size={13} />
            <span>上一页</span>
          </button>
          <button
            type="button"
            className="mac-btn"
            disabled={page + 1 >= totalPages}
            onClick={() => setPage((p) => p + 1)}
          >
            <span>下一页</span>
            <IconChevron dir="right" size={13} />
          </button>
        </div>
      </div>
    </div>
  );
}
