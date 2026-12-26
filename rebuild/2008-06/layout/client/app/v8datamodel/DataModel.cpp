// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <G3D/Vector2.h>
#include "Network/Player.h"
extern "C" double __cdecl clockSeconds();

struct Event
{
	int type;
	int data1;
	int data2;
	int data3;
	short x;
	short y;
};

struct Context
{
	int value;
};

struct Input
{
	Event event;
	Context* context;
};

struct Handler;

struct Result
{
	int handled;
	Handler* next;
};

struct Handler
{
	virtual Result* process(Result* result, const Input* input);
};

struct Service
{
	char padding[0x130];
	Handler handler;
};

struct FinalService
{
	char padding[0x2e8];
	Handler handler;
};

struct Statistics
{
	char padding[0x1e0];
	double elapsed;
};

struct S
{
	char padding0[0x1f0];
	Context context;
	char padding1[8];
	Service* service1;
	int padding2;
	FinalService* finalService;
	int padding3;
	Statistics* statistics;
	char padding4[12];
	Service* service2;
	int padding5;
	Service* service3;
	int padding6;
	Handler* current;
	bool captured;

	Result* processLocal(Result* result, const Input* input);
	void processEvent(const Event* event);
};

extern G3D::Vector2 canvasSize;

namespace RBX
{
	class ServiceProvider;

}

void S::processEvent(const Event* event)
{
	double started = clockSeconds();

	if (event->type >= 1 && event->type <= 7)
	{
		canvasSize = G3D::Vector2(event->x, event->y);
	}

	Context* source = this ? &context : 0;
	Input input;
	input.event = *event;
	input.context = source;

	Result temporary;
	Result* initial;
	if (current)
	{
		initial = current->process(&temporary, &input);
	}
	else
	{
		temporary.handled = 0;
		temporary.next = 0;
		initial = &temporary;
	}

	Result result = *initial;

	if (!result.handled)
	{
		result = *service3->handler.process(&temporary, &input);
		if (!result.handled)
		{
			result = *service2->handler.process(&temporary, &input);
			if (!result.handled)
			{
				result = *service1->handler.process(&temporary, &input);
				if (!result.handled)
					result = *processLocal(&temporary, &input);
			}
		}
	}

	captured = result.handled && current != (finalService ? &finalService->handler : 0);

	if (!result.handled)
		result = *finalService->handler.process(&temporary, &input);

	if ((event->type >= 1 && event->type <= 7) || event->type == 10)
		RBX::Network::Player::onLocalPlayerNotIdle(reinterpret_cast<RBX::ServiceProvider*>(this));

	current = result.next;

	Statistics* stats = statistics;
	stats->elapsed += clockSeconds() - started;
}


// ---- merged from DataModel.cpp ----
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/DataModel.h"
#include "v8datamodel/ChangeHistoryService.h"
#include "util/RunStateOwner.h"
#include "reflection/signal.h"

namespace RBX
{
	// INFERRED: Service.h only forward-declares the ServiceProvider Closing event; the target passes it as one
	class Closing
	{
	};

	// INFERRED: the DataModel unit's "Close" signal descriptor (dword 00974fc8, vtable 008300a4
	Reflection::SignalDesc<DataModel, void()> event_Closing(
	    "Close"); // INFERRED: defined here (no other DataModel source defines it): dword 00974fc8, dynamic initializer 007f36a0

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

			DataModel* model = dataModel.get();
			model->Notifier<ServiceProvider, Closing>::raise(Closing());
			event_Closing.fire(model);

			dataModel->clearContents();
			dataModel->removeAllChildren();
			dataModel->clearServices();
		}
	}

	boost::shared_ptr<boost::recursive_mutex> DataModel::getMutex() const
	{
		return mutex;
	}
}

#include "util/Name.h"

