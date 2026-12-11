// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
// 2008-06 native RBX::Network::PhysicsSender::PartItem::PartItem(shared_ptr<PartInstance>) 004ca500 (thiscall `ret 8`; the only caller
// addPhysicsInstance 004cd170): part (add-ref), lastFrame = CoordinateFrame() 004782d0, accumulated = the sender unit's mutable .data
// float 0093cc40 (physicsResetValue = 2.0f, file-local in Exact_PhysicsSenderRecovery_004cce00.cpp: own copy here), lastSendStep = -1;
// priority and error are not written; the by-value argument is released at the end.
#include "Network/PhysicsSenders2008.h"
#include "v8datamodel/PartInstance.h"

namespace
{
	float physicsResetValue = 2.0f;   // 0093cc40 (INFERRED copy; the exe shares one mutable float with resetPhysicsItem)
}

namespace RBX
{
	namespace Network
	{
		PhysicsSender::PartItem::PartItem(boost::shared_ptr<PartInstance> part)
			: part(part),
			  lastFrame(),
			  accumulated(physicsResetValue),
			  lastSendStep(-1)
		{
		}
	}
}
