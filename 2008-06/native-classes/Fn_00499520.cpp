// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// 00499520 public: __thiscall std::list<struct RBX::Network::AbuseReport::Message,class std::allocator<struct RBX::Network::AbuseReport::Message> >::list<struct RBX::Network::AbuseReport::Message,class std::allocator<struct RBX::Network::AbuseReport::Message> >(class std::list<struct RBX::Network::AbuseReport::Message,class std::allocator<struct RBX::Network::AbuseReport::Message> > const &) as its own unit (template mode, extract_fn.py; includes from AppUnit48C_2008Services.cpp), no afx prelude.
#include <vector>
#include <string>
#include <memory>
#include <map>
#include <set>
#include <algorithm>
#include <boost/shared_ptr.hpp>
#include <boost/any.hpp>
#include "Network/Players.h"

template std::list<RBX::Network::AbuseReport::Message,std::allocator<RBX::Network::AbuseReport::Message> >::list<RBX::Network::AbuseReport::Message,std::allocator<RBX::Network::AbuseReport::Message> >(std::list<RBX::Network::AbuseReport::Message,std::allocator<RBX::Network::AbuseReport::Message> > const &);
