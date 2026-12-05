import re
d = open(r'C:\workspace\qqhelper\_unpacked\rsrc.bin', 'rb').read()
seg = d[0xF3ED4:0x16EEE8]

def utf16_after(block, start, limit=400):
    """first 0x12-wrapped utf16 string after start"""
    k = start
    end = min(len(block), start + limit)
    while k < end:
        if block[k] == 0x12 and k + 5 <= end:
            n = int.from_bytes(block[k + 1:k + 5], 'little')
            if 0 < n < 40:
                return block[k + 5:k + 5 + n * 2].decode('utf-16-le', 'replace')
        k += 1
    return None

# NC20Page caption: find all NC20Page occurrences
for m in re.finditer(rb'NC20Page', seg):
    i = m.start()
    ctx = seg[i - 200:i + 400]
    j = ctx.find(b'Caption')
    print('NC20Page@%X caption-cand:' % i, utf16_after(ctx, j) if j >= 0 else None,
          '| ctx:', utf16_after(ctx, 0) or '')

# hotkey default: THotKeyForm region
seg2 = d[0x8B987C - 0x7C7000: 0x8B9B00 - 0x7C7000]
i = seg2.find(b'HotKey')
print('HotKey prop region:', seg2[i:i + 60].hex(' '))
# property value after 'HotKey' name: likely a word/marker; dump raw
print('raw after HotKey name:', seg2[i + 6:i + 40].hex(' '))

# skin directory value
i = d.find(b'SkinDirectory')
print('SkinDirectory raw:', d[i:i + 80].hex(' '))