namespace RBX
{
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

#include "util/standardout.h"
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <boost/thread/thread.hpp>

namespace RBX
{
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

#include "v8tree/Service.h"

namespace RBX
{
	bool ServiceProvider::askAddChild(const Instance* instance) const
	{
		return dynamic_cast<const Service*>(instance) != NULL;
	}
}

#include "GuiHud2008/GuiBuilder2008.h"
#include "RbxGraphics/Adorn.h"
#include "v8datamodel/Workspace.h"

namespace RBX
{
	void DataModel::buildGui(Adorn* adorn)
	{
		GuiBuilder builder;
		builder.buildGui(adorn, this, workspace.get());
	}

}

#include <limits>
#include "v8datamodel/BrickColor.h"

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

	template<>
	std::string StringConverter<BrickColor>::convertToString(const BrickColor& value)
	{
		return value.name();
	}

	template<>
	std::string StringConverter<G3D::Color3>::convertToString(const G3D::Color3& value)
	{
		char szText[64];
		_snprintf(szText, 64, "%g, %g, %g", value.r, value.g, value.b);
		return szText;
	}
}

namespace RBX
{
	namespace Render
	{
		static std::string getMaxRes()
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

// INFERRED: this is boost::lexical_cast<unsigned short>(const std::string&) instantiated out of line.
// The disassembly shows the usual steps: stringstream, unsetf(skipws), precision(5),
// operator<<(string), operator>>(unsigned short), get()==EOF check, and a bad_lexical_cast throw otherwise.
extern "C" unsigned short fn_005e01b0(const std::string& s)
{
	return boost::lexical_cast<unsigned short>(s);
}

namespace RBX
{

	boost::shared_ptr<DataModel> DataModel::createDataModel(bool start)
	{
		boost::shared_ptr<DataModel> result = Creatable<Instance>::create<DataModel>();
		Lock lock(result);
		result->initializeContents(start);
		result->renderEnabled = true;
		return result;
	}

}

double RBX::DataModel::getDutyCycle() const
{
	return runService->dutyCycle();
}

namespace RBX
{
	inline DataModel::Lock::Lock(const DataModel* dataModel) : lock(0)
	{
		doLock(dataModel);
	}

	inline DataModel::Lock::Lock(boost::shared_ptr<const DataModel> dataModel) : lock(0)
	{
		doLock(dataModel.get());
	}

	inline void DataModel::Lock::doLock(const DataModel* dataModel)
	{
		if (dataModel)
		{
			mutex = dataModel->mutex;
			lock = new boost::recursive_mutex::scoped_lock(*mutex);
		}
	}

	inline DataModel::Lock::~Lock()
	{
		delete lock;
	}
}

double RBX::DataModel::getGameTime() const
{
	return runService->gameTime();
}

double RBX::DataModel::getFrameRate() const
{
	return runService->frameRate();
}

namespace RBX
{
	void DataModel::onChildAdded(Instance* child)
	{
		ServiceProvider::onChildAdded(child);

		if (child->getClassName() == "NetworkClient")
		{
			Verb* lockPlayMode = getVerb("LockPlayMode");
			if (lockPlayMode)
				lockPlayMode->doIt(NULL);

			workspace->setNullMouseCommand();
		}
	}

	void DataModel::onEvent(const RunService* source, RunTransition event)
	{
		if (!renderEnabled)
			return;

		switch (event.newState)
		{
		case RS_NORMAL:
			if (event.oldState == RS_RUNNING)
				workspace->reset();
			break;
		case RS_RUNNING:
			workspace->start();
			break;
		case RS_PAUSED:
			workspace->stop();
			break;
		}
	}

}

#include "v8tree/PropertyChanged.h"

namespace RBX
{
	void DataModel::onChildChanged(Instance* instance, const PropertyChanged& event)
	{
		Instance::onChildChanged(instance, event);
		setDirty(true);
		Instance::event_itemChanged.fire(this, shared_from(instance), &event.getProperty().getDescriptor());
	}

	void DataModel::onDescendentRemoving(const boost::shared_ptr<Instance>& instance)
	{
		ServiceProvider::onDescendentRemoving(instance);
		setDirty(true);
	}

}

#include "LocalBackpack2008/LocalBackpack2008.h"

namespace RBX
{
	template<class Class>
	size_t ServiceProvider::doGetClassIndex()
	{
		static size_t index = newIndex();
		return index;
	}

	template<class Class>
	void ServiceProvider::callDoGetClassIndex()
	{
		doGetClassIndex<Class>();
	}

