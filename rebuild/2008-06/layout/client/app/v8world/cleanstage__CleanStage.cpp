// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /I{headers} /I{headers}/../../../tools/rbxgs/Client/App/include
#include "v8world/CleanStage2008.h"
#include "v8world/Primitive2008.h"
#include "v8world/JointStage2008.h"
#include "AppUnit658/Edge.h"
#include "util/Name.h"

namespace RBX
{
void CleanStage::sub_0064a3e0(Primitive* p)
{
	p->putInStage(this);
	reinterpret_cast<JointStage*>(getDownstream())->onPrimitiveAdded(p);
}

void CleanStage::onEdgeAdded(Edge* edge)
{
	edge->putInStage(this);
	if (edge->getPrimitive(0) && edge->getPrimitive(1) && edge->getPrimitive(0) != edge->getPrimitive(1))
		static_cast<CleanStage*>(getDownstream())->onEdgeAdded(edge);
}

}
