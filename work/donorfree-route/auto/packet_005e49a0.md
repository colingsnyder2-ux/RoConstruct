You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: ??0Glue@RBX@@QAE@XZ at 0x005e49a0   (demangled: public: __thiscall RBX::Glue::Glue(void))
Target ABI from its own code: __thiscall, 0 stack argument dword(s) (ret 0). If unnamed, declare it exactly as extern "C" <ret> __fastcall fn_<addr>(<Class>* self, int unusedEdx)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. NEVER define a class or struct that already exists in the native headers (RBX::Instance, ModelInstance, PVInstance, RootInstance, Name, Descriptor, BoundProp, ...): a copy exports constructors, destructors and vtables under the real names and breaks the link. Include the real header; for a file-local helper type use a unique name such as Local_<8 hex address>. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
005e49a0 push -1
005e49a2 push 0x7bf43b
005e49a7 mov eax, dword ptr fs:[0]
005e49ad push eax
005e49ae mov dword ptr fs:[0], esp
005e49b5 push ecx
005e49b6 push esi
005e49b7 push 0x120
005e49bc mov esi, ecx
005e49be call 0x6a0920 ; func_006a0920
005e49c3 add esp, 4
005e49c6 mov dword ptr [esp + 4], eax
005e49ca mov dword ptr [esp + 0x10], 0
005e49d2 test eax, eax
005e49d4 je 0x5e49df
005e49d6 mov ecx, eax
005e49d8 call 0x646b60 ; ??0GlueJoint@RBX@@QAE@XZ
005e49dd jmp 0x5e49e1
005e49df xor eax, eax
005e49e1 push eax
005e49e2 mov ecx, esi
005e49e4 mov dword ptr [esp + 0x14], 0xffffffff
005e49ec call 0x5e4010 ; func_005e4010
005e49f1 mov ecx, dword ptr [esp + 8]
005e49f5 mov dword ptr [esi], 0x83f32c
005e49fb mov dword ptr [esi + 0x10], 0x83f320
005e4a02 mov dword ptr [esi + 0x14], 0x83f318
005e4a09 mov dword ptr [esi + 0x20], 0x83f310
005e4a10 mov dword ptr [esi + 0x24], 0x83f300
005e4a17 mov dword ptr [esi + 0x44], 0x83f2f0 ; '`1^'
005e4a1e mov dword ptr [esi + 0x64], 0x83f2e0
005e4a25 mov dword ptr [esi + 0x84], 0x83f2d0
005e4a2f mov dword ptr [esi + 0xa4], 0x83f2c0 ; 'p1^'
005e4a39 mov dword ptr [esi + 0xc4], 0x83f2b0
005e4a43 mov dword ptr [esi + 0x130], 0x83f298
005e4a4d mov eax, esi
005e4a4f pop esi
005e4a50 mov dword ptr fs:[0], ecx
005e4a57 add esp, 0x10
005e4a5a ret
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
fn_006a0920: cdecl (caller pops), 6 arg(s): extern "C" int fn_006a0920(int a1, int a2, int a3, int a4, int a5, int a6);
fn_005e4010: __thiscall member helper (ecx = object) taking 1 stack arg(s): extern "C" int __fastcall fn_005e4010(void* self, int unusedEdx, int a1);
## Callees that already have native C++ definitions (call these real functions through their headers instead of declaring fn_ externs for them)
none
## Class header excerpt (v8datamodel/JointInstance.h)
t is JointInstance, not AutoJoint; the ctor bytes are unchanged.
class Weld : public DescribedCreatable<Weld, JointInstance, sWeld> { public: Weld(Joint* joint); Weld(); };
extern const char sGlue[];
class Glue : public DescribedCreatable<Glue, JointInstance, sGlue> { public: Glue(Joint* joint); Glue(); };
extern const char sRotate[];
class Rotate : public DescribedCreatable<Rotate, JointInstance, sRotate> { public: Rotate(Joint* joint); Rotate(); };
extern const char sRotateP[];
class RotateP : public DescribedCreatable<RotateP, JointInstance, sRotateP> { public: RotateP(Joint* joint); RotateP(); };
extern const char sRotateV[];
class RotateV : public DescribedCreatable<RotateV, JointInstance, sRotateV> { public: RotateV(Joint* joint); RotateV(); };
extern const char sMotor[];
// INFERRED: binary layout requires maxVelocity at offset +0x154, desiredAngle at +0x158, currentAngle at +0x15c
// within the Motor class sub-object (following JointInstance base at +0x140/class size 0x144).
class Motor : public DescribedCreatable<Motor, JointInstance, sMotor> {
private:
    const MotorJoint* getMotorJoint() const;
    MotorJoint* getMotorJoint();
    void renderJointCylinder(Adorn*, int);
public:
    Motor(Joint* joint);
    Motor();
    float getMaxVelocity() const;
    void setMaxVelocity(float value);
    float getDesiredAngle() const;
    void setDesiredAngle(float value);
    float getCurrentAngle() const;
    void setCurrentAngle(float value);
};
}

