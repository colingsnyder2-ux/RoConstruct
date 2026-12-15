// AllocateFix2008: server-exact std::_Allocate<int> (2008-06 00546070, 77B, 100% masked).
// Minimal explicit instantiation. Exact under /Ot /Ob2 /Oy- /GF /GS- /EHsc /MD with the
// alloc-exc-shadow <exception> (bad_alloc ctors declared-only -> out-of-line throw path).
// native-flags: /Ot /Ob2 /Oy- /GF /GS- /EHsc /MD /I{headers}/alloc-exc-shadow
#include <xmemory>

template int* std::_Allocate<int>(unsigned int, int*);
