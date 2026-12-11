// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNATIVE_DEBUGSETTINGS_PENDING /GS- /I{headers}/equal-ab
// hand-written: 00443490 TypedPropertyDescriptor<std::string>::equalValues as its own unit (template mode); equal-ab overlay = property.h with getValue(a) == getValue(b)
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

template bool RBX::Reflection::TypedPropertyDescriptor<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >::equalValues(RBX::Reflection::DescribedBase const *,RBX::Reflection::DescribedBase const *)const;
