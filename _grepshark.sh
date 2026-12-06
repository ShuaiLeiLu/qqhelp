cd /opt/shark/shark-data/xml
for k in 神兽 灵宝 言灵 守卫 供奉 家族 科技 梦境 精灵 表演 潜艇 矿山 时光 魔法池; do
  echo "== $k =="
  grep -l "$k" *.xml *.json 2>/dev/null | head -6
done