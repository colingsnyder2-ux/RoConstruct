// =============================================================================
// Glg3dcppMisc.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/g3d/glg3dcpp/Glg3dcppMisc.cpp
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

#include <string>
#include <stdlib.h>

// INFERRED: checked-iterator layout {container, ptr}; container -4 means "no check" sentinel.
struct StrIter {
    const std::string* cont;
    const char* ptr;
};

struct StrPeek : std::string {
    const char* peek() const { return _Myptr(); }
};

extern "C" const char* __fastcall fn_0046f940(StrIter* self, int unusedEdx)
{
    if (self->cont != (const std::string*)-4) {
        if (self->cont == 0)
            _invalid_parameter_noinfo();
        if (self->ptr >= static_cast<const StrPeek*>(self->cont)->peek() + self->cont->size())
            _invalid_parameter_noinfo();
    }
    return self->ptr;
}

// INFERRED: global G3D::Table<std::string,int> instance at 0x9336b0; symbol name is a placeholder.
extern "C" char dat_009336b0[];

// G3D::Table<std::string,int>::containsKey (__thiscall, one stack arg, callee pops)
extern "C" bool __fastcall fn_00470600(void* self, int unusedEdx, const void* key);

extern "C" bool fn_00471060(const void* key)
{
    return fn_00470600(dat_009336b0, 0, key);
}

#include <cstdlib>

// INFERRED: no native headers were provided, so the GL imports and the minimal
// G3D::Texture layout are declared locally from the disassembly offsets.
extern "C" {
__declspec(dllimport) void __stdcall glPushAttrib(unsigned mask);
__declspec(dllimport) void __stdcall glPushClientAttrib(unsigned mask);
__declspec(dllimport) void __stdcall glPopAttrib(void);
__declspec(dllimport) void __stdcall glPopClientAttrib(void);
__declspec(dllimport) void __stdcall glReadBuffer(unsigned mode);
__declspec(dllimport) void __stdcall glEnable(unsigned cap);
__declspec(dllimport) void __stdcall glDisable(unsigned cap);
__declspec(dllimport) void __stdcall glBindTexture(unsigned target, unsigned tex);
__declspec(dllimport) unsigned __stdcall glGetError(void);
__declspec(dllimport) void __stdcall glGetDoublev(unsigned pname, double* v);
__declspec(dllimport) void __stdcall glCopyTexImage2D(unsigned target, int level, unsigned fmt,
                                                      int x, int y, int w, int h, int border);

extern int fn_00483a00(int a1);
extern int fn_00472f10(int a1);

// INFERRED: globals (by original address)
extern bool g_00096ee7e;                         // 0x96ee7e: multitexture supported
extern void(__stdcall* g_0096f804)(unsigned);    // 0x96f804: glActiveTextureARB
extern unsigned g_0096ef44;                      // 0x96ef44: texture memory counter
extern bool g_0096efac;                          // 0x96efac: ignore-always flag
extern bool(__cdecl* g_0094278c)(const char*, const std::string&, const char*, int, bool*, bool); // assert handler
}

namespace G3D {
namespace _internal {
void _releaseInputGrab_();
void _restoreInputGrab_();
}
unsigned getCurrentBuffer(bool useBackBuffer);
void glDisableAllTextures();

class Texture {
public:
    unsigned sizeInMemory() const;
    char pad0[0x0c];
    unsigned textureID;      // 0x0c
    char pad1[0x10];
    char sub20[0x38];        // 0x20
    int dimension;           // 0x58
    char pad2[4];
    struct Fmt { char p[0x14]; unsigned openGLFormat; }* format; // 0x60
    int w;                   // 0x64
    int h;                   // 0x68
    int d;                   // 0x6c
    bool dirty;              // 0x70
};
}

// INFERRED: iRound (original used fistp)
static inline int iRoundD(double x) { return (int)(x + 0.5); }

