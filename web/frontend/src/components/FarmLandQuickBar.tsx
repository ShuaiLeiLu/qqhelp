import { useId, useState } from 'react';

export interface FarmLandQuickAction {
  action: 'show' | 'dig' | 'ripe';
  land?: number;
  confirmed?: boolean;
}

export interface FarmLandQuickResult {
  ok: boolean;
  summary: string;
  actions?: number;
}

export interface FarmLandQuickBarProps {
  accountId: number;
  landIds?: number[];
  disabled?: boolean;
  onExecute?: (input: FarmLandQuickAction) => Promise<FarmLandQuickResult>;
  onRefreshed?: () => void;
}

async function defaultExecute(accountId: number, input: FarmLandQuickAction): Promise<FarmLandQuickResult> {
  const res = await fetch(`/api/accounts/${accountId}/land-plant/panel`, {
    method: 'POST',
    headers: { 'Content-Type': 'application/json' },
    body: JSON.stringify({ ...input, time: false }),
  });
  const data = (await res.json().catch(() => ({}))) as { ok?: boolean; summary?: string; message?: string; actions?: number };
  return {
    ok: Boolean(res.ok && data.ok !== false),
    summary: String(data.summary ?? data.message ?? (res.ok ? '操作完成' : '请求失败')),
    actions: data.actions,
  };
}

export function FarmLandQuickBar({ accountId, landIds, disabled = false, onExecute, onRefreshed }: FarmLandQuickBarProps) {
  const selectId = useId();
  const [selectedLand, setSelectedLand] = useState<string>('all');
  const [pendingConfirm, setPendingConfirm] = useState<'dig' | 'ripe' | null>(null);
  const [busy, setBusy] = useState(false);
  const [statusMsg, setStatusMsg] = useState('');

  const plots = landIds && landIds.length > 0 ? landIds : Array.from({ length: 30 }, (_, i) => i + 1);
  const targetLand = selectedLand === 'all' ? undefined : Number(selectedLand);

  async function run(action: 'show' | 'dig' | 'ripe', confirmed = false) {
    if (busy || disabled) return;
    setBusy(true);
    setPendingConfirm(null);
    try {
      const payload: FarmLandQuickAction = {
        action,
        ...(targetLand !== undefined ? { land: targetLand } : {}),
        ...(action === 'dig' || action === 'ripe' ? { confirmed } : {}),
      };
      const result = await (onExecute ? onExecute(payload) : defaultExecute(accountId, payload));
      setStatusMsg(result.summary || (result.ok ? '操作已完成' : '操作未成功'));
      if (result.ok) onRefreshed?.();
    } catch (err) {
      setStatusMsg(err instanceof Error ? err.message : '操作异常');
    } finally {
      setBusy(false);
    }
  }

  return (
    <div
      className="farm-land-quick-bar"
      aria-label="菜地快捷操作栏"
      style={{ display: 'flex', flexWrap: 'wrap', alignItems: 'center', gap: 8, padding: '8px 12px' }}
    >
      <label htmlFor={selectId}>目标地块</label>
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
        <option value="all">全部菜地</option>
        {plots.map((id) => (
          <option key={id} value={String(id)}>{id} 号地</option>
        ))}
      </select>
      <button
        type="button"
        className="mac-btn mac-btn--sm"
        disabled={disabled || busy}
        onClick={() => void run('show')}
      >同步菜地</button>
      <button
        type="button"
        className="mac-btn mac-btn--sm"
        disabled={disabled || busy}
        onClick={() => setPendingConfirm('ripe')}
      >{targetLand ? `秒熟 #${targetLand}` : '一键秒熟'}</button>
      <button
        type="button"
        className="mac-btn mac-btn--sm mac-btn--danger"
        disabled={disabled || busy}
        onClick={() => setPendingConfirm('dig')}
      >{targetLand ? `铲除 #${targetLand}` : '一键铲除'}</button>

      {pendingConfirm && (
        <span role="group" aria-label="确认菜地操作" style={{ display: 'inline-flex', alignItems: 'center', gap: 6 }}>
          <span>确认执行{pendingConfirm === 'dig' ? '铲除' : '秒熟'}{targetLand ? `（第 ${targetLand} 号地）` : '（全部菜地）'}？</span>
          <button
            type="button"
            className="mac-btn mac-btn--sm"
            disabled={busy}
            onClick={() => setPendingConfirm(null)}
          >取消</button>
          <button
            type="button"
            className={`mac-btn mac-btn--sm ${pendingConfirm === 'dig' ? 'mac-btn--danger' : 'mac-btn--primary'}`}
            disabled={busy}
            onClick={() => void run(pendingConfirm, true)}
          >确认执行</button>
        </span>
      )}

      {statusMsg && (
        <span role="status" style={{ color: 'var(--text-secondary)', fontSize: 12 }}>
          {statusMsg}
        </span>
      )}
    </div>
  );
}
