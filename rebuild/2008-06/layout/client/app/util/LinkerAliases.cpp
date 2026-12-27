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
#pragma comment(linker, "/alternatename:?compare@Name@RBX@@SAHABV12@0@Z=?compare@Name@RBX@@SAHAAV12@0@Z")
#pragma comment(linker, "/alternatename:?aggregateSize@CRenderSettings@@2HA=?aggregationSize@AggregatingSceneManager@RenderBase@RBX@@2IA")
#pragma comment(linker, "/alternatename:_FMOD_Channel_GetUserData@8=_FMOD_Channel_GetUserData")
#pragma comment(linker, "/alternatename:_FMOD_Memory_GetStats@8=_FMOD_Memory_GetStats")
#pragma comment(linker, "/alternatename:_FMOD_System_Create@4=_FMOD_System_Create")
#pragma comment(linker, "/alternatename:?putInPipeline@IPipelined@RBX@@QAEXPAUIStage@2@@Z=?putInKernel@IPipelined@RBX@@UAEXPAVKernel@2@@Z")
#pragma comment(linker, "/alternatename:?removeFromMap@JointStage@RBX@@QAEXPAUJoint@2@PAVPrimitive@2@@Z=?removeFromMap@JointStage@RBX@@AAEXPAVJoint@2@PAVPrimitive@2@@Z")
#pragma comment(linker, "/alternatename:?applyFloorImpulse@MovingNoPhysicsBase@HUMAN@RBX@@QAEXM@Z=?update@GettingUp@@QAEXM@Z")
#pragma comment(linker, "/alternatename:?accumulateForce@SimBody@@QAEXABUVector3@G3D@@0@Z=?accumulateImpulse@SimBody@RBX@@QAEXABVVector3@G3D@@0@Z")
#pragma comment(linker, "/alternatename:?floor@GettingUp@@QAEPAUPrimitive@@XZ=?getFloorPrimitive@HumanoidState@HUMAN@RBX@@QBEPAVPrimitive@3@XZ")
#pragma comment(linker, "/alternatename:?human@GettingUp@@QAEPAUHuman@@XZ=?getHumanoid@HumanoidState@HUMAN@RBX@@QBEPAVHumanoid@3@XZ")
#pragma comment(linker, "/alternatename:?mass@Cofm@@QAEMXZ=?getMass@Cofm@RBX@@QBE?BMXZ")
#pragma comment(linker, "/alternatename:?scaleBy20@@YA?AUVector3@G3D@@ABU12@@Z=?kmsAccelerationToRbx@Units@RBX@@SA?AVVector3@G3D@@ABV34@@Z")
#pragma comment(linker, "/alternatename:?torso@Human@@QAEPAUBody@@XZ=?getRootBody@Humanoid@RBX@@QAEPAVBody@2@XZ")
#pragma comment(linker, "/alternatename:?numMotors@Assembly@RBX@@QBEIXZ=?numMotors@Clump@RBX@@QBEIXZ")
#pragma comment(linker, "/alternatename:?getAnchored@Assembly@RBX@@QBE_NXZ=?getAnchored@Clump@RBX@@QBE_NXZ")
