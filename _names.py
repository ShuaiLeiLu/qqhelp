import re, json
t = open(r'C:\workspace\qqhelper\xml\NCdata_zh_CN.xml', 'rb').read().decode('utf-8', 'replace')
pat = re.compile(r'"id":\s*(\d+),(?:(?!"id":).){0,900}?"name":\s*"([^"]+)"', re.S)
pairs = pat.findall(t)
print('id-name pairs:', len(pairs))
seen = {}
for i, n in pairs:
    seen.setdefault(int(i), n)
print('unique ids:', len(seen))
print(sorted(seen.items())[:15])
m2 = re.search(r'"id":\s*2578,(?:(?!"id":).){0,900}?"nextText":\s*"([^"]+)"', t, re.S)
print('nextText 2578:', m2.group(1) if m2 else None)
m3 = re.search(r'"id":\s*1,(?:(?!"id":).){0,900}?"cropGrow":\s*"([^"]+)"', t, re.S)
print('cropGrow 1:', m3.group(1) if m3 else None)
# save map as TS module (no json-import ceremony needed at runtime)
with open(r'C:\workspace\qqhelper\web\backend\src\cropNames.ts', 'w', encoding='utf-8') as f:
    f.write('/** 作物中文名映射 —— 提取自原软件运行时下载的 xml/NCdata_zh_CN.xml 内嵌 JSON（id→name） */\n')
    f.write('export const CROP_NAMES: Record<string, string> = ')
    f.write(json.dumps({str(k): v for k, v in sorted(seen.items())}, ensure_ascii=False))
    f.write(';\n')
print('saved cropNames.ts:', len(seen))