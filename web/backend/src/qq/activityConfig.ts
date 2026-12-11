type Row = Record<string, unknown>;

export function makeActivityRows(farm: Row[], ranch: Row[]) {
  return ([['农场', farm], ['牧场', ranch]] as const).flatMap(([source, entries]) => entries.map(entry => {
    const isFarm = source === '农场';
    const kind = isFarm ? entry.activityType : entry.activity_type;
    const fields = Object.fromEntries(Object.entries(entry).filter(([key]) =>
      !['TASK_ARR_', 'TARGET_ARR_', 'TIME_GAP', 'TIME_ARR', 'config'].some(prefix => key.startsWith(prefix))));
    return {
      source,
      module: (isFarm ? entry.activitymodule || entry.moduleABName : entry.activity_module || entry.module_abname) || '',
      playType: Array.isArray(kind) ? kind.join(',') : typeof kind === 'string' ? kind.replace(/[\[\]'"]/g, '').trim() : String(kind || ''),
      name: entry.name || entry.activityname || entry.abname || '',
      start_time: '',
      expire_time: '',
      ...fields,
    };
  }));
}

function timeNumber(value: unknown) {
  const parts = String(value || '').match(/(\d{4})-(\d{1,2})-(\d{1,2})(?:\s+(\d{1,2}):(\d{1,2})(?::(\d{1,2}))?)?/);
  return parts ? Number(parts.slice(1).map(v => (v || '00').padStart(2, '0')).join('')) : 0;
}

function activeAt(seconds: number) {
  const clock = new Date((seconds + 28800) * 1000).toISOString().slice(0, 19).replace('T', ' ');
  const now = timeNumber(clock);
  return (row: Row) => {
    const start = timeNumber(row.start_time);
    const end = timeNumber(row.expire_time);
    return start > 0 && start <= now && now <= end;
  };
}

export function activeActivityModules(rows: ReturnType<typeof makeActivityRows>, seconds: number) {
  return new Set(rows.filter(activeAt(seconds)).map(r => r.module).filter(Boolean));
}

export function queryActivityRows(rows: ReturnType<typeof makeActivityRows>, options: Record<string, unknown>, seconds: number) {
  const active = activeAt(seconds);
  const search = String(options.search || '').trim().toLowerCase();
  const field = String(options.sortField || 'start_time');
  const direction = options.sortAsc === false || options.sortAsc === 'false' ? -1 : 1;
  const sorted = rows.filter(row => {
    if (options.source === 'farm' && row.source !== '农场' || options.source === 'ranch' && row.source !== '牧场') return false;
    if (search) {
      try { if (!JSON.stringify(row).toLowerCase().includes(search)) return false; }
      catch { return false; }
    }
    if (!(options.onlyActive === true || options.onlyActive === 'true')) return true;
    return active(row);
  }).sort((a, b) => {
    const av = (a as Row)[field];
    const bv = (b as Row)[field];
    if (field === 'start_time' || field === 'expire_time') return direction * (timeNumber(av) - timeNumber(bv));
    const an = Number(av);
    const bn = Number(bv);
    if (!Number.isNaN(an) && !Number.isNaN(bn) && String(an) === String(av).trim() && String(bn) === String(bv).trim()) return direction * (an - bn);
    return direction * String(av ?? '').localeCompare(String(bv ?? ''));
  });
  const pageSize = Math.max(10, Math.min(500, Number(options.pageSize) || 50));
  const page = Math.max(1, Number(options.page) || 1);
  const start = (page - 1) * pageSize;
  return { isok: true, total: sorted.length, page, pageSize, rows: sorted.slice(start, start + pageSize) };
}
