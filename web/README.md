# QQ农牧助手 · 网页版（服务端挂机）

原软件：`../QQHelper_1547.exe`（Delphi VCL 桌面版，QQ农场+牧场三合一挂机助手）。
逆向分析与开发文档：`../docs/QQ农牧助手_逆向分析与网页开发文档.md`。
本目录 = 网页端重实现（**只做网页端，不做桌面端**；逻辑照抄原软件，不增自己的逻辑）。

## 架构

```
backend/   Node 24 + TypeScript + express + node:sqlite
  src/config.ts      选项模型（默认值照抄 NC/MCOptionForm 的 DFM 值）
  src/db.ts          SQLite：accounts/settings/lands/animals/logs（lands/animals 表列照抄 Data.mdb）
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
cd backend  && npm install && npm run dev     # :8080
cd frontend && npm install && npm run dev     # :5173（/api 代理到 8080）
```

## Docker 生产部署（服务端挂机）

```bash
cd web
docker compose -f docker-compose.prod.yml up -d --build
# 浏览器打开 http://<server>:8080
```

数据卷 `./data`：qqhelper.db + logs/（农场日志/牧场日志/系统日志）。容器常驻 = 挂机；重启自动恢复账号会话与工作状态（`autoWorkAfterLogin`）。

## GitHub Actions 生产发布

推送 `main` 或手动触发「发布 QQ Helper」会构建带游戏 XML 的镜像，在独立容器中运行冒烟测试，再通过 SSH 发送镜像。服务器上的数据保存在 `/opt/qqhelp/data`。反代应使用 `127.0.0.1:18080`，并要求用户认证，因为应用 API 可以读取和操作已导入的账号。

首次部署时，将 `deploy/compose.yml` 和 `deploy/receive-release.sh` 安装到服务器的 `/opt/qqhelp/deploy/`，将脚本设为可执行，并创建仅管理员可访问的 `/opt/qqhelp/data`。把专用部署公钥加入服务器 `/root/.ssh/authorized_keys`，在公钥行前加上 `restrict,command="/opt/qqhelp/deploy/receive-release.sh"`。将对应私钥保存到仓库的 Actions Secret `QQHELP_DEPLOY_SSH_KEY`，然后触发发布。服务器完成健康检查后才会记录新版本，检查失败会恢复上一版。

## 对照原软件的约定

- 选项默认值 = 原 DFM 值（刷新 30 分钟、延迟收获 30、牧草阈值 100、蜂巢 2 级、偷取延时 100ms…）。
- 文案/状态机 = 原软件字符串（开始工作/休息中……/监控中……/罢工(可能金币或点券不足)/距离自动关机还剩 %d 秒…）。
- 端点/表/文件 = 原软件（cgi_farm_*、Lands/Animals、农场日志/牧场日志）。
