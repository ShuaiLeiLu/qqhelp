import React, { useCallback, useEffect, useRef, useState } from 'react';
import { api, type Account, type LogLine, type Options, type Status } from './api.js';

/* ============ 登录（TLogin：普通登录 / 扫码登录 / 快速登录） ============ */
function LoginPage({ accounts, onResume, onDone }: {
  accounts: Account[];
  onResume: (a: Account) => void;
  onDone: (acc: Account) => void;
}) {
  const [qq, setQq] = useState('');
  const [pw, setPw] = useState('');
  const [vc, setVc] = useState('');
  const [remember, setRemember] = useState(true);
  const [autoWork, setAutoWork] = useState(true);
  const [nc, setNc] = useState(true);
  const [mc, setMc] = useState(true);
  const [msg, setMsg] = useState('');
  const [busy, setBusy] = useState(false);
  const [mode, setMode] = useState<'normal' | 'qr'>('normal');
  const [qr, setQr] = useState<{ token: string; qrImage: string; ptqrtoken: string } | null>(null);
  const [showCap, setShowCap] = useState(false);

  const submit = async () => {
    setBusy(true); setMsg('');
    try {
      const r = await api.login(qq, pw, vc, remember);
      if (r.login.ok) onDone(r.account);
      else setMsg(r.login.message + (r.login.needCaptcha ? '（填验证码重试）' : ''));
    } catch (e) { setMsg(String(e)); }
    setBusy(false);
  };

  const startQr = async () => {
    setMode('qr'); setMsg(''); setQr(null);
    try {
      const r = await api.qrStart();
      setQr(r);
      const poll = setInterval(async () => {
        const p = await api.qrPoll(r.token, r.ptqrtoken, qq);
        if (p.account) { clearInterval(poll); onDone(p.account); }
        else setMsg(p.login.message);
      }, 3000);
    } catch (e) { setMsg(String(e)); }
  };

  return (
    <div className="login">
      <h2>登录</h2>
      <div className="row">
        <button className={mode === 'normal' ? 'on' : ''} onClick={() => setMode('normal')}>普通登录</button>
        <button className={mode === 'qr' ? 'on' : ''} onClick={() => void startQr()}>扫码登录</button>
      </div>
      {mode === 'normal' ? (
        <>
          <div className="row"><label>QQ号码</label><input value={qq} onChange={e => setQq(e.target.value)} /></div>
          <div className="row"><label>QQ密码</label><input type="password" value={pw} onChange={e => setPw(e.target.value)} />
            <label className="chk"><input type="checkbox" checked={remember} onChange={e => setRemember(e.target.checked)} />记住</label></div>
          <div className="row"><label>验证码</label><input value={vc} onChange={e => setVc(e.target.value)} placeholder="读取验证码…" />
            <button className={showCap ? 'on' : ''} onClick={() => setShowCap(s => !s)}>验证码(网页读取)</button></div>
          {showCap && (
            <iframe className="capframe" title="验证码"
              src="https://xui.ptlogin2.qq.com/cgi-bin/xlogin?appid=549000912&pt_3rd_aid=0&style=20&solo=tt_url%3Dhttps%253A%252F%252Fqzs.qzone.qq.com%252Fqzone%252Fv5%252Floginsucc.html%253Fpara%253Dizone" />
          )}
          <p className="nov">扫码登录已升级【不掉线】授权后的帐号显示在列表中<br />授权后无需每次扫码 选中列表直接点登录</p>
          <div className="row">
            <label className="chk"><input type="checkbox" checked={autoWork} onChange={e => setAutoWork(e.target.checked)} />登录后自动工作</label>
            <label className="chk"><input type="checkbox" checked={nc} onChange={e => setNc(e.target.checked)} />农场</label>
            <label className="chk"><input type="checkbox" checked={mc} onChange={e => setMc(e.target.checked)} />牧场</label>
          </div>
          {msg && <p className="msg">{msg}</p>}
          <div className="row"><button disabled={busy} onClick={submit}>{busy ? '登录中…' : '登录'}</button></div>
        </>
      ) : (
        <>
          {qr?.qrImage
            ? <img className="qr" src={qr.qrImage} alt="QR" />
            : <p className="msg">二维码读取中…</p>}
          <p className="nov">请用手机QQ扫描二维码…</p>
          {msg && <p className="msg">{msg}</p>}
        </>
      )}
      {accounts.length > 0 && (
        <>
          <h3>快速登录</h3>
          <ul className="quick">
            {accounts.map(a => (
              <li key={a.id}>
                {a.nickname || a.qq}
                <button onClick={() => onResume(a)}>登录</button>
              </li>
            ))}
          </ul>
        </>
      )}
    </div>
  );
}

/* ============ 右键菜单（原软件各 TPopupMenu：FarmMenu/WhiteMenu/PastureMenu/FishMenu/…） ============ */
interface CtxMenu {
  x: number; y: number;
  items: Array<{ label: string; onClick?: () => void }>;
}
function useCtxMenu(): [CtxMenu | null, (e: React.MouseEvent, items: Array<{ label: string; onClick?: () => void }>) => void, () => void] {
  const [menu, setMenu] = useState<CtxMenu | null>(null);
  const open = (e: React.MouseEvent, items: Array<{ label: string; onClick?: () => void }>) => {
    e.preventDefault();
    setMenu({ x: e.clientX, y: e.clientY, items });
  };
  const close = () => setMenu(null);
  return [menu, open, close];
}
function CtxMenuView({ menu, close }: { menu: CtxMenu | null; close: () => void }) {
  useEffect(() => {
    if (!menu) return;
    const h = () => close();
    window.addEventListener('click', h);
    return () => window.removeEventListener('click', h);
  }, [menu, close]);
  if (!menu) return null;
  return (
    <div className="ctxmenu" style={{ left: menu.x, top: menu.y }}>
      {menu.items.map((it, i) => (
        <div key={i} onClick={() => { it.onClick?.(); close(); }}>{it.label}</div>
      ))}
    </div>
  );
}

