// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS /fp:fast /I{headers}/variants/find-descriptor-loop
// hand-written (overlay header find-descriptor-loop)
// 0061ba10 public: class std::_Vector_const_iterator<class RBX::Reflection::PropertyDescriptor *,class std::allocator<class RBX::Reflection::PropertyDescriptor *> > __thiscall RBX::Reflection::MemberDescriptorContainer<class RBX::Reflection::PropertyDescriptor>::findDescriptor(class RBX::Name const &)const  as its own unit (template mode, extract_fn.py; includes from LuaBridge2008Instance.cpp), no afx prelude.
#include <vector>
#include <string>
#include <memory>
#include <map>
#include <set>
#include <algorithm>
#include <boost/shared_ptr.hpp>
#include <boost/any.hpp>
#include "reflection/member.h"
#include "reflection/property.h"
#include "util/Name.h"

template std::_Vector_const_iterator<RBX::Reflection::PropertyDescriptor *,std::allocator<RBX::Reflection::PropertyDescriptor *> > RBX::Reflection::MemberDescriptorContainer<RBX::Reflection::PropertyDescriptor>::findDescriptor(RBX::Name const &)const;
