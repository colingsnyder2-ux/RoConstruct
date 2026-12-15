// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /I{headers} /I{headers}/../../../tools/rbxgs/Client/App/include
// INFERRED: RBX::RenderBase::Mesh::sub_0054a9c0 (placeholder name for 0054a9c0 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "ViewNew/RenderBaseMesh.h"

#pragma optimize("", off)
void* RBX::RenderBase::Mesh::sub_0054a9c0(unsigned int flags)
{
	this->Mesh::~Mesh();
	if (flags & 1)
		operator delete(this);
	return this;
}
#pragma optimize("", on)
