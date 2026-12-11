// 2008-06 native RBX::DataModel::closeDataModel 0057b800 (static, 496 B), a row of the DataModel unit (inactive).
// Identity: registry ?closeDataModel@DataModel@RBX@@SAXV?$shared_ptr@VDataModel@RBX@@@boost@@_N@Z; caller
// CWorkspace (closeDataModel(dataModel, true)). Shape after the donor tools/openrbx v8datamodel/DataModel.cpp
// closeDataModel(dataModel, joinRunThread) with the 2008 differences read from the target.
#include "v8datamodel/DataModel.h"
#include "v8datamodel/ChangeHistoryService.h"
#include "util/RunStateOwner.h"
#include "reflection/signal.h"

namespace RBX
{
	// INFERRED: Service.h only forward-declares the ServiceProvider Closing event; the target passes it as one
	// zeroed byte (mov byte [esp+0x38], 0; push) to Notifier<ServiceProvider, Closing>::raise 005768b0, so it is
	// an empty class (RTTI .?AV?$Notifier@VServiceProvider@RBX@@VClosing@2@@RBX@@ names it a class).
	class Closing
	{
	};

	// INFERRED: the DataModel unit's "Close" signal descriptor (dword 00974fc8, vtable 008300a4
	// SignalDesc<DataModel, void()>, initializer ??__Eevent_Closing@RBX@@YAXXZ 007f36a0); defined with the rest of
	// the DataModel reflection rows, referenced here.
	Reflection::SignalDesc<DataModel, void()> event_Closing("Close"); // INFERRED: defined here (no other DataModel source defines it): dword 00974fc8, dynamic initializer 007f36a0

	// 0057b800: under the first Lock (00411b40 / ~Lock 005773c0): ChangeHistoryService (find 00452a00, null-checked
	// provider) setEnabled(false) 0058c8b0, renderEnabled (+0x259) = false, runService (+0x20c/+0x210, shared_count
	// operator= 004025b0) requestStop 00554330 unconditionally. Then stop 00554460 when joinRunThread and runService.
	// Under the second Lock: raise Closing 005768b0 (ServiceProvider Notifier base +0x130), event_Closing fire
	// (findSignalInstance 0056b620 on SignalSource +0x14, signal0 operator() 004b5950), clearContents 00578ef0,
	// removeAllChildren 0055afd0, clearServices 00572db0.
	void DataModel::closeDataModel(boost::shared_ptr<DataModel> dataModel, bool joinRunThread)
	{
		boost::shared_ptr<RunService> runService;
		{
			DataModel::Lock lock(dataModel);

			if (ChangeHistoryService* changeHistory = ServiceProvider::find<ChangeHistoryService>(dataModel.get()))
				changeHistory->setEnabled(false);

			dataModel->renderEnabled = false;
			runService = dataModel->runService;
			runService->requestStop();
		}

		if (joinRunThread && runService)
			runService->stop();

		{
			DataModel::Lock lock(dataModel);

			// INFERRED: the donor calls the DataModel inline raiseClose() here (raise Closing, then fire event_Closing
			// on this); the target keeps that single this in esi for both, which the core DataModel.h (no raiseClose
			// declaration) is reproduced with through one local pointer.
			DataModel* model = dataModel.get();
			model->Notifier<ServiceProvider, Closing>::raise(Closing());
			event_Closing.fire(model);

			dataModel->clearContents();
			dataModel->removeAllChildren();
			dataModel->clearServices();
		}
	}
}

// 2008-06 RBX::DataModel::getMutex() const (00464710). The static DataModel::getMutex(Instance*) 00464750
// (Inferred_00464750.cpp) calls it out of line after the DataModel dynamic_cast (call at 0046479b), so it is a separate
// out-of-line member and not inlined there.

namespace RBX
{
	// 00464710 (registry placeholder func_00464710): copies the shared_ptr<recursive_mutex> member (+0x25c / count
	// +0x260, lock xadd) into the return slot; ret 4.
	boost::shared_ptr<boost::recursive_mutex> DataModel::getMutex() const
	{
		return mutex;
	}
}

