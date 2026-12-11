// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// 004dc480 unsigned short * __cdecl std::_Allocate<unsigned short>(unsigned int,unsigned short *) as its own unit (template mode, extract_fn.py; includes from Fn_004dc480.cpp), no afx prelude.
#include <vector>
#include <string>
#include <memory>
#include <map>
#include <set>
#include <algorithm>
#include <boost/shared_ptr.hpp>
#include <boost/any.hpp>

template unsigned short * std::_Allocate<unsigned short>(unsigned int,unsigned short *);
