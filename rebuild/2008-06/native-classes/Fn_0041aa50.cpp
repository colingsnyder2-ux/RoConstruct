// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS /I{headers}/../../../tools/rbxgs/Client/Network/raknet30/Source /I{headers}/variants/boost-noinline-shared-destructor
// 0041aa50 void __cdecl std::_Uninit_fill_n<class boost::any *,unsigned int,class boost::any,class std::allocator<class boost::any> >(class boost::any *,unsigned int,class boost::any const &,class std::allocator<class boost::any> &,struct std::_Nonscalar_ptr_iterator_tag,struct std::_Range_checked_iterator_tag) as its own unit (template mode, extract_fn.py; includes from NetworkClientServer2008Client.cpp), no afx prelude.
#include <vector>
#include <string>
#include <memory>
#include <map>
#include <set>
#include <algorithm>
#include <boost/shared_ptr.hpp>
#include <boost/any.hpp>

template void std::_Uninit_fill_n<boost::any *,unsigned int,boost::any,std::allocator<boost::any> >(boost::any *,unsigned int,boost::any const &,std::allocator<boost::any> &,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag);