/* ============ 主面板（TMain） ============ */
export type View = 'main' | 'shop' | 'bag' | 'storage' | 'friends';

function MainPanel({ id, status, onRefresh, view, setView, onOpts }: {
  id: number; status: Status; onRefresh: () => void; view: View; setView: (v: View) => void; onOpts: () => void;
}) {
  const [tab, setTab] = useState<'NC' | 'MC'>('NC');
  const [page, setPage] = useState('FarmPage');
  const [mcSearch, setMcSearch] = useState('');
  const linesRef = useRef<LogLine[]>([]);
  const [lines, setLines] = useState<LogLine[]>([]);
  const listRef = useRef<HTMLDivElement>(null);

  useEffect(() => {
    let alive = true;
    (async () => {
      const h = await api.logHistory(id, 200).catch(() => ({ rows: [] as Array<{ id: number; channel: string; ts: string; text: string }> }));
      const hist: LogLine[] = h.rows.map(r => ({ id: -r.id, accountId: id, channel: r.channel as LogLine['channel'], ts: r.ts, text: r.text.replace(/^\[[^\]]+\]\s*/, '') }));
      const r = await api.log(id, 0);
      if (alive) { linesRef.current = [...hist, ...r.lines]; setLines(linesRef.current); }
    })();
    const unsub = api.events(id, (l) => {
      linesRef.current = [...linesRef.current.slice(-800), l];
      setLines(linesRef.current);
    });
    return () => { alive = false; unsub(); };
  }, [id]);

  useEffect(() => {
    if (listRef.current) listRef.current.scrollTop = listRef.current.scrollHeight;
  }, [lines]);

  const f = status.farm;
  const r = status.ranch;
  const [ctx, openCtx, closeCtx] = useCtxMenu();
  const act = (label: string, channel: 'farm' | 'ranch' = 'farm') => () => { void api.action(id, label, channel); };

  return (
    <div className="main">
      <div className="toolbar">
        <button onClick={async () => { await api.resume(id); onRefresh(); }}>登录</button>
        <button onClick={() => setView('bag')}>背包</button>
        <button onClick={() => setView('storage')}>仓库</button>
        <button onClick={() => setView('shop')}>商店</button>
        <button onClick={onOpts}>设置</button>
        {tab === 'MC' && (
          <button className="startstop" onClick={async () => { status.state === 'working' ? await api.stop(id) : await api.start(id); onRefresh(); }}>
            {status.state === 'working' ? '停止工作' : '开始工作'}
          </button>
        )}
        <span className="banner">打赏助手</span>
      </div>

      {view === 'main' && (
        <>
          <div className="tabs">
            <button className={tab === 'NC' ? 'on' : ''} onClick={() => setTab('NC')}>农场</button>
            <button className={tab === 'MC' ? 'on' : ''} onClick={() => setTab('MC')}>牧场</button>
          </div>

          {tab === 'NC' && (
            <>
              <div className="subtabs">
                {['FarmPage', 'FarmTimePage', 'FishPage', 'NC20Page', 'HivePage'].map(p => (
                  <button key={p} className={page === p ? 'on' : ''} onClick={() => setPage(p)}>
                    {{ FarmPage: '菜地', FarmTimePage: '时光', FishPage: '鱼塘', NC20Page: '常规', HivePage: '蜂巢' }[p as string]}
                  </button>
                ))}
              </div>
              {page === 'FarmPage' && (
                <table className="grid">
                  <thead><tr><th>编号</th><th>作物名称</th><th>等级</th><th>季</th><th>成熟计时</th></tr></thead>
                  <tbody>
                    {f.lands.map(l => (
                      <tr key={l.landId} onContextMenu={e => openCtx(e, [
                        { label: '翻地', onClick: act('翻地') },
                        { label: '翻地刷经验', onClick: act('翻地刷经验') },
                      ])}>
                        <td>{l.landId}</td><td>{l.seedName || '—'}</td><td>{l.level ?? '—'}</td>
                        <td>{l.season || l.state || '—'}</td>
                        <td>{l.ripeIn == null ? '—' : `${Math.max(0, Math.round(l.ripeIn / 60))}分钟`}</td></tr>
                    ))}
                    {f.lands.length === 0 && <tr><td colSpan={5} className="dim">（等待农场数据…）</td></tr>}
                  </tbody>
                </table>
              )}
              {page === 'FishPage' && (
                <>
                  <div className="statusbar">
                    <span>珍珠：0</span><span>抽奖倒计时：—</span><span>等级：0</span><span>珍珠蚌计时：—</span>
                  </div>
                  <table className="grid">
                    <thead><tr><th>编号</th><th>鱼苗名称</th><th>成熟计时</th></tr></thead>
                    <tbody>
                      <tr><td colSpan={3} className="dim">（等待鱼塘数据…）</td></tr>
                    </tbody>
                  </table>
                </>
              )}
              {page === 'HivePage' && (
                <div className="statusbar"><span>蜂巢：—</span><span>蜂巢倒计时：—</span></div>
              )}
              {page === 'NC20Page' && (
                <table className="grid">
                  <thead><tr><th>编号</th><th>作物名称</th><th>等级</th><th>季</th><th>成熟计时</th></tr></thead>
                  <tbody><tr><td colSpan={5} className="dim">（常规页：等待数据…）</td></tr></tbody>
                </table>
              )}
              <div className="statusbar">
                <span>经验：{f.todayExp}</span><span>金币：{f.todayMoney}</span><span>点券：{f.todayCoupon}</span>
                <span>等级：{f.level}</span><span>用户：{f.userName || status.qq}</span>
                <span>狗粮：{f.dogFood}</span><span>狗狗：{f.dog || '—'}</span>
                <span>在线时间：{status.onlineSince ? Math.round((Date.now() - status.onlineSince) / 60000) : 0}分钟</span>
                <span>服务器时间：{new Date(status.serverTime).toLocaleTimeString('zh-CN')}</span>
              </div>
            </>
          )}

          {tab === 'MC' && (
            <>
              <div className="row">
                <span className="dim">进度：{r.progress || '—'}</span>
                <input placeholder="搜索好友（MCSearch）" value={mcSearch} onChange={e => setMcSearch(e.target.value)} />
                <button onClick={() => act('检查小手列表', 'ranch')()}>检查</button>
                <button onClick={() => act('刷新数据', 'ranch')()}>刷新数据</button>
              </div>
              <table className="grid">
                <thead><tr><th>昵称</th><th>等级</th><th>赶产倒计时</th></tr></thead>
                <tbody>
                  {(mcSearch ? r.friends.filter(fr => (fr.nick || '').includes(mcSearch) || String(fr.level).includes(mcSearch)) : r.friends).map((fr, i) => (
                    <tr key={i} onContextMenu={e => openCtx(e, [
                      { label: '捐赠', onClick: act('捐赠', 'ranch') },
                      { label: '捐赠刷经验', onClick: act('捐赠刷经验', 'ranch') },
                      { label: '使用精灵药水×10', onClick: act('使用精灵药水×10', 'ranch') },
                      { label: '使用精灵药水×100', onClick: act('使用精灵药水×100', 'ranch') },
                      { label: '使用精灵药水×500', onClick: act('使用精灵药水×500', 'ranch') },
                    ])}>
                      <td>{fr.nick || '—'}</td><td>{fr.level}</td>
                      <td>{fr.rushIn == null ? '—' : `${Math.max(0, Math.round(fr.rushIn / 60))}分钟`}</td></tr>
                  ))}
                  {r.friends.length === 0 && <tr><td colSpan={3} className="dim">（等待牧场好友数据…右键菜单更精彩）</td></tr>}
                  {r.friends.length > 0 && (mcSearch ? r.friends.filter(fr => (fr.nick || '').includes(mcSearch) || String(fr.level).includes(mcSearch)).length === 0 : false) &&
                    <tr><td colSpan={3} className="dim">（无匹配好友）</td></tr>}
                </tbody>
              </table>
              <div className="statusbar">
                <span>金钱：{r.money}</span><span>牧草：{r.grass}</span><span>等级：{r.level}</span>
                <span>昵称：{r.userName || status.qq}</span><span>工资：{r.wage}</span>
                <span>猎人：{r.hunter || '—'}</span>
                <span>操作次数：{status.opCount}</span>
                <span>在线时间：{status.onlineSince ? Math.round((Date.now() - status.onlineSince) / 60000) : 0}分钟</span>
                <span>服务器时间：{new Date(status.serverTime).toLocaleTimeString('zh-CN')}</span>
              </div>
            </>
          )}
        </>
      )}

      {view === 'shop' && <ShopPanel id={id} onBack={() => setView('main')} />}
      {view === 'bag' && <BagPanel id={id} onBack={() => setView('main')} />}
      {view === 'storage' && <StoragePanel id={id} onBack={() => setView('main')} />}
      {view === 'friends' && <FriendsPanel id={id} onBack={() => setView('main')} />}

      <div className="logbox" ref={listRef}>
        {lines.map(l => <div key={l.id} className={`logline ${l.channel}`}><span className="ts">{l.ts.slice(11, 19)}</span>{l.text}</div>)}
      </div>
      <div className="sysline">
        状态：{status.stateText} · 最后动作：{status.lastAction || '—'} · 操作次数：{status.opCount}
        {status.shutdownIn != null && ` · 距离自动关机还剩 ${status.shutdownIn} 秒`}
      </div>
      <CtxMenuView menu={ctx} close={closeCtx} />
    </div>
  );
}

