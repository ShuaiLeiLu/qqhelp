import React, { useEffect, useState } from 'react';
import { SegmentedControl } from './MacControls';
import { FarmShopView, type FarmShopKind } from './FarmShopView';
import { RanchShopView } from './RanchShopView';
import { SeedMixView } from './SeedMixView';

interface ShopViewProps {
  id: number;
  domain: 'NC' | 'MC';
  embedded?: boolean;
  visible?: boolean;
}

export function ShopView({ id, domain, embedded = false, visible = true }: ShopViewProps) {
  const [farmSub, setFarmSub] = useState<FarmShopKind | 'mix'>('seed');
  const [countText, setCountText] = useState('1');
  const [opened, setOpened] = useState(visible);
  useEffect(() => { if (visible) setOpened(true); }, [visible]);
  if (!opened && !visible) return null;
  const className = embedded ? 'mac-embedded-stack' : 'mac-stage-scroll';
  if (domain === 'MC') return <div className={className} style={visible ? undefined : { display: 'none' }}><RanchShopView key={id} id={id} visible={visible} /></div>;

  const farmNavigation = (
    <SegmentedControl
      ariaLabel="农场商店分类"
      value={farmSub}
      onChange={setFarmSub}
      options={[
        { value: 'seed', label: '种子' },
        { value: 'fish', label: '鱼苗' },
        { value: 'decor', label: '装饰' },
        { value: 'mix', label: '杂交种子合成' },
      ]}
    />
  );
  return (
    <div className={className} style={visible ? undefined : { display: 'none' }}>
      {(['seed', 'fish', 'decor'] as const).map(kind => (
        <FarmShopView key={kind} id={id} kind={kind} active={farmSub === kind} visible={visible} navigation={farmNavigation}
          countText={countText} setCountText={setCountText} />
      ))}
      <SeedMixView key={id} id={id} active={farmSub === 'mix'} visible={visible} navigation={farmNavigation} />
    </div>
  );
}
