// Browser copy of native-classes/NameCompare.cpp: result clamped to -1/0/1 (Guid::compare, Guid::Data ordering and
// Reflection descriptor ordering compare against -1/1 as MSVC std::string::compare returns).
#include "util/Name.h"

static inline bool isNullName(const RBX::Name* name)
{
    return !name || name == &RBX::Name::getNullName();
}

int RBX::Name::compare(Name& first, Name& second)
{
    if (isNullName(&first)) return isNullName(&second) ? 0 : -1;
    if (isNullName(&second)) return isNullName(&first) ? 0 : 1;
    if (&first == &second) return 0;
    int order = first.toString().compare(second.toString());
    return order < 0 ? -1 : order > 0 ? 1 : 0;   // browser fix: callers test == -1 (MSVC compare); libc++ returns the byte difference
}