/* ============ 农场商店（TNCShopForm：普通/红土/点券/VIP 种子） ============ */
function ShopPanel({ id, onBack }: { id: number; onBack: () => void }) {
  const [data, setData] = useState<{ total: number; page: number; rows: Array<Record<string, unknown>> } | null>(null);
  const [page, setPage] = useState(0);
  const [q, setQ] = useState('');
  const [num, setNum] = useState(1);
  const [msg, setMsg] = useState('');

  useEffect(() => { void load(); }, [page]);
  const load = async () => {
    const r = await api.shop(id, page, 50);
    setData(r);
  };
  const rows = (data?.rows ?? []).filter(row => {
    if (!q) return true;
    const s = String(row.id ?? '') + String(row.name ?? '');
    return s.includes(q);
  });

  return (
    <div className="panel">
      <div className="row">
        <button onClick={onBack}>← 返回主面板</button>
        <h3>农场商店</h3>
        <input placeholder="搜索编号/名称" value={q} onChange={e => setQ(e.target.value)} />
        <label className="num">数量<input type="number" min={1} value={num} onChange={e => setNum(parseInt(e.target.value, 10) || 1)} /></label>
        <span className="dim">共 {data?.total ?? 0} 种</span>
      </div>
      <table className="grid">
        <thead><tr><th>编号</th><th>名称</th><th>购价</th><th>售价</th><th>产量</th><th>经验</th><th></th></tr></thead>
        <tbody>
          {rows.map(row => (
            <tr key={String(row.id)}>
              <td>{String(row.id ?? '')}</td><td>{String(row.name ?? '') || '—'}</td>
              <td>{String(row.seedPrice ?? '')}</td><td>{String(row.sellPrice ?? '')}</td>
              <td>{String(row.output ?? '')}</td><td>{String(row.harvestExp ?? '')}</td>
              <td><button onClick={async () => { setMsg(await api.buy(id, Number(row.id), num).then(r => r.message)); }}>购买</button></td>
            </tr>
          ))}
          {rows.length === 0 && <tr><td colSpan={7} className="dim">（无数据）</td></tr>}
        </tbody>
      </table>
      <div className="row">
        <button disabled={page <= 0} onClick={() => setPage(p => p - 1)}>上一页</button>
        <span className="dim">第 {page + 1} 页</span>
        <button onClick={() => setPage(p => p + 1)}>下一页</button>
        {msg && <span className="msg">{msg}</span>}
      </div>
    </div>
  );
}

