// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast /DNDEBUG /D_MBCS /I{headers}-parent
// 00415d30 public: bool __thiscall RBX::Reflection::Value::isType<class RBX::ContentId>(void)const  as its own unit (template mode, extract_fn.py; includes from StopgapLuaPush2008.cpp), no afx prelude.
#include "LuaBridge2008/LuaArguments2008.h"
#include "LuaBridge2008/LuaEnumBridge2008.h"
#include "LuaBridge2008/LuaInstanceBridge2008.h"
#include "script/LuaAtomicClasses.h"
#include "v8datamodel/JointInstance.h"
#include "v8datamodel/Value.h"
#include "v8tree/Instance.h"
#include "v8xml/SerializerV2.h"
#include "v8xml/XmlElement.h"
#include "util/ContentId.h"
#include "util/Name.h"
#include <boost/weak_ptr.hpp>
#include <cstring>
#include "reflection/reflection.h"
#include <G3D/Vector3.h>
#include <G3D/CoordinateFrame.h>
#include <G3D/Color3.h>
#include <G3D/ReferenceCount.h>

template bool RBX::Reflection::Value::isType<RBX::ContentId>(void)const;
