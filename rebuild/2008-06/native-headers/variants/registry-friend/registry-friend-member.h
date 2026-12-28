// =============================================================================
// member.h
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/include/reflection/member.h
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
#include "reflection/descriptor.h"
#include <iterator>
#include <vector>
#include <algorithm>
#include <boost/thread/once.hpp>

namespace RBX
{
	namespace Reflection
	{
		class DescribedBase;
		class ClassDescriptor;

		class __declspec(novtable) MemberDescriptor : public Descriptor
		{
		public:
			const Name& category;
			const ClassDescriptor& owner;

		protected:
			MemberDescriptor(const ClassDescriptor& owner, const char* name, const char* category)
				: Descriptor(name),
				  category(Name::declare(category, -1)),
				  owner(owner)
			{
			}

			virtual ~MemberDescriptor()
			{
			}

		public:
			bool isMemberOf(const DescribedBase* instance) const;
			bool isMemberOf(const ClassDescriptor& classDescriptor) const;
		};

		template<typename TheDescriptor>
		class MemberDescriptorContainer
		{
		public:
			typedef std::vector<TheDescriptor*> CollectionType;
			class Collection : public CollectionType
			{
			};

		public:
			class Iterator : public std::iterator<std::forward_iterator_tag, typename TheDescriptor::Describing, void>
			{
			private:
				DescribedBase* instance;
				typename CollectionType::const_iterator iter;

			public:
				Iterator(const typename CollectionType::const_iterator& iter, DescribedBase* instance)
					: instance(instance),
					  iter(iter)
				{
				}

			public:
				typename TheDescriptor::Describing operator*() const
				{
					return TheDescriptor::Describing(**iter, instance);
				}
				bool operator==(const Iterator& other) const
				{
					return iter == other.iter;
				}
				bool operator!=(const Iterator& other) const
				{
					return iter != other.iter;
				}
				const TheDescriptor& getDescriptor() const { return **iter; }
				Iterator operator++(int);
				Iterator& operator++();
			};

		public:
			class ConstIterator : public std::iterator<std::forward_iterator_tag, typename TheDescriptor::Describing, void>
			{
			private:
				const DescribedBase* instance;
				typename CollectionType::const_iterator iter;

			public:
				ConstIterator(const typename CollectionType::const_iterator& iter, const DescribedBase* instance)
					: instance(instance),
					  iter(iter)
				{
				}
			public:
				typename TheDescriptor::Describing operator*() const
				{
					return TheDescriptor::Describing(getDescriptor(), instance);
				}
				bool operator==(const ConstIterator& other) const
				{
					return iter == other.iter;
				}
				bool operator!=(const ConstIterator& other) const
				{
					return iter != other.iter;
				}
				ConstIterator operator++(int);
				ConstIterator& operator++();
				const TheDescriptor& getDescriptor() const
				{
					return **iter;
				}
			};

		friend struct PropertyRegistryAccess; // Type.cpp
		private:
			// INFERRED: static-local singleton (guard + boost::call_once + operator new + atexit inlined into declare at 0056c170/0056fff0, per-T copies; no out-of-line allDescriptors in the binary). Shape from mined roc_member_registry header.
			static __forceinline Collection& staticData()
			{
				static Collection result;
				return result;
			}
			static void initStaticData()
			{
				staticData();
			}
			static Collection& allDescriptors()
			{
				static boost::once_flag flag = BOOST_ONCE_INIT;
				boost::call_once(&initStaticData, flag);
				return staticData();
			}

		protected:
			Collection descriptors;
			std::vector<MemberDescriptorContainer*> derivedContainers;
			MemberDescriptorContainer* base;

		protected:
			MemberDescriptorContainer(MemberDescriptorContainer* base)
				: descriptors(),
				  derivedContainers(),
				  base(base)
			{
				if (base)
				{
					boost::recursive_mutex::scoped_lock lock(sync());
					mergeMembers(base);
					base->derivedContainers.push_back(this);
				}
			}

		public:
			void declare(TheDescriptor* descriptor)
			{
				boost::recursive_mutex::scoped_lock lock(sync());

				CollectionType::iterator bound = std::lower_bound(descriptors.begin(), descriptors.end(), descriptor, &compare);
				if (bound == descriptors.end() || *bound != descriptor)
					descriptors.insert(bound, descriptor);

				for (std::vector<MemberDescriptorContainer*>::iterator iter = derivedContainers.begin(); iter != derivedContainers.end(); iter++)
				{
					(*iter)->declare(descriptor);
				}
				// Add this to allDescriptors (in a determanistic order)
				{
					typename CollectionType::iterator iter = allDescriptors().begin();
					while (iter!=allDescriptors().end())
					{
						TheDescriptor* desc = *iter;
						if (desc==descriptor)
							goto SKIP;
						int compare = RBX::Name::compare(const_cast<Name&>(descriptor->name), const_cast<Name&>(desc->name)) /* INFERRED: exe symbol takes Name& (AAV12@0) */;
						if (compare<0)
							break;
						if (compare==0)
						{
							// This descriptor name already exists in a different class
							compare = RBX::Name::compare(const_cast<Name&>(descriptor->owner.name), const_cast<Name&>(desc->owner.name));
							// Enforce order using class name
							if (compare<0)
								break;
						}
						++iter;
					}
					allDescriptors().insert(iter, descriptor);
SKIP:				;
				}
			}

			typename CollectionType::const_iterator descriptors_begin() const
			{
				return descriptors.begin();
			}
			typename CollectionType::const_iterator descriptors_end() const
			{
				return descriptors.end();
			}
			typename CollectionType::const_iterator findDescriptor(const Name& name) const
			{
				size_t posStart = 0;
				size_t posEnd = descriptors.size();

				if (posEnd)
				{
					size_t i;
					bool found = false;

					do
					{
						i = (posStart+posEnd)/2;

						const Name& descName = descriptors[i]->name;

						if (name == descName)
						{
							found = true;
							break;
						}

						int compare = name.compare(descName);

						if (compare < 0)
						{
							posEnd = i;
						}
						else
						{
							if (compare <= 0)
							{
								found = true;
								break;
							}

							posStart = i+1;
						}
					}
					while (posStart < posEnd);

					if (found)
						return descriptors.begin()+i;
				}

				return descriptors.end();
			}

			Iterator findMember(const Name& name, DescribedBase* instance) const
			{
				return Iterator::Iterator(findDescriptor(name), instance);
			}
			ConstIterator findConstMember(const Name& name, const DescribedBase* instance) const
			{
				return ConstIterator::ConstIterator(findDescriptor(name), instance);
			}

			Iterator members_begin(DescribedBase* instance) const
			{
				return Iterator::Iterator(descriptors_begin(), instance);
			}
			ConstIterator members_begin(const DescribedBase* instance) const
			{
				return ConstIterator::ConstIterator(descriptors_begin(), instance);
			}

			Iterator members_end(DescribedBase* instance) const
			{
				return Iterator::Iterator(descriptors_end(), instance);
			}
			ConstIterator members_end(const DescribedBase* instance) const
			{
				return ConstIterator::ConstIterator(descriptors_end(), instance);
			}

		protected:
			void mergeMembers(const MemberDescriptorContainer* source)
			{
				for (;;)
				{
					for (CollectionType::const_iterator iter = source->descriptors.begin(); iter != source->descriptors.end(); iter++)
					{
						declare(*iter);
					}
					const MemberDescriptorContainer* next = source->base;
					if (!next)
						break;
					source = next;
				}
			}

		public:
			static bool compare(const TheDescriptor* a, const TheDescriptor* b)
			{
				return a->name < b->name;
			}
		};
	}
}
