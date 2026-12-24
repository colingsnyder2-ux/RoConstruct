// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "AppLeaves2008/DHTMLWindow2008.h"
#include "LuaHtmlBinder2008/LuaHtmlBinder2008.h" // CLuaHtmlView (CHtmlView base, CLuaFunction pointer +0xfc)
#include "script/ThreadRef.h"
#include "v8datamodel/Workspace.h"

char sDHTMLWindow[] = "HtmlWindow"; // 0092c204

bool DHTMLWindow::showAllowed; // 0096cc49
Marshaller* htmlMarshaller;    // 0096cc4c (stored by initializeHtmlMarshaller 0041bc40)

bool DHTMLWindowService::askAddChild(const RBX::Instance* instance) const
{
	return dynamic_cast<const DHTMLWindow*>(instance) != 0;
}

void DHTMLWindow::close()
{
	setParent(NULL);
}

void DHTMLWindow::show()
{
	if (showAllowed)
		htmlMarshaller->post(boost::bind(&DHTMLWindow::doShow, RBX::shared_from(this)));
}

void DHTMLWindow::resize(int x, int y)
{
	htmlMarshaller->post(boost::bind(&DHTMLWindow::doResize, RBX::shared_from(this), x, y));
}

void DHTMLWindow::setCallback(RBX::Lua::FunctionRef function)
{
	htmlMarshaller->post(boost::bind(&DHTMLWindow::doSetCallback, RBX::shared_from(this), function));
}

void DHTMLWindow::navigate(std::string url)
{
	htmlMarshaller->post(boost::bind(&DHTMLWindow::doNavigate, RBX::shared_from(this), url));
}

void DHTMLWindow::setBody(std::string html)
{
	htmlMarshaller->post(boost::bind(&DHTMLWindow::doSetBody, RBX::shared_from(this), html));
}

void DHTMLWindow::bind(boost::shared_ptr<RBX::Instance> object, std::string property, std::string htmlElementId)
{
	if (!object)
		throw std::runtime_error("The object to bind to must not be nil");
	RBX::Reflection::PropertyIterator iter = object->findProperty(RBX::Name::lookup(property));
	if (iter == object->properties_end())
		throw std::runtime_error(G3D::format("Instance does not have property %s", property));
	const RBX::Reflection::PropertyDescriptor& descriptor = (*iter).getDescriptor();
	htmlMarshaller->post(
	    boost::bind(&DHTMLWindow::doBind, RBX::shared_from(this), object, boost::cref(descriptor), htmlElementId));
}

namespace RBX
{
	namespace Reflection
	{
		template<typename Class, typename Function>
		BoundFuncDesc<Class, Function, 1>::BoundFuncDesc(
		    typename BoundFuncDesc<Class, Function, 1>::FunctionSig function, const char* name, const char* arg1Name,
		    typename BoundFuncDesc<Class, Function, 1>::Arg1 default1, Security security)
		    : FuncDesc<Class>(name, security),
		      function(function),
		      default1(default1)
		{
			declareSignature(arg1Name);
		}

		template<typename Class, typename Function>
		BoundFuncDesc<Class, Function, 2>::BoundFuncDesc(
		    typename BoundFuncDesc<Class, Function, 2>::FunctionSig function, const char* name, const char* arg1Name,
		    const char* arg2Name, Security security)
		    : FuncDesc<Class>(name, security),
		      function(function),
		      default1(),
		      default2()
		{
			declareSignature(arg1Name, arg2Name);
		}

		template<typename Class, typename Function>
		BoundFuncDesc<Class, Function, 3>::BoundFuncDesc(
		    typename BoundFuncDesc<Class, Function, 3>::FunctionSig function, const char* name, const char* arg1Name,
		    const char* arg2Name, const char* arg3Name, Security security)
		    : FuncDesc<Class>(name, security),
		      function(function),
		      default1(),
		      default2(),
		      default3()
		{
			declareSignature(arg1Name, arg2Name, arg3Name);
		}

