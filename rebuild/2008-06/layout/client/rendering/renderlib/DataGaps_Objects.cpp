// =============================================================================
// DataGaps_Objects.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/renderlib/DataGaps_Objects.cpp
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
#include <G3D/CoordinateFrame.h>
#include <G3D/VAR.h>

extern "C" { char raw_g_0097dad4[sizeof(std::string)]; }
#pragma comment(linker, "/alternatename:?g_0097dad4@@3V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@A=_raw_g_0097dad4")
extern "C" { char raw_g_0097da68[sizeof(std::string)]; }
#pragma comment(linker, "/alternatename:?g_0097da68@@3V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@A=_raw_g_0097da68")
extern "C" { char raw_g_0097daa0[sizeof(std::string)]; }
#pragma comment(linker, "/alternatename:?g_0097daa0@@3V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@A=_raw_g_0097daa0")
extern "C" { char raw_g_0097f3b4[sizeof(std::string)]; }
#pragma comment(linker, "/alternatename:?g_0097f3b4@@3V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@A=_raw_g_0097f3b4")
extern "C" { char raw_g_0097386c[sizeof(G3D::CoordinateFrame)]; }
#pragma comment(linker, "/alternatename:?g_0097386c@@3VCoordinateFrame@G3D@@A=_raw_g_0097386c")
extern "C" { char raw_g_973908[sizeof(G3D::VAR)]; }
#pragma comment(linker, "/alternatename:?g_973908@@3VVAR@G3D@@A=_raw_g_973908")
extern "C" { char raw_g_973960[sizeof(G3D::VAR)]; }
#pragma comment(linker, "/alternatename:?g_973960@@3VVAR@G3D@@A=_raw_g_973960")
extern "C" { char raw_g_973940[sizeof(G3D::VAR)]; }
#pragma comment(linker, "/alternatename:?g_973940@@3VVAR@G3D@@A=_raw_g_973940")
extern "C" { char raw_g_9738d0[sizeof(G3D::VAR)]; }
#pragma comment(linker, "/alternatename:?g_9738d0@@3VVAR@G3D@@A=_raw_g_9738d0")
