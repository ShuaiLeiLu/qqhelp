import { useEffect, useRef, useState } from 'react';
import { api, type GuardEquipItem, type NativeModuleSnapshot, type Status } from '../api';
import { ConfirmDialog, MacModal } from './ConfirmDialog';

type Snapshot = NonNullable<NativeModuleSnapshot['guard']> & {
  safeMode?: boolean;
  heroCount?: number;
  equipCount?: number;
};
type Order = 'quality' | 'star' | 'lv';
const empty: Snapshot = { status: 'idle', wornCount: 0, freeCount: 0, heroes: [], equips: [] };

export function guardEquipmentRows(data: Snapshot, search: string, slot: number, quality: number, order: Order) {
  const matches = (e: GuardEquipItem) => (!slot || e.type === slot) && (!quality || e.quality === quality);
  const qualityRank: Record<number, number> = { 3: 0, 2: 1, 1: 2 };
  const compare = (a: GuardEquipItem, b: GuardEquipItem) => {
    if (a.quality !== b.quality) return qualityRank[a.quality] - qualityRank[b.quality];
    if (a.star !== b.star) return b.star - a.star;
    return b.lv - a.lv;
  };
  const worn = new Map<number, GuardEquipItem[]>();
  const heroes = new Map(data.heroes.map((hero) => [hero.heroIndex, hero]));
  for (const eq of data.equips) {
    if (!(eq.heroIndex > 0)) continue;
    const group = worn.get(eq.heroIndex) ?? [];
    group.push(eq);
    worn.set(eq.heroIndex, group);
  }
  const keyword = search.trim().toLowerCase();
  const owners = [...worn].sort(([a], [b]) => a - b);
  const groups = owners
    .map(([id, items]) => {
      const hero = heroes.get(id);
      const name = hero?.name || `未知守卫${id}`;
      const list = items.filter(matches).sort((a, b) => {
        if (order === 'lv') return b.lv - a.lv;
        if (order === 'star' && a.star !== b.star) return b.star - a.star;
        return compare(a, b);
      });
      return { id, name, level: hero?.level, count: items.length, list };
    })
    .filter((g) => g.name.toLowerCase().includes(keyword) || String(g.id).includes(keyword));
  const free = data.equips.filter((eq) => !eq.heroIndex).filter(matches).sort(compare);
  return { groups, free };
}

