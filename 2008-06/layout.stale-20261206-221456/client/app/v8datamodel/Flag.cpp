// 2008-06 native RBX::Flag (inactive): the clone/timer/stand half of the original Flag unit (00618380..00619a60).
// Flag.cpp (read-only, another contributor) holds the descriptor, constructor, destructor and accessors; this unit
// adds doUglyPeriodicCloneHack 00618f70, onServiceProvider 006194a0 and onChildAdded 00619970. Shapes follow the
// donor Flag.cpp; every call target below is read from the 2008-06 bodies (identity registry names in comments).
#include "v8datamodel/Flag.h"
#include "v8datamodel/FlagStand.h"
#include "v8datamodel/FlagStandService.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/TimerService.h"
#include "util/RunStateOwner.h"
#include <boost/bind.hpp>

namespace RBX
{
	// 00618f70: evilClone = clone() (Instance::clone 00559350, shared_count::operator= 004025b0); re-arms the
	// timer (TimerService::delay 005d6e10, 2.0 at 00826fd0) only while the flag has no children (+0x108 children).
	void Flag::doUglyPeriodicCloneHack()
	{
		evilClone = clone();

		if (timer && numChildren() == 0)
		{
			timer->delay(boost::bind(&Flag::doUglyPeriodicCloneHack, shared_from(this)), 2.0);
		}
	}

	// 006194a0: create<TimerService> 00492020, delay 005d6e10, connection::disconnect 00595230,
	// create<RunService> 004530f0 (runState +0x1b4 == RS_RUNNING), create<FlagStandService>(this) 00619450,
	// FindStandWithFlag 0062bfc0, FindClosestEmptyStandForFlag 0062c2e0, FlagStand::AffixFlag 0062bdc0.
	void Flag::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
	{
		if (!oldProvider)
		{
			timer = ServiceProvider::create<TimerService>(newProvider);
			timer->delay(boost::bind(&Flag::doUglyPeriodicCloneHack, shared_from(this)), 2.0);
		}

		if (!newProvider)
		{
			flagTouched.disconnect();
			RunService* runService = ServiceProvider::create<RunService>(oldProvider);

			if (runService->getRunState() == RS_RUNNING)
			{
				if (Instance* evilC = evilClone.get())
				{
					Flag* flag = dynamic_cast<Flag*>(evilC);
					flag->getHandle();

					FlagStandService* flagStandService = ServiceProvider::create<FlagStandService>(this);
					if (!flagStandService->FindStandWithFlag(flag))
					{
						if (FlagStand* flagStand = flagStandService->FindClosestEmptyStandForFlag(flag))
						{
							flagStand->AffixFlag(flag);
						}
					}
				}
			}
		}
	}

	// 00619970: dynamic_cast<PartInstance*>, Tool::getHandle 005fd760, event_Touched (00976164)
	// TSignalDesc::connect 004a3340 with priority 10, scoped_connection::operator= 00595540.
	void Flag::onChildAdded(Instance* instance)
	{
		if (dynamic_cast<PartInstance*>(instance))
		{
			if (PartInstance* handle = getHandle())
			{
				flagTouched = PartInstance::event_Touched.connect(handle, boost::bind(&Flag::onEvent_flagTouched, this, _1), 10);
			}
		}
	}
}

// 2008-06 native RBX::Flag (inactive): part of the original Flag unit (00618380..00619a60, initializer 007f7cc0,
// atexit 00800310). Evidence in native-headers/v8datamodel/Flag.h.
// Built against the native v8datamodel/Tool.h and Hopper.h (Tool / BackpackItem with the 2008 const-char-array
// DescribedCreatable); tests/record_native_flag_family.py verifies every row and the Flag vtables.
#include "Network/Player.h"



namespace RBX
{
	const char sFlag[] = "Flag"; // 00843c90 (doDeclare 005a0320, classDescriptor 005c3880, constructor setName)

	// Template members the shared headers only declare (same definitions as Team.cpp / SpawnLocation.cpp).
	template<class C, class D, const char* N>
	FactoryProduct<C, D, N>::FactoryProduct() : D() {}

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::className() { return Name::declare<N>(); }

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::getClassName() const { return className(); }

	template<class C, class D, const char* N>
	DescribedCreatable<C, D, N>::DescribedCreatable()
		: Reflection::Described<C, N, FactoryProduct<C, D, N> >() {}

	// Dynamic initializer 007f7cc0.
	static Reflection::PropDescriptor<Flag, BrickColor> prop_Color("TeamColor", "Data", &Flag::getTeamColor, &Flag::setTeamColor, Reflection::PropertyDescriptor::STANDARD);

	BrickColor Flag::getTeamColor() const
	{
		return teamColor;
	}

	bool Flag::canBePickedUpByPlayer(Network::Player* p)
	{
		return p->getNeutral() ? false : (p->getTeamColor() != getTeamColor());
	}

	Flag::~Flag()
	{
	}

	Flag::Flag()
		: timer(NULL)
	{
		setName(sFlag);
	}

	void Flag::setTeamColor(BrickColor color)
	{
		teamColor = color;
		raisePropertyChanged(prop_Color);
	}
}

// Name registrations emitted by this unit (bytes and sX relocation identity proven against the 2008-06 client).
template void RBX::Name::callDoDeclare<RBX::sFlag>();


namespace RBX {
}

// 006195b0: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "humanoid/Humanoid.h"
#include "Network/Players.h"
#include "util/Name.h"

namespace RBX
{
	void Flag::onEvent_flagTouched(boost::shared_ptr<Instance> other)
	{
		Instance* parent = other->getParent();

		Humanoid* humanoid = Humanoid::modelIsCharacter(parent);
		if (!humanoid)
			return;

		Network::Player* player = Network::Players::getPlayerFromCharacter(parent);
		if (!player)
			return;

		if (player->getNeutral() != false)
			return;

		BrickColor current = teamColor;
		if (player->getTeamColor() != current)
			return;

		FlagStandService* fss = ServiceProvider::create<FlagStandService>(this);
		if (!fss->FindStandWithFlag(this))
		{
			if (FlagStand* fs = fss->FindClosestEmptyStandForFlag(this))
			{
				fs->AffixFlag(this);
			}
		}
	}
}

// INFERRED: BoundProp<TextureId,1> object at 0x97bf20 (vptr at +0, owned pointer at +0x18);
// the dtor deletes the pointer and resets the vptr to the base vtable at 0x80b730.
// INFERRED: globals are modelled as raw extern slots because no native header declares the object.
#include <new>

extern void* g_0097bf20;
extern void* g_0097bf38;
extern char g_0080b730[];

extern "C" void fn_00800310(void)
{
    if (g_0097bf38)
        ::operator delete(g_0097bf38);
    g_0097bf20 = g_0080b730;
}

// INFERRED: type descriptors 0x92907c (source) / 0x92e15c (target) are unnamed; stand-in polymorphic classes.
struct Node {
    virtual ~Node() {}
    char pad[0x100];   // INFERRED: pad so parent sits at +0x104 (vptr at +0)
    Node* parent;
};
struct FoundNode : Node {};

extern "C" void* __fastcall fn_0045de20(void* self, int unusedEdx);

// INFERRED: walks parent chain to first ancestor castable to FoundNode, returns fn_0045de20(it)
extern "C" void* fn_005a3330(Node* node)
{
    for (; node; node = node->parent) {
        FoundNode* hit = dynamic_cast<FoundNode*>(node);
        if (hit)
            return fn_0045de20(hit, 0);
    }
    return 0;
}
