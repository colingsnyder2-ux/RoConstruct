// =============================================================================
// RunServiceTemplates.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/RunServiceTemplates.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "util/RunStateOwner.h"
#include <boost/bind.hpp>

namespace RBX
{
	class DataModel;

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

typedef boost::_bi::bind_t<void, boost::_mfi::mf1<void, RBX::RunService, boost::shared_ptr<RBX::DataModel> >,
	boost::_bi::list2<boost::_bi::value<boost::shared_ptr<RBX::RunService> >,
	boost::_bi::value<boost::shared_ptr<RBX::DataModel> > > > RunProcBind;

template RunProcBind boost::bind<void, RBX::RunService, boost::shared_ptr<RBX::DataModel>,
	boost::shared_ptr<RBX::RunService>, boost::shared_ptr<RBX::DataModel> >(
	void (RBX::RunService::*)(boost::shared_ptr<RBX::DataModel>), boost::shared_ptr<RBX::RunService>,
	boost::shared_ptr<RBX::DataModel>);
// INFERRED: second parameter spelled as boost's own enable_if_c<...>::type (as the FunctorInst_* units do); a plain `int` never matched the ctor template (C2770)
// INFERRED: VS2008 C2770 on explicit ctor instantiation; implicit instantiation via unreferenced helper (dropped by /OPT:REF)
void c2770_AppUnit554RunServiceTemplates_1(RunProcBind g) { boost::function0<void, std::allocator<boost::function_base> > f(g); }

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template bool boost::condition::timed_wait<boost::mutex::scoped_lock>(boost::mutex::scoped_lock&,
    const boost::xtime&);
template RBX::Reflection::SignalDesc<RBX::RunService, void(float, float)>::SignalDesc(const char*,
    const char*, const char*);

template boost::scoped_ptr<boost::thread>::~scoped_ptr();
template std::deque<boost::function<void()> >::~deque();
template boost::function<void()>& boost::function<void()>::operator=(const boost::function<void()>&);
template class RBX::Reflection::SignalDescImpl<2, void(float, float)>;
template class RBX::Reflection::TSignalDesc<void(float, float)>;
template RBX::Reflection::SignalDesc<RBX::RunService, void(float)>::SignalDesc(const char*, const char*);
template class RBX::Reflection::BoundFuncDesc<RBX::RunService, void(), 0>;
