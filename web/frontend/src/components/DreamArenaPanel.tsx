import { useEffect, useState } from 'react';
import { api } from '../api';

const plugin = '梦幻竞技场_戒_1_3_2';
type Rule = Record<string, unknown>;
const modes = { '3': '基础信息', '0': '限时', '1': '常驻' } as const;
const releases = {
  '1.2.0': '2026-02-04　增加防守队定时上下阵，修正非定时 PK 开始时间。',
  '1.2.1': '2026-03-01　修正排行榜变化识别。',
  '1.2.2': '2026-03-02　更新复仇记录读取，发布五天临时授权。',
  '1.3.0': '2026-03-06　增加当月第一后停止指定排名挑战的选项。',
  '1.3.1': '2026-03-07　修正偶发刷新错误和排名缓存。',
  '1.3.2': '2026-03-20　修正自动上下阵。',
  功能总叙述: '四支队伍上下阵、限时与常驻挖矿计算、矿工装备导出、定点 PK、指定 QQ 或排名挑战及防守调度。',
};
type Mode = keyof typeof modes;

function csvField(value: unknown): string {
  const text = typeof value === 'string' && /^\s*[=+@-]/u.test(value) ? "'" + value : String(value ?? '');
  return /[",\r\n]/.test(text) ? '"' + text.replaceAll('"', '""') + '"' : text;
}

function download(rows: Rule[], qq: string, mode: Mode) {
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
  // 沿用原面板的数据行尾逗号与 LF；逐格编码以保留名称和技能文本的边界。
  const csv =
    [
      '队伍,id,星级,名称,职级,寻宝,体力,效率,负重,技能1,技能2,技能3,技能4',
      ...rows.map((r) => keys.map((k) => csvField(r[k])).join(',') + ','),
    ].join('\n') + '\n';
  const url = URL.createObjectURL(new Blob([csv], { type: 'text/csv;charset=utf-8' }));
  const a = document.createElement('a');
  a.href = url;
  a.download = `矿工数据_${qq}_${modes[mode]}.csv`;
  a.click();
  setTimeout(() => URL.revokeObjectURL(url), 1000);
}
export function DreamArenaPanel({ id }: { id: number }) {
  const [rule, setRule] = useState<Rule>({});
  const [enabled, setEnabled] = useState(false);
  const [ready, setReady] = useState(false);
  const [busy, setBusy] = useState(false);
  const [message, setMessage] = useState('');
  const [team, setTeam] = useState(1);
  const [miners, setMiners] = useState('');
  const [gear, setGear] = useState('');
  const [csv, setCsv] = useState(true);
  const [dirty, setDirty] = useState(false);
  const [excludeText, setExcludeText] = useState('');
  const [authorized, setAuthorized] = useState(false);
  const [version, setVersion] = useState<keyof typeof releases>('功能总叙述');
  useEffect(() => {
    let current = true;
    api
      .arenaConfig(id)
      .then(async ({ config }) => {
        if (!current) return;
        setEnabled(config[plugin].enabled);
        setRule(config[plugin].rule);
        const excluded = config[plugin].rule.excludeQQs;
        setExcludeText(Array.isArray(excluded) ? excluded.join(', ') : '');
        try {
          if (config[plugin].rule.encrypted) {
            const state = await api.arenaPanel<{ authorized: boolean; special: boolean }>(id, 'checkAuth');
            if (current) {
              setAuthorized(state.authorized);
            }
          }
        } finally {
          if (current) setReady(true);
        }
      })
      .catch((err) => {
        if (current) setMessage(String(err));
      });
    return () => {
      current = false;
    };
  }, [id]);
  const update = (key: string, value: unknown) => {
    if (key === 'encrypted') setAuthorized(false);
    setRule((r) => ({ ...r, [key]: value }));
    setDirty(true);
  };
  const save = async () => {
    if (dirty) {
      await api.saveTimePlugin(id, plugin, enabled, rule);
      setDirty(false);
    }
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
  const input = (key: string, label: string, type = 'text') => (
    <label key={key}>
      {label}{' '}
      <input
        type={type}
        step={type === 'time' ? 1 : undefined}
        value={String(rule[key] ?? '')}
        onChange={(e) => {
          const value = e.target.value;
          update(key, type === 'time' && value.length === 5 ? value + ':00' : value);
        }}
      />
    </label>
  );
  const toggle = (key: string, label: string) => (
    <label>
      <input type="checkbox" checked={!!rule[key]} onChange={(e) => update(key, e.target.checked)} /> {label}
    </label>
  );
  const calculate = (mode: Mode) =>
    run(async () => {
      const r = await api.arenaPanel<{ teamList: Rule[]; uin: string }>(id, 'calculationTime', {
        type: mode,
        miners,
        gear,
      });
      if (csv && r.teamList.length) download(r.teamList, r.uin, mode);
      return `矿山${modes[mode]} · ${r.teamList.length} 行${csv && r.teamList.length ? '，已导出 CSV' : '，详见执行日志'}`;
    });
  return (
    <details className="module-card">
      <summary>梦幻竞技场[戒] 1.3.2 · 规则与队伍</summary>
      <fieldset disabled={busy || !ready}>
        <p>
          <label>
            <input
              type="checkbox"
              checked={enabled}
              onChange={(e) => {
                setEnabled(e.target.checked);
                setDirty(true);
              }}
            />
            启用插件
          </label>
          {input('encrypted', '激活码', 'password')}{' '}
          <button
            onClick={() =>
              run(async () => {
                await save();
                setAuthorized(false);
                const state = await api.arenaPanel<{ authorized: boolean; special: boolean }>(id, 'checkAuth');
                setAuthorized(state.authorized);
                return '激活成功';
              })
            }
          >
            激活
          </button>
          {authorized && <span> 已授权</span>}
        </p>
        <fieldset>
          <legend>定时挑战与查榜</legend>
          {toggle('is_time', '定点 PK 剩余次数')} {input('time', '时间')}{' '}
          {input('power', '定点战力上限', 'number')}
          <label>
            排除 QQ{' '}
            <input
              value={excludeText}
              onChange={(e) => setExcludeText(e.target.value)}
              onBlur={() => update('excludeQQs', excludeText.split(',').map(x => x.trim()).filter(Boolean))}
            />
          </label>
          {input('specify_qq', '前 200 查找 QQ')} {!!rule.specify_qq && input('refreshTime', '查榜间隔（秒）', 'number')}
          {toggle('is_rank', '查看自身排名变化')} {!!rule.is_rank && input('rank_refreshTime', '排名间隔（秒）', 'number')}
        </fieldset>
        <fieldset>
          <legend>非定时挑战</legend>
          {toggle('is_one', '启用指定目标')}
          {!!rule.is_one && <>
            {input('startTime', '开始', 'time')} {input('endTime', '结束', 'time')}
            <label>
              指定排名{' '}
              <input
                type="number"
                min={1}
                max={200}
                value={String(rule.pkIndex ?? '')}
                onChange={(e) =>
                  update('pkIndex', e.target.value ? Math.max(1, Math.min(200, Number(e.target.value))) : '')
                }
              />
            </label>
            {input('pkPower', '排名战力上限', 'number')} {toggle('monthReward', '月榜已第一时跳过指定排名')}
            {input('pkQQNumber', '指定 QQ')} {input('pkQQPower', 'QQ 战力上限', 'number')}
            {toggle('is_pk_qq', '目标进入前 200 才刷新')} {input('attack', '自身排名门槛', 'number')}
            {input('pkTime', '挑战后等待（分钟）', 'number')} {input('scope', '目标附近名次', 'number')}
            {input('scopePower', '附近战力上限', 'number')}
          </>}
          {Number(rule.scope) > 0 && toggle('approaching', '逐渐逼近')}
        </fieldset>
        <fieldset>
          <legend>防守与队伍管理</legend>
          {[1, 2, 3].map((i) => input('group' + i, '阵容 ' + i))}
          {toggle('auto_team', '自动上阵防守队伍')} {!!rule.auto_team && input('autoTime', '上阵时间', 'time')}
          {toggle('up_team', '自动下阵防守队伍')} {!!rule.up_team && input('upTime', '下阵时间', 'time')}
          <label>
            队伍{' '}
            <select value={team} onChange={(e) => setTeam(Number(e.target.value))}>
              {[1, 2, 3, 4].map((i) => (
                <option key={i}>{i}</option>
              ))}
            </select>
          </label>
          <button
            onClick={() =>
              run(async () => {
                const r = await api.arenaPanel<Rule>(id, 'loadingTeam', { teamIndex: team });
                setRule((prev) => ({ ...prev, ...r }));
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
              onClick={() =>
                run(async () => {
                  if (a === 'up') await save();
                  await api.arenaPanel(id, a, { teamIndex: team });
                  return '队伍 ' + team + ' 已' + (a === 'up' ? '上阵' : '下阵');
                })
              }
            >
              {a === 'up' ? '一键上阵' : '一键下阵'}
            </button>
          ))}
        </fieldset>
        <button
          onClick={() =>
            run(async () => {
              await save();
              return '已保存竞技场规则';
            })
          }
        >
          保存规则
        </button>
        {Array.isArray(rule.excludeQQs) && rule.excludeQQs.includes('无限PK次数') && (
          <fieldset>
            <legend>原包特殊次数分支</legend>
            {input('pk_num', '回放次数', 'number')}
            {authorized && <button
              onClick={() =>
                setMessage(
                  `离线回放：原包计划重复 ${Math.max(0, Math.ceil(Number(rule.pk_num) || 0))} 次。本地发起请求 0 次。`,
                )
              }
            >
              无限PK次数（离线回放）
            </button>}
          </fieldset>
        )}
        <fieldset>
          <legend>挖矿时间计算</legend>
          <label>
            矿工 ID <input value={miners} onChange={(e) => setMiners(e.target.value)} placeholder="1,2;3,4" />
          </label>
          <label>
            装备 ID <input value={gear} onChange={(e) => setGear(e.target.value)} placeholder="1,2;3,4" />
          </label>
          <label>
            <input type="checkbox" checked={csv} onChange={(e) => setCsv(e.target.checked)} />
            导出 CSV
          </label>
          <button onClick={() => calculate('3')}>导出矿工以及装备信息</button>
          <button onClick={() => calculate('0')}>导出限时队伍信息</button>
          <button onClick={() => calculate('1')}>导出常驻队伍信息</button>
        </fieldset>
      </fieldset>
      <p role="status">{message}</p>
      <details>
        <summary>版本记录与作者赞赏</summary>
        <label>
          选择版本{' '}
          <select value={version} onChange={(e) => setVersion(e.target.value as keyof typeof releases)}>
            {Object.keys(releases).map((v) => (
              <option key={v}>{v}</option>
            ))}
          </select>
        </label>
        <p>{releases[version]}</p>
        <p>原作者说明为微信赞赏 50 元可永久激活付费功能。激活码由原作者提供。</p>
        <a href="/api/dream-arena/donation.png" target="_blank" rel="noreferrer">
          查看原包作者赞赏码
        </a>
      </details>
    </details>
  );
}
