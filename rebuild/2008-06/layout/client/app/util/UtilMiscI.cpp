// 2008-06 native RBX::Network::PhysicsSender step/sendPackets recovery (inactive).
// Layout and virtual identities: native-headers/Network/PhysicsSenders2008.h.
// Statement order follows the byte-exact mined analogs; all object access uses the native classes.
#include "Network/PhysicsSenders2008.h"
#include "Network/Replicator2008.h"
#include "Network/NetworkSettings.h"
#include "Network/Player.h"
#include "AppUnit49C_2008/Streaming2008.h"
#include "v8datamodel/ModelInstance.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/PhysicsService.h"
#include "v8tree/Service.h"
#include "reflection/signal.h"
#include <RakPeerInterface.h>
#include <GetTime.h>
#include <boost/bind.hpp>
#include <algorithm>

namespace
{
	// Mutable .data float 0093cc40 in the client.
	float physicsResetValue = 2.0f;

	// 004c9cf0: the modifier bound by sendPackets at 004cd02d.
	void resetPhysicsItem(RBX::Network::PhysicsSender::PartItem& item)
	{
		item.lastFrame = item.part->getCoordinateFrame();
		item.accumulated = physicsResetValue;
		item.lastSendStep = 0;
	}
}

namespace RBX
{
	namespace Network
	{
		int PhysicsSender::sendPackets(int maxPackets)
		{
			PartItems::nth_index<1>::type& index = items.get<1>();
			PartItems::nth_index<1>::type::iterator& cursor = nextItem;
			unsigned int maxBytes = this->replicator->peer->GetMTUSize(this->replicator->remotePlayerId);
			maxBytes += NetworkSettings::singleton().physicsMtuAdjust;
			RakNet::BitStream packet(maxBytes);
			int packets = 0;
			bool open = false;

			while (cursor != index.end())
			{
				if (!open)
				{
					if (packets >= maxPackets)
						break;
					packet.Reset();
					++packets;
					open = true;
					packet << (unsigned char)24;
					packet << (int)RakNet::GetTime();
					packet << (unsigned char)80;
				}

				PartItem snapshot(*cursor);
				if (!writePhysicsSnapshot(packet, snapshot))
				{
					++cursor;
					continue;
				}

				if (snapshot.part->getPrimitive()->getAssembly())
				{
					snapshot.accumulated = physicsResetValue;
					snapshot.lastFrame = snapshot.part->getCoordinateFrame();
					index.modify(cursor, boost::bind(&resetPhysicsItem, _1));
					++cursor;
				}
				else
				{
					cursor = index.erase(cursor);
				}

				if ((unsigned int)packet.GetNumberOfBytesUsed() > maxBytes)
				{
					this->replicator->serializeId(packet, 0);
					this->replicator->peer->Send(&packet, MEDIUM_PRIORITY, RELIABLE_SEQUENCED, 0,
						this->replicator->remotePlayerId, false);
					open = false;
				}
			}

			if (open)
			{
				this->replicator->serializeId(packet, 0);
				this->replicator->peer->Send(&packet, MEDIUM_PRIORITY, RELIABLE_SEQUENCED, 0,
					this->replicator->remotePlayerId, false);
			}
			return packets;
		}

		void PhysicsSender::step()
		{
			if (!physicsService)
			{
				physicsService = shared_from(ServiceProvider::create<PhysicsService>(replicator));
				std::for_each(physicsService->parts.begin(), physicsService->parts.end(),
					boost::bind(&PhysicsSender::addPhysicsInstance, this,
						boost::bind(&shared_from<Instance>, _1)));
				partAddedConnection = PhysicsService::eventAdded.connect(physicsService.get(),
					boost::bind(&PhysicsSender::addPhysicsInstance, this, _1), 10);
			}

			++stepCount;
			ModelInstance* character = 0;
			G3D::CoordinateFrame playerFrame;
			Player* player = this->replicator->findTargetPlayer();
			if (player)
			{
				character = player->getCharacter();
				if (character)
				{
					PartInstance* primary = character->getPrimaryPart();
					if (primary)
						playerFrame = primary->getCoordinateFrame();
				}
			}

			int budget = NetworkSettings::singleton().physicsReplicationUpdateRate / 30;
			if (!budget)
				budget = 1;
			PartItems::nth_index<2>::type& index = items.get<2>();
			while (budget > 0)
			{
				PartItems::nth_index<2>::type::iterator next = index.begin();
				if (next == index.end())
					break;
				PartItem snapshot(*next);
				if (snapshot.lastSendStep > 0)
					--budget;
				if (snapshot.update(playerFrame, character, stepCount))
					index.replace(next, snapshot);
				else
					break;
			}
			nextItem = items.get<1>().begin();
		}
	}
}

