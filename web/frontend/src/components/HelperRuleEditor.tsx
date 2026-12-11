import { useEffect, useRef, useState } from 'react';

export type HelperRuleEdit = { key: string; index: number; line: string; weekly: boolean };
const fertilizers = [
  [1, '普通'],
  [2, '高速'],
  [3, '极速'],
  [7, '飞速'],
  [30, '普通有机'],
  [31, '高速有机'],
  [32, '极速有机'],
  [33, '飞速有机'],
  [36, '高速点券'],
  [37, '极速点券'],
  [38, '飞速点券'],
] as const;
const seeds = [
  ['#1', '时光种子'],
  ['#2', '本期节气'],
  ['#3', '美食材料'],
  ['#4', '加工坊'],
  ['#5', '运输机'],
  ['#6', '本期高级'],
  ['#8', '未点亮'],
];
const days = ['周一', '周二', '周三', '周四', '周五', '周六', '周日'];

export function HelperRuleEditor({
  crops,
  edit,
  label,
  onCancel,
  onSave,
}: {
  crops: { id: number; name: string; isRed?: number }[];
  edit: HelperRuleEdit;
  label: string;
  onCancel: () => void;
  onSave: (s: string, destination?: string) => void;
}) {
  const [line, setLine] = useState(() => {
    // Earlier versions of this editor wrote a range for special order types.
    if (edit.key !== 'special_order') return edit.line;
    return edit.line.replace(/=([1-3])-([1-3])$/, (original, a, b) => Number(b) >= Number(a)
      ? '=' + ['1', '2', '3'].slice(Number(a) - 1, Number(b)).join(',') : original);
  }),
    [query, setQuery] = useState(''),
    [seedTab, setSeedTab] = useState<'category' | 'search'>('category'),
    [warning, setWarning] = useState('');
  const [left = '', right = ''] = line.split('='),
    fields = left.split(/[:：]/),
    weekly = edit.weekly,
    plant = edit.key.endsWith('_plant');
  const [preharvest, setPreharvest] = useState(edit.key.includes('preharvest'));
  const [stageRange, setStageRange] = useState('5');
  const fertilizer = !plant && !weekly;
  const dialog = useRef<HTMLDialogElement>(null);
  useEffect(() => {
    const element = dialog.current;
    element?.showModal();
    return () => element?.close();
  }, []);
  const stages = fertilizer && !preharvest;
  const search = query.trim().toLowerCase();
  const matches = plant && seedTab === 'search' ? crops.filter(c =>
    !search || String(c.id).includes(search) || c.name?.toLowerCase().includes(search)).slice(0, 50) : [];
  const landMax = edit.key.startsWith('vip_') ? 10 : 48;
  const list = (value: string) => value.split(/[ ,.;，；]+/).filter(Boolean);
  function toggle(value: string, token: string) {
    const items = list(value);
    const index = items.indexOf(token);
    if (index < 0) items.push(token);
    else items.splice(index, 1);
    return items.join(',');
  }
  const apply = (a: string, b: string) => setLine(a + '=' + b);
  const changePart = (pos: number, text: string) => {
    const r = [...fields];
    r[pos] = text;
    apply(r.join(':'), right);
  };
  function range(i: number, name: string, max?: number) {
    const [first = '1', last = first] = (fields[i] ?? '1').split('-');
    return (
      <label>
        {name}{' '}
        <input
          aria-label={name + '起点'}
          type="number"
          min="1"
          max={max}
          value={Number(first) || 1}
          onChange={(e) => changePart(i, e.target.value + '-' + last)}
        />
        至{' '}
        <input
          aria-label={name + '终点'}
          type="number"
          min="1"
          max={max}
          value={Number(last) || 1}
          onChange={(e) => changePart(i, first + '-' + e.target.value)}
        />
      </label>
    );
  }
  const selectedDays = new Set(
    list(left).flatMap((s) => {
      const [a, b = a] = s.split('-').map(Number);
      return days.flatMap((_, i) => (i + 1 >= a && i + 1 <= b ? [String(i + 1)] : []));
    }),
  );
  const conditionParts = right.split(',').filter(Boolean);
  const conditions = Object.fromEntries(conditionParts.map(s => s.split(/[:：]/)));
  const hint = weekly ? '星期范围=条件' : plant ? '地号范围=种子编号或种子组' : '地号:季数[:阶段]=化肥编号';
  function moveSeed(index: number, delta: number) {
    const values = list(right),
      target = index + delta;
    [values[index], values[target]] = [values[target], values[index]];
    apply(left, values.join(','));
  }
  function save() {
    const validRange = (s: string, max = Infinity) =>
      list(s).length > 0 &&
      list(s).every((p) => /^\d+(?:-\d+)?$/.test(p) && p.split('-').every((v) => +v >= 1 && +v <= max));
    if (weekly && !selectedDays.size) {
      setWarning('请至少选择一天');
      return;
    }
    if (edit.key === 'normal_order' && !right) {
      setWarning('请至少设置一个提交条件');
      return;
    }
    if (edit.key === 'special_order' && !right) {
      setWarning('请至少选择一种订单类型');
      return;
    }
    if (!right || !validRange(fields[0], weekly ? 7 : landMax)) {
      setWarning('请填写有效范围和规则值');
      return;
    }
    if (
      !weekly &&
      !plant &&
      (!validRange(fields[1] ?? '') ||
        (stages && !validRange(fields[2] ?? '', 7)) ||
        !fertilizers.some(([v]) => v === +right))
    ) {
      setWarning('请检查季数、阶段和化肥');
      return;
    }
    if (plant && !list(right).every((s) => /^#?[1-9]\d*$/.test(s))) {
      setWarning('种子编号或种子组无效');
      return;
    }
    if (
      weekly &&
      (edit.key === 'special_order'
        ? !list(right).length || !list(right).every(type => ['1','2','3'].includes(type))
        : edit.key === 'normal_order'
          ? !conditionParts.length || !conditionParts.every(part => {
            const [key, raw] = part.split(/[:：]/);
            const n = Number(raw);
            if (!raw?.trim() || !Number.isFinite(n)) return false;
            if (key === '光') return n >= 9 && n <= 14;
            if (key === '分') return n >= 0 && n <= 9;
            return key === '量' && n >= 1;
          })
          : !right.trim() || !Number.isFinite(Number(right)) ||
            Number(right) < (edit.key === 'order_submit_limit' ? 1 : 0) ||
            (edit.key === 'order_abandon_when' && Number(right) > 23))
    ) {
      setWarning('请检查星期对应的规则值');
      return;
    }
    if (weekly) {
      const ordered = [...selectedDays].map(Number).sort((a, b) => a - b);
      const lastDay = ordered[ordered.length - 1];
      const daysText = ordered.length > 1 && lastDay - ordered[0] + 1 === ordered.length
        ? ordered[0] + '-' + lastDay : ordered.join(',');
      const conditionsText = ['光', '分', '量'].filter(key => conditions[key] != null && conditions[key] !== '')
        .map(key => key + ':' + Number(conditions[key])).join(',');
      const payload = edit.key === 'normal_order' ? conditionsText : edit.key === 'special_order' ? right : String(Number(right));
      onSave(daysText + '=' + payload);
    } else if (fertilizer) {
      const ranges = fields.slice(0, stages ? 3 : 2).map(field => {
        if (!/^\d+(?:-\d+)?$/.test(field)) return field;
        const [a, b = a] = field.split('-').map(Number);
        return a === b ? String(a) : Math.min(a, b) + '-' + Math.max(a, b);
      });
      const prefix = edit.key.startsWith('vip_') ? 'vip_' : 'farm_';
      onSave(ranges.join(':') + '=' + right, prefix + (preharvest ? 'preharvest_fertilize' : 'fertilize'));
    } else if (plant && /^\d+-\d+$/.test(left)) {
      const [a, b] = left.split('-').map(Number);
      onSave((a === b ? String(a) : [Math.min(a, b), Math.max(a, b)].join('-')) + '=' + right);
    } else onSave(line.trim());
  }
  return (
    <dialog ref={dialog} aria-label={'编辑' + label} onCancel={event => { event.preventDefault(); onCancel(); }}>
    <fieldset>
      <legend>编辑{label}</legend>
      {!weekly && (
        <div>
          {range(0, '土地', landMax)}
          {fertilizer && <label>施肥方式 <select value={preharvest ? 'preharvest' : 'stage'}
            onChange={e => {
              const next = e.target.value === 'preharvest';
              if (next) setStageRange(fields[2] || '5');
              apply((next ? fields.slice(0, 2) : [...fields.slice(0, 2), stageRange]).join(':'), right);
              setPreharvest(next);
            }}>
            <option value="stage">按阶段施肥</option>
            <option value="preharvest">收获前施肥</option>
          </select></label>}
          {fertilizer && range(1, '季数')}
          {stages && range(2, '阶段', 7)}
        </div>
      )}
      {plant && (
        <>
          <ol>
            {list(right).map((token, i) => (
              <li key={i}>
                {seeds.find(([v]) => v === token)?.[1] ?? crops.find(c => String(c.id) === token)?.name ?? '种子'} ({token}){' '}
                <button aria-label={'上移 ' + token} disabled={i === 0} onClick={() => moveSeed(i, -1)}>
                  ↑
                </button>
                <button
                  aria-label={'下移 ' + token}
                  disabled={i === list(right).length - 1}
                  onClick={() => moveSeed(i, 1)}
                >
                  ↓
                </button>
                <button
                  aria-label={'移除 ' + token}
                  onClick={() => apply(left, toggle(right, token))}
                >
                  移除
                </button>
              </li>
            ))}
          </ol>
          <button type="button" aria-pressed={seedTab === 'category'} onClick={() => setSeedTab('category')}>种子分类</button>
          <button type="button" aria-pressed={seedTab === 'search'} onClick={() => setSeedTab('search')}>自选种子</button>
          {seedTab === 'category' ? <div>
            {seeds.map(([v, name]) => (
              <label key={v}>
                <input
                  type="checkbox"
                  checked={list(right).includes(v)}
                  onChange={() => apply(left, toggle(right, v))}
                />
                {name}{' '}
              </label>
            ))}
          </div> : <>
          <label>
            搜索可选种子 <input value={query} placeholder="输入种子名称或 ID 搜索..." onChange={(e) => setQuery(e.target.value)} />
          </label>
          {query && <button type="button" onClick={() => setQuery('')}>清空搜索</button>}
          {matches.map((c) => (
            <label key={c.id}>
              <input
                type="checkbox"
                checked={list(right).includes(String(c.id))}
                onChange={() => apply(left, toggle(right, String(c.id)))}
              />
              {c.name || '种子' + c.id} ({c.id}) {c.isRed !== undefined && (['普', '红', '黑', '金', '紫晶', '蓝晶', '黑晶'][c.isRed] ?? '普')}
            </label>
          ))}
          {query && !matches.length && <p>没有匹配的种子</p>}
          </>}
        </>
      )}
      {!weekly && !plant && (
        <label>
          化肥{' '}
          <select value={right} onChange={(e) => apply(left, e.target.value)}>
            {fertilizers.map(([v, name]) => (
              <option key={v} value={v}>
                {name}
              </option>
            ))}
          </select>
        </label>
      )}
      {weekly && (
        <div>
          {days.map((day, i) => (
            <label key={day}>
              <input
                type="checkbox"
                checked={selectedDays.has(String(i + 1))}
                onChange={() => apply(toggle([...selectedDays].join(','), String(i + 1)), right)}
              />
              {day}{' '}
            </label>
          ))}
        </div>
      )}
      {weekly &&
        (edit.key === 'normal_order' ? (
          ['光', '分', '量'].map((k, i) => (
            <label key={k}>
              {['最低阳光', '需求数量末位上限', '最低果实需求'][i]}
              <input
                type="number"
                min={[9, 0, 1][i]}
                max={[14, 9, undefined][i]}
                step="any"
                value={conditions[k] ?? ''}
                onChange={(e) => {
                  const next = { ...conditions, [k]: e.target.value };
                  apply(
                    left,
                    ['光', '分', '量']
                      .filter((s) => next[s])
                      .map((s) => s + ':' + next[s])
                      .join(','),
                  );
                }}
              />
            </label>
          ))
        ) : edit.key === 'special_order' ? (
          <fieldset>
            <legend>特殊单类型</legend>
            {['金币类型', '点券类型', '节气点类型'].map((name, i) => {
              const token = String(i + 1);
              return <label key={token}><input type="checkbox" checked={list(right).includes(token)}
                onChange={() => apply(left, toggle(right, token))} />{name}</label>;
            })}
          </fieldset>
        ) : (
          <label>
            {label}{' '}
            <input
              type="number"
              min={edit.key === 'order_submit_limit' ? 1 : 0}
              max={edit.key === 'order_submit_limit' ? undefined : 23}
              step="any"
              value={right}
              onChange={(e) => apply(left, e.target.value)}
            />
          </label>
        ))}
      <div>
        <label>
          {hint}
          <input value={line} onChange={(e) => setLine(e.target.value)} />
        </label>
      </div>
      <button onClick={onCancel}>取消</button>
      <button onClick={save}>确定</button>
      {warning && <p role="alert">{warning}</p>}
    </fieldset>
    </dialog>
  );
}
