// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// 0042d200 hand-written: RBX::Reflection::Value::Value<float>(const float&) instantiation (template mode).
#include <vector>
#include <string>
#include <memory>
#include <map>
#include <set>
#include <algorithm>
#include <boost/shared_ptr.hpp>
#include <boost/any.hpp>
#include "reflection/type.h"

template RBX::Reflection::Value::Value(const float&);
