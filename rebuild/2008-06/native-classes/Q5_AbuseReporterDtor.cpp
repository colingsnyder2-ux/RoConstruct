// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/_scratch_q5 /I{headers}/../../../tools/rbxgs/Client/Network/raknet30/Source
// 2008-06 native RBX::Network::AbuseReporter::~AbuseReporter() 004971c0 (135 B): ~scoped_ptr<worker_thread> (+8)
// then ~shared_ptr<data> (+0). Scratch Players.h declares the destructor.
#include "Network/Players.h"
namespace RBX { namespace Network {
	AbuseReporter::~AbuseReporter() {}
} }
