// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /I{headers} /I{headers}/../../../tools/rbxgs/Client/App/include
// INFERRED: RBX::Network::IdSerializer::sub_004a8b60 (placeholder name for 004a8b60 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "Network/IdSerializer.h"

struct Guid;
bool lookup(const Guid&, unsigned int*);

void RBX::Network::IdSerializer::sub_004a8b60(RakNet::BitStream& stream, unsigned int* out, RBX::Guid::Data& id)
{
    deserializeId(stream, id);
    lookup(*reinterpret_cast<const ::Guid*>(&id), out);
}