## LIBRARY FUNCTION: this target is vendor code from openrbx-client App/v8datamodel/JointInstance.cpp, real name ??0Glue@RBX@@QAE@XZ. Reproduce that vendor implementation (same statements, same inlining) as this function.
## START FROM THIS: server-verified 100%% byte-exact 2008 codegen analog of THIS function
Its statements, local variables, types/sizes, inline expansions and control flow are what make the bytes match: keep them exactly. Its helper functions, globals and structs are INVENTED names: replace each called helper with the callee at the same position in the disassembly call order (its real C++ name when the disassembly comment names it, else fn_<8 hex address> with the convention shown below), each global with its real native name or extern g_<8 hex address>, and keep struct member offsets. Do not restructure anything else.
```cpp
// from server: 100% by auto
// roc 2008-06 005e49a0  unit: RBX::VGlue::?$FactoryProduct  size: 187 bytes
// Make this compile to the exact bytes below, then: roc check 2008-06 005e49a0
//
// 005e49a0  6aff                 push -1
// 005e49a2  683bf47b00           push 0x7bf43b
// 005e49a7  64a100000000         mov eax, dword ptr fs:[0]
// 005e49ad  50                   push eax
// 005e49ae  64892500000000       mov dword ptr fs:[0], esp
// 005e49b5  51                   push ecx
// 005e49b6  56                   push esi
// 005e49b7  6820010000           push 0x120
// 005e49bc  8bf1                 mov esi, ecx
// 005e49be  e85dbf0b00           call 0x6a0920
// 005e49c3  83c404               add esp, 4
// 005e49c6  89442404             mov dword ptr [esp + 4], eax
// 005e49ca  c744241000000000     mov dword ptr [esp + 0x10], 0
// 005e49d2  85c0                 test eax, eax
// 005e49d4  7409                 je 0x5e49df
// 005e49d6  8bc8                 mov ecx, eax
// 005e49d8  e883210600           call 0x646b60
// 005e49dd  eb02                 jmp 0x5e49e1
// 005e49df  33c0                 xor eax, eax
// 005e49e1  50                   push eax
// 005e49e2  8bce                 mov ecx, esi
// 005e49e4  c7442414ffffffff     mov dword ptr [esp + 0x14], 0xffffffff
// 005e49ec  e81ff6ffff           call 0x5e4010
// 005e49f1  8b4c2408             mov ecx, dword ptr [esp + 8]
// 005e49f5  c7062cf38300         mov dword ptr [esi], 0x83f32c
// 005e49fb  c7461020f38300       mov dword ptr [esi + 0x10], 0x83f320
// 005e4a02  c7461418f38300       mov dword ptr [esi + 0x14], 0x83f318
// 005e4a09  c7462010f38300       mov dword ptr [esi + 0x20], 0x83f310
// 005e4a10  c7462400f38300       mov dword ptr [esi + 0x24], 0x83f300
// 005e4a17  c74644f0f28300       mov dword ptr [esi + 0x44], 0x83f2f0
// 005e4a1e  c74664e0f28300       mov dword ptr [esi + 0x64], 0x83f2e0
// 005e4a25  c78684000000d0f28300 mov dword ptr [esi + 0x84], 0x83f2d0
// 005e4a2f  c786a4000000c0f28300 mov dword ptr [esi + 0xa4], 0x83f2c0
// 005e4a39  c786c4000000b0f28300 mov dword ptr [esi + 0xc4], 0x83f2b0
// 005e4a43  c7863001000098f28300 mov dword ptr [esi + 0x130], 0x83f298
// 005e4a4d  8bc6                 mov eax, esi
// 005e4a4f  5e                   pop esi
// 005e4a50  64890d00000000       mov dword ptr fs:[0], ecx
// 005e4a57  83c410               add esp, 0x10
// 005e4a5a  c3                   ret 
// library openrbx-client/App\v8datamodel\JointInstance.cpp (function ??0Glue@RBX@@QAE@XZ)

// roc-lang: cpp
// roc-cl: 21022
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
// roc-lib: openrbx-client App/v8datamodel/JointInstance.cpp

```
## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
// ---- tools/openrbx/Client/App/v8datamodel/JointInstance.cpp
int, sWeld>(new WeldJoint())
{
}

