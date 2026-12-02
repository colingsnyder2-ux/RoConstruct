// =============================================================================
// enumconverter.h
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/include/reflection/enumconverter.h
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

// 2008-06 override of Source/App/include/reflection/enumconverter.h. Layout proven against
// EnumDesc<AASamples> constructor 00447060 / destructor 00446570, EnumDescriptor destructor 0056c080
// (vtable {dtor, _purecall} = pure lookup), addPair 0064d530 (Item 0x14: owner +8, value +0xc,
// index +0x10) and lookup 004aa0d0: two Name*-keyed maps at +0x30/+0x50, then five vectors
// (enumToString is the std::string one at +0x88); no string-keyed maps.
#pragma once
#include <boost/bind.hpp>
#include <boost/thread/once.hpp>
#include <vector>
#include <algorithm>
#include "reflection/type.h"

namespace RBX
{
	namespace Reflection
	{
		class EnumDescriptor : public Type
		{
		public:
			class Item : public Descriptor
			{
			public:
				const EnumDescriptor& owner;
				const int value;
				const size_t index;
			  
			public:
				Item(const char* name, int value, size_t index, const EnumDescriptor& owner)
					: Descriptor(name),
					  owner(owner),
					  value(value),
					  index(index)
				{
				}
			};

        public:
            virtual const Item* lookup(const char*) const = 0;
		protected:
			std::vector<const Item*> allItems;
			size_t enumCount;
			size_t enumCountMSB;
		
		protected:
			EnumDescriptor(const char* typeName, const type_info& type);
			virtual ~EnumDescriptor();
		
		public:
			size_t getEnumCount() const
			{
				return enumCount;
			}
			size_t getEnumCountMSB() const
			{
				return enumCountMSB;
			}
			std::vector<const Item*>::const_iterator begin() const
			{
				return allItems.begin();
			}
			std::vector<const Item*>::const_iterator end() const
			{
				return allItems.end();
			}
			bool isValue(int intValue) const
			{
				return std::find_if(begin(), end(), boost::bind(&equalValue, _1, intValue)) != end();
			}
		  
		public:
			static std::vector<const EnumDescriptor*>::const_iterator enumsBegin()
			{
				return allEnums().begin();
			}
			static std::vector<const EnumDescriptor*>::const_iterator enumsEnd()
			{
				return allEnums().end();
			}
		public:
			// INFERRED (0061f080, 110 B; called by Bridge<AllEnumDescriptorsPtr>::on_index 0061f0f0): allEnumsByName() twice, map find
			// on &name, iterator->second or NULL.
			static const EnumDescriptor* lookupDescriptor(const Name& name)
			{
				std::map<const Name*, const EnumDescriptor*>::const_iterator iter = allEnumsByName().find(&name);
				// PARKED 0061f080: 110 B = target size, only the ebx/edi assignment of the iterator words differs. Rejected: iterator
				// (113 B), if-return forms (113 B), `==` ternary (different block order).
				return iter != allEnumsByName().end() ? iter->second : NULL;
			}
		private:
			static std::vector<const EnumDescriptor*>& allEnums();
			static std::map<const Name*, const EnumDescriptor*>& allEnumsByName();
			static bool equalValue(const Item* item, int intValue)
			{
				return item->value == intValue;
			}
		};

		template<typename Enum>
		class EnumDesc : public EnumDescriptor
		{
		private:
			std::map<const Name*, Enum> nameToEnum;
			std::map<const Name*, Enum> nameToEnumLegacy;
			std::vector<const Name*> enumToName;
			std::vector<std::string> enumToString;
			std::vector<const Item*> enumToItem;
			std::vector<Enum> indexToEnum;
			std::vector<size_t> enumToIndex;
		  
		private:
			EnumDesc();
		private:
			// 00446570 deletes the items before its members are destroyed.
			virtual ~EnumDesc()
			{
				std::for_each(allItems.begin(), allItems.end(), deleteItem);
			}
			static void deleteItem(const Item* item)
			{
				delete item;
			}

