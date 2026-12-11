import React, { useEffect, useMemo, useRef, useState } from 'react';
import { api, type LogLine } from '../api';
import { IconChevron, IconTerminal, IconTrash } from './Icons';
import { SearchField, SegmentedControl } from './MacControls';
import { DesktopLogDialog } from './DesktopLogDialog';

interface ConsoleDrawerProps {
  accountId: number;
}

type ChannelFilter = 'all' | 'farm' | 'ranch' | 'system';

const CHANNEL_LABELS: Record<string, string> = {
  farm: '农场',
  ranch: '牧场',
  system: '系统',
};

function formatLogTime(ts: string): string {
  const d = new Date(ts);
  if (!Number.isNaN(d.getTime())) {
    return d.toLocaleTimeString('zh-CN', { hour12: false });
  }
  return ts.slice(11, 19) || '--:--:--';
}

export function ConsoleDrawer({ accountId }: ConsoleDrawerProps) {
  const linesRef = useRef<LogLine[]>([]);
  const [lines, setLines] = useState<LogLine[]>([]);
  const [channel, setChannel] = useState<ChannelFilter>('all');
  const [query, setQuery] = useState('');
  const [drawerState, setDrawerState] = useState<'normal' | 'expanded' | 'collapsed'>('normal');
  const [desktopAccount, setDesktopAccount] = useState<number>();
  const bodyRef = useRef<HTMLDivElement>(null);

  useEffect(() => {
    let alive = true;
    linesRef.current = [];
    setLines([]);
    (async () => {
      const h = await api
        .logHistory(accountId, 200)
        .catch(() => ({ rows: [] as Array<{ id: number; channel: string; ts: string; text: string }> }));
      const hist: LogLine[] = h.rows.map((r) => ({
        id: -r.id,
        accountId,
        channel: r.channel,
        ts: r.ts,
        text: r.text.replace(/^\[[^\]]+\]\s*/, ''),
      }));
      const r = await api.log(accountId, 0).catch(() => ({ lines: [] as LogLine[], lastId: 0 }));
      if (alive) {
        linesRef.current = [...hist, ...r.lines];
        setLines(linesRef.current);
      }
    })();

    const unsub = api.events(accountId, (l) => {
      linesRef.current = [...linesRef.current.slice(-800), l];
      setLines(linesRef.current);
    });
    return () => {
      alive = false;
      unsub();
    };
  }, [accountId]);

  const filtered = useMemo(() => {
    return lines.filter((l) => {
      if (channel !== 'all' && l.channel !== channel) return false;
      if (query && !l.text.toLowerCase().includes(query.toLowerCase())) return false;
      return true;
    });
  }, [lines, channel, query]);

  useEffect(() => {
    if (bodyRef.current && drawerState !== 'collapsed') {
      bodyRef.current.scrollTop = bodyRef.current.scrollHeight;
    }
  }, [filtered, drawerState]);

  const cycleExpand = () => {
    setDrawerState((s) => (s === 'expanded' ? 'normal' : 'expanded'));
  };

  return (
    <section
      className={`mac-console ${
        drawerState === 'expanded'
          ? 'is-expanded'
          : drawerState === 'collapsed'
            ? 'is-collapsed'
            : ''
      }`}
      aria-label="运行日志控制台"
    >
      <div className="mac-console-head">
        <div style={{ display: 'flex', alignItems: 'center', gap: 10, minWidth: 0 }}>
          <button
            type="button"
            className="mac-btn mac-btn--ghost mac-btn--sm"
            style={{ padding: '0 6px', height: 24 }}
            onClick={() => setDrawerState((s) => (s === 'collapsed' ? 'normal' : 'collapsed'))}
          >
            <IconChevron dir={drawerState === 'collapsed' ? 'up' : 'down'} size={13} />
            <IconTerminal size={13} />
            <span className="mac-console-title">控制台日志</span>
            <span className="mac-pill tabular" style={{ height: 18, fontSize: 10.5, padding: '0 6px' }}>
              {filtered.length}
            </span>
          </button>

          {drawerState !== 'collapsed' && (
            <div className="mac-hide-xs">
              <SegmentedControl
                ariaLabel="日志频道过滤"
                value={channel}
                onChange={setChannel}
                options={[
                  { value: 'all', label: '全部' },
                  { value: 'farm', label: '农场' },
                  { value: 'ranch', label: '牧场' },
                  { value: 'system', label: '系统' },
                ]}
              />
            </div>
          )}
        </div>

        <div style={{ display: 'flex', alignItems: 'center', gap: 6 }}>
          {drawerState !== 'collapsed' && (
            <>
              <div className="mac-hide-xs">
                <SearchField
                  value={query}
                  onChange={setQuery}
                  placeholder="过滤日志…"
                  style={{ width: 160 }}
                />
              </div>
              <button type="button" className="mac-btn mac-btn--ghost mac-btn--sm" onClick={() => setDesktopAccount(accountId)}>
                原版日志
              </button>
              <button
                type="button"
                className="mac-btn mac-btn--ghost mac-btn--sm"
                title="导出当前过滤日志为文本文件（对照原版保存日志）"
                onClick={() => {
                  const text = filtered
                    .map((l) => `[${formatLogTime(l.ts)}] [${CHANNEL_LABELS[l.channel] ?? '系统'}] ${l.text}`)
                    .join('\n');
                  const blob = new Blob([text], { type: 'text/plain;charset=utf-8' });
                  const url = URL.createObjectURL(blob);
                  const a = document.createElement('a');
                  a.href = url;
                  a.download = `qqhelper-log-${accountId}-${new Date().toISOString().slice(0, 19).replace(/[:T]/g, '-')}.txt`;
                  a.click();
                  URL.revokeObjectURL(url);
                }}
              >
                <span className="mac-hide-xs">保存日志</span>
              </button>
              <button
                type="button"
                className="mac-btn mac-btn--ghost mac-btn--sm"
                title="清空当前视图"
                onClick={() => {
                  linesRef.current = [];
                  setLines([]);
                }}
              >
                <IconTrash size={12} />
                <span className="mac-hide-xs">清屏</span>
              </button>
              <button
                type="button"
                className="mac-btn mac-btn--ghost mac-btn--sm"
                onClick={cycleExpand}
              >
                {drawerState === 'expanded' ? '收窄' : '展开'}
              </button>
            </>
          )}
        </div>
      </div>

      <div className="mac-console-body" ref={bodyRef}>
        {filtered.length === 0 ? (
          <div style={{ color: 'var(--text-tertiary)', padding: '14px 4px', fontFamily: 'var(--font-sans)' }}>
            {lines.length === 0 ? '暂无实时日志，开始工作或触发动作后将在此实时显示。' : '无匹配的日志记录。'}
          </div>
        ) : (
          filtered.map((l) => {
            const ch = l.channel === 'farm' || l.channel === 'ranch' ? l.channel : 'system';
            return (
              <div key={l.id} className="mac-console-row">
                <span className="mac-log-ts">{formatLogTime(l.ts)}</span>
                <span className={`mac-log-tag mac-log-tag--${ch}`}>
                  {CHANNEL_LABELS[ch] ?? '系统'}
                </span>
                <span className="mac-log-msg">{l.text}</span>
              </div>
            );
          })
        )}
      </div>
      {desktopAccount === accountId && (
        <DesktopLogDialog key={accountId} accountId={accountId} initialChannel={channel === 'ranch' ? 'ranch' : 'farm'}
          onClose={() => setDesktopAccount(undefined)} />
      )}
    </section>
  );
}
