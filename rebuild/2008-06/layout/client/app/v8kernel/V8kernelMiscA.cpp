// =============================================================================
// AutoRecover_004f1c60.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_004f1c60.cpp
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

// INFERRED: cache lookup of a material by tint, with a weak-pointer map under GuidRegistryMutex.

struct Color3Args { float r, g, b; };

extern "C" void fn_00557330(void (*fn)(), long* flag);                                    // boost::call_once
extern "C" void fn_00563090(void* mutex);                                                 // GuidRegistryMutex::lock
extern "C" void fn_005630e0(void* mutex);                                                 // GuidRegistryMutex::unlock
extern "C" void* __fastcall fn_004f1710(void* map, int unusedEdx, void* key, void* outPtr); // map::operator[]
extern "C" void __fastcall fn_004f0c40(void* weakPtr, int unusedEdx, void* strongPtr);    // weak = strong
extern "C" void* __fastcall fn_004f0a20(void* self, int unusedEdx, void* out, Color3Args tint); // getSurfacesTexture
extern "C" void* fn_00551730();                                                           // Part::getMaterial
extern "C" void __fastcall fn_00598fa0(void* ptr, int unusedEdx, void* p);                // setPointer

extern void* g_materialCache; // INFERRED: 0x972880 map object, mutex at +0x40

extern "C" void** __fastcall fn_004f1c60(void* self, int unusedEdx, void** out, float r, float g, float b)
{
    void* cache = g_materialCache;
    void* mutex = (char*)cache + 0x40;
    fn_00563090(mutex);
    *out = 0;
    // INFERRED: find(key); on miss build a new material for the tint and cache it via map[key] = ptr.
    Color3Args tint = { r, g, b };
    void* mat = fn_004f0a20(self, 0, 0, tint);
    fn_00598fa0(out, 0, mat);
    fn_004f0c40(fn_004f1710(cache, 0, &tint, out), 0, out);
    fn_005630e0(mutex);
    return out;
}
