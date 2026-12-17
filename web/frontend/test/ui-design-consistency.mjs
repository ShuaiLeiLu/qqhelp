import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import { createRequire } from 'node:module';
import { join } from 'node:path';
import { fileURLToPath } from 'node:url';
import { build } from 'esbuild';

const require = createRequire(import.meta.url);
const { chromium } = require(process.env.PLAYWRIGHT_MODULE || process.env.PLAYWRIGHT_CORE || 'playwright-core');
const root = fileURLToPath(new URL('../', import.meta.url));
const stylesDir = join(root, 'src/styles');

const combinedCss = ['tokens.css', 'base.css', 'layout.css', 'components.css']
  .map((name) => readFileSync(join(stylesDir, name), 'utf8'))
  .join('\n\n');

const bundle = await build({
  stdin: {
    contents: `
      import React, { useEffect, useState } from 'react';
      import { createRoot } from 'react-dom/client';
      import { LandBadge } from './src/components/LandBadge';
      import { ConfirmDialog } from './src/components/ConfirmDialog';
      import { Sidebar } from './src/components/Sidebar';
      import { Titlebar } from './src/components/Titlebar';
      import { AdminUsersModal } from './src/components/AdminUsersModal';
      import { FriendInspectModal } from './src/components/FriendInspectModal';
      import { ItemPickerModal } from './src/components/ItemPickerModal';

      const mockUser = {
        id: 1,
        username: 'admin',
        role: 'admin',
        disabled: false,
        createdAt: 1700000000000,
        lastLoginAt: 1700000000000,
      };
      const mockAccount = {
        id: 1,
        qq: '10001',
        nickname: '测试农牧账号非常长昵称截断检查测试',
        loggedIn: true,
        state: 'working',
        stateText: '工作中……',
      };
      const mockStatus = {
        accountId: 1,
        qq: '10001',
        nickname: '测试农牧账号非常长昵称截断检查测试',
        loggedIn: true,
        state: 'working',
        stateText: '工作中……',
        workDomains: {
          farm: { state: 'working' },
          ranch: { state: 'idle' },
        },
        farm: { running: true, level: 40, gold: 10000, exp: 5000, lands: [], timeLands: [], friends: [] },
        ranch: { running: false, level: 20, gold: 5000, exp: 1000, animals: [], friends: [] },
        serverTime: Date.now(),
      };
      const LAND_TIERS = [
        ['yellow', '普通黄土'],
        ['red', '红土地'],
        ['black', '黑土地'],
        ['gold', '金土地'],
        ['purple', '紫晶土地'],
        ['blue', '蓝晶土地'],
        ['blackgold', '黑金土地'],
        ['vip', 'VIP 土地'],
      ];

      function Harness() {
        const [isDark, setIsDark] = useState(false);
        const [sidebarOpen, setSidebarOpen] = useState(false);
        const [confirmOpen, setConfirmOpen] = useState(false);
        const [adminOpen, setAdminOpen] = useState(false);
        const [inspectOpen, setInspectOpen] = useState(false);
        const [pickerOpen, setPickerOpen] = useState(false);
        const [picked, setPicked] = useState('');

        useEffect(() => {
          document.body.classList.toggle('dark', isDark);
          const meta = document.querySelector('meta[name="theme-color"]');
          if (meta) {
            const c = getComputedStyle(document.body).getPropertyValue('--theme-color').trim();
            if (c) meta.content = c;
          }
        }, [isDark]);

        return (
          <div className="mac-shell">
            <Sidebar
              accounts={[mockAccount]}
              selectedId={1}
              hasLoggedInActive={true}
              currentView="farm"
              mobileOpen={sidebarOpen}
              onCloseMobile={() => setSidebarOpen(false)}
              onSelectAccount={() => {}}
              onAddAccount={() => {}}
              onSelectView={() => {}}
            />
            <div className="mac-main-pane">
              <Titlebar
                currentView="farm"
                hasAccount={true}
                status={mockStatus}
                isDark={isDark}
                webUser={mockUser}
                onOpenMobileMenu={() => setSidebarOpen((v) => !v)}
                onToggleWork={() => {}}
                onResume={() => {}}
                onToggleTheme={() => setIsDark((v) => !v)}
                onConfigureBossKey={() => {}}
                onHideWorkspace={() => {}}
                onSystemAction={() => {}}
                onLogoutQq={() => {}}
                onOpenChangePassword={() => {}}
                onOpenAdminUsers={() => setAdminOpen(true)}
                onLogoutWeb={() => {}}
              />
              <main className="mac-stage">
                <div className="mac-stage-scroll">
                  <div className="mac-card" data-testid="land-card" style={{ padding: 14, display: 'flex', flexWrap: 'wrap', gap: 8 }}>
                    {LAND_TIERS.map(([color, label]) => (
                      <LandBadge key={color} color={color} label={label} />
                    ))}
                  </div>
                  <div className="mac-subbar" style={{ marginTop: 10 }}>
                    <button type="button" className="mac-btn mac-btn--primary" data-testid="btn-primary">主要按钮</button>
                    <button type="button" className="mac-btn mac-btn--success" data-testid="btn-success">成功按钮</button>
                    <button type="button" className="mac-btn mac-btn--danger" data-testid="btn-danger">危险按钮</button>
                    <button type="button" className="mac-btn" data-testid="open-confirm" onClick={() => setConfirmOpen(true)}>打开确认窗</button>
                    <button type="button" className="mac-btn" data-testid="open-admin" onClick={() => setAdminOpen(true)}>打开用户管理</button>
                    <button type="button" className="mac-btn" data-testid="open-inspect" onClick={() => setInspectOpen(true)}>打开好友查看</button>
                    <button type="button" className="mac-btn" data-testid="open-picker" onClick={() => setPickerOpen(true)}>打开图鉴选择</button>
                    <span data-testid="picked-val">{picked}</span>
                  </div>
                  <div className="mac-form-group" style={{ marginTop: 10, maxWidth: 380 }}>
                    <div className="mac-form-row" data-testid="focus-row">
                      <label className="mac-form-label" htmlFor="test-focus-input">焦点测试</label>
                      <input id="test-focus-input" className="mac-form-input" placeholder="测试键盘聚焦" />
                    </div>
                  </div>
                </div>
              </main>
            </div>

            <ConfirmDialog
              open={confirmOpen}
              title="确认危险操作"
              message="确定执行此不可逆操作吗？"
              detail="确认后将立即生效。"
              tone="danger"
              confirmLabel="确认删除"
              onCancel={() => setConfirmOpen(false)}
              onConfirm={() => setConfirmOpen(false)}
            />
            <AdminUsersModal
              open={adminOpen}
              currentUser={mockUser}
              allowRegistration={true}
              onAllowRegistrationChange={() => {}}
              onClose={() => setAdminOpen(false)}
            />
            <FriendInspectModal
              accountId={1}
              friend={inspectOpen ? { uid: 'u1', qq: '20002', nick: '好友甲' } : null}
              onClose={() => setInspectOpen(false)}
            />
            <ItemPickerModal
              open={pickerOpen}
              kind="crops"
              title="选择作物"
              currentValue={picked}
              onSelect={(v) => setPicked(v)}
              onClose={() => setPickerOpen(false)}
            />
          </div>
        );
      }

      createRoot(document.getElementById('app')).render(<Harness />);
    `,
    resolveDir: root,
    loader: 'tsx',
  },
  jsx: 'automatic',
  bundle: true,
  write: false,
  define: { 'process.env.NODE_ENV': '"production"' },
});

