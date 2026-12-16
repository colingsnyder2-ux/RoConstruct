// =============================================================================
// OneBuildDataGaps_dz4_noatl.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/OneBuildDataGaps_dz4_noatl.cpp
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

extern "C" {
	extern "C" char dz3t_0080ad88[]; extern "C" char dz3t_0080ad7c[]; extern "C" char dz3t_0080ad70[]; void* g_0080ad94[16] = { (void*)0x4d, (void*)0x53, (void*)0xabb1fabf, (void*)0x45b8e42e, (void*)0xb139b481, (void*)0x420116cf, 0, (void*)0x88e368f1, (void*)0x3ee4f8b5, (char*)g_0080ad94 + 4, (void*)g_0080ad94, 0, 0, (void*)dz3t_0080ad88, (void*)dz3t_0080ad7c, (void*)dz3t_0080ad70 };   // INFERRED: original words at VA 0x0080ad94; 2 pointer word(s) not defined by the link stay 0
	unsigned char g_0080f0d0[64] = {121, 0, 0, 0, 83, 104, 111, 119, 0, 0, 0, 0, 67, 108, 111, 115, 101, 0, 0, 0, 66, 105, 110, 100, 0, 0, 0, 0, 111, 98, 106, 101, 99, 116, 0, 0, 112, 114, 111, 112, 101, 114, 116, 121, 0, 0, 0, 0, 104, 116, 109, 108, 69, 108, 101, 109, 101, 110, 116, 73, 100, 0, 0, 0};
	extern "C" void dz3t_007121c0(void); extern "C" void dz3t_006e8860(void); extern "C" void dz3t_006e88a0(void); extern "C" void dz3t_00711270(void); extern "C" void dz3t_00711440(void); extern "C" void dz3t_00711300(void); extern "C" void dz3t_00711390(void); extern "C" void dz3t_007113d0(void); extern "C" void dz3t_006e8890(void); void* g_008135d0[16] = { (void*)0x6425, (void*)0x3b808081, 0, (void*)0x406fe000, 0, 0, (void*)dz3t_007121c0, (void*)dz3t_006e8860, (void*)dz3t_006e88a0, (void*)dz3t_00711270, (void*)dz3t_00711440, (void*)dz3t_00711300, (void*)dz3t_00711390, (void*)dz3t_007113d0, (void*)dz3t_006e88a0, (void*)dz3t_006e8890 };   // INFERRED: original words at VA 0x008135d0; 2 pointer word(s) not defined by the link stay 0

	unsigned char g_0081cbd8[64] = {109, 0, 0, 0, 109, 46, 80, 97, 114, 101, 110, 116, 32, 61, 32, 119, 0, 0, 0, 0, 109, 46, 78, 97, 109, 101, 32, 61, 32, 34, 0, 0, 109, 32, 61, 32, 73, 110, 115, 116, 97, 110, 99, 101, 46, 110, 101, 119, 40, 34, 77, 111, 100, 101, 108, 34, 41, 0, 0, 0, 67, 114, 101, 97};
	unsigned char g_data_0081f038[64] = {97, 43, 29, 111, 160, 213, 207, 17, 191, 199, 68, 69, 83, 84, 0, 0, 224, 2, 109, 163, 243, 201, 207, 17, 191, 199, 68, 69, 83, 84, 0, 0, 225, 2, 109, 163, 243, 201, 207, 17, 191, 199, 68, 69, 83, 84, 0, 0, 226, 2, 109, 163, 243, 201, 207, 17, 191, 199, 68, 69, 83, 84, 0, 0};
	unsigned char g_00844994[64] = {37, 112, 0, 0, 40, 110, 117, 108, 108, 41, 0, 0, 34, 93, 0, 0, 91, 115, 116, 114, 105, 110, 103, 32, 34, 0, 0, 0, 46, 46, 46, 0, 40, 42, 116, 101, 109, 112, 111, 114, 97, 114, 121, 41, 0, 0, 0, 0, 109, 97, 105, 110, 0, 0, 0, 0, 67, 0, 0, 0, 61, 91, 67, 93};
	extern "C" char dz3t_0080ad88[]; extern "C" char dz3t_0080ad7c[]; void* g_data_00850114[16] = { (void*)0x18, (void*)0x10, (void*)0x2, (void*)0x100, (void*)0x100, 0, (void*)0x6f1d2b60, (void*)0x11cfd5a0, (void*)0x4544c7bf, (void*)0x5453, (char*)g_0080ad94 + 4, (void*)g_0080ad94, 0, 0, (void*)dz3t_0080ad88, (void*)dz3t_0080ad7c };   // INFERRED: original words at VA 0x00850114; 3 pointer word(s) not defined by the link stay 0
	unsigned char g_00853cc0[4] = {116, 116, 0, 0};
	char g_00853cc4[4] = "%#S";   // INFERRED: original bytes are a format string (looked like an image pointer, so datagaps zeroed it)
	unsigned char g_00853cc8[4] = {115, 0, 0, 0};
	unsigned char g_00853ccc[4] = {37, 83, 0, 0};
	unsigned char g_00853cd0[4] = {115, 115, 0, 0};
	char g_00853cd4[4] = "%#M";   // INFERRED: original bytes are a format string (looked like an image pointer, so datagaps zeroed it)
	unsigned char g_00853cd8[4] = {37, 77, 0, 0};
	unsigned char g_00853cdc[4] = {109, 109, 0, 0};
	char g_00853ce0[4] = "%#I";   // INFERRED: original bytes are a format string (looked like an image pointer, so datagaps zeroed it)
	unsigned char g_00853ce4[4] = {104, 0, 0, 0};
	unsigned char g_00853ce8[4] = {37, 73, 0, 0};
	unsigned char g_00853cec[4] = {104, 104, 0, 0};
	char g_00853cf0[4] = "%#H";   // INFERRED: original bytes are a format string (looked like an image pointer, so datagaps zeroed it)
	unsigned char g_00853cf4[4] = {72, 0, 0, 0};
	unsigned char g_00853cf8[4] = {37, 72, 0, 0};
	unsigned char g_00853cfc[4] = {72, 72, 0, 0};
	unsigned char g_00853d00[4] = {37, 89, 0, 0};
	unsigned char g_00853d04[8] = {121, 121, 121, 121, 0, 0, 0, 0};
	char g_00853d0c[4] = "%#y";   // INFERRED: original bytes are a format string (looked like an image pointer, so datagaps zeroed it)
	unsigned char g_00853d10[4] = {37, 121, 0, 0};
	unsigned char g_00853d14[4] = {121, 121, 0, 0};
	char g_00853d18[4] = "%#m";   // INFERRED: original bytes are a format string (looked like an image pointer, so datagaps zeroed it)
	unsigned char g_00853d1c[4] = {37, 109, 0, 0};
	unsigned char g_00853d20[4] = {77, 77, 0, 0};
	char g_00853d24[4] = "%#d";   // INFERRED: original bytes are a format string (looked like an image pointer, so datagaps zeroed it)
	unsigned char g_00853d28[4] = {100, 0, 0, 0};
	unsigned char g_00853d2c[4] = {100, 100, 0, 0};
	unsigned char g_00853d30[4] = {37, 66, 0, 0};
	unsigned char g_00853d34[8] = {77, 77, 77, 77, 0, 0, 0, 0};
	unsigned char g_00853d3c[4] = {37, 98, 0, 0};
	char g_00853d40[4] = "MMM";   // INFERRED: original bytes are a format string (looked like an image pointer, so datagaps zeroed it)
	unsigned char g_00853d44[4] = {37, 65, 0, 0};
	unsigned char g_00853d48[8] = {100, 100, 100, 100, 0, 0, 0, 0};
	unsigned char g_00853d50[4] = {37, 97, 0, 0};
	extern "C" void dz3t_0070bdf0(void); extern "C" void fn_0047d410(void); extern "C" void dz3t_006a0e9c(void); extern "C" void dz3t_006a0698(void); extern "C" void dz3t_006a069e(void); extern "C" void dz3t_006a06a4(void); extern "C" void dz3t_006a06aa(void); extern "C" void dz3t_006a06b0(void); extern "C" void dz3t_006a06b6(void); extern "C" void dz3t_006a06bc(void); void* g_00853d54[16] = { (void*)0x646464, 0, 0, 0, (void*)dz3t_0070bdf0, (void*)fn_0047d410, (void*)dz3t_0070bdf0, (void*)dz3t_006a0e9c, (void*)dz3t_006a0698, (void*)dz3t_006a069e, (void*)dz3t_006a06a4, (void*)dz3t_006a06aa, (void*)dz3t_006a06b0, (void*)dz3t_006a06b6, (void*)0x6d4470, (void*)dz3t_006a06bc };   // INFERRED: original words at VA 0x00853d54; 3 pointer word(s) not defined by the link stay 0
	extern "C" void dz3t_00433240(void); extern "C" void dz3t_0070bdf0(void); extern "C" void fn_0047d410(void); extern "C" void dz3t_006a0d3a(void); extern "C" void dz3t_006a0698(void); void* g_00856018[16] = { 0, (void*)0xf0, (void*)0xffff, 0, 0, 0, 0, 0, 0, 0, (void*)dz3t_00433240, (void*)dz3t_0070bdf0, (void*)fn_0047d410, (void*)dz3t_0070bdf0, (void*)dz3t_006a0d3a, (void*)dz3t_006a0698 };   // INFERRED: original words at VA 0x00856018; 4 pointer word(s) not defined by the link stay 0
	unsigned char g_00874078[64] = {96, 7, 0, 0, 0, 0, 0, 0, 0, 8, 16, 0, 0, 0, 0, 0, 18, 7, 31, 0, 0, 0, 0, 0, 0, 8, 48, 0, 0, 9, 192, 0, 16, 7, 10, 0, 0, 0, 0, 0, 0, 8, 32, 0, 0, 9, 160, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 8, 64, 0, 0, 9, 224, 0};
	unsigned char g_00874878[64] = {16, 5, 1, 0, 23, 5, 1, 1, 19, 5, 17, 0, 27, 5, 1, 16, 17, 5, 5, 0, 25, 5, 1, 4, 0, 0, 0, 0, 29, 5, 1, 64, 16, 5, 3, 0, 24, 5, 1, 2, 20, 5, 33, 0, 28, 5, 1, 32, 18, 5, 9, 0, 26, 5, 1, 8, 0, 0, 0, 0, 64, 5, 0, 0};
	unsigned char g_flag_0094065c[64] = {1, 0, 0, 0, 109, 97, 116, 101, 114, 105, 97, 108, 32, 37, 115, 10, 123, 10, 9, 116, 101, 99, 104, 110, 105, 113, 117, 101, 10, 9, 123, 10, 9, 9, 112, 97, 115, 115, 10, 9, 9, 123, 10, 9, 9, 9, 108, 105, 103, 104, 116, 105, 110, 103, 32, 111, 102, 102, 10, 9, 9, 9, 100, 101};
	unsigned char g_flag_009413c0[64] = {1, 0, 0, 0, 0, 0, 128, 60, 57, 142, 99, 63, 0, 0, 0, 0, 0, 0, 0, 0, 46, 63, 65, 86, 76, 101, 118, 101, 108, 64, 77, 101, 115, 104, 64, 82, 101, 110, 100, 101, 114, 66, 97, 115, 101, 64, 82, 66, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 46, 63, 65, 86};

	unsigned char g_prop_0096d464[56];
	unsigned char g_desc_0096d49c[64];
	unsigned char g_0096d510[64];
	unsigned char g_once_0096dd9c[64];
	unsigned char g_flag_0096ee86[4];
	unsigned char g_00972728[4];
	unsigned char g_0097272c[4];
	unsigned char g_00972740[4];
	unsigned char g_00972744[4];
	unsigned char g_00972750[64];
	unsigned char g_009738a1[64];
	unsigned char g_00976644[64];
	unsigned char g_00979cd8[64];
	unsigned char g_0097a88c[64];
	unsigned char g_0097e174[64];
}
#pragma comment(linker, "/alternatename:_g_0080b730=??_7Descriptor@Reflection@RBX@@6B@")
#pragma comment(linker, "/alternatename:_g_vtbl_0080b730=??_7Descriptor@Reflection@RBX@@6B@")
#pragma comment(linker, "/alternatename:_g_float_008163a4=__real@42c80000")
#pragma comment(linker, "/alternatename:_g_00819bac=__real@3f000000")
#pragma comment(linker, "/alternatename:_g_float_0081c3b8=__real@bf800000")
#pragma comment(linker, "/alternatename:_g_0081c434=__real@40000000")
#pragma comment(linker, "/alternatename:_g_0082e2fc=??_7?$EnumDesc@W4EThrottle@World@RBX@@@Reflection@RBX@@6B@")
#pragma comment(linker, "/alternatename:_g_0083e354=??_7JointInstance@RBX@@6B@")
#pragma comment(linker, "/alternatename:_g_typeinfo_00932958=??_R0?AV?$bind_t@ABVStopwatch@G3D@@P6AABV12@PBV12@@ZV?$list1@V?$value@PBVStopwatch@G3D@@@_bi@boost@@@_bi@boost@@@_bi@boost@@@8")
#pragma comment(linker, "/alternatename:_g_typeinfo_009329e0=??_R0?AV?$bind_t@ABHP6AABHPBH@ZV?$list1@V?$value@PBH@_bi@boost@@@_bi@boost@@@_bi@boost@@@8")
#pragma comment(linker, "/alternatename:_g_typeinfo_009419d8=??_R0?AV?$bind_t@XV?$mf1@XVDecal@ViewNew@RBX@@PBVPropertyDescriptor@Reflection@3@@_mfi@boost@@V?$list2@V?$value@PAVDecal@ViewNew@RBX@@@_bi@boost@@V?$arg@$00@3@@_bi@3@@_bi@boost@@@8")
#pragma comment(linker, "/alternatename:_g_009452a0=??_R0?AW4EThrottle@World@RBX@@@8")
#pragma comment(linker, "/alternatename:_g_0094b940=??_R0?AV?$bind_t@HV?$cmf1@HVWorld@RBX@@W4MetricType@IWorldStage@2@@_mfi@boost@@V?$list2@V?$value@PBVWorld@RBX@@@_bi@boost@@V?$value@W4MetricType@IWorldStage@RBX@@@23@@_bi@3@@_bi@boost@@@8")
#pragma comment(linker, "/alternatename:_g_global_0096c25c=?activeDocDataModel@@3V?$shared_ptr@VDataModel@RBX@@@boost@@A")
#pragma comment(linker, "/alternatename:_g_0096c268=?_pAtlModule@ATL@@3PAVCAtlModule@1@A")
#pragma comment(linker, "/alternatename:_g_0096dd10=?sing@?$GlobalSettingsItem@VGameSettings@RBX@@$1?sGameSettings@2@3QBDB@RBX@@0PAV12@A")
#pragma comment(linker, "/alternatename:_g_once_0096dd98=?flag@?1???$declare@$1?sStats@Stats@RBX@@3PADA@Name@RBX@@SAABV12@XZ@4JA")
#pragma comment(linker, "/alternatename:_g_00096ee7e=?_supports_GL_ARB_multitexture@GLCaps@G3D@@0_NA")
#pragma comment(linker, "/alternatename:_g_data_00972728=_g_00972728")
#pragma comment(linker, "/alternatename:_g_registry_0097272c=_g_0097272c")
#pragma comment(linker, "/alternatename:_g_guidRegistry_00972730=_g_00972730")
#pragma comment(linker, "/alternatename:_g_registry_00972730=_g_00972730")
#pragma comment(linker, "/alternatename:_g_registry_00972734=_g_00972734")
#pragma comment(linker, "/alternatename:_g_data_00972740=_g_00972740")
#pragma comment(linker, "/alternatename:_g_registryOnce_00972744=_g_00972744")
#pragma comment(linker, "/alternatename:_g_onceFlag_00972748=_g_00972748")
#pragma comment(linker, "/alternatename:_g_once_flag_0097274c=_g_0097274c")
#pragma comment(linker, "/alternatename:_g_flag_009738a1=_g_009738a1")
#pragma comment(linker, "/alternatename:_g_0097a328=?propWalkToPart@RBX@@3V?$RefPropDescriptor@VHumanoid@RBX@@VPartInstance@2@@Reflection@1@A")
