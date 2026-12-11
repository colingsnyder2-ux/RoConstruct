// native-flags: /O1 /Oy- /GS- /MD /hotpatch /I{headers}/../../../tools/libs/mfc-8.0/atlmfc/src/atl/atls /I{headers}/../../../tools/libs/mfc-8.0/atlmfc/include
// INFERRED: atlstr.obj 2008-06 body = VS2005 ATL 8 (mfc-8.0) atlstr.h inline CAtlStringMgr members; /O1 matches 007a5e04/12/6b. 007a5ecf bytes equal but AtlMultiply<unsigned long> identity folds with <unsigned int> at 00401740.
// 2008-06 native AtlStrMgr2008 (inactive): upstream tools/libs/mfc-9.0-rtm/atlmfc/src/atl/atls/atlstr.cpp, verbatim (atls.lib member).
// This is a part of the Active Template Library.
// Copyright (C) Microsoft Corporation
// All rights reserved.
//
// This source code is only intended as a supplement to the
// Active Template Library Reference and related
// electronic documentation provided with the library.
// See these sources for detailed information regarding the	
// Active Template Library product.

#include "StdAfx.H"

#pragma warning( disable: 4073 )  // initializers put in library initialization area

namespace ATL
{

#pragma init_seg( lib )

CWin32Heap g_strheap( ::GetProcessHeap() );
CAtlStringMgr g_strmgr( &g_strheap );

};  // namespace ATL

