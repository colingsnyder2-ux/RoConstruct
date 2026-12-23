// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "script/LuaMemory.h"

LuaAllocator::LuaAllocator()
	: heapSize(0), heapCount(0), maxHeapSize(0), maxHeapCount(0)
{
}

void* LuaAllocator::alloc(void* ud, void* ptr, size_t osize, size_t nsize)
{
	return static_cast<LuaAllocator*>(ud)->alloc(ptr, osize, nsize);
}
