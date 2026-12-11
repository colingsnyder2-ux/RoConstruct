// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS /fp:fast
// 0061bb30 public: class RBX::Reflection::MemberDescriptorContainer<class RBX::Reflection::SignalDescriptor>::Iterator __thiscall RBX::Reflection::DescribedBase::findSignal(class RBX::Name const &) as its own unit (template mode, extract_fn.py; includes from LuaBridge2008Instance.cpp), no afx prelude.
#include "LuaBridge2008/LuaSignalBridge2008.h"
#include "LuaBridge2008/LuaEnumBridge2008.h"
#include "LuaBridge2008/LuaArguments2008.h"
#include "script/LuaArguments.h"
#include "script/ThreadRef.h"
#include "util/Sound.h"
#include "util/TextureId.h"
#include "util/standardout.h"
#include "v8tree/Instance.h"
#include "v8datamodel/DataModel.h"
#include "gui/Gui.h"
#include "v8datamodel/Stats.h"
#include "security/SecurityContext.h"
#include "G3D/format.h"
#include "G3D/Vector3.h"
using namespace RBX;
using namespace RBX::Lua;
using namespace RBX::Reflection;
using namespace RBX::Soundscape;

template RBX::Reflection::MemberDescriptorContainer<RBX::Reflection::SignalDescriptor>::Iterator RBX::Reflection::DescribedBase::findSignal(RBX::Name const &);
