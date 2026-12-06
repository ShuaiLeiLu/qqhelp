import React, { useEffect, useState } from 'react';
import { api } from '../api';
import { IconX } from './Icons';
import { SearchField, TablePager, usePagination } from './MacControls';

interface ItemPickerModalProps {
  open: boolean;
  kind: 'crops' | 'animals';
  title: string;
  currentValue: string;
  onSelect: (pickedText: string) => void;
  onClose: () => void;
}

export function ItemPickerModal({
  open,
  kind,
  title,
  currentValue,
  onSelect,
  onClose,
}: ItemPickerModalProps) {
  const [q, setQ] = useState('');
  const [items, setItems] = useState<Array<{ id: number; name: string; level: number; extra: string }>>([]);
  const [total, setTotal] = useState(0);
  const [selected, setSelected] = useState<Set<string>>(new Set());

  useEffect(() => {
    if (!open) return;
    const init = new Set(
      String(currentValue || '')
        .split(/[/,;\s|]+/)
        .map((s) => s.trim())
        .filter(Boolean),
    );
    setSelected(init);
  }, [open, currentValue]);

  useEffect(() => {
    if (!open) return;
    let alive = true;
    const t = window.setTimeout(() => {
      void api.gamedataList(kind, q, 5000).then((r) => {
        if (!alive) return;
        setItems(r.items);
        setTotal(r.total);
      }).catch(() => { /* ignore */ });
    }, 150);
    return () => {
      alive = false;
      window.clearTimeout(t);
    };
  }, [open, kind, q]);

  const pager = usePagination(items, 20, `${kind}|${q}|${open ? 1 : 0}`);

  if (!open) return null;

  const toggle = (token: string) => {
    setSelected((prev) => {
      const next = new Set(prev);
      if (next.has(token)) next.delete(token);
      else next.add(token);
      return next;
    });
  };

  return (
    <div
      role="dialog"
      aria-modal="true"
      aria-label={title}
      onClick={onClose}
      style={{
        position: 'fixed',
        inset: 0,
        zIndex: 85,
        background: 'rgba(15, 23, 42, 0.45)',
        backdropFilter: 'blur(4px)',
        display: 'flex',
        alignItems: 'center',
        justifyContent: 'center',
        padding: 20,
      }}
    >
      <div
        className="mac-card"
        onClick={(e) => e.stopPropagation()}
        style={{
          width: 'min(680px, 94vw)',
          maxHeight: '82vh',
          display: 'flex',
          flexDirection: 'column',
          overflow: 'hidden',
          padding: 0,
        }}
      >
        <div
          style={{
            display: 'flex',
            alignItems: 'center',
            justifyContent: 'space-between',
            padding: '12px 16px',
            borderBottom: '1px solid var(--border-subtle)',
          }}
        >
          <div>
            <div style={{ fontWeight: 600, fontSize: 14.5 }}>{title}</div>
            <div style={{ fontSize: 12, color: 'var(--text-tertiary)' }}>
              全量图鉴共 {total} 项 · 已勾选 {selected.size} 项（可按名称或编号检索）
            </div>
          </div>
          <button type="button" className="mac-btn mac-btn--ghost mac-btn--icon" onClick={onClose} aria-label="关闭">
            <IconX size={14} />
          </button>
        </div>

        <div style={{ padding: '10px 16px', borderBottom: '1px solid var(--border-subtle)', display: 'flex', gap: 8 }}>
          <SearchField value={q} onChange={setQ} placeholder={kind === 'crops' ? '搜索作物名称或 ID…' : '搜索动物名称或 ID…'} style={{ flex: 1 }} />
          <button type="button" className="mac-btn mac-btn--sm" onClick={() => setSelected(new Set())}>
            清空已选
          </button>
        </div>

        <div style={{ overflowY: 'auto', flex: 1, padding: '8px 16px' }}>
          <table className="mac-table mac-table--compact" style={{ tableLayout: 'fixed' }}>
            <thead>
              <tr>
                <th style={{ width: '12%' }}>选择</th>
                <th style={{ width: '16%' }}>编号</th>
                <th style={{ width: '38%' }}>名称</th>
                <th style={{ width: '14%' }}>等级</th>
                <th style={{ width: '20%' }}>属性</th>
              </tr>
            </thead>
            <tbody>
              {pager.pageItems.map((it) => {
                const tok = String(it.id);
                const checked = selected.has(tok) || selected.has(it.name);
                return (
                  <tr key={it.id} onClick={() => toggle(tok)} style={{ cursor: 'pointer' }}>
                    <td>
                      <input type="checkbox" checked={checked} onChange={() => toggle(tok)} onClick={(e) => e.stopPropagation()} />
                    </td>
                    <td className="mono">{it.id}</td>
                    <td style={{ fontWeight: 500 }}>{it.name}</td>
                    <td className="tabular">Lv.{it.level}</td>
                    <td style={{ color: 'var(--text-tertiary)' }}>{it.extra}</td>
                  </tr>
                );
              })}
            </tbody>
          </table>
          <TablePager pagination={pager} compact />
        </div>

        <div
          style={{
            display: 'flex',
            alignItems: 'center',
            justifyContent: 'space-between',
            padding: '10px 16px',
            borderTop: '1px solid var(--border-subtle)',
          }}
        >
          <span style={{ fontSize: 12, color: 'var(--text-tertiary)', overflow: 'hidden', textOverflow: 'ellipsis', whiteSpace: 'nowrap', maxWidth: '65%' }}>
            预览：{[...selected].join('/') || '未选择'}
          </span>
          <div style={{ display: 'flex', gap: 8 }}>
            <button type="button" className="mac-btn mac-btn--sm" onClick={onClose}>取消</button>
            <button
              type="button"
              className="mac-btn mac-btn--primary mac-btn--sm"
              onClick={() => {
                onSelect([...selected].join('/'));
                onClose();
              }}
            >
              确认写入
            </button>
          </div>
        </div>
      </div>
    </div>
  );
}
