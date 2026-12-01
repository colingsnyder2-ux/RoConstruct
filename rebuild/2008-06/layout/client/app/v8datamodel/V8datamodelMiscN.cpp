// 2008-06 native RBX::Network::PhysicsSender / InterpolatingPhysicsReceiver (inactive); evidence in
// native-headers/Network/PhysicsSenders2008.h. Verified by tests/record_native_network_physics_senders2008.py.
// Rows compiled here: the out-of-line part hash hash_value 004ca5b0, the two constructors, PhysicsSender's destructor
// and both scalar deleting destructors, plus the boost 1.34.1 multi_index_container instantiations they reach
// (container constructors/destructors, hashed index constructor, bucket array constructor, max-load calculation,
// ordered empty_initialize, delete_all_nodes and the compiler-generated PartItem/History destructors) and, from the
// explicit sender container instantiation below, the sender index members 004c9b20..004cc580. step/sendPackets/
// receivePacket are declared only (open: they need the native Replicator). Built with /fp:fast (calculate_max_load
// 004ca090 keeps the product on the x87 stack).
#include "Network/PhysicsSenders2008.h"
#include "v8datamodel/PartInstance.h"  // complete PartInstance for shared_dynamic_cast 005d4080

namespace RBX
{
	// 004ca5b0 (cdecl; `mov eax,[esp+4]; mov ecx,[eax]; mov eax,ecx; shr eax,3; add eax,ecx; ret`). Inlined in the
	// sender's own index code (replace_ 004cc5e0 at 004cc64f); the receiver calls this copy.
	std::size_t hash_value(const boost::shared_ptr<PartInstance>& part)
	{
		return boost::hash<PartInstance*>()(part.get());
	}

	namespace Network
	{
		PhysicsSender::PhysicsSender(Replicator* replicator)
			: replicator(replicator)
			, stepCount(0)
		{
		}

		PhysicsSender::~PhysicsSender()
		{
		}

		// 004cd170 (registry placeholder func_004cd170; thiscall `ret 8`, bound by step 004cd920 through boost::bind and by
		// the PhysicsService connection): shared_dynamic_cast<PartInstance> 005d4080 of the instance; the hashed index-0
		// find 004cb340 (three-argument body with RBX::hash_value 004ca5b0 inlined, which is why it lives in this unit);
		// when the part is not there, insert 004cc960 of PartItem(part) 004ca500 (by-value shared_ptr copy). The index-0
		// reference local gives the null-checked container-to-index conversion of the original (as receivePacket 004c9120).
		// Batch 46: IDENTICAL (385 B); credit blocked by the registry identity of its __ehhandler (007c99b8) and of the
		// PartItem(shared_ptr) constructor 004ca500 (body proposed for PhysicsSenderRecovery_004cce00.cpp, which owns the
		// .data float 0093cc40; measured 168 B with the same __ehhandler identity blocker). Rejected: `items.find(part) ==
		// items.end()` (end() evaluated before find, 374 B); a container iterator local (no null-checked conversion).
		void PhysicsSender::addPhysicsInstance(boost::shared_ptr<Instance> instance)
		{
			boost::shared_ptr<PartInstance> part = boost::shared_dynamic_cast<PartInstance>(instance);

			PartItems::nth_index<0>::type& index = items.get<0>();
			PartItems::nth_index<0>::type::iterator it = index.find(part);
			if (it == index.end())
				index.insert(PartItem(part));
		}

		InterpolatingPhysicsReceiver::InterpolatingPhysicsReceiver(Replicator* replicator)
			: replicator(replicator)
		{
		}
	}
}

// The sender container's remaining index members (explicit instantiation, as AppUnit4BC_2008Receiver.cpp does for the
// receiver container): the hashed / ordered link, link_point, in_place, insert_, erase_, replace_ and reserve bodies
// and the PartItem copy / assignment the sender's step / sendPackets reach (004c9b20..004cc580).
template class boost::multi_index::multi_index_container<
	RBX::Network::PhysicsSender::PartItem,
	RBX::Network::PhysicsSender::PartItems::index_specifier_type_list>;

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class boost::multi_index::detail::auto_space<boost::multi_index::detail::copy_map_entry<boost::multi_index::detail::hashed_index_node<boost::multi_index::detail::ordered_index_node<boost::multi_index::detail::ordered_index_node<boost::multi_index::detail::index_node_base<RBX::Network::PhysicsSender::PartItem> > > > >,std::allocator<RBX::Network::PhysicsSender::PartItem> >;
template class boost::multi_index::detail::auto_space<boost::multi_index::detail::hashed_index_node_impl,std::allocator<RBX::Network::InterpolatingPhysicsReceiver::PartItem> >;
template class boost::multi_index::detail::auto_space<unsigned int,std::allocator<RBX::Network::PhysicsSender::PartItem> >;
template class boost::multi_index::detail::bidir_node_iterator<boost::multi_index::detail::ordered_index_node<boost::multi_index::detail::ordered_index_node<boost::multi_index::detail::index_node_base<RBX::Network::PhysicsSender::PartItem> > >,boost::mpl::na>;
template class boost::multi_index::detail::bucket_array<std::allocator<RBX::Network::InterpolatingPhysicsReceiver::PartItem> >;
template class boost::shared_ptr<RBX::PhysicsService>;
template class std::_Vector_val<float,std::allocator<float> >;
template class std::allocator<RBX::Network::PhysicsSender::PartItem>;
template class std::pair<boost::multi_index::detail::copy_map_entry<boost::multi_index::detail::hashed_index_node<boost::multi_index::detail::ordered_index_node<boost::multi_index::detail::ordered_index_node<boost::multi_index::detail::index_node_base<RBX::Network::PhysicsSender::PartItem> > > > > *,boost::multi_index::detail::copy_map_entry<boost::multi_index::detail::hashed_index_node<boost::multi_index::detail::ordered_index_node<boost::multi_index::detail::ordered_index_node<boost::multi_index::detail::index_node_base<RBX::Network::PhysicsSender::PartItem> > > > > *>;
template class std::vector<float,std::allocator<float> >;

