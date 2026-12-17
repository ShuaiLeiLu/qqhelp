import { useEffect, useRef, useState, type MutableRefObject } from 'react';
import { api, type GemPanelData } from '../api';

type StockCount = number | string;

function sum(values: StockCount[]) {
  return values.reduce<StockCount>((a, b) =>
    typeof a === 'string' || typeof b === 'string' ? String(a) + b : a + b, 0);
}

export interface GemPanelReader {
  refresh: () => void;
  disconnected: () => void;
  showResult: (action: string, payload: Record<string, unknown> | undefined, ok: boolean, message: string) => void;
}

type Props = {
  id: number;
  reader: MutableRefObject<GemPanelReader | null>;
  run: (action: string, label: string, payload?: Record<string, unknown>) => Promise<void>;
};

const statusText = { idle: '空闲', running: '合成中', done: '完成', error: '出错' };
const initialIds = {
  红玛瑙: [2786, 2787, 2788, 2789, 2790, 2791, 2792, 2821, 2822],
  绿翡翠: [2793, 2794, 2795, 2796, 2797, 2798, 2799, 2825, 2826],
  蓝水晶: [2800, 2801, 2802, 2803, 2804, 2805, 2806, 2823, 2824],
  虎眼石: [2807, 2808, 2809, 2810, 2811, 2812, 2813, 2827, 2828],
};
const initialTypes = Object.entries(initialIds).map(([type, ids]) => ({
  type,
  target: 8,
  running: false,
  levels: ids.map((id, index) => ({ id, lv: index + 1, count: 0 })),
}));

