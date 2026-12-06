"""usyms.py LINKLOG [--old]: unique unresolved symbols. Default = full symbol (quoted C++ names keep their decorated form);
--old = legacy gate.sh metric (first whitespace token, collapses every quoted name to '"public:' etc)."""
import re, sys
t = open(sys.argv[1], errors='replace').read()
if '--old' in sys.argv: s = set(re.findall(r'unresolved external symbol (\S+)', t))
else: s = {m.group(1) or m.group(2) for m in re.finditer(r'unresolved external symbol (?:"[^"]*" \((\S+?)\)|(\S+))', t)}
print(len(s))
