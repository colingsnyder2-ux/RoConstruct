// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast /DNDEBUG /D_MBCS /I{headers}-parent
// 0063b260 public: virtual void __thiscall RBX::Reflection::BoundProp<double,1>::BoundPropGetSet<class RBX::Value<double,&char * RBX::sDoubleValue> >::setValue(class RBX::Reflection::DescribedBase *,double const &)const  as its own unit (template mode, extract_fn.py; includes from StopgapLuaPush2008.cpp), no afx prelude.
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

template void RBX::Reflection::BoundProp<double,1>::BoundPropGetSet<RBX::Value<double,RBX::sDoubleValue> >::setValue(RBX::Reflection::DescribedBase *,double const &)const;
