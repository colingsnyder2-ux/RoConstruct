// 2008-06 DataModel "HttpGet" function descriptor of the v8datamodel/DataModel.cpp object (inactive).
//
// 007f3530 ??__EhttpGetFunction@RBX@@YAXXZ (49 B): dynamic initializer of the static descriptor object 00974e68.
//   push 4 (security) / push 0 (default2 = false) / push "synchronous" 00830470 / push "url" 0080f08c /
//   push "HttpGet" 00830468 / push 0, push 0057bc00 (8-byte member pointer: DataModel has multiple bases) /
//   mov ecx, 00974e68 / call 00579360 (BoundFuncDesc<DataModel, std::string(std::string, bool), 2> ctor with
//   default2, 177 B, ret 0x1c) / atexit(007fd4e0 ??__FhttpGetFunction@RBX@@YAXXZ).
// Donor tools/rbxgs/Client/App/v8datamodel/DataModel.cpp line 23 declares the same static (httpGetFunction,
// &DataModel::httpGet, "HttpGet", "url", "synchronous"); the 2008-06 binary also passes default2 = false and
// security 4 (the Visit/Players units cast the same value), so it uses the default2 constructor.
// 0057bc00 is DataModel::httpGet(std::string url, bool synchronous) (donor DataModel.cpp line 137: it tests
// synchronous first, then copies url for doHttpGet 00575060).
//
// BLOCKED: the core native v8datamodel/DataModel.h does not declare DataModel::httpGet (proposal:
//   std::string httpGet(std::string url, bool synchronous);   // 0057bc00
// ). Measured against a scratch DataModel.h with only that line added: 007f3530 and 007fd4e0 are exact, and the
// reference 007f3530 -> 00579360 establishes the DataModel identity of the 00579360 BoundFuncDesc constructor.
// Define RBX_NATIVE_DATAMODEL_HTTPGET (or drop the guard) once the core header declares it.
#ifdef RBX_NATIVE_DATAMODEL_HTTPGET
#include "reflection/reflection.h"
#include "v8datamodel/DataModel.h"
#include <string>

namespace RBX
{
	// 007f3530 (initializer) / 007fd4e0 (atexit destructor): object 00974e68
	static Reflection::BoundFuncDesc<DataModel, std::string(std::string, bool), 2> httpGetFunction(&DataModel::httpGet, "HttpGet", "url", "synchronous", false, static_cast<Reflection::FunctionDescriptor::Security>(4));
}
#endif

// 00575060 ?doHttpGet@DataModel@RBX@@CA?AV?$basic_string@...@std@@V34@@Z and 00575120 ?doHttpPost@DataModel@RBX@@CA...V34@0@Z
// (registry; private statics, the httpGet / httpPost workers of the same DataModel.cpp object). Donor
// tools/rbxgs/Client/App/v8datamodel/DataModel.cpp doHttpGet / doHttpPost. 2008 shape: the result string, a
// temporary Http(url.c_str()) (url +0, additionalHeaders +0x1c, both destroyed inline: /I{headers}/http-native has
// the implicit inline ctor/dtor) and Http::get 00569ae0; doHttpPost builds Http(url), an istringstream of data and
// Http::post(istream&, true, result).
// BLOCKED: the core v8datamodel/DataModel.h does not declare them. Proposal, in its private section:
//     static std::string doHttpGet(std::string url);                     // 00575060
//     static std::string doHttpPost(std::string url, std::string data);  // 00575120
// Measured batch 32 against a scratch DataModel.h with those two lines: 00575060 (180 B) and 00575120 (281 B)
// IDENTICAL (relocs masked). Define RBX_NATIVE_DATAMODEL_DOHTTP once the header declares them.
#ifdef RBX_NATIVE_DATAMODEL_DOHTTP
#include "util/Http.h"
#include <sstream>

namespace RBX
{
	// 00575060
	std::string DataModel::doHttpGet(std::string url)
	{
		std::string result;
		Http(url.c_str()).get(result);
		return result;
	}

	// 00575120
	std::string DataModel::doHttpPost(std::string url, std::string data)
	{
		std::string result;
		Http(url).post(std::istringstream(data), true, result);
		return result;
	}
}
#endif