// FUNCTION: WEBSERVICE 0x100d9d80
// FUNCTION: ROBLOX 0x005f3cb0
Glue::Glue(Joint* joint) : DescribedCreatable<Glue, AutoJoint, sGlue>(joint)
{
}

// FUNCTION: WEBSERVICE 0x100d9e00
// FUNCTION: ROBLOX 0x005f3d60
Glue::Glue() : DescribedCreatable<Glue, AutoJoint, sGlue>(new GlueJoint())
{
}

// FUNCTION: WEBSERVICE 0x100d9ec0
// FUNCTION: ROBLOX 0x005f3e20
Rotate::Rotate(Joint* joint) : DescribedCreatable<Rotate, AutoJoint, sRotate>(joint)
{
}

// FUNCTION: WEBSERVICE 0x100d9f90
// FUNCTION: ROBLOX 0x005f3ea0
Rotate::Rotate() : DescribedCreatable<Rotate, AutoJoint, sRotate>(new RotateJoint())
{
}

// FUNCTION: WEBSERVICE 0x100da050
// FUNCTION: ROBLOX 0x005f3f60
RotateP::RotateP(Joint* joint) : DescribedCreatable<RotateP, AutoJoint, sRotateP>(joint)
{
}

// FUNCTION: WEBSERVICE 0x100da100
// FUNCTION: ROBLOX 0x005f4000
RotateP::RotateP() : DescribedCreatable<RotateP, AutoJoint, sRotateP>(new RotatePJoint())
{
}

// FUNCTION: WEBSERVICE 0x100da1d0
// FUNCTION: ROBLOX 0x005f40d0
RotateV::RotateV(Joint* joint) : DescribedCreatable<RotateV, AutoJoint, sRotateV>(joint)
{
}

// FUNCTION: WEBSERVICE 0x100da280
// FUNCTION: ROBLOX 0x005f41a0
RotateV::RotateV() : DescribedCreatable<RotateV, AutoJoint, sRotateV>(new RotateVJoint())
{
}

Motor::Motor(Joint* joint) : DescribedCreatable<Motor, AutoJoint, sMotor>(joint)
{
}

// FUNCTION: WEBSERVICE 0x100da370
// FUNCTION: ROBLOX 0x005f4290
Motor::Motor() : DescribedCreatable<Motor, AutoJoint, sMotor>(new MotorJoint())
{
	setName("Motor");
}

