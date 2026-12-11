// =============================================================================
// AutoRecover_0068bf80.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0068bf80.cpp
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

namespace Ogre
{
class __declspec(dllimport) Viewport {
public:
    bool getShadowsEnabled() const;
};
}

// INFERRED: the argument is a struct pointer with a 16-bit count at offset 4.
struct fn_0068bf80_Arg {
    int unk0;
    unsigned short count;
};

// INFERRED: the class is unknown, so its fields are accessed by raw byte offset.
struct fn_0068bf80_Self;

typedef bool (__thiscall *fn_0068bf80_VFn)(void*);

extern "C" bool __fastcall fn_0068bf80(fn_0068bf80_Self* self, int unusedEdx, const fn_0068bf80_Arg* arg)
{
    char* base = reinterpret_cast<char*>(self);

    if (*(base + 0x8b82) == 0) {
        Ogre::Viewport* vp = *reinterpret_cast<Ogre::Viewport**>(base + 0xbc);
        if (vp->getShadowsEnabled()) {
            void** vtbl = *reinterpret_cast<void***>(base);
            fn_0068bf80_VFn fn = reinterpret_cast<fn_0068bf80_VFn>(vtbl[0x2f0 / 4]);
            int mode;
            bool hit = false;
            if (fn(self)) {
                mode = *reinterpret_cast<int*>(base + 0x8a54);
                if (mode == 2)
                    hit = true;
            }
            if (!hit) {
                mode = *reinterpret_cast<int*>(base + 0x8a54);
                if (mode == 1 || *(base + 0x8b81) != 0)
                    hit = true;
            }
            if (hit) {
                if (arg->count > 0)
                    return false;
            }
        }
    }
    return true;
}
