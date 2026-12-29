// Guid.cpp
// GUID strings, scoped instance ids and the registry that maps ids to instances.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8tree/Instance.h"

const RBX::Name* localScope = NULL;
LONG nextIndex = 0;
void initLocalScope();
boost::once_flag localScopeOnce = BOOST_ONCE_INIT;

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
		WideCharToMultiByte(CP_ACP, 0, wide, 64, ansi, 64, 0, 0);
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
		boost::call_once(initLocalScope, localScopeOnce);
		return *localScope;
	}

	// Assigns the local scope and the next sequence number.
	Guid::Guid()
	{
		boost::call_once(initLocalScope, localScopeOnce);
		data.scope = localScope;
		data.index = InterlockedIncrement(&nextIndex);
	}

	// Orders two unordered pairs of ids, comparing one end of each and then the other.
	int Guid::compare(const Guid* a0, const Guid* a1, const Guid* b0, const Guid* b1)
	{
		int orderA = compare(a0, a1);
		int orderB = compare(b0, b1);
		const Guid* worseA = orderA == 1 ? a0 : a1;
		int order = compare(worseA, orderB == 1 ? b0 : b1);

		if (order != -1)
		{
			if (order != 0)
			{
				return order == 1;
			}

			const Guid* betterA = orderA == 1 ? a1 : a0;

			return compare(betterA, orderB == 1 ? b1 : b0);
		}

		return -1;
	}

	// Orders two ids by scope name, then by index.
	int Guid::compare(const Guid* a, const Guid* b)
	{
		const Name* scopeA = a ? a->data.scope : 0;
		const Name* scopeB = b ? b->data.scope : 0;
		int byScope = Name::compare(*scopeA, *scopeB);
		switch (byScope)
		{
		case -1:
			return -1;
		case 0: {
			int indexA = a ? a->data.index : 0;
			int indexB = b ? b->data.index : 0;
			if (indexA > indexB)
				return 1;
			return indexA < indexB ? -1 : 0;
		}
		default:
			return byScope == 1;
		}
	}

	std::string Guid::readableString(int scopeLength) const
	{
		return this->data.readableString(4);
	}

	// Formats the id as its index, prefixed with part of the scope name when a scope length is given.
	// INFERRED: the scope prefix is name.substr(min(3, size), min(scopeLength, 32)); buffer size from the frame (char
	// buf[64]).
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
	bool Guid::Data::operator<(const Data& other) const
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

	InstanceHandle::InstanceHandle(Instance* target) : target(shared_from(target)) {}

	void InstanceHandle::linkTo(boost::shared_ptr<Instance> target)
	{
		this->target = target;
	}

	bool InstanceHandle::operatorLess(const InstanceHandle& other) const
	{
		return this->target < other.target;
	}

	bool InstanceHandle::empty() const
	{
		return !target;
	}
}

#include "v8datamodel/Stats.h"
#include "reflection/Metadata.h"
#include "CRenderSettings.h"
#include "v8datamodel/Backpack.h"
#include "v8datamodel/Camera.h"
#include "v8datamodel/DebugSettings.h"
#include "v8datamodel/Feature.h"
#include "v8datamodel/Flag.h"
#include "v8datamodel/FlagStand.h"
#include "v8datamodel/FlagStandService.h"
#include "v8datamodel/GameSettings.h"
#include "v8datamodel/Accoutrement.h"
#include "v8datamodel/Value.h"
#include "v8datamodel/Lighting.h"
#include "util/Name.h"

// The mutex guarding the name dictionary, made on first use.
boost::mutex& moo2()
{
	static boost::mutex m;
	return m;
}

// intentionally outside of the RBX namespace
boost::once_flag flag = BOOST_ONCE_INIT;

void initMoo()
{
	moo2();
}

static const RBX::Name* nullName;

static void initNullName()
{
	nullName = &RBX::Name::declare("", 0);
}

namespace RBX
{
	// seems to be inlined
	boost::mutex& Name::mutex()
	{
		boost::call_once(initMoo, flag);
		return moo2();
	}

	std::map<int, Name*>& Name::dictionary()
	{
		static std::map<int, Name*> d;
		return d;
	}

	std::map<std::string, Name*>& Name::
	    namMap() // owner 12-13 option A: header returns the base (?namMap@Name@RBX@@CAAAV?$map@...)
	{
		static NamMap n;
		return n;
	}

	// Returns the shared empty name, creating it once.
	const Name& Name::getNullName()
	{
		static boost::once_flag nullNameFlag = BOOST_ONCE_INIT;
		boost::call_once(initNullName, nullNameFlag);
		return *nullName;
	}

	// Returns the Name for a string, creating it and recording its dictionary index if needed.
	const Name& Name::declare(const char* sName, int dictionaryIndex)
	{
		if (!sName)
		{
			return getNullName();
		}

		boost::mutex::scoped_lock scoped_lock(mutex());

		NamMap::iterator iter = namMap().find(std::string(sName));
		if (iter != namMap().end())
		{
			if (dictionaryIndex != -1)
			{
				iter->second->dictionaryIndex = dictionaryIndex;
				dictionary()[dictionaryIndex] = iter->second;
			}
			return *iter->second;
		}
		else
		{
			Name* name = new Name(sName, dictionaryIndex);
			namMap()[sName] = name;
			dictionary()[dictionaryIndex] = name;
			return *name;
		}
	}

	// Returns the existing Name for a string, or the null name.
	const Name& Name::lookup(const std::string& sName)
	{
		;
		boost::mutex::scoped_lock scoped_lock(mutex());

		NamMap::iterator iter = namMap().find(sName);
		if (iter != namMap().end())
		{
			return *iter->second;
		}
		else
		{
			return getNullName();
		}
	}

	// Looks up a C string, mapping a null pointer to the null name.
	const Name& Name::lookup(const char* sName)
	{
		if (!sName)
		{
			return getNullName();
		}

		return lookup(std::string(sName));
	}

// Name::callDoDeclare<sX>() tail-jump thunks for names registered by their owner class; native util/Name.h.

	// Deletes every interned Name.
	Name::NamMap::~NamMap()
	{
		for (std::map<std::string, Name*>::iterator iter = this->begin(); iter != this->end(); iter++)
		{
			delete iter->second;
		}
	}
}
