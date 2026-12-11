// =============================================================================
// DataInit_Typed.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/DataInit_Typed.cpp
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

#include <windows.h>

// type_info vftable (exe 0x850180, defined by the CRT in our link) - symbol alias, address-of used as the vptr
extern "C" const char vt_type_info[];
#pragma comment(linker, "/alternatename:_vt_type_info=??_7type_info@@6B@")
template<int N> struct TD { const void* vptr; void* spare; char name[N]; };
#define TYPEDESC(sym, s) extern "C" TD<sizeof(s)> sym = { vt_type_info, 0, s };

TYPEDESC(g_00944430, ".?AV?$bind_t@XP6AXW4RequestResult@ContentProvider@RBX@@PAV?$basic_istream@DU?$char_traits@D@std@@@std@@V?$function@$$A6AXW4RequestResult@ContentProvider@RBX@@V?$shared_ptr@V?$vector@V?$shared_ptr@VInstance@RBX@@@boost@@V?$allocator@V?$shared_ptr@VInstance@RBX@@@boost@@@std@@@std@@@boost@@@ZV?$allocator@X@std@@@boost@@@ZV?$list3@V?$arg@$00@boost@@V?$arg@$01@2@V?$value@V?$function@$$A6AXW4RequestResult@ContentProvider@RBX@@V?$shared_ptr@V?$vector@V?$shared_ptr@VInstance@RBX@@@boost@@V?$allocator@V?$shared_ptr@VInstance@RBX@@@boost@@@std@@@std@@@boost@@@ZV?$allocator@X@std@@@boost@@@_bi@2@@_bi@7@@_bi@boost@@")
TYPEDESC(g_0094b7c8, ".?AV?$bind_t@MV?$cmf0@MVWorld@RBX@@@_mfi@boost@@V?$list1@V?$value@PBVWorld@RBX@@@_bi@boost@@@_bi@3@@_bi@boost@@")
TYPEDESC(g_0094b840, ".?AV?$bind_t@NV?$cmf0@NVRunService@RBX@@@_mfi@boost@@V?$list1@V?$value@PBVRunService@RBX@@@_bi@boost@@@_bi@3@@_bi@boost@@")
TYPEDESC(g_0094b8c8, ".?AV?$bind_t@HV?$cmf0@HVWorld@RBX@@@_mfi@boost@@V?$list1@V?$value@PBVWorld@RBX@@@_bi@boost@@@_bi@3@@_bi@boost@@")
TYPEDESC(g_0094ba80, ".?AV?$bind_t@NV?$cmf0@NVWorkspace@RBX@@@_mfi@boost@@V?$list1@V?$value@PBVWorkspace@RBX@@@_bi@boost@@@_bi@3@@_bi@boost@@")
TYPEDESC(g_0092c2d0, ".?AVFunctionRef@Lua@RBX@@")
TYPEDESC(g_00946364, ".?AVVector3@G3D@@")
TYPEDESC(g_0092ac4c, ".?AVClass@Metadata@Reflection@RBX@@")
TYPEDESC(g_00931034, ".?AVVector2int16@G3D@@")
TYPEDESC(g_00944328, ".?AV?$bind_t@W4work_result@worker_thread@RBX@@V?$mf0@W4work_result@worker_thread@RBX@@VContentProvider@3@@_mfi@boost@@V?$list1@V?$value@PAVContentProvider@RBX@@@_bi@boost@@@_bi@6@@_bi@boost@@")
TYPEDESC(g_009452a0, ".?AW4EThrottle@World@RBX@@")
TYPEDESC(g_00931434, ".?AW4GraphicsMode@CRenderSettings@@")
TYPEDESC(g_0094ab60, ".?AW4FormFactor@PartInstance@RBX@@")
TYPEDESC(g_0092bef8, ".?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@")
TYPEDESC(g_00950f1c, ".?AVProfilingItem@@")
TYPEDESC(g_00949c78, ".?AVTextureId@RBX@@")
TYPEDESC(g_00945270, ".?AW4ErrorReporting@DebugSettings@RBX@@")
TYPEDESC(g_009463a4, ".?AVColor3@G3D@@")
TYPEDESC(g_0092e8a0, ".?AVDataModel@RBX@@")
TYPEDESC(g_0093cd10, ".?AV?$bind_t@XV?$mf1@XVPhysicsSender@Network@RBX@@V?$shared_ptr@VInstance@RBX@@@boost@@@_mfi@boost@@V?$list2@V?$value@PAVPhysicsSender@Network@RBX@@@_bi@boost@@V?$arg@$00@3@@_bi@3@@_bi@boost@@")
TYPEDESC(g_00940d7c, ".?AV?$function@$$A6AX_N@ZV?$allocator@X@std@@@boost@@")
TYPEDESC(g_0092e9b8, ".?AV?$bind_t@XV?$mf0@XVBinder@CLuaHtmlView@@@_mfi@boost@@V?$list1@V?$value@V?$shared_ptr@VBinder@CLuaHtmlView@@@boost@@@_bi@boost@@@_bi@3@@_bi@boost@@")
TYPEDESC(g_009291fc, ".?AVDescribedBase@Reflection@RBX@@")
TYPEDESC(g_0092907c, ".?AVInstance@RBX@@")
TYPEDESC(g_0092ac78, ".?AVMember@Metadata@Reflection@RBX@@")
TYPEDESC(g_00946340, ".?AUTuple@Reflection@RBX@@")
TYPEDESC(g_00935980, ".?AV?$shared_ptr@VInstance@RBX@@@boost@@")
TYPEDESC(g_0094b940, ".?AV?$bind_t@HV?$cmf1@HVWorld@RBX@@W4MetricType@IWorldStage@2@@_mfi@boost@@V?$list2@V?$value@PBVWorld@RBX@@@_bi@boost@@V?$value@W4MetricType@IWorldStage@RBX@@@23@@_bi@3@@_bi@boost@@")
TYPEDESC(g_00951950, ".?AVBackpackItem@RBX@@")
TYPEDESC(g_00937c18, ".?AVPlayers@Network@RBX@@")
TYPEDESC(g_0093a8e0, ".?AW4PhysicsSendMethod@NetworkSettings@RBX@@")
TYPEDESC(g_00929614, ".X")
TYPEDESC(g_0093a918, ".?AW4PhysicsReceiveMethod@NetworkSettings@RBX@@")
TYPEDESC(g_00946380, ".?AVCoordinateFrame@G3D@@")
TYPEDESC(g_00937010, ".?AV?$shared_ptr@VDescribedBase@Reflection@RBX@@@boost@@")
TYPEDESC(g_009452c4, ".?AW4AssertAction@Debugable@RBX@@")
#pragma comment(linker, "/alternatename:?g_009452c4@@3PADA=_g_009452c4")