function TMemoNotice() {
  return <span className="dim">说明你可能无法与互加好友平台连接 或者服务器正在维护</span>;
}

/* ============ 我的背包（TMyBags：我的种子 全选/反选/卖出/锁） ============ */
interface BagRow { id: number; name: string; num: number; lockPlant: boolean; lockSell: boolean; }
function BagPanel({ id, onBack }: { id: number; onBack: () => void }) {
  const [rows, setRows] = useState<BagRow[]>([]);
  const [sel, setSel] = useState<Set<number>>(new Set());
  const [msg, setMsg] = useState('');
  const [tab, setTab] = useState<'seeds' | 'tools' | 'fishtools'>('seeds');
  const bagTabs = { seeds: '我的种子', tools: '我的工具', fishtools: '我的鱼食' } as const;

  useEffect(() => { void load(); }, []);
  const load = async () => {
    const r = await api.bag(id);
    const s = r.seeds;
    let arr: BagRow[] = [];
    if (Array.isArray(s)) {
      arr = s.map((x, i) => {
        const rec = (x ?? {}) as Record<string, unknown>;
        return {
          id: Number(rec.id ?? rec.seedId ?? i + 1),
          name: String(rec.name ?? rec.seedName ?? ''),
          num: Number(rec.num ?? rec.count ?? 0),
          lockPlant: Boolean(rec.lockPlant), lockSell: Boolean(rec.lockSell),
        };
      });
    }
    setRows(arr); setSel(new Set());
  };
  const total = rows.filter(r => sel.has(r.id)).reduce((a, r) => a + r.num, 0);
  const toggleAll = () => setSel(new Set(rows.map(r => r.id)));
  const invert = () => setSel(new Set(rows.filter(r => !sel.has(r.id)).map(r => r.id)));

  return (
    <div className="panel">
      <div className="row">
        <button onClick={onBack}>← 返回主面板</button>
        <h3>我的背包</h3>
        {(Object.keys(bagTabs) as (keyof typeof bagTabs)[]).map(k => (
          <button key={k} className={tab === k ? 'on' : ''} onClick={() => setTab(k)}>{bagTabs[k]}</button>
        ))}
        {tab === 'seeds' && <>
          <button onClick={toggleAll}>全选</button>
          <button onClick={invert}>反选</button>
          <button onClick={async () => setMsg(await api.sell(id, [...sel].map(i => ({ id: i, num: 1 }))).then(r => r.message))}>卖出</button>
          <button onClick={load}>刷新</button>
          <button onClick={async () => setMsg(await api.lock(id, 'plant', [...sel]).then(r => r.message))}>锁（种植）</button>
          <button onClick={async () => setMsg(await api.lock(id, 'sell', [...sel]).then(r => r.message))}>锁（出售）</button>
          <span>选中的种子总价：{total}</span>
        </>}
        {tab === 'tools' && <>
          <button onClick={() => setMsg('年费黄钻|VIP领满化肥')}>年费黄钻|VIP领满化肥</button>
          <button onClick={load}>刷新</button>
        </>}
        {tab === 'fishtools' && <button onClick={load}>刷新</button>}
      </div>
      {tab === 'seeds' ? (
        <table className="grid">
          <thead><tr><th></th><th>编号</th><th>名称</th><th>数量</th><th>锁种植</th><th>锁出售</th></tr></thead>
          <tbody>
            {rows.map(r => (
              <tr key={r.id}>
                <td><input type="checkbox" checked={sel.has(r.id)} onChange={e => {
                  const n = new Set(sel); e.target.checked ? n.add(r.id) : n.delete(r.id); setSel(n);
                }} /></td>
                <td>{r.id}</td><td>{r.name || '—'}</td><td>{r.num}</td>
                <td>{r.lockPlant ? '🔒' : ''}</td><td>{r.lockSell ? '🔒' : ''}</td>
              </tr>
            ))}
            {rows.length === 0 && <tr><td colSpan={6} className="dim">（登录 QQ 后显示背包种子）</td></tr>}
          </tbody>
        </table>
      ) : (
        <table className="grid">
          <thead><tr><th>名称</th><th>数量</th><th>备注</th></tr></thead>
          <tbody>
            <tr><td colSpan={3} className="dim">（登录 QQ 后显示{bagTabs[tab]}）</td></tr>
          </tbody>
        </table>
      )}
      {msg && <p className="msg">{msg}</p>}
    </div>
  );
}