		template<typename Class, typename Function>
		void BoundFuncDesc<Class, Function, 3>::declareSignature(
		    const char* arg1Name, const char* arg2Name, const char* arg3Name)
		{
			signature.resultType = &Type::singleton<typename result_type>();
			signature.addArgument(Name::declare(arg1Name, -1), Type::singleton<typename Arg1>(), default1);
			signature.addArgument(Name::declare(arg2Name, -1), Type::singleton<typename Arg2>(), default2);
			signature.addArgument(Name::declare(arg3Name, -1), Type::singleton<typename Arg3>(), default3);
		}

	}
}

void DHTMLWindow::unbind()
{
	htmlMarshaller->post(boost::bind(&DHTMLWindow::doWithView, RBX::shared_from(this), &CLuaHtmlView::unbindAll));
}

void DHTMLWindow::doShow()
{
	boost::recursive_mutex::scoped_lock lock(viewLock);
	if (view)
	{
		view->GetParentFrame()->CenterWindow();
		view->GetParentFrame()->ShowWindow(SW_SHOW);
	}
}

void DHTMLWindow::doResize(int x, int y)
{
	boost::recursive_mutex::scoped_lock lock(viewLock);
	if (view)
		view->GetParentFrame()->SetWindowPos(NULL, 0, 0, x, y, SWP_NOMOVE | SWP_NOZORDER);
}

void DHTMLWindow::doSetCallback(RBX::Lua::FunctionRef function)
{
	boost::recursive_mutex::scoped_lock lock(viewLock);
	if (view)
		view->callback->function = function;
}

void DHTMLWindow::doNavigate(std::string url)
{
	boost::recursive_mutex::scoped_lock lock(viewLock);
	if (view)
		view->Navigate(url.c_str());
}

void DHTMLWindow::doSetBody(std::string html)
{
	boost::recursive_mutex::scoped_lock lock(viewLock);
	if (view)
		view->setBody(html.c_str());
}

void DHTMLWindow::doBind(boost::shared_ptr<RBX::Instance> object, const RBX::Reflection::PropertyDescriptor& property,
    std::string htmlElementId)
{
	boost::recursive_mutex::scoped_lock lock(viewLock);
	if (view)
		view->bindElement(object, property, htmlElementId.c_str());
}

void DHTMLWindow::doWithView(boost::function1<void, CLuaHtmlView*> function)
{
	boost::recursive_mutex::scoped_lock lock(viewLock);
	if (view)
		function(view);
}

using namespace RBX;

static Reflection::BoundFuncDesc<DHTMLWindow, void(std::string), 1> func_Navigate(&DHTMLWindow::navigate, "Navigate",
    "url", "about:blank", Reflection::FunctionDescriptor::NeedTrustedCaller); // 0096cc50
static Reflection::BoundFuncDesc<DHTMLWindow, void(std::string), 1> func_SetBody(
    &DHTMLWindow::setBody, "SetBody", "html", Reflection::FunctionDescriptor::NeedTrustedCaller); // 0096cc98
static Reflection::BoundFuncDesc<DHTMLWindow, void(Lua::FunctionRef), 1> func_SetCallback(&DHTMLWindow::setCallback,
    "SetCallback", "function", Reflection::FunctionDescriptor::NeedTrustedCaller); // 0096cce0
static Reflection::BoundFuncDesc<DHTMLWindow, void(int, int), 2> func_Resize(
    &DHTMLWindow::resize, "Resize", "x", "y", Reflection::FunctionDescriptor::NeedTrustedCaller); // 0096cd28
static Reflection::BoundFuncDesc<DHTMLWindow, void(), 0> func_Show(
    &DHTMLWindow::show, "Show", Reflection::FunctionDescriptor::NeedTrustedCaller); // 0096cd78
static Reflection::BoundFuncDesc<DHTMLWindow, void(), 0> func_Close(
    &DHTMLWindow::close, "Close", Reflection::FunctionDescriptor::NeedTrustedCaller); // 0096cdb8
static Reflection::BoundFuncDesc<DHTMLWindow, void(boost::shared_ptr<Instance>, std::string, std::string), 3> func_Bind(
    &DHTMLWindow::bind, "Bind", "object", "property", "htmlElementId",
    Reflection::FunctionDescriptor::NeedTrustedCaller); // 0096cdf8
