"""propw.py PREFIX KIND LINE... : write a proposal file PREFIX-KIND.txt (swaps/objs/inserts/remove/droplines/aliases) verbatim.
Avoids shell escapes eating backslash paths (printf turned \006 into a control char, 12-06)."""
import sys
p, k, *lines = sys.argv[1:]
open('%s-%s.txt' % (p, k), 'w').write(''.join(l + '\n' for l in lines)); print('%s-%s.txt' % (p, k), len(lines))