	template size_t ServiceProvider::doGetClassIndex<LocalBackpack>();
	template void ServiceProvider::callDoGetClassIndex<LocalBackpack>();
}

typedef boost::_bi::bind_t<std::string, std::string(__cdecl*)(std::string),
    boost::_bi::list1<boost::_bi::value<std::string> > >
    RbxBindStr1;
typedef boost::_bi::bind_t<std::string, std::string(__cdecl*)(std::string, std::string),
    boost::_bi::list2<boost::_bi::value<std::string>, boost::_bi::value<std::string> > >
    RbxBindStr2;

#include "v8datamodel/UserController.h"

using namespace RBX;

// INFERRED: 005a0e30 is a thiscall tail thunk: forwards this->member (+0x2e4) as `this` of 0x5e9520.
struct Fn005e9520Target
{
	void run();
};

struct Fn005a0e30Self
{
	char pad[0x2e4];
	Fn005e9520Target* member;
	void forward();
};

void Fn005a0e30Self::forward()
{
	member->run();
}

#include "v8datamodel/Backpack.h"

#include "v8datamodel/Lighting2008.h"
#include "script/ScriptContext.h"
#include "v8datamodel/Teams.h"
#include "v8datamodel/SpawnerService.h"

namespace RBX
{
	DataModel::~DataModel()
	{
		if (runService)
			runService->Notifier<RunService, RunTransition>::removeListener(this);
	}

