// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS /I{headers}/content-cache-inline
// 0055c000 public: bool __thiscall std::less<class RBX::ContentId>::operator()(class RBX::ContentId const &,class RBX::ContentId const &)const  as its own unit (template mode, extract_fn.py; includes from ContentProviderLoadContent.cpp), no afx prelude.
#include <vector>
#include <string>
#include <memory>
#include <map>
#include <set>
#include <algorithm>
#include <boost/shared_ptr.hpp>
#include <boost/any.hpp>
#include "util/ContentId.h"

template bool std::less<RBX::ContentId>::operator()(RBX::ContentId const &,RBX::ContentId const &)const;