// 00464750: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "util/Name.h"

namespace RBX {

boost::shared_ptr<boost::recursive_mutex> __cdecl DataModel::getMutex(Instance* context)
{
	if (!context)
		return boost::shared_ptr<boost::recursive_mutex>();

	Instance* root = context;
	if (context->getParent())
		root = context->getRootAncestor();

	DataModel* dataModel = dynamic_cast<DataModel*>(root);
	if (!dataModel)
		return boost::shared_ptr<boost::recursive_mutex>();

	return dataModel->getMutex();
}

}

// 2008-06 native DataModel::httpGet 0057bc00 and httpPost 0057be10. Bodies from donor tools/rbxgs
// Client/App/v8datamodel/DataModel.cpp:140 / :160 (doHttpGet 00575060 / doHttpPost 00575120 are the sync workers).
#include "util/standardout.h"
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <boost/thread/thread.hpp>

namespace RBX
{
	// 00597110 (cdecl, __declspec-free): wraps a function0 into a named background task; default priority -1 (pushed by 0057bd0b).
	boost::function0<void> background_function(const boost::function0<void>& f, const char* name, int priority = -1);

	std::string DataModel::httpGet(std::string url, bool synchronous)
	{
		if (synchronous)
		{
			return doHttpGet(url);
		}
		else
		{
			if (url.size() > 0)
			{
				boost::function0<void> f = boost::bind(&DataModel::doHttpGet, url);
				boost::function0<void> g = boost::bind(&StandardOut::print_exception, f, MESSAGE_ERROR, false);

				boost::thread(background_function(g, "rbx_httpGet"));
			}

			return "";
		}
	}

	std::string DataModel::httpPost(std::string url, std::string data, bool synchronous)
	{
		if (synchronous)
		{
			return doHttpPost(url, data);
		}
		else
		{
			boost::function0<void> f = boost::bind(&DataModel::doHttpPost, url, data);
			boost::function0<void> g = boost::bind(&StandardOut::print_exception, f, MESSAGE_ERROR, false);

			boost::thread(background_function(g, "rbx_httpPost"));

			return "";
		}
	}
}

// ServiceProvider::askAddChild 00575240 (vtable slot 2): only Service instances may be children.
#include "v8tree/Service.h"

namespace RBX {
	bool ServiceProvider::askAddChild(const Instance* instance) const
	{
		return dynamic_cast<const Service*>(instance) != NULL;
	}
}

// 005756e0: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "GuiHud2008/GuiBuilder2008.h"
#include "RbxGraphics/Adorn.h"
#include "v8datamodel/Workspace.h"

namespace RBX {

void DataModel::buildGui(Adorn* adorn)
{
	GuiBuilder builder;
	builder.buildGui(adorn, this, workspace.get());
}

}

// 2008-06 native StringConverter<T>::convertToValue instances (inactive). util/Utilities.h declares the member without a body.
//   int 005be5a0, float 005be790, double 005be680, BrickColor 005bf0a0, Vector2int16 005be950, Color3 005bed50, Vector3 005bea10 (toString) / 005bebb0
#include <limits>
#include <boost/lexical_cast.hpp>
#include "util/Utilities.h"
#include "v8datamodel/BrickColor.h"
#include "G3D/Vector2int16.h"
#include "G3D/Color3.h"
#include "G3D/Vector3.h"
#include <stdlib.h>
#include <stdio.h>

namespace RBX
{
	// Numbers: empty text fails, lexical_cast failure (bad_lexical_cast) fails.
	template<>
	bool StringConverter<int>::convertToValue(const std::string& text, int& value)
	{
		unsigned length = text.size();
		if (length)
		{
			try
			{
				value = boost::lexical_cast<int>(text);
				return true;
			}
			catch (...)
			{
			}
		}
		return false;
	}

