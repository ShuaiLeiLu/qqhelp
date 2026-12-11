export const newOrderLines: Record<string, string> = {
  special_order: '1-7=1,2,3',
  normal_order: '1-7=',
  order_submit_limit: '1-7=5',
  order_abandon_when: '1-7=20',
};

function dayRange(raw: string) {
  if (raw.includes('-')) {
    const [start, end] = raw.split('-').map(Number);
    if (!Number.isFinite(start) || !Number.isFinite(end) || end < start) return '';
    return start === end ? String(start) : start + '-' + end;
  }
  const days = raw.split(',').map(Number);
  const sorted = [...days].sort((a, b) => a - b);
  // The original checks adjacency after sorting, but emits the original endpoints.
  return days.length > 1 && sorted.every((n, i) => !i || n === sorted[i - 1] + 1)
    ? days[0] + '-' + days[days.length - 1] : days.join(',');
}

export function readWeekOrders(week: Record<string, unknown>) {
  const result: Record<string, string[]> = {};
  for (const key of Object.keys(newOrderLines)) {
    const raw = week[key];
    const rows: string[] = [];
    result[key] = rows;
    if (!raw || typeof raw !== 'string') continue;
    for (const line of raw.split('|')) {
      const [days, value] = line.split('=');
      let payload: string;
      if (key === 'special_order' || key === 'normal_order') {
        if (value === undefined) { rows.length = 0; break; }
        if (key === 'special_order') {
          // Recognize the three-type range saved by the earlier local editor.
          payload = value === '1-3' ? '1,2,3' : value.split(',').map(Number).join(',');
        } else {
          const parts = new Map<string, number>();
          for (const token of value.split(',')) {
            if (/^[光分量]:/.test(token)) parts.set(token[0], Number(token.slice(2)));
          }
          payload = ['光', '分', '量'].filter(k => parts.has(k)).map(k => k + ':' + parts.get(k)).join(',');
        }
      } else payload = String(Number(value));
      rows.push(dayRange(days) + '=' + payload);
    }
  }
  return result;
}

export function describeWeekOrder(key: string, line: string) {
  const [days, value] = line.split('=');
  if (value === undefined) return '配置格式错误';
  const dayNames = ['', '周一', '周二', '周三', '周四', '周五', '周六', '周日'];
  const ranged = days.includes('-');
  const when = days.split(ranged ? '-' : ',').map(d => dayNames[Number(d)] ?? '').join(ranged ? '至' : '、');
  if (key === 'order_abandon_when') return when + ' ' + value + '点后放弃果实不足的订单';
  if (key === 'order_submit_limit') return when + (ranged || days.includes(',') ? '每天' : '') + '最多提交' + value + '单';
  if (key === 'special_order') {
    const types: Record<string,string> = { '1': '金币', '2': '点券', '3': '节气点' };
    return when + '提交' + value.split(',').map(t => (types[t] ?? '类型' + t) + '类型').join('、');
  }
  const conditions = value.split(',').map(s => s.replace(/^光:/, '阳光系数≥').replace(/^分:/, '果实末位≤').replace(/^量:/, '果实需求量≥'));
  return when + '提交满足 ' + conditions.join(' 且 ') + ' 的订单';
}
