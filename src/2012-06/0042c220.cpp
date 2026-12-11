// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD /D_SECURE_SCL=0
#include <set>
struct K { int a; unsigned b; bool operator<(const K& o) const { return b < o.b; } };
typedef std::set<K> S;
std::pair<S::iterator, S::iterator> f(S& s, const K& k) { return s.equal_range(k); }