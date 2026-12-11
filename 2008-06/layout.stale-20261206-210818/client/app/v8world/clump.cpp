// INFERRED: RBX::Clump::sub_005e6240 (placeholder name for 005e6240 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#define NATIVE_CLUMP_DECL
#include "v8world/AssemblyLayout.h"

void RBX::Clump::sub_005e6240(Assembly* value)
{
	assembly = value;
	for (unsigned int i = 0; i < children.size(); ++i)
	{
		children[i]->sub_005e6240(value);
	}
}

// INFERRED: RBX::Clump::sub_005e6ba0 (placeholder name for 005e6ba0 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#define NATIVE_CLUMP_DECL

#include "v8world/Primitive2008.h"
#include "v8kernel/Body2008.h"

void RBX::Clump::sub_005e6ba0(G3D::Array<const void*>& edges)
{
	RBX::EdgeIterator it = RBX::EdgeIterator::begin(rootPrimitive);
	static RBX::EdgeIterator stop;
	RBX::EdgeIterator finish = stop;
	while (it != finish)
	{
		edges.append(*it);
		++it;
	}
}

namespace RBX {
void Clump::removePrimitiveImp(RBX::Primitive* p)
{
	RBX::Primitive* child = RBX::PrimIterator::findFirstChild(p, RBX::PrimIterator::IN_CLUMP);
	while (child) {
		removePrimitiveImp(child);
		onPrimitivesChanged();
		child = RBX::PrimIterator::findFirstChild(p, RBX::PrimIterator::IN_CLUMP);
	}
	p->getBody()->setParent(NULL);
	p->setClump(NULL);
}
}
