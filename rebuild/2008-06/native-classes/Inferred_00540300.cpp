// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /I{headers} /I{headers}/../../../tools/rbxgs/Client/App/include
// INFERRED: RBX::RenderBase::AggregatingSceneManager::sub_00540300 (placeholder name for 00540300 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "RenderLib/SceneManager2008.h"

#pragma optimize("", off)
RBX::RenderBase::AggregatingSceneManager* RBX::RenderBase::AggregatingSceneManager::sub_00540300(unsigned int flags)
{
	this->AggregatingSceneManager::~AggregatingSceneManager();
	if (flags & 1)
		operator delete(this);
	return this;
}
#pragma optimize("", on)
