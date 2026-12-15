// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /I{headers} /I{headers}/../../../tools/rbxgs/Client/App/include
// INFERRED: sub_00657c40 (placeholder name for 00657c40 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)
#include "util/Name.h"

namespace RBX {
namespace LDraw2Lua {
std::string resolveMapPath(const char* path);
}

static __declspec(noinline) std::string sub_00657c40()
{
    return LDraw2Lua::resolveMapPath("Fonts\\safechat.xml");
}

void use(const char* path);

void loadSafeChat()
{
    std::string path = sub_00657c40();
    use(path.c_str());
}
}
