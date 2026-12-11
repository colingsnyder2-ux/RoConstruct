// STOPGAP: LuaAllocator::LuaAllocator() and static LuaAllocator::alloc(ud, ptr, osize, nsize)
// Fixes garbage cross-namespace /alternatename bindings to Ogre::ConstMapIterator and boost::iostreams::gzip::read.
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
#include "script/LuaMemory.h"

LuaAllocator::LuaAllocator()
    : heapSize(0), heapCount(0), maxHeapSize(0), maxHeapCount(0)
{
}

void* LuaAllocator::alloc(void* ud, void* ptr, size_t osize, size_t nsize)
{
    return static_cast<LuaAllocator*>(ud)->alloc(ptr, osize, nsize);
}
