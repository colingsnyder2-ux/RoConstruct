// =============================================================================
// StopgapFmodFallback.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/StopgapFmodFallback.cpp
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

enum FMOD_RESULT { FMOD_OK = 0 };
static FMOD_RESULT __stdcall fmodSet3DSettingsNoop(void*, float, float, float) { return FMOD_OK; }
static FMOD_RESULT __stdcall fmodSetUserDataNoop(void*, void*) { return FMOD_OK; }
extern "C" void* fmod_slot_set3D = (void*)&fmodSet3DSettingsNoop;
extern "C" void* fmod_slot_setUserData = (void*)&fmodSetUserDataNoop;
#pragma comment(linker, "/alternatename:__imp_?set3DSettings@System@FMOD@@QAG?AW4FMOD_RESULT@@MMM@Z=_fmod_slot_set3D")
#pragma comment(linker, "/alternatename:__imp_?setUserData@Channel@FMOD@@QAG?AW4FMOD_RESULT@@PAX@Z=_fmod_slot_setUserData")
#pragma comment(linker, "/alternatename:__imp__FMOD_Channel_SetUserData@8=_fmod_slot_setUserData")
