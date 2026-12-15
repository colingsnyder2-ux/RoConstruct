// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS /I{headers}/../../../tools/rbxgs/Client/Network/raknet30/Source /I{headers}/boost-noinline-shared-destructor
// 0041af90 public: void __thiscall std::vector<class boost::any,class std::allocator<class boost::any> >::_Construct_n(unsigned int,class boost::any const &) as its own unit (template mode, extract_fn.py; includes from NetworkClientServer2008Client.cpp), no afx prelude.
#include <vector>
#include <string>
#include <memory>
#include <map>
#include <set>
#include <algorithm>
#include <boost/shared_ptr.hpp>
#include <boost/any.hpp>

template void std::vector<boost::any,std::allocator<boost::any> >::_Construct_n(unsigned int,boost::any const &);
