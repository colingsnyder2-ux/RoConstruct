// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// 2008-06 RBX::Name::declare 00553f90 and Name::namMap 00553f20 (inactive). Body of tools/rbxgs Client/App/util/Name.cpp
// (donor read for evidence); mutex() is inlined (call_once flag 009739d4, init 00553970, moo2 00553910).
#include "util/Name.h"
#include <boost/thread/once.hpp>

boost::once_flag flag = BOOST_ONCE_INIT;

boost::mutex& moo2();   // defined in FamD_Moo2.cpp

void initMoo()
{
	moo2();
}

static const RBX::Name* nullName;
static void initNullName() { nullName = &RBX::Name::declare("", 0); }

namespace RBX
{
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

	std::map<std::string, Name*>& Name::namMap()
	{
		static NamMap n;
		return n;
	}

	const Name& Name::getNullName()
	{
		static boost::once_flag nullNameFlag = BOOST_ONCE_INIT;
		boost::call_once(initNullName, nullNameFlag);
		return *nullName;
	}

	const Name& Name::declare(const char* sName, int dictionaryIndex)
	{
		if (!sName)
			return getNullName();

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
}
