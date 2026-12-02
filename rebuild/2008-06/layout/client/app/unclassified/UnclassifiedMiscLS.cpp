// =============================================================================
// AutoRecover_0067f7f0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0067f7f0.cpp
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

// INFERRED: Ogre headers not locatable by include path; minimal dllimport declarations
// give the same import symbol ?setBackgroundColour@Viewport@Ogre@@QAEXABVColourValue@2@@Z.
namespace Ogre
{
class ColourValue {
public:
    float r, g, b, a;
    ColourValue(float r_, float g_, float b_, float a_) : r(r_), g(g_), b(b_), a(a_) {}
};
class __declspec(dllimport) Viewport {
public:
    void setBackgroundColour(const ColourValue& colour);
};
}

// INFERRED: arg types are opaque; only the offsets used by the disassembly are modelled.
struct FnColorSrc { char pad[0xc]; float r, g, b; };
struct FnViewTarget { char pad[0x10]; Ogre::Viewport* viewport; };
struct FnSelf { char pad[0xb8]; char enabled; };

extern "C" int __fastcall fn_0067f230(void* self, int unusedEdx, int a1, int a2);
extern "C" int __fastcall fn_0067f550(void* self, int unusedEdx, int a1, int a2);

extern "C" void __fastcall fn_0067f7f0(FnSelf* self, int unusedEdx, FnViewTarget* target, FnColorSrc* src)
{
    Ogre::ColourValue c(src->r, src->g, src->b, 1.0f);
    target->viewport->setBackgroundColour(c);
    if (self->enabled) {
        fn_0067f230(self, 0, (int)target, (int)src);
        fn_0067f550(self, 0, (int)target, (int)src);
    }
}