// FUNCTION: WEBSERVICE 0x100e3c30 FOLDED
// FUNCTION: ROBLOX 0x004f1410 FOLDED
PartInstance* AutoJoint::getPart1() const
{
	return part[1].get();
}

// FUNCTION: WEBSERVICE 0x100e42d0 FOLDED
float Motor::getCurrentAngle() const
{
	return getMotorJoint()->getCurrentAngle();
}

// FUNCTION: WEBSERVICE 0x100f9de0 FOLDED
// FUNCTION: ROBLOX 0x006171e0 FOLDED
PartInstance* AutoJoint::getPart0() const
{
	return part[0].get();
}

} // namespace RBX

template const RBX::Name& RBX::Name::doDeclare<RBX::sJointInstance>();
template void RBX::Name::callDoDeclare<RBX::sJointInstance>();
template const RBX::Name& RBX::Name::doDeclare<RBX::sAutoJoint>();
template void RBX::Name::callDoDeclare<RBX::sAutoJoint>();

template class RBX::FactoryProduct<RBX::Glue, RBX::AutoJoint, RBX::sGlue>;
template class RBX::Reflection::
	Described<RBX::Glue, RBX::sGlue, RBX::FactoryProduct<RBX::Glue, RBX::AutoJoint, RBX::sGlue> >;
template class RBX::DescribedCreatable<RBX::Glue, RBX::AutoJoint, RBX::sGlue>;

template class RBX::FactoryProduct<RBX::Rotate, RBX::AutoJoint, RBX::sRotate>;
template class RBX::Reflection::
	Described<RBX::Rotate, RBX::sRotate, RBX::FactoryProduct<RBX::Rotate, RBX::AutoJoint, RBX::sRotate> >;
template class RBX::DescribedCreatable<RBX::Rotate, RBX::AutoJoint, RBX::sRotate>;

template class RBX::FactoryProduct<RBX::RotateP, RBX::AutoJoint, RBX::sRotateP>;
template class RBX::Reflection::
	Described<RBX::RotateP, RBX::sRotateP, RBX::FactoryProduct<RBX::RotateP, RBX::AutoJoint, RBX::sRotateP> >;
template class RBX::DescribedCreatable<RBX::RotateP, RBX::AutoJoint, RBX::sRotateP>;

template class RBX::FactoryProduct<RBX::RotateV, RBX::AutoJoint, RBX::sRotateV>;
template class RBX::Reflection::
	Described<RBX::RotateV, RBX::sRotateV, RBX::FactoryProduct<RBX::RotateV, RBX::AutoJoint, RBX::sRotateV> >;
template class RBX::DescribedCreatable<RBX::RotateV, RBX::AutoJoint, RBX::sRotateV>;

template class RBX::FactoryProduct<RBX::Snap, RBX::AutoJoint, RBX::sSnap>;
template class RBX::Reflection::
	Described<RBX::Snap, RBX::sSnap, RBX::Factor

