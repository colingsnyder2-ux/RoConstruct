"""names.py TAG: RTTI class names and string literals the shipped client has and the gate build TAG lacks (-), or the other way round (+)."""
import re, sys; sys.path[:0] = ['work/native-client/layout']
import exact; from addrmap import load, R
S, O = bytes(exact.EXE[0]), bytes(load(R / 'out/one-build/srcgate' / sys.argv[1] / 'srcgate.exe')[0])
for pat, tail in ((rb'\.\?A[VUW][^\0]{2,600}(?=\0)', 0), (rb'[\x20-\x7e\t\r\n]{6,}(?=\0)', 1)):
    for sign, a, b in (('-', S, O), ('+', O, S)):
        for x in sorted(set(re.findall(pat, a))):
            # code bytes in front of a literal can look like text, so a literal only counts as missing without its first characters too
            if (x + b'\0' not in b) and not (tail and x[3:] + b'\0' in b) and (not tail or re.search(rb'[A-Za-z]{4}', x)): print(sign, x.decode('latin-1')[:200].replace('\n', '\\n').replace('\r', ''))
