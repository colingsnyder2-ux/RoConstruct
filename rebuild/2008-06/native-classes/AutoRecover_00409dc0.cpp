// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include <stdexcept>
#include <string>

namespace RBX {
namespace RenderNew {

// INFERRED: original `what` slot is std::runtime_error's (add ecx,0xc; jmp) and the
// destructor is inlined, so the class only forwards the string to std::runtime_error.
class BadConversion : public std::runtime_error
{
public:
    explicit BadConversion(const std::string& s) : std::runtime_error(s) {}
};

// INFERRED: a helper that instantiates the class so the vtable and the
// vector deleting destructor are emitted in this translation unit.
BadConversion* makeBadConversion(const std::string& m)
{
    return new BadConversion(m);
}

} // namespace RenderNew
} // namespace RBX
