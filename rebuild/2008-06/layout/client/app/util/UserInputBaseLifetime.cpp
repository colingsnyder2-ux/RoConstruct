// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "util/UserInputBase.h"

typedef char NativeUserInputBaseSize[sizeof(RBX::UserInputBase) == 0x28 ? 1 : -1];

namespace RBX
{
	UserInputBase::UserInputBase() : currentCursor(NULL) {}

	UserInputBase::~UserInputBase() {}
}
