// 004d8d10 ?create@Creator@?$FactoryProduct@VSky@RBX@@VInstance@2@$1?sSky@2@3PADA@RBX@@UBE?AV?$shared_ptr@VObject@RBX@@@boost@@XZ: explicit template instantiation (template_instances.py, byte-proved standalone)
#include "v8datamodel/Sky.h"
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
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Sky, RBX::Instance, RBX::sSky>::Creator::create() const;

// 00577670 ?invoke@?$void_function_obj_invoker0@V?$bind_t@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@P: explicit template instantiation (generic_templates.py, class form, byte-proved standalone)
#include <map>
#include <set>
#include <list>
#include <vector>
#include <string>
#include <algorithm>
#include <functional>
#include <memory>
#include <boost/shared_ptr.hpp>
#include <boost/weak_ptr.hpp>
#include <boost/function.hpp>
#include <boost/bind.hpp>
#include <boost/any.hpp>

template class boost::detail::function::void_function_obj_invoker0<boost::_bi::bind_t<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::basic_string<char,std::char_traits<char>,std::allocator<char> > (__cdecl*)(std::basic_string<char,std::char_traits<char>,std::allocator<char> >),boost::_bi::list1<boost::_bi::value<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > > >,void>;

// 00579920: explicit instantiation of the class the body at 00579920 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include "reflection/Metadata.h"
#include "reflection/reflection.h"
#include "v8datamodel/DataModel.h"

template class RBX::Reflection::BoundFuncDesc<class RBX::DataModel,void __cdecl(void),0>;

// ErrorUploader (2008 ctor 0044d610, dtor 0044a830; header rebuild/2008-06/native-headers/CRobloxApp.h).
// Body ported from the Dec 2007 client decomp (OpenRBX Client/win/ErrorUploader.{h,cpp}, ROBLOX 0x004520c0 /
// 0x0041e020), same 0x1c object layout (shared state + worker_thread). The 2008 state is 72 bytes vs 0x3c in
// 2007; the private fields below are the 2007 ones (behavioural, not byte-verified).
#include "ErrorUploaderState.h"
#include "util/Http.h"
#include "util/standardout.h"
#include <boost/thread/recursive_mutex.hpp>
#include <fstream>
#include <queue>
#include <sstream>

ErrorUploader::ErrorUploader()
    : state(new data()), thread(boost::bind(&ErrorUploader::upload, state), "rbx_erroruploader")
{
}

ErrorUploader::~ErrorUploader()
{
}

// 2007: ErrorUploader::run (ROBLOX 0x0041e020)
RBX::worker_thread::work_result ErrorUploader::data::uploadNext(boost::shared_ptr<data> state)
{
    {
        std::string file;
        {
            boost::recursive_mutex::scoped_lock lock(state->sync);
            if (state->files.empty())
                return RBX::worker_thread::done;
            file = state->files.front();
        }
        try
        {
            std::string url = state->url + "?filename=" + file;
            std::fstream data(file.c_str(), std::ios_base::in | std::ios_base::binary);
            std::string response;
            RBX::Http(url).post(data, true, response);
        }
        catch (std::exception& e)
        {
            RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR, e);
        }
        {
            boost::recursive_mutex::scoped_lock lock(state->sync);
            state->files.pop();
        }
        return RBX::worker_thread::more;
    }
}
