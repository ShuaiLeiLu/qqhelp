# QQ农牧助手 Web 端设计规范（`design.md`）

> 本文档为 `shuaileilu/qqhelp` 前端（`web/frontend/`）的唯一 UI/UX 设计与工程实现规范。所有新增页面、组件、弹窗与样式重构均须严格遵循本规范，并通过 `web/frontend/test/ui-design-guard.mjs`、`web/frontend/test/ui-design-consistency.mjs` 与 `web/frontend/test/no-plugin-guard.mjs` 自动守卫校验。
> 技术栈基线：**React 18 + TypeScript 5.7 + Vite 6 + 自研 `MacControls` + 原生 CSS Design Tokens**（无第三方重型 UI 框架）。

---

## 1. 设计原则与视觉定位

1. **桌面级挂机运维工具感（macOS Sequoia HIG 语汇）**
   - 以清晰克制的亮/暗双主题中性表面承载高频挂机状态、农牧数据与运维操作，强调扫读效率与操作确定性。
2. **四层信息密度与视觉层级**
   - 信息按「概览指标条（`.mac-metric-ribbon`）→ 工具与筛选条（`.mac-subbar`）→ 紧凑数据表（`.mac-table-wrap > .mac-table--compact`）→ 二级弹窗（`<MacModal>` / `<ConfirmDialog>`）」四层组织。
3. **单一真相源（SSOT）与双主题 AA 对比度**
   - 所有色彩、外壳尺寸、断点、圆角、阴影、`z-index` 均以 `web/frontend/src/styles/tokens.css` 为唯一来源；亮色与暗色（`body.dark`）下所有可读文字与按钮前景色对比度必须满足 **WCAG AA ≥ 4.5:1**。
   - **禁止补丁式覆写**：严禁在 `layout.css` / `components.css` 末尾用重复选择器覆写外壳尺寸（侧栏宽、顶栏高、状态栏高）。
4. **安全、去插件与双层账号概念红线**
   - 彻底去插件化：严禁任何「插件」「启用插件」「鲨鱼宿主」及历史作者署名、赞赏码、非官方外连域名（`no-plugin-guard.mjs` 0 违规）。
   - 清晰区隔「**网站账号**（站内登录/注册/改密/退出网站登录——仅退出网页，后台 QQ 挂机继续运行）」与「**QQ 挂机账号**（添加/授权/切换/注销当前 QQ 挂机）」。

---

## 2. Design Tokens 规范（`web/frontend/src/styles/tokens.css`）

> **硬性禁令**：
> 1. 所有 `.tsx` 组件文件严禁出现硬编码 `#hex`、`rgb()`、`rgba()` 色值及内联 `zIndex` 数字；
> 2. `base.css`、`layout.css`、`components.css` 中严禁出现非白名单的裸 `#hex` 与裸 `z-index: <数字>`。

### 2.1 外壳尺寸与视口规范（唯一定义于 `tokens.css`）
- `--sidebar-w: 232px`（桌面左侧栏宽度）
- `--titlebar-h: 64px`（顶栏与侧栏顶部 `.mac-sidebar-top` 严格等高，杜绝错台）
- `--statusbar-h: 32px`（桌面底部状态栏高度）
- 根容器 `.mac-shell` 使用 `height: 100vh; height: 100dvh; width: 100%;`，适配移动端动态地址栏且不因滚动条导致水平裁剪。

### 2.2 色彩系统（Light / `body.dark` 双主题映射）

