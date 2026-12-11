# QQ农牧助手 · 仓库说明

原软件：`QQHelper_1547.exe`（Delphi VCL 桌面版，QQ农场+牧场三合一挂机助手，v1.5.4.603）。
网页端重实现（**只做网页端**；逻辑照抄原软件，不增自己的逻辑）+ Docker 服务端挂机部署。

## 目录

| 路径 | 内容 |
|---|---|
| `QQHelper_1547.exe` | 原软件（加壳 PE） |
| `QQHelper_unpacked.exe` | 解包重建 PE（unicorn 模拟 loader 后重建，Ghidra 分析目标） |
| `docs/QQ农牧助手_逆向分析与网页开发文档.md` | **主文档**：逆向分析 12 章 + 网页端移植设计 + 开发进度 |
| [原版功能与网页端差异](docs/QQHelper_1547_Function_Parity.md) | QQHelper 1.5.4.603 功能、已确认差异和验收状态 |
| [原版窗体和设置清单](docs/QQHelper_1547_UI_Inventory.md) · [动作调用核对](docs/QQHelper_1547_Action_Audit.md) | DFM 入口、选项、事件及 362 个动作的本地调用线索 |
| [原版设置与本地配置对照](docs/QQHelper_1547_Option_Audit.md) | 463 个设置控件的原版属性、Web 字段和 worker 引用 |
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

## 导入原版好友缓存

在安装了 32 位 Microsoft Access 驱动的 Windows 上，使用原版 `Data.mdb` 的稳定副本。目标 QQ 账号需已在网页登录并取得农场 UID。先停止使用该网页数据库的后端，再在 `web/backend` 运行下列命令。

```powershell
npm run import:desktop-lands -- --account 123456789 --mdb 'D:\QQHelper\Data.mdb' --data-dir 'C:\workspace\qqhelper\web\data'
npm run import:desktop-animals -- --account 123456789 --mdb 'D:\QQHelper\Data.mdb' --data-dir 'C:\workspace\qqhelper\web\data'
```

