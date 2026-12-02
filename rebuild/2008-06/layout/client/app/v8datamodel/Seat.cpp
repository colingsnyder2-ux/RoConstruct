// =============================================================================
// Seat.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/Seat.cpp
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

// 2008-06 native RBX::Seat (inactive): one original unit (0063c430..0063d710; classDescriptor 005c3a40, doDeclare
// 005bfe90 / callDoDeclare 005c0060, atexit 007fe6a0). Evidence in native-headers/v8datamodel/Seat.h.
// Verified by tests/record_native_seat.py.
#include "v8datamodel/Seat.h"
#include "v8datamodel/JointInstance.h"
#include "humanoid/Humanoid.h"
#include "v8world/Primitive.h"
#include "v8world/Assembly.h"
#include "v8world/AssemblyLayout.h" // 2008 Assembly +0x24 root clump / Clump +0x1c root primitive (donor offsets differ)
#include <G3D/System.h>
#include <boost/bind.hpp>

namespace RBX
{
	char sSeat[] = "Seat"; // 00961598 (doDeclare 005bfe90, classDescriptor 005c3a40, Seat::Seat 0063d515)

	// Template members the shared headers only declare (same definitions as SpawnLocation.cpp / Team.cpp).
	template<class C, class D, const char* N>
	FactoryProduct<C, D, N>::FactoryProduct() : D() {}

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::className() { return Name::declare<N>(); }

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::getClassName() const { return className(); }

	template<class C, class D, const char* N>
	DescribedCreatable<C, D, N>::DescribedCreatable()
		: Reflection::Described<C, N, FactoryProduct<C, D, N> >() {}

	// 0063d0d0 (vtable slot 12, the only slot that differs from PartInstance's): no base-class call in the 2008 body.
	// oldProvider -> connection::disconnect 00595230 of seatTouched (+0x3e8); newProvider -> PartInstance::event_Touched
	// (00976164) connect 004a3340 with group 10 of boost::bind(&Seat::onEvent_seatTouched 0063cf30, this, _1) (slot
	// constructor 0063ce60, function assign_to 0063cd30), scoped_connection::operator= 00595540, ~connection 00595370,
	// ~slot 0049f710. Donor shape: tools/openrbx v8datamodel/Seat.cpp (which also calls Instance::onServiceProvider and
	// tests the providers the other way round).
	void Seat::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
	{
		if (oldProvider)
			seatTouched.disconnect();

		if (newProvider)
			seatTouched = PartInstance::event_Touched.connect(this, boost::bind(&Seat::onEvent_seatTouched, this, _1), 10);
	}

	// 0063d390 (459 bytes, ret 4): byte-identical (relocs masked). Not credited: part-embedded PartInstance.h now
	// declares the setName override 00598c20 (batch 41), but its body is still unproven, and the shared reference
	// bindings map PVInstance::onChildRemoving to 00584fc0 (ModelInstance; the original slot holds the ICF body 00608a60).
	Seat::Seat()
		: sleepTime(0.0)
	{
		setName(sSeat);
	}

	void Seat::onEvent_humanoidSeated(bool active)
	{
		if (!active)
		{
			humanoidSeated.disconnect();
			sleepTime = G3D::System::getLocalTime();
			if (weld)
			{
				weld->setParent(NULL);
				weld->setPart0(NULL);
				weld->setPart1(NULL);
				weld.reset();
			}
		}
	}

	// 0063c8a0 (829 bytes; donor tools/rbxgs v8datamodel/Seat.cpp seatCharacter plus the 2008 torso placement).
	// PartInstance::getCoordinateFrame 00598cb0, CoordinateFrame ctor 004782d0 / lookAt 00518b90 / operator* 00476700 /
	// inverse 00478330 / toObjectSpace 0060e8f0, Humanoid::getTorsoPrimitive 005d90a0, Primitive::getAssembly 005e7570
	// then the inline root clump (+0x24) root primitive (+0x1c), Primitive::setCoordinateFrame 005e8200 /
	// getCoordinateFrame 005e82c0 / setVelocity 005e7760 with the inline Velocity::zero() static (0097d568, guard
	// 0097d580, Velocity ctor 00614170), Creatable<Instance>::create<Weld> 004b2620, "SeatWeld" 00849cf4, AutoJoint
	// setPart0/setPart1/setC0/setC1 005e4450/005e4470/005e4490/005e44c0, Humanoid::getTorso 005d8b10,
	// Instance::setParent 0055a8f0.
	void Seat::seatCharacter(Humanoid* humanoid)
	{
		G3D::CoordinateFrame seatCoord = getCoordinateFrame(); // INFERRED: copy kept by the target (never read)

		G3D::CoordinateFrame C0;
		C0.lookAt(G3D::Vector3(0.0f, -1.0f, 0.0f), G3D::Vector3(0.0f, 0.0f, -1.0f));
		C0.translation = G3D::Vector3(0.0f, 3.0f, 0.0f);

		G3D::CoordinateFrame C1;
		C1.lookAt(G3D::Vector3(0.0f, -1.0f, 0.0f), G3D::Vector3(0.0f, 0.0f, -1.0f));
		C1.translation = G3D::Vector3(0.0f, 0.6f, 0.0f);

		G3D::CoordinateFrame seatWeld = getCoordinateFrame() * C0;
		G3D::CoordinateFrame torsoCoord = seatWeld * C1.inverse();

		Primitive* torsoPrim = humanoid->getTorsoPrimitive();
		Primitive* root = AssemblyLayout::getRootPrimitive(torsoPrim->getAssembly()); // getRootClump()->getRootPrimitive()
		if (root == torsoPrim)
		{
			torsoPrim->setCoordinateFrame(torsoCoord);
			torsoPrim->setVelocity(Velocity::zero());
		}
		else
		{
			G3D::CoordinateFrame rootOffset = torsoPrim->getCoordinateFrame().toObjectSpace(root->getCoordinateFrame());
			G3D::CoordinateFrame rootCoord = torsoCoord * rootOffset;
			root->setCoordinateFrame(rootCoord);
			root->setVelocity(Velocity::zero());
		}

		// INFERRED: both products are computed and discarded by the target (a compiled-out consistency check).
		G3D::CoordinateFrame seatWeldCoord = getCoordinateFrame() * C0;
		G3D::CoordinateFrame torsoWeldCoord = torsoPrim->getCoordinateFrame() * C1;

		weld = Creatable<Instance>::create<Weld>();
		weld->setName("SeatWeld");
		weld->setPart0(this);
		weld->setPart1(humanoid->getTorso());
		weld->setC0(C0);
		weld->setC1(C1);
		weld->setParent(this);
	}
}

