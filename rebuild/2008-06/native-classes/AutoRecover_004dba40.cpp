// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS
extern "C" char g_00826df8[];   // INFERRED: unnamed global at 0x00826df8 in the original

// INFERRED: layout of the target object; only the first dword (vtable-like tag) and the pair at +8 are touched.
struct Local_004dba40 {
    int tag;
    int pad;
    int v[2];
};

// INFERRED: real callee is RBX::StringConverter<G3D::CoordinateFrame>::convertToValue; one stack arg per the disassembly.
#include <string>
namespace G3D { class CoordinateFrame; }
namespace RBX {
template<typename T> class StringConverter;
template<>
class StringConverter<G3D::CoordinateFrame> {
public:
    static bool convertToValue(const std::string& text, G3D::CoordinateFrame& value); // 0060a2f0 (body AutoRecover_0060a2f0.cpp: always false)
};
}

extern "C" Local_004dba40* __fastcall fn_004dba40(Local_004dba40* self, int unusedEdx, int a, int b, int c)
{
    int local[2];
    local[0] = a;
    local[1] = b;
    *(int*)self = 0;
    if (!RBX::StringConverter<G3D::CoordinateFrame>::convertToValue(*reinterpret_cast<const std::string*>(local), *reinterpret_cast<G3D::CoordinateFrame*>(local))) { // 0060a2f0
        int* p = (int*)((char*)self + 8);
        if (p) {
            p[0] = local[0];
            p[1] = local[1];
        }
        *(int*)self = ((int)&g_00826df8);
        return self;
    }
    *(int*)self = 0;
    return self;
}
