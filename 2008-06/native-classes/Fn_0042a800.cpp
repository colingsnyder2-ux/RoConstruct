// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS /I{headers}/../../../tools/rbxgs/Client/Network/raknet30/Source
// 0042a800 public: __thiscall boost::detail::shared_count::shared_count<int>(int *) as its own unit (template mode, extract_fn.py; includes from NetworkClientServer2008Server.cpp), no afx prelude.
#include "Network/Server2008.h"
#include "Network/ClientProxy2008.h"
#include "Network/Players.h"
#include "Network/API.h"
#include "script/Script.h"
#include "util/standardout.h"
#include "MessageIdentifiers.h"
#include <boost/bind.hpp>

template boost::detail::shared_count::shared_count<int>(int *);