// 2008-06 native rows of the Creatable / ServiceProvider template instances that the DataModel translation unit
// (v8datamodel/DataModel.cpp, 00574f10..0057c1af) emits inside the application range 00574000..00578000, inactive.
// Verified by tests/record_native_app_unit574.py. Every header is a committed native header, read-only here.
//
// The rows lie in the COMDAT run of the DataModel unit (link order, evidence names):
//   * boost::shared_ptr<C>(C*, Creatable<Instance>::Deleter) for Workspace 00576b20, GuiRoot 00576bd0 and
//     LocalBackpack 00576d10 (171 B each, the enable_shared_from_this hook-up; each calls the shared_count instance
//     005766c0 / 00576750 / 00576810 that creatable-shared-count counts). shared_ptr<DataModel> 00576a70 is not built:
//     it needs create<DataModel>, i.e. a declared DataModel() (DataModel.h proposal);
//   * Creatable<Instance>::create<Workspace, DataModel*>(DataModel*) 00576ff0 (malloc 0x45c, Workspace(IDataState*)
//     005a4d90 with the DataModel -> IDataState conversion), create<GuiRoot>() 00577090 (malloc 0x144, GuiRoot()
//     00573b10) and create<LocalBackpack>() 005771b0 (malloc 0x1ac, LocalBackpack() 005fceb0);
//   * ServiceProvider::doGetClassIndex<LocalBackpack>() 00575630 and callDoGetClassIndex<LocalBackpack>() 00576800.
#include <boost/thread/once.hpp>
#include "v8tree/Service.h"
#include "LocalBackpack2008/LocalBackpack2008.h"
#include "v8datamodel/Workspace.h"
#include "gui/Gui.h"
#include "util/Object.h"

namespace RBX
{
	template<class Class> size_t ServiceProvider::doGetClassIndex() { static size_t index = newIndex(); return index; }
	template<class Class> void ServiceProvider::callDoGetClassIndex() { doGetClassIndex<Class>(); }

	template size_t ServiceProvider::doGetClassIndex<LocalBackpack>();
	template void ServiceProvider::callDoGetClassIndex<LocalBackpack>();
}

template boost::shared_ptr<RBX::Workspace> RBX::Creatable<RBX::Instance>::create<RBX::Workspace, RBX::DataModel*>(RBX::DataModel*);
template boost::shared_ptr<RBX::GuiRoot> RBX::Creatable<RBX::Instance>::create<RBX::GuiRoot>();
template boost::shared_ptr<RBX::LocalBackpack> RBX::Creatable<RBX::Instance>::create<RBX::LocalBackpack>();

// Batch 51: 00574f80 (18 B, registry placeholder func_00574f80) is DataModel::setUiMessageBrickCount, the inline
// v8datamodel/DataModel.h body `uiMessage = "[[[progress]]]"` (std::string::operator=(const char*) import on
// this +0x234 with the literal 0082fd64). The DataModel.cpp object emits it out of line because its address is the
// member pointer of the "SetMessageBrickCount" function descriptor: the dynamic initializer 007f3670 pushes
// security 1 / "SetMessageBrickCount" 008304b4 / the 8-byte member pointer {00574f80, 0} and calls the
// BoundFuncDesc<DataModel, void(), 0> constructor 00579920 on the static object 00974eb8 (donor openrbx
// v8datamodel/DataModel.cpp func_SetUIMessageBrickCount; the target binary passes security 1).
// BLOCKED: the core v8datamodel/DataModel.h does not declare it. Proposal, public section next to getGuiRoot:
//     void setUiMessageBrickCount() { uiMessage = "[[[progress]]]"; }   // 00574f80
// Define DATAMODEL_HEADER_DECLARES_SETUIMESSAGEBRICKCOUNT (or drop the guard) once the core header declares it.
#ifdef DATAMODEL_HEADER_DECLARES_SETUIMESSAGEBRICKCOUNT
namespace RBX
{
	static Reflection::BoundFuncDesc<DataModel, void(), 0> func_SetUIMessageBrickCount(&DataModel::setUiMessageBrickCount, "SetMessageBrickCount", static_cast<Reflection::FunctionDescriptor::Security>(1));
}
#endif

