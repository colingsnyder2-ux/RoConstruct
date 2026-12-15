// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS

namespace Ogre {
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
// INFERRED: vtable slot 0xbc (offset 0x2f0) is a bool virtual; earlier slots are unknown padding.
#define P4(n) virtual void n##a(); virtual void n##b(); virtual void n##c(); virtual void n##d();
#define P16(n) P4(n##0) P4(n##1) P4(n##2) P4(n##3)
struct fn_0068bf80_Self {
    P16(a) P16(b) P16(c) P16(d) P16(e) P16(f) P16(g) P16(h) P16(i) P16(j) P16(k)
    P4(l0) P4(l1) P4(l2)
    virtual bool probe();
};

extern "C" bool __fastcall fn_0068bf80(fn_0068bf80_Self* self, int unusedEdx, const fn_0068bf80_Arg* arg)
{
    char* base = reinterpret_cast<char*>(self);

    if (*(base + 0x8b82) == 0) {
        Ogre::Viewport* vp = *reinterpret_cast<Ogre::Viewport**>(base + 0xbc);
        if (vp->getShadowsEnabled()) {
            int mode;
            bool hit = false;
            if (self->probe()) {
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
