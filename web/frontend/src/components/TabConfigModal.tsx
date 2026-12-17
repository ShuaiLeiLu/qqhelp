import React from 'react';
import type { Options } from '../api';
import { MacModal } from './ConfirmDialog';
import { IconSettings } from './Icons';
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
  if (!spec) return null;

  return (
    <MacModal
      open={Boolean(spec)}
      title={spec.title}
      ariaLabel={spec.title}
      subtitle={spec.subtitle}
      icon={<IconSettings size={15} />}
      size="xl"
      onClose={onClose}
    >
      <div style={{ display: 'flex', flexDirection: 'column', flex: 1, minHeight: 0 }}>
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
    </MacModal>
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
