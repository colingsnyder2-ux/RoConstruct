// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// 2008-06 RBX::Name::declare 00553f90 and Name::namMap 00553f20 (inactive). Body of tools/rbxgs Client/App/util/Name.cpp
// (donor read for evidence); mutex() is inlined (call_once flag 009739d4, init 00553970, moo2 00553910).
#include "util/Name.h"
#include <boost/thread/once.hpp>

boost::once_flag flag = BOOST_ONCE_INIT;

boost::mutex& moo2();   // defined in FamD_Moo2.cpp

// dedup: initMoo defined in client_app_util_Name.cpp.obj




static const RBX::Name* nullName;
static void initNullName() { nullName = &RBX::Name::declare("", 0); }

namespace RBX
{
	// dedup: RBX::Name::mutex defined in client_app_util_Name.cpp.obj





	// dedup: RBX::Name::dictionary defined in client_app_util_Name.cpp.obj





	std::map<std::string, Name*>& Name::namMap()
	{
		static NamMap n;
		return n;
	}

	inline const Name& Name::getNullName() // ss: inline (select-any) so this copy and layout Name.cpp's fold (dup row)
	{
		static boost::once_flag nullNameFlag = BOOST_ONCE_INIT;
		boost::call_once(initNullName, nullNameFlag);
		return *nullName;
	}

	// dedup: RBX::Name::declare defined in client_app_util_Name.cpp.obj
























}
