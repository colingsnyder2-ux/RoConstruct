// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "util/RunStateOwner.h"
#include <boost/bind.hpp>
#include "reflection/signal.inl"

namespace RBX
{
	class DataModel;

}

typedef boost::_bi::bind_t<void, boost::_mfi::mf1<void, RBX::RunService, boost::shared_ptr<RBX::DataModel> >,
    boost::_bi::list2<boost::_bi::value<boost::shared_ptr<RBX::RunService> >,
        boost::_bi::value<boost::shared_ptr<RBX::DataModel> > > >
    RunProcBind;

template RunProcBind boost::bind<void, RBX::RunService, boost::shared_ptr<RBX::DataModel>,
    boost::shared_ptr<RBX::RunService>, boost::shared_ptr<RBX::DataModel> >(
    void (RBX::RunService::*)(boost::shared_ptr<RBX::DataModel>), boost::shared_ptr<RBX::RunService>,
    boost::shared_ptr<RBX::DataModel>);

// INFERRED: second parameter spelled as boost's own enable_if_c<...>::type (as the FunctorInst_* units do); a plain `int` never matched the ctor template (C2770)
// INFERRED: VS2008 C2770 on explicit ctor instantiation; implicit instantiation via unreferenced helper (dropped by /OPT:REF)
void c2770_AppUnit554RunServiceTemplates_1(RunProcBind g)
{
	boost::function0<void, std::allocator<boost::function_base> > f(g);
}

template bool boost::condition::timed_wait<boost::mutex::scoped_lock>(boost::mutex::scoped_lock&, const boost::xtime&);
template RBX::Reflection::SignalDesc<RBX::RunService, void(float, float)>::SignalDesc(
    const char*, const char*, const char*);

template boost::scoped_ptr<boost::thread>::~scoped_ptr();
template std::deque<boost::function<void()> >::~deque();
template boost::function<void()>& boost::function<void()>::operator=(const boost::function<void()>&);
template class RBX::Reflection::SignalDescImpl<2, void(float, float)>;
template class RBX::Reflection::TSignalDesc<void(float, float)>;
template RBX::Reflection::SignalDesc<RBX::RunService, void(float)>::SignalDesc(const char*, const char*);
template class RBX::Reflection::BoundFuncDesc<RBX::RunService, void(), 0>;
