// =============================================================================
// roblox__AutoRecover_0049ecf0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/win/roblox__AutoRecover_0049ecf0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <string>

extern std::string g_00970b88; // INFERRED: global version string at 0x970b88 (std::string, assigned via MSVCP90 operator=(const char*))

extern "C" void fn_0049eb30();
extern "C" void fn_0049eba0();
extern "C" void fn_00491360();
extern "C" void fn_0049a8a0();
extern "C" void fn_0049ec10();
extern "C" void fn_0049ec80();
extern "C" void fn_0049e890();

void __cdecl nativeSetVersion(const char* version)
{
    g_00970b88 = version;
    fn_0049eb30();
    fn_0049eba0();
    fn_00491360();
    fn_0049a8a0();
    fn_0049ec10();
    fn_0049ec80();
    fn_0049e890();
}
