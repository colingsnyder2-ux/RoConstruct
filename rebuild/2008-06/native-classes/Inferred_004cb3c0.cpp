// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /I{headers} /I{headers}/../../../tools/rbxgs/Client/App/include
// INFERRED: RBX::Network::RoundRobinPhysicsSender::sub_004cb3c0 (placeholder name for 004cb3c0 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "Network/PhysicsReplication.h"

RakNet::BitStream* RBX::Network::RoundRobinPhysicsSender::sub_004cb3c0(RakNet::BitStream* result, RoundRobinPhysicsSender* owner)
{
    volatile int state;
    state = 0;
    owner->sendPhysicsData(*result, reinterpret_cast<const Assembly*>(this));
    return result;
}
