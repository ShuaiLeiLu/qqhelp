import { useId, useState } from 'react';

export interface TimeFarmQuickAction {
  action: 'refresh' | 'harvest' | 'dig' | 'ripen' | 'score' | 'steal';
  landId?: number;
  confirmed?: boolean;
}

export interface TimeFarmQuickStatus {
  running: boolean;
  panelBusy: boolean;
  now: number;
  lands: Array<{ landId: number; seedName: string; state: string; ripeIn?: number | null }>;
  logs: Array<{ ts: number; text: string }>;
  steal?: { running: boolean; lastRunAt: number; summary: string };
}

export interface TimeFarmQuickBarProps {
  accountId: number;
  status?: TimeFarmQuickStatus | null;
  disabled?: boolean;
  onAction?: (input: TimeFarmQuickAction) => Promise<{ ok: boolean; summary: string }>;
  onYardSync?: () => Promise<{ ok: boolean; message?: string }>;
}

async function defaultTimeAction(accountId: number, input: TimeFarmQuickAction): Promise<{ ok: boolean; summary: string }> {
  const res = await fetch(`/api/accounts/${accountId}/time-farm/action`, {
    method: 'POST',
    headers: { 'Content-Type': 'application/json' },
    body: JSON.stringify(input),
  });
  const data = (await res.json().catch(() => ({}))) as {
    ok?: boolean;
    message?: string;
    result?: { ok?: boolean; summary?: string };
  };
  const ok = Boolean(res.ok && (data.result ? data.result.ok !== false : data.ok !== false));
  const summary = String(data.result?.summary ?? data.message ?? (ok ? '操作已提交' : '请求失败'));
  return { ok, summary };
}

async function defaultYardSync(accountId: number): Promise<{ ok: boolean; message?: string }> {
  const res = await fetch(`/api/accounts/${accountId}/timeyard`);
  const data = (await res.json().catch(() => ({}))) as { ok?: boolean; silver?: number; level?: number; message?: string };
  return {
    ok: Boolean(res.ok && data.ok !== false),
    message: data.ok ? `小院 Lv.${data.level ?? 0} · 银子 ${data.silver ?? 0}` : (data.message || '同步小院失败'),
  };
}

