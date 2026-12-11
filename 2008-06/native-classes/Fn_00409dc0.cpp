// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// 00409dc0 hand-written: RenderNew::BadConversion vector deleting destructor, emitted by a throw site that instantiates the vtable
// roc-sym: ??_GBadConversion@RenderNew@RBX@@UAEPAXI@Z
#include <string>
#include <stdexcept>

namespace RBX {
namespace RenderNew {

// Layout and base from RenderLib/TextureProxy2008.h (RTTI 00874b34 -> std::runtime_error).
class BadConversion : public std::runtime_error
{
public:
    BadConversion(const std::string& s) : std::runtime_error(s) {}
};

void throwBadConversion(const std::string& s)   // INFERRED: the original throw site (stringify 007adbe0) emits the vtable
{
    throw BadConversion(s);
}

} // namespace RenderNew
} // namespace RBX
