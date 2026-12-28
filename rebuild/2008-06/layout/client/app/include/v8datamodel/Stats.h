// Stats.h
// Statistics items shown in the Stats service.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "util/Profiling.h"
#include "reflection/reflection.h"
#include "v8tree/Instance.h"
#include "v8tree/Service.h"
#include <boost/function.hpp>
#include <boost/bind.hpp>
#include <string>

struct NativeStatsServiceLayout;

namespace RBX
{
	namespace Profiling
	{
		class Profiler; // 2008 layout pending (getData 005c4120, name std::string at +0xc020, read in 005ca240); see the Stats unit
	}

	namespace Stats
	{
		extern char sStatsItem[];

		class Item : public DescribedNonCreatable<Item, Instance, sStatsItem>
		{
			friend struct ::NativeStatsServiceLayout; // tests/NativeStatsServiceLayout.cpp offset asserts
		protected:
			double val;          // +0x130
			std::string sValue;  // +0x138

		protected:
			virtual void update() // slot 16; the empty body is 0047d410 (ICF-shared)
			{
			}

		public:
			Item()               // 0045ebe0
				: val(0)
			{
			}
			Item(const char* name) // 005ad810
				: DescribedNonCreatable<Item, Instance, sStatsItem>(name),
				  val(0)
			{
			}

			const std::string& getStringValue()
			{
				update();
				return sValue;
			}
			double getValue();                // 005c8e50
			std::string getStringValue2();    // 005c8e70
			void setValue(double value, const std::string& s)
			{
				val = value;
				sValue = s;
			}
			void formatMem(size_t bytes);     // 005c8ea0
			void __cdecl formatValue(double value, const char* format, ...); // 005c8f20
			template<typename T>
			void formatValue(const T& value);

			Item* createChildItem(const char* name);                                 // 005c9c70
			Item* createBoundChildItem(const Profiling::Profiler& profiler);         // 005ca240
			Item* createBoundMemChildItem(const char* name, const size_t& value);    // 005c9dc0
			template<typename T>
			Item* createBoundChildItem(const char* name, const T& value); // 0045f120 (G3D::Stopwatch), 0045f230 (int)
			template<typename T>
			Item* createChildItem(const char* name, boost::function0<T> func); // 005a52c0 (double), 005a5430 (float), 005a55a0 (int)

		protected:
			virtual bool askAddChild(const Instance* instance) const; // 0045ec80
		};

		// ProfilingItem::getTimes (005c9440) - builds Reflection::Tuple from Profiler::getData Bucket.
		// Original: "needs a native 2008 util/Profiling.h"; body not recovered yet.
		// INFERRED: returns Tuple(double) with sampleTimeSpan, wallTimeSpan, frames from Profiler bucket.
		Reflection::Tuple getTimes(double window);
		// Explicit specializations defined in the Stats unit (called out of line from other units).
		template<> void Item::formatValue<double>(const double& value);             // 005c90b0
		template<> void Item::formatValue<float>(const float& value);               // 005c90e0
		template<> void Item::formatValue<int>(const int& value);                   // 005c9110
		template<> void Item::formatValue<unsigned int>(const unsigned int& value); // 005c9140
		template<> void Item::formatValue<bool>(const bool& value);                 // 005c9170

		template<typename T>
		class TypedStatsItem : public Item
		{
			friend struct ::NativeStatsServiceLayout;
		protected:
			boost::function0<T> func; // +0x158

		public:
			TypedStatsItem(const T* value) // 005bc860 (unsigned int)
				: func(boost::bind(&deref, value))
			{
			}
			TypedStatsItem(boost::function0<T> func) // 005a3f30 (double), 005a4050 (float), 005a4190 (int)
				: func(func)
			{
			}

		protected:
			virtual void update() // 005bc930 (unsigned int)
			{
				formatValue(func());
			}

		private:
			static const T& deref(const T* value) // 005ec170 (unsigned int)
			{
				return *value;
			}
		};

		template<typename T>
		Item* Item::createBoundChildItem(const char* name, const T& value)
		{
			boost::shared_ptr<Item> item = Creatable<Instance>::create<TypedStatsItem<T> >(&value);
			item->setName(name);
			item->setParent(this);
			return item.get();
		}

		template<typename T>
		Item* Item::createChildItem(const char* name, boost::function0<T> func)
		{
			boost::shared_ptr<Item> item = Creatable<Instance>::create<TypedStatsItem<T> >(func);
			item->setName(name);
			item->setParent(this);
			return item.get();
		}

		class TypedMemItem : public TypedStatsItem<size_t>
		{
		public:
			TypedMemItem(const size_t* value); // 005c9bd0

		protected:
			virtual void update();             // 005c9c50
		};

		extern char sStats[];

		class StatsService : public DescribedNonCreatable<StatsService, Instance, sStats>,
							 public Service
		{
		public:
			StatsService();                    // 00458520

		protected:
			virtual bool askAddChild(const Instance* instance) const; // ICF-shared with Item's 0045ec80
			virtual XmlElement* write();       // 00416690 (returns 0, ICF-shared)
		};
	}
}
