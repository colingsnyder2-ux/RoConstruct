// AssociationTimeStamp.h
// Data attached to an object by another class, found by type.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "util/Association.h"

namespace RBX
{
	template<typename Associated>
	Association<Associated>::Item::~Item()
	{
	}

	template<typename Associated>
	template<typename T>
	Association<Associated>::TItem<T>::TItem()
		: t()
	{
	}

	template<typename Associated>
	size_t& Association<Associated>::count()
	{
		static size_t c;
		return c;
	}

	// INFERRED: one index per item type (00976be0), shared by get, contains and remove.
	template <typename Associated, typename U>
	struct AssociationItemIndex
	{
		static const size_t& get(size_t& counter)
		{
			static const size_t index = counter++;
			return index;
		}
	};

	template<typename Associated>
	template<typename T>
	T& Association<Associated>::get()
	{
		while (items.size() <= AssociationItemIndex<Associated, T>::get(count()))
			items.push_back(NULL);
		Item*& item = items[AssociationItemIndex<Associated, T>::get(count())];
		if (!item)
			item = new TItem<T>();
		return static_cast<TItem<T>*>(item)->t;
	}
}

struct TimeStamp
{
	unsigned int time; // compared unsigned with the packet timestamp (004c87b8)
};