export function GuardEquipPanel({ id, onStatusUpdate }: { id: number; onStatusUpdate?: (s: Status) => void }) {
  const [data, setData] = useState<Snapshot>(empty);
  const [notice, setNotice] = useState('');
  const [busy, setBusy] = useState(true);
  const [search, setSearch] = useState('');
  const [slot, setSlot] = useState(0);
  const [quality, setQuality] = useState(0);
  const [order, setOrder] = useState<Order>('quality');
  const [toWear, setToWear] = useState<GuardEquipItem>();
  const [targetText, setTargetText] = useState('');
  const [invalidTarget, setInvalidTarget] = useState(false);
  const [confirmState, setConfirmState] = useState<{
    title: string;
    message: string;
    detail?: string;
    confirmLabel: string;
    onConfirm: () => void;
  } | null>(null);

  const active = useRef(false);
  const pending = useRef(false);
  const noticeTimer = useRef<ReturnType<typeof setTimeout> | undefined>(undefined);

  function notify(text: string, duration?: number) {
    clearTimeout(noticeTimer.current);
    setNotice(text);
    if (duration !== undefined) noticeTimer.current = setTimeout(() => setNotice(''), duration);
  }

  useEffect(() => {
    active.current = true;
    let current = true;
    api
      .nativeModule(id, 'mp_equip')
      .then((r) => {
        if (current) {
          setData(r.guard ?? empty);
          setNotice(r.message ?? '');
        }
      })
      .catch((error) => {
        if (current) setNotice(`守卫装备同步失败：${String(error)}`);
      })
      .finally(() => {
        if (current) setBusy(false);
      });
    return () => {
      current = false;
      active.current = false;
      clearTimeout(noticeTimer.current);
    };
  }, [id]);

  async function run(action: string, successMessage: string, payload?: Record<string, unknown>) {
    if (pending.current) return;
    pending.current = true;
    setBusy(true);
    try {
      const r = await api.nativeAction(id, 'mp_equip', action, payload, false);
      if (!active.current) return;
      notify(r.result.message || (r.result.ok ? successMessage : '操作未完成'));
      onStatusUpdate?.(r.status);
      if (r.snapshot?.guard) {
        setData(r.snapshot.guard);
      } else {
        await api
          .nativeModule(id, 'mp_equip')
          .then((refreshed) => {
            if (active.current && refreshed.guard) setData(refreshed.guard);
          })
          .catch(() => {
            /* Keep the action result and preceding snapshot. */
          });
      }
    } catch (error) {
      if (active.current) {
        notify(`守卫装备操作失败：${String(error)}`, 2500);
      }
    } finally {
      pending.current = false;
      if (active.current) setBusy(false);
    }
  }

  const { groups, free } = guardEquipmentRows(data, search, slot, quality, order);
  const totalWorn = data.wornCount;
  const disabled = busy;

  function single(eq: GuardEquipItem) {
    if (eq.heroIndex) {
      setConfirmState({
        title: '卸下装备',
        message: `确认卸下 ${eq.name} (#${eq.equipIndex}) 吗？`,
        confirmLabel: '确认卸下',
        onConfirm: () => {
          setConfirmState(null);
          void run('guard_unequip_one', `已卸下 ${eq.name}`, { equipIndex: eq.equipIndex, heroIndex: eq.heroIndex });
        },
      });
    } else {
      setTargetText('');
      setInvalidTarget(false);
      setToWear(eq);
    }
  }

  function table(items: GuardEquipItem[], worn: boolean) {
    if (!items.length) return <p style={{ fontSize: 12.5, color: 'var(--text-tertiary)' }}>{worn ? '该守卫无符合条件的装备' : '无未穿戴装备'}</p>;
    return (
      <div className="mac-table-wrap">
        <table className="mac-table">
          <thead>
            <tr>
              {['编号', '名称', '品质', '部位', '星级', '等级', '聚灵', ...(worn ? ['宝石'] : []), '操作'].map((c) => (
                <th key={c}>{c}</th>
              ))}
            </tr>
          </thead>
          <tbody>
            {items.map((eq) => (
              <tr key={eq.equipIndex}>
                <td className="tabular">{eq.equipIndex}</td>
                <td>{eq.name}</td>
                <td>{eq.qualityName}</td>
                <td>{eq.typeName}</td>
                <td className="tabular">
                  {eq.star}/{eq.maxStar}
                </td>
                <td className="tabular">{eq.lv}</td>
                <td className="tabular">{eq.juling}</td>
                {worn && <td className="tabular">{eq.gems.filter((g) => g > 0).length}/3</td>}
                <td>
                  <button type="button" className="mac-btn mac-btn--sm" disabled={disabled} onClick={() => single(eq)}>
                    {worn ? '卸下' : '穿戴'}
                  </button>
                </td>
              </tr>
            ))}
          </tbody>
        </table>
      </div>
    );
  }

  return (
    <section aria-label="守卫装备管理">
      <div className="mac-subbar">
        <strong>守卫装备管理</strong>
        <span>{busy ? '读取或操作中' : { idle: '待命', operating: '操作中', done: '完成', error: '出错' }[data.status]}</span>
        {data.safeMode && <span>安全模式</span>}
        <span>
          守卫 {data.heroCount ?? data.heroes.length} · 装备 {data.equipCount ?? data.equips.length} · 未穿戴 {data.freeCount}
        </span>
        <button type="button" className="mac-btn" disabled={disabled} onClick={() => void run('guard_equip', '装备数据已同步')}>
          同步数据
        </button>
        <button
          type="button"
          className="mac-btn mac-btn--danger"
          disabled={disabled || !totalWorn}
          onClick={() => {
            setConfirmState({
              title: '一键卸下所有装备',
              message: `确认卸下【所有守卫】的全部 ${totalWorn} 件装备吗？`,
              detail: '此操作不可撤销，执行后所有守卫装备将回到未穿戴列表。',
              confirmLabel: '确认全部卸下',
              onConfirm: () => {
                setConfirmState(null);
                void run('guard_unequip_all', '所有装备已卸下');
              },
            });
          }}
        >
          一键卸下所有装备({totalWorn})
        </button>
      </div>
      {notice && <p className="mac-notice mac-notice--info" role="status">{notice}</p>}
      <MacModal
        open={Boolean(toWear)}
        title="穿戴装备"
        ariaLabel="穿戴装备"
        size="sm"
        onClose={() => setToWear(undefined)}
        footer={
          <>
            <span />
            <div className="mac-modal-footer-actions">
              <button type="button" className="mac-btn" onClick={() => setToWear(undefined)}>
                取消
              </button>
              <button type="submit" form="guard-wear-form" className="mac-btn mac-btn--primary">
                穿戴
              </button>
            </div>
          </>
        }
      >
        {toWear && (
          <form
            id="guard-wear-form"
            style={{ display: 'flex', flexDirection: 'column', gap: 10 }}
            onSubmit={(e) => {
              e.preventDefault();
              const heroIndex = Number(targetText);
              if (!/^\d+$/.test(targetText) || !Number.isSafeInteger(heroIndex) || heroIndex < 1) {
                setInvalidTarget(true);
                return;
              }
              setToWear(undefined);
              void run('guard_equip_one', `已穿戴到守卫#${heroIndex}`, { equipIndex: toWear.equipIndex, heroIndex });
            }}
          >
            <label className="mac-field-inline">
              将【{toWear.name}】穿戴到哪个守卫？
              <input
                className="mac-input"
                autoFocus
                inputMode="numeric"
                aria-label="守卫编号"
                value={targetText}
                onChange={(e) => {
                  setTargetText(e.target.value);
                  setInvalidTarget(false);
                }}
              />
            </label>
            {invalidTarget && <p className="mac-notice mac-notice--danger" role="alert">请输入有效的正整数守卫编号</p>}
          </form>
        )}
      </MacModal>
      <ConfirmDialog
        open={Boolean(confirmState)}
        title={confirmState?.title ?? ''}
        message={confirmState?.message ?? ''}
        detail={confirmState?.detail}
        confirmLabel={confirmState?.confirmLabel}
        tone="danger"
        onCancel={() => setConfirmState(null)}
        onConfirm={() => confirmState?.onConfirm()}
      />
      <div className="mac-subbar">
        <input
          className="mac-input"
          aria-label="搜索守卫"
          placeholder="搜索守卫名称或编号"
          value={search}
          onChange={(e) => setSearch(e.target.value)}
        />
        {search && (
          <button type="button" className="mac-btn mac-btn--sm" onClick={() => setSearch('')}>
            清空搜索
          </button>
        )}
        <select className="mac-select" aria-label="部位" value={slot} onChange={(e) => setSlot(Number(e.target.value))}>
          {['全部部位', '武器', '护甲', '戒指', '饰品'].map((x, i) => (
            <option key={x} value={i}>
              {x}
            </option>
          ))}
        </select>
        <select className="mac-select" aria-label="品质" value={quality} onChange={(e) => setQuality(Number(e.target.value))}>
          {['全部品质', '普通', '精良', '史诗'].map((x, i) => (
            <option key={x} value={i}>
              {x}
            </option>
          ))}
        </select>
        <select className="mac-select" aria-label="穿戴装备排序" value={order} onChange={(e) => setOrder(e.target.value as Order)}>
          <option value="quality">品质优先</option>
          <option value="star">星级优先</option>
          <option value="lv">等级优先</option>
        </select>
      </div>
      {groups.map((g) => (
        <section key={g.id}>
          <div className="mac-subbar">
            <strong>
              #{g.id} {g.name}
            </strong>
            <span>
              {g.level ? `Lv.${g.level}` : ''} 穿戴 {g.count} 件
            </span>
            <button
              type="button"
              className="mac-btn mac-btn--danger mac-btn--sm"
              disabled={disabled || !g.count}
              onClick={() => {
                setConfirmState({
                  title: '一键卸下守卫装备',
                  message: `确认卸下 ${g.name} 的全部 ${g.count} 件装备吗？`,
                  confirmLabel: '确认卸下',
                  onConfirm: () => {
                    setConfirmState(null);
                    void run('guard_unequip_hero', `守卫【${g.name}】装备已全部卸下`, { heroIndex: g.id });
                  },
                });
              }}
            >
              一键卸下
            </button>
          </div>
          {table(g.list, true)}
        </section>
      ))}
      {!groups.length && <p>{data.equips.length ? '没有匹配的守卫' : '暂无装备数据，可点击同步数据'}</p>}
      <h4>未穿戴装备（{free.length}）</h4>
      <div style={{ maxHeight: 300, overflow: 'auto' }}>{table(free, false)}</div>
    </section>
  );
}
