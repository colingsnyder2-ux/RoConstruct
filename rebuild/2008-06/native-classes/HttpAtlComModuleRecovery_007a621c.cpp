// native-flags: /O1 /GS- /MD /hotpatch /I{headers}/../../../tools/libs/mfc-9.0-rtm/atlmfc/src/atl/atls /I{headers}/../../../tools/libs/mfc-9.0-rtm/atlmfc/include
// 2008-06 native AtlComModuleRecovery (inactive): upstream tools/libs/mfc-9.0-rtm/atlmfc/src/atl/atls/atlcommodule.cpp, verbatim. Emits the header-inline ATL::CAtlComModule constructor (007a621c) and Term (007a61d8).
#include "StdAfx.H"

#pragma warning( disable: 4073 )  // initializers put in library initialization area

namespace ATL
{

#pragma init_seg( lib )

CAtlComModule	_AtlComModule;
};  // namespace ATL
