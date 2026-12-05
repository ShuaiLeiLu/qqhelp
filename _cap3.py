import re
d = open(r'C:\workspace\qqhelper\_unpacked\rsrc.bin', 'rb').read()

def loose(block, maxlen=40):
    out = []
    k = 0
    while k < len(block):
        b = block[k]
        if b in (0x12, 0x14) and k + 5 <= len(block):
            n = int.from_bytes(block[k + 1:k + 5], 'little')
            if 0 < n < maxlen:
                try:
                    t = block[k + 5:k + 5 + n * 2].decode('utf-16-le') if b == 0x12 else block[k + 5:k + 5 + n].decode('utf-8')
                    if t.strip():
                        out.append(t)
                except Exception:
                    pass
                k += 5 + n * 2 if b == 0x12 else 5 + n
                continue
        if 1 <= b <= maxlen and k + 1 + b <= len(block):
            t = block[k + 1:k + 1 + b]
            try:
                s = t.decode('utf-8')
                if re.fullmatch(r'[一-鿿A-Za-z0-9 /%:：（）\(\)、，。+×=-]+', s):
                    out.append(s)
            except Exception:
                pass
            k += 1 + b
            continue
        k += 1
    return out

# 1) HotKey default (THotKeyForm HotKey property)
seg = d[0x8B987C - 0x7C7000: 0x8B9B00 - 0x7C7000]
i = seg.find(b'HotKeyEdt')
print('=== HotKeyEdt region ===')
print(' | '.join(loose(seg[i:i + 300])[:24]))

# 2) skin files: search whole rsrc for .skin / SkinDirectory strings
for pat in [rb'\.skin', rb'SkinDirectory', rb'SkinInfo']:
    idxs = [m.start() for m in re.finditer(pat, d)][:4]
    print(pat, [hex(x) for x in idxs])
    for x in idxs[:2]:
        print('   ctx:', loose(d[x - 60:x + 160])[:12])

# 3) TChat ChatBox columns
seg2 = d[0x8B8ED0 - 0x7C7000: 0x8B9530 - 0x7C7000]
i = seg2.find(b'ChatBox')
j = seg2.find(b'Columns', i)
print('=== ChatBox columns ===')
print(' | '.join(loose(seg2[j:j + 700])[:40]))

# 4) MyBags ToolsViews columns
seg3 = d[0x93EFEC - 0x7C7000: 0x940534 - 0x7C7000]
i = seg3.find(b'ToolsViews')
j = seg3.find(b'Columns', i)
print('=== ToolsViews columns ===')
print(' | '.join(loose(seg3[j:j + 700])[:40]) if j >= 0 else 'no Columns')

# 5) FishPage / HivePage content (TMain region)
seg4 = d[0xF3ED4:0x16EEE8]
i = seg4.find(b'FishPage')
print('=== FishPage region ===')
print(' | '.join(loose(seg4[i:i + 900])[:50]))
i = seg4.find(b'HivePage')
print('=== HivePage region ===')
print(' | '.join(loose(seg4[i:i + 700])[:40]) if i >= 0 else 'no HivePage')