static Reflection::BoundFuncDesc<DHTMLWindow, void(), 0> func_Unbind(
    &DHTMLWindow::unbind, "Unbind", Reflection::FunctionDescriptor::NeedTrustedCaller); // 0096ce50
static Reflection::SignalDesc<DHTMLWindow, void(std::string)> event_DocumentComplete(
    "DocumentComplete", "url"); // 0096ce90

const RBX::Name& name_xsinil = RBX::Name::declare("xsi:nil", 3); // 007f3800
const RBX::Name& tag_X = RBX::Name::declare("X", 23);            // 007f3980
const RBX::Name& tag_Y = RBX::Name::declare("Y", 24);            // 007f39a0
const RBX::Name& tag_Z = RBX::Name::declare("Z", 25);            // 007f39c0
const RBX::Name& tag_R00 = RBX::Name::declare("R00", 26);        // 007f39e0
const RBX::Name& tag_R01 = RBX::Name::declare("R01", 27);        // 007f3a00
const RBX::Name& tag_R02 = RBX::Name::declare("R02", 28);        // 007f3a20
const RBX::Name& tag_R10 = RBX::Name::declare("R10", 29);        // 007f3a40
const RBX::Name& tag_R11 = RBX::Name::declare("R11", 30);        // 007f3a60
const RBX::Name& tag_R12 = RBX::Name::declare("R12", 31);        // 007f3a80
const RBX::Name& tag_R20 = RBX::Name::declare("R20", 32);        // 007f3aa0
const RBX::Name& tag_R21 = RBX::Name::declare("R21", 33);        // 007f3ac0
const RBX::Name& tag_R22 = RBX::Name::declare("R22", 34);        // 007f3ae0
const RBX::Name& tag_R = RBX::Name::declare("R", 35);            // 007f3b00
const RBX::Name& tag_G = RBX::Name::declare("G", 36);            // 007f3b20
const RBX::Name& tag_B = RBX::Name::declare("B", 37);            // 007f3b40
const RBX::Name& tag_hash = RBX::Name::declare("hash", 45);      // 007f3be0
const RBX::Name& tag_null = RBX::Name::declare("null",
    1); // 007f3c00 (exe: one-arg call 0x554290 on the existing "null" Name; INFERRED: declare of the same name/index so init order across TUs cannot miss it)
const RBX::Name& tag_mimeType = RBX::Name::declare("mimeType", 48); // 007f3c20

namespace RBX
{
	namespace Network
	{
		char sPeer[] = "NetworkPeer";
	}

	char sAnchorTool[] = "Anchor";
	char sLockTool[] = "Lock";
}

class Marshaller;
Marshaller* acquireMarshaller();
extern Marshaller* htmlMarshaller;

void nativeRegisterNames3()
{
	htmlMarshaller = acquireMarshaller();
}

namespace RBX
{
	char sGameSettings[] = "GameSettings";

	namespace Stats
	{
		extern char sStatsItem[];
	}

	namespace Soundscape
	{
		char sSoundChannel[] = "Sound";
		char sSoundService[] = "SoundService";
	}
}

// INFERRED: global-scope bool written by the crash-reporter settings code (InitializeSettings2008.cpp) and read once by
// CrashReporter; no initializer in the exe, so it is zero-initialized (bss).
bool silentCrashReport;

namespace RBX
{
	char sPart[] = "Part";                       // 0094a240
	char sContentProvider[] = "ContentProvider"; // 009441cc
	char sBoxSelectCommand[] =
	    "BoxSelect"; // 0095a9b8 (INFERRED: the only "BoxSelect" string in .data, one code reference)

	namespace Reflection
	{
		namespace Metadata
		{
			char sClasses[] = "ReflectionMetadataClasses";
			char sItem[] = "ReflectionMetadataItem";
			char sClass[] = "ReflectionMetadataClass";
			char sMember[] = "ReflectionMetadataMember";
			char sProperties[] = "ReflectionMetadataProperties";
			char sFunctions[] = "ReflectionMetadataFunctions";
			char sEvents[] = "ReflectionMetadataEvents";
		}
	}
}

