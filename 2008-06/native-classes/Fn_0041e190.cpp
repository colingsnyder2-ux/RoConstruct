// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// 0041e190 public: __thiscall boost::detail::shared_count::shared_count<class RBX::Texture *,class RBX::Creatable<class RBX::Instance>::Deleter>(class RBX::Texture *,class RBX::Creatable<class RBX::Instance>::Deleter) as its own unit (template mode, extract_fn.py; includes from DocumentInitialize.cpp), no afx prelude.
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

template boost::detail::shared_count::shared_count<RBX::Texture *,RBX::Creatable<RBX::Instance>::Deleter>(RBX::Texture *,RBX::Creatable<RBX::Instance>::Deleter);
