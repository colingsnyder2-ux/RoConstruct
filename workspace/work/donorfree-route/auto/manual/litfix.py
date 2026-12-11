"""Pre-compile fix: hardcoded exe addresses 0x4xxxxx-0x9xxxxx in a draft -> extern "C" char g_<8hex>[] references.
python litfix.py OUTDIR FILE...  (copies; originals untouched). Skips lines that are comments."""
import re,sys
from pathlib import Path
out=Path(sys.argv[1]); out.mkdir(exist_ok=True)
for f in sys.argv[2:]:
    s=Path(f).read_text(encoding='utf8',errors='replace'); decl=set()
    def rep(m):
        v=int(m.group(2),16)
        if not 0x401000<=v<0xa00000: return m.group(0)
        n='g_%08x'%v; decl.add(n)
        return (m.group(1) or '(unsigned)')+n
    lines=[l if l.lstrip().startswith('//') else re.sub(r'(reinterpret_cast<[^>]*>\()?\b0x([0-9a-fA-F]{6,8})\b',rep,l) for l in s.split(chr(10))]
    a,_,b=s.partition('\n')
    body='\n'.join(lines).partition('\n')[2]
    d=''.join('extern "C" char %s[];\n'%n for n in sorted(decl))
    (out/Path(f).name).write_text(a+'\n'+d+body,encoding='utf8',newline='\n')