// 0040d210 ??$create@VClasses@Metadata@Reflection@RBX@@@?$Creatable@VInstance@RBX@@@RBX@@SA?AV?$shared_ptr@VClasses@Metadata@Reflec: explicit template instantiation (template_instances.py, byte-proved standalone)
#include "reflection/Metadata.h"
#include "util/Object.h"

template boost::shared_ptr<RBX::Reflection::Metadata::Classes> RBX::Creatable<RBX::Instance>::create<RBX::Reflection::Metadata::Classes>();

// 0040d5e0 ?create@Creator@?$FactoryProduct@VClasses@Metadata@Reflection@RBX@@VInstance@4@$1?sClasses@234@3PADA@RBX@@UBE?AV?$shared: explicit template instantiation (template_instances.py, byte-proved standalone)

namespace RBX
{
	// util/Object.h declares Creator::create() only (definition as in AppUnit400_2008Creators.cpp).
	template<typename Class, typename DerivedClass, const char* ClassName>
	boost::shared_ptr<Object> FactoryProduct<Class, DerivedClass, ClassName>::Creator::create() const
	{
		return Creatable<Instance>::create<Class>();
	}
}
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Reflection::Metadata::Classes, RBX::Instance, RBX::Reflection::Metadata::sClasses>::Creator::create() const;

// 2008-06 native Creatable / FactoryProduct template instances of the application range 00400000..0040c000
// (inactive). Verified by tests/record_native_app_unit400_2008.py. All headers are read-only here.
//
// The rows lie in the COMDAT run of the unit whose static initializers 007ee760..007eebe0 declare the class names
// (Name::doDeclare rows, AppUnit400_2008Names.cpp). Each class has up to four bodies, in link order:
//   * boost::detail::shared_count(C*, Creatable<Instance>::Deleter) (131 B);
//   * boost::shared_ptr<C>(C*, Creatable<Instance>::Deleter) (171 B, the enable_shared_from_this hook-up);
//   * Creatable<Instance>::create<C>() (120 B: malloc(sizeof(C)), C(), shared_ptr<C>(p, Deleter()));
//   * FactoryProduct<C, D, N>::Creator::create() const (175 B, slot 0 of the Creator vtable): calls
//     Creatable<Instance>::create<C>() and returns it as shared_ptr<Object>.
// Classes in link order: RunService (00405e60..), DebugSettings (00406ed0, 00407450, 00407820, 00408ce0),
// CRenderSettings (00408d90..00408f50), Team (00409000..), Network::Player (00409270..), Selection (004094e0..).
// sizeof(C) comes from the native headers and is checked by the malloc size each create<C> passes.
#include "util/RunStateOwner.h"
#include "v8datamodel/DebugSettings.h"
#include "CRenderSettings.h"
#include "v8datamodel/Team.h"
#include "v8datamodel/Selection.h"


template boost::shared_ptr<RBX::RunService> RBX::Creatable<RBX::Instance>::create<RBX::RunService>();
template boost::shared_ptr<RBX::DebugSettings> RBX::Creatable<RBX::Instance>::create<RBX::DebugSettings>();
template boost::shared_ptr<CRenderSettings> RBX::Creatable<RBX::Instance>::create<CRenderSettings>();
template boost::shared_ptr<RBX::Team> RBX::Creatable<RBX::Instance>::create<RBX::Team>();
template boost::shared_ptr<RBX::Network::Player> RBX::Creatable<RBX::Instance>::create<RBX::Network::Player>();
// Selection: create<Selection> 00409620 (malloc 0x174, Selection() 00568180; with shared_ptr<Selection>(Selection*,
// Deleter) 00409570) and its Creator 004096a0. This unit is the one owner of the create<Selection> instance.
template boost::shared_ptr<RBX::Selection> RBX::Creatable<RBX::Instance>::create<RBX::Selection>();

template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::RunService, RBX::Instance, RBX::sRunService>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::DebugSettings, RBX::GlobalSettings::Item, RBX::sDebugSettings>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<CRenderSettings, RBX::GlobalSettings::Item, sRenderSettings>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Team, RBX::Instance, RBX::sTeam>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Network::Player, RBX::Instance, RBX::Network::sPlayer>::Creator::create() const;
// 004096a0
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Selection, RBX::Instance, RBX::sSelection>::Creator::create() const;

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class boost::shared_ptr<CRenderSettings>;
template class boost::shared_ptr<RBX::DebugSettings>;
template class boost::shared_ptr<RBX::Network::Player>;