| 类别 | Token 变量 | 亮色值 | 暗色值（`body.dark`） | 使用场景与对比度规则 |
|---|---|---|---|---|
| **表面层级** | `--bg-canvas` | `#f5f5f7` | `#171719` | 应用主画布、表单分组底色 |
| | `--bg-window` | `#ffffff` | `#1e1e20` | 主窗体、顶栏、模态框容器 |
| | `--bg-elevated` | `#ffffff` | `#26262a` | 卡片、按钮、标题头、悬浮控件 |
| | `--bg-sidebar` / `--bg-titlebar` | `rgba(240,240,245,.86)` / `rgba(250,250,252,.86)` | `rgba(34,34,38,.88)` / `rgba(30,30,34,.88)` | 侧栏与磨砂顶栏 |
| | `--bg-popover` / `--bg-scrim` | `rgba(248,248,250,.92)` / `rgba(0,0,0,.28)` | `rgba(42,42,46,.94)` / `rgba(0,0,0,.55)` | 浮层/Tooltip、全部模态遮罩 |
| | `--bg-subtle` / `--bg-hover` / `--bg-active` | 3.5% / 5.5% / 9% 叠色 | 4.5% / 7.5% / 12% 叠色 | 弱背景、悬停态、按压态 |
| | `--bg-input` / `--bg-segmented` | `#ffffff` / `rgba(118,118,128,.12)` | `rgba(255,255,255,.06)` / `rgba(255,255,255,.09)` | 输入框底、分段控件轨道 |
| **文字层级** | `--text-primary` | `#1d1d1f` | `#f5f5f7` | 标题、正文、核心数值 |
| | `--text-secondary` | `#58585e` | `#aeaeb2` | 次要说明、表头、状态文字 |
| | `--text-tertiary` | `#6e6e73` | `#8e8e93` | 辅助文案、时间戳 |
| | `--text-quaternary` | `#8e8e93` | `#636366` | **仅限占位符、禁用态与装饰性图标，严禁作为可读正文** |
| | `--text-on-accent` | `#ffffff` | `#ffffff` | 实心强调/危险/成功按钮与选中态前景色 |
| **边框层级** | `--border-hairline`（别名 `--border-subtle`） | `rgba(0,0,0,.085)` | `rgba(255,255,255,.09)` | 区域分割线、表行分割 |
| | `--border-card` / `--border-control` / `--border-strong` | 7.5% / 14% / 22% | 8.5% / 15% / 24% | 卡片框、默认控件框、悬停/强调框 |
| **交互与语义色** | `--accent` / `--accent-solid` / `--accent-text` / `--accent-soft` / `--accent-ring` | `#007aff` / `#0066d6`（AA 5.42:1）/ `#0066d6` / 12% / 35% | `#0a84ff` / `#0071e3`（AA 4.70:1）/ `#64b5ff` / 22% / 45% | 主按钮实心底用 `--accent-solid` 保 AA ≥ 4.5:1 |
| | `--green` / `--green-solid` / `--green-text` / `--green-soft` | `#34c759` / `#167936`（AA 5.49:1）/ `#167936` / 14% | `#30d158` / `#188038`（AA 4.92:1）/ `#4cd96e` / 18% | 成功实心按钮用 `--green-solid` 保 AA ≥ 4.5:1 |
| | `--orange` / `--orange-text` / `--orange-soft` | `#ff9500` / `#a85500` / 14% | `#ff9f0a` / `#ffb340` / 18% | 警告、休息中 |
| | `--red` / `--red-solid` / `--red-text` / `--red-soft` | `#ff3b30` / `#c4231b`（AA 5.83:1）/ `#c4231b` / 12% | `#ff453a` / `#d92d20`（AA 4.83:1）/ `#ff6961` / 18% | 危险实心按钮用 `--red-solid` 保 AA ≥ 4.5:1 |
| | `--indigo` / `--indigo-text` / `--indigo-soft` | `#5856d6` / `#4240b8` / 13% | `#5e5ce6` / `#8c8aff` / 22% | 监控模式、表格选中高亮混色 |
| | `--brand-gradient` / `--switch-thumb` | 品牌绿渐变 / `#ffffff` | 品牌绿渐变 / `#ffffff` | 侧栏品牌标、认证页徽标、开关滑块 |
| **土地品阶令牌** | `--land-{yellow,red,black,gold,purple,blue,blackgold,vip}-{dot,bg,fg,border}` | 亮色品阶语义值（对比度 ≥ 4.5:1） | 暗色亮化品阶语义值（在 `#26262a` 上对比度均 ≥ 4.5:1） | `LandBadge` 与农地品阶行条，严禁在 TSX 硬编码色值 |