namespace RBX {
class Seat;
class PartInstance;
extern char sSeat[];

template<class Class, class Base, const char* ClassName>
class FactoryProduct;
}

typedef RBX::FactoryProduct<RBX::Seat, RBX::PartInstance, RBX::sSeat> SeatFactoryProduct;

// INFERRED: Storage view exposes the hidden most-derived argument of RBX::PartInstance::PartInstance().
struct SeatFactoryProductStorage {
    unsigned char data[0x404];
    void __thiscall constructPartInstanceBase(int mostDerived);
};

#pragma comment(linker, "/alternatename:?constructPartInstanceBase@SeatFactoryProductStorage@@QAEXH@Z=??0PartInstance@RBX@@QAE@XZ")

extern "C" {
extern char g_00849e6c[];
extern char g_00846144[];
extern char g_00849c8c[];
extern char g_00849c7c[];
extern char g_00849c74[];
extern char g_00849c6c[];
extern char g_00849c5c[];
extern char g_00849c4c[];
extern char g_00849c3c[];
extern char g_00849c2c[];
extern char g_00849c1c[];
extern char g_00849c0c[];
extern char g_00849c00[];
extern char g_00849bf0[];
extern char g_00849be4[];
extern char g_00849bcc[];
extern char g_00849bc0[];
extern char g_00849bb8[];
extern char g_00849b9c[];
}

// MSVC 2008 byte match unverified for this translation unit.
extern "C" SeatFactoryProduct* __fastcall fn_0063c650(SeatFactoryProduct* self, int unusedEdx, int initialize)
{
    volatile int state = 0;
    unsigned char* data = reinterpret_cast<SeatFactoryProductStorage*>(self)->data;

    if (initialize) {
        *(int*)(data + 0x134) = reinterpret_cast<int>(g_00849e6c);
        *(int*)(data + 0x400) = reinterpret_cast<int>(g_00846144);
    }

    reinterpret_cast<SeatFactoryProductStorage*>(self)->constructPartInstanceBase(0);

    int* table = *(int**)(data + 0x134);
    *(int*)(data + 0x000) = reinterpret_cast<int>(g_00849c8c);
    *(int*)(data + 0x010) = reinterpret_cast<int>(g_00849c7c);
    *(int*)(data + 0x014) = reinterpret_cast<int>(g_00849c74);
    *(int*)(data + 0x020) = reinterpret_cast<int>(g_00849c6c);
    *(int*)(data + 0x024) = reinterpret_cast<int>(g_00849c5c);
    *(int*)(data + 0x044) = reinterpret_cast<int>(g_00849c4c);
    *(int*)(data + 0x064) = reinterpret_cast<int>(g_00849c3c);
    *(int*)(data + 0x084) = reinterpret_cast<int>(g_00849c2c);
    *(int*)(data + 0x0a4) = reinterpret_cast<int>(g_00849c1c);
    *(int*)(data + 0x0c4) = reinterpret_cast<int>(g_00849c0c);
    *(int*)(data + 0x130) = reinterpret_cast<int>(g_00849c00);
    *(int*)(data + 0x1a0) = reinterpret_cast<int>(g_00849bf0);
    *(int*)(data + 0x1c0) = reinterpret_cast<int>(g_00849be4);
    *(int*)(data + 0x1cc) = reinterpret_cast<int>(g_00849bcc);

    *(int*)(data + table[1] + 0x134) = reinterpret_cast<int>(g_00849bc0);
    *(int*)(data + (*(int**)(data + 0x134))[2] + 0x134) = reinterpret_cast<int>(g_00849bb8);
    *(int*)(data + (*(int**)(data + 0x134))[3] + 0x134) = reinterpret_cast<int>(g_00849b9c);

    int offset = (*(int**)(data + 0x134))[1];
    *(int*)(data + offset + 0x130) = offset - 0x2b8;
    offset = (*(int**)(data + 0x134))[2];
    *(int*)(data + offset + 0x130) = offset - 0x2c0;
    offset = (*(int**)(data + 0x134))[3];
    *(int*)(data + offset + 0x130) = offset - 0x2c8;

    return self;
}

struct Local_0063c870 { int a, b, c, d, e; };
struct Local_0063c870_arg { int pad[4]; };
// INFERRED: bind_t built from pmf (3 dwords), empty placeholder, object ptr
extern "C" Local_0063c870* fn_0063c870(Local_0063c870* out, int a, int b, int c, int d)
{
    Local_0063c870_arg tmp;
    out->a = a;
    out->b = b;
    out->c = c;
    out->d = tmp.pad[3];
    out->e = d;
    return out;
}
