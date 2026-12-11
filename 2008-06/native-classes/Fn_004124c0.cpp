// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS /I{headers}/../../../tools/rbxgs/Client/Network/raknet30/Source
// 004124c0 public: void __thiscall std::vector<class boost::shared_ptr<class RBX::Instance>,class std::allocator<class boost::shared_ptr<class RBX::Instance> > >::resize(unsigned int,class boost::shared_ptr<class RBX::Instance>) hand-written (R3: without boost-noinline-shared-destructor the by-value shared_ptr param dtor inlines like the original).
#include <vector>
#include <string>
#include <memory>
#include <map>
#include <set>
#include <algorithm>
#include <boost/shared_ptr.hpp>
#include <boost/any.hpp>
#include "v8tree/Instance.h"

template void std::vector<boost::shared_ptr<RBX::Instance>,std::allocator<boost::shared_ptr<RBX::Instance> > >::resize(unsigned int,boost::shared_ptr<RBX::Instance>);
