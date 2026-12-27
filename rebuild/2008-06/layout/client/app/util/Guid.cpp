// Guid.cpp
// GUID strings, scoped instance ids and the registry that maps ids to instances.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8tree/Instance.h"
#include "util/GuidRegistry.h"

const RBX::Name* localScope = NULL;
LONG nextIndex = 0;
void initLocalScope();

namespace RBX
{
	// Creates a Windows GUID and converts it to a narrow string.
	void makeGuidString(std::string& result)
	{
		GUID guid;
		CoCreateGuid(&guid);
		wchar_t wide[64] = {0};
		StringFromGUID2(guid, wide, 64);
		char ansi[64];
		WideCharToMultiByte(0, 0, wide, 64, ansi, 64, 0, 0);
		result = ansi;
	}

	// Makes an id of the form RBX followed by the GUID digits without braces or dashes.
	void Guid::generateGUID(std::string& result)
	{
		makeGuidString(result);
		result = "RBX" + result;
		result.erase(40, 1);
		result.erase(27, 1);
		result.erase(22, 1);
		result.erase(17, 1);
		result.erase(12, 1);
		result.erase(3, 1);
	}

	// Returns this process's id scope name, created once.
	const Name& Guid::getLocalScope()
	{
		static boost::once_flag flag = BOOST_ONCE_INIT;
		boost::call_once(initLocalScope, flag);
		return *localScope;
	}

	// Assigns the local scope and the next sequence number.
	Guid::Guid()
	{
		static boost::once_flag flag = BOOST_ONCE_INIT;
		boost::call_once(initLocalScope, flag);
		data.scope = localScope;
		data.index = InterlockedIncrement(&nextIndex);
	}

	// Orders two unordered pairs of ids, comparing one end of each and then the other.
	int Guid::compare(const Guid* a0, const Guid* a1, const Guid* b0, const Guid* b1)
	{
		int a = compare(a0, a1);
		int b = compare(b0, b1);
		const Guid* worseA = a == 1 ? a0 : a1;
		int order = compare(worseA, b == 1 ? b0 : b1);

		if (order != -1)
		{
			if (order != 0)
			{
				return order == 1;
			}

			const Guid* betterA = a == 1 ? a1 : a0;

			return compare(betterA, b == 1 ? b1 : b0);
		}

		return -1;
	}

	// Orders two ids by scope name, then by index.
	int Guid::compare(const Guid* a, const Guid* b)
	{
		Name* x = a ? const_cast<Name*>(a->data.scope) : 0;
		Name* y = b ? const_cast<Name*>(b->data.scope) : 0;
		int r = Name::compare(*x, *y);
		switch (r)
		{
		case -1:
			return -1;
		case 0: {
			int i = a ? a->data.index : 0;
			int j = b ? b->data.index : 0;
			if (i > j)
				return 1;
			return i < j ? -1 : 0;
		}
		default:
			return r == 1;
		}
	}
}

#define _CRT_SECURE_NO_DEPRECATE

namespace RBX
{
	std::string Guid::readableString(int scopeLength) const
	{
		return this->data.readableString(4);
	}

	extern GuidRegistry* guidRegistry;
	extern boost::once_flag guidRegistryInitialized;
	extern void initializeGuidRegistry();

	// Records this instance in the registry under its id, once.
	template<class T>
	void GuidItem<T>::registerGuid()
	{
		if (!registeredGuid)
		{
			Guid::Data key;
			guid.extract(key);
			boost::call_once(initializeGuidRegistry, guidRegistryInitialized);
			GuidRegistry* value = guidRegistry;
			boost::recursive_mutex::scoped_lock lock(value->mutex);
			value->tree[key] = static_cast<Instance*>(this);
		}
		registeredGuid = true;
	}

	template void GuidItem<Instance>::registerGuid();

	// Finds the instance for an id; an empty scope means null.
	template<class T>
	bool GuidItem<T>::lookupByGuid(const Guid::Data& id, T*& item)
	{
		if (id.scope->empty())
		{
			item = NULL;
			return true;
		}
		boost::call_once(initializeGuidRegistry, guidRegistryInitialized);
		GuidRegistry* value = guidRegistry;
		boost::recursive_mutex::scoped_lock lock(value->mutex);
		std::map<Guid::Data, Instance*>::const_iterator it = value->tree.find(id);
		if (it != value->tree.end())
		{
			item = static_cast<T*>(it->second);
			return true;
		}
		item = NULL;
		return false;
	}

	template bool GuidItem<Instance>::lookupByGuid(const Guid::Data& id, Instance*& item);

	// Formats the id as its index, prefixed with part of the scope name when a scope length is given.
	// INFERRED: the scope prefix is name.substr(min(3, size), min(scopeLength, 32)); buffer size from the frame (char buf[64]).
	std::string Guid::Data::readableString(int scopeLength) const
	{
		char buf[64];
		if (scopeLength > 0)
		{
			std::string prefix = scope->name;
			prefix = prefix.substr((std::min<std::string::size_type>)(3, prefix.size()), (std::min)(scopeLength, 32));
			sprintf(buf, "%s_%d", prefix.c_str(), index);
		}
		else
			sprintf(buf, "%d", index);
		return buf;
	}
}

extern const RBX::Name* localScope;

// Declares a freshly generated GUID as the local scope name.
void initLocalScope()
{
	std::string guid;
	RBX::Guid::generateGUID(guid);
	localScope = &RBX::Name::declare(guid.c_str(), -1);
}

namespace RBX
{
	void Guid::assign(Data value)
	{
		data = value;
	}

	// Sorts ids by scope string, then index.
	__declspec(noinline) bool Guid::Data::operator<(const Data& other) const
	{
		const Name* o = other.scope;
		const Name* s = scope;
		switch (s == o ? 0 : s->toString().compare(o->toString()))
		{
		case -1:
			return true;
		case 0:
			return index < other.index;
		default:
			return false;
		}
	}
}
