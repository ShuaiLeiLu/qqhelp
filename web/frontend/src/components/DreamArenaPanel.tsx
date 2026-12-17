import { useEffect, useState } from 'react';
import { api } from '../api';

type RowRecord = Record<string, unknown>;
const modes = { '3': '基础信息', '0': '限时', '1': '常驻' } as const;
type Mode = keyof typeof modes;

interface NativeArenaConfig {
  mpDreamArenaEnable: boolean;
  mpDreamArenaAutoUnset: boolean;
  mpDreamArenaMaxPower: number;
  mpDreamArenaExcludeQQs: string;
  mpDreamArenaSpecifyQQs: string;
  mpDreamArenaPkIndex: number;
  mpDreamArenaPkPower: number;
  mpDreamArenaMonthRewardSkip: boolean;
  mpDreamArenaPkQQNumbers: string;
  mpDreamArenaPkQQPower: number;
  mpDreamArenaMinSelfRank: number;
  mpDreamArenaGroup1: string;
  mpDreamArenaGroup2: string;
  mpDreamArenaGroup3: string;
}

const defaultConfig: NativeArenaConfig = {
  mpDreamArenaEnable: false,
  mpDreamArenaAutoUnset: false,
  mpDreamArenaMaxPower: 0,
  mpDreamArenaExcludeQQs: '',
  mpDreamArenaSpecifyQQs: '',
  mpDreamArenaPkIndex: 0,
  mpDreamArenaPkPower: 0,
  mpDreamArenaMonthRewardSkip: true,
  mpDreamArenaPkQQNumbers: '',
  mpDreamArenaPkQQPower: 0,
  mpDreamArenaMinSelfRank: 0,
  mpDreamArenaGroup1: '',
  mpDreamArenaGroup2: '',
  mpDreamArenaGroup3: '',
};

function pickConfig(farm?: Record<string, unknown>): NativeArenaConfig {
  return {
    mpDreamArenaEnable: Boolean(farm?.mpDreamArenaEnable),
    mpDreamArenaAutoUnset: Boolean(farm?.mpDreamArenaAutoUnset),
    mpDreamArenaMaxPower: Number(farm?.mpDreamArenaMaxPower ?? 0) || 0,
    mpDreamArenaExcludeQQs: String(farm?.mpDreamArenaExcludeQQs ?? ''),
    mpDreamArenaSpecifyQQs: String(farm?.mpDreamArenaSpecifyQQs ?? ''),
    mpDreamArenaPkIndex: Number(farm?.mpDreamArenaPkIndex ?? 0) || 0,
    mpDreamArenaPkPower: Number(farm?.mpDreamArenaPkPower ?? 0) || 0,
    mpDreamArenaMonthRewardSkip: farm?.mpDreamArenaMonthRewardSkip !== false,
    mpDreamArenaPkQQNumbers: String(farm?.mpDreamArenaPkQQNumbers ?? ''),
    mpDreamArenaPkQQPower: Number(farm?.mpDreamArenaPkQQPower ?? 0) || 0,
    mpDreamArenaMinSelfRank: Number(farm?.mpDreamArenaMinSelfRank ?? 0) || 0,
    mpDreamArenaGroup1: String(farm?.mpDreamArenaGroup1 ?? ''),
    mpDreamArenaGroup2: String(farm?.mpDreamArenaGroup2 ?? ''),
    mpDreamArenaGroup3: String(farm?.mpDreamArenaGroup3 ?? ''),
  };
}

