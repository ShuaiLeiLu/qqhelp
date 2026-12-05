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
Dockerfile  多阶段（前端构建 → 后端 tsc → node:24-alpine 运行），VOLUME /data
docker-compose.yml  8080 + ./data 卷 + restart
```

## 开发运行

```bash
cd backend  && npm install && npm run dev     # :8080
cd frontend && npm install && npm run dev     # :5173（/api 代理到 8080）
```

## Docker 部署（服务端挂机）

```bash
cd web
docker compose up -d --build
# 浏览器打开 http://<server>:8080
```

数据卷 `./data`：qqhelper.db + logs/（农场日志/牧场日志/系统日志）。容器常驻 = 挂机；重启自动恢复账号会话与工作状态（`autoWorkAfterLogin`）。

## 对照原软件的约定

- 选项默认值 = 原 DFM 值（刷新 30 分钟、延迟收获 30、牧草阈值 100、蜂巢 2 级、偷取延时 100ms…）。
- 文案/状态机 = 原软件字符串（开始工作/休息中……/监控中……/罢工(可能金币或点券不足)/距离自动关机还剩 %d 秒…）。
- 端点/表/文件 = 原软件（cgi_farm_*、Lands/Animals、农场日志/牧场日志）。