extern "C" void __fastcall fn_004739f0(G3D::Texture* self, int unusedEdx, const float* rect, bool useBackBuffer)
{
    glPushAttrib(0xfffff);
    glPushClientAttrib((unsigned)-1);
    if (g_00096ee7e) g_0096f804(0x84c0);

    glReadBuffer(G3D::getCurrentBuffer(useBackBuffer));

    g_0096ef44 -= self->sizeInMemory();

    self->w = (int)(rect[2] - rect[0]);
    self->h = (int)(rect[3] - rect[1]);
    self->d = 1;

    if (g_00096ee7e) g_0096f804(0x84c0);
    G3D::glDisableAllTextures();

    unsigned target;
    switch (self->dimension) {
    case 4:
        target = 0x84f5;
        break;
    case 5:
    case 7:
        target = 0x8513;
        break;
    default:
        target = 0xde1;
        break;
    }

    glEnable(target);
    glBindTexture(target, self->textureID);
    unsigned e = glGetError();

    if (!g_0096efac && e != 0) {
        G3D::_internal::_releaseInputGrab_();
        if (g_0094278c) {
            std::string msg = std::string("Error encountered during glBindTexture: ")
                              + (const char*)fn_00483a00((int)e);
            bool r = g_0094278c("e == GL_NONE", msg, ".\\glg3dcpp\\Texture.cpp", 0x51c,
                                &g_0096efac, true);
            if (r) {
                exit(-1);
            }
        }
        G3D::_internal::_restoreInputGrab_();
    }

    double vp[4];
    glGetDoublev(0xba2, vp);
    double vh = vp[3];

    int h = iRoundD(rect[3] - rect[1]);
    int w = iRoundD(rect[2] - rect[0]);
    int y = iRoundD(vh - (double)rect[3]);
    int x = iRoundD(rect[0]);

    glCopyTexImage2D(target, 0, self->format->openGLFormat, x, y, w, h, 0);

    fn_00472f10((int)(self->sub20));

    glDisable(target);
    self->dirty = true;
    glPopClientAttrib();
    glPopAttrib();

    g_0096ef44 += self->sizeInMemory();
}

// INFERRED: no class headers were available, so the minimal G3D types needed
// for this member are reconstructed here, with offsets taken from the disassembly.
namespace G3D {

class Texture;

namespace _internal {
    void _releaseInputGrab_();
    void _restoreInputGrab_();
}

// INFERRED: assertion handler function pointer at 0x0094278c
typedef bool (__cdecl *AssertHook)(const char* expr, const std::string& msg,
                                   const char* file, int line,
                                   bool& ignoreAlways, bool useGui);
extern AssertHook g_0094278c;

class System {
public:
    static void free(void* p);
};

template <class T>
class ReferenceCountedPointer {
    T* m_p;
};

class TextureManager {
public:
    class TextureArgs {
    public:
        virtual unsigned int hashCode() const;
        std::string filename;   // +4
        int a;                  // +0x20
        int b;                  // +0x24
        int c;                  // +0x28
        int d;                  // +0x2c
        double e;               // +0x30
    };
};

template <class Key, class Value>
class Table {
public:
    struct Entry {
        Key key;
        Value value;
        ~Entry();   // out of line (0x45b640)
    };

    struct Node {
        unsigned int hashCode;
        Entry entry;
        Node* next;
    };

    unsigned int m_unk0;
    unsigned int _size;
    Node** bucket;
    unsigned int numBuckets;

    void remove(const Key& key);
};

#define G3D_ASSERTM_LOCAL(flag, cond, exprText, msgText, line, exitFlag) \
    if (!(flag) && !(cond)) { \
        _internal::_releaseInputGrab_(); \
        bool doExit = false; \
        if (g_0094278c != 0) { \
            std::string m(msgText); \
            doExit = g_0094278c(exprText, m, \
                "d:\\Roblox\\Releases\\2008.06.17\\Client\\Rendering\\g3d\\include\\G3D/Table.h", \
                line, flag, true); \
        } \
        if (doExit) { exit(-1); } \
        _internal::_restoreInputGrab_(); \
    }

template <class Key, class Value>
void Table<Key, Value>::remove(const Key& key)
{
    unsigned int code = key.hashCode();
    unsigned int b = code % numBuckets;

    Node* n = bucket[b];
    Node* previous = 0;

    static bool ignoreFlag1 = false;
    G3D_ASSERTM_LOCAL(ignoreFlag1, n != 0, "n != NULL",
                      "Tried to remove a key that was not in the table.", 0x215, 0);

    do {
        if (code == n->hashCode &&
            n->entry.key.a == key.a &&
            n->entry.key.b == key.b &&
            n->entry.key.c == key.c &&
            n->entry.key.filename == key.filename &&
            n->entry.key.d == key.d &&
            n->entry.key.e == key.e) {

            Node* next = n->next;
            if (previous == 0) {
                bucket[b] = next;
            } else {
                previous->next = next;
            }
            n->entry.~Entry();
            System::free(n);
            --_size;
            return;
        }
        previous = n;
        n = n->next;
    } while (n != 0);

    static bool ignoreFlag2 = false;
    G3D_ASSERTM_LOCAL(ignoreFlag2, false, "false",
                      "Tried to remove a key that was not in the table.", 0x22d, 0);
}

template void Table<TextureManager::TextureArgs,
                    ReferenceCountedPointer<Texture> >::remove(const TextureManager::TextureArgs&);

} // namespace G3D