extern "C" const int g_00849e6c = -308; // 0x849e6c .rdata
extern "C" const int g_00846144 = -4; // 0x846144 .rdata
extern "C" const float g_00827278 = 1.2f;
extern "C" const float g_00827298 = 1.4f;
extern "C" const float g_0082740c = -0.4f;   // exe bytes becccccd = -0.4f (an earlier note said -0.1f)
extern "C" const float g_0081c3b8 = -1.0f;
#pragma comment(linker, "/alternatename:?g_0081c3b8@@3MA=_g_0081c3b8")
extern "C" const char g_0082e320[] = "DontReport";
extern "C" const char g_0082e32c[] = "ErrorReporting";
char g_0082e380[] = "IgnoreAssert"; // mangled ?g_0082e380@@3PADA
char g_0082e390[] = "CrashOnAssert"; // mangled ?g_0082e390@@3PADA
char g_0082e3a0[] = "AssertAction"; // mangled ?g_0082e3a0@@3PADA
char g_0084d688[] = "material sparkle/sparkleMatl\n{\n\ttechnique\n\t{\n\t\tpass\n\t\t{\n\t\t\tlighting off\n\t\t\tdepth_write off\n\t\t\tscene_blend add\n\n\t\t\ttexture_unit\n\t\t\t{\n\t\t\t\ttexture sparkle.png\n\t\t\t\tcolour_op modulate\n\t\t\t}\n\t\t}\n\t}\n}\n"; // mangled ?g_0084d688@@3PADA
namespace RBX { char sDoubleValue[] = "NumberValue"; } // ?sDoubleValue@RBX@@3PADA

// ---- data pointers
extern "C" const char* g_00856018 = "CXTPMDIFrameWnd"; // -> 0x855fdc (unnamed string, literal COMDAT)
extern "C" const char* g_0080add8 = "AppID"; // -> 0x80ad60 ??_C@_05PDIKPLII@AppID?$AA@
extern "C" const char* g_0081a8c8 = "CScintillaView"; // -> 0x81a8b8 ??_C@_0P@HECHGHPC@CScintillaView?$AA@
// 0x8164c8: unnamed target, a 16-byte GUID (neighbours at 0x8164b8 are GUIDs)
extern "C" const GUID g_008164c8 = { 0x54f58168, 0x734e, 0x4379, { 0xb1, 0x98, 0x64, 0xb0, 0x82, 0x6a, 0x00, 0x2e } };
extern "C" const GUID* g_00928bd8 = &g_008164c8;
