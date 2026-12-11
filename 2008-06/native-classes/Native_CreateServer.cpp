// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/../../../tools/rbxgs/Client/Network/raknet30/Source
// Creatable<Instance>::create<Network::Server>: the unplaced analog (007f18c0) allocates a toy 0x114-byte Server (Instance alone writes to +0x128 -> heap overflow);
// native Server2008.h layout allocates 0x184 (Creatable::create<Server> 0049a450 allocates 0x184).
#include "Network/Server2008.h"
template boost::shared_ptr<RBX::Network::Server> RBX::Creatable<RBX::Instance>::create<RBX::Network::Server>();
