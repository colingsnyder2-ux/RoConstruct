// Seat.cpp
// Seat part that welds a touching character into a sitting position.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/Seat.h"
#include "v8datamodel/JointInstance.h"
#include "humanoid/Humanoid2008.h"
#include "v8world/AssemblyLayout.h"
#include "v8datamodel/Workspace.h"
#include "reflection/reflection.inl"

namespace RBX
{
	char sSeat[] = "Seat"; // 00961598 (doDeclare 005bfe90, classDescriptor 005c3a40, Seat::Seat 0063d515)

	// Connects or disconnects the seat's touch handler as it joins or leaves the game.
	// 0063d0d0
	void Seat::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
	{
		if (oldProvider)
			seatTouched.disconnect();

		if (newProvider)
			seatTouched = PartInstance::event_Touched.connect(this, boost::bind(&Seat::onEvent_seatTouched, this, _1), 10);
	}

	// 0063d390
	Seat::Seat()
		: sleepTime(0.0)
	{
		setName(sSeat);
	}

	// Removes the seat weld when the humanoid stands up and starts the re-seat cooldown.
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

	// Positions the torso on the seat and welds it there.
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

	// Seats a living, standing humanoid that touches the seat after the cooldown.
	void Seat::onEvent_seatTouched(boost::shared_ptr<Instance> other)
	{
		if (G3D::System::getLocalTime() - sleepTime > 3.0 && !weld)
		{
			if (Instance* parent = other->getParent())
			{
				Humanoid* humanoid = Humanoid::modelIsCharacter(parent);
				if (humanoid && humanoid->getTorso() && !humanoid->getDead() && !humanoid->getSit()
					&& Workspace::contextInWorkspace(humanoid->getTorso()) && Workspace::contextInWorkspace(this))
				{
					humanoidSeated.disconnect();
					seatCharacter(humanoid);
					humanoid->setSit(true);
					humanoidSeated = Humanoid::event_Seated.connect(humanoid, boost::bind(&Seat::onEvent_humanoidSeated, this, _1), 10);
				}
			}
		}
	}
}
