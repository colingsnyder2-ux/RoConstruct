// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8tree/Instance.h"
#include "util/GuidRegistry.h"
#include "util/Guid.h"

const RBX::Name* localScope = NULL;
LONG nextIndex = 0;
void initLocalScope();

namespace RBX
{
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

	const Name& Guid::getLocalScope()
	{
		static boost::once_flag flag = BOOST_ONCE_INIT;
		boost::call_once(initLocalScope, flag);
		return *localScope;
	}

	Guid::Guid()
	{
		static boost::once_flag flag = BOOST_ONCE_INIT;
		boost::call_once(initLocalScope, flag);
		data.scope = localScope;
		data.index = InterlockedIncrement(&nextIndex);
	}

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

	struct GuidRegistryLock
	{
		GuidRegistryMutex* mutex;
		bool locked;

		GuidRegistryLock(GuidRegistryMutex& value) : mutex(&value), locked(false)
		{
			mutex->lock();
			locked = true;
		}

		~GuidRegistryLock()
		{
			if (locked)
				mutex->unlock();
		}
	};

	template<class T>
	void GuidItem<T>::registerGuid()
	{
		if (!registeredGuid)
		{
			Guid::Data key;
			guid.extract(key);
			boost::call_once(initializeGuidRegistry, guidRegistryInitialized);
			GuidRegistry* value = guidRegistry;
			GuidRegistryLock lock(value->mutex);
			value->tree[key] = static_cast<Instance*>(this);
		}
		registeredGuid = true;
	}

	template void GuidItem<Instance>::registerGuid();

	template<class T>
	bool GuidItem<T>::lookupByGuid(const Guid::Data& id, T*& item)
	{
		if (id.scope == &Name::getNullName())
		{
			item = NULL;
			return true;
		}
		boost::call_once(initializeGuidRegistry, guidRegistryInitialized);
		GuidRegistry* value = guidRegistry;
		GuidRegistryLock lock(value->mutex);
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
}

struct Guid;

bool lookup(const Guid& key, unsigned int* result)
{
	return RBX::GuidItem<RBX::Instance>::lookupByGuid(
	    reinterpret_cast<const RBX::Guid::Data&>(key), *reinterpret_cast<RBX::Instance**>(result));
}

extern const char pageFormat[];

namespace RBX
{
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
			sprintf(buf, pageFormat, index);
		return buf;
	}
}

extern const RBX::Name* localScope;

void initLocalScope()
{
	std::string guid;
	RBX::Guid::generateGUID(guid);
	localScope = &RBX::Name::declare(guid.c_str(), -1);
}

struct Key
{
	unsigned int first;
	unsigned int second;
	void Set(int, int);
};

void Key::Set(int a, int b)
{
	first = a;
	second = b;
}

// INFERRED names noArguments/noResults from the existing 005b03b0 unit; bodies are exactly the original bytes' behavior.
unsigned int noArguments()
{
	return 0;
}

void noResults() {}

struct Table
{
	void(__cdecl* manage)(const void*, void*, int);
};

struct Function
{
	Table* table;
	unsigned char padding[4];
	unsigned char data[24];
	Function(const Function&);
	~Function();
};

inline Function::Function(const Function& other) : table(0)
{
	if (other.table)
	{
		table = other.table;
		other.table->manage(other.data, data, 0);
	}
}

inline Function::~Function()
{
	if (table)
	{
		void(__cdecl * manage)(const void*, void*, int) = table->manage;
		if (manage)
			manage(data, data, 1);
	}
}

struct Base
{
	Table* table;
	unsigned char padding[4];
	unsigned char data[24];
	Base(void*, void*, Function);
};

Base::Base(void*, void*, Function function) : table(0)
{
	if (function.table)
	{
		table = function.table;
		function.table->manage(function.data, data, 0);
	}
}

// ---- merged from DataLt.cpp ----
namespace RBX
{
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
