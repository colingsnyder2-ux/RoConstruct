// native-flags: /O2 /Ob0 /Oy /GF /GS- /EHsc /MD
// Z3: XmlNameValuePair(const Name&, const char*) 0058c920 (new std::string(text) at +8, valueType STRING). Inline in v8xml/XmlElement.h;
// forced out of line by a never-inlined call site.
#include "v8xml/XmlElement.h"
#include "util/Name.h"
__declspec(noinline) void* z3_use_0058c920(const RBX::Name& n, const char* s) { return new XmlNameValuePair(n, s); }