	template<>
	const Name& NonFactoryProduct<ServiceProvider, sDataModel>::getClassName() const
	{
		return Name::declare<sDataModel>();
	}
}

namespace RBX
{
	// util/Object.h declares Creator::create() only (definition as in AppUnit400_2008Creators.cpp).
	template<typename Class, typename DerivedClass, const char* ClassName>
	boost::shared_ptr<Object> FactoryProduct<Class, DerivedClass, ClassName>::Creator::create() const
	{
		return Creatable<Instance>::create<Class>();
	}
}

#include "network/Players.h"
#include "util/IMetric.h"
#include "util/Log.h"
#include "v8world/World.h"
#include "metadata-load/v8xml/SerializerV2.h"
#include "util/Http.h"
#include "ActiveDocView.h"

template void RBX::Reflection::SignalDescImpl<2, void(boost::shared_ptr<RBX::Instance>, int)>::fire(
    RBX::Reflection::SignalSource*, boost::shared_ptr<RBX::Instance>, int);

namespace RBX
{
	void DataModel::clearContents()
	{
		workspace->setMouseCommand(NULL);
		workspace->removeAllChildren();
		workspace->setCamera(NULL);
		starterPackService->removeAllChildren();
		if (Teams* teams = find<Teams>())
			teams->removeAllChildren();
		if (SpawnerService* spawners = find<SpawnerService>())
			spawners->ClearSpawners();
		if (ChangeHistoryService* history = find<ChangeHistoryService>())
			history->reset();
		if (Lighting* lighting = find<Lighting>())
			lighting->removeAllChildren();
		if (ScriptContext* script = find<ScriptContext>())
		{
			script->closeState();
			ScriptContext::propScriptsDisabled.setValue(script, false);
		}
	}

}

template class boost::shared_ptr<boost::recursive_mutex>;
template boost::shared_ptr<RBX::Workspace> RBX::Creatable<RBX::Instance>::create<RBX::Workspace, RBX::DataModel*>(
    RBX::DataModel*);
template boost::shared_ptr<RBX::GuiRoot> RBX::Creatable<RBX::Instance>::create<RBX::GuiRoot>();
template boost::shared_ptr<RBX::LocalBackpack> RBX::Creatable<RBX::Instance>::create<RBX::LocalBackpack>();
template struct boost::detail::function::void_function_obj_invoker0<RbxBindStr1, void>;
template struct boost::detail::function::void_function_obj_invoker0<RbxBindStr2, void>;
template boost::shared_ptr<ControllerService> Creatable<Instance>::create<ControllerService>();
template class boost::detail::function::void_function_obj_invoker0<
    boost::_bi::bind_t<std::string, std::string(__cdecl*)(std::string),
        boost::_bi::list1<boost::_bi::value<std::string> > >,
    void>;
template RBX::DescribedNonCreatable<RBX::DataModel, RBX::ServiceProvider, RBX::sDataModel>::DescribedNonCreatable();
template void RBX::Name::callDoDeclare<RBX::sBackpack>();
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::LocalBackpackItem, RBX::Widget,
    RBX::sLocalBackpackItem>::Creator::create() const;

extern "C" int __fastcall fn_0045de20(void* self, int unusedEdx);
extern "C" int __fastcall fn_005a38f0(void* self, int unusedEdx, int a1);

namespace RBX
{
	// INFERRED: renderPass2d body follows 0057a1b0 disassembly and the 2007 analog.
	void DataModel::renderPass2d(Adorn* adorn, IMetric* metric)
	{
		if (!renderEnabled)
			return;
		if (!adorn || !metric)
			return;

		tempMetric = metric;

		workspace->render2d(adorn);
		GuiRoot::render2dItem(adorn, Network::Players::findLocalPlayer(this)
		                                 ? static_cast<GuiItem*>(localBackpack.get())
										 : static_cast<GuiItem*>(starterPackService.get()));
		guiRoot->render2d(adorn);

		Network::Players* players = create<Network::Players>();
		Network::Player* player = players->getLocalPlayer();
		if (player)
		{
			for (unsigned i = 0; i < player->numChildren(); i++)
			{
				IRenderable* renderable = dynamic_cast<IRenderable*>(player->getChild(i));
				if (renderable)
					renderable->render2d(adorn);
			}
		}

		std::string text;
		if (uiMessage == "[[[progress]]]")
		{
			std::string joints("numJoints");
			std::string primitives("numPrimitives");
			text = "Bricks: " + evaluate(primitives) + " Connectors: " + evaluate(joints);
		}
		else
		{
			text = uiMessage;
		}

		if (text.size() > 0)
		{
			G3D::Rect2D viewport = adorn->getViewport();
			G3D::Vector2 center = viewport.center();
			int w = (int)viewport.width();
			int fontSize = (int)(w * 0.02f);
			float halfW = viewport.width() * 0.3f;
			G3D::Vector2 halfSize(halfW, halfW * 0.3f);

			G3D::Vector2 lo = center - halfSize;
			G3D::Vector2 hi = center + halfSize;
			adorn->rect2d(G3D::Rect2D::xyxy(lo, hi), GuiItem::translucentBackdrop());

			const G3D::Vector3& m = G3D::Vector3::minFinite();
			adorn->outlineRect2d(G3D::Rect2D::xyxy(lo, hi), 2.0f, G3D::Color4(G3D::Color3(m.x, m.y, m.z), 1.0f));

			adorn->drawFont2D(text, center, (double)fontSize, G3D::Color4(G3D::Color3::white(), 1.0f),
			    G3D::Color4::zero(), Adorn::XALIGN_CENTER, Adorn::YALIGN_CENTER, Adorn::PROPORTIONAL_SPACING);
		}

		UserInputBase* input = (UserInputBase*)(((int*)fn_0045de20(this, 0))[0x130 / 4]);
		if (input)
		{
			if (forceArrowCursor)
				input->setCursorId(adorn, ContentId::fromAssets("Textures\\ArrowCursor.png"));
			else
				fn_005a38f0(workspace.get(), 0, (int)adorn);
			input->renderGameCursor(adorn);
		}

		tempMetric = 0;
	}

	static std::string report(double time)
	{
		if (time > 0.0)
		{
			std::string t = Log::formatTime(time);
			int percent = (int)(time * 3000.0);
			char buffer[256];
			sprintf(buffer, "%i %%  %s (%.3gfps)", percent, t.c_str(), 1.0 / time);
			return std::string(buffer);
		}
		else
		{
			return Log::formatTime(time);
		}
	}

