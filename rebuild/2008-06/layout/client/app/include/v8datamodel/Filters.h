// Filters.h
// Declares Unlocked, PartByLocalCharacter, UnlockedPartByLocalCharacter, FilterStairs.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "util/HitTestFilter.h"
#include "v8datamodel/ModelInstance.h"
#include "v8datamodel/PartInstance.h"
#include <boost/shared_ptr.hpp>

struct NativeHitTestFilterLayout;

namespace RBX
{
	class Instance;
	class ModelInstance;
	class PartInstance;
	class Primitive;

	class Unlocked : public HitTestFilter
	{
	public:
		virtual HitTestFilter::Result filterResult(const Primitive* testMe) const   // 00615b60
		{
			return unlocked(testMe) ? HitTestFilter::INCLUDE_PRIM : HitTestFilter::STOP_TEST;
		}

		static bool unlocked(const Primitive* testMe);   // 006601f0
	};

	class PartByLocalCharacter : public HitTestFilter
	{
		friend struct ::NativeHitTestFilterLayout;   // tests/NativeHitTestFilterLayout.cpp offset asserts

	protected:
		boost::shared_ptr<ModelInstance> character;   // +0x04 (px), +0x08 (pn)
		boost::shared_ptr<PartInstance> head;         // +0x0c (px), +0x10 (pn)

	public:
		PartByLocalCharacter(Instance* root);                                         // 00660380
		virtual HitTestFilter::Result filterResult(const Primitive* testMe) const;    // 00660260
	};

	class UnlockedPartByLocalCharacter : public PartByLocalCharacter
	{
	public:
		UnlockedPartByLocalCharacter(Instance* root);
		virtual HitTestFilter::Result filterResult(const Primitive* testMe) const;    // 006602b0
	};

	class FilterStairs : public HitTestFilter
	{
		friend struct ::NativeHitTestFilterLayout;

	private:
		boost::shared_ptr<Instance> model;   // +0x04 (px), +0x08 (pn)

	public:
		FilterStairs(Instance* model);                                                 // 006604a0
		virtual HitTestFilter::Result filterResult(const Primitive* testMe) const;    // 00660320
	};

	class FilterCharacterOcclusion : public HitTestFilter
	{
	public:
		FilterCharacterOcclusion(int);                                                 // 00660210 (argument unused)
		virtual HitTestFilter::Result filterResult(const Primitive* testMe) const;    // 00660220
	};
}
