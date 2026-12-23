// =============================================================================
// Stats.h
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/include/v8datamodel/Stats.h
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#pragma once
#include "v8tree/Service.h"
#include "util/Profiling.h"
#include "reflection/reflection.h"

namespace RBX
{
	namespace Stats
	{
		extern char sStatsItem[];
		class Item : public DescribedNonCreatable<Item, Instance, sStatsItem>
		{
		public:
			double val;
			std::string sValue;

		protected:
			virtual void update();

		public:
			Item(const char*);
			Item();
			const std::string& getStringValue();
			double getValue();
			std::string getStringValue2();
			void setValue(double, const std::string&);
			void formatMem(size_t);
			void formatValue(double, const char*, ...);
			void formatPercent(double);
			Item* createChildItem(const char*);
			Item* createBoundChildItem(const Profiling::Profiler&);
			Item* createBoundMemChildItem(const char*, const size_t&);

		protected:
			virtual bool askAddChild(const Instance*) const;

		public:
			template<typename T>
			Item* createBoundChildItem(const char* name, const T& v);

			template<typename T>
			Item* createChildItem(const char* name, boost::function0<T> func);

			template<typename T>
			void formatValue(const T& value);
		};

		template<typename T>
		class TypedStatsItem : public Item
		{
		protected:
			const boost::function0<T> func;

		public:
			TypedStatsItem<T>(const T*);
			TypedStatsItem<T>(boost::function0<T>);
			virtual void update();

		private:
			static const bool& deref(const T*);
		};

		class TypedMemItem : public TypedStatsItem<size_t>
		{
		public:
			TypedMemItem(const size_t*);
			virtual void update();
		};

		extern char sStats[];
		class StatsService : public DescribedNonCreatable<StatsService, Instance, sStats>,
                             public Service
		{
		public:
			StatsService();

		protected:
			virtual bool askAddChild(const Instance*) const;
			virtual XmlElement* write();
		};
	}
}
