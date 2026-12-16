// =============================================================================
// StatsCreateChildItems.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/StatsCreateChildItems.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "v8datamodel/Stats.h"
#include "util/Name.h"

namespace RBX
{
	namespace Stats
	{

		template<>
		Item* Item::createChildItem<int>(const char* name, boost::function0<int> f)
		{
			boost::shared_ptr<Instance> item = Creatable<Instance>::create<TypedStatsItem<int>, boost::function0<int> >(f);
			Instance* p = item.get();
			{
				std::string s(name);
				p->setName(s);
			}
			p->setParent(this);
			return static_cast<Item*>(p);
		}

		template<>
		Item* Item::createChildItem<float>(const char* name, boost::function0<float> f)
		{
			boost::shared_ptr<Instance> item = Creatable<Instance>::create<TypedStatsItem<float>, boost::function0<float> >(f);
			Instance* p = item.get();
			{
				std::string s(name);
				p->setName(s);
			}
			p->setParent(this);
			return static_cast<Item*>(p);
		}

		template<>
		Item* Item::createChildItem<double>(const char* name, boost::function0<double> f)
		{
			boost::shared_ptr<Instance> item = Creatable<Instance>::create<TypedStatsItem<double>, boost::function0<double> >(f);
			Instance* p = item.get();
			{
				std::string s(name);
				p->setName(s);
			}
			p->setParent(this);
			return static_cast<Item*>(p);
		}

	}
}
