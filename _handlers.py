import re
txt = open(r'C:\workspace\qqhelper\_dfmtree.txt', encoding='utf-8').read()
handlers = sorted(set(re.findall(r'On[A-Z]\w+\s+= sym"(\w+)"', txt)))
print('event handlers (%d):' % len(handlers))
for h in handlers:
    print(' ', h)
# also: all component instance names grouped by class
objs = re.findall(r'^(\s*)(\w+) \((\w+)\)$', txt, re.M)
from collections import defaultdict
byclass = defaultdict(list)
for ind, cls, inst in objs:
    byclass[cls].append(inst)
print()
print('component classes (%d):' % len(byclass))
for cls in sorted(byclass):
    print('  %-22s x%d  %s' % (cls, len(byclass[cls]), ', '.join(byclass[cls][:14])))