# ---- 前端开发（Vite HMR 热重载）----
FROM node:24-alpine AS dev-frontend
WORKDIR /app
COPY frontend/package.json frontend/package-lock.json ./
RUN npm ci --no-audit --no-fund
COPY frontend/ ./
ENV PORT=8080 \
    CHOKIDAR_USEPOLLING=true \
    CHOKIDAR_INTERVAL=300
EXPOSE 8080
CMD ["npm", "run", "dev"]

# ---- 后端开发（tsx watch 热重启）----
FROM node:24-alpine AS dev-backend
WORKDIR /app
COPY backend/package.json backend/package-lock.json ./
RUN npm ci --no-audit --no-fund
COPY backend/ ./
ENV QQHELPER_DATA=/data \
    QQHELPER_XML=/xml \
    PORT=8080 \
    NO_PROXY=* \
    CHOKIDAR_USEPOLLING=true \
    CHOKIDAR_INTERVAL=300
VOLUME /data
EXPOSE 8080
CMD ["npx", "tsx", "watch", "--clear-screen=false", "src/server.ts"]

# ---- 前端构建（生产）----
FROM dev-frontend AS fe
RUN npm run build

# ---- 后端构建（生产）----
FROM dev-backend AS be
RUN npx tsc -p tsconfig.json

# ---- 运行时（生产）----
FROM node:24-alpine AS prod
WORKDIR /app
COPY --from=be /app/dist ./dist
COPY --from=be /app/node_modules ./node_modules
COPY --from=be /app/package.json ./
COPY --from=fe /app/dist /frontend/dist
ENV QQHELPER_DATA=/data \
    QQHELPER_XML=/xml \
    QQHELPER_FRONT=/frontend/dist \
    PORT=8080 \
    NO_PROXY=*
VOLUME /data
EXPOSE 8080
HEALTHCHECK --interval=5s --timeout=3s --retries=6 --start-period=5s \
    CMD ["node", "-e", "fetch('http://127.0.0.1:8080/api/health').then(async r => { if (!r.ok || !(await r.json()).ok) process.exit(1) }).catch(() => process.exit(1))"]
CMD ["node", "dist/server.js"]

# ---- CI 发布镜像（构建时传入 gamedata=./xml）----
FROM prod AS release
COPY --from=gamedata /NCdata_zh_CN.xml /animal.xml /crop.xml /other.xml \
    /mcini_qzone.xml /mc_bingxuediaoyu_v732.xml /UCConfig.json /shark_activity_details_v732.json \
    /NCload_main.xml /config_addon_m.xml /config_cooperative.xml /xml/

# 保留不传额外构建上下文时的默认生产镜像
FROM prod
