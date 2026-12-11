// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS /I{headers}/../../../tools/rbxgs/Client/Network/raknet30/Source
// 004ac040 public: __thiscall boost::detail::shared_count::shared_count<class RBX::Network::Marker>(class RBX::Network::Marker *) as its own unit (template mode, extract_fn.py; includes from ReplicatorSendMarker.cpp), no afx prelude.
#include "Network/Replicator2008.h"
#include "Network/ReplicatorMarker.h"
#include "Network/NetworkSettings.h"
#include "util/standardout.h"
#include "RakPeerInterface.h"
#include "AppUnit49C_2008/Streaming2008.h"
#include "BitStream.h"
#include "reflection/reflection.h"

template boost::detail::shared_count::shared_count<RBX::Network::Marker>(RBX::Network::Marker *);