	// Floating point text also accepts the INF / -INF / NAN spellings.
	template<>
	bool StringConverter<float>::convertToValue(const std::string& text, float& value)
	{
		unsigned length = text.size();
		if (!length)
			return false;
		if (text == "INF")
		{
			value = std::numeric_limits<float>::infinity();
			return true;
		}
		if (text == "-INF")
		{
			value = -std::numeric_limits<float>::infinity();
			return true;
		}
		if (text == "NAN")
		{
			value = std::numeric_limits<float>::quiet_NaN();
			return true;
		}
		try
		{
			value = boost::lexical_cast<float>(text);
			return true;
		}
		catch (...)
		{
			return false;
		}
	}

	template<>
	bool StringConverter<double>::convertToValue(const std::string& text, double& value)
	{
		unsigned length = text.size();
		if (!length)
			return false;
		if (text == "INF")
		{
			value = std::numeric_limits<double>::infinity();
			return true;
		}
		if (text == "-INF")
		{
			value = -std::numeric_limits<double>::infinity();
			return true;
		}
		if (text == "NAN")
		{
			value = std::numeric_limits<double>::quiet_NaN();
			return true;
		}
		try
		{
			value = boost::lexical_cast<double>(text);
			return true;
		}
		catch (...)
		{
			return false;
		}
	}

	template<>
	bool StringConverter<BrickColor>::convertToValue(const std::string& text, BrickColor& value)
	{
		value = BrickColor::parse(text.c_str());
		return true;
	}

	// "x,y" or "x;y": split at the first separator (data 00838460 is ",;").
	template<>
	bool StringConverter<G3D::Vector2int16>::convertToValue(const std::string& text, G3D::Vector2int16& value)
	{
		int separator = text.find_first_of(",;", 0, 2);
		if (separator < 0)
			return false;
		value.x = atoi(text.substr(0, separator).c_str());
		int next = separator + 1;
		if ((int)text.size() < next)
			return false;
		value.y = atoi(text.substr(next, text.size() - next).c_str());
		return true;
	}

	// Color3: "#rrggbb", "0xrrggbb" (hex bytes scaled by 1/255), or "r,g,b" / "r;g;b" floats.
	template<>
	bool StringConverter<G3D::Color3>::convertToValue(const std::string& text, G3D::Color3& value)
	{
		const float scale = 1.0f / 255.0f;
		if (text.c_str()[0] == '#')
		{
			if (text.size() != 7)
				return false;
			value.r = strtol(text.substr(1, 2).c_str(), 0, 16) * scale;
			value.g = strtol(text.substr(3, 2).c_str(), 0, 16) * scale;
			value.b = strtol(text.substr(5, 2).c_str(), 0, 16) * scale;
		}
		else if (text.substr(0, 2) == "0x")
		{
			if (text.size() != 8)
				return false;
			value.r = strtol(text.substr(2, 2).c_str(), 0, 16) * scale;
			value.g = strtol(text.substr(4, 2).c_str(), 0, 16) * scale;
			value.b = strtol(text.substr(6, 2).c_str(), 0, 16) * scale;
		}
		else
		{
			int first = text.find_first_of(",;", 0, 2);
			if (first < 0)
				return false;
			value.r = (float)atof(text.substr(0, first).c_str());
			int start = first + 1;
			int second = text.find_first_of(",;", start, 2);
			if (second < start)
				return false;
			value.g = (float)atof(text.substr(start, second - start).c_str());
			int next = second + 1;
			if ((int)text.size() < next)
				return false;
			value.b = (float)atof(text.substr(next, text.size() - next).c_str());
		}
		return true;
	}
	// 005bea10: "x, y, z" from the float converter (005be040) joined by ", " (00812e50).
	template<>
	std::string StringConverter<G3D::Vector3>::convertToString(const G3D::Vector3& value)
	{
		std::string result = StringConverter<float>::convertToString(value.x);
		result += ", ";
		result += StringConverter<float>::convertToString(value.y);
		result += ", ";
		result += StringConverter<float>::convertToString(value.z);
		return result;
	}

