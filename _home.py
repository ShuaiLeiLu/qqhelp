import urllib.request, re
op = urllib.request.build_opener(urllib.request.ProxyHandler({}))
r = op.open('http://www.qqhelper.net/', timeout=15)
t = r.read().decode('gb2312', 'replace')
print('len', len(t))
for m in re.finditer(r'\d+\.\d+\.\d+', t):
    s = m.group()
    print('VER?', s, '|', t[max(0, m.start() - 90):m.start() + 30].replace('\n', ' ')[-120:])
print('---links---')
for m in list(re.finditer(r'href="([^"]+)"', t))[:30]:
    print(m.group(1)[:90])