// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
// Draft of RBX::Primitive::getJoint (005e7ce0), the joint sibling of Contact rows (005e7d30).
// Verified via agent_prove.py against the native header; the declaration landed in v8world/Primitive2008.h.
#undef _RELEASEASSERT
#include "v8world/Primitive2008.h"
#include "v8world/Joints2008.h"

namespace RBX
{
	// 005e7ce0: pick the primitive whose joint list is smaller and walk it; the joint is the edge whose other
	// primitive is the other argument. Edge and joint lists are the EdgeList at Primitive +0x34
	// (owner +0x34, G3D::Array<Edge*> edges +0x38 (data +0x38, num +0x3c), G3D::Array<Primitive*> otherPrimitives
	// +0x44, sizes num at +0x48).
	Joint* Primitive::getJoint(Primitive* p0, Primitive* p1)
	{
		Primitive* smaller = p0->joints.edges.size() < p1->joints.edges.size() ? p0 : p1;
		Primitive* other = smaller == p0 ? p1 : p0;
		for (int i = 0; i < smaller->joints.edges.size(); ++i)
		{
			if (smaller->joints.otherPrimitives[i] == other)
				return static_cast<Joint*>(smaller->joints.edges[i]);
		}
		return NULL;
	}
}
