// from server: 100% by lenkuti
// roc-lang: cpp
// roc-cl: 21022
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
struct E { double words[12]; };
#include <set>
bool operator<(const E&, const E&);
template class std::set<E>;

