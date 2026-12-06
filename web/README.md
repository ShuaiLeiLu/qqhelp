# 运行 QQ Helper

前端使用 React 和 Vite，后端使用 Node.js 24、TypeScript、Express 和 SQLite。游戏数据从同级 `xml/` 目录加载。

## 本地开发

在 `web/` 目录运行以下命令，再打开 [http://localhost:8080](http://localhost:8080)。

```bash
docker compose up -d --build
```

也可以在 `web/backend/` 和 `web/frontend/` 目录分别运行 `npm ci` 和 `npm run dev`。后端使用 8080 端口，Vite 默认使用 5173 端口并转发 API。

## Docker 生产运行

在 `web/` 目录构建并启动单容器服务。

```bash
docker compose -f docker-compose.prod.yml up -d --build
```

`web/data/` 保存 SQLite 数据库、账号和日志。

## GitHub Actions 发布

推送 `main` 或手动触发「发布 QQ Helper」会构建带游戏数据的镜像，在隔离容器中运行冒烟测试，再通过 SSH 发送镜像。

首次部署时，将 `web/deploy/compose.yml` 和 `web/deploy/receive-release.sh` 安装到服务器的 `/opt/qqhelp/deploy/`，将脚本设为可执行，并创建仅管理员可访问的 `/opt/qqhelp/data`。把专用部署公钥加入 `/root/.ssh/authorized_keys`，并在公钥行前加上 `restrict,command="/opt/qqhelp/deploy/receive-release.sh"`。将对应私钥保存为仓库的 Actions Secret `QQHELP_DEPLOY_SSH_KEY`。

数据持久化在 `/opt/qqhelp/data`。反向代理指向 `127.0.0.1:18080`，并要求访问认证。部署脚本在容器通过健康检查后记录版本，检查失败时恢复上一版。