const browser = await chromium.launch({
  headless: true,
  executablePath: process.env.CHROMIUM_PATH,
});

try {
  const page = await browser.newPage({ viewport: { width: 1280, height: 800 } });
  const errors = [];
  page.on('pageerror', (e) => errors.push(String(e)));

  await page.route('**/*', async (route) => {
    const url = new URL(route.request().url());
    if (url.pathname === '/') {
      return route.fulfill({
        contentType: 'text/html',
        body: `<!doctype html><html lang="zh-CN"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><meta name="theme-color" content="#f5f5f7"><style>${combinedCss}</style></head><body><div id="app"></div><script src="/app.js"></script></body></html>`,
      });
    }
    if (url.pathname === '/app.js') {
      return route.fulfill({ contentType: 'text/javascript', body: bundle.outputFiles[0].text });
    }
    if (url.pathname === '/api/admin/users') {
      return route.fulfill({
        json: {
          ok: true,
          allowRegistration: true,
          nextAfter: null,
          users: [
            { id: 1, username: 'admin', role: 'admin', disabled: false, accountCount: 1, createdAt: 1700000000000, lastLoginAt: 1700000000000 },
            { id: 2, username: 'bob', role: 'user', disabled: false, accountCount: 0, createdAt: 1700000000000, lastLoginAt: null },
          ],
        },
      });
    }
    if (url.pathname === '/api/accounts/1/friend-inspect') {
      return route.fulfill({
        json: {
          ok: true,
          farm: { level: 12, exp: 0, gold: 0, lands: [] },
          ranch: { level: 8, exp: 0, gold: 0, animals: [], food: 100 },
        },
      });
    }
    if (url.pathname === '/api/gamedata/list') {
      return route.fulfill({
        json: {
          kind: 'crops',
          total: 2,
          items: [
            { id: 1, name: '白萝卜', level: 1, extra: '1季' },
            { id: 2, name: '胡萝卜', level: 2, extra: '1季' },
          ],
        },
      });
    }
    return route.fulfill({ json: { ok: true } });
  });

  await page.goto('http://offline.test/', { waitUntil: 'networkidle' });

  // 1. Desktop 1280x800: sidebar-top bottom aligns with titlebar bottom (<= 1px), zero horizontal overflow
  const align = await page.evaluate(() => {
    const st = document.querySelector('.mac-sidebar-top')?.getBoundingClientRect();
    const tb = document.querySelector('.mac-titlebar')?.getBoundingClientRect();
    return {
      sidebarBottom: st?.bottom ?? -1,
      titlebarBottom: tb?.bottom ?? -1,
      delta: st && tb ? Math.abs(st.bottom - tb.bottom) : 999,
      overflow: document.documentElement.scrollWidth - window.innerWidth,
    };
  });
  assert.ok(align.delta <= 1, `侧栏顶部与顶栏底边对齐误差过大: ${JSON.stringify(align)}`);
  assert.ok(align.overflow <= 0, `桌面端存在水平溢出: ${align.overflow}px`);

  // 2. Contrast check helper (Light & Dark): all 8 LandBadge tiers + Primary/Danger solid buttons >= 4.5:1
  async function checkContrast(themeName) {
    const results = await page.evaluate(() => {
      function parseRgba(str) {
        const m = /rgba?\(\s*([\d.]+)\s*,\s*([\d.]+)\s*,\s*([\d.]+)(?:\s*,\s*([\d.]+))?\s*\)/.exec(str);
        if (!m) return null;
        return [Number(m[1]), Number(m[2]), Number(m[3]), m[4] === undefined ? 1 : Number(m[4])];
      }
      function blend(fg, bg) {
        const a = fg[3];
        return [
          fg[0] * a + bg[0] * (1 - a),
          fg[1] * a + bg[1] * (1 - a),
          fg[2] * a + bg[2] * (1 - a),
          1,
        ];
      }
      function relLum([r, g, b]) {
        const toLin = (c) => {
          const s = c / 255;
          return s <= 0.03928 ? s / 12.92 : Math.pow((s + 0.055) / 1.055, 2.4);
        };
        return 0.2126 * toLin(r) + 0.7152 * toLin(g) + 0.0722 * toLin(b);
      }
      function ratio(c1, c2) {
        const l1 = relLum(c1);
        const l2 = relLum(c2);
        return (Math.max(l1, l2) + 0.05) / (Math.min(l1, l2) + 0.05);
      }

      const cardBg = parseRgba(getComputedStyle(document.querySelector('[data-testid="land-card"]')).backgroundColor);
      const out = [];
      const tierClasses = [];

      for (const el of document.querySelectorAll('.mac-land-badge')) {
        const tierCls = [...el.classList].find((c) => c.startsWith('mac-land-badge--')) ?? '';
        tierClasses.push(tierCls);
        const cs = getComputedStyle(el);
        const fg = parseRgba(cs.color);
        let bg = parseRgba(cs.backgroundColor);
        if ((!bg || bg[3] === 0) && cs.backgroundImage && cs.backgroundImage.includes('gradient')) {
          const firstStop = parseRgba(cs.backgroundImage);
          if (firstStop) bg = firstStop;
        }
        const effectiveBg = bg ? blend(bg, cardBg) : cardBg;
        out.push({ label: `${tierCls}:${el.textContent?.trim()}`, ratio: Number(ratio(fg, effectiveBg).toFixed(2)) });
      }

      for (const id of ['btn-primary', 'btn-success', 'btn-danger']) {
        const el = document.querySelector(`[data-testid="${id}"]`);
        const cs = getComputedStyle(el);
        const fg = parseRgba(cs.color);
        const bg = blend(parseRgba(cs.backgroundColor), cardBg);
        out.push({ label: id, ratio: Number(ratio(fg, bg).toFixed(2)) });
      }
      return { out, tierClasses };
    });

    const expectedTiers = [
      'mac-land-badge--yellow',
      'mac-land-badge--red',
      'mac-land-badge--black',
      'mac-land-badge--gold',
      'mac-land-badge--purple',
      'mac-land-badge--blue',
      'mac-land-badge--blackgold',
      'mac-land-badge--vip',
    ];
    assert.deepEqual(results.tierClasses, expectedTiers, `[${themeName}] 必须渲染全部 8 个互异土地品阶类`);

    for (const item of results.out) {
      assert.ok(item.ratio >= 4.5, `[${themeName}] ${item.label} 对比度 ${item.ratio}:1 低于 WCAG AA (4.5:1)`);
    }
    return results.out;
  }

  const lightContrast = await checkContrast('Light');
  assert.equal(lightContrast.length, 11);

  // 3. Keyboard focus-visible highlight on .mac-form-input inside .mac-form-row
  await page.locator('#test-focus-input').focus();
  const focusShadow = await page.evaluate(() => getComputedStyle(document.querySelector('[data-testid="focus-row"]')).boxShadow);
  assert.notEqual(focusShadow, 'none', '.mac-form-row:focus-within 必须显示清晰焦点高亮');

  // 4. Modals: role="dialog", aria-modal="true", Escape close, [取消] [主操作] order, return focus
  const openConfirmBtn = page.getByTestId('open-confirm');
  await openConfirmBtn.focus();
  await openConfirmBtn.click();
  const confirmDialog = page.getByRole('dialog');
  await confirmDialog.waitFor();
  assert.equal(await confirmDialog.getAttribute('aria-modal'), 'true');
  const btnBoxes = await confirmDialog.evaluate((el) => {
    const btns = [...el.querySelectorAll('.mac-modal-footer button')];
    return btns.map((b) => ({ text: b.textContent?.trim(), x: b.getBoundingClientRect().x }));
  });
  assert.deepEqual(btnBoxes.map((b) => b.text), ['取消', '确认删除']);
  assert.ok(btnBoxes[0].x < btnBoxes[1].x, '底部按钮必须满足 [取消] 在左、[主操作] 在右');
  await page.keyboard.press('Escape');
  await confirmDialog.waitFor({ state: 'detached' });
  const focusedBack = await page.evaluate(() => document.activeElement?.getAttribute('data-testid'));
  assert.equal(focusedBack, 'open-confirm', '关闭 ConfirmDialog 后应回焦至触发按钮');

  // AdminUsersModal reset-password button order & Escape
  await page.getByTestId('open-admin').click();
  const adminDialog = page.getByRole('dialog', { name: '站点用户管理' });
  await adminDialog.waitFor();
  assert.equal(await adminDialog.getAttribute('aria-modal'), 'true');
  await adminDialog.getByRole('button', { name: '重置密码' }).first().click();
  const resetOrder = await adminDialog.evaluate((el) => {
    const btns = [...el.querySelectorAll('form button')];
    return btns.map((b) => ({ text: b.textContent?.trim(), x: b.getBoundingClientRect().x }));
  });
  assert.deepEqual(resetOrder.map((b) => b.text), ['取消', '确认重置']);
  assert.ok(resetOrder[0].x < resetOrder[1].x, '重置密码按钮顺序必须为 [取消] [确认重置]');
  await page.keyboard.press('Escape');
  await adminDialog.waitFor({ state: 'detached' });

  // FriendInspectModal role="dialog" + aria-modal + Escape
  await page.getByTestId('open-inspect').click();
  const inspectDialog = page.getByRole('dialog');
  await inspectDialog.waitFor();
  assert.equal(await inspectDialog.getAttribute('aria-modal'), 'true');
  await page.keyboard.press('Escape');
  await inspectDialog.waitFor({ state: 'detached' });

  // ItemPickerModal keyboard Enter row selection + Escape
  await page.getByTestId('open-picker').click();
  const pickerDialog = page.getByRole('dialog');
  await pickerDialog.waitFor();
  assert.equal(await pickerDialog.getAttribute('aria-modal'), 'true');
  const firstRow = pickerDialog.locator('tbody tr').first();
  assert.equal(await firstRow.getAttribute('tabindex'), '0');
  await firstRow.focus();
  await page.keyboard.press('Enter');
  await pickerDialog.getByRole('button', { name: '确认写入', exact: true }).click();
  await pickerDialog.waitFor({ state: 'detached' });
  assert.equal(await page.getByTestId('picked-val').innerText(), '1');

  // 5. Mobile 390x844: full logged-in Titlebar zero horizontal overflow + UserMenu theme toggle + meta[name="theme-color"] sync + Dark contrast >= 4.5:1
  await page.setViewportSize({ width: 390, height: 844 });
  await page.getByRole('button', { name: '停止农场' }).waitFor();
  await page.getByRole('button', { name: '刷新会话' }).waitFor();
  const mobileLayout = await page.evaluate(() => {
    const tb = document.querySelector('.mac-titlebar');
    return {
      docOverflow: document.documentElement.scrollWidth - window.innerWidth,
      titlebarOverflow: tb ? tb.scrollWidth - tb.clientWidth : 999,
    };
  });
  assert.ok(mobileLayout.docOverflow <= 0, `390px 移动端页面存在水平溢出: ${mobileLayout.docOverflow}px`);
  assert.ok(mobileLayout.titlebarOverflow <= 0, `390px 移动端完整顶栏存在水平溢出: ${mobileLayout.titlebarOverflow}px`);

  assert.equal(await page.locator('meta[name="theme-color"]').getAttribute('content'), '#f5f5f7');
  await page.getByRole('button', { name: /当前站点用户/ }).click();
  await page.getByRole('button', { name: '切换为暗色外观' }).click();
  assert.equal(await page.evaluate(() => document.body.classList.contains('dark')), true);
  assert.equal(await page.locator('meta[name="theme-color"]').getAttribute('content'), '#1a1a1d');

  // Verify Dark mode contrast >= 4.5:1 for all 8 distinct LandBadge tiers + Primary/Success/Danger buttons
  const darkContrast = await checkContrast('Dark');
  assert.equal(darkContrast.length, 11);

  // Toggle back to Light via UserMenu
  await page.getByRole('button', { name: /当前站点用户/ }).click();
  await page.getByRole('button', { name: '切换为亮色外观' }).click();
  assert.equal(await page.evaluate(() => document.body.classList.contains('dark')), false);
  assert.equal(await page.locator('meta[name="theme-color"]').getAttribute('content'), '#f5f5f7');

  assert.deepEqual(errors, []);
  console.log('ui-design-consistency.mjs PASS (双主题 8 级互异土地+3 实心按钮 AA≥4.5:1、1280 顶侧对齐≤1px、390 完整顶栏零溢出+菜单切肤+theme-color、焦点高亮、弹窗 Escape/回焦/按钮顺序)');
} finally {
  await browser.close();
}
