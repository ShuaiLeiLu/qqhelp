import React, { useState } from 'react';
import { IconArchive } from './Icons';
import { EmptyState, SegmentedControl } from './MacControls';

interface StorageViewProps {
  id: number;
}

type StorageTab = 'crop' | 'fish' | 'product' | 'made';

const TABS: Record<StorageTab, string> = {
  crop: '作物',
  fish: '成鱼',
  product: '副产品',
  made: '加工坊成品',
};

export function StorageView({ id: _id }: StorageViewProps) {
  const [tab, setTab] = useState<StorageTab>('crop');
  const [msg, setMsg] = useState('');

  return (
    <div className="mac-stage-scroll">
      <div className="mac-subbar">
        <SegmentedControl
          value={tab}
          onChange={setTab}
          options={[
            { value: 'crop', label: '作物' },
            { value: 'fish', label: '成鱼' },
            { value: 'product', label: '副产品' },
            { value: 'made', label: '加工坊成品' },
          ]}
        />

        <div className="mac-subbar-group">
          <button
            type="button"
            className="mac-btn mac-btn--danger"
            onClick={() => setMsg(`您确定要出售仓库中的${TABS[tab]}吗？(锁定的无法卖出)`)}
          >
            出售当前分类
          </button>
        </div>
      </div>

      {msg && (
        <div className="mac-notice mac-notice--warn">
          <span>{msg}</span>
          <button type="button" className="mac-btn mac-btn--ghost mac-btn--sm" onClick={() => setMsg('')}>
            知道了
          </button>
        </div>
      )}

      <div className="mac-table-wrap">
        <table className="mac-table">
          <thead>
            <tr>
              <th style={{ width: 90 }}>编号</th>
              <th>名称</th>
              <th style={{ width: 110 }}>数量</th>
              <th style={{ width: 130 }}>状态</th>
            </tr>
          </thead>
          <tbody>
            <tr>
              <td colSpan={4} className="mac-empty-cell">
                <EmptyState
                  icon={<IconArchive size={18} />}
                  title={`暂无${TABS[tab]}库存`}
                  desc={`登录后由 CGI 实时填充您的仓库「${TABS[tab]}」列表。`}
                />
              </td>
            </tr>
          </tbody>
        </table>
      </div>
    </div>
  );
}
