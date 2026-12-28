"""vtof.py ADDR...: which shipped classes have this function in their virtual table (class and slot, from the type information)."""
import struct, sys
import exact
s = bytes(exact.EXE[0]); b = exact.EXE[1]; d = lambda a: struct.unpack_from('<I', s, a - b)[0] if 0 <= a - b < len(s) - 4 else 0
def cls(vt):
    c = d(vt - 4); t = d(c + 12) if 0x800000 < c < b + len(s) and d(c) == 0 else 0
    return s[t - b + 8:s.find(b'\0', t - b + 8)].decode('latin-1') if t > 0x800000 and s[t - b + 8:t - b + 10] == b'.?' else None
if __name__ == '__main__':
    for x in sys.argv[1:]:
        a = int(x, 16); k = -1; p = struct.pack('<I', a); hit = False
        while (k := s.find(p, k + 1)) >= 0:
            for i in range(60):
                n = cls(b + k - 4 * i)
                if n: print(x, 'slot', i, '%x' % (b + k - 4 * i), n[:300]); hit = True; break
        if not hit: print(x, 'in no virtual table')
