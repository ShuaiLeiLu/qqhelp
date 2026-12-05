import urllib.request, re, sys
sys.path.insert(0, r'C:\workspace\qqhelper')
op = urllib.request.build_opener(urllib.request.ProxyHandler({}))

# 1) captcha endpoint probe
for u in ['https://ssl.ptlogin2.qq.com/getcaptcha?u=0&appid=549000912',
          'https://ssl.ptlogin2.qq.com/captcha?u=0&appid=549000912&v=1']:
    try:
        r = op.open(u, timeout=12)
        print('CAP', u.split('.com')[1][:40], r.status, r.headers.get('content-type'), len(r.read()))
    except Exception as e:
        print('CAP', u.split('.com')[1][:40], 'FAIL', repr(e)[:50])

# 2) FarmMenu + statusbar panels from TMain DFM region
d = open(r'C:\workspace\qqhelper\_unpacked\rsrc.bin', 'rb').read()
seg = d[0xF3ED4:0x16EEE8]

def loose(block):
    out = []
    k = 0
    while k < len(block):
        b = block[k]
        if b in (0x12, 0x14) and k + 5 <= len(block):
            n = int.from_bytes(block[k + 1:k + 5], 'little')
            if 0 < n < 40:
                try:
                    t = block[k + 5:k + 5 + n * 2].decode('utf-16-le') if b == 0x12 else block[k + 5:k + 5 + n].decode('utf-8')
                    if t.strip():
                        out.append(t)
                except Exception:
                    pass
                k += 5 + n * 2 if b == 0x12 else 5 + n
                continue
        if 1 <= b <= 40 and k + 1 + b <= len(block):
            t = block[k + 1:k + 1 + b]
            try:
                s = t.decode('utf-8')
                if re.fullmatch(r'[一-鿿A-Za-z0-9 /%:：（）\(\)、，。-]+', s):
                    out.append(s)
            except Exception:
                pass
            k += 1 + b
            continue
        k += 1
    return out

i = seg.find(b'FarmMenu')
print('\n=== FarmMenu region ===')
print(' | '.join(loose(seg[i:i + 900])[:40]))

j = seg.find(b'NCBStatusBar')
print('\n=== NCBStatusBar region ===')
print(' | '.join(loose(seg[j:j + 2600])[:80]))