		private:
			void addPair(Enum value, const char* name)
			{
				Item* item = new Item(name, value, enumCount, *this);
				allItems.push_back(item);

				// 0064d530 has no range asserts.

				if (enumToIndex.size() <= (size_t)value)
					enumToIndex.resize(value + 1, -1);
				enumToIndex[value] = enumCount;

				indexToEnum.push_back(value);

				if (enumToName.size() <= (size_t)value)
					enumToName.resize(value + 1, &Name::getNullName());
				enumToName[value] = &item->name;

				if (enumToString.size() <= (size_t)value)
					enumToString.resize(value + 1);
				enumToString[value] = name;

				if (enumToItem.size() <= (size_t)value) enumToItem.resize(value + 1);
				enumToItem[value] = item;
				nameToEnum[&item->name] = value;



				enumCount++;

				size_t newEnumCountMCB = -1;
				for (size_t i = enumCount; i > 0; ++newEnumCountMCB)
					i >>= 1;
				enumCountMSB = newEnumCountMCB;
			}
			void addLegacyName(const char* name, Enum value)
			{
				addLegacyName(Name::declare(name, -1), value);
			}
			void addLegacyName(const Name& name, Enum value)
			{
				nameToEnumLegacy[&name] = value;
			}
		public:
			const Name& convertToName(const Enum&) const;
			std::string convertToString(const Enum& value) const
			{
				if (value < 0)
					return "";
				if ((size_t)value >= enumToString.size())
					return "";
				return enumToString[value];
			}
			bool convertToValue(size_t index, Enum& value) const
			{
				if (index < enumCount)
				{
					value = indexToEnum[index];
					return true;
				}

				return false;
			}
			bool convertToValue(const std::string& text, Enum& value) const {
                return convertToValue(Name::lookup(text), value);
            }

			// INFERRED (005ed800, out of line in the 2008 client; called by Surface::readValue 005f17a0's Constraint branch): lookup + convertToValue(const Name&).
			bool convertToValue(const char* text, Enum& value) const
			{
				return convertToValue(Name::lookup(text), value);
			}
			bool convertToValue(const Name& name, Enum& value) const
			{
				std::map<const Name*, Enum>::const_iterator iter = nameToEnum.find(&name);
				if (iter != nameToEnum.end())
				{
					value = (*iter).second;
					return true;
				}

				iter = nameToEnumLegacy.find(&name);
				if (iter != nameToEnumLegacy.end())
				{
					value = (*iter).second;
					return true;
				}

				return false;
			}
            const Item* convertToItem(const Enum& value) const {
                if (value < 0) return NULL;
                if ((size_t)value >= enumToItem.size()) return NULL;
                return enumToItem[value];
            }
            virtual const Item* lookup(const char* text) const {
                Enum e;
                return convertToValue(Name::lookup(text), e) ? convertToItem(e) : NULL;
            }
			size_t convertToIndex(Enum value) const
			{
				RBXASSERT(value>=0);
				if ((size_t)value < enumToIndex.size())
					return enumToIndex[value];
				return -1;
			}
		  
		public:
			// INFERRED: 2008-06 guards the function-local singleton with boost::call_once, the same shape as
			// Name::declare<> (util/Name.h). Evidence, EnumDesc<SurfaceType>: every inlined singleton() (005ed6c0,
			// 005ee210 ...) is call_once 00557330(&005ed620, &flag 0097b11c) then a call to 005ed5c0; 005ed5c0 holds the
			// guarded static (0097af40) and 005ed620 is a tail jump to it. The two helper names are inferred.
		private:
			static EnumDesc& doSingleton()
			{
				static EnumDesc s;
				return s;
			}
			static void callDoSingleton()
			{
				doSingleton();
			}
		public:
			static const EnumDesc& singleton()
			{
				static boost::once_flag flag = BOOST_ONCE_INIT;
				boost::call_once(&callDoSingleton, flag);
				return doSingleton();
			}
		};
	}
}
