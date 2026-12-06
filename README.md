# QQ农牧助手 · 仓库说明

原软件：`QQHelper_1547.exe`（Delphi VCL 桌面版，QQ农场+牧场三合一挂机助手，v1.5.4.603）。
网页端重实现（**只做网页端**；逻辑照抄原软件，不增自己的逻辑）+ Docker 服务端挂机部署。

## 目录

| 路径 | 内容 |
|---|---|
| `QQHelper_1547.exe` | 原软件（加壳 PE） |
| `QQHelper_unpacked.exe` | 解包重建 PE（unicorn 模拟 loader 后重建，Ghidra 分析目标） |
| `docs/QQ农牧助手_逆向分析与网页开发文档.md` | **主文档**：逆向分析 12 章 + 网页端移植设计 + 开发进度 |
| `web/backend/` | Node 24 + TS + express + node:sqlite 后端（会话/CGI/worker/日志/REST/SSE） |
| `web/frontend/` | React 18 + Vite 前端（登录/主面板/商店/背包/仓库/好友/设置） |
| `web/Dockerfile` · `web/docker-compose.yml` | 多阶段镜像 + 部署（8080 + ./data 卷） |
| `shark-plugins/` | 服务器 `/opt/shark/shark-data/plugins` 的 25 个鲨鱼助手插件 `.spz`（zip：shark.json5 + rule.vue + panel.vue + src/*.jsc） |
| `_shark/` | 插件解包树 + `catalog/` 子代理提取的功能清单 + `rea-inventory.json`（REA 扫描） |
| `web/backend/scripts/gen-shark-catalog.mjs` | 功能清单生成器 → `web/backend/src/shark/catalog.ts`（农场/牧场目录 + 去重标记） |
| `_unpacked/ _unpacked2/ _decomp/` | 解包段镜像 / 干净段镜像 / 9,909 函数伪代码语料 |
| `_dfmtree.txt _restree.txt _cjk_clean.txt …` | 24 窗体组件树 / 资源树 / 中文串表（证据） |
| `xml/` | 原软件运行时下载的官方 XML（crop/animal/NCdata/encrypt.js/UCConfig…） |
| `_shot1.png _web*.png` | 原软件原生运行截屏 / 网页端各视图截屏 |

## 快速开始

```bash
# Docker 热更新开发（推荐，前后端源码挂载 + 实时生效）
cd web
docker compose up -d --build
# → http://localhost:8080（前端 Vite HMR + 后端 tsx watch；数据卷 ./data）

# 本机非 Docker 开发
cd web/backend  && npm install && npm run dev      # :8080
cd web/frontend && npm install && npm run dev      # :5173（/api 代理 8080）

# 生产部署（服务端挂机单容器）
cd web
docker compose -f docker-compose.prod.yml up -d --build
# → http://<server>:8080 ；数据卷 ./data（qqhelper.db + logs/）
```

## 对照原软件的约定（摘要）

- 选项默认值 = 原 DFM 值；状态机文案 = 原字符串（开始工作/休息中……/监控中……/罢工…/距离自动关机还剩 %d 秒…/防降级自动退出农场）。
- 端点/表/文件 = 原样（cgi_farm_*/cgi_fish_*/cgi_buy_animal；Lands/Animals；农场日志/牧场日志）。
- 名称/阶段 = 原软件 xml/NCdata_zh_CN.xml（cropNames.ts 3885 条）；作物/动物主数据 = 原软件下载的 xml/crop.xml + xml/animal.xml。
- 皮肤 = TsSkinManager(c:\Skins) 网页化：侧栏"皮肤"按钮暗/亮主题（localStorage 持久）。
- 详见文档 §9（移植设计）与 §12（进度）。

## 视图巡览

`_tour_main/_friends/_shop/_bag/_storage/_opts/_dark.png`（headless 截图）；原软件原生运行截屏 `_shot1.png`。

## shark 插件功能库（网页端「插件功能」）

服务器 `43.155.204.215:/opt/shark/shark-data/plugins` 下 25 个 QQ农场鲨鱼助手（shark 6.2.6）插件 `.spz`
（zip：`shark.json5` 清单 + `rule.vue`/`panel.vue` 界面 + `src/*.jsc` 字节码逻辑）。

- `shark-plugins/` = 下载原件；`_shark/` = 解包树 + `catalog/` 功能清单 + `rea-inventory.json`（REA 逐插件扫描）。
- **归类**：农场域功能 → 「农场」目录；牧场域功能 → 「牧场」目录（`农•活动`/`活动` 的 `pasture_*` 活动模块拆入牧场目录）。
- **去重**：同一功能重复时保留更详细一方（`canonical`＝界面「详细版」徽标），被吸收来源记入 `merged[]`
  （例：`农•活动[番茄]` 吸收 `活动[戒]`；`魔法池[婷婷]@2.2.0` 吸收 `魔法池L[王叔]`；种植/节气/潜艇/表演场各取详细者）。
- 后端 `GET /api/shark` 与 `/api/shark/domain/:domain` 服务 `web/backend/src/shark/catalog.ts`；
  前端侧栏「功能库 → 插件功能」＝农场/牧场目录页签 + 搜索 + 插件/版块/功能/配置键四级展开。
- 重新生成：`node web/backend/scripts/gen-shark-catalog.mjs`（读 `_shark/catalog/*.json` + 各 `shark.json5` + REA 清单）。

## 稳定性

- `web/smoke.mjs`：13 项端到端断言（health/账号/默认值/商店+名称/背包/好友/系统动作/选项存取/更新/日志）全过。
- Docker：`compose up -d --build` 冒烟 ✓（卷持久化 + xml 卷 + 容器内商店 2125 种）。
- Git：初始提交 `145d889` + 校阅提交 `17a6262`（.gitignore 排除大语料）。