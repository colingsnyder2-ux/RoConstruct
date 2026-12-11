// native-flags: /Od /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// 005463c0 protected: int * __thiscall std::vector<int,class std::allocator<int> >::_Ufill(int *,unsigned int,int const &) as its own unit (template mode, extract_fn.py; includes from Selection.cpp), no afx prelude.
// NOTE: bytes exact with /Od; pipeline call-check fails only on stale registry label of callee 00546ba0 (really unchecked_uninitialized_fill_n<int>, not <ConvexClipper Vertex>); needs rename, not parked
#include <vector>
#include <string>
#include <memory>
#include <map>
#include <set>
#include <algorithm>
#include <boost/shared_ptr.hpp>
#include <boost/any.hpp>

template int * std::vector<int,std::allocator<int> >::_Ufill(int *,unsigned int,int const &);
