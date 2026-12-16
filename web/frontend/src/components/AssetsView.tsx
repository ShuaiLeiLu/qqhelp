import React, { useState } from 'react';
import type { Options, Status } from '../api';
import { BagView } from './BagView';
import { IconArchive, IconBag, IconPaw, IconSprout, IconStore } from './Icons';
import { SegmentedControl } from './MacControls';
import { ShopView } from './ShopView';
import { StorageView, type StorageWindows } from './StorageView';
import { GearConfigButton, TabConfigModal, type TabConfigSpec } from './TabConfigModal';

type AssetDomain = 'NC' | 'MC';
type AssetKind = 'bag' | 'storage' | 'shop';

interface AssetsViewProps {
  id: number;
  status: Status;
  options: Options;
  storageWindows: StorageWindows;
  visible: boolean;
  onSavedOptions: (o: Options) => void;
}

const KIND_LABEL: Record<AssetKind, string> = { bag: '背包', storage: '仓库', shop: '商店' };

function configSpec(domain: AssetDomain, kind: AssetKind): TabConfigSpec {
  const farm = domain === 'NC';
  if (kind === 'shop') {
    return farm
      ? { title: '农场商店 · 购买与播种配置', domain: 'farm', scope: '1.0', allowedTabIds: ['Sale', 'FarmsPage'], initialTab: 'FarmsPage' }
      : { title: '牧场商店 · 购买与动物配置', domain: 'ranch', scope: '1.0', allowedTabIds: ['Sale', 'Animals'], initialTab: 'Animals' };
  }
  return farm
    ? { title: '农场背包 / 仓库 · 出售配置', domain: 'farm', scope: '1.0', allowedTabIds: ['Sale', 'FarmsPage'], initialTab: 'Sale' }
    : { title: '牧场背包 / 仓库 · 出售配置', domain: 'ranch', scope: '1.0', allowedTabIds: ['Sale', 'Animals'], initialTab: 'Sale' };
}

/**
 * 农牧两域的背包、仓库、商店。
 * 商店与牧场背包加载过就保持挂载，切走时只隐藏，保留已加载数据与选中项。
 */
export function AssetsView({ id, status, options, storageWindows, visible, onSavedOptions }: AssetsViewProps) {
  const [domain, setDomain] = useState<AssetDomain>('NC');
  const [kind, setKind] = useState<AssetKind>('bag');
  const [spec, setSpec] = useState<TabConfigSpec | null>(null);
  const rev = status.authorizationRevision ?? 0;
  const show = (d: AssetDomain, k: AssetKind) => visible && domain === d && kind === k;

  return (
    <div className="mac-stage-scroll" style={visible ? undefined : { display: 'none' }}>
      <div className="mac-page-head">
        <div className="mac-page-head-copy">
          <h2>{domain === 'NC' ? '农场' : '牧场'}{KIND_LABEL[kind]}</h2>
          <p>{kind === 'shop' ? '购买前会再次确认单价和数量。' : '出售和锁定前会再次确认。'}</p>
        </div>
        <div className="mac-page-head-tools">
          <SegmentedControl ariaLabel="资产所属" value={domain} onChange={setDomain}
            options={[
              { value: 'NC', label: '农场', icon: <IconSprout size={13} /> },
              { value: 'MC', label: '牧场', icon: <IconPaw size={13} /> },
            ]} />
          <SegmentedControl ariaLabel="资产类别" value={kind} onChange={setKind}
            options={[
              { value: 'bag', label: '背包', icon: <IconBag size={13} /> },
              { value: 'storage', label: '仓库', icon: <IconArchive size={13} /> },
              { value: 'shop', label: '商店', icon: <IconStore size={13} /> },
            ]} />
          <GearConfigButton title="配置出售与购买策略" onClick={() => setSpec(configSpec(domain, kind))} />
        </div>
      </div>

      {show('NC', 'bag') && <BagView key={`NCBag|${id}`} id={id} domain="NC" embedded />}
      <BagView key={`MCBag|${id}|${rev}`} id={id} domain="MC" visible={show('MC', 'bag')} embedded />
      {show('NC', 'storage') && (
        <StorageView key={`NCStore|${id}`} id={id} domain="NC" embedded
          window={storageWindows.get(id, rev, 'NC')}
          onOpenLockConfig={() => setSpec({ domain: 'farm', scope: '1.0', allowedTabIds: ['Sale'], initialTab: 'Sale', title: '仓库分类锁定 · 配置' })} />
      )}
      {show('MC', 'storage') && (
        <StorageView key={`MCStore|${id}`} id={id} domain="MC" embedded window={storageWindows.get(id, rev, 'MC')} />
      )}
      <ShopView key={`NC|${id}|${rev}`} id={id} domain="NC" visible={show('NC', 'shop')} embedded />
      <ShopView key={`MC|${id}|${rev}`} id={id} domain="MC" visible={show('MC', 'shop')} embedded />

      <TabConfigModal id={id} options={options} spec={spec} onSaved={onSavedOptions} onClose={() => setSpec(null)} />
    </div>
  );
}
