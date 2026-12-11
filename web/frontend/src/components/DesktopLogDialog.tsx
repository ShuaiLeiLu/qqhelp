import React, { useEffect, useId, useRef, useState } from 'react';
import { api, type DesktopLogPage, type WorkDomain } from '../api';
import { SegmentedControl } from './MacControls';

interface DesktopLogDialogProps {
  accountId: number;
  initialChannel: WorkDomain;
  onClose: () => void;
}

export function DesktopLogDialog({ accountId, initialChannel, onClose }: DesktopLogDialogProps) {
  const dialog = useRef<HTMLDialogElement>(null);
  const titleId = useId();
  const [channel, setChannel] = useState(initialChannel);
  const [format, setFormat] = useState<'txt' | 'rtf'>('txt');
  const [location, setLocation] = useState<{ offset: number; version?: string }>({ offset: 0 });
  const [page, setPage] = useState<DesktopLogPage>();
  const [error, setError] = useState('');

  useEffect(() => {
    const element = dialog.current;
    element?.showModal();
    return () => element?.close();
  }, []);

  useEffect(() => {
    let active = true;
    void api.desktopLogs(accountId, channel, format, location.offset, location.version).then((data) => {
      if (active) setPage(data);
    }).catch((cause: unknown) => {
      if (active) setError(cause instanceof Error ? cause.message : '读取原版日志失败。');
    });
    return () => { active = false; };
  }, [accountId, channel, format, location]);

  const openPage = (offset: number, version?: string) => {
    setPage(undefined);
    setError('');
    setLocation({ offset, version });
  };
  const { previousOffset, nextOffset, version } = page ?? {};

  return (
    <dialog
      ref={dialog}
      className="mac-quick-action-dialog mac-desktop-log-dialog"
      aria-labelledby={titleId}
      onCancel={(event) => { event.preventDefault(); onClose(); }}
    >
      <h2 id={titleId}>原版日志</h2>
      <div className="mac-desktop-log-options">
        <SegmentedControl
          ariaLabel="原版日志频道"
          value={channel}
          onChange={(selected) => {
            if (selected === channel) return;
            setChannel(selected);
            openPage(0);
          }}
          options={[{ value: 'farm', label: '农场' }, { value: 'ranch', label: '牧场' }]}
        />
        <SegmentedControl
          ariaLabel="原版日志格式"
          value={format}
          onChange={(selected) => {
            if (selected === format) return;
            setFormat(selected);
            openPage(0);
          }}
          options={[{ value: 'txt', label: '文本' }, { value: 'rtf', label: '富文本' }]}
        />
      </div>
      {error ? <p role="alert">{error}</p>
        : !page ? <p role="status">正在读取原版日志…</p>
        : page.rows.length ? (
          <pre className={`mac-desktop-log-text${page.richRows ? ' is-rich' : ''}`} aria-label={page.file}>
            {page.richRows ? page.richRows.map((runs, row) => (
              <React.Fragment key={row}>
                {row > 0 && '\n'}
                {runs.map(({ text, color, bold, italic, underline }, index) => (
                  <span key={index} style={{ color, fontWeight: bold ? 'bold' : undefined,
                    fontStyle: italic ? 'italic' : undefined, textDecoration: underline ? 'underline' : undefined }}>{text}</span>
                ))}
              </React.Fragment>
            )) : page.rows.join('\n')}
          </pre>
        )
        : <p role="status">{page.file} 中没有日志记录。</p>}
      <div className="mac-quick-action-footer">
        {previousOffset != null && (
          <button type="button" className="mac-btn" onClick={() => openPage(previousOffset, version)}>上一页</button>
        )}
        {nextOffset != null && (
          <button type="button" className="mac-btn" onClick={() => openPage(nextOffset, version)}>下一页</button>
        )}
        {error && (
          <button type="button" className="mac-btn" onClick={() => openPage(0)}>{location.version ? '返回最新记录' : '重试'}</button>
        )}
        <button type="button" className="mac-btn" onClick={onClose}>关闭</button>
      </div>
    </dialog>
  );
}
