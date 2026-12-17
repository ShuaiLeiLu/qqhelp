import React, { useEffect, useMemo, useRef, useState } from 'react';
import { api, type LogLine } from '../api';
import { IconTerminal, IconTrash } from './Icons';
import { EmptyState, MacSwitch, SearchField, SegmentedControl } from './MacControls';
import { DesktopLogDialog } from './DesktopLogDialog';

interface ConsoleDrawerProps {
  accountId: number;
  /** 后端只对管理员开放原版日志接口，普通用户不显示该入口。 */
  canReadDesktopLog?: boolean;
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

/** 运行日志页：先加载最近 200 条历史，再追加实时日志，最多保留 800 条。 */
export function ConsoleDrawer({ accountId, canReadDesktopLog = false }: ConsoleDrawerProps) {
  const linesRef = useRef<LogLine[]>([]);
  const [lines, setLines] = useState<LogLine[]>([]);
  const [channel, setChannel] = useState<ChannelFilter>('all');
  const [query, setQuery] = useState('');
  const [follow, setFollow] = useState(true);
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

  const filtered = useMemo(() => lines.filter((l) => {
    if (channel !== 'all' && l.channel !== channel) return false;
    if (query && !l.text.toLowerCase().includes(query.toLowerCase())) return false;
    return true;
  }), [lines, channel, query]);

  useEffect(() => {
    if (follow && bodyRef.current) bodyRef.current.scrollTop = bodyRef.current.scrollHeight;
  }, [filtered, follow]);

  const exportLog = () => {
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
  };

  return (
    <div className="mac-stage-scroll mac-log-page">
      <section className="mac-console" aria-label="运行日志控制台">
        <div className="mac-console-head">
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
          <div className="mac-console-tools">
            <SearchField value={query} onChange={setQuery} placeholder="过滤日志…" style={{ width: 200, maxWidth: '100%' }} />
            <div className="mac-console-follow">
              <MacSwitch checked={follow} onChange={setFollow} ariaLabel="跟随最新日志" />
              <span>跟随最新</span>
            </div>
          </div>
        </div>

        <div className="mac-console-body" ref={bodyRef}>
          {filtered.length === 0 ? (
            <EmptyState
              icon={<IconTerminal size={18} />}
              title={lines.length === 0 ? '还没有日志' : '没有匹配的日志'}
              desc={lines.length === 0 ? '开始工作或执行动作后，日志会实时显示在这里。' : '换个关键词，或切回「全部」频道。'}
            />
          ) : filtered.map((l) => {
            const ch = l.channel === 'farm' || l.channel === 'ranch' ? l.channel : 'system';
            return (
              <div key={l.id} className="mac-console-row">
                <span className="mac-log-ts">{formatLogTime(l.ts)}</span>
                <span className={`mac-log-tag mac-log-tag--${ch}`}>{CHANNEL_LABELS[ch] ?? '系统'}</span>
                <span className="mac-log-msg">{l.text}</span>
              </div>
            );
          })}
        </div>

        <div className="mac-console-foot">
          <span className="tabular">{filtered.length} 条{filtered.length !== lines.length ? `，共 ${lines.length} 条` : ''}</span>
          <div className="mac-console-tools">
            {canReadDesktopLog && (
              <button type="button" className="mac-btn mac-btn--ghost mac-btn--sm" onClick={() => setDesktopAccount(accountId)}>
                原版日志
              </button>
            )}
            <button type="button" className="mac-btn mac-btn--ghost mac-btn--sm" title="把当前过滤结果保存为文本文件" onClick={exportLog}>
              保存日志
            </button>
            <button type="button" className="mac-btn mac-btn--ghost mac-btn--sm" title="只清空当前视图，不删除服务端日志"
              onClick={() => { linesRef.current = []; setLines([]); }}>
              <IconTrash size={12} />
              <span>清屏</span>
            </button>
          </div>
        </div>
      </section>
      {desktopAccount === accountId && (
        <DesktopLogDialog key={accountId} accountId={accountId} initialChannel={channel === 'ranch' ? 'ranch' : 'farm'}
          onClose={() => setDesktopAccount(undefined)} />
      )}
    </div>
  );
}
