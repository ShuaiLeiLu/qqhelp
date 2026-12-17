# QQ农牧助手 · 网页版（服务端挂机）

原软件：`../QQHelper_1547.exe`（Delphi VCL 桌面版，QQ农场+牧场三合一挂机助手）。
逆向分析与开发文档：`../docs/QQ农牧助手_逆向分析与网页开发文档.md`。
本目录 = 网页端重实现（**只做网页端，不做桌面端**；逻辑照抄原软件，不增自己的逻辑）。

## 架构

```
backend/   Node 24 + TypeScript + express + node:sqlite
  src/config.ts      选项模型（默认值照抄 NC/MCOptionForm 的 DFM 值）
  src/db.ts          SQLite：站点用户、会话、QQ 账号属主、账号配置和日志
  src/webAuth.ts     站点注册、登录、会话与管理员接口
  src/log.ts         日志 hub（对应 NCLog/MCLog RichEdit + 农场日志/牧场日志 落盘）+ SSE
  src/qq/session.ts  ptlogin2 会话（密码+验证码 / 扫码 ptqrlogin / cookie 持久化 / 服务器时间校对）
  src/qq/cgi.ts      QQ CGI 客户端（cgi_farm_* / cgi_fish_* / mc cgi_buy_animal，端点照抄原串）
  src/qq/gamedata.ts 官方 XML 游戏数据（crop_data.xml / animal.xml，NativeXml 的替代）
  src/workers/scheduler.ts  账号工作器：空闲/工作中/休息中/监控中/罢工 状态机 + 小循环/大循环/防掉线刷新/自动关机
  src/server.ts      REST + SSE + 静态托管
frontend/  React 18 + Vite + TS
  登录页 = TLogin（普通登录为主）；主面板 = TMain（NC/MC 页 + 工具栏 + 菜地/时光/鱼塘/蜂巢 + 状态栏 + 日志）；
  设置页 = TNCOptionForm/TMCOptionForm/全局。
Dockerfile  多阶段（dev-frontend / dev-backend 热更新开发阶段 + fe / be / prod 生产镜像）
docker-compose.yml  本地开发热更新编排（前端 Vite HMR :8080 代理 /api → 后端 tsx watch，源码目录挂载）
docker-compose.prod.yml  生产挂机编排（单容器 :8080 + ./data 卷 + restart）
```

## Docker 开发（热更新，默认）

```bash
cd web
docker compose up -d --build
# 浏览器打开 http://localhost:8080
# - 修改 frontend/src/**、index.html、vite.config.ts → Vite HMR 实时热更新（不重启后端会话）
# - 修改 backend/src/** → tsx watch 秒级自动热重启
# - 修改 package.json 依赖时可运行 docker compose watch 或重新 docker compose up -d --build
```

## 本机直接开发（非 Docker）

```bash
cd backend  && npm install && QQHELP_PUBLIC_ORIGIN=http://localhost:5173 npm run dev  # :8080
cd frontend && npm install && npm run dev     # :5173（/api 代理到 8080）
```

## Docker 生产部署（服务端挂机）

```bash
cd web
docker compose -f docker-compose.prod.yml up -d --build
# 浏览器打开 http://<server>:8080
```

数据卷 `./data`：qqhelper.db + logs/（农场日志/牧场日志/系统日志）。容器常驻 = 挂机；重启自动恢复账号会话与工作状态（`autoWorkAfterLogin`）。

## 站点登录与 QQ 授权

启动后先创建站点管理员。空白库支持浏览器首次访问引导，也可同时设置 QQHELP_ADMIN_USER 和 QQHELP_ADMIN_PASS 预置管理员。用户名允许 3–32 个 ASCII 字母、数字、下划线或短横线，密码为 8–128 个字符、最多 512 个 UTF-8 字节。已有用户的 SQLite 库会忽略预置凭据，站点密码可在登录后修改。

公开部署可使用 QQHELP_SETUP_TOKEN。配置后，首次网页引导须出示至少 16 字符的令牌。自助注册在初始化后默认开放，管理员可在站点设置关闭。旧库账号及其数据在首次初始化时归首个管理员，启动时以 SQLite 中的账号属主为准。

用户进入站点后才能绑定 QQ。相同 QQ 只能归属一个站点用户。退出网站仅撤销当前网站会话，QQ 挂机继续运行。管理员禁用用户会撤销其网站会话、断开实时日志并停止其全部 QQ 工作者。账号设置与 QQ 凭据保留，重新启用后可由用户恢复作业。

HTTPS 反代部署设置 QQHELP_PUBLIC_ORIGIN 为浏览器使用的完整 origin，并将 QQHELP_TRUST_PROXY 设置为实际直连反代的 IP 或 CIDR。反代应保留外部 Host 并覆盖 X-Forwarded-Proto 与 X-Forwarded-For。可信反代的 HTTPS 请求会收到带 Secure 的会话 Cookie。直连开发默认可用 HTTP。Docker 热更新默认允许 Origin 为 http://localhost:8080，其他访问地址通过 QQHELP_PUBLIC_ORIGIN 指定。 [Express 反代设置](https://expressjs.com/guide/behind-proxies/)

## GitHub Actions 生产发布

推送 `main` 或手动触发「发布 QQ Helper」会构建带游戏 XML 的镜像并推送到公开的 GHCR 仓库，在独立容器中运行冒烟测试，再通过 SSH 让 Windows Docker Desktop 宿主机（`43.155.204.215:7002`，用户 `coco`）拉取镜像并部署。部署脚本将镜像部署为独立容器 `qqhelp`（不创建 Compose 项目分组或前缀），数据保存在外部卷 `zhisuan_qqhelp_data`，容器加入 `zhisuan-local` 网络，反代连接 `127.0.0.1:18080`。发布冒烟在断网容器内使用随机测试密码，并验证迁入测试 QQ 号及普通用户隔离。

首次部署时，将 `deploy/qqhelp-deploy.ps1` 安装到 `C:\ProgramData\ssh\qqhelp-deploy.ps1`，并确保部署目录 `C:\Users\coco\zhisuan-services\apps\qqhelp\deploy\` 存在。把专用部署公钥加入 `C:\ProgramData\ssh\administrators_authorized_keys`，在公钥行前加上 `restrict,command="powershell.exe -NoProfile -NonInteractive -ExecutionPolicy Bypass -File C:/ProgramData/ssh/qqhelp-deploy.ps1"`。将对应私钥保存到仓库的 Actions Secret `QQHELP_DEPLOY_SSH_KEY`，然后触发发布。可在部署目录的 `.env` 中配置 `QQHELP_*` 环境变量（未配置时沿用现有容器中的 `QQHELP_*` 变量）。服务器完成健康检查后才会记录新版本；鉴权版本首次尝试启动后，仅允许部署或回滚到支持站点鉴权的版本。

## 对照原软件的约定

- 选项默认值 = 原 DFM 值（刷新 30 分钟、延迟收获 30、牧草阈值 100、蜂巢 2 级、偷取延时 100ms…）。
- 文案/状态机 = 原软件字符串（开始工作/休息中……/监控中……/罢工(可能金币或点券不足)/距离自动关机还剩 %d 秒…）。
- 端点/表/文件 = 原软件（cgi_farm_*、Lands/Animals、农场日志/牧场日志）。