	// 005bebb0: "x,y,z" / "x;y;z" floats (separator set 00838460 ",;"), same split as the Color3 float branch.
	template<>
	bool StringConverter<G3D::Vector3>::convertToValue(const std::string& text, G3D::Vector3& value)
	{
		int first = text.find_first_of(",;", 0, 2);
		if (first < 0)
			return false;
		value.x = (float)atof(text.substr(0, first).c_str());
		int start = first + 1;
		int second = text.find_first_of(",;", start, 2);
		if (second < start)
			return false;
		value.y = (float)atof(text.substr(start, second - start).c_str());
		int next = second + 1;
		if ((int)text.size() < next)
			return false;
		value.z = (float)atof(text.substr(next, text.size() - next).c_str());
		return true;
	}

	// 005becc0: copies BrickColor::name() (005b61b0) into the result string.
	template<>
	std::string StringConverter<BrickColor>::convertToString(const BrickColor& value)
	{
		return value.name();
	}

	// 005becf0: _snprintf into a 64-byte buffer with "%g, %g, %g" (00838464).
	template<>
	std::string StringConverter<G3D::Color3>::convertToString(const G3D::Color3& value)
	{
		char szText[64];
		_snprintf(szText, 64, "%g, %g, %g", value.r, value.g, value.b);
		return szText;
	}
}

#include <string>
#include <windows.h>

namespace RBX {
namespace Render {

static __declspec(noinline) std::string getMaxRes()
{
	int width = GetSystemMetrics(SM_CXSCREEN);
	int height = GetSystemMetrics(SM_CYSCREEN);
	std::string w = boost::lexical_cast<std::string>(width);
	std::string h = boost::lexical_cast<std::string>(height);
	// INFERRED: the separator literal at 0x80f0cc is "x"
	return w + "x" + h;
}

}
}

// INFERRED: thin caller so MSVC compiles static getMaxRes with internal-linkage IPA matching RenderSpecData.cpp.
std::string Local_005019f0_keep()
{
	return RBX::Render::getMaxRes();
}

#include <sstream>

// INFERRED: this is boost::lexical_cast<unsigned short>(const std::string&) instantiated out of line.
// The disassembly shows the usual steps: stringstream, unsetf(skipws), precision(5),
// operator<<(string), operator>>(unsigned short), get()==EOF check, and a bad_lexical_cast throw otherwise.
extern "C" unsigned short fn_005e01b0(const std::string& s)
{
    return boost::lexical_cast<unsigned short>(s);
}

namespace RBX {
extern template boost::shared_ptr<DataModel> Creatable<Instance>::create<DataModel>();

// dedup: RBX::DataModel::createDataModel defined in client_app_v8datamodel_DataModel.cpp.obj






}

double RBX::DataModel::getDutyCycle() const { return runService->dutyCycle(); }

namespace RBX {
DataModel::Lock::Lock(const DataModel* dataModel) : lock(0) { doLock(dataModel); }
DataModel::Lock::Lock(boost::shared_ptr<const DataModel> dataModel) : lock(0) { doLock(dataModel.get()); }
void DataModel::Lock::doLock(const DataModel* dataModel) {
    if (dataModel) {
        mutex = dataModel->mutex;
        lock = new boost::recursive_mutex::scoped_lock(*mutex);
    }
}
DataModel::Lock::~Lock() { delete lock; }
}

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class boost::shared_ptr<boost::recursive_mutex>;

double RBX::DataModel::getGameTime() const { return runService->gameTime(); }
double RBX::DataModel::getFrameRate() const { return runService->frameRate(); }

// 2008-06 native DataModel::onChildAdded 00575750 and DataModel::onEvent(RunService, RunTransition) 00575840 (inactive).
// Same logic as the 2007 donor DataModel.cpp:82/96 (read for evidence): a NetworkClient child locks play mode and nulls the
// workspace mouse command; run-state transitions drive the workspace (RS_RUNNING -> start, RS_PAUSED -> stop, back to
// RS_NORMAL from running -> reset). The 2008 onEvent first tests the flag at +0x259 (renderEnabled) and has no TimeState.

namespace RBX
{
	// dedup: RBX::DataModel::onChildAdded defined in client_app_v8datamodel_DataModel.cpp.obj













