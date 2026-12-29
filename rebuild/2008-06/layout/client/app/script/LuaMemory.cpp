// LuaMemory.cpp
// Lua memory allocator with pooled small blocks, plus heap usage counters.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "script/LuaMemory.h"
#include "v8datamodel/Stats.h"
#include <G3D/Stopwatch.h>
#include "util/Log.h"
#include <boost/pool/singleton_pool.hpp>

void LuaAllocator::getHeapStats(size_t& bytes, size_t& blocks) const
{
	bytes = heapSize;
	blocks = heapCount;
}

namespace RBX
{
	// Shows a stopwatch stat as its smoothed time, with frames per second when above zero.
	template<>
	void Stats::Item::formatValue<G3D::Stopwatch>(const G3D::Stopwatch& sw)
	{
		val = sw.smoothElapsedTime();
		if (sw.smoothElapsedTime() > 0)
		{
			std::string t = Log::formatTime(sw.smoothElapsedTime());
			sValue = G3D::format("%s (%.3gfps)", t.c_str(), 1.0 / sw.smoothElapsedTime());
		}
		else
		{
			sValue = Log::formatTime(sw.smoothElapsedTime());
		}
	}
}

// LuaAllocator::realloc.

void LuaAllocator::clearHeapMax()
{
	maxHeapSize = 0;
	maxHeapCount = 0;
}

// LuaAllocator::getHeapStats, the four fields +0x0 / +0x4 / +0x8 / +0xc in order.
void LuaAllocator::getHeapStats(size_t& heapSize, size_t& heapCount, size_t& maxHeapSize, size_t& maxHeapCount) const
{
	heapSize = this->heapSize;
	heapCount = this->heapCount;
	maxHeapSize = this->maxHeapSize;
	maxHeapCount = this->maxHeapCount;
}

// Reallocates a Lua block, moving it between the two size pools and the malloc heap.
template<int a, int b>
void* bucketRealloc(void* ptr, size_t osize, size_t nsize)
{
	void* result;

	if (nsize > b)
	{
		if (osize <= b && osize)
		{
			result = malloc(nsize);
			memcpy(result, ptr, osize);

			if (osize > a)
				boost::singleton_pool<LuaAllocator, b>::free(ptr);
			else
				boost::singleton_pool<LuaAllocator, a>::free(ptr);
		}
		else
		{
			result = realloc(ptr, nsize);
		}
	}
	else
	{
		if (nsize > a)
		{
			if (osize > b)
			{
				result = boost::singleton_pool<LuaAllocator, b>::malloc();
				memcpy(result, ptr, nsize);
				free(ptr);
			}
			else
			{
				if (osize > a)
				{
					result = ptr;
				}
				else
				{
					result = boost::singleton_pool<LuaAllocator, b>::malloc();

					if (osize > 0)
					{
						memcpy(result, ptr, osize);
						boost::singleton_pool<LuaAllocator, a>::free(ptr);
					}
				}
			}
		}
		else
		{
			if (nsize > 0)
			{
				if (osize > b)
				{
					result = boost::singleton_pool<LuaAllocator, a>::malloc();
					memcpy(result, ptr, nsize);
					free(ptr);
				}
				else if (osize > a)
				{
					result = boost::singleton_pool<LuaAllocator, a>::malloc();
					memcpy(result, ptr, nsize);
					boost::singleton_pool<LuaAllocator, b>::free(ptr);
				}
				else if (osize > 0)
				{
					result = ptr;
				}
				else
				{
					result = boost::singleton_pool<LuaAllocator, a>::malloc();
				}
			}
			else
			{
				if (osize > b)
				{
					free(ptr);
				}
				else if (osize > a)
				{
					boost::singleton_pool<LuaAllocator, b>::free(ptr);
				}
				else if (osize > 0)
				{
					boost::singleton_pool<LuaAllocator, a>::free(ptr);
				}

				result = 0;
			}
		}
	}

	return result;
}

// Lua allocation hook: reallocates through the pools and tracks current and peak heap use.
void* LuaAllocator::alloc(void* ptr, size_t osize, size_t nsize)
{
	void* result = bucketRealloc<16, 32>(ptr, osize, nsize);

	heapSize += (nsize - osize);

	if (osize == 0)
		heapCount++;

	if (nsize == 0)
		heapCount--;

	maxHeapSize = std::max<size_t>(maxHeapSize, heapSize);
	maxHeapCount = std::max<size_t>(maxHeapCount, heapCount);

	return result;
}

LuaAllocator::LuaAllocator() : heapSize(0), heapCount(0), maxHeapSize(0), maxHeapCount(0) {}

void* LuaAllocator::alloc(void* ud, void* ptr, size_t osize, size_t nsize)
{
	return static_cast<LuaAllocator*>(ud)->alloc(ptr, osize, nsize);
}