// 004cc7e0: the hashed index-0 modify_(node*) that the container's modify_<Modifier> 004cca10
// (AppUnit4CCPhysicsSenderIndex.cpp) reaches. hashed_index is a base of the container, so the container's explicit
// instantiation above does not emit its members; it must be emitted here because it inlines RBX::hash_value 004ca5b0
// (`mov eax,ecx; shr eax,3; add eax,ecx` at 004cc82a), whose definition is in this unit.
template bool RBX::Network::PhysicsSender::PartItems::nth_index<0>::type::modify_(
	RBX::Network::PhysicsSender::PartItems::nth_index<0>::type::node_type* x);

// 0048ad70: ServiceProvider::callDoGetClassIndex<RBX::SpawnerService>, a 5-byte jump to 0048a4c0. The functions that pass this thunk to call_once then declare the class name "SpawnerService", the name of RBX::SpawnerService (thunk_lane.py, no model)
#include "../../../../native-classes/ServiceProvider.cpp"
#include "v8datamodel/SpawnerService.h"

template void RBX::ServiceProvider::callDoGetClassIndex<RBX::SpawnerService>();

// 00609590: explicit instantiation of the class the body at 00609590 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include "reflection/Metadata.h"
#include "reflection/reflection.h"
#include "v8datamodel/PVInstance.h"

template class RBX::Reflection::EnumPropDescriptor<class RBX::PVInstance,enum RBX::Controller::ControllerType>;
template RBX::Reflection::EnumPropDescriptor<class RBX::PVInstance,enum RBX::Controller::ControllerType>::EnumPropDescriptor(char const*, char const*, RBX::Controller::ControllerType (RBX::PVInstance::*)() const, void (RBX::PVInstance::*)(RBX::Controller::ControllerType), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::PVInstance,enum RBX::Controller::ControllerType>::EnumPropDescriptor(char const*, char const*, RBX::Controller::ControllerType (RBX::PVInstance::*)() const, void (RBX::PVInstance::*)(RBX::Controller::ControllerType const&), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::PVInstance,enum RBX::Controller::ControllerType>::EnumPropDescriptor(char const*, char const*, RBX::Controller::ControllerType (RBX::PVInstance::*)(), void (RBX::PVInstance::*)(RBX::Controller::ControllerType), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::PVInstance,enum RBX::Controller::ControllerType>::EnumPropDescriptor(char const*, char const*, RBX::Controller::ControllerType (RBX::PVInstance::*)(), void (RBX::PVInstance::*)(RBX::Controller::ControllerType const&), RBX::Reflection::PropertyDescriptor::Functionality);

// 004ac320: forwarding thunk generated from its proven jump target (thunk_lane.py, no model)
#include "v8datamodel/JointInstance.h"

// INFERRED: sSnap is declared in v8datamodel/JointInstance.h and defined nowhere in the native tree; its value is read from the image.
namespace RBX { const char sSnap[] = "Snap"; }
template void RBX::Name::callDoDeclare<RBX::sSnap>();

// 0058b0f0: explicit instantiation of the class the body at 0058b0f0 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include "v8datamodel/ChangeHistoryService.h"

template class RBX::Reflection::BoundFuncDesc<class RBX::ChangeHistoryService,struct RBX::Reflection::Tuple __cdecl(void),0>;

// 005c0be0 ?create@Creator@?$FactoryProduct@VClickDetector@RBX@@VInstance@2@$1?sClickDetector@2@3PADA@RBX@@UBE?AV?$shared_ptr@VObje: explicit template instantiation (template_instances.py, byte-proved standalone)
#include "v8datamodel/ClickDetector.h"
#include "util/Object.h"

namespace RBX
{
	// util/Object.h declares Creator::create() only (definition as in AppUnit400_2008Creators.cpp).
	template<typename Class, typename DerivedClass, const char* ClassName>
	boost::shared_ptr<Object> FactoryProduct<Class, DerivedClass, ClassName>::Creator::create() const
	{
		return Creatable<Instance>::create<Class>();
	}
}
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::ClickDetector, RBX::Instance, RBX::sClickDetector>::Creator::create() const;
