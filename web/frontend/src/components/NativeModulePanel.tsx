import React, { useCallback, useEffect, useState } from 'react';
import { api, type NativeModuleId, type NativeModuleSnapshot, type Status } from '../api';
import { IconRefresh, IconSettings, IconSparkles } from './Icons';
import { EmptyState, TablePager, usePagination } from './MacControls';

export interface NativeQuickAction {
  label: string;
  actionId: string;
  primary?: boolean;
}

interface NativeModulePanelProps {
  id: number;
  module: NativeModuleId;
  title: string;
  subtitle?: string;
  quickActions: NativeQuickAction[];
  onOpenSettings?: () => void;
  onStatusUpdate?: (s: Status) => void;
  compactHeader?: boolean;
}

export function NativeModulePanel({
  id,
  module,
  title,
  subtitle,
  quickActions,
  onOpenSettings,
  onStatusUpdate,
  compactHeader = false,
}: NativeModulePanelProps) {
  const [snap, setSnap] = useState<NativeModuleSnapshot | null>(null);
  const [loading, setLoading] = useState(false);
  const [running, setRunning] = useState<string | null>(null);
  const [notice, setNotice] = useState('');

  const load = useCallback(async () => {
    setLoading(true);
    try {
      const r = await api.nativeModule(id, module);
      setSnap(r);
      if (!r.ok && r.message) setNotice(r.message);
    } catch (e) {
      setNotice(`同步${title}失败：${String(e)}`);
    } finally {
      setLoading(false);
    }
  }, [id, module, title]);

  useEffect(() => {
    void load();
  }, [load]);

  const runAct = async (actionId: string, label: string, payload?: Record<string, unknown>) => {
    setRunning(actionId);
    setNotice('');
    try {
      const r = await api.nativeAction(id, module, actionId, payload);
      if (r.snapshot) setSnap(r.snapshot);
      if (r.status) onStatusUpdate?.(r.status);
      setNotice(`${label}：${r.result.message}`);
    } catch (e) {
      setNotice(`${label}失败：${String(e)}`);
    } finally {
      setRunning(null);
    }
  };

  const rows = snap?.rows ?? [];
  const cols = snap?.columns ?? ['项目', '数据', '详情', '状态'];
  const pager = usePagination(rows, 20, `${module}|${id}`);

  return (
    <div style={{ display: 'flex', flexDirection: 'column', gap: 10, marginTop: compactHeader ? 12 : 0 }}>
      <div className="mac-subbar">
        <div style={{ display: 'flex', flexDirection: 'column', gap: 2 }}>
          <strong style={{ fontSize: compactHeader ? 13.5 : 14.5, color: 'var(--text-primary)' }}>{title}</strong>
          {subtitle && <span style={{ fontSize: 12, color: 'var(--text-tertiary)' }}>{subtitle}</span>}
        </div>
        <div className="mac-subbar-group" style={{ flexWrap: 'wrap' }}>
          {quickActions.map((qa) => (
            <button
              key={qa.actionId}
              type="button"
              className={`mac-btn mac-btn--sm ${qa.primary ? 'mac-btn--primary' : ''}`}
              disabled={running !== null || loading}
              onClick={() => void runAct(qa.actionId, qa.label)}
            >
              <span>{running === qa.actionId ? '执行中…' : qa.label}</span>
            </button>
          ))}
          <button
            type="button"
            className="mac-btn mac-btn--sm"
            disabled={loading || running !== null}
            onClick={() => void load()}
          >
            <IconRefresh size={12} />
            <span>{loading ? '同步中…' : '刷新'}</span>
          </button>
          {onOpenSettings && (
            <button type="button" className="mac-btn mac-btn--sm" onClick={onOpenSettings}>
              <IconSettings size={12} />
              <span>策略设置</span>
            </button>
          )}
        </div>
      </div>

      {notice && (
        <div className="mac-notice mac-notice--info">
          <span>{notice}</span>
          <button type="button" className="mac-btn mac-btn--ghost mac-btn--sm" onClick={() => setNotice('')}>
            关闭
          </button>
        </div>
      )}

      {snap && snap.metrics.length > 0 && (
        <div className="mac-metric-ribbon">
          {snap.metrics.map((m) => (
            <div key={m.label} className="mac-metric-cell">
              <span className="mac-metric-label">{m.label}</span>
              <span
                className={`mac-metric-value ${
                  m.tone === 'green'
                    ? 'mac-metric-value--green'
                    : m.tone === 'orange'
                      ? 'mac-metric-value--orange'
                      : m.tone === 'accent'
                        ? 'mac-metric-value--accent'
                        : ''
                }`}
              >
                {m.value}
              </span>
            </div>
          ))}
        </div>
      )}

      <div className="mac-table-wrap">
        <table className="mac-table mac-table--compact" style={{ tableLayout: 'fixed' }}>
          <thead>
            <tr>
              <th style={{ width: '26%' }}>{cols[0]}</th>
              <th style={{ width: '20%' }}>{cols[1]}</th>
              <th style={{ width: '30%' }}>{cols[2]}</th>
              <th style={{ width: '14%' }}>{cols[3]}</th>
              <th style={{ width: '10%', textAlign: 'right' }}>操作</th>
            </tr>
          </thead>
          <tbody>
            {pager.pageItems.map((row) => (
              <tr key={row.id}>
                <td style={{ fontWeight: 500, overflow: 'hidden', textOverflow: 'ellipsis' }}>{row.name}</td>
                <td className="tabular">{row.col1}</td>
                <td style={{ color: 'var(--text-secondary)', overflow: 'hidden', textOverflow: 'ellipsis' }}>{row.col2}</td>
                <td>
                  <span className="mac-pill">{row.status}</span>
                </td>
                <td style={{ textAlign: 'right' }}>
                  {row.action ? (
                    <button
                      type="button"
                      className="mac-btn mac-btn--sm"
                      disabled={running !== null}
                      onClick={() => void runAct(row.action!.actionId, row.action!.label, row.action!.payload)}
                    >
                      {running === row.action.actionId ? '…' : row.action.label}
                    </button>
                  ) : (
                    <span style={{ color: 'var(--text-quaternary)', fontSize: 12 }}>—</span>
                  )}
                </td>
              </tr>
            ))}
            {rows.length === 0 && (
              <tr>
                <td colSpan={5} className="mac-empty-cell">
                  <EmptyState
                    icon={<IconSparkles size={18} />}
                    title={loading ? `正在同步${title}数据…` : `暂无${title}数据`}
                    desc="点击上方「刷新」同步官方实时状态，或直接点击快捷按钮执行对应操作。"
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
