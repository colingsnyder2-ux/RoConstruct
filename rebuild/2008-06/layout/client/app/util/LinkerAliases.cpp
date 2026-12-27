// LinkerAliases.cpp
// Linker aliases that redirect missing symbol names to real ones or to a debug trap.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// Target of the aliases below whose code is only named by functions the linker drops: reaching it is an error.
void roc_dead_trap()
{
	__debugbreak();
}

#pragma comment(linker, "/alternatename:??1LaneDummy@@QAE@XZ=?roc_dead_trap@@YAXXZ")
#pragma comment(linker, "/alternatename:?g@LaneDummy@@QAEXXZ=?roc_dead_trap@@YAXXZ")
#pragma comment(linker, "/alternatename:?_mul@Matrix3@G3D@@SAXABV12@0AAV12@@Z=?_mul@Matrix3@G3D@@CAXABV12@0AAV12@@Z")
#pragma comment(linker, "/alternatename:?putInPipeline@IPipelined@RBX@@QAEXPAUIStage@2@@Z=?putInKernel@IPipelined@RBX@@UAEXPAVKernel@2@@Z")
#pragma comment(linker, "/alternatename:?removeFromMap@JointStage@RBX@@QAEXPAUJoint@2@PAVPrimitive@2@@Z=?removeFromMap@JointStage@RBX@@AAEXPAVJoint@2@PAVPrimitive@2@@Z")
#pragma comment(linker, "/alternatename:?numMotors@Assembly@RBX@@QBEIXZ=?numMotors@Clump@RBX@@QBEIXZ")
#pragma comment(linker, "/alternatename:?getAnchored@Assembly@RBX@@QBE_NXZ=?getAnchored@Clump@RBX@@QBE_NXZ")