function csvField(value: unknown): string {
  const text = typeof value === 'string' && /^\s*[=+@-]/u.test(value) ? `'${value}` : String(value ?? '');
  return /[",\r\n]/.test(text) ? `"${text.replaceAll('"', '""')}"` : text;
}

function download(rows: RowRecord[], qq: string, mode: Mode) {
  const keys = [
    'team',
    'id',
    'starRating',
    'name',
    'pk',
    'rate',
    'power',
    'v',
    'max_load',
    'skill_0',
    'skill_1',
    'skill_2',
    'skill_3',
  ];
  const csv =
    [
      '队伍,id,星级,名称,职级,寻宝,体力,效率,负重,技能1,技能2,技能3,技能4',
      ...rows.map((r) => `${keys.map((k) => csvField(r[k])).join(',')},`),
    ].join('\n') + '\n';
  const url = URL.createObjectURL(new Blob([csv], { type: 'text/csv;charset=utf-8' }));
  const a = document.createElement('a');
  a.href = url;
  a.download = `矿工数据_${qq}_${modes[mode]}.csv`;
  a.click();
  setTimeout(() => URL.revokeObjectURL(url), 1000);
}

export function DreamArenaPanel({ id }: { id: number }) {
  const [cfg, setCfg] = useState<NativeArenaConfig>(defaultConfig);
  const [ready, setReady] = useState(false);
  const [busy, setBusy] = useState(false);
  const [message, setMessage] = useState('');
  const [team, setTeam] = useState<1 | 2 | 3 | 4>(1);
  const [miners, setMiners] = useState('');
  const [gear, setGear] = useState('');
  const [csv, setCsv] = useState(true);
  const [dirty, setDirty] = useState(false);

  useEffect(() => {
    let current = true;
    setReady(false);
    api
      .account(id)
      .then((res) => {
        if (!current) return;
        setCfg(pickConfig(res.options?.farm));
        setDirty(false);
        setReady(true);
      })
      .catch((err) => {
        if (current) {
          setMessage(`读取竞技场配置失败：${String(err)}`);
          setReady(true);
        }
      });
    return () => {
      current = false;
    };
  }, [id]);

  const update = <K extends keyof NativeArenaConfig>(key: K, value: NativeArenaConfig[K]) => {
    setCfg((prev) => ({ ...prev, [key]: value }));
    setDirty(true);
  };

  const save = async () => {
    if (!dirty) return;
    await api.saveOptions(id, { farm: { ...cfg } });
    setDirty(false);
  };

  const run = async (fn: () => Promise<string>) => {
    setBusy(true);
    try {
      setMessage(await fn());
    } catch (err) {
      setMessage(String(err));
    } finally {
      setBusy(false);
    }
  };

  const calculate = (mode: Mode) =>
    run(async () => {
      const r = await api.arenaPanel<{ teamList: RowRecord[]; uin: string }>(id, 'calculationTime', {
        type: mode,
        miners,
        gear,
      });
      if (csv && r.teamList.length) download(r.teamList, r.uin, mode);
      return `矿山${modes[mode]} · ${r.teamList.length} 行${csv && r.teamList.length ? '，已导出 CSV' : '，详见执行日志'}`;
    });

  return (
    <details className="mac-panel-card" open>
      <summary>梦幻竞技场 · 规则、队伍与矿山估算</summary>
      <fieldset className="mac-fieldset-body" disabled={busy || !ready}>
        <p style={{ margin: 0 }}>
          <label className="mac-field-inline">
            <input
              type="checkbox"
              className="mac-checkbox"
              checked={cfg.mpDreamArenaEnable}
              onChange={(e) => update('mpDreamArenaEnable', e.target.checked)}
            />
            启用梦幻竞技场自动挑战（0~6点自动休战）
          </label>
        </p>

        <fieldset className="mac-fieldset">
          <legend>挑战目标与查榜</legend>
          <label className="mac-field-inline">
            常规战力上限
            <input
              className="mac-input"
              type="number"
              min={0}
              value={cfg.mpDreamArenaMaxPower}
              onChange={(e) => update('mpDreamArenaMaxPower', Math.max(0, Number(e.target.value) || 0))}
            />
          </label>
          <label className="mac-field-inline">
            排除 QQ
            <input
              className="mac-input"
              value={cfg.mpDreamArenaExcludeQQs}
              placeholder="多个用逗号分隔"
              onChange={(e) => update('mpDreamArenaExcludeQQs', e.target.value)}
            />
          </label>
          <label className="mac-field-inline">
            前 200 查找 QQ
            <input
              className="mac-input"
              value={cfg.mpDreamArenaSpecifyQQs}
              placeholder="多个用逗号分隔"
              onChange={(e) => update('mpDreamArenaSpecifyQQs', e.target.value)}
            />
          </label>
          <label className="mac-field-inline">
            指定排名
            <input
              className="mac-input"
              type="number"
              min={0}
              max={200}
              value={cfg.mpDreamArenaPkIndex}
              onChange={(e) => update('mpDreamArenaPkIndex', Math.max(0, Math.min(200, Number(e.target.value) || 0)))}
            />
          </label>
          <label className="mac-field-inline">
            排名战力上限
            <input
              className="mac-input"
              type="number"
              min={0}
              value={cfg.mpDreamArenaPkPower}
              onChange={(e) => update('mpDreamArenaPkPower', Math.max(0, Number(e.target.value) || 0))}
            />
          </label>
          <label className="mac-field-inline">
            <input
              type="checkbox"
              className="mac-checkbox"
              checked={cfg.mpDreamArenaMonthRewardSkip}
              onChange={(e) => update('mpDreamArenaMonthRewardSkip', e.target.checked)}
            />
            月榜已第一时跳过指定排名
          </label>
          <label className="mac-field-inline">
            指定 QQ
            <input
              className="mac-input"
              value={cfg.mpDreamArenaPkQQNumbers}
              onChange={(e) => update('mpDreamArenaPkQQNumbers', e.target.value)}
            />
          </label>
          <label className="mac-field-inline">
            QQ 战力上限
            <input
              className="mac-input"
              type="number"
              min={0}
              value={cfg.mpDreamArenaPkQQPower}
              onChange={(e) => update('mpDreamArenaPkQQPower', Math.max(0, Number(e.target.value) || 0))}
            />
          </label>
          <label className="mac-field-inline">
            自身排名门槛
            <input
              className="mac-input"
              type="number"
              min={0}
              value={cfg.mpDreamArenaMinSelfRank}
              onChange={(e) => update('mpDreamArenaMinSelfRank', Math.max(0, Number(e.target.value) || 0))}
            />
          </label>
          <button
            type="button"
            className="mac-btn"
            onClick={() =>
              run(async () => {
                const r = await api.nativeAction(id, 'mp_arena', 'rank_query', { maxRank: 200 });
                return r.result.message;
              })
            }
          >
            查询前 200 排行榜
          </button>
        </fieldset>

        <fieldset className="mac-fieldset">
          <legend>防守与队伍管理</legend>
          <label className="mac-field-inline">
            阵容 1
            <input
              className="mac-input"
              value={cfg.mpDreamArenaGroup1}
              onChange={(e) => update('mpDreamArenaGroup1', e.target.value)}
            />
          </label>
          <label className="mac-field-inline">
            阵容 2
            <input
              className="mac-input"
              value={cfg.mpDreamArenaGroup2}
              onChange={(e) => update('mpDreamArenaGroup2', e.target.value)}
            />
          </label>
          <label className="mac-field-inline">
            阵容 3
            <input
              className="mac-input"
              value={cfg.mpDreamArenaGroup3}
              onChange={(e) => update('mpDreamArenaGroup3', e.target.value)}
            />
          </label>
          <label className="mac-field-inline">
            <input
              type="checkbox"
              className="mac-checkbox"
              checked={cfg.mpDreamArenaAutoUnset}
              onChange={(e) => update('mpDreamArenaAutoUnset', e.target.checked)}
            />
            自动下阵防守队伍
          </label>
          <label className="mac-field-inline">
            队伍
            <select className="mac-select" value={team} onChange={(e) => setTeam(Number(e.target.value) as 1 | 2 | 3 | 4)}>
              {[1, 2, 3, 4].map((i) => (
                <option key={i} value={i}>
                  {i}
                </option>
              ))}
            </select>
          </label>
          <button
            type="button"
            className="mac-btn"
            onClick={() =>
              run(async () => {
                const r = await api.arenaPanel<{ group1?: string; group2?: string; group3?: string }>(
                  id,
                  'loadingTeam',
                  { teamIndex: team },
                );
                setCfg((prev) => ({
                  ...prev,
                  mpDreamArenaGroup1: r.group1 ?? prev.mpDreamArenaGroup1,
                  mpDreamArenaGroup2: r.group2 ?? prev.mpDreamArenaGroup2,
                  mpDreamArenaGroup3: r.group3 ?? prev.mpDreamArenaGroup3,
                }));
                setDirty(true);
                return '已加载游戏中配置';
              })
            }
          >
            加载游戏中配置
          </button>
          {(['up', 'down'] as const).map((a) => (
            <button
              key={a}
              type="button"
              className="mac-btn"
              onClick={() =>
                run(async () => {
                  if (a === 'up') await save();
                  await api.arenaPanel(id, a, { teamIndex: team });
                  return `队伍 ${team} 已${a === 'up' ? '上阵' : '下阵'}`;
                })
              }
            >
              {a === 'up' ? '一键上阵' : '一键下阵'}
            </button>
          ))}
        </fieldset>

        <div>
          <button
            type="button"
            className="mac-btn mac-btn--primary"
            onClick={() =>
              run(async () => {
                await save();
                return '已保存竞技场规则';
              })
            }
          >
            保存规则
          </button>
        </div>

        <fieldset className="mac-fieldset">
          <legend>挖矿时间计算</legend>
          <label className="mac-field-inline">
            矿工 ID
            <input className="mac-input" value={miners} onChange={(e) => setMiners(e.target.value)} placeholder="1,2;3,4" />
          </label>
          <label className="mac-field-inline">
            装备 ID
            <input className="mac-input" value={gear} onChange={(e) => setGear(e.target.value)} placeholder="1,2;3,4" />
          </label>
          <label className="mac-field-inline">
            <input type="checkbox" className="mac-checkbox" checked={csv} onChange={(e) => setCsv(e.target.checked)} />
            导出 CSV
          </label>
          <button type="button" className="mac-btn" onClick={() => calculate('3')}>
            导出矿工以及装备信息
          </button>
          <button type="button" className="mac-btn" onClick={() => calculate('0')}>
            导出限时队伍信息
          </button>
          <button type="button" className="mac-btn" onClick={() => calculate('1')}>
            导出常驻队伍信息
          </button>
        </fieldset>
      </fieldset>
      {message && <p className="mac-notice mac-notice--info" role="status">{message}</p>}
    </details>
  );
}
