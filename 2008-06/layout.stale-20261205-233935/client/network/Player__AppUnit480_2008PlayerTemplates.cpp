// =============================================================================
// Player__AppUnit480_2008PlayerTemplates.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/network/Player__AppUnit480_2008PlayerTemplates.cpp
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

#include "util/Name.h"
#include "v8tree/Service.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/Clothing.h"
#include "v8datamodel/Teams.h"
#include "v8datamodel/TimerService.h"
#include "v8datamodel/SpawnerService.h"
#include "v8datamodel/Hopper.h"
#include <G3D/Rect2D.h>
#include <G3D/Array.h>
#include "reflection/signal.h"

namespace RBX
{
	template<class Class> size_t ServiceProvider::doGetClassIndex()
	{
		static size_t index = newIndex();
		return index;
	}

	template<class Class> void ServiceProvider::callDoGetClassIndex()
	{
		doGetClassIndex<Class>();
	}

	template<class Class> size_t ServiceProvider::getClassIndex()
	{
		static boost::once_flag flag = BOOST_ONCE_INIT;
		boost::call_once(&callDoGetClassIndex<Class>, flag);
		return doGetClassIndex<Class>();
	}

	template const Name& Name::declare<sWorkspace>();
	template const Name& Name::declare<sShirtGraphic>();
	template const Name& Name::declare<sClothing>();
	template const Name& Name::declare<sPants>();
	template const Name& Name::declare<sShirt>();
	template const Name& Name::declare<sSkin>();
	template const Name& Name::declare<sTeams>();

	template size_t ServiceProvider::getClassIndex<TimerService>();
	template size_t ServiceProvider::getClassIndex<Workspace>();
	template size_t ServiceProvider::getClassIndex<SpawnerService>();
	template size_t ServiceProvider::getClassIndex<StarterPackService>();
}

template void G3D::Array<G3D::Rect2D>::append(const G3D::Rect2D&);

namespace RBX
{
	namespace Reflection
	{
		template<class S>
		SignalDescImpl<2, S>::GenericSlotAdapter::GenericSlotAdapter(GenericSlotWrapper* wrapper)
			: wrapper(wrapper) {}

		template<class S>
		void SignalDescImpl<2, S>::GenericSlotAdapter::operator()(
			typename boost::function_traits<S>::arg1_type a, typename boost::function_traits<S>::arg2_type b)
		{
			std::vector<boost::any> args(2);
			args[0] = a;
			args[1] = b;
			wrapper->execute(args);
		}

		template<class S>
		boost::signals::connection SignalDescImpl<2, S>::connectGeneric(
			SignalInstance* instance, GenericSlotWrapper* wrapper, boost::signals::connect_position pos) const
		{
			return static_cast<typename TSignalDesc<S>::TSignalInstance*>(instance)->connect(GenericSlotAdapter(wrapper), pos);
		}
	}
}

template boost::signals::connection RBX::Reflection::SignalDescImpl<2, void(std::string, boost::shared_ptr<RBX::Instance>)>::connectGeneric(
	RBX::Reflection::SignalInstance*, RBX::Reflection::GenericSlotWrapper*, boost::signals::connect_position) const;