/* ============ 我的仓库（TMyStorage：作物/成鱼/副产品/加工坊成品） ============ */
function StoragePanel({ id, onBack }: { id: number; onBack: () => void }) {
  const [tab, setTab] = useState<'crop' | 'fish' | 'product' | 'made'>('crop');
  const [msg, setMsg] = useState('');
  const tabs = { crop: '作物', fish: '成鱼', product: '副产品', made: '加工坊成品' } as const;
  return (
    <div className="panel">
      <div className="row">
        <button onClick={onBack}>← 返回主面板</button>
        <h3>我的仓库</h3>
        {(Object.keys(tabs) as (keyof typeof tabs)[]).map(k => (
          <button key={k} className={tab === k ? 'on' : ''} onClick={() => setTab(k)}>{tabs[k]}</button>
        ))}
        <button onClick={() => setMsg('您确定要出售仓库中的' + tabs[tab] + '吗？(锁定的无法卖出)')}>出售</button>
      </div>
      <table className="grid">
        <thead><tr><th>编号</th><th>名称</th><th>数量</th><th>状态</th></tr></thead>
        <tbody>
          <tr><td colSpan={4} className="dim">（登录后由 CGI 填充：{tabs[tab]}）</td></tr>
        </tbody>
      </table>
      {msg && <p className="msg">{msg}</p>}
    </div>
  );
}

/* ============ 好友（TChat 互加好友 + WhiteMenu 名单） ============ */
function FriendsPanel({ id, onBack }: { id: number; onBack: () => void }) {
  const [tab, setTab] = useState<'white' | 'bless' | 'gift' | 'chat'>('white');
  const [lists, setLists] = useState<{ white: number[]; bless: number[]; gift: number[] }>({ white: [], bless: [], gift: [] });
  const [chat, setChat] = useState<unknown[]>([]);
  const [newQq, setNewQq] = useState('');
  const [search, setSearch] = useState('');
  const [msg, setMsg] = useState('');
  const tabs = { white: '白名单', bless: '祝福名单', gift: '送礼名单', chat: '互加好友' } as const;

  useEffect(() => { void load(); }, []);
  const load = async () => {
    const r = await api.friends(id);
    setLists(r.lists); setChat(r.chat ?? []);
  };
  const save = async (next: typeof lists, label?: string) => {
    setLists(next);
    await api.saveFriends(id, next, label);
  };
  const cur = lists[tab === 'chat' ? 'white' : tab];
  const curFiltered = search ? cur.filter(x => String(x).includes(search)) : cur;
  const chatFiltered = search ? chat.filter(c => JSON.stringify(c).includes(search)) : chat;
  const move = (from: 'white' | 'bless' | 'gift', to: 'white' | 'bless' | 'gift', qq: number, label: string) => {
    const next = { ...lists, [from]: lists[from].filter(x => x !== qq), [to]: [...lists[to], qq] };
    void save(next, label);
  };

  return (
    <div className="panel">
      <div className="row">
        <button onClick={onBack}>← 返回主面板</button>
        <h3>好友</h3>
        {(Object.keys(tabs) as (keyof typeof tabs)[]).map(k => (
          <button key={k} className={tab === k ? 'on' : ''} onClick={() => setTab(k)}>{tabs[k]}</button>
        ))}
      </div>
      <div className="row">
        <input placeholder="QQ号码" value={newQq} onChange={e => setNewQq(e.target.value)} />
        <button onClick={() => { const n = parseInt(newQq, 10); if (n) { void save({ ...lists, [tab === 'chat' ? 'white' : tab]: [...cur, n] }, '加入'); setNewQq(''); } }}>加入{tabs[tab === 'chat' ? 'white' : tab]}</button>
        <input placeholder="搜索（MCSearch）" value={search} onChange={e => setSearch(e.target.value)} />
        <span className="msg">{msg}</span>
      </div>
      {tab === 'chat' ? (
        <>
          <div className="row">
            <TMemoNotice />
            <button onClick={() => setMsg('发送(5秒一次)')}>发送(5秒一次)</button>
            <label className="chk"><input type="checkbox" defaultChecked />接收</label>
            <button onClick={() => setChat([])}>清空</button>
          </div>
          <table className="grid">
            <thead><tr><th>好友（双击加入白名单）</th></tr></thead>
            <tbody>
              {chatFiltered.map((c, i) => (
                <tr key={i} onDoubleClick={() => { const n = Number((c as Record<string, unknown>)?.qq ?? c); if (n) void save({ ...lists, white: [...lists.white, n] }, '加入白名单'); }}>
                  <td>{typeof c === 'object' ? JSON.stringify(c) : String(c)}</td>
                </tr>
              ))}
              {chatFiltered.length === 0 && <tr><td className="dim">（登录后由 CGI 填充：互加好友列表）</td></tr>}
            </tbody>
          </table>
        </>
      ) : (
        <table className="grid">
          <thead><tr><th>QQ号码</th><th>操作（WhiteMenu）</th></tr></thead>
          <tbody>
            {curFiltered.map(qq => (
              <tr key={qq}>
                <td>{qq}</td>
                <td>
                  <button onClick={() => move(tab, 'white', qq, '加入白名单')}>加入白名单</button>
                  <button onClick={() => move(tab, 'bless', qq, '加入祝福(加工次数)名单')}>加入祝福名单</button>
                  <button onClick={() => move(tab, 'gift', qq, '加入送礼名单')}>加入送礼名单</button>
                  <button onClick={() => move(tab, tab, qq, '给好友加满牧草')}>给好友加满牧草</button>
                  <button onClick={() => void save({ ...lists, [tab]: lists[tab].filter(x => x !== qq) }, '从白名单去除')}>去除</button>
                </td>
              </tr>
            ))}
            {curFiltered.length === 0 && <tr><td colSpan={2} className="dim">（空名单）</td></tr>}
          </tbody>
        </table>
      )}
    </div>
  );
}

