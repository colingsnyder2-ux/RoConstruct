// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// 00451690 public: virtual int __thiscall VerbBinder<class CRobloxDoc,class CDocument>::OnCmdMsg(unsigned int,int,void *,struct AFX_CMDHANDLERINFO *) as its own unit (template mode, extract_fn.py; includes from CRobloxDoc.cpp), no afx prelude.
#include <afxwin.h>
#include <afxdlgs.h>
#include <afxpriv.h>
#include "v8xml/XmlElement.h"
#include "v8xml/SerializerV2.h"
#include "v8tree/Verb.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Selection.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/ChangeHistoryService.h"
#include "v8datamodel/Visit.h"
#include "script/ScriptContext.h"
#include "CRobloxDoc.h"
#include "CSaveToRobloxDialog.h"
#include "StandardVerbs.h"
#include "CWorkspace.h"
#include "util/RunStateOwner.h"
#include "util/FileSystem.h"
#include "util/Log.h"
#include "util/StandardOut.h"
#include "Network/Players.h"
#include <exception>
#include <fstream>
#include <shlobj.h>
#include <shlwapi.h>
#include <sstream>
#include "reflection/type.h"
#include "util/LDrawParser.h"
#include "util/ContentProvider.h"

template int VerbBinder<CRobloxDoc,CDocument>::OnCmdMsg(unsigned int,int,void *,AFX_CMDHANDLERINFO *);
