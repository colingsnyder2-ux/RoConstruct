// =============================================================================
// Vector3__AutoRecover_004e6bc0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/rendering/g3d/g3dcpp/Vector3__AutoRecover_004e6bc0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: the target is __stdcall with 1 argument (ret 4). It never sets ecx, so ecx
extern "C" void __cdecl fn_004e68b0(); // PartChunk::invalidateMaterial
extern "C" void __cdecl fn_004e6740(); // PartChunk::invalidateMesh

// INFERRED: the compared values are addresses of unknown globals (likely property descriptors).
extern "C" char g_0097b57c;
extern "C" char g_00975f14;
extern "C" char g_00975ef8;
extern "C" char g_00975f30;
extern "C" char g_00975f68;
extern "C" char g_00975f4c;

extern "C" void __stdcall fn_004e6bc0(const void* type)
{
    if (type == &g_0097b57c)
        goto call_6740;
    if (type == &g_00975f14)
        goto call_68b0;
    if (type == &g_00975ef8)
        goto call_68b0;
    if (type == &g_00975f30)
        goto call_68b0;
    if (type == &g_00975f68)
        goto call_6740;
    if (type == &g_00975f4c)
        goto call_6740;
    return;

call_68b0:
    fn_004e68b0();
    return;

call_6740:
    fn_004e6740();
    return;
}