/* ============ 设置（NC/MCOptionForm + 全局） ============ */
function Chk({ label, value, onChange }: { label: string; value: boolean; onChange: (v: boolean) => void }) {
  return <label className="chk"><input type="checkbox" checked={value} onChange={e => onChange(e.target.checked)} />{label}</label>;
}
function Num({ label, value, onChange }: { label: string; value: number; onChange: (v: number) => void }) {
  return <label className="num">{label}<input type="number" value={value} onChange={e => onChange(parseInt(e.target.value, 10) || 0)} /></label>;
}

function OptionsPanel({ id, options, onSaved }: { id: number; options: Options; onSaved: (o: Options) => void }) {
  const [farm, setFarm] = useState<Record<string, unknown>>(options.farm);
  const [ranch, setRanch] = useState<Record<string, unknown>>(options.ranch);
  const [glob, setGlob] = useState<Record<string, unknown>>(options.global);
  const [msg, setMsg] = useState('');
  const setF = (k: string, v: unknown) => setFarm(s => ({ ...s, [k]: v }));
  const setR = (k: string, v: unknown) => setRanch(s => ({ ...s, [k]: v }));
  const setG = (k: string, v: unknown) => setGlob(s => ({ ...s, [k]: v }));

  const save = async () => {
    const r = await api.saveOptions(id, { farm, ranch, global: glob });
    onSaved(r.options); setMsg('已保存');
  };
  const reset = async () => {
    if (!confirm('确实要还原默认设置吗？')) return;
    const r = await api.saveOptions(id, { farm: {}, ranch: {}, global: {} });
    setFarm(r.options.farm); setRanch(r.options.ranch); setGlob(r.options.global); onSaved(r.options); setMsg('已还原默认');
  };

  return (
    <div className="opts">
      <h3>农场设置（TNCOptionForm）</h3>
      <fieldset><legend>普通农地</legend>
        <Chk label="每" value={!!farm.refreshMyFarm} onChange={v => setF('refreshMyFarm', v)} />
        <Num label="分钟刷新我的农场（防掉线）" value={Number(farm.refreshMyFarmMinutes)} onChange={v => setF('refreshMyFarmMinutes', v)} />
        <Chk label="挖地后刷经验(刷完按设置播种)" value={!!farm.autoFreshExpOnly} onChange={v => setF('autoFreshExpOnly', v)} />
        <Chk label="每天自动刷经验（最后一块地只种牧草）" value={!!farm.autoFreshExp} onChange={v => setF('autoFreshExp', v)} />
        <Chk label="延迟" value={!!farm.noHarvest} onChange={v => setF('noHarvest', v)} />
        <Num label="分钟收获(适合小号)" value={Number(farm.noHarvestMinutes)} onChange={v => setF('noHarvestMinutes', v)} />
        <div>{['openLand', 'openRedLand', 'openBlackLand', 'openGlodLand', 'openPurpleLand', 'openBlueLand', 'openBlackGoldLand', 'openViPLand']
          .map((k, i) => <Chk key={k} label={['普通', '红', '黑', '金', '紫晶', '蓝晶', '黑晶', 'VIP'][i] + '土地'} value={!!farm[k]} onChange={v => setF(k, v)} />)}</div>
      </fieldset>
      <fieldset><legend>许愿树</legend>
        <Chk label="不许愿" value={!!farm.noMakeWish} onChange={v => setF('noMakeWish', v)} />
        <Chk label="不给自己许愿" value={!!farm.noToSelfWish} onChange={v => setF('noToSelfWish', v)} />
        <Chk label="不摘星" value={!!farm.noAllStars} onChange={v => setF('noAllStars', v)} />
      </fieldset>
      <fieldset><legend>蜂巢</legend>
        <Chk label="升级蜂巢到" value={!!farm.autoHiveUpgrade} onChange={v => setF('autoHiveUpgrade', v)} />
        <Num label="级" value={Number(farm.autoHiveUpgradeLevel)} onChange={v => setF('autoHiveUpgradeLevel', v)} />
        <Chk label="自动喂" value={!!farm.autoFeedHive} onChange={v => setF('autoFeedHive', v)} />
        <Chk label="只喂免费的" value={!!farm.noPayFeedButFree} onChange={v => setF('noPayFeedButFree', v)} />
      </fieldset>

      <h3>牧场设置（TMCOptionForm）</h3>
      <fieldset><legend>我的牧场</legend>
        <Chk label="每" value={!!ranch.refreshMyPasture} onChange={v => setR('refreshMyPasture', v)} />
        <Num label="分钟刷新我的牧场（防掉线）" value={Number(ranch.refreshMyPastureMinutes)} onChange={v => setR('refreshMyPastureMinutes', v)} />
        <Chk label="自动打蚊子和收集便便" value={!!ranch.myHelp} onChange={v => setR('myHelp', v)} />
        <Chk label="自动升级窝" value={!!ranch.upWo} onChange={v => setR('upWo', v)} />
        <Chk label="自动升级棚" value={!!ranch.upPe} onChange={v => setR('upPe', v)} />
        <Chk label="赶动物生产" value={!!ranch.myPost} onChange={v => setR('myPost', v)} />
        <Chk label="当牧草小于" value={!!ranch.autoBuyFood} onChange={v => setR('autoBuyFood', v)} />
        <Num label="棵时加满" value={Number(ranch.autoBuyFoodLow)} onChange={v => setR('autoBuyFoodLow', v)} />
        <Chk label="牧草不足花钱购买" value={!!ranch.autoBuy} onChange={v => setR('autoBuy', v)} />
        <Chk label="可赶产前智能喂罐头立即赶产收获" value={!!ranch.useTool} onChange={v => setR('useTool', v)} />
        <Chk label="关闭自动签到" value={!!ranch.closeLoginSign} onChange={v => setR('closeLoginSign', v)} />
        <Chk label="不开福袋" value={!!ranch.noMcFullBag} onChange={v => setR('noMcFullBag', v)} />
        <Chk label="自动寻宝" value={!!ranch.autoXunBao} onChange={v => setR('autoXunBao', v)} />
      </fieldset>
      <fieldset><legend>好友牧场</legend>
        <Num label="[N]分钟刷新可偷、可打蚊子列表（小手）" value={Number(ranch.helpScanMinutes)} onChange={v => setR('helpScanMinutes', v)} />
        <Chk label="自动打蚊子和收集便便" value={!!ranch.friendHelp} onChange={v => setR('friendHelp', v)} />
        <Chk label="不扫描等级低于" value={!!ranch.lowLevel} onChange={v => setR('lowLevel', v)} />
        <Num label="级的好友" value={Number(ranch.lowLevelValue)} onChange={v => setR('lowLevelValue', v)} />
        <Chk label="偷取延时" value={!!ranch.scroungeDelay} onChange={v => setR('scroungeDelay', v)} />
        <Num label="至" value={Number(ranch.scroungeDelayLow)} onChange={v => setR('scroungeDelayLow', v)} />
        <Num label="毫秒" value={Number(ranch.scroungeDelayHigh)} onChange={v => setR('scroungeDelayHigh', v)} />
      </fieldset>

      <h3>系统</h3>
      <fieldset><legend>全局</legend>
        <Chk label="安全模式不监控成熟倒计时，防止被检测" value={!!glob.safeMode} onChange={v => setG('safeMode', v)} />
        <Chk label="自动校验服务器时间" value={!!glob.serverTimeSync} onChange={v => setG('serverTimeSync', v)} />
        <Chk label="操作频率保护（防降级）" value={!!glob.antiFreqGuard} onChange={v => setG('antiFreqGuard', v)} />
        <label className="num">老板键（THotKey，如 Ctrl+Alt+Q）
          <input type="text" style={{ width: 140 }} value={String(glob.bossKey ?? '')} placeholder="Ctrl+Alt+Q"
            onChange={e => setG('bossKey', e.target.value || null)} />
        </label>
        <label className="num">自动关机秒（CloseTipsFrm）
          <input type="number" value={Number(glob.autoShutdownSeconds ?? 0)} onChange={e => setG('autoShutdownSeconds', parseInt(e.target.value, 10) || 0)} />
        </label>
      </fieldset>

      <div className="row">
        <button onClick={save}>保存</button>
        <button onClick={reset}>还原默认设置</button>
        {msg && <span className="msg">{msg}</span>}
      </div>
    </div>
  );
}