#### 显式白底例外白名单（全站仅允许以下 3 处，且须通过语义令牌引用）
1. `--surface-qr: #ffffff`（`.mac-qr-img`）— QQ 授权二维码扫描底色，保障扫码识读率；
2. `--surface-captcha: #ffffff`（`.mac-capframe`）— 外部验证码 iframe 白底适配；
3. `--surface-paper: #ffffff` / `--ink-paper: #1f1f1f`（`.mac-desktop-log-text.is-rich`）— 原版桌面 RTF 富文本日志纸面呈现，暗色下保留纸张语义并带清晰边框。

> **主题色同步**：`App.tsx` 切换 `body.dark` 时必须同步更新 `<meta name="theme-color">`（亮色 `#f5f5f7` / 暗色 `#1a1a1d`）。

### 2.3 排版系统
- **字体栈**：正文 `--font-sans`，数字/代码/QQ 号/日志 `--font-mono`。
- **字号阶梯**：页首大标题 `19px–24px`（650）；顶栏/弹窗标题 `14px–17px`（600）；正文/按钮/输入/表格 `13px`（行高 `1.48`）；次级正文/紧凑表 `12px–12.5px`；状态栏/角标 `11px–11.5px`（**可读正文严格 ≥ 12px**）。
- **数字防抖**：所有金额、等级、数量、倒计时、时间戳必须加 `.tabular`；QQ 号、ID、协议名必须加 `.mono`。

### 2.4 间距、圆角、阴影与 8 档 `z-index` 阶梯
- **间距**：`4px` 基数步进（`4 / 6 / 8 / 12 / 14 / 16 / 20 / 24 / 28px`）。
- **圆角**：`--radius-xs (5px)`、`--radius-sm (6px)`、`--radius-md (8px)`、`--radius-lg (11px)`、`--radius-xl (14px)`、`--radius-pill (999px)`。
- **8 档语义 `z-index` 令牌（`tokens.css` 唯一声明）**：

| Token | 值 | 适用层级 |
|---|---:|---|
| `--z-sticky` | `10` | 表头吸顶、局部提示 tooltip |
| `--z-header` | `20` | `.mac-titlebar`、认证页主题切换按钮 |
| `--z-sidebar` | `30` | 桌面 `.mac-sidebar` |
| `--z-scrim` | `40` | 移动端侧栏遮罩 `.mac-sidebar-scrim` |
| `--z-drawer` | `50` | 移动端滑出侧栏抽屉 |
| `--z-modal` | `80` | 一级模态框（`TabConfigModal`、`FriendInspectModal`、`AdminUsersModal`、`ChangePasswordModal`、`ActivitiesView` 详情弹窗） |
| `--z-modal-nested` | `90` | 二级嵌套弹窗与确认框（`ItemPickerModal`、`<ConfirmDialog>`） |
| `--z-popover` | `100` | 右键菜单 `.mac-ctx-menu`、顶栏下拉浮层 `.mac-quick-actions-panel` |

---

## 3. 布局骨架与 3 档响应式断点

### 3.1 页面骨架
1. **认证门禁（`AuthGateView`，`authPhase !== 'app'`）**：全屏分栏落地页 `.mac-auth-gate.mac-auth-page`（桌面端左侧品牌与能力概览面 + 右侧开放式表单面，窄屏 `<= 920px` 自动切换为带品牌顶栏的全屏单栏登录页），顶栏常驻主题切换键；未登录前严禁挂载工作区外壳与发起业务请求/SSE。
2. **主工作台（`App.tsx`，`authPhase === 'app'`）**：左侧固定 `.mac-sidebar`（`var(--sidebar-w)`）+ 右侧 `.mac-main-pane`（顶栏 `.mac-titlebar` + 唯一主纵向滚动舞台 `.mac-stage > .mac-stage-scroll` + 桌面状态栏 `.mac-statusbar` 或移动端 `.mac-tabbar`）。

### 3.2 3 档统一响应式断点（严禁使用离散 `640px` 等其他断点）
1. **`<= 920px`（平板/窄屏抽屉断点）**：侧栏抽屉化、顶栏显示汉堡菜单、双栏设置布局收敛为单列。
2. **`<= 760px`（底部导航与单栏表单断点）**：底部 `MobileTabBar`（5 项，高度 ≥ 48px）生效并隐藏桌面状态栏、设置行（`.mac-setting-row`）转为纵向堆叠、概览指标转两列。
3. **`<= 600px`（手机紧凑断点）**：顶栏自动折行、工具条换行、`.mac-hide-xs` 折叠次要文案；**手机端主题切换通过 `UserMenu` 下拉菜单常驻可达**，不得丢失。