// 2008-06 native ServiceProvider / Creatable template instances for Stats::StatsService in the CRobloxReportView unit
// (application range 00454000..00460000, inactive). Verified by tests/record_native_app_unit454_2008.py. All headers
// are read-only here.
//
// The rows lie in the COMDAT run of the CRobloxReportView unit (vtable 0081888c), whose setDataModel 00458700 calls
// dataModel->create<Stats::StatsService>():
//   * ServiceProvider::doGetClassIndex<StatsService>() 00455ea0 (91 B, `static size_t index = newIndex()`, newIndex
//     00572690) and callDoGetClassIndex<StatsService>() 00456400 (5 B, a tail jump);
//   * ServiceProvider::find<StatsService>() const 00457b60 (320 B): getClassIndex (call_once 00557330 on 00456400),
//     serviceArray (+0x190) resize / lookup, findServiceByClassName(className()) 00572a90, the serviceArray store;
//   * ServiceProvider::create<StatsService>() const 00458610 (228 B): find, else Creatable<Instance>::create, the
//     serviceArray store and setParent(this) 0055a8f0;
//   * Creatable<Instance>::create<StatsService>() 00458590 (120 B: malloc 0x130, StatsService() 00458520) and
//     shared_ptr<StatsService>(StatsService*, Creatable<Instance>::Deleter) 00456f10 (171 B).
// v8tree/Service.h and util/Object.h declare these templates without bodies; the definitions below are the ones
// AppUnit48C_2008Services.cpp uses.
#include <boost/thread/once.hpp>
#include "stats/Stats.h"

namespace RBX
{
	template<class D, const char* N>
	const Name& NonFactoryProduct<D, N>::className() { return Name::declare<N>(); }

	template<class Class> size_t ServiceProvider::doGetClassIndex() { static size_t index = newIndex(); return index; }
	template<class Class> void ServiceProvider::callDoGetClassIndex() { doGetClassIndex<Class>(); }
	template<class Class> size_t ServiceProvider::getClassIndex()
	{
		static boost::once_flag flag = BOOST_ONCE_INIT;
		boost::call_once(&callDoGetClassIndex<Class>, flag);
		return doGetClassIndex<Class>();
	}

	template<class Class> Class* ServiceProvider::find() const
	{
		size_t index = getClassIndex<Class>();
		Class* service;
		if (index + 1 > serviceArray.size())
		{
			serviceArray.resize(index + 1, boost::shared_ptr<Instance>());
			service = NULL;
		}
		else
		{
			service = static_cast<Class*>(serviceArray[index].get());
			if (service != NULL)
				return service;
		}
		boost::shared_ptr<Instance> item = findServiceByClassName(Class::className());
		if (!item)
			return NULL;
		service = static_cast<Class*>(item.get());
		serviceArray[index] = item;
		return service;
	}

	template<class Class> Class* ServiceProvider::create() const
	{
		Class* service = find<Class>();
		if (service == NULL)
		{
			boost::shared_ptr<Class> value = Creatable<Instance>::create<Class>();
			service = value.get();
			size_t index = getClassIndex<Class>();
			serviceArray[index] = value;
			service->setParent(const_cast<ServiceProvider*>(this));
		}
		return service;
	}

	template Stats::StatsService* ServiceProvider::find<Stats::StatsService>() const;
	template Stats::StatsService* ServiceProvider::create<Stats::StatsService>() const;
}

// boost::shared_dynamic_cast<Stats::Item>(const shared_ptr<Instance>&) 00456ee0 (37 B) and the shared_ptr<Stats::Item>
// dynamic_cast_tag constructor 00456360 (142 B: __RTDynamicCast Instance 0092907c -> Stats::Item 009320f4, the
// shared_count copy, and the reset through shared_count::operator= 004025b0 when the cast fails); both callers of
// 00456ee0 are the report view's ChildAdded / ChildRemoved handlers 004582f0 / 004581a0 in this unit.
template boost::shared_ptr<RBX::Stats::Item> boost::shared_dynamic_cast<RBX::Stats::Item, RBX::Instance>(
	const boost::shared_ptr<RBX::Instance>&);

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class boost::shared_ptr<RBX::Stats::Item>;
template class boost::shared_ptr<RBX::Stats::StatsService>;

#include "util/Name.h"

namespace RBX {


template<>
const Name& Name::doDeclare<&sRunService>()
{
    static const Name& n = Name::declare("RunService", -1);
    return n;
}

}

extern "C" char g_0080b716[];   // INFERRED: unnamed global at 0x0080b716 in the original
// INFERRED: header path for RBX::Name; the global at 0x9739d0 is a pointer to the null Name.

const RBX::Name* g_009739d0;

void initNullName()
{
    // INFERRED: string literal at ((int)&g_0080b716) is the null name text (likely "")
    g_009739d0 = &RBX::Name::declare((const char*)((int)&g_0080b716), 0);
}

// 00553970: translated from its byte-exact mined analog against the 2007 rbxgs donor headers (donor_translate.py); byte-proved standalone
#include <boost/thread/mutex.hpp>

boost::mutex& __cdecl moo2(void);

void __cdecl initMoo(void)
{
    moo2();
}
