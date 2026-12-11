// =============================================================================
// AutoRecover_007f4630.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_007f4630.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <stdlib.h>

namespace G3D { class Color3; }

namespace RBX
{
    // INFERRED: a virtual base makes PartInstance pointer-to-members 12 bytes
    // {code, this-adjust, vbtable index}, matching the three-dword argument blocks.
    class PartInstanceVBase {};

    class PartInstance : public virtual PartInstanceVBase
    {
    public:
        // INFERRED: getter at 0x00598bf0, setter at 0x0059e3d0
        const G3D::Color3& getColor() const;
        void setColor3(const G3D::Color3& c); // exe name ?setColor3@PartInstance@RBX@@QAEXABVColor3@G3D@@@Z (0059e3d0)
    };
}

typedef const G3D::Color3& (RBX::PartInstance::*ColorGetter)() const;
typedef void (RBX::PartInstance::*ColorSetter)(const G3D::Color3&);

// PropDescriptor<PartInstance,Color3> constructor (thiscall)
extern "C" int __fastcall fn_0059ca00(void* self, int unusedEdx,
                                      const char* name, const char* category,
                                      ColorGetter getter, ColorSetter setter,
                                      int flags);

// INFERRED: the static prop_Color object lives at 0x0097610c
extern "C" char g_0097610c[];

// INFERRED: atexit destructor stub for prop_Color
extern "C" void fn_007fde10(void);

// INFERRED: the mangled dynamic-initializer name cannot be written in C++; using fn_<addr> convention
extern "C" void fn_007f4630(void)
{
    fn_0059ca00(g_0097610c, 0,
                "Color", "Appearance",
                &RBX::PartInstance::getColor, &RBX::PartInstance::setColor3,
                0);
    atexit(fn_007fde10);
}
