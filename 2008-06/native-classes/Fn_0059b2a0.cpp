// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast /DNDEBUG /D_MBCS /I{headers}/part-embedded /I{headers}/engine-world
// 0059b2a0 public: virtual bool __thiscall RBX::Reflection::TypedPropertyDescriptor<class G3D::Vector3>::equalValues(class RBX::Reflection::DescribedBase const *,class RBX::Reflection::DescribedBase const *)const  as its own unit (template mode, extract_fn.py; includes from PartInstanceProperties.cpp), no afx prelude.
#include <vector>
#include <string>
#include <memory>
#include <map>
#include <set>
#include <algorithm>
#include <boost/shared_ptr.hpp>
#include <boost/any.hpp>
#include "axis-vector-negation/G3D/Vector3.h"
#include "reflection/object.h"
#include "reflection/property.h"

template bool RBX::Reflection::TypedPropertyDescriptor<G3D::Vector3>::equalValues(RBX::Reflection::DescribedBase const *,RBX::Reflection::DescribedBase const *)const;