	std::string DataModel::evaluate(const std::string& valueName) const
	{
		World* world = workspace->getWorld();

		if (valueName == "SimCpu")
			return report(runService->unknown0x1c8);
		if (valueName == "GfxCpu")
			return report(runService->unknown0x1d0);
		if (valueName == "UiCpu")
			return report(runService->unknown0x1d8);
		if (valueName == "IdleCpu")
			return G3D::format("%.2g %%", runService->getIdleCpuPercent());
		if (valueName == "FPS")
			return G3D::format("%.3g", runService->frameRate());
		if (valueName == "drawId")
			return StringConverter<int>::convertToString(drawId);
		if (valueName == "graphicsMode")
			return tempMetric->getMetric(valueName);
		if (valueName == "FRM")
			return tempMetric->getMetric(valueName);
		if (valueName == "Particles")
			return tempMetric->getMetric(valueName);
		if (valueName == "Shadows")
			return tempMetric->getMetric(valueName);
		if (valueName == "antiAliasing")
			return tempMetric->getMetric(valueName);
		if (valueName == "bevels")
			return tempMetric->getMetric(valueName);
		if (valueName == "videoMemory")
			return tempMetric->getMetric(valueName);
		if (valueName == "GfxTime")
			return tempMetric->getMetric(valueName);
		if (valueName == "numPrimitives")
			return StringConverter<int>::convertToString(world->getNumPrimitives());
		if (valueName == "numJoints")
			return StringConverter<int>::convertToString(world->getNumJoints());
		if (valueName == "numContacts")
			return StringConverter<int>::convertToString(world->getNumContacts());
		if (valueName == "numContactsInCollisionStage")
			return StringConverter<int>::convertToString(world->getMetric(IWorldStage::NUM_CONTACTSTAGE_CONTACTS));
		if (valueName == "numSteppingContacts")
			return StringConverter<int>::convertToString(world->getMetric(IWorldStage::NUM_STEPPING_CONTACTS));
		if (valueName == "numTouchingContacts")
			return StringConverter<int>::convertToString(world->getMetric(IWorldStage::NUM_TOUCHING_CONTACTS));
		if (valueName == "maxTreeDepth")
			return StringConverter<int>::convertToString(world->getMetric(IWorldStage::MAX_TREE_DEPTH));
		if (valueName == "contactPairHitRatio")
			return StringConverter<float>::convertToString(BlockBlockContact::contactPairHitRatio());
		if (valueName == "contactFeatureHitRatio")
			return StringConverter<float>::convertToString(BlockBlockContact::contactFeatureHitRatio());
		if (valueName == "numLinkCalls")
			return StringConverter<int>::convertToString(world->getNumLinkCalls());
		if (valueName == "numHashNodes")
			return StringConverter<int>::convertToString(world->getNumHashNodes());
		if (valueName == "maxBucketSize")
			return StringConverter<int>::convertToString(world->getMaxBucketSize());
		// World +0x80 float (getter name provisional, see Blockers).
		if (valueName == "eThrottle")
			return StringConverter<float>::convertToString(world->getThrottlePercentage());
		if (valueName == "solverIterations")
			return StringConverter<int>::convertToString(world->getKernel().solverIterations());
		if (valueName == "matrixSize")
			return StringConverter<int>::convertToString(world->getKernel().matrixSize());

		int numGroupJobs = world->getKernel().numBodies();
		int numProjectileJobs = 0;

		if (valueName == "numBodies")
			return StringConverter<int>::convertToString(numGroupJobs + numProjectileJobs);
		if (valueName == "numLeafBodies")
			return StringConverter<int>::convertToString(world->getKernel().numLeafBodies());
		if (valueName == "numGroupJobs")
			return StringConverter<int>::convertToString(numGroupJobs);
		if (valueName == "numProjectileJobs")
			return StringConverter<int>::convertToString(numProjectileJobs);
		if (valueName == "numConstraints")
			return StringConverter<int>::convertToString(world->getKernel().numConnectors());
		if (valueName == "numPoints")
			return StringConverter<int>::convertToString(world->getKernel().numPoints());
		if (valueName == "percentConnectorsActive")
			return StringConverter<float>::convertToString(ContactConnector::percentConnectorsActive());
		if (valueName == "energyBody")
			return StringConverter<float>::convertToString(world->getKernel().bodyKineticEnergy());
		if (valueName == "energyConnector")
			return StringConverter<float>::convertToString(world->getKernel().connectorSpringEnergy());
		if (valueName == "energyTotal")
			return StringConverter<float>::convertToString(world->getKernel().totalKineticEnergy());

		return "?";
	}