export function GemPanel({ id, reader, run }: Props) {
  const [panel, setPanel] = useState<GemPanelData>();
  const [targets, setTargets] = useState<Record<string, number>>({});
  const [hero, setHero] = useState('');
  const [messages, setMessages] = useState<{ id: number; text: string; warning: boolean }[]>([]);
  const nextMessage = useRef(0);
  const messageTimers = useRef(new Set<ReturnType<typeof setTimeout>>());
  const currentPanel = useRef<GemPanelData>();
  const selection = useRef(targets);
  selection.current = targets;

  const notify = (text: string, duration: number, warning = false) => {
    const mid = ++nextMessage.current;
    setMessages((previous) => [...previous, { id: mid, text, warning }]);
    const timer = setTimeout(() => {
      messageTimers.current.delete(timer);
      setMessages((previous) => previous.filter((message) => message.id !== mid));
    }, duration);
    messageTimers.current.add(timer);
  };

  const [offline, setOffline] = useState(true);
  const pending = useRef(new Set<string>());
  const [pendingKeys, setPendingKeys] = useState(new Set<string>());

  async function runOnce(key: string, action: string, label: string, payload: Record<string, unknown>) {
    if (pending.current.has(key)) return;
    pending.current.add(key);
    setPendingKeys(new Set(pending.current));
    try {
      await run(action, label, payload);
    } finally {
      pending.current.delete(key);
      setPendingKeys(new Set(pending.current));
    }
  }

  useEffect(() => {
    let active = true;
    let alive = false;
    function disconnected() {
      if (!active) return;
      alive = false;
      setOffline(true);
    }
    async function read() {
      if (!active) return;
      try {
        let data = await api.gemPanel(id);
        if (typeof data === 'string') {
          try {
            data = JSON.parse(data);
          } catch {
            return;
          }
        }
        if (active && data) {
          alive = true;
          currentPanel.current = data;
          setPanel(data);
          setOffline(false);
        }
      } catch {
        disconnected();
      }
    }
    reader.current = {
      refresh: read,
      disconnected() {
        if (!active) return;
        disconnected();
        notify('宝石同步失败，请稍后重试', 2000);
      },
      showResult(action, payload, ok, message) {
        if (!active) return;
        if (!ok) {
          notify(message, 2500);
          return;
        }
        const type = String(payload?.type);
        const owner = payload?.heroIndex ? `守卫${payload.heroIndex}` : '全部装备';
        switch (action) {
          case 'gem_sync':
            notify('背包数据已同步', 1500);
            break;
          case 'gem_single':
          case 'gem_batch':
            notify('合成已执行', 1500);
            break;
          case 'gem_start_type': {
            const target =
              selection.current[type] ??
              currentPanel.current?.types.find((item) => item.type === type)?.target ??
              payload?.targetLv;
            notify(`${type} 自动合成已启动(目标${target}级)`, 1500);
            break;
          }
          case 'gem_stop_type':
            notify(`${type} 已请求停止`, 1500);
            break;
          case 'gem_embed_all':
            notify(`${owner} 逐孔装载已执行`, 2000);
            break;
          case 'gem_ungem_all':
            notify(`${owner} 逐孔卸载已执行(不受阈值限制)`, 2000);
            break;
          default:
            notify(message, 1500);
        }
      },
    };
    void read();
    const timer = setInterval(() => {
      if (alive) void read();
    }, 5000);
    return () => {
      active = false;
      clearInterval(timer);
      for (const t of messageTimers.current) clearTimeout(t);
      messageTimers.current.clear();
      reader.current = null;
    };
  }, [id, reader]);

  const equipAction = (action: string, label: string) => {
    const raw = hero.trim();
    const n = Number.parseInt(raw, 10);
    if (raw && (!Number.isFinite(n) || n <= 0)) {
      notify('守卫编号留空=全部, 或填有效编号', 2000, true);
      return;
    }
    void runOnce('equipment', action, label, { heroIndex: raw ? n : 0 });
  };

  const equipment = Object.entries(panel?.equipGems ?? {});
  const types = panel?.types ?? initialTypes;
  const synthCost = panel?.synthCost || 3;

  return (
    <>
      {messages.map((message) => (
        <p
          key={message.id}
          className={message.warning ? 'mac-notice mac-notice--danger' : 'mac-notice mac-notice--info'}
          role={message.warning ? 'alert' : 'status'}
        >
          {message.text}
        </p>
      ))}
      {offline && <p className="mac-notice mac-notice--danger" role="alert">宝石库存暂未同步，请稍后重试。</p>}
      <div className="mac-subbar">
        <strong>宝石库存</strong>
        <span>{statusText[panel?.status ?? 'idle'] ?? panel?.status}</span>
        <span className="tabular">背包 {sum(types.map((t) => sum(t.levels.map((g) => g.count))))} 颗</span>
        <span className="tabular">装备 {equipment.reduce((total, [, count]) => total + (Number(count) || 0), 0)} 颗</span>
        {equipment.map(([h, n]) => (
          <span key={h} className="tabular">
            守卫 {h} · {n} 颗
          </span>
        ))}
      </div>
      <div className="mac-subbar">
        <label className="mac-field-inline">
          守卫编号
          <input className="mac-input" value={hero} onChange={(e) => setHero(e.target.value)} placeholder="留空操作全部装备" />
        </label>
        <button
          type="button"
          className="mac-btn"
          disabled={pendingKeys.has('equipment')}
          onClick={() => equipAction('gem_embed_all', '逐孔装载')}
        >
          逐孔装载
        </button>
        <button
          type="button"
          className="mac-btn"
          disabled={pendingKeys.has('equipment')}
          title="手动卸载包括所有等级的宝石"
          onClick={() => equipAction('gem_ungem_all', '逐孔卸载')}
        >
          逐孔卸载（所有等级）
        </button>
      </div>
      {types.map(({ type, running, target, levels }) => (
        <div key={type} className="mac-subbar">
          <label className="mac-field-inline">
            {type}目标
            <select
              className="mac-select"
              value={targets[type] ?? target}
              onChange={(e) => setTargets((prev) => ({ ...prev, [type]: Number(e.target.value) }))}
            >
              {levels.map(({ lv }) => (
                <option key={lv} value={lv}>
                  {lv} 级
                </option>
              ))}
            </select>
          </label>
          <span className="tabular">
            库存 {sum(levels.map((g) => g.count))} 颗 ·{' '}
            {running
              ? '合成中'
              : `可合成 ${sum(levels.slice(0, -1).map((g) => Math.floor(Number(g.count) / synthCost)))} 次`}
          </span>
          <button
            type="button"
            className="mac-btn"
            disabled={running}
            onClick={() => void run('gem_start_type', '自动合成', { type, targetLv: targets[type] ?? target })}
          >
            自动合成
          </button>
          {running && (
            <button type="button" className="mac-btn" onClick={() => void run('gem_stop_type', '停止', { type })}>
              停止
            </button>
          )}
        </div>
      ))}
      {types.length > 0 && (
        <div className="mac-table-wrap">
          <table className="mac-table mac-table--compact">
            <thead>
              <tr>
                <th>等级</th>
                {types.map((t) => (
                  <th key={t.type}>{t.type}</th>
                ))}
                <th>合计</th>
              </tr>
            </thead>
            <tbody>
              {types[0].levels.map(({ lv }, i) => (
                <tr key={lv}>
                  <th>{lv} 级</th>
                  {types.map((t) => {
                    const { count, id: gemId } = t.levels[i];
                    const single = `${gemId}:s`;
                    const batch = `${gemId}:b`;
                    return (
                      <td key={t.type} className="tabular">
                        {count} 颗{' '}
                        <button
                          type="button"
                          className="mac-btn mac-btn--sm"
                          title="合成一次(3合1)"
                          disabled={!(Number(count) >= synthCost) || pendingKeys.has(single)}
                          onClick={() => void runOnce(single, 'gem_single', '合成', { id: gemId })}
                        >
                          合成
                        </button>{' '}
                        <button
                          type="button"
                          className="mac-btn mac-btn--sm"
                          title="服务器批量合成"
                          disabled={!(Number(count) >= synthCost) || pendingKeys.has(batch)}
                          onClick={() => void runOnce(batch, 'gem_batch', '一键', { id: gemId })}
                        >
                          一键
                        </button>
                      </td>
                    );
                  })}
                  <td className="tabular">{sum(types.map((t) => t.levels[i].count))}</td>
                </tr>
              ))}
            </tbody>
          </table>
        </div>
      )}
    </>
  );
}