	// dedup: RBX::DataModel::onEvent defined in client_app_v8datamodel_DataModel.cpp.obj


















}

// GuiBuilder is the native 2008-06 one (GuiHud2008/GuiBuilder2008.h: 8-byte dataModel/workspace, buildGui 00605c20),
// not the donor v8datamodel/GuiBuilder.h. 005756e0 reads DataModel::workspace at +0x204 and passes it with `this`.
// BLOCKED (core header): native-headers/v8datamodel/DataModel.h does not declare `void buildGui(Adorn*)`
// (?buildGui@DataModel@RBX@@QAEXPAVAdorn@2@@Z, identity registry 005756e0), so this unit fails with C2039 until
// the owner adds it. With that one declaration (plus `class Adorn;`) in a test overlay this body compiled
// byte-exact (prove.py, inactive_exact, 31 bytes).

namespace RBX {
// 005756e0
void DataModel::buildGui(Adorn* adorn)
{
    GuiBuilder builder;
    builder.buildGui(adorn, this, workspace.get());
}
}

#include "v8tree/PropertyChanged.h"

namespace RBX {
// dedup: RBX::DataModel::onChildChanged defined in client_app_v8datamodel_DataModel.cpp.obj





}

// DataModel vtable 008303cc slots 5 / 6 (vtable-slot-base over ??_7ServiceProvider slots 5 / 6, onDescendentAdded
// 005726a0 / onDescendentRemoving 005726c0): each calls the ServiceProvider override, then setDirty(true) through the
// IDataState subobject at +0x1f0 (virtual slot 0, tail call). Both overrides are now declared in the core headers
// v8tree/Service.h (ServiceProvider) and v8datamodel/DataModel.h (DataModel), so the former
// DATAMODEL_HEADER_DECLARES_DESCENDENT_HOOKS guard is dropped.
namespace RBX {
// 0057b040
// dedup: RBX::DataModel::onDescendentAdded defined in client_app_v8datamodel_DataModel.cpp.obj





// 0057b070
// dedup: RBX::DataModel::onDescendentRemoving defined in client_app_v8datamodel_DataModel.cpp.obj




}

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
#include "LocalBackpack2008/LocalBackpack2008.h"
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
#include "reflection/reflection.h"

namespace RBX
{
	static Reflection::BoundFuncDesc<DataModel, void(), 0> func_SetUIMessageBrickCount(&DataModel::setUiMessageBrickCount, "SetMessageBrickCount", static_cast<Reflection::FunctionDescriptor::Security>(1));
}
#endif

// 00577630 / 00577670: boost::function invokers for bound string(*)(string) and string(*)(string,string),
// instantiated by DataModel.cpp (library rbxgs v8datamodel/DataModel.cpp).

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

// 2008-06 native Creatable<Instance>::create<ControllerService>() instance (inactive): malloc 0x144, constructor
// ControllerService::ControllerService 005cb9e0. The registry names this address create<ForceField> (0045c580), but
// create<ForceField> is 005c1520 (malloc 0x148, constructor 0062d6b0, v8datamodel/ForceField.h sizeof 0x148), so the
// original ForceField size was right and the address is the ControllerService factory.
#include "v8datamodel/UserController.h"

using namespace RBX;
template boost::shared_ptr<ControllerService> Creatable<Instance>::create<ControllerService>();

// 00577670 ?invoke@?$void_function_obj_invoker0@V?$bind_t@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@P: explicit template instantiation (generic_templates.py, class form, byte-proved standalone)
#include <map>
#include <set>
#include <list>
#include <vector>
#include <algorithm>
#include <functional>
#include <memory>
#include <boost/shared_ptr.hpp>
#include <boost/weak_ptr.hpp>
#include <boost/any.hpp>

template class boost::detail::function::void_function_obj_invoker0<boost::_bi::bind_t<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::basic_string<char,std::char_traits<char>,std::allocator<char> > (__cdecl*)(std::basic_string<char,std::char_traits<char>,std::allocator<char> >),boost::_bi::list1<boost::_bi::value<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > > >,void>;

