import assert from 'node:assert/strict';
import { readdirSync, readFileSync, statSync } from 'node:fs';
import { join, relative } from 'node:path';
import { fileURLToPath } from 'node:url';

const frontendRoot = fileURLToPath(new URL('../', import.meta.url));
const repoRoot = fileURLToPath(new URL('../../../', import.meta.url));
const srcDir = join(frontendRoot, 'src');
const stylesDir = join(srcDir, 'styles');

const violations = [];

function walk(dir, out = []) {
  for (const name of readdirSync(dir)) {
    const full = join(dir, name);
    const st = statSync(full);
    if (st.isDirectory()) walk(full, out);
    else out.push(full);
  }
  return out;
}

// 1. Verify lowercase design.md exists at repository root with frozen sections
const designPath = join(repoRoot, 'design.md');
let designDoc = '';
try {
  designDoc = readFileSync(designPath, 'utf8');
} catch {
  violations.push('仓库根目录缺少 design.md');
}
for (const requiredToken of [
  '--sidebar-w',
  '--titlebar-h',
  '--statusbar-h',
  '--z-popover',
  '--surface-qr',
  '--surface-captcha',
  '--surface-paper',
  '920px',
  '760px',
  '600px',
  'ConfirmDialog',
  'MacModal',
]) {
  if (designDoc && !designDoc.includes(requiredToken)) {
    violations.push(`design.md 缺少关键规范条款: ${requiredToken}`);
  }
}

// 2. Scan all TS/TSX files under web/frontend/src/
const sourceFiles = walk(srcDir).filter((f) => /\.(tsx?|mts)$/.test(f));
for (const file of sourceFiles) {
  const rel = relative(frontendRoot, file);
  const content = readFileSync(file, 'utf8');
  const lines = content.split('\n');

  lines.forEach((line, idx) => {
    const lineNo = idx + 1;

    // 2a. Zero window.alert / window.confirm / window.prompt
    if (/\bwindow\.(alert|confirm|prompt)\s*\(/.test(line)) {
      violations.push(`${rel}:${lineNo} 禁止调用浏览器原生弹窗: ${line.trim()}`);
    }

    // 2b. Zero naked <dialog> without className (must use MacModal or explicit styled class)
    if (/<dialog\b/.test(line)) {
      const snippet = lines.slice(idx, Math.min(lines.length, idx + 4)).join(' ');
      if (!/<dialog\b[^>]*\bclassName=/.test(snippet)) {
        violations.push(`${rel}:${lineNo} 禁止裸 <dialog> 元素: ${line.trim()}`);
      }
    }

    // 2c. Zero undefined module-card className
    if (/\bclassName=["'][^"']*\bmodule-card\b/.test(line)) {
      violations.push(`${rel}:${lineNo} 禁止使用未定义类 module-card: ${line.trim()}`);
    }

    // 2d. Zero hardcoded hex/rgb/rgba color literals and zero inline zIndex in TSX
    if (file.endsWith('.tsx')) {
      const stripped = line.replace(/\/\/.*$/, '');
      if (/#[0-9a-fA-F]{3,8}\b/.test(stripped) || /\brgba?\s*\(/.test(stripped)) {
        violations.push(`${rel}:${lineNo} TSX 禁止硬编码色值: ${line.trim()}`);
      }
      if (/\bzIndex\s*:/.test(stripped)) {
        violations.push(`${rel}:${lineNo} TSX 禁止内联 zIndex，请统一通过 CSS var(--z-*) 管理: ${line.trim()}`);
      }
    }
  });
}

// 3. Scan layout.css and components.css for non-whitelist #hex, numeric z-index, and 640px breakpoint
for (const cssName of ['layout.css', 'components.css']) {
  const cssPath = join(stylesDir, cssName);
  const content = readFileSync(cssPath, 'utf8');
  const lines = content.split('\n');

  lines.forEach((line, idx) => {
    const lineNo = idx + 1;
    const noComment = line.replace(/\/\*.*?\*\//g, '');
    if (/#[0-9a-fA-F]{3,8}\b/.test(noComment)) {
      violations.push(`src/styles/${cssName}:${lineNo} CSS 禁止非白名单硬编码 #hex: ${line.trim()}`);
    }
    if (/\bz-index\s*:\s*-?\d+/.test(noComment)) {
      violations.push(`src/styles/${cssName}:${lineNo} CSS 禁止裸数字 z-index，请使用 var(--z-*): ${line.trim()}`);
    }
    if (/@media\b[^;{]*640px/.test(noComment)) {
      violations.push(`src/styles/${cssName}:${lineNo} CSS 禁止离散 640px 断点，请统一使用 920/760/600px: ${line.trim()}`);
    }
  });
}

// 4. Verify tokens.css SSOT & layout.css zero shell-dimension override conflict
const tokensCss = readFileSync(join(stylesDir, 'tokens.css'), 'utf8');
for (const requiredDef of [
  '--theme-color: #f5f5f7;',
  '--theme-color: #1a1a1d;',
  '--sidebar-w: 232px;',
  '--titlebar-h: 64px;',
  '--statusbar-h: 32px;',
  '--z-sticky: 10;',
  '--z-header: 20;',
  '--z-sidebar: 30;',
  '--z-scrim: 40;',
  '--z-drawer: 50;',
  '--z-modal: 80;',
  '--z-modal-nested: 90;',
  '--z-popover: 100;',
  '--surface-qr: #ffffff;',
  '--surface-captcha: #ffffff;',
  '--surface-paper: #ffffff;',
]) {
  if (!tokensCss.includes(requiredDef)) {
    violations.push(`src/styles/tokens.css 缺少核心令牌定义: ${requiredDef}`);
  }
}

const layoutCss = readFileSync(join(stylesDir, 'layout.css'), 'utf8');
if (/--(sidebar-w|titlebar-h|statusbar-h)\s*:/.test(layoutCss)) {
  violations.push('src/styles/layout.css 禁止覆写外壳尺寸令牌（须统一在 tokens.css 维护）');
}
if (!/\.mac-shell\s*\{[^}]*height:\s*100dvh;[^}]*width:\s*100%;/s.test(layoutCss)) {
  violations.push('src/styles/layout.css 的 .mac-shell 必须使用 height: 100dvh 与 width: 100%');
}

// 5. Verify components.css has no duplicate top-level selector blocks for merged selectors
const componentsCss = readFileSync(join(stylesDir, 'components.css'), 'utf8');
for (const selector of ['.mac-quick-action-footer', '.mac-console-foot', '.mac-quick-head']) {
  const escaped = selector.replace('.', '\\.');
  const re = new RegExp(`^${escaped}\\s*\\{`, 'gm');
  const matches = componentsCss.match(re) ?? [];
  if (matches.length !== 1) {
    violations.push(`src/styles/components.css 存在重复或缺失选择器 ${selector}（出现 ${matches.length} 次）`);
  }
}

assert.deepEqual(violations, [], `UI 设计规范静态守卫发现 ${violations.length} 处违规:\n${violations.join('\n')}`);
console.log('ui-design-guard.mjs PASS (0 违规：design.md / Token / z-index / 断点 / 0 裸弹窗 / 0 原生 confirm/alert / 0 重复选择器)');