`--data-dir` 指向网页实际使用且包含 `qqhelper.db` 的数据目录。`import:desktop-lands` 导入好友土地和鱼塘，`import:desktop-animals` 导入好友牧场的动物阶段和回访时间。导入通过临时副本读取原库，保留同时间或更新的本地快照。重启后端并开工后，计时器按导入的时间回访当前名单里的好友。牧场回访先读取实时栏位，再根据回包判断能否操作。 [土地和鱼塘迁移对照](docs/QQHelper_1547_Function_Parity.md#desktop-lands-import) [牧场迁移对照](docs/QQHelper_1547_Function_Parity.md#desktop-animals-import)

## 导入原版播种设置

先停止使用目标网页数据库的后端，再在 `web/backend` 按原版数据目录或具体文件导入。

```powershell
npm run import:desktop-planting -- --account 123456789 --desktop-root 'D:\QQHelper' --data-dir 'C:\workspace\qqhelper\web\data'
npm run import:desktop-planting -- --account 123456789 --settings 'D:\QQHelper\123456789\setting.dat' --data-dir 'C:\workspace\qqhelper\web\data'
```

`--account` 填网页中已有的 QQ 号，`--data-dir` 指向包含 `qqhelper.db` 的目录。`--desktop-root` 指向含 QQ 号子目录的原版数据根目录。命令按地块编号导入普通地、VIP 地和时光地的播种规则，并导入文件提供的种子锁、好友白名单及已对照的农牧作业设置，包括施肥档位、延迟收获和刷经验开关。原版 `WhiteList` 替换网页中的 UID 白名单，已按 QQ 号保存的条目继续生效。主文件无法读取时会尝试同目录的 `setting.dat.bak`。重启后端后，可在农牧设置、种子背包及好友白名单查看导入结果。 [好友白名单迁移](docs/QQHelper_1547_Function_Parity.md#desktop-friend-white-list-import)

如需在首次建立网页账号时自动导入，可在启动后端前设置 `QQHELPER_DESKTOP_ROOT`。已有账号重新登录时沿用网页设置，可用上述命令重新导入。

```powershell
$env:QQHELPER_DESKTOP_ROOT = 'D:\QQHelper'
npm start
```

原版若使用 Windows「文档」下的「QQ农牧助手」作为数据目录，将该目录填入 `--desktop-root` 或 `QQHELPER_DESKTOP_ROOT`。 [原版格式与验证](docs/QQHelper_1547_Function_Parity.md#desktop-planting-import)

导入的好友巡检设置包括各域的小手刷新周期、好友等级门槛、偷取延时、赶产、翻阅间隔和每批休息。 [巡检设置迁移](docs/QQHelper_1547_Function_Parity.md#desktop-friend-scan-settings-import)

## 恢复原版农牧今日统计

设置 `QQHELPER_DESKTOP_ROOT` 后，首次建立的网页账号会读取该 QQ 的 `temp.dat`。已有账号可在 `web/backend` 下手动导入。

```powershell
npm run import:desktop-ranch-today -- --account 123456789 --desktop-root 'D:\QQHelper' --data-dir 'C:\workspace\qqhelper\web\data'
npm run import:desktop-farm-today -- --account 123456789 --desktop-root 'D:\QQHelper' --data-dir 'C:\workspace\qqhelper\web\data'
```

命令需要目标账号已取得农场 UID。牧场恢复当天的收获经验、帮忙经验和两类金币，农场还恢复两类点券。两条命令也会恢复各自场景的当日刷经验上限标记。网页已有的同日统计、训练回包和手动复位优先。主文件无法读取时会尝试原版保存过程中的 `temp.dat.tmp`。后端重启后可在对应场景的今日统计查看导入值。 [原版牧场格式](docs/QQHelper_1547_Function_Parity.md#desktop-ranch-today-import) [原版农场格式](docs/QQHelper_1547_Function_Parity.md#desktop-farm-today-import) [经验上限迁移](docs/QQHelper_1547_Function_Parity.md#desktop-experience-limit-import)

牧场导入还会配对同一 QQ 的 `setting.dat`，恢复当天打蚊和收便便的到限标记。网页已保存的同日限额状态优先。 [牧场帮忙限额迁移](docs/QQHelper_1547_Function_Parity.md#desktop-ranch-help-limit-import)

农场导入还会读取 `temp.dat` 中当天已确认的好友上贡次数。网页已有的同日次数优先，满 50 次后跳过上贡提交，换日重新计次。 [农场上贡次数迁移](docs/QQHelper_1547_Function_Parity.md#desktop-farm-tribute-import)

## 查看原版农牧日志

后端设置 `QQHELPER_DESKTOP_ROOT` 后，打开账号的控制台日志并点击「原版日志」。默认从该 QQ 目录读取农场 `NCLog.txt` 或牧场 `MCLog.txt`。切到「富文本」可查看 `农场日志.rtf` 或 `牧场日志.rtf` 中带颜色的主窗日志。两种视图都按原文件顺序分页，保留原始时间。原版常规条目只记录时分秒。 [原版日志格式与取证](docs/QQHelper_1547_Function_Parity.md#desktop-operation-logs)

## 对照原软件的约定（摘要）

- 选项默认值 = 原 DFM 值；状态机文案 = 原字符串（开始工作/休息中……/监控中……/罢工…/距离自动关机还剩 %d 秒…/防降级自动退出农场）。
- 端点/表/文件 = 原样（cgi_farm_*/cgi_fish_*/cgi_buy_animal；Lands/Animals；农场日志/牧场日志）。
- 名称/阶段 = 原软件 xml/NCdata_zh_CN.xml（cropNames.ts 3885 条）；作物/动物主数据 = 原软件下载的 xml/crop.xml + xml/animal.xml。
- 皮肤 = TsSkinManager(c:\Skins) 网页化：侧栏"皮肤"按钮暗/亮主题（localStorage 持久）。
- 详见文档 §9（移植设计）与 §12（进度）。

## 视图巡览

`_tour_main/_friends/_shop/_bag/_storage/_opts/_dark.png`（headless 截图）；原软件原生运行截屏 `_shot1.png`。

## shark 插件功能库（网页端「插件功能」）

REA 清单覆盖其中十五个插件。每包的功能、执行入口、已回放行为与剩余差异见[十五个插件逐项审计](docs/SHARK_15_FUNCTION_AUDIT.md)。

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
