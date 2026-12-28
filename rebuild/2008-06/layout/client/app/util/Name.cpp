// Name.cpp
// Interned names: one shared Name object per string, with lookup and declaration.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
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
#include "v8datamodel/Lighting2008.h"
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
