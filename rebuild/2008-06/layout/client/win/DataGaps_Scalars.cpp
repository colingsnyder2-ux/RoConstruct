// =============================================================================
// DataGaps_Scalars.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/DataGaps_Scalars.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <windows.h>
struct Mat4 { float m[16]; };
struct Q2Global9336b0 { void forward(int); };

// real name: RBX CXTPReportDataAllocatorData::ms_dwRefs (0x97e10c, .bss) - alias needed if renamed
volatile long g_0097e10c = 0;
// 0x97273c .bss
extern "C" long g_registryOnceFlag = 0;
// 0x96df6c .bss (real name: ATL throttleCriticalSection local static, a CCriticalSection)
CRITICAL_SECTION g_viewCs;
// 0x9336b0 holds a vtable-ish reloc pointer in the exe; zero here (no reloc data)
Q2Global9336b0 g_q2_9336b0;
// 0x942850 .data identity matrix
Mat4 g_identity = {{1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1}};
// .rdata 0x81cd1c ColourValue::White
extern const float g_white[4] = {1.0f,1.0f,1.0f,1.0f};
// .rdata 0x84d750 particle script text
extern const char g_0084d750[] = "sparkle/sparkle1\n{\n\tquota\t40\n\tmaterial\tsparkle/sparkleMatl\n\tparticle_width\t1\n\tparticle_height\t1\n\tcull_each\tfalse\n\trenderer\tbillboard\n\tsorted\tfalse\n\tlocal_space\tfalse\n\titeration_interval\t0\n\tnonvisible_update_timeout\t0\n\tbillboard_type\tpoint\n\tbillboard_origin\tcenter\n\tbillboard_rotation_type\tvertex\n\tcommon_up_vector\t0 1 0\n\tpoint_rendering\tfalse\n\taccurate_facing\tfalse\n\n\temitter Point\n\t{\n\t\tangle\t180\n\t\tcolour\t0.3 0.3 0.3 .6\n\t\tcolour_range_start\t0.25 0.25 0.25 1\n\t\tcolour_range_end\t0.5 0.5 0.5 1\n\t\tdirection\t0 -1 0\n\t\temission_rate\t160\n\t\tposition\t0 0 0\n\t\tvelocity_min\t5\n\t\tvelocity_max\t10\n\t\tduration\t.2\n\t\ttime_to_live\t1\n\t}\n\n\taffector Rotator\n\t{\n\t\trotation_speed_range_end 360\n\t\trotation_range_start 0\n\t\trotation_range_end   360\n\t}\n\n}\n";
