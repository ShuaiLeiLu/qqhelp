import re, os, sys
from collections import Counter

def gbk_runs(d, minlen=4):
    """runs of ASCII-printable or GBK double-byte chars"""
    out = []
    i = 0
    n = len(d)
    while i < n:
        b = d[i]
        start = i
        ok = False
        while i < n:
            b = d[i]
            if 0x20 <= b <= 0x7E:
                i += 1
                ok = True
            elif 0x81 <= b <= 0xFE and i + 1 < n and (0x40 <= d[i+1] <= 0x7E or 0x80 <= d[i+1] <= 0xFE):
                i += 2
                ok = True
            elif b == 0x0D or b == 0x0A:
                i += 1
            else:
                break
        if ok and i - start >= minlen:
            s = d[start:i]
            try:
                t = s.decode('gbk')
            except Exception:
                t = s.decode('latin1', 'replace')
            if any(c.isalpha() or 0x4E00 <= ord(c) <= 0x9FFF for c in t):
                out.append((start, t))
        else:
            i += 1
    return out

def utf16_runs(d, minlen=3):
    out = []
    i = 0
    n = len(d)
    while i < n - 1:
        lo, hi = d[i], d[i+1]
        start = i
        ok = False
        while i < n - 1:
            lo, hi = d[i], d[i+1]
            if hi == 0x00 and 0x20 <= lo <= 0x7E:
                i += 2; ok = True
            elif 0x4E <= hi <= 0x9F:
                i += 2; ok = True
            elif hi == 0x00 and lo in (0x0D, 0x0A):
                i += 2
            else:
                break
        if ok and i - start >= minlen * 2:
            try:
                t = d[start:i].decode('utf-16-le')
            except Exception:
                t = ''
            if t and any(0x4E00 <= ord(c) <= 0x9FFF or c.isalpha() for c in t):
                out.append((start, t))
        else:
            i += 2 if i == start else 1
    return out

U = r'C:\workspace\qqhelper\_unpacked'
for name, base in (('code', 0x401000), ('data', 0x775000)):
    d = open(os.path.join(U, name + '.bin'), 'rb').read()
    print('===== %s (%d bytes) =====' % (name, len(d)))
    g = gbk_runs(d, 4)
    u = utf16_runs(d, 3)
    print('gbk runs:', len(g), ' utf16 runs:', len(u))
    # save all
    with open(r'C:\workspace\qqhelper\_strs_%s.txt' % name, 'w', encoding='utf-8') as f:
        f.write('### GBK/ANSI strings (%d)\n' % len(g))
        for off, t in g:
            f.write('%08X\t%s\n' % (base + off, t.replace('\n', '\\n').replace('\t', ' ')))
        f.write('\n### UTF16 strings (%d)\n' % len(u))
        for off, t in u:
            f.write('%08X\t%s\n' % (base + off, t.replace('\n', '\\n').replace('\t', ' ')))
    # print CJK-heavy samples
    cjk = [t for _, t in g if sum(1 for c in t if 0x4E00 <= ord(c) <= 0x9FFF) >= 2]
    print('gbk with >=2 CJK:', len(cjk))
    for t in cjk[:40]:
        print('  G:', t[:70])
    cjk2 = [t for _, t in u if sum(1 for c in t if 0x4E00 <= ord(c) <= 0x9FFF) >= 2]
    print('utf16 with >=2 CJK:', len(cjk2))
    for t in cjk2[:40]:
        print('  U:', t[:70])