import React, { useEffect, useMemo, useState } from 'react';
import { api, type SharkCatalog, type SharkFeature, type SharkPlugin, type SharkPluginUserState } from '../api';
import { IconChevron, IconPlugin, IconSearch } from './Icons';
import { TablePager, usePagination } from './MacControls';

function SharkKeysTable({
  fid,
  keys,
  rule,
  onChange,
}: {
  fid: string;
  keys: SharkFeature['keys'];
  rule?: Record<string, unknown>;
  onChange: (key: string, val: unknown) => void;
}) {
  const pager = usePagination(keys, 10, fid);
  return (
    <>
      <table className="shark-keys">
        <thead>
          <tr><th>配置键</th><th>当前值</th><th>说明</th></tr>
        </thead>
        <tbody>
          {pager.pageItems.map((k) => {
            const curVal = rule && k.key in rule ? rule[k.key] : k.def;
            return (
              <tr key={k.key}>
                <td><code>{k.key}</code></td>
                <td>
                  {typeof k.def === 'boolean' ? (
                    <input
                      type="checkbox"
                      checked={Boolean(curVal)}
                      onChange={(e) => onChange(k.key, e.target.checked)}
                    />
                  ) : typeof k.def === 'number' ? (
                    <input
                      type="number"
                      style={{ width: 84, fontSize: 12 }}
                      value={Number(curVal ?? 0)}
                      onChange={(e) => onChange(k.key, Number(e.target.value))}
                    />
                  ) : (
                    <code className="shark-key-def">{JSON.stringify(curVal)}</code>
                  )}
                </td>
                <td>{k.desc}</td>
              </tr>
            );
          })}
        </tbody>
      </table>
      <TablePager pagination={pager} pageSizeOptions={[10, 20, 50]} compact />
    </>
  );
}

interface SharkViewProps {
  accountId?: number | null;
}

/**
 * 插件功能（shark 功能库 + 1:1 可执行引擎）：
 *   - 25 个鲨鱼助手插件（QuickJS^0x7B + rule.vue + shark.json5 全量解码，剥离非官方外连）
 *   - 支持按账号独立启用/停用、修改并持久化配置键、点击「立即执行」调用官方 CGI 并回显结果
 */