// DescribedNonCreatable<DataModel, ServiceProvider, sDataModel>::DescribedNonCreatable() 0057abf0 (inactive), the
// inline reflection/reflection.h constructor that the DataModel unit (00574f10..0057c1af) emits for DataModel().
// Identity: the registry row of 0057abf0 carries the GlobalSettings name (??0?$DescribedNonCreatable@VGlobalSettings@..),
// but the constructor stores vtable 008302ac whose RTTI locator names
// .?AV?$DescribedNonCreatable@VDataModel@RBX@@VServiceProvider@2@$1?sDataModel@2@3QBDB@RBX@@; the real
// GlobalSettings instance is 00568ed0 (AppUnit568GlobalSettings.cpp). It calls the inline
// NonFactoryProduct<ServiceProvider, sDataModel>() 0057a7b0 (registry name also says sGlobalSettings) and
// Described<DataModel, ...>::classDescriptor() 005788c0 for the descriptor at +0x1c.

// 0057abf0
template RBX::DescribedNonCreatable<RBX::DataModel, RBX::ServiceProvider, RBX::sDataModel>::DescribedNonCreatable();

// 2008-06 00578c20 (128 B, ret 4): DataModel helper that hands the shared per-process G3D::Array<Vector4> + flags
// object (00577690, function-local static) to the local Players/Player by run mode (00574fe0: 0 = none, 1-2 = client
// player, 3-4 = server/standalone). All class and member names below are INFERRED from the call shapes only.
namespace RBX {
    // INFERRED: 0xe bytes of state: G3D::Array<Vector4> (+0, 0xc bytes) and two flag bytes (+0xc/+0xd).
    struct RenderArrayState {
        char array[0xc];
        bool flagA;
        bool flagB;
        void assignArray(const RenderArrayState* src);   // 00576f90 G3D::Array<Vector4>::operator=
    };
    struct Players { void applyRenderState(RenderArrayState* s); };   // 004995d0
    struct Player  { void applyRenderState(RenderArrayState* s); };   // 004930d0
    struct PlayersFinder { Players* findPlayers(); };                  // 004125d0 ServiceProvider::find<Players>
}
extern "C" int fn_00574fe0(void* self);                      // run mode 0..4
extern "C" RBX::Player* fn_0049ac80(void* self);             // local player (cdecl)
extern "C" RBX::RenderArrayState* fn_00577690();             // shared state static

struct Fn00578c20Self { void applyRenderState(RBX::RenderArrayState* arg); };

void Fn00578c20Self::applyRenderState(RBX::RenderArrayState* arg)
{
    switch (fn_00574fe0(this)) {
    case 3:
    case 4: {
        RBX::RenderArrayState* src = fn_00577690();
        arg->assignArray(src);
        arg->flagA = src->flagA;
        arg->flagB = src->flagB;
        break;
    }
    case 0:
        if (this) {
            RBX::Players* players = ((RBX::PlayersFinder*)this)->findPlayers();
            if (players)
                players->applyRenderState(arg);
        }
        break;
    case 1:
    case 2: {
        RBX::Player* player = fn_0049ac80(this);
        if (player)
            player->applyRenderState(arg);
        break;
    }
    }
}

// INFERRED: 005a0e30 is a thiscall tail thunk: forwards this->member (+0x2e4) as `this` of 0x5e9520.
struct Fn005e9520Target { void run(); };
struct Fn005a0e30Self {
    char pad[0x2e4];
    Fn005e9520Target* member;
    void forward();
};
void Fn005a0e30Self::forward() { member->run(); }

// 004b3750: clone of exact 00401030 (rebuild/2008-06/native-classes/CAboutRobloxDialog.cpp), same masked bytes; callDoDeclare (clone_propagate.py, byte-proved standalone)
#include "v8datamodel/Backpack.h"

template void RBX::Name::callDoDeclare<RBX::sBackpack>();