// ---- tools/rbxgs/Client/App/roc_espeon_aug2007_jointinstance_37f5c4b386b260dd.cpp
T);
	}

	Weld::Weld()
		: DescribedCreatable(new WeldJoint())
	{
	}

	const char* sGlue = "Glue";

	Glue::Glue(Joint* joint)
		: DescribedCreatable(joint)
	{
		RBXASSERT(joint->getJointType() == Joint::GLUE_JOINT);
	}

	Glue::Glue()
		: DescribedCreatable(new GlueJoint())
	{
	}

	const char* sRotate = "Rotate";

	Rotate::Rotate(Joint* joint)
		: DescribedCreatable(joint)
	{
		RBXASSERT(joint->getJointType() == Joint::ROTATE_JOINT);
	}

	Rotate::Rotate()
		: DescribedCreatable(new RotateJoint())
	{
	}

	const char* sRotateP = "RotateP";

	RotateP::RotateP(Joint* joint)
		: DescribedCreatable(joint)
	{
		RBXASSERT(joint->getJointType() == Joint::ROTATE_P_JOINT);
	}

	RotateP::RotateP()
		: DescribedCreatable(new RotatePJoint())
	{
	}

	const char* sRotateV = "RotateV";

	RotateV::RotateV(Joint* joint)
		: DescribedCreatable(joint)
	{
		RBXASSERT(joint->getJointType() == Joint::ROTATE_V_JOINT);
	}

	RotateV::RotateV()
		: DescribedCreatable(new RotateVJoint())
	{
	}

	const char* sMotor = "Motor";

	Motor::Motor(Joint* joint)
		: DescribedCreatable(joint)
	{
		RBXASSERT(joint->getJointType() == Joint::MOTOR_JOINT);
	}

	Motor::Motor()
		: DescribedCreatable(new MotorJoint())
	{
		setName("Motor");
	}

	float Motor::getMaxVelocity() const
	{
		return rbx_static_cast<MotorJoint*>(joint)->maxVelocity;
	}

	void Motor::setMaxVelocity(float value)
	{
		if (value != getMaxVelocity())
		{
			rbx_static_cast<MotorJoint*>(joint)->maxVelocity = value;
			raisePropertyChanged(prop_MaxVelocity);
		}
	}

	float Motor::getDesiredAngle() const
	{
		return rbx_static_cast<MotorJoint*>(joint)->desiredAngle;
	}

	void Motor::setDesiredAngle(float value)
	{
		if (value != getDesiredAngle())
		{
			rbx_static_cast<MotorJoint*>(joint)->desiredAngle = value;
			raisePropertyChanged(prop_DesiredAngle);
		}
	}

	float Motor::getCurrentAngle() const
	{
		return rbx_static_cast<MotorJoint*>(joint)->getCurrentAngle();
	}

	void Motor::setCurrentAngle(float value)
	{
		if (value != getCurrentAngle())
		{
			rbx_static_cast<MotorJoint*>(joint)->setCurrentAngle(value);
			raisePropertyChanged(prop_CurrentAngle);
		}
	}
}

## A sibling native source (style example)
// GlueJointKernel.cpp
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /I{headers}/part-embedded
// 2008-06 RBX::GlueJoint members that read the native Primitive / Body (inactive): the face constructor 00646cc0, canBuildJoint 00646f60 and
// putInKernel 00647190. The other rows of the GlueJoint unit (default constructor 00646b60, getMaxForce 00646c10,
// ??_G 00646ca0) live in WorldJointGlue.cpp. Donor bodies: tools/rbxgs v8world/GlueJoint.cpp.
//
// The 2008 Body path (batch 16), as in RotateJointChannel.cpp: NATIVE_PRIMITIVE_NATIVE_BODY makes the part-embedded
// Primitive.h reach native-headers/v8kernel/Body2008.h (pv +0x94), so the unit takes v8world/Joints2008.h (GlueJoint
// overlapInP0 +0xc0, overlapInP1 +0xf0, size 0x120, private static compatibleSurfaces), v8kernel/Kernel2008.h
// (newPoint 005fb260) and v8kernel/Connector2008.h (switch half: Body2008.h / Point2008.h / GeoPair2008.h).
#undef _RELEASEASSERT
#define NATIVE_PRIMITIVE_NATIVE_BODY
#include "v8world/Primitive.h"
#include "v8world/Joints2008.h"
#include "v8kernel/Kernel2008.h"
#include "v8kernel/Connector2008.h"
#include "util/Face.h"
#include "util/Math.h"