### 3.3 表格与定宽防溢出硬规约
- 全站所有 `<table>` **必须**包裹在 `<div className="mac-table-wrap">`（`overflow-x: auto`）中。
- 工具栏搜索框与输入框禁止固定死宽，必须使用流式宽度（如 `width: min(210px, 100%)` 或 `maxWidth: '100%'`）。
- 浮层菜单统一限制 `max-width: calc(100vw - 24px)` 防止极窄屏向左裁切。

---

## 4. 核心组件与交互模式规范

### 4.1 控件统一标准
| 场景 | 标准实现 | 禁止做法 |
|---|---|---|
| 按钮 | `<button type="button\|submit" className="mac-btn [--primary\|--success\|--danger\|--ghost] [--sm\|--lg\|--icon]">` | 裸 `<button>`、无 `type` 按钮 |
| 文本/数字输入 | `<input className="mac-input">` 或表单组内 `.mac-form-input` | 裸 `<input>` |
| 下拉选择 | `<select className="mac-select">` | 裸 `<select>` |
| 布尔功能开关 | `<MacSwitch checked={...} onChange={...} ariaLabel="..." />` | 裸 `<input type="checkbox">` 充当模块功能开关 |
| 多选行 / 表单勾选 | `<input type="checkbox" className="mac-checkbox" />` 或 `.mac-check` | 无统一样式的散落 checkbox |
| 模块自动托管开关 | `<button type="button" className="mac-pill mac-pill--green\|muted" aria-pressed={...}>` | `<span onClick>` 伪按钮 |
| 分组卡片 / 折叠面板 | `.mac-panel-card` / `.mac-settings-card` + `.mac-fieldset` | 未定义类名（如 `module-card`）或浏览器默认灰框 |
| 表格 | `<div className="mac-table-wrap"><table className="mac-table [mac-table--compact]">` | 未包裹的裸 `<table>` |

### 4.2 统一弹窗与确认体系（`ConfirmDialog.tsx`）
- **严禁调用 `window.alert()`、`window.confirm()`、`window.prompt()`，严禁渲染无样式的裸 `<dialog>`**。
- 所有模态弹窗统一使用 `<MacModal>`（导出自 `web/frontend/src/components/ConfirmDialog.tsx`）：
  - 必备属性：`role="dialog"`、`aria-modal="true"`、`aria-labelledby`（或 `aria-label`）、`Escape` 键关闭（多层叠加时仅关最顶层）、遮罩点击关闭、关闭后焦点回焦至触发元素。
  - 层级：`nested={false}` 走 `var(--z-modal)`，`nested={true}` 走 `var(--z-modal-nested)`。
  - **按钮顺序铁律（macOS HIG）**：底部操作栏右侧固定为 **`[取消] [主操作]`**（主操作或危险操作在最右侧）。
- 所有确认动作统一使用 `<ConfirmDialog>`（支持 `tone="danger" | "primary"`、合并多步确认为单次清晰说明）。
- 轻量工具弹窗（`QuickActions`、`DesktopLogDialog`）若使用原生 `<dialog>`，必须挂载 `.mac-quick-action-dialog` 样式类。

### 4.3 异步反馈、无障碍与键盘交互
- **防连点**：所有网络操作按钮（含顶栏「开始/停止工作」「刷新会话」）在执行期间必须 `disabled={busy}` 并呈现进行中反馈。
- **状态与错误语义**：错误/危险通知条统一使用 `.mac-notice--danger` + `role="alert"`；普通状态/成功提示使用 `role="status"`。
- **键盘焦点可见**：全局 `:focus-visible` 保留 `2.5px solid var(--accent-ring)`；`.mac-form-row:focus-within` 必须呈现清晰焦点环；所有可点击表格行（`<tr>`）必须支持 `tabIndex={0}` 与 `Enter` / `Space` 键盘触发。
- **无障碍标签**：所有仅图标按钮必须具备 `aria-label` 与 `title`；装饰性 SVG 保持 `aria-hidden="true"`。