/* ============ App ============ */
export default function App() {
  const [accounts, setAccounts] = useState<Account[]>([]);
  const [sel, setSel] = useState<number | null>(null);
  const [detail, setDetail] = useState<{ account: Account; options: Options; status: Status } | null>(null);
  const [showOpts, setShowOpts] = useState(false);
  const [view, setView] = useState<View>('main');
  const [upd, setUpd] = useState<{ current: string; remote: string | null; newer: boolean; message: string; faq: string; bbs: string } | null>(null);
  const [boss, setBoss] = useState(false);

  // 老板键（THotKeyForm）：匹配修饰键+键值 → 隐藏主内容
  useEffect(() => {
    const h = (e: KeyboardEvent) => {
      const spec = String(detail?.options.global.bossKey ?? '').trim();
      if (!spec) return;
      const parts = spec.toLowerCase().split('+').map(s => s.trim()).filter(Boolean);
      if (!parts.length) return;
      const key = parts[parts.length - 1];
      const needCtrl = parts.includes('ctrl'), needAlt = parts.includes('alt'), needShift = parts.includes('shift');
      if (key.length === 1 && e.key.toLowerCase() !== key) return;
      if (needCtrl !== e.ctrlKey || needAlt !== e.altKey || needShift !== e.shiftKey) return;
      if (['control', 'alt', 'shift', 'meta'].includes(key)) return;
      setBoss(b => !b);
    };
    window.addEventListener('keydown', h);
    return () => window.removeEventListener('keydown', h);
  }, [detail]);

  useEffect(() => { void api.updateCheck().then(setUpd).catch(() => { /* 更新服务器不可达 */ }); }, []);
  useEffect(() => {
    try {
      const s = localStorage.getItem('qqhelper-skin');
      if (s === 'dark' || location.hash.includes('dark')) document.body.classList.add('dark');
    } catch { /* ignore */ }
  }, []);

  const refreshAccounts = useCallback(async () => {
    const list = await api.accounts();
    setAccounts(list);
    if (sel == null && list.length) setSel(list[0].id);
  }, [sel]);

  const refreshDetail = useCallback(async () => {
    if (sel == null) return;
    setDetail(await api.account(sel));
  }, [sel]);

  useEffect(() => { void refreshAccounts(); }, [refreshAccounts]);
  // 标题栏状态徽标（托盘/状态栏语义的网页化）
  useEffect(() => {
    document.title = detail ? `${detail.status.stateText} · ${detail.account.qq || 'QQ农牧助手'}` : 'QQ农牧助手 · 网页版';
  }, [detail]);
  useEffect(() => {
    const h = location.hash.replace('#', '');
    if (h === 'friends') setView('friends');
    else if (h === 'shop') setView('shop');
    else if (h === 'bag') setView('bag');
    else if (h === 'storage') setView('storage');
    else if (h === 'opts') setShowOpts(true);
  }, []);
  useEffect(() => { void refreshDetail(); }, [refreshDetail]);
  useEffect(() => {
    if (sel == null) return;
    const t = setInterval(() => { void refreshDetail(); }, 5000);
    return () => clearInterval(t);
  }, [sel, refreshDetail]);

  return (
    <div className="app">
      <aside className="side">
        <h1>QQ农牧助手</h1>
        <button onClick={() => { setShowOpts(false); setSel(null); }}>＋ 登录新账号</button>
        <ul>
          {accounts.map(a => (
            <li key={a.id} className={sel === a.id ? 'on' : ''} onClick={() => { setSel(a.id); setShowOpts(false); }}>
              {a.nickname || a.qq}<span className="st">{a.stateText}</span>
            </li>
          ))}
        </ul>
        {detail && (
          <nav>
            <button className={!showOpts && view !== 'friends' ? 'on' : ''} onClick={() => { setShowOpts(false); setView('main'); }}>主面板</button>
            <button className={view === 'friends' ? 'on' : ''} onClick={() => { setShowOpts(false); setView('friends'); }}>好友</button>
            <button className={showOpts ? 'on' : ''} onClick={() => setShowOpts(true)}>设置</button>
          </nav>
        )}
        <div className="sysrow">
          {upd && <span className="upd" title={upd.message}>{upd.remote ? `v${upd.remote}` : '更新?'}</span>}
          <button onClick={() => {
            const dark = !document.body.classList.contains('dark');
            document.body.classList.toggle('dark', dark);
            try { localStorage.setItem('qqhelper-skin', dark ? 'dark' : 'light'); } catch { /* ignore */ }
          }}>皮肤</button>
          <button onClick={() => setBoss(b => !b)}>老板键</button>
          <a className="upd" href={upd?.faq ?? 'http://www.qqhelper.net/faq.html'} target="_blank" rel="noreferrer">问题反馈</a>
          <button onClick={() => location.reload()}>重启助手</button>
          {sel != null && <button onClick={() => void api.system(sel, 'clearStats').then(() => refreshDetail())}>清空昨日统计</button>}
          {sel != null && <button onClick={() => void api.system(sel, 'rest', 300).then(() => refreshDetail())}>休息5分钟</button>}
          {sel != null && <button onClick={() => void api.system(sel, 'monitor').then(() => refreshDetail())}>监控</button>}
        </div>
        <div className="about">
          QQ农牧助手 V1.547 ·{' '}
          <a href="http://www.qqhelper.net" target="_blank" rel="noreferrer">官方网站</a>
          <br />本软件仅供学习交流之用
        </div>
      </aside>
      <main className="content">
        {boss ? (
          <div className="bosscr">（老板键：主内容已隐藏 —— 再按老板键或点侧栏恢复）</div>
        ) : sel == null || !detail ? (
          <LoginPage
            accounts={accounts}
            onResume={(a) => { void api.resume(a.id).then(() => { void refreshAccounts(); setSel(a.id); }); }}
            onDone={(acc) => { void refreshAccounts(); setSel(acc.id); }}
          />
        ) : showOpts ? (
          <OptionsPanel id={sel} options={detail.options} onSaved={(o) => setDetail(d => d && { ...d, options: o })} />
        ) : (
          <MainPanel id={sel} status={detail.status} onRefresh={() => void refreshDetail()} view={view} setView={setView} onOpts={() => setShowOpts(true)} />
        )}
      </main>
    </div>
  );
}