export function TimeFarmQuickBar({ accountId, status, disabled = false, onAction, onYardSync }: TimeFarmQuickBarProps) {
  const selectId = useId();
  const [selectedLand, setSelectedLand] = useState<string>('all');
  const [pendingConfirm, setPendingConfirm] = useState<'dig' | 'ripen' | null>(null);
  const [showOverview, setShowOverview] = useState(false);
  const [busy, setBusy] = useState(false);
  const [notice, setNotice] = useState('');

  const landIds = status?.lands?.length
    ? status.lands.map((l) => l.landId)
    : Array.from({ length: 30 }, (_, i) => i + 1);
  const landId = selectedLand === 'all' ? undefined : Number(selectedLand);

  async function runAction(action: TimeFarmQuickAction['action'], confirmed = false) {
    if (busy || disabled) return;
    setBusy(true);
    setPendingConfirm(null);
    try {
      const payload: TimeFarmQuickAction = {
        action,
        ...(landId !== undefined && (action === 'dig' || action === 'ripen') ? { landId } : {}),
        ...(action === 'dig' || action === 'ripen' ? { confirmed } : {}),
      };
      const res = await (onAction ? onAction(payload) : defaultTimeAction(accountId, payload));
      setNotice(res.summary || (res.ok ? '执行完成' : '执行未成功'));
    } catch (err) {
      setNotice(err instanceof Error ? err.message : '操作异常');
    } finally {
      setBusy(false);
    }
  }

  async function runYard() {
    if (busy || disabled) return;
    setBusy(true);
    try {
      const res = await (onYardSync ? onYardSync() : defaultYardSync(accountId));
      setNotice(res.message || (res.ok ? '时光小院已同步' : '同步失败'));
    } catch (err) {
      setNotice(err instanceof Error ? err.message : '小院同步异常');
    } finally {
      setBusy(false);
    }
  }

  return (
    <section className="time-farm-quick-bar" aria-label="时光农地与节气操作条" style={{ display: 'grid', gap: 8, padding: '8px 12px' }}>
      <div style={{ display: 'flex', flexWrap: 'wrap', alignItems: 'center', gap: 8 }}>
        <button type="button" className="mac-btn mac-btn--sm" disabled={disabled || busy} onClick={() => void runAction('refresh')}>
          同步时光地
        </button>
        <button type="button" className="mac-btn mac-btn--sm" disabled={disabled || busy} onClick={() => void runAction('harvest')}>
          巡检收种
        </button>
        <button type="button" className="mac-btn mac-btn--sm" disabled={disabled || busy} onClick={() => void runYard()}>
          同步小院
        </button>
        <button type="button" className="mac-btn mac-btn--sm" disabled={disabled || busy} onClick={() => void runAction('score')}>
          节气控分
        </button>
        <button type="button" className="mac-btn mac-btn--sm" disabled={disabled || busy} onClick={() => void runAction('steal')}>
          偷节气种子
        </button>
        <label htmlFor={selectId}>时光地号</label>
        <select
          id={selectId}
          className="mac-select"
          value={selectedLand}
          disabled={disabled || busy}
          onChange={(e) => {
            setSelectedLand(e.target.value);
            setPendingConfirm(null);
          }}
        >
          <option value="all">全部时光地</option>
          {landIds.map((id) => (
            <option key={id} value={String(id)}>{id} 号地</option>
          ))}
        </select>
        <button type="button" className="mac-btn mac-btn--sm" disabled={disabled || busy} onClick={() => setPendingConfirm('ripen')}>
          {landId ? `秒熟 #${landId}` : '一键秒熟'}
        </button>
        <button type="button" className="mac-btn mac-btn--sm mac-btn--danger" disabled={disabled || busy} onClick={() => setPendingConfirm('dig')}>
          {landId ? `铲除 #${landId}` : '一键铲除'}
        </button>
        <button
          type="button"
          className="mac-btn mac-btn--sm"
          aria-expanded={showOverview}
          onClick={() => setShowOverview((v) => !v)}
        >{showOverview ? '收起节气概览' : '展开节气概览'}</button>
      </div>

      {pendingConfirm && (
        <div role="group" aria-label="确认时光农地操作" style={{ display: 'flex', alignItems: 'center', gap: 8 }}>
          <span>确认对{landId ? `第 ${landId} 号时光地` : '全部时光地'}执行{pendingConfirm === 'dig' ? '铲除' : '秒熟'}？</span>
          <button type="button" className="mac-btn mac-btn--sm" disabled={busy} onClick={() => setPendingConfirm(null)}>
            取消
          </button>
          <button
            type="button"
            className={`mac-btn mac-btn--sm ${pendingConfirm === 'dig' ? 'mac-btn--danger' : 'mac-btn--primary'}`}
            disabled={busy}
            onClick={() => void runAction(pendingConfirm, true)}
          >确认执行</button>
        </div>
      )}

      {notice && (
        <div role="status" style={{ color: 'var(--text-secondary)', fontSize: 12 }}>
          {notice}
        </div>
      )}

      {showOverview && (
        <div style={{ display: 'grid', gap: 4, fontSize: 12, padding: '6px 8px', borderTop: '1px solid var(--border-subtle)' }}>
          <div>时光地数量：{status?.lands?.length ?? 0} 块 · 状态：{status?.running ? '巡检中' : '待机'}</div>
          <div>好友偷节气种子：{status?.steal?.summary || '暂无今日记录'}</div>
          {status?.logs && status.logs.length > 0 && (
            <ul style={{ margin: 0, paddingLeft: 16 }}>
              {status.logs.slice(0, 5).map((entry, idx) => (
                <li key={`${entry.ts}-${idx}`}>{entry.text}</li>
              ))}
            </ul>
          )}
        </div>
      )}
    </section>
  );
}
