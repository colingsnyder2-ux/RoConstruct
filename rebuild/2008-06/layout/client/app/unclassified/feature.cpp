// =============================================================================
// AutoRecover_0060c180.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0060c180.cpp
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

extern "C" char g_0060b840[];   // INFERRED: unnamed global at 0x0060b840 in the original
extern "C" char g_0097bda8[];   // INFERRED: unnamed global at 0x0097bda8 in the original
// INFERRED: structure copied from the server-verified analog; helper names mapped to fn_ addresses.
#include <new>

extern "C" void __cdecl fn_00557330(void (__cdecl *)(), void *);
extern "C" void *__cdecl fn_0060b7e0();
extern "C" void *__cdecl fn_005c0940();
extern "C" void __cdecl destroyObject(void *);

struct Owner {
    void *pointer;

    Owner(void *);
    ~Owner();
    void *release();
};

inline Owner::Owner(void *value) : pointer(value)
{
}

inline Owner::~Owner()
{
    if (pointer)
        destroyObject(pointer);
}

inline void *Owner::release()
{
    void *result = pointer;
    pointer = 0;
    return result;
}

// INFERRED: getset helper returning an owning accessor
Owner __cdecl fn_0060aa20(
    unsigned long, unsigned long, unsigned long, unsigned long);

struct Local_0060c180;
extern "C" void *__fastcall fn_0056c650(void *self, int unusedEdx, void *, void *,
                                        const char *, const char *, unsigned long);

struct Local_0060c180Base {
    virtual ~Local_0060c180Base();
    unsigned long data[5];

    __forceinline Local_0060c180Base(void *settings, void *type, const char *name,
                       const char *category, unsigned long flags)
    {
        fn_0056c650(this, 0, settings, type, name, category, flags);
    }
};

struct Local_0060c180Enum : Local_0060c180Base {
    void *enumType;

    __forceinline Local_0060c180Enum(void *settings, void *type, const char *name,
                       const char *category, unsigned long flags)
        : Local_0060c180Base(settings, type, name, category, flags),
          enumType(type)
    {
    }
    ~Local_0060c180Enum();
};

struct Local_0060c180 : Local_0060c180Enum {
    Owner accessor;
    void *cachedEnum;

    __forceinline Local_0060c180(const char *, const char *,
                   unsigned long, unsigned long, unsigned long, unsigned long,
                   unsigned long);
    virtual ~Local_0060c180();
};

__forceinline Local_0060c180::Local_0060c180(const char *name, const char *category,
                               unsigned long a, unsigned long b,
                               unsigned long c, unsigned long d, unsigned long flags)
    : Local_0060c180Enum(
          fn_005c0940(),
          (fn_00557330(
               reinterpret_cast<void (__cdecl *)()>(((int)&g_0060b840)),
               reinterpret_cast<void *>(((int)&g_0097bda8))),
           fn_0060b7e0()),
          name, category, flags),
      accessor(fn_0060aa20(a, b, c, d).release())
{
    fn_00557330(
        reinterpret_cast<void (__cdecl *)()>(((int)&g_0060b840)),
        reinterpret_cast<void *>(((int)&g_0097bda8)));
    cachedEnum = fn_0060b7e0();
}

extern "C" Local_0060c180 *__fastcall fn_0060c180(Local_0060c180 *self, int unusedEdx,
                                                  const char *name, const char *category,
                                                  unsigned long a, unsigned long b,
                                                  unsigned long c, unsigned long d,
                                                  unsigned long flags)
{
    return new (self) Local_0060c180(name, category, a, b, c, d, flags);
}
