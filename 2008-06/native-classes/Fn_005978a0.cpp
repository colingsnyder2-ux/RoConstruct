// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS /fp:fast
// 005978a0 protected: __thiscall RBX::Reflection::TypedPropertyDescriptor<class RBX::TextureId>::TypedPropertyDescriptor<class RBX::TextureId>(class RBX::Reflection::ClassDescriptor &,char const *,char const *,class std::auto_ptr<class RBX::Reflection::TypedPropertyDescriptor<class RBX::TextureId>::GetSet>,enum RBX::Reflection::PropertyDescriptor::Functionality) as its own unit (template mode, extract_fn.py; includes from LuaBridge2008Instance.cpp), no afx prelude.
#include <vector>
#include <string>
#include <memory>
#include <map>
#include <set>
#include <algorithm>
#include <boost/shared_ptr.hpp>
#include <boost/any.hpp>
#include "reflection/object.h"
#include "reflection/property.h"
#include "util/TextureId.h"

template RBX::Reflection::TypedPropertyDescriptor<RBX::TextureId>::TypedPropertyDescriptor<RBX::TextureId>(RBX::Reflection::ClassDescriptor &,char const *,char const *,std::auto_ptr<RBX::Reflection::TypedPropertyDescriptor<RBX::TextureId>::GetSet>,RBX::Reflection::PropertyDescriptor::Functionality);