// Typed DataModel::clearContents (00578ef0, exact 100.00 via nc_build) + ~DataModel; real class declarations, not a shim.
#include "v8datamodel/Hopper.h"
#include "v8datamodel/Lighting2008.h"
#include "script/ScriptContext.h"
#include "v8datamodel/Teams.h"
#include "v8datamodel/SpawnerService.h"

namespace RBX {
// dedup: DataModel::clearContents defined in Fn_00578ef0.obj
DataModel::~DataModel()
{
    if (runService)
        runService->Notifier<RunService, RunTransition>::removeListener(this);
}

template<> const Name& NonFactoryProduct<ServiceProvider, sDataModel>::getClassName() const
{
    return Name::declare<sDataModel>();
}
}

// 00578160 ?create@Creator@?$FactoryProduct@VLocalBackpackItem@RBX@@VWidget@2@$1?sLocalBackpackItem@2@3QBDB@RBX@@UBE?AV?$shared_ptr: explicit template instantiation (template_instances.py, byte-proved standalone)
#include "gui/Widget.h"

namespace RBX
{
	// util/Object.h declares Creator::create() only (definition as in AppUnit400_2008Creators.cpp).
	template<typename Class, typename DerivedClass, const char* ClassName>
	boost::shared_ptr<Object> FactoryProduct<Class, DerivedClass, ClassName>::Creator::create() const
	{
		return Creatable<Instance>::create<Class>();
	}
}
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::LocalBackpackItem, RBX::Widget, RBX::sLocalBackpackItem>::Creator::create() const;

// Byte match unverified.
extern "C" void* __cdecl __RTDynamicCast(void*, long, void*, void*, int);

extern "C" char g_009291fc;
extern "C" char g_0092e8a0;
extern "C" _ThrowInfo g_008d362c;

namespace std {
    // INFERRED: Storage size follows the verified analog.
    struct bad_cast {
        char storage[12];
        bad_cast(const char*);
    };
}

extern "C" void (__thiscall *g_00802864)(std::bad_cast*, const char*);

__forceinline std::bad_cast::bad_cast(const char* message) {
    g_00802864(this, message);
}

namespace {
    // INFERRED: The destructor and clone occupy vtable slots 0 and 2.
    struct Value {
        virtual ~Value();
        virtual void unused();
        virtual Value* clone();
    };

    __forceinline Value* cloneValue(Value* value) {
        if (value)
            return value->clone();
        return 0;
    }

    // INFERRED: The copied argument holds a pointer and its cloned owner.
    struct Argument {
        void* value;
        Value* owner;

        Argument(void*, Value*);
        ~Argument();
    };

    __forceinline Argument::Argument(void* p, Value* q) : value(p) {
        owner = cloneValue(q);
    }

    __forceinline Argument::~Argument() {
        if (owner)
            delete owner;
    }

    // INFERRED: The input method occupies vtable slot 1.
    struct Input {
        virtual void unused();
        virtual void get(int, Argument*);
    };

    // INFERRED: The object holds these fields at offsets 0x40 and 0x44.
    struct S {
        char padding[64];
        void* value;
        Value* owner;
    };
}

extern "C" int __fastcall fn_00579040(void* self, int unusedEdx, int a1, int a2, int a3);

extern "C" void __fastcall fn_00579100(S* self, int unusedEdx, void* object, Input* input) {
    Argument argument(self->value, self->owner);
    input->get(1, &argument);

    void* result = __RTDynamicCast(
        object, 0,
        &g_009291fc,
        &g_0092e8a0,
        0);

    if (!result) {
        std::bad_cast error("bad cast");
        _CxxThrowException(&error, &g_008d362c);
        __assume(0);
    }

    fn_00579040(
        self,
        reinterpret_cast<int>(&argument),
        reinterpret_cast<int>(result),
        reinterpret_cast<int>(reinterpret_cast<char*>(input) + 4),
        reinterpret_cast<int>(&argument));
}

// 0057b570: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "v8tree/Instance.h"

template void RBX::Reflection::SignalDescImpl<2, void __cdecl(boost::shared_ptr<RBX::Instance>, int)>::fire(RBX::Reflection::SignalSource*, boost::shared_ptr<RBX::Instance>, int);

