// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS /I{headers}/../../../tools/openrbx/Client/fmod/api/inc /I{headers}/equal-ab
// hand-written: 005861f0 TypedPropertyDescriptor<TextureId>::equalValues as its own unit (template mode); equal-ab overlay = property.h with getValue(a) == getValue(b)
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

template bool RBX::Reflection::TypedPropertyDescriptor<RBX::TextureId>::equalValues(RBX::Reflection::DescribedBase const *,RBX::Reflection::DescribedBase const *)const;
