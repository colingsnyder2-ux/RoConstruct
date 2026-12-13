// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// 004175d0 hand-written: RBX::Reflection::Value::Value<std::string>(const std::string&) instantiation (template mode).
#include <vector>
#include <string>
#include <memory>
#include <map>
#include <set>
#include <algorithm>
#include <boost/shared_ptr.hpp>
#include <boost/any.hpp>
#include "reflection/type.h"

template RBX::Reflection::Value::Value(const std::string&);
