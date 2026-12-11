// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// 00450370 public: static long __stdcall ATL::CComObject<class CWorkspace>::CreateInstance(class ATL::CComObject<class CWorkspace> * *) as its own unit (template mode, extract_fn.py; includes from DocumentInitialize.cpp), no afx prelude.
#include <afxwin.h>
#include <boost/scoped_ptr.hpp>
#include <stdexcept>
#include "CRobloxDoc.h"
#include "CInsertObjectDialog.h"
#include "CWorkspace.h"
#include "v8datamodel/DataModel.h"
#include "StandardVerbs.h"
#include "Network/Players.h"
#include "v8datamodel/Decal.h"
#include "v8datamodel/custommesh.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/Selection.h"
#include "util/Sound.h"
using namespace RBX;
#include <atlcom.h>
#include "NativeExitCommand.h"
#include "NativeCameraCommands.h"
#include "ClipboardVerbs.h"
#include "InsertDecal.h"
#include "InsertObject.h"

template long ATL::CComObject<CWorkspace>::CreateInstance(ATL::CComObject<CWorkspace> * *);
