// INFERRED: RBX::CleanStage::sub_0064a400 (placeholder name for 0064a400 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "v8world/CleanStage2008.h"
#include "v8world/JointStage2008.h"
#include "v8world/Primitive2008.h"

void RBX::CleanStage::sub_0064a400(RBX::Primitive* p)
{
	((RBX::JointStage*)getDownstream())->onPrimitiveRemoving(p);
	p->removeFromPipeline(this);
}

// 0064a4d0: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "AppUnit658/Edge.h"
#include "util/Name.h"

namespace RBX {

void CleanStage::onEdgeAdded(Edge* edge)
{
	edge->putInStage(this);
	if (edge->getPrimitive(0) && edge->getPrimitive(1) && edge->getPrimitive(0) != edge->getPrimitive(1))
		static_cast<CleanStage*>(getDownstream())->onEdgeAdded(edge);
}

}

// INFERRED: no class headers were provided. This is a minimal local hierarchy
// where ControllerService has a primary base of 20 bytes (vptr + 16 bytes)
// and a secondary polymorphic base at offset 20 with a virtual destructor.
// The compiler then emits the `vector deleting destructor'`adjustor{20}'
// thunk (sub ecx,0x14 ; jmp real vector deleting dtor) for the secondary
// base's vtable slot. An out-of-line constructor is defined so the vtables
// (and therefore the deleting destructor and its adjustor thunk) are emitted.

namespace RBX {

class ControllerServicePrimaryBase {
public:
    virtual ~ControllerServicePrimaryBase() {}
    int pad[4];
};

class ControllerServiceSecondaryBase {
public:
    virtual ~ControllerServiceSecondaryBase() {}
};

class ControllerService : public ControllerServicePrimaryBase,
                          public ControllerServiceSecondaryBase {
public:
    ControllerService();
    virtual ~ControllerService();
};

// INFERRED: constructor present only to force vtable emission in this TU.
ControllerService::ControllerService()
{
}

ControllerService::~ControllerService()
{
}

} // namespace RBX

// INFERRED: no class header was available. The target is the this-adjusting
// thunk: it subtracts 0x14 from this, then jumps to the primary vector deleting
// destructor. MSVC emits such a thunk when a class overrides a virtual
// destructor that comes from a secondary base at offset 20. The layout below
// is a minimal local reconstruction that makes the compiler generate that thunk.

namespace RBX {

// INFERRED: primary base, 20 bytes (vptr + 16 bytes of data)
struct DebugSettingsPrimaryBase {
    virtual void primaryVirtual() {}
    char pad[16];
};

// INFERRED: secondary base at offset 20 with the virtual destructor
struct DebugSettingsSecondaryBase {
    virtual ~DebugSettingsSecondaryBase() {}
};

class DebugSettings : public DebugSettingsPrimaryBase, public DebugSettingsSecondaryBase {
public:
    DebugSettings();
    virtual ~DebugSettings();
    virtual void primaryVirtual() {}
};

DebugSettings::~DebugSettings() {}

// The out-of-line constructor forces the vtable to be emitted, and with it
// the `adjustor{20}' vector deleting destructor thunk.
DebugSettings::DebugSettings() {}

} // namespace RBX

// INFERRED: The target is a compiler-generated adjustor thunk: it subtracts 0x14 from
// `this` and jumps to FaceInstance's vector deleting destructor. No class headers were
// provided, so the thunk cannot be written directly. Instead this file declares a
// minimal layout in which FaceInstance has a primary base followed by a secondary
// polymorphic base at offset 20. With that layout MSVC emits
// `??_EFaceInstance@RBX@@WBE@AEPAXI@Z` itself.
// The bases, field sizes and names are guesses.

namespace RBX {

struct PrimaryBase {           // INFERRED: vptr + 16 bytes of data = 20 bytes
    int pad[4];
    virtual ~PrimaryBase() {}
};

struct SecondaryBase {         // INFERRED: sits at offset 20 in FaceInstance
    virtual ~SecondaryBase() {}
};

class FaceInstance : public PrimaryBase, public SecondaryBase {
public:
    FaceInstance();
    virtual ~FaceInstance() {}
};

// Out-of-line constructor: forces the vtable to be emitted, and with it the
// adjustor{20} deleting-destructor thunk.
FaceInstance::FaceInstance() {}

} // namespace RBX

// INFERRED: no headers were provided, so the real RBX::ForceField hierarchy is unknown.
// The target is a compiler-generated adjustor thunk (sub ecx,16; jmp to the real vector
// deleting destructor at 0x62d8d0). It cannot be written directly, so a class with a
// secondary polymorphic base at offset 16 and an out-of-line virtual destructor is
// modelled; the compiler then emits ??_EForceField@RBX@@WBA@AEPAXI@Z.

namespace RBX {

// INFERRED: primary base, 16 bytes (vptr + 12 bytes of data)
struct ForceFieldPrimaryBase {
    ForceFieldPrimaryBase() {}
    virtual ~ForceFieldPrimaryBase() {}
    int pad[3];
};

// INFERRED: secondary base located at offset 16
struct ForceFieldSecondaryBase {
    ForceFieldSecondaryBase() {}
    virtual ~ForceFieldSecondaryBase() {}
};

class ForceField : public ForceFieldPrimaryBase, public ForceFieldSecondaryBase {
public:
    ForceField();
    virtual ~ForceField();
};

// INFERRED: out-of-line constructor so the vtable (and its adjustor thunks) is emitted here
ForceField::ForceField()
{
}

ForceField::~ForceField()
{
}

} // namespace RBX

// INFERRED: no Hat header is available. The target is the compiler-generated
// `vector deleting destructor'`adjustor{16}' thunk (sub ecx,0x10 ; jmp real
// vector-deleting-dtor). It is emitted when Hat has a virtual destructor and a
// secondary polymorphic base at offset 16. The layout below is a local
// reconstruction that makes the compiler generate that thunk.

namespace RBX {

// INFERRED: primary polymorphic base, 16 bytes (vptr + 12 bytes of data)
class HatPrimaryBase {
public:
    HatPrimaryBase();
    virtual ~HatPrimaryBase();
    int pad[3];
};

// INFERRED: secondary polymorphic base placed at offset 16 inside Hat
class HatSecondaryBase {
public:
    HatSecondaryBase();
    virtual ~HatSecondaryBase();
};

class Hat : public HatPrimaryBase, public HatSecondaryBase {
public:
    Hat();
    virtual ~Hat();   // INFERRED: defined elsewhere (real Hat destructor)
};

// Out-of-line constructor makes the compiler emit the vtable, which in turn
// emits the destructor adjustor thunk for the secondary base.
Hat::Hat()
{
}

} // namespace RBX

// 00645450: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "humanoid/HumanoidState.h"

namespace RBX {
namespace HUMAN {

void __cdecl HumanoidState::stepState(std::auto_ptr<HumanoidState>& state, float dt, Controller* controller)
{
	state->preStep(dt);
	transition(state, dt);
	state->onStep(dt, controller);
}

}
}
