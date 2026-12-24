# Generates the N64Recomp symbol file for 007 TWINE (Europe) from spimdisasm's
# function list and n64sym's libultra names.
import csv, sys, re
work = '/home/user/work'
OVL_VRAM = 0x80118FB0
ovls = [(0xD8780,0xDFED0,0xDB838),(0xDFED0,0xE7C80,0xE76B8),(0xE7C80,0xEA6D0,0xEA370),(0xEA6D0,0xEB730,0xEB60C),
        (0xEB730,0xEDCA0,0xED8EC),(0xEDCA0,0xEEEE0,0xEEEA8),(0xEEEE0,0xEF6A0,0xEF690),(0xEF6A0,0xF04D0,0xF02E0),
        (0xF04D0,0xF0960,0xF0934),(0xF0960,0xF11C0,0xF117C),(0xF11C0,0xF15B0,0xF1528),(0xF15B0,0xF32D0,0xF3280),
        (0xF32D0,0xF7D10,0xF7C08),(0xF7D10,0xF8830,0xF868C),(0xF8830,0xF9770,0xF96D8),(0xF9770,0xF9D30,0xF9D14)]
names = {}
for line in open(f'{work}/syms_main.txt'):
    m = re.match(r'.*?([0-9A-F]{8}) (\S+)$', line.strip())
    if not m: continue
    a = int(m.group(1), 16); n = m.group(2)
    if a >= 0x8009FA00 and a < 0x800AC6B0 and '_text_' not in n:
        names[a] = n
renames = {}
for l in open('/home/user/twine/config/renames.txt') if len(sys.argv) < 2 else []:
    pass
def funcs(path):
    out = []
    for r in csv.DictReader(open(path)):
        out.append((int(r['address'], 16), int(r['length'], 16)))
    return out
out = []
main = funcs(f'{work}/main_funcs.csv')
SPLITS = [0x80000460, 0x800A80C0, 0x800A80D0, 0x800A7DA8]
# exceptasm.s pieces n64sym names only by label
names[0x800A7CEC] = 'send_mesg'
names[0x800A7DA8] = 'handle_CpU'
names[0x800A34D0] = 'viMgrMain'   # the VI manager's thread (osCreateViManager is the runtime's)
def split(fl, pts):
    r = []
    for a, sz in fl:
        cuts = [p for p in pts if a < p < a + sz]
        starts = [a] + cuts; ends = cuts + [a + sz]
        r += [(x, y - x) for x, y in zip(starts, ends)]
    return r
main = split(main, SPLITS)
DATA_NOT_FUNCS = {0x8009F4EC, 0x8009F5A8}
main = [(a, sz) for a, sz in main if a not in DATA_NOT_FUNCS]
out.append('[[section]]\nname = ".main"\nrom = 0x00001000\nvram = 0x80000400\nsize = 0x%X\n\nfunctions = [' % (0x800AC6B0 - 0x80000400))
used = set()
for a, sz in main:
    n = names.get(a, 'func_%08X' % a)
    if n in used: n = '%s_%08X' % (n, a)
    used.add(n)
    out.append('    { name = "%s", vram = 0x%08X, size = 0x%X },' % (n, a, sz))
out.append(']\n')
out.append('[[section]]\nname = ".datafunc"\nrom = 0x000D05D0\nvram = 0x800CF9D0\nsize = 0x1C\n\nfunctions = [\n    { name = "func_800CF9D0", vram = 0x800CF9D0, size = 0x1C },\n]\n')
missing = [hex(a)+' '+n for a, n in names.items() if a not in dict(main)]
for i, (s, e, t) in enumerate(ovls):
    out.append('[[section]]\nname = ".ovl%02d_%X"\nrom = 0x%08X\nvram = 0x%08X\nsize = 0x%X\n\nfunctions = [' % (i+1, s, s, OVL_VRAM, t - s))
    for a, sz in funcs(f'{work}/ovl/{s:X}.csv'):
        out.append('    { name = "ovl%02d_func_%08X", vram = 0x%08X, size = 0x%X },' % (i+1, a, a, sz))
    out.append(']\n')
open('/home/user/twine/config/twine.syms.toml', 'w').write('\n'.join(out))
print('named', len(names), 'not at a spimdisasm start:', missing)
