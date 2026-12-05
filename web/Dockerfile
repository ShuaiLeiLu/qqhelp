# ---- 前端构建 ----
FROM node:24-alpine AS fe
WORKDIR /f
COPY frontend/package.json ./
RUN npm install --no-audit --no-fund
COPY frontend/ ./
RUN npm run build

# ---- 后端构建 ----
FROM node:24-alpine AS be
WORKDIR /app
COPY backend/package.json ./
RUN npm install --no-audit --no-fund
COPY backend/ ./
RUN npx tsc -p tsconfig.json

# ---- 运行时 ----
FROM node:24-alpine
WORKDIR /app
COPY --from=be /app/dist ./dist
COPY --from=be /app/node_modules ./node_modules
COPY --from=be /app/package.json ./
COPY --from=fe /f/dist /frontend/dist
ENV QQHELPER_DATA=/data \
    QQHELPER_FRONT=/frontend/dist \
    PORT=8080 \
    NO_PROXY=*
VOLUME /data
EXPOSE 8080
CMD ["node", "dist/server.js"]