	void DataModel::loadContent(ContentId contentId)
	{
		G3D::RealTime start = G3D::System::time();
		std::auto_ptr<std::istream> stream = ServiceProvider::create<ContentProvider>(this)->getContent(contentId);
		G3D::RealTime loaded = G3D::System::time();
		StandardOut::singleton()->print(MESSAGE_INFO, "DataModel Loading %s", contentId.c_str());
		SerializerV2 serializer;
		serializer.load(*stream, this);
		G3D::RealTime parsed = G3D::System::time();
		workspace->joinAllHack();
		G3D::RealTime joined = G3D::System::time();
		workspace->unknown0x410 = loaded - start;
		workspace->unknown0x418 = parsed - loaded;
		workspace->unknown0x420 = joined - parsed;
	}

	boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > DataModel::get(ContentId contentId)
	{
		std::auto_ptr<std::istream> stream = ServiceProvider::create<ContentProvider>(this)->getContent(contentId);
		TextXmlParser machine(stream->rdbuf());
		std::auto_ptr<XmlElement> root = machine.parse();
		boost::shared_ptr<std::vector<boost::shared_ptr<Instance> > > result(
		    new std::vector<boost::shared_ptr<Instance> >);
		SerializerV2 serializer;
		serializer.loadInstances(root.get(), *result);
		return result;
	}

	void DataModel::save(ContentId contentId)
	{
		std::stringstream stream;
		{
			boost::scoped_ptr<XmlElement> root(SerializerV2::newRootElement());
			writeChildren(root.get());
			TextXmlWriterWithEmbeddedContent machine(this ? getContentProvider() : 0, stream);
			machine.serialize(root.get());
			stream.flush();
		}
		std::string response;
		Http(contentId.toString()).post(stream, true, response);
	}

	static Reflection::BoundFuncDesc<DataModel,
	    boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > >(ContentId), 1>
	    func_get(&DataModel::get, "get", "url", Reflection::FunctionDescriptor::AnyCaller); // 007f3470
	static Reflection::BoundFuncDesc<DataModel,
	    boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > >(ContentId), 1>
	    func_GetObjects(&DataModel::get, "GetObjects", "url", Reflection::FunctionDescriptor::AnyCaller); // 007f34a0
	static Reflection::BoundFuncDesc<DataModel, void(ContentId), 1> func_Load(
	    &DataModel::loadContent, "Load", "url", Reflection::FunctionDescriptor::AnyCaller); // 007f34d0
	static Reflection::BoundFuncDesc<DataModel, void(ContentId), 1> func_Save(
	    &DataModel::save, "Save", "url", static_cast<Reflection::FunctionDescriptor::Security>(4)); // 007f3500
	static Reflection::BoundFuncDesc<DataModel, std::string(std::string, bool), 2> func_HttpGet(&DataModel::httpGet,
	    "HttpGet", "url", "synchronous", false, static_cast<Reflection::FunctionDescriptor::Security>(4)); // 007f3530
	static Reflection::BoundFuncDesc<DataModel, void(), 0> func_ClearContent(
	    &DataModel::clearContents, "ClearContent", Reflection::FunctionDescriptor::AnyCaller); // 007f35b0
	static Reflection::BoundFuncDesc<DataModel, void(std::string), 1> func_SetMessage(
	    &DataModel::setUiMessage, "SetMessage", "message", Reflection::FunctionDescriptor::AnyCaller); // 007f3610
	static Reflection::BoundFuncDesc<DataModel, void(), 0> func_ClearMessage(
	    &DataModel::clearUiMessage, "ClearMessage", Reflection::FunctionDescriptor::AnyCaller); // 007f3640
	static Reflection::BoundFuncDesc<DataModel, void(), 0> func_SetMessageBrickCount(&DataModel::setUiMessageBrickCount,
	    "SetMessageBrickCount", Reflection::FunctionDescriptor::AnyCaller); // 007f3670
}

boost::shared_ptr<RBX::DataModel> getActiveDataModel()
{
	return activeDocDataModel;
}

template class boost::shared_ptr<RBX::DataModel>;

namespace RBX
{
	namespace Reflection
	{
		template<typename Class, typename Function>
		BoundFuncDesc<Class, Function, 3>::BoundFuncDesc(
		    typename BoundFuncDesc<Class, Function, 3>::FunctionSig function, const char* name, const char* arg1Name,
		    const char* arg2Name, const char* arg3Name, typename BoundFuncDesc<Class, Function, 3>::Arg3 default3,
		    Security security)
		    : FuncDesc<Class>(name, security),
		      function(function),
		      default1(),
		      default2(),
		      default3(default3)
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

