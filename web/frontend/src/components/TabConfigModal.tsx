import React, { useEffect } from 'react';
import type { Options } from '../api';
import { IconSettings, IconX } from './Icons';
import { OptionFormPanel } from './OptionFormPanel';

export interface TabConfigSpec {
  title: string;
  subtitle?: string;
  domain: 'farm' | 'ranch';
  scope?: '1.0' | '2.0' | 'all';
  allowedTabIds?: string[];
  initialTab?: string;
  allowedSubTabIds?: string[];
  allowedGroupIds?: string[];
  initialSubTab?: string;
  compact?: boolean;
}

interface TabConfigModalProps {
  id: number;
  options: Options;
  spec: TabConfigSpec | null;
  onSaved: (o: Options) => void;
  onClose: () => void;
}

export function TabConfigModal({ id, options, spec, onSaved, onClose }: TabConfigModalProps) {
  useEffect(() => {
    if (!spec) return;
    const onKey = (e: KeyboardEvent) => {
      if (e.key === 'Escape') onClose();
    };
    window.addEventListener('keydown', onKey);
    return () => window.removeEventListener('keydown', onKey);
  }, [spec, onClose]);

  if (!spec) return null;

  return (
    <div
      role="dialog"
      aria-modal="true"
      aria-label={spec.title}
      onClick={onClose}
      style={{
        position: 'fixed',
        inset: 0,
        zIndex: 75,
        background: 'rgba(15, 23, 42, 0.42)',
        backdropFilter: 'blur(4px)',
        display: 'flex',
        alignItems: 'center',
        justifyContent: 'center',
        padding: 18,
      }}
    >
      <div
        onClick={(e) => e.stopPropagation()}
        style={{
          width: 'min(920px, 96vw)',
          maxHeight: '88vh',
          display: 'flex',
          flexDirection: 'column',
          borderRadius: 14,
          background: 'var(--bg-canvas)',
          border: '1px solid var(--border-hairline)',
          boxShadow: 'var(--shadow-sheet)',
          overflow: 'hidden',
        }}
      >
        <div
          style={{
            flexShrink: 0,
            display: 'flex',
            alignItems: 'center',
            justifyContent: 'space-between',
            gap: 12,
            padding: '12px 16px',
            borderBottom: '1px solid var(--border-hairline)',
            background: 'var(--bg-elevated)',
          }}
        >
          <div style={{ display: 'flex', alignItems: 'center', gap: 9, minWidth: 0 }}>
            <span
              style={{
                width: 28,
                height: 28,
                borderRadius: 8,
                display: 'inline-flex',
                alignItems: 'center',
                justifyContent: 'center',
                background: 'var(--accent-soft, rgba(0, 122, 255, 0.12))',
                color: 'var(--accent)',
                flexShrink: 0,
              }}
            >
              <IconSettings size={15} />
            </span>
            <div style={{ minWidth: 0 }}>
              <div style={{ fontSize: 14, fontWeight: 600, color: 'var(--text-primary)' }}>
                {spec.title}
              </div>
              {spec.subtitle && (
                <div style={{ fontSize: 12, color: 'var(--text-tertiary)' }}>{spec.subtitle}</div>
              )}
            </div>
          </div>
          <button
            type="button"
            className="mac-btn mac-btn--ghost mac-btn--icon"
            aria-label="关闭配置"
            title="关闭 (Esc)"
            onClick={onClose}
          >
            <IconX size={16} />
          </button>
        </div>

        <div style={{ display: 'flex', flexDirection: 'column', flex: 1, minHeight: 0, overflow: 'hidden' }}>
          <OptionFormPanel
            id={id}
            domain={spec.domain}
            scope={spec.scope ?? '1.0'}
            options={options}
            onSaved={onSaved}
            allowedTabIds={spec.allowedTabIds}
            initialTab={spec.initialTab}
            allowedSubTabIds={spec.allowedSubTabIds}
            allowedGroupIds={spec.allowedGroupIds}
            initialSubTab={spec.initialSubTab}
            compact={spec.compact ?? true}
            inModal
          />
        </div>
      </div>
    </div>
  );
}

interface GearConfigButtonProps {
  title?: string;
  onClick: () => void;
  size?: number;
}

export function GearConfigButton({ title = '配置当前页策略', onClick, size = 14 }: GearConfigButtonProps) {
  return (
    <button
      type="button"
      className="mac-btn mac-btn--sm mac-btn--icon"
      title={title}
      aria-label={title}
      onClick={onClick}
    >
      <IconSettings size={size} />
    </button>
  );
}
