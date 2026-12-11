import { useState } from 'react';
import { ItemPickerModal } from './ItemPickerModal';
import { MacSwitch } from './MacControls';

interface ShelfRule {
  enabled?: boolean;
  cropId?: number;
  fallbackCrops?: string;
  currency?: '点券' | '金币';
  priceMode?: '最大' | '最小';
  advertise?: boolean;
  upgrade?: boolean;
  upgradeQuality?: boolean;
}

interface StallShelfSettingsProps {
  value: unknown;
  defaults: Record<string, unknown>;
  onChange: (value: Record<string, ShelfRule>) => void;
}

export function StallShelfSettings({ value, defaults, onChange }: StallShelfSettingsProps) {
  const [shelf, setShelf] = useState('1');
  const [picker, setPicker] = useState<'primary' | 'fallback' | null>(null);
  const rules = value && typeof value === 'object' && !Array.isArray(value) ? value as Record<string, ShelfRule> : {};
  const rule = rules[shelf] ?? {};
  const update = (patch: Partial<ShelfRule>) => onChange({ ...rules, [shelf]: { ...rule, ...patch } });

  return (
    <div style={{ display: 'grid', gap: 8, padding: '10px 14px' }}>
      <div style={{ display: 'flex', flexWrap: 'wrap', alignItems: 'center', gap: 8 }}>
        <label className="mac-setting-title" htmlFor="stall-shelf-option">货架</label>
        <select className="mac-select" id="stall-shelf-option" value={shelf} onChange={(event) => setShelf(event.target.value)}>
          {Array.from({ length: 8 }, (_, index) => <option key={index} value={index + 1}>货架 {index + 1}</option>)}
        </select>
        <span>自动上架</span>
        <MacSwitch ariaLabel="当前货架自动上架" checked={rule.enabled ?? Boolean(defaults.xtSaleMoney)} onChange={(enabled) => update({ enabled })} />
        <span>打广告</span>
        <MacSwitch ariaLabel="当前货架打广告" checked={rule.advertise ?? Boolean(defaults.xtAutoAd)} onChange={(advertise) => update({ advertise })} />
      </div>
      <div style={{ display: 'flex', flexWrap: 'wrap', alignItems: 'center', gap: 8 }}>
        <span>自动升级</span>
        <MacSwitch ariaLabel="当前货架自动升级" checked={rule.upgrade ?? Boolean(defaults.xtLevelUpShelf)} onChange={(upgrade) => update({ upgrade })} />
        <span>15 级时升级品质</span>
        <MacSwitch ariaLabel="当前货架升级品质" checked={rule.upgradeQuality ?? Boolean(defaults.xtLevelUpQuality)}
          onChange={(upgradeQuality) => update({ upgradeQuality })} />
      </div>
      <div style={{ display: 'flex', flexWrap: 'wrap', alignItems: 'center', gap: 8 }}>
        <label htmlFor="stall-primary-crop">优先果实</label>
        <input id="stall-primary-crop" className="mac-input" inputMode="numeric" style={{ width: 105 }} value={rule.cropId || ''}
          placeholder="果实编号" onChange={(event) => {
            const input = event.target.value;
            if (input === '' || /^\d+$/.test(input)) update({ cropId: Number(input) });
          }} />
        <button type="button" className="mac-btn mac-btn--sm" onClick={() => setPicker('primary')}>选择优先果实</button>
        <label htmlFor="stall-fallback-crops">备选果实</label>
        <input id="stall-fallback-crops" className="mac-input" style={{ width: 160 }} value={rule.fallbackCrops ?? ''}
          placeholder="多个编号用 / 隔开" onChange={(event) => update({ fallbackCrops: event.target.value })} />
        <button type="button" className="mac-btn mac-btn--sm" onClick={() => setPicker('fallback')}>选择备选果实</button>
      </div>
      <div style={{ display: 'flex', flexWrap: 'wrap', alignItems: 'center', gap: 8 }}>
        <label htmlFor="stall-shelf-currency">出售币种</label>
        <select id="stall-shelf-currency" className="mac-select" value={rule.currency ?? ''} onChange={(event) => {
          const currency = event.target.value;
          update({ currency: currency === '金币' || currency === '点券' ? currency : undefined });
        }}>
          <option value="">使用默认币种</option><option>点券</option><option>金币</option>
        </select>
        <label htmlFor="stall-shelf-price">出售单价</label>
        <select id="stall-shelf-price" className="mac-select" value={rule.priceMode ?? ''} onChange={(event) => {
          const priceMode = event.target.value;
          update({ priceMode: priceMode === '最大' || priceMode === '最小' ? priceMode : undefined });
        }}>
          <option value="">使用默认单价</option><option>最大</option><option>最小</option>
        </select>
      </div>
      <ItemPickerModal open={picker !== null} kind="crops" single={picker === 'primary'}
        title={picker === 'primary' ? '选择货架优先果实' : '选择货架备选果实'}
        currentValue={picker === 'primary' ? String(rule.cropId || '') : rule.fallbackCrops ?? ''}
        onSelect={(selected) => {
          if (picker === 'primary') update({ cropId: Number(selected) || 0 });
          else update({ fallbackCrops: selected });
        }} onClose={() => setPicker(null)} />
    </div>
  );
}
