// KernelIndex.h
// Declares KernelIndex.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "util/Debug.h"

namespace RBX{
	class KernelIndex
	{
		public:
			int kernelIndex;
			KernelIndex::KernelIndex():kernelIndex(-1) {}
			KernelIndex::~KernelIndex() {RBXASSERT(kernelIndex == -1);}
			//virtual void fakeFunc(){};

	};
}
