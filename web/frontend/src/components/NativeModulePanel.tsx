import { SubmarineSkills } from './SubmarineSkills';
import React, { useCallback, useEffect, useLayoutEffect, useRef, useState } from 'react';
import { api, type NativeModuleId, type NativeModuleSnapshot, type Status } from '../api';
import { GemPanel, type GemPanelReader } from './GemPanel';
import { IconRefresh, IconSettings, IconSparkles } from './Icons';
import { EmptyState, TablePager, usePagination } from './MacControls';

export interface NativeQuickAction {
  label: string;
  actionId: string;
  primary?: boolean;
}

export interface NativeAutoToggle {
  enabled: boolean;
  label?: string;
  onToggle: (next: boolean) => Promise<void> | void;
}

interface NativeModulePanelProps {
  id: number;
  module: NativeModuleId;
  title: string;
  subtitle?: string;
  quickActions: NativeQuickAction[];
  autoToggle?: NativeAutoToggle;
  onOpenSettings?: () => void;
  onStatusUpdate?: (s: Status) => void;
  compactHeader?: boolean;
}

export function NativeModulePanel(props: NativeModulePanelProps) {
  return <NativeModuleSession key={props.id + '/' + props.module} {...props} />;
}

function NativeModuleSession({
  id,
  module,
  title,
  subtitle,
  quickActions,
  autoToggle,
  onOpenSettings,
  onStatusUpdate,
  compactHeader = false,
}: NativeModulePanelProps) {
  const [snap, setSnap] = useState<NativeModuleSnapshot | null>(null);
  const [installShips, setInstallShips] = useState<NativeModuleSnapshot['rows']>([]);

  const [loading, setLoading] = useState(false);
  const [toggling, setToggling] = useState(false);
  const [pending, setPending] = useState<{ actionId: string }[]>([]);
  const running = pending.at(-1)?.actionId ?? null;
  const gemReader = useRef<GemPanelReader | null>(null);
  const skillInFlight = useRef(false);
  const mounted = useRef(false);
  useLayoutEffect(() => {
    mounted.current = true;
    return () => { mounted.current = false; };
  }, []);
  const [notice, setNotice] = useState('');
  const [submarineReadError, setSubmarineReadError] = useState('');

  const showSnapshot = useCallback((snapshot: NativeModuleSnapshot) => {
    setSnap(snapshot);
    if (module === 'deepsea') {
      if (snapshot.explorationErrorRow) {
        setInstallShips([]);
        setSubmarineReadError('');
      } else if (!snapshot.ok) setSubmarineReadError(snapshot.message || '获取深海探险面板信息失败!');
      else {
        const hasBaseRows = (snapshot.exploration?.length ?? snapshot.metrics.length) > 0;
        setInstallShips(hasBaseRows ? snapshot.rows.filter(row => row.id.startsWith('sub-')) : []);
        setSubmarineReadError(hasBaseRows ? '' : '还未同步数据, 稍后再刷新试试!');
      }
    }
  }, [module]);

  const load = useCallback(async () => {
    setLoading(true);
    try {
      const r = await api.nativeModule(id, module);
      showSnapshot(r);
      if (module !== 'deepsea' && !r.ok && r.message) setNotice(r.message);
    } catch (e) {
      if (module === 'deepsea') {
        const detail = typeof e === 'object' && e && 'errmsg' in e ? e.errmsg : undefined;
        setSubmarineReadError(typeof e === 'string' ? e : String(detail || '面板数据加载失败'));
      } else setNotice(`同步${title}失败：${String(e)}`);
    } finally {
      setLoading(false);
    }
  }, [id, module, title, showSnapshot]);

  useEffect(() => {
    void load();
  }, [load]);

  const runAct = async (actionId: string, label: string, payload?: Record<string, unknown>) => {
    const submarineSkill = module === 'deepsea' && actionId.startsWith('skill_');
    let refreshAfterAction = submarineSkill;
    if (submarineSkill && skillInFlight.current) return;
    if (submarineSkill) skillInFlight.current = true;
    const reader = actionId.startsWith('gem_') ? gemReader.current : null;
    const request = { actionId };
    setPending(previous => [...previous, request]);
    setNotice('');
    try {
      const r = await api.nativeAction(id, module, actionId, payload, submarineSkill);
      if (!mounted.current) return;
      reader?.showResult(actionId,payload,r.result.ok,r.result.message);
      reader?.refresh();
      if (r.snapshot) {
        showSnapshot(r.snapshot);
        refreshAfterAction = false;
      }
      if (r.status && mounted.current) onStatusUpdate?.(r.status);
      if (!reader) setNotice(submarineSkill ? r.result.message || (r.result.ok ? '操作成功' : '操作失败') : `${label}：${r.result.message}`);
    } catch (e) {
      if (!mounted.current) return;
      reader?.disconnected();
      if (submarineSkill) {
        setNotice('操作失败: ' + (typeof e === 'string' ? e : e instanceof Error ? e.message : '未知错误'));
      } else if (!reader) setNotice(`${label}失败：${String(e)}`);
    } finally {
      if (submarineSkill) skillInFlight.current = false;
      setPending(previous => previous.filter(item => item !== request));
    }
    if (refreshAfterAction && mounted.current) void load();
  };

  const visible = module === 'deepsea' && (loading || submarineReadError) ? undefined : snap;
  const rows = (visible?.rows ?? []).filter(row => module !== 'mp_gem_yanling' || !row.id.startsWith('gem-'));
  const metrics = (visible?.metrics ?? []).filter(item => module !== 'mp_gem_yanling' || !item.label.includes('宝石'));
  const cols = snap?.columns ?? ['项目', '数据', '详情', '状态'];
  const tableRows = module === 'deepsea' ? rows.filter(row => row.id.startsWith('sub-')) : rows;
  const pager = usePagination(tableRows, 20, `${module}|${id}`);
  const voyageTable = module === 'deepsea' && tableRows.length > 0 && tableRows.every(row => row.voyage);

  return (
    <div style={{ display: 'flex', flexDirection: 'column', gap: 10, marginTop: compactHeader ? 12 : 0 }}>
      <div className="mac-subbar">
        <div style={{ display: 'flex', flexDirection: 'column', gap: 2 }}>
          <strong style={{ fontSize: compactHeader ? 13.5 : 14.5, color: 'var(--text-primary)' }}>{title}</strong>
          {subtitle && <span style={{ fontSize: 12, color: 'var(--text-tertiary)' }}>{subtitle}</span>}
        </div>
        <div className="mac-subbar-group" style={{ flexWrap: 'wrap' }}>
          {autoToggle && (
            <button
              type="button"
              className={`mac-pill ${autoToggle.enabled ? 'mac-pill--green' : 'mac-pill--muted'}`}
              aria-pressed={autoToggle.enabled}
              disabled={toggling}
              style={{
                border: 'none',
                fontWeight: 600,
                padding: '4px 10px',
                cursor: toggling ? 'wait' : 'pointer',
              }}
              title={autoToggle.enabled ? '后台已自动定时托管，点击可暂停' : '已暂停，点击恢复自动托管'}
              onClick={() => {
                if (toggling) return;
                setToggling(true);
                Promise.resolve(autoToggle.onToggle(!autoToggle.enabled))
                  .then(() => {
                    setNotice(
                      !autoToggle.enabled
                        ? `${autoToggle.label ?? '自动托管'}已恢复自动运行`
                        : `${autoToggle.label ?? '自动托管'}已暂停`,
                    );
                  })
                  .finally(() => setToggling(false));
              }}
            >
              ● {autoToggle.enabled ? '后台自动托管中' : '自动托管已暂停（点此恢复）'}
            </button>
          )}
          {quickActions.map((qa) => (
            <button
              key={qa.actionId}
              type="button"
              className={`mac-btn mac-btn--sm ${qa.primary ? 'mac-btn--primary' : ''}`}
              disabled={qa.actionId !== 'gem_sync' && (running !== null || loading)}
              onClick={() => void runAct(qa.actionId, qa.label)}
            >
              <span>{running === qa.actionId ? '执行中…' : qa.label}</span>
            </button>
          ))}
          <button
            type="button"
            className="mac-btn mac-btn--sm"
            disabled={module !== 'deepsea' && (loading || running !== null)}
            onClick={() => {
              const reader = gemReader.current;
              void load().then(() => reader?.refresh());
            }}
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

      {module === 'mp_gem_yanling' && <GemPanel key={id} id={id} reader={gemReader} run={runAct} />}
      {notice && (
        <div className="mac-notice mac-notice--info">
          <span>{notice}</span>
          <button type="button" className="mac-btn mac-btn--ghost mac-btn--sm" onClick={() => setNotice('')}>
            关闭
          </button>
        </div>
      )}

      {module === 'deepsea' && visible?.explorationErrorRow ? (
        <div className="mac-table-wrap">
          <table className="mac-table mac-table--compact"><caption className="mac-table-caption">深海探险</caption>
            <tbody><tr><td>{visible.explorationErrorRow}</td></tr></tbody>
          </table>
        </div>
      ) : module === 'deepsea' && visible?.exploration ? (
        <div className="mac-table-wrap">
          <table className="mac-table mac-table--compact"><caption className="mac-table-caption">深海探险</caption>
            <tbody>{visible.exploration.map(([label,value,secondLabel,secondValue]) => <tr key={label}>
              <td>{label}</td><td>{value}</td><td>{secondLabel}</td><td>{secondValue}</td>
            </tr>)}</tbody>
          </table>
        </div>
      ) : metrics.length > 0 && (
        <div className="mac-metric-ribbon">
          {metrics.map((m) => (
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

      {module === 'deepsea' && (loading || submarineReadError) && (
        <div
          className={submarineReadError && !loading ? 'mac-notice mac-notice--danger' : 'mac-notice mac-notice--info'}
          role="status"
        >
          {loading ? '正在同步深海数据…' : submarineReadError}
        </div>
      )}
      {voyageTable ? <div className="mac-table-wrap">
        <table className="mac-table mac-table--compact">
          <caption className="mac-table-caption">我的潜艇</caption>
          <thead><tr>{['编号','潜艇','经验等级','状态','剩余工作时间','信息','技能'].map(label => <th key={label}>{label}</th>)}</tr></thead>
          <tbody>{tableRows.map(row => {
            const voyage = row.voyage!;
            return <tr key={row.id}><td>{voyage.index}</td><td>{row.shipName}</td><td>{voyage.level}</td>
              <td>{voyage.status}</td><td>{voyage.remaining}</td><td>{voyage.info}</td><td>{voyage.skills}</td></tr>;
          })}</tbody>
        </table>
      </div> : (module !== 'deepsea' || tableRows.length > 0) && <div className="mac-table-wrap">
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
                    <div style={{ display: 'flex', flexWrap: 'wrap', gap: 4, justifyContent: 'flex-end' }}>
                      {[row.action, row.secondaryAction].map(act => act && (
                        <button
                          key={act.actionId}
                          type="button"
                          className="mac-btn mac-btn--sm"
                          disabled={running !== null || act.disabled}
                          onClick={() => void runAct(act.actionId, act.label, act.payload)}
                        >
                          {running === act.actionId ? '…' : act.label}
                        </button>
                      ))}
                    </div>
                  ) : (
                    <span style={{ color: 'var(--text-quaternary)', fontSize: 12 }}>—</span>
                  )}
                </td>
              </tr>
            ))}
            {tableRows.length === 0 && (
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
      </div>}
      {!voyageTable && <TablePager pagination={pager} />}
      {module === 'deepsea' && <SubmarineSkills key={id} rows={rows} ships={installShips} busy={running !== null} run={runAct} />}
    </div>
  );
}