template void RBX::Name::callDoDeclare<RBX::Reflection::Metadata::sClass>();
template void RBX::Name::callDoDeclare<RBX::Reflection::Metadata::sItem>();

namespace RBX
{
	namespace Lua
	{
		template<>
		const char* Bridge<boost::shared_ptr<ThreadRef::Node>, true>::className = "shared_ptr<ThreadRef::Node>";
		template<>
		const char* Bridge<boost::shared_ptr<Reflection::DescribedBase>, false>::className = "Object";
		template<>
		const char* Bridge<boost::shared_ptr<Reflection::SignalInstance>, false>::className = "RBXScriptSignal";
		template<>
		const char* Bridge<boost::signals::connection, true>::className = "RBXScriptConnection";
	}
}

using RBX::Reflection::ClassDescriptor;

extern "C"
{
ClassDescriptor& fn_0049ea10();
ClassDescriptor& fn_0049e9a0();
ClassDescriptor& fn_00585090();

ClassDescriptor& fn_0059c7f0()
{
	static ClassDescriptor d(fn_00585090(), "Part");
	return d;
}

ClassDescriptor& fn_0049eba0()
{
	static ClassDescriptor d(fn_0049ea10(), "NetworkServer");
	return d;
}

ClassDescriptor& fn_0049ec10()
{
	static ClassDescriptor d(fn_0049e9a0(), "GlobalSettings");
	return d;
}

ClassDescriptor& fn_005c3a40()
{
	static ClassDescriptor d(fn_0059c7f0(), "Seat");
	return d;
}

ClassDescriptor& fn_005d2760()
{
	static ClassDescriptor d(fn_0059c7f0(), "SpawnLocation");
	return d;
}

const Name* fn_00406770()
{
	static const Name& n = Name::declare("RenderSettings", -1);
	return &n;
}
}

// The toy object spells this one as a C++ function.
void* func_0042ced0()
{
	static const Name& n = Name::declare("ScriptContext", -1);
	return (void*)&n;
}

namespace RBX
{
	static Reflection::BoundFuncDesc<Workspace, void(), 0> desc_zoomToExtents(
	    &Workspace::zoomToExtents, "ZoomToExtents", Reflection::FunctionDescriptor::AnyCaller);

	extern const char sGlobalSettings[];
	const char sGlobalSettings[] = "GlobalSettings"; // 0082ef38
	extern const char sGlue[];
	const char sGlue[] = "Glue"; // 0083e050
	extern const char sRotateV[];
	const char sRotateV[] = "RotateV"; // 0083e068
	extern const char sMotor[];
	const char sMotor[] = "Motor"; // 0083e070
	extern const char sJointInstance[];
	const char sJointInstance[] = "JointInstance"; // 0083e030
	extern char sVisit[];
	char sVisit[] = "Visit"; // 0094f6cc

	extern const char sServiceProvider[];
	extern const char sServiceProvider[] = "ServiceProvider"; // 0082f7d8
}

// INFERRED: sAutoJoint has no string of its own: the exe has no AutoJoint RTTI and both names resolve to 0083e030
#pragma comment(linker, "/alternatename:?sAutoJoint@RBX@@3QBDB=?sJointInstance@RBX@@3QBDB")

extern char sStockSound[];
char sStockSound[] = "StockSound"; // 0094d304
extern const float toleranceScale;
const float toleranceScale = 0.03490658504f; // 0083f6d4, 2 degrees in radians

namespace RBX
{
	extern const char sBackpackItem[];
	const char sBackpackItem[] = "BackpackItem"; // 0083a730
	extern const char sHopperBin[];
	const char sHopperBin[] = "HopperBin"; // 0083a740
	extern const char sStarterPackService[];
	const char sStarterPackService[] = "StarterPack"; // 0083a74c
	extern const char sLegacyHopperService[];
	const char sLegacyHopperService[] = "Hopper"; // 0083a758
	extern char sScriptContext[];
	char sScriptContext[] = "ScriptContext"; // 0094c440
}