export function SharkView({ accountId }: SharkViewProps) {
  const [catalog, setCatalog] = useState<SharkCatalog | null>(null);
  const [accCfg, setAccCfg] = useState<Record<string, SharkPluginUserState>>({});
  const [runningId, setRunningId] = useState<string | null>(null);
  const [toast, setToast] = useState('');
  const [error, setError] = useState('');
  const [domain, setDomain] = useState<'farm' | 'ranch'>('farm');
  const [query, setQuery] = useState('');
  const [openPlugins, setOpenPlugins] = useState<Set<string>>(new Set());
  const [openFeatures, setOpenFeatures] = useState<Set<string>>(new Set());

  useEffect(() => {
    let dead = false;
    api.shark().then((c) => { if (!dead) setCatalog(c); }).catch((e) => { if (!dead) setError(String(e)); });
    return () => { dead = true; };
  }, []);

  useEffect(() => {
    if (!accountId) { setAccCfg({}); return; }
    let dead = false;
    api.sharkAccountConfig(accountId)
      .then((r) => { if (!dead) setAccCfg(r.config ?? {}); })
      .catch(() => { /* ignore */ });
    return () => { dead = true; };
  }, [accountId]);

  const stats = catalog?.stats;
  const q = query.trim().toLowerCase();

  const plugins = useMemo(() => {
    if (!catalog) return [];
    return catalog.plugins.filter((p) => p.domain === domain);
  }, [catalog, domain]);

  const featureMatch = (p: SharkPlugin, f: SharkFeature) => {
    if (!q) return true;
    const hay = `${p.plugin} ${p.dir} ${p.author} ${f.name} ${f.desc} ${f.keys.map((k) => `${k.key} ${k.desc}`).join(' ')}`.toLowerCase();
    return hay.includes(q);
  };

  const toggle = (set: Set<string>, key: string, apply: (s: Set<string>) => void) => {
    const next = new Set(set);
    if (next.has(key)) next.delete(key); else next.add(key);
    apply(next);
  };

  const togglePluginEnabled = async (p: SharkPlugin, ev: React.MouseEvent) => {
    ev.stopPropagation();
    if (!accountId) { setToast('请先在左侧选择或登录一个 QQ 账号'); return; }
    const cur = accCfg[p.id] ?? { enabled: false, rule: p.defaultRule ?? {} };
    const nextEnabled = !cur.enabled;
    try {
      const r = await api.saveSharkPlugin(accountId, p.id, { enabled: nextEnabled });
      setAccCfg((s) => ({ ...s, [p.id]: r.state }));
      setToast(`${p.plugin} 已${nextEnabled ? '启用（大循环自动运行）' : '停用'}`);
    } catch (e) {
      setToast(`保存失败：${String(e)}`);
    }
  };

  const runPlugin = async (p: SharkPlugin, ev: React.MouseEvent) => {
    ev.stopPropagation();
    if (!accountId) { setToast('请先在左侧选择或登录一个 QQ 账号'); return; }
    setRunningId(p.id);
    setToast('');
    try {
      const r = await api.runSharkPlugin(accountId, p.id);
      setAccCfg((s) => ({
        ...s,
        [p.id]: {
          ...(s[p.id] ?? { enabled: false, rule: p.defaultRule ?? {} }),
          lastRunAt: Date.now(),
          lastResult: r.result.summary,
        },
      }));
      setToast(`${p.plugin}：${r.result.summary}`);
    } catch (e) {
      setToast(`${p.plugin} 执行失败：${String(e)}`);
    } finally {
      setRunningId(null);
    }
  };

  const updateKeyVal = async (p: SharkPlugin, key: string, val: unknown) => {
    if (!accountId) { setToast('请先选择账号后再修改插件配置'); return; }
    const cur = accCfg[p.id] ?? { enabled: false, rule: { ...(p.defaultRule ?? {}) } };
    const nextRule = { ...cur.rule, [key]: val };
    setAccCfg((s) => ({ ...s, [p.id]: { ...cur, rule: nextRule } }));
    try {
      const r = await api.saveSharkPlugin(accountId, p.id, { rule: { [key]: val } });
      setAccCfg((s) => ({ ...s, [p.id]: r.state }));
    } catch (e) {
      setToast(`配置保存失败：${String(e)}`);
    }
  };

  if (error) return <div className="shark-empty">功能库加载失败：{error}</div>;
  if (!catalog) return <div className="shark-empty">功能库加载中……</div>;

  const enabledCount = Object.values(accCfg).filter((x) => x.enabled).length;

  return (
    <div className="shark-wrap">
      {/* 统计条 */}
      <div className="shark-stats">
        <span className="shark-stat-pill">
          <IconPlugin size={13} />
          shark 插件 {stats?.plugins ?? catalog.plugins.length} 个（已启用 {enabledCount}）
        </span>
        <span className="shark-stat-pill shark-stat-pill--farm">
          农场：{stats?.farm.plugins ?? 0} 插件 / {stats?.farm.keys ?? 0} 配置
        </span>
        <span className="shark-stat-pill shark-stat-pill--ranch">
          牧场：{stats?.ranch.plugins ?? 0} 插件 / {stats?.ranch.keys ?? 0} 配置
        </span>
        <span className="shark-stat-pill">
          去重合并：{(stats?.farm.mergedSources ?? 0) + (stats?.ranch.mergedSources ?? 0)} 处
        </span>
      </div>

      {toast && (
        <div style={{ padding: '6px 12px', fontSize: 12.5, borderRadius: 6, background: 'var(--bg-subtle, rgba(0,122,255,0.08))', color: 'var(--text-primary)' }}>
          {toast}
        </div>
      )}

      {/* 目录页签 + 搜索 */}
      <div className="shark-toolbar">
        <div className="shark-tabs" role="tablist">
          {catalog.domains.map((d) => (
            <button
              key={d.id}
              role="tab"
              aria-selected={domain === d.id}
              className={`shark-tab ${domain === d.id ? 'is-on' : ''}`}
              onClick={() => setDomain(d.id)}
            >
              {d.label}目录
            </button>
          ))}
        </div>
        <div className="shark-search">
          <IconSearch size={13} />
          <input
            value={query}
            placeholder="搜索功能 / 配置键 / 插件"
            onChange={(e) => setQuery(e.target.value)}
            aria-label="搜索功能"
          />
        </div>
      </div>

      {/* 插件 → 版块 → 功能 */}
      <div className="shark-list">
        {plugins.map((p) => {
          const pKey = p.id || p.dir || p.plugin;
          const pOpen = openPlugins.has(pKey);
          const pState = accCfg[p.id];
          const isEnabled = Boolean(pState?.enabled);
          const visModules = p.modules
            .map((m) => ({ ...m, features: m.features.filter((f) => featureMatch(p, f)) }))
            .filter((m) => m.features.length > 0 || !q);
          if (q && visModules.length === 0) return null;
          return (
            <section key={pKey} className={`shark-plugin ${pOpen ? 'is-open' : ''}`}>
              <div className="shark-plugin-head" style={{ display: 'flex', alignItems: 'center', gap: 8, cursor: 'pointer' }} onClick={() => toggle(openPlugins, pKey, setOpenPlugins)}>
                <IconChevron size={13} dir={pOpen ? 'down' : 'right'} />
                <span className="shark-plugin-name">{p.plugin}</span>
                <span className="shark-plugin-meta">
                  {p.author} · v{p.version}
                  {p.cgiEndpoints?.length ? ` · ${p.cgiEndpoints.length} CGI` : ''}
                  {p.modules.length ? ` · ${p.modules.length} 版块` : ''}
                </span>
                <span style={{ marginLeft: 'auto', display: 'inline-flex', alignItems: 'center', gap: 6 }}>
                  <button
                    type="button"
                    className={`mac-btn ${isEnabled ? 'mac-btn--primary' : ''}`}
                    style={{ padding: '2px 8px', fontSize: 11.5 }}
                    onClick={(ev) => void togglePluginEnabled(p, ev)}
                  >
                    {isEnabled ? '已启用' : '启用'}
                  </button>
                  <button
                    type="button"
                    className="mac-btn"
                    style={{ padding: '2px 8px', fontSize: 11.5 }}
                    disabled={runningId === p.id}
                    onClick={(ev) => void runPlugin(p, ev)}
                  >
                    {runningId === p.id ? '执行中…' : '立即执行'}
                  </button>
                  {p.sha256 ? <span className="shark-plugin-sha" title={p.sha256}>{p.sha256.slice(0, 8)}</span> : null}
                </span>
              </div>
              {pOpen && (
                <div className="shark-plugin-body">
                  {p.description ? <p className="shark-plugin-desc">{p.description}</p> : null}
                  {p.dedupNotes ? <p className="shark-plugin-dedup">去重：{p.dedupNotes}</p> : null}
                  {pState?.lastResult ? (
                    <p className="shark-plugin-dedup">最近运行：{pState.lastResult}</p>
                  ) : null}
                  {visModules.map((m) => (
                    <div key={m.id} className="shark-module">
                      <div className="shark-module-head">{m.name}</div>
                      {m.features.map((f) => {
                        const fid = `${pKey}/${m.id}/${f.id}`;
                        const fOpen = openFeatures.has(fid);
                        return (
                          <div key={f.id} className="shark-feature">
                            <button type="button" className="shark-feature-head" onClick={() => toggle(openFeatures, fid, setOpenFeatures)}>
                              <IconChevron size={12} dir={fOpen ? 'down' : 'right'} />
                              <span className="shark-feature-name">{f.name}</span>
                              {f.canonical
                                ? <span className="shark-badge shark-badge--canon" title="同功能中更详细的一方，保留此项">详细版</span>
                                : <span className="shark-badge shark-badge--merged" title="功能重复，被更详细版本吸收">并入</span>}
                              {f.merged.length ? <span className="shark-merged-from">← {f.merged.join('、')}</span> : null}
                              {f.keys.length ? <span className="shark-feature-count">{f.keys.length} 配置</span> : null}
                            </button>
                            {(f.desc || fOpen) && (
                              <div className="shark-feature-body">
                                {f.desc ? <p className="shark-feature-desc">{f.desc}</p> : null}
                                {fOpen && f.keys.length ? (
                                  <SharkKeysTable
                                    fid={fid}
                                    keys={f.keys}
                                    rule={pState?.rule}
                                    onChange={(k, v) => void updateKeyVal(p, k, v)}
                                  />
                                ) : null}
                              </div>
                            )}
                          </div>
                        );
                      })}
                    </div>
                  ))}
                </div>
              )}
            </section>
          );
        })}
        {plugins.length === 0 ? <div className="shark-empty">该目录下没有插件</div> : null}
      </div>
    </div>
  );
}