namespace RBX
{
	// 00646cc0 (`ret 0x10`): donor v8world/GlueJoint.cpp face constructor. MultiJoint(p0, p1, jc0, jc1, 4) 00646920,
	// the two Faces zeroed (+0xc0 / +0xf0), Matrix3ToNormalId 005ec310 of jointCoord0 (+0x28) / jointCoord1 (+0x58),
	// normalIdOpposite 005ec180, Primitive::getFaceInObject 005e76f0, Face::toObjectSpace 00649af0 /
	// projectOverlapOnMe 00649f20 / snapToGrid 006497e0 (0.1f, 0081e704) / toWorldSpace 00649970.
	GlueJoint::GlueJoint(Primitive* p0, Primitive* p1, const G3D::CoordinateFrame& jointCoord0, const G3D::CoordinateFrame& jointCoord1)
		: MultiJoint(p0, p1, jointCoord0, jointCoord1, 4),
		  overlapInP0(),
		  overlapInP1()
	{
		NormalId nId0 = Matrix3ToNormalId(this->jointCoord0.rotation);
		Face face0inP0 = p0->getFaceInObject(nId0);

		NormalId nId1 = normalIdOpposite(Matrix3ToNormalId(this->jointCoord1.rotation));
		Face face1inP1 = p1->getFaceInObject(nId1);

		Face face0inJoint0 = face0inP0.toObjectSpace(jointCoord0);
		Face face1inJoint1 = face1inP1.toObjectSpace(jointCoord1);

		Face overlapInJoint0 = face0inJoint0.projectOverlapOnMe(face1inJoint1);
		overlapInJoint0.snapToGrid(0.1f);

		this->overlapInP0 = overlapInJoint0.toWorldSpace(jointCoord0);
		this->overlapInP1 = overlapInJoint0.toWorldSpace(jointCoord1);
	}

	// No address of its own: inlined into canBuildJoint 00646f60 (00646f93..00646fb1 read surfaceType +0xb8 + 4 * nId
	// of both primitives, `cmp eax, 1` = GLUE). Defined in this unit so that it can be inlined there, as in the donor.
	bool GlueJoint::compatibleSurfaces(Primitive* p0, Primitive* p1, NormalId nId0, NormalId nId1)
	{
		SurfaceType s0 = p0->getSurfaceType(nId0);
		SurfaceType s1 = p1->getSurfaceType(nId1);
		return s0 == GLUE || s1 == GLUE;
	}

	// 00646f60: compatibleSurfaces inline (surfaceType +0xb8 == GLUE), canBuildJointLoose 00645590, getFaceInWorld
	// 005e81b0, Face::projectOverlapOnMe 00649f20 / toObjectSpace 00649af0 / snapToGrid 006497e0 / toWorldSpace
	// 00649970 / cornersAligned 006498b0, getFaceCoordInObject 005e7680, Math::snapToGrid 005deed0, new 0x120 and the
	// face constructor 00646cc0.
	// Not exact (batch 25): 559 B both, the only difference is the GLUE constant (00646fa4 / 00646fa9 `cmp eax, 1` /
	// `cmp ecx, 1`; this build `cmp eax, 4`). The engine's SurfaceType is the donor order (NO_SURFACE, GLUE, WELD,
	// 

## Your previous attempt failed to compile. Compiler errors:
redefined classes that already exist in the native headers: GlueJoint. Never define these yourself: #include the real header instead ("v8world/Joints2008.h") and use its members; for an unknown member use the real class plus an `// INFERRED:` offset access through a char* cast.
## Previous source:
```cpp
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include "v8datamodel/JointInstance.h"

namespace RBX
{
	// INFERRED: Joints2008.h conflicts with the other headers, so GlueJoint is only declared
	// here. Its constructor (??0GlueJoint@RBX@@QAE@XZ, 0x00646b60) is defined elsewhere, and the
	// padding gives sizeof == 0x120 to match the original allocation.
	class GlueJoint
	{
	public:
		GlueJoint();
	private:
		char Local_005e49a0_pad[0x120];
	};

	// INFERRED: the 2008 build derives from JointInstance (not AutoJoint); the default
	// ctor allocates a GlueJoint and passes it to the Joint* constructor.
	Glue::Glue()
		: DescribedCreatable<Glue, JointInstance, sGlue>(reinterpret_cast<Joint*>(new GlueJoint()))
	{
	}
}

```
Fix and answer with the full corrected file in one cpp fenced block.