		template<typename Class, typename Function>
		void BoundFuncDesc<Class, Function, 3>::execute(DescribedBase* instance, Arguments& arguments) const
		{
			Value arg1 = default1;
			arguments.get(1, arg1);
			Value arg2 = default2;
			arguments.get(2, arg2);
			Value arg3 = default3;
			arguments.get(3, arg3);

			Class* o = dynamic_cast<Class*>(instance);
			if (!o)
				throw std::bad_cast();

			call<typename result_type>(o, arguments.returnValue, arg1, arg2, arg3);
		}

		template class BoundFuncDesc<DataModel, std::string(std::string, std::string, bool), 3>;
	}

	// 007f3570: dynamic initializer of the "HttpPost" descriptor (object 00975158; atexit 007fd4f0). INFERRED: the security value 4
	static Reflection::BoundFuncDesc<DataModel, std::string(std::string, std::string, bool), 3> f_httpPost(
	    &DataModel::httpPost, "HttpPost", "url", "data", "synchronous", false,
	    (Reflection::FunctionDescriptor::Security)4);
}

namespace RBX
{
	double RunService::getIdleCpuPercent() const
	{
		double idle = 1.0 - (1.0 / framePeriod) * (unknown0x1d8 + unknown0x1d0 + unknown0x1c8);
		return std::max(0.0, idle) * 100.0;
	}
}



// ---- merged from DataModelOnDescendentAdded.cpp ----
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// INFERRED: no class header available; callees declared by address. Target is a
// __thiscall member with one stack arg, written as __fastcall(self, edx, arg) -> ret 4.

#include "Network/Players.h"
#include "v8datamodel/Selection.h"

// INFERRED: Static initialization generates the target atexit destructor.
// removed: prop_SkyRt is initialized by its gated unit.

// 0057b040

namespace RBX
{
	void __thiscall DataModel::onDescendentAdded(Instance* instance)
	{
		ServiceProvider::onDescendentAdded(instance);
		setDirty(true);
	}

}

// INFERRED: RBX::Workspace::update (placeholder name for 005a0e30)

void RBX::Workspace::update()
{
	world->update();
}

#ifdef RBX_NATIVE_DATAMODEL_HTTPGET
#include <string>

namespace RBX
{
	// 007f3530 (initializer) / 007fd4e0 (atexit destructor): object 00974e68
	static Reflection::BoundFuncDesc<DataModel, std::string(std::string, bool), 2> httpGetFunction(&DataModel::httpGet,
	    "HttpGet", "url", "synchronous", false, static_cast<Reflection::FunctionDescriptor::Security>(4));
}
#endif

// 00575060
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

template class RBX::FilteredSelection<class RBX::ModelInstance>;
template class RBX::Reflection::BoundFuncDesc<class RBX::DataModel, void __cdecl(void), 0>;

namespace RBX
{
	DataModel::DataModel()
	    : VerbContainer(NULL),
	      workspace(Creatable<Instance>::create<Workspace>(this)),
	      guiRoot(Creatable<Instance>::create<GuiRoot>()),
	      guiHooks(Creatable<Instance>::create<GuiRoot>()),
	      guiTarget(NULL),
	      forceArrowCursor(true),
	      drawId(0),
	      dirty(false),
	      renderEnabled(false),
	      mutex(new boost::recursive_mutex)
	{
		setName("Level");
	}
}

template boost::shared_ptr<RBX::DataModel> RBX::Creatable<RBX::Instance>::create<RBX::DataModel>();
