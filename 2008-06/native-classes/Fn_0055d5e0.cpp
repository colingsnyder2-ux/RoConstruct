// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS /I{headers}/content-cache-inline
// 0055d5e0 public: __thiscall boost::detail::shared_count::shared_count<class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > >(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > *) as its own unit (template mode, extract_fn.py; includes from ContentProviderLoadContent.cpp), no afx prelude.
#include "util/NativeContentProvider.h"
#include "util/ImageContent.h"
#include "util/Http.h"
#include <algorithm>

template boost::detail::shared_count::shared_count<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >(std::basic_string<char,std::char_traits<char>,std::allocator<char> > *);