namespace RBX
{
	// INFERRED: layout from the disassembly: mutex shared_ptr at +0 (px) / +4 (pn), lock at +8.
	// delete lock runs scoped_lock::~scoped_lock inline (if locked: mutex->unlock(), the call to 0x5630e0
	// is the folded recursive_mutex::unlock), then operator delete. The shared_ptr member destructor
	// (interlocked use/weak count decrements, dispose/destroy virtual calls) is emitted inline after it.
	DataModel::Lock::~Lock()
	{
		delete lock;
	}
}

// 00577630 / 00577670: boost::function invokers for bound string(*)(string) and string(*)(string,string),
// instantiated by DataModel.cpp (library rbxgs v8datamodel/DataModel.cpp).
#include <boost/bind.hpp>
#include <boost/function.hpp>

typedef boost::_bi::bind_t<
    std::string,
    std::string (__cdecl*)(std::string),
    boost::_bi::list1<boost::_bi::value<std::string> > > RbxBindStr1;
typedef boost::_bi::bind_t<
    std::string,
    std::string (__cdecl*)(std::string, std::string),
    boost::_bi::list2<boost::_bi::value<std::string>, boost::_bi::value<std::string> > > RbxBindStr2;

template struct boost::detail::function::void_function_obj_invoker0<RbxBindStr1, void>;
template struct boost::detail::function::void_function_obj_invoker0<RbxBindStr2, void>;

// 004b3750: clone of exact 00401030 (rebuild/2008-06/native-classes/CAboutRobloxDialog.cpp), same masked bytes; callDoDeclare (clone_propagate.py, byte-proved standalone)
#include "v8datamodel/Backpack.h"
#include "util/Name.h"

template void RBX::Name::callDoDeclare<RBX::sBackpack>();

// 2008-06 native Creatable<Instance>::create<ControllerService>() instance (inactive): malloc 0x144, constructor
// ControllerService::ControllerService 005cb9e0. The registry names this address create<ForceField> (0045c580), but
// create<ForceField> is 005c1520 (malloc 0x148, constructor 0062d6b0, v8datamodel/ForceField.h sizeof 0x148), so the
// original ForceField size was right and the address is the ControllerService factory.
#include "v8datamodel/UserController.h"

using namespace RBX;
template boost::shared_ptr<ControllerService> Creatable<Instance>::create<ControllerService>();

// 2008-06 native DataModel::DataModel() 0057b9f0 (inactive) and Creatable<Instance>::create<DataModel> 0057c080.
// Evidence (2008 disassembly; the 2007 donor DataModel.cpp:40 is the same shape): VerbContainer(NULL) at +0x1c8, the
// workspace member (+0x204) created from `this` (create<Workspace> 00576ff0), two GuiRoot creates (0057 7090, +0x21c/+0x224,
// folded with other create<> bodies), guiTarget 0 (+0x22c), forceArrowCursor = 1 (+0x230), uiMessage string (+0x234),
// dirty/renderEnabled 0 (+0x258/+0x259), mutex = shared_ptr(new boost::recursive_mutex) (+0x25c/+0x260), then setName("Level").
// INFERRED: member names/order follow native-headers/v8datamodel/DataModel.h.

namespace RBX
{
	DataModel::DataModel()
		: VerbContainer(NULL),
		  workspace(Creatable<Instance>::create<Workspace>(this)),
		  guiRoot(Creatable<Instance>::create<GuiRoot>()),
		  guiHooks(Creatable<Instance>::create<GuiRoot>()),
		  guiTarget(NULL),
		  forceArrowCursor(true),
		  drawId(0),   // 0057bb3a stores 0 at +0x250 (drawId; tempMetric is +0x254, see 0057a1fa); 2007 donor DataModel.cpp:715
		  dirty(false),
		  renderEnabled(false),
		  mutex(new boost::recursive_mutex)
	{
		setName("Level");
	}
}

// 0057c080: Creatable<Instance>::create<DataModel>() (malloc(0x264), DataModel(), shared_ptr with the Creatable deleter)
template boost::shared_ptr<RBX::DataModel> RBX::Creatable<RBX::Instance>::create<RBX::DataModel>();
