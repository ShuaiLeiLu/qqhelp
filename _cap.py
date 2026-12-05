import urllib.request, re
op = urllib.request.build_opener(urllib.request.ProxyHandler({}))
t = op.open('https://ssl.ptlogin2.qq.com/ptcaptcha?u=0&appid=549000912&lang=2052', timeout=15).read().decode('utf-8', 'replace')
print('len', len(t))
for m in re.finditer(r'(?:src|href)="([^"]*(?:captcha|verify|vcode|getcaptcha)[^"]*)"', t, re.I):
    print('URL:', m.group(1)[:140])
for m in list(re.finditer(r'<img[^>]{0,220}', t, re.I))[:10]:
    print('IMG:', m.group(0)[:160])
for m in list(re.finditer(r'verifycode|captcha|vcode', t, re.I))[:6]:
    s = max(0, m.start() - 80)
    print('CTX:', t[s:m.start() + 120].replace('\n', ' ')[:200])