// 00578a20: boost machinery instantiated for the functor whose typeid the binary names here (functor_lane.py, no model)
// INFERRED: std::allocator<boost::function_base> (boost default) over the byte-identical [('ctor', 'functionN', 'void')]
#include <boost/signals/slot.hpp>
#include <boost/thread/tss.hpp>

typedef boost::_bi::bind_t<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::basic_string<char,std::char_traits<char>,std::allocator<char> > (*)(std::basic_string<char,std::char_traits<char>,std::allocator<char> >),boost::_bi::list1<boost::_bi::value<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > > > F;
// 00578a20: the stored vtable 00830038 holds manage 00577aa0 and void_function_obj_invoker0<F, void>::invoke 00577630, so
// this is boost::function0<void> built from the string-returning bind (the result is discarded).
// STOPGAP: explicit instantiation of boost::function0<void, std::allocator<boost::function_base>  ctor removed (VC9 C2770/C3190); see helper at end of unit.

// STOPGAP (not in the 2008 binary): implicit instantiation of the function ctor(s) above (VC9 C2770/C3190).
void Func_00578a20_instantiateCtors(const void* p0)
{
    boost::function0<void, std::allocator<boost::function_base> > a0(*static_cast<const F*>(p0));
}

// INFERRED: sub_00440c70 (placeholder name for 00440c70 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)
#include "v8datamodel/BodyMovers.h"
#include "boost/shared_ptr.hpp"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_00440c70()
{
	return Creatable<Instance>::create<BodyPosition>();
}

}

// Ownerless investigation ownerless:005faa90 (second candidate, 00554330).
// Real owner recovered from the call chain and byte offsets:
//   - Caller 0057b800 loads esi = the object stored in this+0x20c (a boost::shared_ptr<RunService>; its
//     shared_count at +0x210 is move-assigned just before) and does `mov ecx, esi; call 00554330`, then calls
//     00554460 (native RunService::stop, reads workspace +0x27c) on the same esi.
//   - Sibling 00554440 (unit RBX::RunService) is the same shape with a guard:
//     cmp dword ptr [ecx+0x104], 0 / jne / mov byte ptr [ecx+0x248], 1 / add ecx, 0x264 / call 005f1d30 / ret 4.
//   - 00554330 is the unconditional no-argument form: byte[ecx+0x248] = 1; add ecx,0x264; jmp 005f1d30 (tail call).
//   - fn_005f1d30 is boost::detail::condition_impl::notify_all (boost 1.34 condition.cpp: WaitForSingleObject(m_mutex
//     +0x8); if m_waiting != 0 { if m_blocked == 0 { ReleaseMutex; return; } m_waiting += (signals = m_blocked);
//     m_blocked = 0; } else { WaitForSingleObject(m_gate +0x0); if (m_blocked > m_gone) { ... signals = m_waiting =
//     m_blocked; m_blocked = 0; } else ReleaseSemaphore(m_gate,1,0); } ReleaseMutex(m_mutex); if (signals)
//     ReleaseSemaphore(m_queue +4). A boost::condition is 0x18 bytes (m_gate/m_queue/m_mutex/m_gone/m_blocked/m_waiting).
//   - The RunService ctor 00556b00 zeroes byte +0x248, initializes conditions at +0x24c and +0x264, and zeroes
//     the workspace pointer at +0x27c; AppUnit54C_2008RunService.cpp implements the guarded sibling 00554440 as
//     onAncestorChanged (stopRequested + stateChangedCondition.notify_all).
//   - 00554330 therefore: stopRequested(+0x248) = true; stateChangedCondition(+0x264).notify_all().
// The mined Emscripten-ish Tail/dirty-owner stand-in is not used. Method name is an INFERRED placeholder
// (identity tier); only the body is byte-proved.

namespace RBX
{
	// 00554330
	void RunService::requestStop()
	{
		stopRequested = true;
		stateChangedCondition.notify_all();
	}
}
