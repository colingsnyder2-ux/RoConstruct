// DebrisService.cpp
// Debris, chat, lighting, stats, verbs, and RunningBase humanoid states.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/DebrisService.h"
#include "v8datamodel/TimerService.h"
#include "v8tree/ServiceFind.h"
#include "humanoid/Humanoid.h"
#include "v8datamodel/SpawnLocation.h"
#include "v8datamodel/GeometryService.h"
#include "v8datamodel/Workspace.h"
#include "v8world/ContactManager.h"
#include "v8datamodel/Filters.h"
#include "v8datamodel/PhysicsService.h"
#include "util/Log.h"
#include "GlobalSettingsValues.h"
#include "v8datamodel/ForceField.h"
#include "AppDraw/Draw.h"
#include "v8datamodel/Message.h"
#include "Network/Players.h"
#include "gui/GuiBuilder.h"
#include <boost/algorithm/string/trim.hpp>
#include "v8datamodel/Flag.h"
#include "v8datamodel/FlagStand.h"
#include "v8datamodel/FlagStandService.h"
#include "v8datamodel/Sparkles.h"
#include "tool/Dragger.h"
#include "tool/MegaDragger.h"
#include "tool/DragUtilities.h"
#include "v8datamodel/Teams.h"
#include "v8datamodel/Backpack.h"
#include "v8datamodel/Lighting.h"
#include "v8datamodel/Sky.h"
#include "v8datamodel/Decal.h"
#include "StandardVerbs.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Selection.h"
#include "util/Sound.h"
#include "CameraCommands.h"
#include "v8xml/SerializerV2.h"
#include "v8datamodel/Feature.h"
#include "v8datamodel/ToolsPart.h"
#include "v8datamodel/Rocket.h"
#include "v8kernel/Kernel.h"
#include "v8datamodel/JointsService.h"
#include "v8tree/InstanceAncestry.h"

namespace RBX
{
	// Adds a force at a world point, with the matching torque about the center.
	inline void SimBody::accumulateForce(const G3D::Vector3& _force, const G3D::Vector3& worldPos)
	{
		updateIfDirty();
		force += _force;
		torque += (worldPos - pv.position.translation).cross(_force);
	}

	char sDebrisService[] = "Debris";
}

using namespace RBX;

static Reflection::PropDescriptor<DebrisService, int> prop_MaxItems("MaxItems", "Data", &DebrisService::getMaxItems,
    &DebrisService::setMaxItems, Reflection::PropertyDescriptor::STANDARD);
static Reflection::BoundFuncDesc<DebrisService, void(boost::shared_ptr<Instance>, double), 2> func_AddItem(
    &DebrisService::addItem, "AddItem", "item", "lifetime", 10.0, Reflection::FunctionDescriptor::NeedTrustedCaller);

// Removes the item from the tree if it still exists, logging any error.
static void cleanup(boost::weak_ptr<Instance> item)
{
	try
	{
		boost::shared_ptr<Instance> i = item.lock();
		if (i)
			i->setParent(NULL);
	}
	catch (std::exception& e)
	{
		StandardOut::singleton()->print(MESSAGE_WARNING, e);
	}
}

namespace RBX
{
	DebrisService::DebrisService() : Base(static_cast<const char*>(sDebrisService)), maxItems(300), timer(NULL) {}

	// Sets the item limit and trims the queue to it.
	void DebrisService::setMaxItems(int value)
	{
		if (value != maxItems)
		{
			if (value < 0)
				throw std::runtime_error("DebrisService MaxItems must be greater than 0");

			maxItems = value;
			raisePropertyChanged(prop_MaxItems);
			DebrisService::cleanup();
		}
	}

	// Queues an item for timed removal and enforces the limit.
	void DebrisService::addItem(boost::shared_ptr<Instance> item, double lifetime)
	{
		if (timer)
			timer->delay(boost::bind(&::cleanup, item), lifetime);

		queue.push(item);
		DebrisService::cleanup();
	}

	// Removes the oldest items until the queue is within the limit.
	void DebrisService::cleanup()
	{
		while ((int)queue.size() > maxItems)
		{
			::cleanup(queue.front());
			queue.pop();
		}
	}

	// Flushes the queue and takes the new provider's timer service.
	void DebrisService::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
	{
		while ((int)queue.size() > 0)
		{
			::cleanup(queue.front());
			queue.pop();
		}

		timer = ServiceProvider::create<TimerService>(newProvider);
	}

	char sTimerService[] = "Timer"; // the 2008 class name is "Timer"

	TimerService::TimerService() {}

	// Queues a callback, keeping the list ordered by due time.
	void TimerService::delay(boost::function0<void> func, double seconds)
	{
		Item item;
		item.time = G3D::System::getLocalTime() + seconds;
		item.func = func;

		// Inserts before the first later item, else appends.
		for (std::list<Item>::iterator iter = items.begin(); iter != items.end(); ++iter)
		{
			if (iter->time > item.time)
			{
				items.insert(iter, item);
				goto done; // one shared exit: a plain return duplicates the Item destructor
			}
		}

		items.push_back(item);
	done:;
	}

	// Runs every callback whose time has arrived.
	void TimerService::onEvent(const RunService* source, Heartbeat event)
	{
		double time = G3D::System::getLocalTime();

		while (items.size() > 0)
		{
			Item& item = items.front();

			if (time >= item.time)
			{
				try
				{
					item.func();
				}
				catch (std::exception& e)
				{
					StandardOut::singleton()->print(MESSAGE_WARNING, e);
				}

				items.pop_front();
			}
			else
			{
				break;
			}
		}
	}

	// Moves the heartbeat connection to the new service provider.
	void TimerService::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
	{
		Notifier<RunService, Heartbeat>::disconnect(runService, this);
		runService = shared_from(ServiceProvider::create<RunService>(newProvider));
		Notifier<RunService, Heartbeat>::connect(runService, this);
	}

	char sGeometryService[] =
	    "Geometry";

	GeometryService::GeometryService() : Base(static_cast<const char*>(sGeometryService)), workspace(NULL) {}

	void GeometryService::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
	{
		if (newProvider)
			workspace = newProvider->create<Workspace>();
	}

	// Collects the parts touching a box.
	void GeometryService::getPartsTouchingExtents(
	    const Extents& extents, const Primitive* ignore, G3D::Array<PartInstance*>& result)
	{
		if (workspace)
		{
			ContactManager& contactManager = workspace->getWorld()->getContactManager();
			primitives.fastClear();
			contactManager.getPrimitivesTouchingExtents(extents, ignore, primitives);
			for (int i = 0; i < primitives.size(); ++i)
				result.append(PartInstance::fromPrimitive(primitives[i]));
		}
	}

	// Casts a ray that ignores one model and non-colliding parts and returns the hit point.
	G3D::Vector3 GeometryService::getHitLocationFilterStairs(Instance* filterModel, G3D::Ray ray)
	{
		if (!workspace)
			return G3D::Vector3::ZERO;

		FilterStairs filter(filterModel);
		ContactManager& contactManager = workspace->getWorld()->getContactManager();
		G3D::Vector3 hitPoint(0.0f, 0.0f, 0.0f);
		std::vector<const Primitive*> ignore;
		Primitive* hit = contactManager.getHit(ray, &ignore, &filter, hitPoint);
		if (!hit)
			hitPoint = ray.unit().origin + ray.direction;

		return hitPoint;
	}

	const char sPhysicsService[] = "PhysicsService";

	Reflection::SignalDesc<PhysicsService, void(boost::shared_ptr<Instance>)> PhysicsService::eventAdded(
	    "AssemblyAdded", "part");
	Reflection::SignalDesc<PhysicsService, void(boost::shared_ptr<Instance>)> PhysicsService::eventRemoved(
	    "AssemblyRemoved", "part");

	PhysicsService::~PhysicsService() {}

	// Announces and records a part whose physics turned on.
	void PhysicsService::onAdded(PartInstance* part)
	{
		eventAdded.fire(this, shared_from(part));
		std::pair<std::set<PartInstance*>::iterator, bool> result = parts.insert(part);
	}

	void PhysicsService::onRemoved(PartInstance* part)
	{
		parts.erase(part);
		eventRemoved.fire(this, shared_from(part));
	}

	void PhysicsService::onEvent(const World* source, AssemblyPhysicsOn event)
	{
		onAdded(PartInstance::fromPrimitive(event.primitive));
	}

	void PhysicsService::onEvent(const World* source, AssemblyPhysicsOff event)
	{
		onRemoved(PartInstance::fromPrimitive(event.primitive));
	}

	// Moves the physics on and off listeners from the old world to the new one.
	void PhysicsService::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
	{
		if (Workspace* workspace = ServiceProvider::find<Workspace>(oldProvider))
		{
			World* world = workspace->getWorld();
			Notifier<World, AssemblyPhysicsOn>::disconnect(world, this);
			Notifier<World, AssemblyPhysicsOff>::disconnect(world, this);
		}
		if (Workspace* workspace = ServiceProvider::find<Workspace>(newProvider))
		{
			World* world = workspace->getWorld();
			Notifier<World, AssemblyPhysicsOn>::connect(world, this);
			Notifier<World, AssemblyPhysicsOff>::connect(world, this);
		}
	}

	namespace Stats
	{
		// Creates a named child item.
		Item* Item::createChildItem(const char* name)
		{
			boost::shared_ptr<Item> item = Creatable<Instance>::create<Item>();
			item->setName(name);
			item->setParent(this);
			return item.get();
		}
	}
}

// INFERRED: sScript decays to const char* here; empty body gets vtable
// stores, classDescriptor and FactoryProduct base from the implicit constructor.
template<>
RBX::DescribedCreatable<RBX::Script, RBX::Instance, RBX::sScript>::DescribedCreatable()
{
}

extern const char sProfilingItem[];

class ProfilingItem : public RBX::DescribedNonCreatable<ProfilingItem, RBX::Stats::Item, sProfilingItem>
{
	const RBX::Profiling::Profiler& profiler; // +0x158

public:
	ProfilingItem(const RBX::Profiling::Profiler& profiler)
	    : profiler(profiler)
	{
	}

	// Returns total time, sample span and frame count over a profiler window.
	RBX::Reflection::Tuple getTimes(double window)
	{
		RBX::Profiling::Bucket data = profiler.getData(window);
		RBX::Reflection::Tuple result(3);
		result.values[0] = data.getTotalTime();
		double span = data.sampleTimeSpan;
		result.values[1] = span;
		result.values[2] = data.frames;
		return result;
	}

protected:
	virtual void update();
};

const char sProfilingItem[] = "ProfilingItem";

namespace RBX
{
	namespace Stats
	{
		char sStatsItem[] = "StatsItem";
		char sStats[] = "Stats";

		static Reflection::BoundFuncDesc<Item, std::string(), 0> func_GetValueString(
		    &Item::getStringValue2, "GetValueString", Reflection::FunctionDescriptor::AnyCaller);
		static Reflection::BoundFuncDesc<Item, double(), 0> func_GetValue(
		    &Item::getValue, "GetValue", Reflection::FunctionDescriptor::AnyCaller);
		static Reflection::BoundFuncDesc<ProfilingItem, Reflection::Tuple(double), 1> func_GetTimes(
		    &ProfilingItem::getTimes, "GetTimes", "window", 0.0, Reflection::FunctionDescriptor::AnyCaller);

		double Item::getValue()
		{
			update();
			return val;
		}

		std::string Item::getStringValue2()
		{
			update();
			return sValue;
		}

		void Item::formatMem(size_t bytes)
		{
			setValue(bytes, Log::formatMem(bytes));
		}

		// Sets the value with printf-style display text.
		void __cdecl Item::formatValue(double value, const char* format, ...)
		{
			va_list args;
			va_start(args, format);
			setValue(value, G3D::vformat(format, args));
			va_end(args);
		}

		template<>
		void Item::formatValue<double>(const double& value)
		{
			formatValue(value, "%.3g", value);
		}

		template<>
		void Item::formatValue<float>(const float& value)
		{
			formatValue(value, "%.3g", value);
		}

		template<>
		void Item::formatValue<int>(const int& value)
		{
			formatValue(value, "%d", value);
		}

		template<>
		void Item::formatValue<unsigned int>(const unsigned int& value)
		{
			formatValue(value, "%d", value);
		}

		template<>
		void Item::formatValue<bool>(const bool& value)
		{
			sValue = value ? "true" : "false";
			val = value ? 1 : 0;
		}

		bool Item::askAddChild(const Instance* instance) const
		{
			return dynamic_cast<const Item*>(instance) != NULL;
		}

		// Creates a child item bound to a memory size.
		Item* Item::createBoundMemChildItem(const char* name, const size_t& value)
		{
			boost::shared_ptr<Item> item = Creatable<Instance>::create<TypedMemItem>(&value);
			item->setName(name);
			item->setParent(this);
			return item.get();
		}

		// Creates a child item bound to a profiler.
		Item* Item::createBoundChildItem(const Profiling::Profiler& profiler)
		{
			boost::shared_ptr<Item> item =
			    Creatable<Instance>::create<ProfilingItem, const Profiling::Profiler&>(profiler);
			item->setName(profiler.name.c_str());
			item->setParent(this);
			return item.get();
		}

		TypedMemItem::TypedMemItem(const size_t* value) : TypedStatsItem<size_t>(value) {}

		void TypedMemItem::update()
		{
			formatMem(func());
		}

		StatsService::StatsService() : DescribedNonCreatable<StatsService, Instance, sStats>("Stats") {}

		bool StatsService::askAddChild(const Instance* instance) const
		{
			return dynamic_cast<const Item*>(instance) != NULL;
		}

		XmlElement* StatsService::write()
		{
			return NULL;
		}
	}

	// INFERRED: process-wide profiling window, double at 0094f640 (.data, initial 3.0); no header declares it (the same
}

// Refreshes the item's value and text from the profiler.
void ProfilingItem::update()
{
	RBX::Profiling::Bucket data = profiler.getData(RBX::profilerWindow);
	if (data.sampleTimeSpan > 0)
	{
		val = data.wallTimeSpan / data.sampleTimeSpan;
		__declspec(align(64)) char buffer[256]; // INFERRED: size; the frame keeps it 64-byte aligned
		if (dynamic_cast<const RBX::Profiling::CountProfiler*>(&profiler))
			sprintf(buffer, "%.3g/s", val);
		else if (data.frames > 0)
		{
			std::string frameTime = RBX::Log::formatTime(data.getFrameTime());
			sprintf(buffer, "%s, %.3gfps (%.3g%%)", frameTime.c_str(), data.getNominalFPS(), 100 * val);
		}
		else
			sprintf(buffer, "%.3g%%", 100 * val);
		sValue = buffer;
	}
	else
	{
		val = 0;
		sValue = "?";
	}
}

namespace RBX
{
	template boost::shared_ptr<Stats::Item> Creatable<Instance>::create<Stats::Item, const char*>(const char*);

	namespace Stats
	{
		template Item* Item::createBoundChildItem<unsigned int>(const char*, const unsigned int&);
	}

	char sForceField[] = "ForceField"; // 0095c3a8 (.data; doDeclare 005bf9c0, classDescriptor 005c0400)

	// ForceField class descriptor.
	template<>
	Reflection::ClassDescriptor& Reflection::Described<ForceField, sForceField,
	    FactoryProduct<ForceField, Instance, sForceField> >::classDescriptor()
	{
		static Reflection::ClassDescriptor descriptor(Instance::classDescriptor(), sForceField);
		return descriptor;
	}

	// bound with the adorn and cycle by render3dAdorn and applied to the parent and each descendant.
	static void renderPart(boost::shared_ptr<Instance> instance, Adorn* adorn, int cycle)
	{
		if (PartInstance* part = dynamic_cast<PartInstance*>(instance.get()))
		{
			if (part->getAlphaModifier() != 0.0f)
			{
				float a = (cycle < 15 ? cycle : 30 - cycle) * (1.0f / 15.0f);
				Draw::selectionBox(
				    part->getPart(), adorn, G3D::Color4(a, 0.0f, 1.0f - a, 0.5f)); // 00676e00 (Draw.cpp, Color4 overload)
			}
		}
	}

	// Returns true if the instance has a force field as a direct child.
	bool ForceField::hasForceField(Instance* instance)
	{
		for (size_t i = 0; i < instance->numChildren(); ++i)
		{
			if (dynamic_cast<ForceField*>(instance->getChild(i)))
				return true;
		}

		return false;
	}

	// the tail recursion is a loop in the original.
	bool ForceField::isProtectedRecursive(Instance* instance)
	{
		if (hasForceField(instance))
			return true;

		Instance* parent = instance->getParent();
		if (parent && !dynamic_cast<Workspace*>(parent))
			return isProtectedRecursive(parent);

		return false;
	}

	ForceField::ForceField() : rendered(false), sparkleCycle(0)
	{
		setName("ForceField");
	}

	bool ForceField::isProtected(Instance* instance)
	{
		return isProtectedRecursive(instance);
	}

	bool ForceField::askSetParent(const Instance* instance) const
	{
		return dynamic_cast<const Workspace*>(instance) == NULL;
	}

	// Draws the animated force field over every part of the parent model.
	void ForceField::render3dAdorn(Adorn* adorn)
	{
		Instance* parent = getParent();

		if (rendered && !dynamic_cast<Workspace*>(parent))
		{
			sparkleCycle = (sparkleCycle + 1) % 30;
			parent->visitDescendents(boost::bind(&renderPart, _1, adorn, sparkleCycle));
			renderPart(shared_from(parent), adorn, sparkleCycle);
		}

		rendered = true;
	}

	char sMessage[] = "Message";
	char sHint[] = "Hint";

	static Reflection::PropDescriptor<Message, std::string> desc_Text(
	    "Text", "Appearance", &Message::getText, &Message::setText, Reflection::PropertyDescriptor::STANDARD);

	Message::Message() : Base("Message") {}

	// Changes the message text.
	void Message::setText(const std::string& value)
	{
		if (text != value)
		{
			text = value;
			raisePropertyChanged(desc_Text);
		}
	}

	// Draws the message centred over a dimmed full screen.
	void Message::renderFullScreen(Adorn* adorn)
	{
		G3D::Rect2D rect = adorn->getViewport();
		Rect translucentArea = rect;
		G3D::Vector2 textPos = translucentArea.center();

		adorn->rect2d(translucentArea.toRect2D(), G3D::Color4(0.5f, 0.5f, 0.5f, 0.5f));
		adorn->drawFont2D(text, textPos, 14.0, G3D::Color3::white(), G3D::Color3::black(), Adorn::XALIGN_CENTER,
		    Adorn::YALIGN_CENTER, Adorn::PROPORTIONAL_SPACING);
	}

	// Draws a player's personal message in a small top-left box.
	void Message::renderPersonalMsg(Adorn* adorn)
	{
		G3D::Rect2D rect = adorn->getViewport();
		Rect area(rect);
		area.low.x = rect.x0() + 30.0f;
		area.low.y = rect.y0() + 30.0f;
		area.high.x = rect.x1() * 0.25f + 30.0f;
		area.high.y = rect.y1() * 0.25f + 30.0f;
		G3D::Vector2 textPos = area.center();

		adorn->rect2d(area.toRect2D(), G3D::Color4(0.5f, 0.5f, 0.5f, 0.5f));
		adorn->drawFont2D(text, textPos, 14.0, G3D::Color3::white(), G3D::Color3::black(), Adorn::XALIGN_CENTER,
		    Adorn::YALIGN_CENTER, Adorn::PROPORTIONAL_SPACING);
	}

	// Draws the hint as a black bar along the bottom of the screen.
	void Hint::render2d(Adorn* adorn)
	{
		G3D::Rect2D rect = adorn->getViewport();
		Rect area(rect);
		area.low.x = rect.x0();
		area.low.y = rect.y1() - 20.0f;
		area.high.x = rect.x1();
		area.high.y = rect.y1();
		G3D::Vector2 textPos = area.center();

		adorn->rect2d(area.toRect2D(), G3D::Color3::black());
		adorn->drawFont2D(text, textPos, 14.0, G3D::Color3::white(), G3D::Color4::clear(), Adorn::XALIGN_CENTER,
		    Adorn::YALIGN_CENTER, Adorn::PROPORTIONAL_SPACING);
	}

	// Draws the message full screen, or as a personal box when parented to a player.
	void Message::render2d(Adorn* adorn)
	{
		if (text.size() > 0)
		{
			if (!dynamic_cast<Network::Player*>(getParent()))
			{
				renderFullScreen(adorn);
			}
			else
			{
				renderPersonalMsg(adorn);
			}
		}
	}
}

static const RBX::Name& utterance = RBX::Name::declare("utterance", -1);

// 00657c40 (file-local, result in esi): the SafeChat tree file. INFERRED name: the
static std::string safeChatFile()
{
	return RBX::LDraw2Lua::resolveMapPath("Fonts\\safechat.xml");
}

static boost::scoped_ptr<RBX::SafeChat> sing;
static boost::once_flag once_SafeChat_singleton = BOOST_ONCE_INIT;

static void SafeChat_singleton()
{
	sing.reset(new RBX::SafeChat());
}

static void del(RBX::ChatOption* c)
{
	delete c;
}

namespace RBX
{
	ChatOption::ChatOption() {}

	ChatOption::ChatOption(std::string text)
	{
		this->text = text;
	}

	ChatOption::~ChatOption()
	{
		std::for_each(children.begin(), children.end(), &del);
	}

	// Recursively builds the safe chat option tree from the utterance elements in the XML.
	void SafeChat::loadChildren(ChatOption* parent, const XmlElement* parentElement)
	{
		for (const XmlElement* child = parentElement->findFirstChildByTag(utterance); child != NULL;
		    child = parentElement->findNextChildWithSameTag(child))
		{
			std::string text;
			child->getValue(text);
			boost::algorithm::trim(text);

			ChatOption* option = new ChatOption(text);
			parent->children.push_back(option);
			loadChildren(option, child);
		}
	}

	// Walks the option tree by the menu indices in the code and returns that message text.
	std::string SafeChat::getMessage(std::vector<std::string> code)
	{
		ChatOption* option = chatRoot.get();

		for (unsigned int i = 1; i < code.size(); i++)
		{
			int index = boost::lexical_cast<int>(code[i]);

			if (index >= option->children.size())
				return "";

			option = option->children[index];
		}

		return option->text;
	}

	// Loads the safe chat option tree from its XML file.
	void SafeChat::loadChatTree()
	{
		std::string fileName = safeChatFile();
		std::ifstream stream(fileName.c_str(), std::ios_base::in | std::ios_base::binary);
		TextXmlParser parser(stream.rdbuf());
		std::auto_ptr<XmlElement> root = parser.parse();

		chatRoot.reset(new ChatOption());
		chatRoot->text = "ROOT";
		loadChildren(chatRoot.get(), root.get());
	}

	SafeChat& SafeChat::singleton()
	{
		boost::call_once(SafeChat_singleton, once_SafeChat_singleton);
		return *sing;
	}

	// Stores a fresh clone and reschedules itself while the flag has no children.
	void Flag::doUglyPeriodicCloneHack()
	{
		evilClone = clone();

		if (timer && numChildren() == 0)
		{
			timer->delay(boost::bind(&Flag::doUglyPeriodicCloneHack, shared_from(this)), 2.0);
		}
	}

	// Starts the cloning timer on entering the game and drops connections on leaving.
	void Flag::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
	{
		if (!oldProvider)
		{
			timer = ServiceProvider::create<TimerService>(newProvider);
			timer->delay(boost::bind(&Flag::doUglyPeriodicCloneHack, shared_from(this)), 2.0);
		}

		if (!newProvider)
		{
			flagTouched.disconnect();
			RunService* runService = ServiceProvider::create<RunService>(oldProvider);

			if (runService->getRunState() == RS_RUNNING)
			{
				if (Instance* evilC = evilClone.get())
				{
					Flag* flag = dynamic_cast<Flag*>(evilC);
					flag->getHandle();

					FlagStandService* flagStandService = ServiceProvider::create<FlagStandService>(this);
					if (!flagStandService->FindStandWithFlag(flag))
					{
						if (FlagStand* flagStand = flagStandService->FindClosestEmptyStandForFlag(flag))
						{
							flagStand->AffixFlag(flag);
						}
					}
				}
			}
		}
	}

	// Listens for touches once the flag's handle part is added.
	void Flag::onChildAdded(Instance* instance)
	{
		if (dynamic_cast<PartInstance*>(instance))
		{
			if (PartInstance* handle = getHandle())
			{
				flagTouched =
				    PartInstance::event_Touched.connect(handle, boost::bind(&Flag::onEvent_flagTouched, this, _1), 10);
			}
		}
	}

	const char sFlag[] = "Flag";

	static Reflection::PropDescriptor<Flag, BrickColor> prop_Color(
	    "TeamColor", "Data", &Flag::getTeamColor, &Flag::setTeamColor, Reflection::PropertyDescriptor::STANDARD);

	BrickColor Flag::getTeamColor() const
	{
		return teamColor;
	}

	bool Flag::canBePickedUpByPlayer(Network::Player* p)
	{
		return p->getNeutral() ? false : (p->getTeamColor() != getTeamColor());
	}

	Flag::~Flag() {}

	Flag::Flag() : timer(NULL)
	{
		setName(sFlag);
	}

	void Flag::setTeamColor(BrickColor color)
	{
		teamColor = color;
		raisePropertyChanged(prop_Color);
	}

	// Puts a loose flag on the nearest empty stand when a same-team player touches it.
	void Flag::onEvent_flagTouched(boost::shared_ptr<Instance> other)
	{
		Instance* parent = other->getParent();

		Humanoid* humanoid = Humanoid::modelIsCharacter(parent);
		if (!humanoid)
			return;

		Network::Player* player = Network::Players::getPlayerFromCharacter(parent);
		if (!player)
			return;

		if (player->getNeutral())
			return;

		BrickColor current = teamColor;
		if (player->getTeamColor() != current)
			return;

		FlagStandService* fss = ServiceProvider::create<FlagStandService>(this);
		if (!fss->FindStandWithFlag(this))
		{
			if (FlagStand* fs = fss->FindClosestEmptyStandForFlag(this))
			{
				fs->AffixFlag(this);
			}
		}
	}

// INFERRED: BoundProp<TextureId,1> at 0x97bf20 (vptr +0, owned pointer +0x18), reset to vtable 0x80b730; raw extern
// slots, no header declares it.

// INFERRED: walks parent chain to first ancestor castable to FoundNode, returns the matching ancestor node

	Effect::Effect() {}

	Effect::~Effect() {}

	char sRootInstance[] = "RootInstance";

	RootInstance::~RootInstance() {}

	void RootInstance::onDescendentAdded(Instance* instance)
	{
		ModelInstance::onDescendentAdded(instance);
		ControllersUsed.setDirty();
	}

	void RootInstance::onDescendentRemoving(const boost::shared_ptr<Instance>& instance)
	{
		ControllersUsed.setDirty();
		ModelInstance::onDescendentRemoving(instance);
	}

	void RootInstance::setInsertPoint(const G3D::Vector3& topCenter)
	{
		insertPoint = Dragger::toGrid(topCenter);
	}

	// Picks an insert point for studio inserts, clipped to the world extents and snapped to grid.
	G3D::Vector3 RootInstance::computeIdeInsertPoint() const
	{
		insertPoint.y = G3D::max(0.0f, insertPoint.y);
		float tempY = insertPoint.y;
		G3D::Vector3 newInsertPoint = getExtentsWorld().clip(insertPoint);
		insertPoint = newInsertPoint;
		insertPoint.y = tempY;
		insertPoint = Dragger::toGrid(insertPoint);
		return insertPoint;
	}

	// Drags parts by an offset, either dropping them downward or without dropping.
	void RootInstance::moveSafe(MegaDragger& megaDragger, G3D::Vector3 move, MoveType moveType)
	{
		megaDragger.startDragging();
		megaDragger.alignAndCleanParts();
		if (moveType == MOVE_DROP)
			megaDragger.safeMoveYDrop(move);
		else
			megaDragger.safeMoveNoDrop(move);
		megaDragger.finishDragging();
	}

	void RootInstance::moveSafe(
	    std::vector<boost::weak_ptr<PartInstance> >& partArray, G3D::Vector3 move, MoveType moveType)
	{
		MegaDragger megaDragger(NULL, partArray, this);
		moveSafe(megaDragger, move, moveType);
	}

	// Moves parts to the studio insert point, dropping them onto whatever is below.
	void RootInstance::moveToIdeInsertPoint(std::vector<boost::weak_ptr<PartInstance> >& partArray)
	{
		if (partArray.size() > 0)
		{
			Extents extents = DragUtilities::computeExtents(partArray);
			G3D::Vector3 insertPoint = computeIdeInsertPoint();
			G3D::Vector3 moveToInsert = Dragger::toGrid(insertPoint - extents.bottomCenter());
			moveSafe(partArray, moveToInsert, MOVE_DROP);
		}
	}

	// Parents instances under a chosen object and nudges their parts clear of overlaps.
	void RootInstance::insertToTree(
	    const std::vector<boost::shared_ptr<Instance> >& instances, Instance* requestedParent)
	{
		std::vector<boost::weak_ptr<PartInstance> > partArray;
		insertRaw(instances, requestedParent, partArray);
		if (!partArray.empty())
			moveSafe(partArray, G3D::Vector3::zero(), MOVE_NO_DROP);
	}

	// Picks an insert point just in front of the local character, based on camera direction.
	G3D::Vector3 RootInstance::computeCharacterInsertPoint(const Extents& extents) const
	{
		ModelInstance* character = Network::Players::findLocalCharacter(this);
		if (character)
		{
			G3D::Vector3 cameraLook = getGCamera().getCoordinateFrame().lookVector();
			float lookY = cameraLook.y;
			cameraLook.y = 0.0f;
			cameraLook.unitize();

			G3D::Vector3 halfSize = extents.size() * 0.5f;
			float halfY = halfSize.y;
			halfSize.y = 0.0f;

			std::vector<boost::weak_ptr<PartInstance> > partArray;
			PartInstance::findParts(character, partArray);

			Extents modelExtents = DragUtilities::computeExtents(partArray);

			G3D::Vector3 insertPoint = modelExtents.bottomCenter() + cameraLook * 7.0f +
			    G3D::Vector3(halfSize.x * cameraLook.x, halfSize.y * cameraLook.y, cameraLook.z * halfSize.z);
			insertPoint = Dragger::toGrid(insertPoint);

			return insertPoint;
		}
		else
		{
			RBXASSERT(0);
			return computeIdeInsertPoint();
		}
	}

	// Drags a model or part so its location lands on a grid-snapped point.
	void RootInstance::moveToPoint(PVInstance* pv, G3D::Vector3 point)
	{
		if (contains(pv))
		{
			RBXASSERT(pv->getPrimaryPart());

			std::vector<PVInstance*> pvInstances;
			pvInstances.push_back(pv);

			G3D::Vector3 move = Dragger::toGrid(point - pv->getLocation().translation);

			MegaDragger megaDragger(pv->getPrimaryPart(), pvInstances, this);
			moveSafe(megaDragger, move, MOVE_NO_DROP);
		}
	}

	// Moves parts to the insert point in front of the local character.
	void RootInstance::moveToCharacterInsertPoint(std::vector<boost::weak_ptr<PartInstance> >& partArray)
	{
		if (partArray.size() > 0)
		{
			Extents extents = DragUtilities::computeExtents(partArray);

			G3D::Vector3 characterInsertPoint = computeCharacterInsertPoint(extents);
			G3D::Vector3 moveToInsert = Dragger::toGrid(characterInsertPoint - extents.bottomCenter());

			moveSafe(partArray, moveToInsert, MOVE_DROP);
		}
	}

	// Parents instances, collects their parts and joins them.
	void RootInstance::insertRaw(const std::vector<boost::shared_ptr<Instance> >& instances, Instance* requestedParent,
	    std::vector<boost::weak_ptr<PartInstance> >& partArray)
	{
		RBXASSERT(requestedParent && contains(requestedParent));

		std::for_each(instances.begin(), instances.end(), boost::bind(&Instance::setParent, _1, requestedParent));

		for (size_t i = 0; i < instances.size(); ++i)
			PartInstance::findParts(instances[i].get(), partArray);

		DragUtilities::join(partArray);
	}

	// Inserts during play, sending a single hopper tool to the backpack instead of the world.
	void RootInstance::insertCharacterView(const std::vector<boost::shared_ptr<Instance> >& instances,
	    std::vector<boost::weak_ptr<PartInstance> >& partArray)
	{
		RBXASSERT(!instances.empty());

		if (instances.size() == 1)
		{
			Instance* instance = instances[0].get();
			if (dynamic_cast<HopperBin*>(instance))
			{
				Network::Player* localPlayer = Network::Players::findLocalPlayer(this);
				if (localPlayer)
				{
					instance->setParent(localPlayer->getPlayerBackpack());
					return;
				}
			}
		}

		insertRaw(instances, this, partArray);
		moveToCharacterInsertPoint(partArray);
	}

	// Inserts in studio, offering the starter pack for tools, then moves parts and the camera.
	void RootInstance::insertIdeView(const std::vector<boost::shared_ptr<Instance> >& instances,
	    std::vector<boost::weak_ptr<PartInstance> >& partArray, PromptMode promptMode)
	{
		RBXASSERT(!instances.empty());

		if (instances.size() == 1)
		{
			Instance* instance = instances[0].get();
			if (dynamic_cast<HopperBin*>(instance))
			{
				instance->setParent(ServiceProvider::create<StarterPackService>(this));
				return;
			}
			else if (dynamic_cast<Tool*>(instance))
			{
				if (promptMode == ALLOW_PROMPTS &&
				    MessageBoxA(NULL, "Put this tool into the starter pack (otherwise drop into the 3d view)?",
				        "Inserting Tool", MB_YESNO) == IDYES)
				{
					instance->setParent(ServiceProvider::create<StarterPackService>(this));
					return;
				}
			}
		}

		insertRaw(instances, this, partArray);
		if (!partArray.empty())
		{
			moveToIdeInsertPoint(partArray);
			Extents extents = DragUtilities::computeExtents(partArray);
			getCamera()->lookAt(extents.center());
		}
	}

	// Inserts into the 3D view using the character or studio placement rules, then joins parts.
	void RootInstance::insert3dView(const std::vector<boost::shared_ptr<Instance> >& instances, PromptMode promptMode)
	{
		RBXASSERT(!instances.empty());

		std::vector<boost::weak_ptr<PartInstance> > partArray;
		if (Network::Players::findLocalCharacter(this))
			insertCharacterView(instances, partArray);
		else
			insertIdeView(instances, partArray, promptMode);

		if (partArray.size() > 0)
		{
			Extents extents = DragUtilities::computeExtents(partArray);
			getCamera()->zoomExtents(extents, viewPort, Camera::ZOOM_OUT_ONLY);
		}
	}

	// Creates the matching team for a non-neutral spawn location if it is missing.
	void RootInstance::insertSpawnLocation(SpawnLocation* s)
	{
		if (!s->neutral)
		{
			Teams* teams = ServiceProvider::create<Teams>(this);
			if (!teams->teamExists(s->getTeamColor()))
			{
				boost::shared_ptr<Team> team = Creatable<Instance>::create<Team>();
				team->setParent(teams);
				team->setTeamColor(s->getTeamColor());
				team->setName(s->getTeamColor().name() + " Team");
			}
		}
	}

	// RootInstance::insertInstances.

	// Sorts inserted objects by type and routes each to the right parent and placement.
	void RootInstance::insertInstances(const std::vector<boost::shared_ptr<Instance> >& instances,
	    Instance* requestedParent, InsertMode insertMode, PromptMode promptMode)
	{
		if (requestedParent && !contains(requestedParent))
		{
			std::for_each(instances.begin(), instances.end(), boost::bind(&Instance::setParent, _1, requestedParent));
			return;
		}

		std::vector<boost::shared_ptr<Instance> > remaining;
		for (size_t i = 0; i < instances.size(); ++i)
		{
			Instance* instance = instances[i].get();
			if (Sky* sky = dynamic_cast<Sky*>(instance))
			{
				Lighting* lighting = ServiceProvider::create<Lighting>(this);
				lighting->replaceSky(sky);
			}
			else if (dynamic_cast<Team*>(instance))
			{
				instance->setParent(ServiceProvider::create<Teams>(this));
			}
			else if (HopperBin* hopperBin = dynamic_cast<HopperBin*>(instance))
			{
				if (Network::Player* player = Network::Players::findLocalPlayer(this))
					hopperBin->setParent(player->getPlayerBackpack());
				else
					hopperBin->setParent(ServiceProvider::create<StarterPackService>(this));
			}
			else if (SpawnLocation* spawnLocation = dynamic_cast<SpawnLocation*>(instance))
			{
				insertSpawnLocation(spawnLocation);
				remaining.push_back(instances[i]);
			}
			else if (Decal* decal = dynamic_cast<Decal*>(instance))
			{
				if (insertMode == INSERT_TO_3D_VIEW)
				{
					if (Workspace* workspace = ServiceProvider::find<Workspace>(this))
						workspace->startDecalDrag(decal);
					return;
				}
			}
			else
			{
				remaining.push_back(instances[i]);
			}
		}

		if (!remaining.empty())
		{
			if (!requestedParent)
				requestedParent = this;

			switch (insertMode)
			{
				case INSERT_RAW:
				{
					std::vector<boost::weak_ptr<PartInstance> > partArray;
					insertRaw(remaining, requestedParent, partArray);
				}
				break;
				case INSERT_TO_TREE:
					insertToTree(remaining, requestedParent);
					break;
				case INSERT_TO_3D_VIEW:
					insert3dView(remaining, promptMode);
					break;
			}
			recordCameraHistory("Insert", this);
		}
	}

	// Collects which controller types the child models use.
	ControllerTypeArray RootInstance::computeControllersUsed() const
	{
		ControllerTypeArray array;
		for (size_t i = 0; i < numChildren(); ++i)
		{
			const PVInstance* pvChild = dynamic_cast<const PVInstance*>(getChild(i));
			if (pvChild)
			{
				if (pvChild->isControllable())
					array.setController(pvChild->getControllerType(), true);
			}
		}
		return array;
	}

	RootInstance::RootInstance()
	    : ControllersUsed(this, &RootInstance::computeControllersUsed),
	      insertPoint(G3D::Vector3::zero()),
	      viewPort(G3D::Vector2(800.0f, 600.0f)),
	      world(new World())
	{
	}

	inline const G3D::Rect2D& RootInstance::getViewPort()
	{
		return viewPort;
	}

	void CameraVerb::doIt(IDataState* state)
	{
		ServiceProvider::create<Soundscape::SoundService>(static_cast<Instance*>(workspace))->playSound(STEP_SOUND);
		state->setDirty(true);
	}

	CameraVerb::CameraVerb(std::string name, Workspace* ws) : Verb(ws, name), workspace(ws), selection(ws) {}

	void CameraPanLeftCommand::doIt(IDataState* state)
	{
		workspace->getCamera()->panUnits(-1);
		CameraVerb::doIt(state);
	}

	void CameraPanRightCommand::doIt(IDataState* state)
	{
		workspace->getCamera()->panUnits(1);
		CameraVerb::doIt(state);
	}

	// Tilts the camera up one step.
	void CameraTiltUpCommand::doIt(IDataState* state)
	{
		Camera* camera = workspace->getCamera();
		if (camera->tiltUnits(-1))
			CameraVerb::doIt(state);
	}

	bool CameraTiltUpCommand::isEnabled() const
	{
		Camera* camera = workspace->getCamera();
		return camera->canTilt(-1);
	}

	// Tilts the camera down one step.
	void CameraTiltDownCommand::doIt(IDataState* state)
	{
		Camera* camera = workspace->getCamera();
		if (camera->tiltUnits(1))
			CameraVerb::doIt(state);
	}

	bool CameraTiltDownCommand::isEnabled() const
	{
		Camera* camera = workspace->getCamera();
		return camera->canTilt(1);
	}

	// Zooms the camera in.
	void CameraZoomInCommand::doIt(IDataState* state)
	{
		Camera* camera = workspace->getCamera();
		if (camera->zoom(1.0f))
			CameraVerb::doIt(state);
	}

	bool CameraZoomInCommand::isEnabled() const
	{
		Camera* camera = workspace->getCamera();
		return camera->canZoom(1);
	}

	// Zooms the camera out.
	void CameraZoomOutCommand::doIt(IDataState* state)
	{
		Camera* camera = workspace->getCamera();
		if (camera->zoom(-1.0f))
			CameraVerb::doIt(state);
	}

	bool CameraZoomOutCommand::isEnabled() const
	{
		Camera* camera = workspace->getCamera();
		return camera->canZoom(-1);
	}

	void CameraModelViewCommand::doIt(IDataState* state)
	{
		workspace->setImageServerView(workspace->getViewPort());
		CameraVerb::doIt(state);
	}

	// Enabled when something is selected and the camera is in fixed mode.
	bool CameraCenterCommand::isEnabled() const
	{
		bool hasSelection = ServiceClient<FilteredSelection<PVInstance> >(workspace)->size() >= 1;
		if (hasSelection)
		{
			Camera* camera = workspace->getCamera();
			if (camera && camera->getCameraType() == Camera::FIXED_CAMERA)
				return true;
		}
		return false;
	}

	template <>
	boost::shared_ptr<Workspace> shared_from<Workspace>(Workspace*);

	EditSelectionVerb::EditSelectionVerb(VerbContainer* container, std::string name, DataModel* dm)
	    : Verb(container, name),
	      workspace(shared_from(dm ? dm->create<Workspace>() : NULL)),
	      selection(dm),
	      dataModel(dm)
	{
	}

	DeleteBase::DeleteBase(VerbContainer* container, DataModel* dm, std::string name)
	    : EditSelectionVerb(container, name, dm), rewardHopper(false)
	{
	}

	// Toggles both statistics overlays.
	void StatsCommand::doIt(IDataState*)
	{
		GuiRoot* root = dataModel->getGuiRoot();
		TopMenuBar* first = dynamic_cast<TopMenuBar*>(root->findFirstChildByName("StatsHud1"));
		if (first)
			first->setVisible(!first->isVisible());
		TopMenuBar* second = dynamic_cast<TopMenuBar*>(root->findFirstChildByName("StatsHud2"));
		if (second)
			second->setVisible(!second->isVisible());
	}

	bool StatsCommand::isEnabled() const
	{
		GuiRoot* root = dataModel->getGuiRoot();
		return dynamic_cast<TopMenuBar*>(root->findFirstChildByName("StatsHud1")) != 0;
	}

	// Checked while the statistics overlay is visible.
	bool StatsCommand::isChecked() const
	{
		GuiRoot* root = dataModel->getGuiRoot();
		const TopMenuBar* menu = dynamic_cast<TopMenuBar*>(root->findFirstChildByName("StatsHud1"));
		return menu && menu->isVisible();
	}
}

RBX::RunStateVerb::~RunStateVerb() {}

RBX::EditSelectionVerb::~EditSelectionVerb() {}

namespace RBX
{
	RotateAxisCommand::RotateAxisCommand(std::string name, DataModel* model) : EditSelectionVerb(name, model) {}

	ControllerCommand::ControllerCommand(std::string name, DataModel* model) : EditSelectionVerb(name, model) {}

	RotateSelectionVerb::RotateSelectionVerb(DataModel* model) : RotateAxisCommand("SelectionRotate", model) {}

	TiltSelectionVerb::TiltSelectionVerb(DataModel* model) : RotateAxisCommand("SelectionTilt", model) {}

	PrimaryControllerCommand::PrimaryControllerCommand(DataModel* model) : ControllerCommand("Controller1", model) {}

	SecondaryControllerCommand::SecondaryControllerCommand(DataModel* model) : ControllerCommand("Controller2", model)
	{
	}

	G3D::Matrix3 RotateSelectionVerb::getRotationAxis()
	{
		return Math::matrixRotateY();
	}

	FirstPersonCommand::FirstPersonCommand(DataModel* model) : Verb(model, "FirstPersonIndicator"), dataModel(model) {}

	StatsCommand::StatsCommand(DataModel* model) : Verb(model, "Stats"), dataModel(model) {}

	EngineStatsCommand::EngineStatsCommand(DataModel* model) : Verb(model, "EngineStats"), dataModel(model) {}

	JoinCommand::JoinCommand(DataModel* model) : Verb(model, "JoinCommand"), dataModel(model) {}

	ClearStarterpack::ClearStarterpack(DataModel* dm) : Verb(dm, std::string("ClearStarterpack")), dataModel(dm) {}

	ClearBackpack::ClearBackpack(DataModel* dm)
	    : Verb(dm ? static_cast<VerbContainer*>(dm) : 0, std::string("ClearBackpack")),
	      dataModel(dm)
	{
	}

	ForceAssertionCommand::ForceAssertionCommand(DataModel* model) : Verb(model, "ForceAssertion") {}

	DeleteBase::DeleteBase(DataModel* model, std::string name, bool reward)
	    : EditSelectionVerb(name, model), rewardHopper(reward)
	{
	}

	inline MoveUpSelectionVerb::MoveUpSelectionVerb(DataModel* dm, const std::string& name, float height)
	    : EditSelectionVerb(name, dm), moveUpHeight(height)
	{
	}

	MoveUpPlateVerb::MoveUpPlateVerb(DataModel* dm) : MoveUpSelectionVerb(dm, "SelectionUpPlate", 0.4f) {}

	MoveUpBrickVerb::MoveUpBrickVerb(DataModel* dm) : MoveUpSelectionVerb(dm, "SelectionUpBrick", 1.2f) {}

	static bool controllable(PVInstance* item)
	{
		return item->isControllable();
	}

	// Enabled when the selection holds something controllable.
	bool ControllerCommand::isEnabled() const
	{
		if (!(selection->size() > 0))
			return false;
		FilteredSelection<PVInstance>* items =
		    ServiceProvider::create<FilteredSelection<PVInstance> >(static_cast<const ServiceProvider*>(dataModel));
		return items->findFirst(controllable) != NULL;
	}
}

// Appends the object's XML node to the tree.
void __cdecl collectSelection(XmlElement* root, boost::shared_ptr<RBX::Instance> instance)
{
	if (XmlElement* node = instance->write())
		root->addChild(node);
}

namespace RBX
{
// Throws when a network client that is not the server tries an edit command.
	boost::shared_ptr<ModelInstance> Workspace::group(std::vector<boost::shared_ptr<Instance> >::const_iterator first,
	    std::vector<boost::shared_ptr<Instance> >::const_iterator last)
	{
		boost::shared_ptr<ModelInstance> result = Creatable<Instance>::create<ModelInstance>();
		result->setParent(this);
		for (; first != last; ++first)
			(*first)->setParent(result.get());
		return result;
	}

	boost::shared_ptr<Instance> Selection::back() const
	{
		return selection->size() > 0 ? selection->back() : boost::shared_ptr<Instance>();
	}

	static void checkRunPermissions(Instance* instance)
	{
		if (Network::Players::clientIsPresent(instance, true) && !Network::Players::serverIsPresent(instance, true))
		{
			std::string message("Insufficinet permissions");
			throw std::runtime_error(message);
		}
	}

	// Copies the selection by serializing it and inserting the copy.
	void DuplicateSelectionVerb::doIt(IDataState* state)
	{
		checkRunPermissions(dataModel);
		std::auto_ptr<XmlElement> root(SerializerV2::newRootElement());
		ServiceProvider::create<Selection>(static_cast<const ServiceProvider*>(dataModel));
		std::for_each(
		    selection->selection->begin(), selection->selection->end(), boost::bind(collectSelection, root.get(), _1));
		SerializerV2::isolateHandles(root.get());
		std::vector<boost::shared_ptr<Instance> > instances;
		workspace->insertItems(root.get(), instances, INSERT_TO_3D_VIEW, ALLOW_PROMPTS);
		selection->setSelection(instances.begin(), instances.end());
		ServiceProvider::create<Soundscape::SoundService>(static_cast<const ServiceProvider*>(dataModel))
		    ->playSound(PING_SOUND);
		recordCameraHistory(getName().c_str(), dataModel);
		state->setDirty(true);
	}

	template <>
	boost::shared_ptr<Workspace> shared_from<Workspace>(Workspace*);

	EditSelectionVerb::EditSelectionVerb(std::string name, DataModel* model)
	    : Verb(model, name), workspace(shared_from(model->getWorkspace())), selection(model), dataModel(model)
	{
	}

	// Enabled when exactly two selected items can be joined by a motor.
	bool JoinCommand::isEnabled() const
	{
		Selection* selection = ServiceProvider::create<Selection>(static_cast<const ServiceProvider*>(dataModel));
		if (selection->size() == 2)
		{
			boost::shared_ptr<Instance> first = selection->front();
			boost::shared_ptr<Instance> last = selection->back();
			if (MotorFeature::canJoin(first.get(), last.get()))
				return true;
		}
		return false;
	}

	// Joins the two selected items with a motor feature.
	void JoinCommand::doIt(IDataState*)
	{
		checkRunPermissions(dataModel);
		Selection* selection = ServiceProvider::create<Selection>(static_cast<const ServiceProvider*>(dataModel));
		if (selection->size() == 2)
		{
			boost::shared_ptr<Instance> first = selection->front();
			boost::shared_ptr<Instance> last = selection->back();
			MotorFeature::join(first.get(), last.get());
		}
	}

	void SelectAllCommand::doIt(IDataState*)
	{
		checkRunPermissions(dataModel);
		dataModel->getWorkspace()->selectAll();
	}

	// Unlocks everything in the workspace.
	void AllCanSelectCommand::doIt(IDataState* state)
	{
		checkRunPermissions(dataModel);
		Workspace* workspace = dataModel->getWorkspace();
		PartInstance::setLocked(workspace, false);
		recordCameraHistory(getName().c_str(), workspace);
		state->setDirty(true);
	}

	bool RunCommand::isEnabled() const
	{
		RunState state = runService->getRunState();
		return !Network::Players::clientIsPresent(dataModel, true) && state != RS_RUNNING;
	}

	bool ResetCommand::isEnabled() const
	{
		RunState state = runService->getRunState();
		return (state == RS_RUNNING || state == RS_PAUSED) && !Network::Players::findLocalPlayer(dataModel);
	}

	bool StopCommand::isEnabled() const
	{
		return runService->getRunState() == RS_RUNNING;
	}

	bool FirstPersonCommand::isEnabled() const
	{
		return dataModel->getWorkspace()->getCamera()->isFirstPersonCamera();
	}

	// Starts the simulation.
	void RunCommand::doIt(IDataState*)
	{
		checkRunPermissions(dataModel);
		RunService* service = runService.operator->();
		service->setRunState(RS_RUNNING);
	}

	// Pauses the simulation.
	void StopCommand::doIt(IDataState*)
	{
		checkRunPermissions(dataModel);
		RunService* service = runService.operator->();
		service->setRunState(RS_PAUSED);
	}

	// Resets the simulation to its normal state.
	void ResetCommand::doIt(IDataState*)
	{
		checkRunPermissions(dataModel);
		RunService* service = runService.operator->();
		service->setRunState(RS_NORMAL);
	}

	RunStateVerb::RunStateVerb(std::string name, DataModel* model)
	    : Verb(model, name), dataModel(model), runService(model)
	{
	}

	BoolPropertyVerb::BoolPropertyVerb(const std::string& name, DataModel* model, const char* property)
	    : EditSelectionVerb(name, model), propertyName(Name::declare(property, -1))
	{
	}

	AnchorVerb::AnchorVerb(DataModel* model) : BoolPropertyVerb("AnchorVerb", model, "Anchored") {}

	TranslucentVerb::TranslucentVerb(DataModel* model) : BoolPropertyVerb("TranslucentVerb", model, "Transparent") {}

	CanCollideVerb::CanCollideVerb(DataModel* model) : BoolPropertyVerb("CanCollideVerb", model, "CanCollide") {}

	GroupSelectionVerb::GroupSelectionVerb(DataModel* model) : EditSelectionVerb("Group", model) {}

	WeldSelectionVerb::WeldSelectionVerb(DataModel* model) : EditSelectionVerb("WeldSelection", model) {}

	SnapSelectionVerb::SnapSelectionVerb(DataModel* model) : EditSelectionVerb("SnapSelection", model) {}

	UngroupSelectionVerb::UngroupSelectionVerb(DataModel* model) : EditSelectionVerb("UnGroup", model) {}

	DuplicateSelectionVerb::DuplicateSelectionVerb(DataModel* model) : EditSelectionVerb("Duplicate", model) {}

	AttachCameraCommand::AttachCameraCommand(DataModel* model) : EditSelectionVerb("AttachCamera", model) {}

	TrackCameraCommand::TrackCameraCommand(DataModel* model) : EditSelectionVerb("TrackCamera", model) {}

	FollowCameraCommand::FollowCameraCommand(DataModel* model) : EditSelectionVerb("FollowCamera", model) {}

	WatchCameraCommand::WatchCameraCommand(DataModel* model) : EditSelectionVerb("WatchCamera", model) {}

	MoveDownSelectionVerb::MoveDownSelectionVerb(DataModel* model) : EditSelectionVerb("SelectionDown", model) {}

	// Attaches the camera to the selected object.
	void AttachCameraCommand::doIt(IDataState* state)
	{
		PVInstance* subject =
		    ServiceProvider::create<FilteredSelection<PVInstance> >(static_cast<const ServiceProvider*>(dataModel))
		        ->front();
		workspace->getCamera()->setCameraType(Camera::ATTACH_CAMERA);
		workspace->getCamera()->setCameraSubject(subject);
		recordCameraHistory(getName().c_str(), workspace.get());
		state->setDirty(true);
	}

	// Makes the camera watch the selected object.
	void WatchCameraCommand::doIt(IDataState* state)
	{
		PVInstance* subject =
		    ServiceProvider::create<FilteredSelection<PVInstance> >(static_cast<const ServiceProvider*>(dataModel))
		        ->front();
		workspace->getCamera()->setCameraType(Camera::WATCH_CAMERA);
		workspace->getCamera()->setCameraSubject(subject);
		recordCameraHistory(getName().c_str(), workspace.get());
		state->setDirty(true);
	}

	// Makes the camera track the selected object.
	void TrackCameraCommand::doIt(IDataState* state)
	{
		PVInstance* subject = dynamic_cast<PVInstance*>(
		    ServiceProvider::create<Selection>(static_cast<const ServiceProvider*>(dataModel))->front().get());
		if (subject)
		{
			workspace->getCamera()->setCameraSubject(subject);
			workspace->getCamera()->setCameraType(Camera::TRACK_CAMERA);
		}
		recordCameraHistory(getName().c_str(), workspace.get());
		state->setDirty(true);
	}

	// Makes the camera follow the selected object.
	void FollowCameraCommand::doIt(IDataState* state)
	{
		PVInstance* subject =
		    ServiceProvider::create<FilteredSelection<PVInstance> >(static_cast<const ServiceProvider*>(dataModel))
		        ->front();
		workspace->getCamera()->setCameraType(Camera::FOLLOW_CAMERA);
		workspace->getCamera()->setCameraSubject(subject);
		recordCameraHistory(getName().c_str(), workspace.get());
		state->setDirty(true);
	}

	// Enabled when anything is selected.
	bool WeldSelectionVerb::isEnabled() const
	{
		if (!(selection->size() > 0))
			return false;
		Selection* selected = ServiceProvider::create<Selection>(static_cast<const ServiceProvider*>(dataModel));
		return selected->size() > 0;
	}

	// Enabled when anything is selected.
	bool SnapSelectionVerb::isEnabled() const
	{
		if (!(selection->size() > 0))
			return false;
		Selection* selected = ServiceProvider::create<Selection>(static_cast<const ServiceProvider*>(dataModel));
		return selected->size() > 0;
	}

	bool DuplicateSelectionVerb::isEnabled() const
	{
		Selection* selected = ServiceProvider::create<Selection>(static_cast<const ServiceProvider*>(dataModel));
		return selected->size() > 0;
	}

	// Enabled when two or more items are selected.
	bool GroupSelectionVerb::isEnabled() const
	{
		if (!(selection->size() > 0))
			return false;
		bool ok;
		ServiceClient<Selection> temporary(dataModel);
		ok = temporary->size() > 1;
		return ok;
	}

	static bool hasChildren(ModelInstance* model)
	{
		return model->numChildren() > 0;
	}

	// Enabled when the selection includes a model with children.
	bool UngroupSelectionVerb::isEnabled() const
	{
		if (!(selection->size() > 0))
			return false;
		FilteredSelection<ModelInstance>* selected =
		    ServiceProvider::create<FilteredSelection<ModelInstance> >(static_cast<const ServiceProvider*>(dataModel));
		return selected->findFirst(hasChildren) != 0;
	}

	// Enabled when exactly one object is selected.
	bool AttachCameraCommand::isEnabled() const
	{
		if (!(selection->size() > 0))
			return false;
		bool ok;
		{
			ServiceClient<FilteredSelection<PVInstance> > temporary(dataModel);
			ok = temporary->size() == 1;
		}
		if (ok)
			return true;
		return false;
	}

	// Enabled when exactly one item is selected.
	bool TrackCameraCommand::isEnabled() const
	{
		if (!(selection->size() > 0))
			return false;
		Selection* selected = ServiceProvider::create<Selection>(static_cast<const ServiceProvider*>(dataModel));
		return selected->size() == 1;
	}

	// Enabled when exactly one object is selected.
	bool FollowCameraCommand::isEnabled() const
	{
		if (!(selection->size() > 0))
			return false;
		FilteredSelection<PVInstance>* selected =
		    ServiceProvider::create<FilteredSelection<PVInstance> >(static_cast<const ServiceProvider*>(dataModel));
		bool result = selected->size() == 1;
		return result;
	}

	// Enabled when exactly one object is selected.
	bool WatchCameraCommand::isEnabled() const
	{
		if (!(selection->size() > 0))
			return false;
		FilteredSelection<PVInstance>* selected =
		    ServiceProvider::create<FilteredSelection<PVInstance> >(static_cast<const ServiceProvider*>(dataModel));
		bool result = selected->size() == 1;
		return result;
	}

	bool AttachCameraCommand::isChecked() const
	{
		Camera* camera = workspace->getCamera();
		return camera->getCameraType() == Camera::ATTACH_CAMERA;
	}

	bool TrackCameraCommand::isChecked() const
	{
		Camera* camera = workspace->getCamera();
		return camera->getCameraType() == Camera::TRACK_CAMERA;
	}

	bool FollowCameraCommand::isChecked() const
	{
		Camera* camera = workspace->getCamera();
		return camera->getCameraType() == Camera::FOLLOW_CAMERA;
	}

	bool WatchCameraCommand::isChecked() const
	{
		Camera* camera = workspace->getCamera();
		return camera->getCameraType() == Camera::WATCH_CAMERA;
	}

	// Removes the selected instances from the tree and records an undo point.
	void DeleteBase::doIt(IDataState* state)
	{
		checkRunPermissions(dataModel);
		Selection* current = ServiceProvider::create<Selection>(static_cast<const ServiceProvider*>(dataModel));
		if (current->size() > 0)
		{
			typedef std::vector<boost::shared_ptr<Instance> > Instances;
			boost::shared_ptr<const Instances> list = current->selection.read();
			if (list)
				for (Instances::const_iterator i = list->begin(); i != list->end(); ++i)
				{
					boost::shared_ptr<Instance> child = *i;
					if (!dynamic_cast<Workspace*>(child.get()) && !dynamic_cast<Network::Players*>(child.get()))
						child->setParent(NULL);
				}
			Soundscape::SoundService* sound =
			    ServiceProvider::create<Soundscape::SoundService>(static_cast<const ServiceProvider*>(dataModel));
			sound->playSound(PAGE_SOUND);
			recordCameraHistory(getName().c_str(), workspace.get());
			state->setDirty(true);
		}
	}

	void __cdecl cannotSelect(boost::shared_ptr<Instance> instance)
	{
		PartInstance::setLocked(instance.get(), true);
	}

	// Locks the selected objects and clears the selection.
	void CanNotSelectCommand::doIt(IDataState* state)
	{
		checkRunPermissions(dataModel);
		FilteredSelection<PVInstance>* current =
		    ServiceProvider::create<FilteredSelection<PVInstance> >(static_cast<const ServiceProvider*>(dataModel));
		std::for_each(selection->selection->begin(), selection->selection->end(), cannotSelect);
		current->rootSelection->clearSelection();
		recordCameraHistory(getName().c_str(), workspace.get());
		state->setDirty(true);
	}

	G3D::Matrix3 TiltSelectionVerb::getRotationAxis()
	{
		return Math::matrixTiltQuadrant(Math::toYAxisQuadrant(workspace->getGCamera().getCoordinateFrame()));
	}
}

bool RBX::Verb::isEnabled() const
{
	return true;
}

bool RBX::Verb::isChecked() const
{
	return false;
}

bool RBX::EditSelectionVerb::isEnabled() const
{
	return selection->size() > 0;
}

namespace RBX
{
	// Reports whether an instance has the named boolean property set to true.
	bool __cdecl testBooleanProperty(const Name* name, boost::shared_ptr<Instance> item)
	{
		Reflection::PropertyIterator iter = item->findProperty(*name);
		if (iter != item->properties_end() &&
		    dynamic_cast<const Reflection::TypedPropertyDescriptor<bool>*>(&iter.getDescriptor()))
			if ((*iter).getValue<bool>())
				return true;
		return false;
	}

	struct SetBooleanProperty
	{
		const Name* name;
		bool value;

		SetBooleanProperty(const Name* n, bool v) : name(n), value(v) {}

		void operator()(boost::shared_ptr<Instance>) const;
	};

	// Sets the named boolean property on an instance if it differs.
	void SetBooleanProperty::operator()(boost::shared_ptr<Instance> item) const
	{
		Reflection::PropertyIterator iter = item->findProperty(*name);
		if (iter != item->properties_end() &&
		    dynamic_cast<const Reflection::TypedPropertyDescriptor<bool>*>(&iter.getDescriptor()))
			if ((*iter).getValue<bool>() != value)
				(*iter).setValue<bool>(value);
	}

	// Toggles a boolean property across the whole selection.
	void BoolPropertyVerb::doIt(IDataState* state)
	{
		checkRunPermissions(dataModel);
		bool value = !isChecked();
		std::for_each(
		    selection->selection->begin(), selection->selection->end(), SetBooleanProperty(&propertyName, value));
		recordCameraHistory(propertyName.c_str(), dataModel);
		state->setDirty(true);
	}

	bool BoolPropertyVerb::isChecked() const
	{
		return std::find_if(selection->selection->begin(), selection->selection->end(),
		           boost::bind(testBooleanProperty, &propertyName, _1)) != selection->selection->end();
	}

	// Points the camera at the centre of the selection.
	void CameraCenterCommand::doIt(IDataState* state)
	{
		ServiceClient<FilteredSelection<PVInstance> > selection(workspace);
		G3D::Vector3 center;
		if (selection->size() >= 1)
		{
			const std::vector<PVInstance*>& items = selection->items();
			Extents extents = items[0]->getExtentsWorld();
			for (size_t i = 1; i < items.size(); ++i)
				extents.unionWith(items[i]->getExtentsWorld());
			center = extents.center();
		}
		else
			center = G3D::Vector3::zero();
		workspace->getCamera()->setCameraType(Camera::FIXED_CAMERA);
		workspace->getCamera()->setCameraFocus(G3D::CoordinateFrame(center));
		ServiceProvider::create<Soundscape::SoundService>(static_cast<Instance*>(workspace))->playSound(STEP_SOUND);
		state->setDirty(true);
		state->setDirty(true);
	}

	bool FixedCameraCommand::isChecked() const
	{
		Camera* camera = workspace->getCamera();
		return camera->getCameraType() == Camera::FIXED_CAMERA;
	}

	void FixedCameraCommand::doIt(IDataState* state)
	{
		workspace->getCamera()->setCameraType(Camera::FIXED_CAMERA);
		recordCameraHistory(getName().c_str(), workspace);
		state->setDirty(true);
	}

	bool CameraPanLeftCommand::isEnabled() const
	{
		return true;
	}

	bool CameraPanRightCommand::isEnabled() const
	{
		return true;
	}

	bool CameraZoomExtentsCommand::isEnabled() const
	{
		return true;
	}

	// Frames the camera to fit the selection, or the whole world.
	void CameraZoomExtentsCommand::doIt(IDataState* state)
	{
		ServiceClient<FilteredSelection<PVInstance> > selection(workspace);
		Extents extents;
		if (selection->size() >= 1)
		{
			const std::vector<PVInstance*>& items = selection->items();
			extents = items[0]->getExtentsWorld();
			for (size_t i = 1; i < items.size(); ++i)
				extents.unionWith(items[i]->getExtentsWorld());
			workspace->getCamera()->setCameraType(Camera::FIXED_CAMERA);
			workspace->getCamera()->zoomExtents(extents, workspace->getViewPort(), Camera::ZOOM_IN_OR_OUT);
			ServiceProvider::create<Soundscape::SoundService>(static_cast<Instance*>(workspace))->playSound(STEP_SOUND);
			state->setDirty(true);
			recordCameraHistory(getName().c_str(), workspace);
			state->setDirty(true);
			return;
		}
		G3D::Vector3::zero();
		workspace->getCamera()->zoomExtents(workspace->getViewPort());
		ServiceProvider::create<Soundscape::SoundService>(static_cast<Instance*>(workspace))->playSound(STEP_SOUND);
		state->setDirty(true);
	}

	// Returns the first selected item matching a test.
	template <class T>
	T* FilteredSelection<T>::findFirst(bool (*predicate)(T*))
	{
		typename std::vector<T*>::iterator found =
		    std::find_if(filteredSelection.begin(), filteredSelection.end(), predicate);
		if (found != filteredSelection.end())
			return *found;
		return NULL;
	}

	void EngineStatsCommand::doIt(IDataState*)
	{
		dataModel->getWorkspace()->getWorld()->getContactManager().doStats();
	}

	struct UngroupOperation
	{
		std::vector<Instance*>* children;
		bool* changed;

		UngroupOperation(std::vector<Instance*>& c, bool& b) : children(&c), changed(&b) {}

		void operator()(const boost::shared_ptr<Instance>&) const;
	};

	// Moves a model's children out to its parent and removes the empty model.
	void UngroupOperation::operator()(const boost::shared_ptr<Instance>& item) const
	{
		if (item->numChildren() > 0)
		{
			for (unsigned int i = 0; i < item->numChildren(); ++i)
			{
				Instance* child = item->getChild(i);
				children->push_back(child);
			}
			item->promoteChildren();
			item->setParent(NULL);
			*changed = true;
		}
	}

	// Turns glue surfaces into welds on a part and its descendants.
	void weldInstance(boost::shared_ptr<Instance> value)
	{
		PartInstance* part = dynamic_cast<PartInstance*>(value.get());
		if (part)
		{
			Surfaces& surfaces = part->getSurfaces();
			for (int i = 0; i < 6; ++i)
				if (surfaces[static_cast<NormalId>(i)].getSurfaceType() == GLUE)
					surfaces[static_cast<NormalId>(i)].setSurfaceType(WELD);
		}
		if (value->children)
			std::for_each(value->children->begin(), value->children->end(), boost::bind(weldInstance, _1));
	}

	// Turns weld surfaces back into studs on a part and its descendants.
	void snapInstance(boost::shared_ptr<Instance> value)
	{
		PartInstance* part = dynamic_cast<PartInstance*>(value.get());
		if (part)
		{
			Surfaces& surfaces = part->getSurfaces();
			for (int i = 0; i < 6; ++i)
				if (surfaces[static_cast<NormalId>(i)].getSurfaceType() == WELD)
					surfaces[static_cast<NormalId>(i)].setSurfaceType(STUDS);
		}
		if (value->children)
			std::for_each(value->children->begin(), value->children->end(), boost::bind(snapInstance, _1));
	}

	// Groups the selection into a model and selects it.
	void GroupSelectionVerb::doIt(IDataState* state)
	{
		checkRunPermissions(dataModel);
		Selection* current = ServiceProvider::create<Selection>(static_cast<const ServiceProvider*>(dataModel));
		Instance* group = workspace->group(current->selection->begin(), current->selection->end()).get();
		current->setSelection(group);
		Soundscape::SoundService* sound =
		    ServiceProvider::create<Soundscape::SoundService>(static_cast<const ServiceProvider*>(dataModel));
		sound->playSound(PING_SOUND);
		recordCameraHistory(getName().c_str(), workspace.get());
		state->setDirty(true);
	}

	void weldInstance(boost::shared_ptr<Instance>);
	void snapInstance(boost::shared_ptr<Instance>);

	// Welds the glued faces of the selection.
	void WeldSelectionVerb::doIt(IDataState* state)
	{
		checkRunPermissions(dataModel);
		ServiceProvider::create<Selection>(static_cast<const ServiceProvider*>(dataModel));
		std::for_each(selection->selection->begin(), selection->selection->end(), boost::bind(weldInstance, _1));
		Soundscape::SoundService* sound =
		    ServiceProvider::create<Soundscape::SoundService>(static_cast<const ServiceProvider*>(dataModel));
		sound->playSound(PING_SOUND);
		recordCameraHistory(getName().c_str(), workspace.get());
		state->setDirty(true);
	}

	void weldInstance(boost::shared_ptr<Instance>);
	void snapInstance(boost::shared_ptr<Instance>);

	// Removes welds from the selection, restoring studs.
	void SnapSelectionVerb::doIt(IDataState* state)
	{
		checkRunPermissions(dataModel);
		ServiceProvider::create<Selection>(static_cast<const ServiceProvider*>(dataModel));
		std::for_each(selection->selection->begin(), selection->selection->end(), boost::bind(snapInstance, _1));
		Soundscape::SoundService* sound =
		    ServiceProvider::create<Soundscape::SoundService>(static_cast<const ServiceProvider*>(dataModel));
		sound->playSound(PING_SOUND);
		recordCameraHistory(getName().c_str(), workspace.get());
		state->setDirty(true);
	}

	// Raises the selection by one step.
	void MoveUpSelectionVerb::doIt(IDataState* state)
	{
		checkRunPermissions(dataModel);
		FilteredSelection<PVInstance>* selected =
		    ServiceProvider::create<FilteredSelection<PVInstance> >(static_cast<const ServiceProvider*>(dataModel));
		if (selected->size() > 0)
		{
			MegaDragger dragger(NULL, selected->items(), workspace.get());
			dragger.startDragging();
			dragger.safeMoveNoDrop(G3D::Vector3(0.0f, moveUpHeight, 0.0f));
			dragger.finishDragging();
			ServiceProvider::create<Soundscape::SoundService>(static_cast<const ServiceProvider*>(dataModel))
			    ->playSound(CLICK_SOUND);
			workspace->raiseDrawChanged();
			recordCameraHistory(getName().c_str(), workspace.get());
			state->setDirty(true);
		}
	}

	// Lowers the selection by one step, stopping on obstacles.
	void MoveDownSelectionVerb::doIt(IDataState* state)
	{
		checkRunPermissions(dataModel);
		FilteredSelection<PVInstance>* selected =
		    ServiceProvider::create<FilteredSelection<PVInstance> >(static_cast<const ServiceProvider*>(dataModel));
		if (selected->size() > 0)
		{
			MegaDragger dragger(NULL, selected->items(), workspace.get());
			dragger.startDragging();
			G3D::Vector3 moved = dragger.safeMoveNoDrop(G3D::Vector3(0.0f, -1.2f, 0.0f));
			dragger.finishDragging();
			ServiceProvider::create<Soundscape::SoundService>(static_cast<const ServiceProvider*>(dataModel))
			    ->playSound(moved.y != 0 ? CLICK_SOUND : BOING_SOUND);
			workspace->raiseDrawChanged();
			recordCameraHistory(getName().c_str(), workspace.get());
			state->setDirty(true);
		}
	}

	// Rotates the items together about an axis.
	void RotateAxisCommand::rotateAboutAxis(const G3D::Matrix3& axis, const std::vector<PVInstance*>& items)
	{
		if (!items.empty())
		{
			MegaDragger dragger(NULL, items, workspace.get());
			dragger.startDragging();
			dragger.safeRotate(axis);
			dragger.finishDragging();
			workspace->raiseDrawChanged();
		}
	}

	// Rotates the selection about this command's axis with a click sound.
	void RotateAxisCommand::doIt(IDataState* state)
	{
		checkRunPermissions(dataModel);
		FilteredSelection<PVInstance>* selected =
		    ServiceProvider::create<FilteredSelection<PVInstance> >(static_cast<const ServiceProvider*>(dataModel));
		rotateAboutAxis(getRotationAxis(), selected->items());
		ServiceProvider::create<Soundscape::SoundService>(static_cast<const ServiceProvider*>(dataModel))
		    ->playSound(CLICK_SOUND);
		workspace->raiseDrawChanged();
		recordCameraHistory(getName().c_str(), dataModel);
		state->setDirty(true);
	}

	// Ungroups the selected models and selects what was inside.
	void UngroupSelectionVerb::doIt(IDataState* state)
	{
		checkRunPermissions(dataModel);
		FilteredSelection<ModelInstance>* models =
		    ServiceProvider::create<FilteredSelection<ModelInstance> >(static_cast<const ServiceProvider*>(dataModel));
		std::vector<boost::shared_ptr<Instance> > stable;
		for (std::vector<ModelInstance*>::const_iterator iter = models->items().begin(); iter != models->items().end();
		    ++iter)
		{
			Instance* current = *iter;
			stable.push_back(current->shared_from_this());
		}
		std::vector<Instance*> children;
		bool changed = false;
		std::for_each(stable.begin(), stable.end(), UngroupOperation(children, changed));
		if (changed)
		{
			models->rootSelection->setSelection(children.begin(), children.end());
			ServiceProvider::create<Soundscape::SoundService>(static_cast<const ServiceProvider*>(dataModel))
			    ->playSound(PING_SOUND);
		}
		recordCameraHistory(getName().c_str(), workspace.get());
		state->setDirty(true);
	}

	struct DifferentController
	{
		Controller::ControllerType value;

		explicit DifferentController(Controller::ControllerType value) : value(value) {}

		bool operator()(PVInstance* item) const
		{
			return item->getControllerType() != value;
		}
	};

	static void setController(Controller::ControllerType value, PVInstance* item)
	{
		item->setControllerType(value);
	}

	struct ApplyController
	{
		void (*fn)(Controller::ControllerType, PVInstance*);
		Controller::ControllerType value;

		explicit ApplyController(Controller::ControllerType value) : fn(setController), value(value) {}

		void operator()(PVInstance* item) const
		{
			fn(value, item);
		}
	};

	// Returns the first selected item whose controller differs from the given one.
	template <class T>
	T* FilteredSelection<T>::findDifferent(Controller::ControllerType value)
	{
		typename std::vector<T*>::iterator found =
		    std::find_if(filteredSelection.begin(), filteredSelection.end(), DifferentController(value));
		return found != filteredSelection.end() ? *found : NULL;
	}

	// Assigns a controller type to the selection, or clears it if all already have it.
	void ControllerCommand::applyController(int type)
	{
		FilteredSelection<PVInstance>* selected =
		    ServiceProvider::create<FilteredSelection<PVInstance> >(static_cast<const ServiceProvider*>(dataModel));
		Controller::ControllerType desired = static_cast<Controller::ControllerType>(type);
		Controller::ControllerType value = selected->findDifferent(desired) ? desired : Controller::NO_CONTROLLER;
		std::for_each(selected->items().begin(), selected->items().end(), ApplyController(value));
	}

	// Toggles the primary controller on the selection.
	void PrimaryControllerCommand::doIt(IDataState* state)
	{
		applyController(1);
		recordCameraHistory(getName().c_str(), workspace.get());
		state->setDirty(true);
	}

	// Toggles the secondary controller on the selection.
	void SecondaryControllerCommand::doIt(IDataState* state)
	{
		applyController(2);
		recordCameraHistory(getName().c_str(), workspace.get());
		state->setDirty(true);
	}

	// Enabled when the local player's backpack has items.
	bool ClearBackpack::isEnabled() const
	{
		Network::Player* player = Network::Players::findLocalPlayer(dataModel);
		if (player)
		{
			Backpack* backpack = player->getPlayerBackpack();
			if (backpack)
				return backpack->numChildren() > 0;
		}
		return false;
	}

	// Empties the local player's backpack.
	void ClearBackpack::doIt(IDataState*)
	{
		checkRunPermissions(dataModel);
		if (Network::Player* player = Network::Players::findLocalPlayer(dataModel))
			player->getPlayerBackpack()->removeAllChildren();
	}

	// Enabled when the starter pack has items.
	bool ClearStarterpack::isEnabled() const
	{
		if (dataModel)
		{
			StarterPackService* starter =
			    ServiceProvider::find<StarterPackService>(static_cast<const ServiceProvider*>(dataModel));
			if (starter)
				return starter->numChildren() > 0;
		}
		return false;
	}

	// Empties the starter pack.
	void ClearStarterpack::doIt(IDataState*)
	{
		checkRunPermissions(dataModel);
		StarterPackService* starter =
		    ServiceProvider::find<StarterPackService>(static_cast<const ServiceProvider*>(dataModel));
		if (starter)
			starter->removeAllChildren();
	}

	char sFillTool[] = "Fill";
	char sDropperTool[] = "Dropper";
	char sModelSetPrimaryPartTool[] = "ModelSetPrimaryPart";

	const std::string FillTool::getCursorName() const
	{
		return "FillCursor";
	}

	MouseCommand* FillTool::isSticky() const
	{
		return new FillTool(workspace);
	}

	const std::string DropperTool::getCursorName() const
	{
		return "DropperCursor";
	}

	// Paints the clicked part, plays a sound and records an undo step.
	MouseCommand* FillTool::onMouseDown(const UIEvent& input)
	{
		if (PartInstance* part = getPart(input, NULL))
		{
			part->setColor(color.get());
			ServiceProvider::create<Soundscape::SoundService>(workspace)->playSound(SPLAT_SOUND);
			recordCameraHistory(getName().c_str(), workspace);
			workspace->getDataState().setDirty(true);
		}
		return NULL;
	}

	// Picks the clicked part's colour as the fill colour.
	MouseCommand* DropperTool::onMouseDown(const UIEvent& input)
	{
		if (PartInstance* part = getPart(input, NULL))
		{
			FillTool::color.set(part->getColor());
			ServiceProvider::create<Soundscape::SoundService>(workspace)->playSound(CLICK_SOUND);
		}
		return NULL;
	}

	// Makes the clicked part its model's primary part.
	MouseCommand* ModelSetPrimaryPartTool::onMouseDown(const UIEvent& input)
	{
		if (PartInstance* part = getPart(input, NULL))
			if (ModelInstance* model = dynamic_cast<ModelInstance*>(part->getTopLevelPVParent()))
				model->setPrimaryPart(part);
		return NULL;
	}

	template<>
	const Name& Named<PartTool, sFillTool>::getName() const
	{
		return NativeToolName<FillTool>::get();
	}

	template<>
	const Name& Named<PartTool, sDropperTool>::getName() const
	{
		return NativeToolName<DropperTool>::get();
	}

	template<>
	const Name& Named<PartTool, sModelSetPrimaryPartTool>::getName() const
	{
		return NativeToolName<ModelSetPrimaryPartTool>::get();
	}

	FillToolColor::FillToolColor() {}

	FillToolColor FillTool::color;

	char sBodyPosition[] = "BodyPosition";
	char sBodyVelocity[] = "BodyVelocity";
	char sBodyGyro[] = "BodyGyro";
	char sBodyAngularVelocity[] = "BodyAngularVelocity";
	char sBodyForce[] = "BodyForce";
	char sBodyThrust[] = "BodyThrust";

	// Registers the class names of all body movers.
	void registerBodyMovers()
	{
		BodyGyro::className();
		BodyPosition::className();
		BodyVelocity::className();
		BodyAngularVelocity::className();
		BodyForce::className();
		BodyThrust::className();
		Rocket::className();
	}

	BodyMover::BodyMover(const char* name) : Instance(name), world(NULL), part() {}

	BodyMover::~BodyMover() {}

	bool BodyMover::askSetParent(const Instance* instance) const
	{
		return dynamic_cast<const PartInstance*>(instance) != NULL;
	}

	// Moves the step listener from the old run service to the new one.
	void BodyMover::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
	{
		if (oldProvider)
			Notifier<RunService, Stepped>::disconnect(oldProvider->create<RunService>(), this);
		if (newProvider)
			Notifier<RunService, Stepped>::connect(newProvider->create<RunService>(), this);
	}

	// Tracks the parent part and joins or leaves the kernel as it enters or leaves the world.
	void BodyMover::onAncestorChanged(const AncestorChanged& event)
	{
		Instance::onAncestorChanged(event);

		if (event.child == this)
			part = shared_from<PartInstance>(dynamic_cast<PartInstance*>(event.newParent));

		World* worldIfInWorkspace = part.lock() ? Workspace::getWorldIfInWorkspace(this) : NULL;
		if (world != worldIfInWorkspace)
		{
			if (world)
				world->getKernel().removeConnector2ndPass(this);
			world = worldIfInWorkspace;
			if (worldIfInWorkspace)
				worldIfInWorkspace->getKernel().insertConnector2ndPass(this);
		}
	}

	// Returns the parent part's physics body.
	Body* BodyMover::getBody(int i)
	{
		if (i == 0 && part.lock())
			return part.lock()->getPrimitive()->getBody();
		return NULL;
	}

	Reflection::BoundProp<float, 1> BodyGyro::prop_kP(
	    "P", "Goals", &BodyGyro::kP, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<float, 1> BodyGyro::prop_kD(
	    "D", "Goals", &BodyGyro::kD, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<G3D::Vector3, 1> BodyGyro::prop_maxTorque(
	    "maxTorque", "Goals", &BodyGyro::maxTorque, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<G3D::CoordinateFrame, 1> BodyGyro::prop_cframe(
	    "cframe", "Goals", &BodyGyro::cframe, Reflection::PropertyDescriptor::STANDARD);

	BodyGyro::BodyGyro() : Base(sBodyGyro), kP(3000.0f), kD(500.0f), maxTorque(400000.0f, 0.0f, 400000.0f), cframe() {}

	// Applies both the balance and the heading torques.
	void BodyGyro::computeForce(const float dt, bool throttling)
	{
		Body* body = part.lock()->getPrimitive()->getBody();
		computeBalance(body);
		computeOrientation(body);
	}

	Reflection::BoundProp<float, 1> BodyPosition::prop_kP(
	    "P", "Goals", &BodyPosition::kP, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<float, 1> BodyPosition::prop_kD(
	    "D", "Goals", &BodyPosition::kD, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<G3D::Vector3, 1> BodyPosition::prop_maxForce(
	    "maxForce", "Goals", &BodyPosition::maxForce, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<G3D::Vector3, 1> BodyPosition::prop_position(
	    "position", "Goals", &BodyPosition::position, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::BoundFuncDesc<BodyPosition, G3D::Vector3(void), 0> func_getLastForceOld(
	    &BodyPosition::getLastForce, "lastForce", Reflection::FunctionDescriptor::NeedTrustedCaller);
	static Reflection::BoundFuncDesc<BodyPosition, G3D::Vector3(void), 0> func_getLastForce(
	    &BodyPosition::getLastForce, "GetLastForce", Reflection::FunctionDescriptor::NeedTrustedCaller);

	BodyPosition::BodyPosition()
	    : Base(sBodyPosition),
	      kP(10000.0f),
	      kD(1250.0f),
	      maxForce(4000.0f, 4000.0f, 4000.0f),
	      position(0.0f, 50.0f, 0.0f),
	      lastForce()
	{
	}

	G3D::Vector3 BodyPosition::getLastForce()
	{
		return lastForce;
	}

	Reflection::BoundProp<float, 1> BodyVelocity::prop_kP(
	    "P", "Goals", &BodyVelocity::kP, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<G3D::Vector3, 1> BodyVelocity::prop_maxForce(
	    "maxForce", "Goals", &BodyVelocity::maxForce, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<G3D::Vector3, 1> BodyVelocity::prop_velocity(
	    "velocity", "Goals", &BodyVelocity::velocity, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::BoundFuncDesc<BodyVelocity, G3D::Vector3(void), 0> func_getLastForceVOld(
	    &BodyVelocity::getLastForce, "lastForce", Reflection::FunctionDescriptor::NeedTrustedCaller);
	static Reflection::BoundFuncDesc<BodyVelocity, G3D::Vector3(void), 0> func_getLastForceV(
	    &BodyVelocity::getLastForce, "GetLastForce", Reflection::FunctionDescriptor::NeedTrustedCaller);

	BodyVelocity::BodyVelocity()
	    : Base(sBodyVelocity),
	      kP(1250.0f),
	      maxForce(4000.0f, 4000.0f, 4000.0f),
	      velocity(0.0f, 2.0f, 0.0f),
	      lastForce()
	{
	}

	bool BodyVelocity::preventBodySleep() const
	{
		return velocity != G3D::Vector3::zero();
	}

	G3D::Vector3 BodyVelocity::getLastForce()
	{
		return lastForce;
	}

	Reflection::BoundProp<float, 1> BodyAngularVelocity::prop_kP(
	    "P", "Goals", &BodyAngularVelocity::kP, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<G3D::Vector3, 1> BodyAngularVelocity::prop_maxTorque(
	    "maxTorque", "Goals", &BodyAngularVelocity::maxTorque, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<G3D::Vector3, 1> BodyAngularVelocity::prop_angularVelocity(
	    "angularvelocity", "Goals", &BodyAngularVelocity::angularVelocity, Reflection::PropertyDescriptor::STANDARD);

	BodyAngularVelocity::BodyAngularVelocity()
	    : Base(sBodyAngularVelocity),
	      kP(1250.0f),
	      maxTorque(4000.0f, 4000.0f, 4000.0f),
	      angularVelocity(0.0f, 2.0f, 0.0f),
	      lastTorque()
	{
	}

	bool BodyAngularVelocity::preventBodySleep() const
	{
		return angularVelocity != G3D::Vector3::zero();
	}

	Reflection::BoundProp<G3D::Vector3, 1> BodyForce::prop_Force(
	    "force", "Goals", &BodyForce::force, Reflection::PropertyDescriptor::STANDARD);

	BodyForce::BodyForce() : Base(sBodyForce), force(G3D::Vector3::unitY()) {}

	bool BodyForce::preventBodySleep() const
	{
		return force != G3D::Vector3::zero();
	}

	Reflection::BoundProp<G3D::Vector3, 1> BodyThrust::prop_force(
	    "force", "Goals", &BodyThrust::force, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<G3D::Vector3, 1> BodyThrust::prop_location(
	    "location", "Goals", &BodyThrust::location, Reflection::PropertyDescriptor::STANDARD);

	BodyThrust::BodyThrust() : Base(sBodyThrust), force(G3D::Vector3::unitY()), location(G3D::Vector3::zero()) {}

	bool BodyThrust::preventBodySleep() const
	{
		return force != G3D::Vector3::zero();
	}

	void BodyMover::onEvent(const RunService* source, Stepped event)
	{
		if (world && part.lock() && preventBodySleep())
			world->ticklePrimitive(part.lock()->getPrimitive(), true);
	}

	// Fires the reached-target event once the rocket is within its target radius.
	void Rocket::onEvent(const RunService* source, Stepped event)
	{
		BodyMover::onEvent(source, event);

		if (world && part.lock() && active && !firedEvent)
		{
			G3D::Vector3 pos = part.lock()->getCoordinateFrame().translation;
			G3D::Vector3 targetWorld =
			    target.get() ? target->getCoordinateFrame().pointToWorldSpace(targetOffset) : targetOffset;
			pos = pos - targetWorld;
			if (pos.squaredMagnitude() <= targetRadius * targetRadius)
			{
				Rocket::event_ReachedTarget.fire(this);
				firedEvent = true;
			}
		}
	}

	// Applies a damped spring force toward the target position, clamped to the maximum.
	void BodyPosition::computeForce(const float dt, bool throttling)
	{
		Body* body = part.lock()->getPrimitive()->getBody();

		G3D::Vector3 pAccel = (position - body->getCoordinateFrame().translation) * kP;
		pAccel = pAccel + (body->getVelocity().linear * -kD);
		Body* root = body->getRoot();
		lastForce = pAccel * root->getBranchMass();
		lastForce = lastForce.clamp(-maxForce, maxForce);

		body->getRoot()->accumulateForceAtBranchCofm(lastForce);
	}

	// Applies the rocket's thrust and turning forces toward its target while active.
	void Rocket::computeForce(const float dt, bool throttling)
	{
		if (!active)
			return;

		Body* body = part.lock()->getPrimitive()->getBody();

		G3D::Vector3 targetPos =
			target.get() ? target->getCoordinateFrame().pointToWorldSpace(targetOffset) : targetOffset;
		G3D::Vector3 targetDelta = targetPos - body->getCoordinateFrame().translation;
		G3D::Vector3 pAccel, targetDir;
		targetDir = targetDelta.direction();
		pAccel = targetDelta * kThrustP;
		Body* root = body->getRoot();

		G3D::Vector3 force = root->getBranchMass() * pAccel;

		if (root->getVelocity().linear.squaredMagnitude() > maxSpeed * maxSpeed)
		{
			G3D::Vector3 dir = root->getVelocity().linear.direction();
			float dotProduct;
			dotProduct = dir.dot(force);
			if (dotProduct > 0.0f)
			{
				force -= dotProduct * dir;
				force -= root->getBranchMass() * (root->getVelocity().linear - maxSpeed * dir) / dt;
			}
		}

		G3D::Vector3 adjustedVelocity = (root->getBranchMass() * kThrustD) * root->getVelocity().linear;
		force -= adjustedVelocity;

		force -= body->getBranchForce();

		Math::fixDenorm(force);

		force = force.clamp(
		    G3D::Vector3(-maxThrust, -maxThrust, -maxThrust), G3D::Vector3(maxThrust, maxThrust, maxThrust));

		root->accumulateForceAtBranchCofm(force);

		G3D::Vector3 unitForce = force.squaredMagnitude() > 0.000001f ? force.fastDirection() : G3D::Vector3::zero();
		G3D::Vector3 forceCartoon = (1.0f - cartoonFactor) * unitForce;
		G3D::Vector3 newDirection = forceCartoon + (targetDir * cartoonFactor);
		turn(body, newDirection.direction());
	}

	// Applies torque about x and z to keep the body's up axis aligned with the goal.
	void BodyGyro::computeBalance(Body* body)
	{
		if (G3D::fuzzyEq(maxTorque.x, 0.0f) && G3D::fuzzyEq(maxTorque.z, 0.0f))
			return;

		Body* root = body->getRoot();
		G3D::Vector3 oldTorqueWorld = root->getBranchTorque();
		G3D::Vector3 localYAxis = body->getCoordinateFrame().vectorToObjectSpace(cframe.upVector());
		float desiredTorqueX = localYAxis.z * root->getBranchIBodyV3().x * kP;
		float desiredTorqueZ = localYAxis.x * root->getBranchIBodyV3().z;
		desiredTorqueZ = -(desiredTorqueZ * kP);

		G3D::Vector3 torqueBody = body->getCoordinateFrame().vectorToObjectSpace(oldTorqueWorld);

		if (fabs(desiredTorqueX - torqueBody.x) < root->getBranchIBodyV3().x * maxTorque.x)
			torqueBody.x = desiredTorqueX;
		else
			torqueBody.x += desiredTorqueX;

		if (fabs(desiredTorqueZ - torqueBody.z) < root->getBranchIBodyV3().z * maxTorque.z)
			torqueBody.z = desiredTorqueZ;
		else
			torqueBody.z += desiredTorqueZ;

		G3D::Vector3 angVelBody = body->getCoordinateFrame().vectorToObjectSpace(body->getVelocity().rotational);
		float wx = angVelBody.x, wz = angVelBody.z;
		torqueBody.x -= kD * root->getBranchIBodyV3().x * wx;
		torqueBody.z -= kD * root->getBranchIBodyV3().z * wz;

		G3D::Vector3 addedTorque = body->getCoordinateFrame().vectorToWorldSpace(torqueBody) - oldTorqueWorld;

		root->accumulateTorque(addedTorque);
	}

	// Applies a clamped force driving the body toward the target velocity.
	void BodyVelocity::computeForce(const float dt, bool throttling)
	{
		Body* body = part.lock()->getPrimitive()->getBody();

		G3D::Vector3 pAccel = (velocity - body->getVelocity().linear) * kP;

		lastForce = pAccel * body->getRoot()->getBranchMass();
		lastForce = lastForce.clamp(-maxForce, maxForce);

		body->getRoot()->accumulateForceAtBranchCofm(lastForce);
	}

	// Applies a clamped torque driving the body toward the target spin.
	void BodyAngularVelocity::computeForce(const float dt, bool throttling)
	{
		Body* body = part.lock()->getPrimitive()->getBody();

		G3D::Vector3 pAccel = (angularVelocity - body->getVelocity().rotational) * kP;

		lastTorque = pAccel * body->getRoot()->getBranchMass();
		lastTorque = lastTorque.clamp(-maxTorque, maxTorque);

		body->getRoot()->accumulateTorque(lastTorque);
	}

	// Applies torque about y to turn the body toward the goal heading.
	void BodyGyro::computeOrientation(Body* body)
	{
		if (G3D::fuzzyEq(maxTorque.y, 0.0f))
			return;

		Body* root = body->getRoot();

		G3D::Vector3 oldTorqueWorld = root->getBranchTorque();

		G3D::Vector3 localZNegAxis = body->getCoordinateFrame().vectorToObjectSpace(cframe.lookVector());

		float desiredTorqueY = -(root->getBranchIBodyV3().y * localZNegAxis.x * kP);

		G3D::Vector3 torqueBody = body->getCoordinateFrame().vectorToObjectSpace(oldTorqueWorld);

		if (fabs(desiredTorqueY - torqueBody.y) < root->getBranchIBodyV3().y * maxTorque.y)
			torqueBody.y = desiredTorqueY;
		else
			torqueBody.y = torqueBody.y + desiredTorqueY;

		G3D::Vector3 angVelBody = body->getCoordinateFrame().vectorToObjectSpace(body->getVelocity().rotational);
		torqueBody.y = torqueBody.y - kD * root->getBranchIBodyV3().y * angVelBody.y;

		G3D::Vector3 addedTorque = body->getCoordinateFrame().vectorToWorldSpace(torqueBody) - oldTorqueWorld;

		root->accumulateTorque(addedTorque);
	}
}

void RBX::Rocket::abort()
{
	active = (char)0;
}

namespace RBX
{
	// Applies the local thrust force at its local position on the body.
	void BodyThrust::computeForce(const float dt, bool throttling)
	{
		Body* body = part.lock()->getPrimitive()->getBody();

		G3D::Vector3 worldForce = body->getCoordinateFrame().vectorToWorldSpace(force);
		G3D::Vector3 worldPos = body->getCoordinateFrame().pointToWorldSpace(location);
		body->accumulateForce(worldForce, worldPos);
	}

	// Applies the body force to the assembly root at the part's branch centre of mass.
	void BodyForce::computeForce(const float dt, bool throttling)
	{
		Body* root = part.lock()->getPrimitive()->getBody()->getRoot();
		const G3D::Vector3& worldForce = force;
		root->accumulateForceAtBranchCofm(worldForce);
	}

	char sRocket[] = "RocketPropulsion";

	Reflection::RefPropDescriptor<Rocket, PartInstance> Rocket::prop_Target(
	    "Target", "Goals", &Rocket::getTarget, &Rocket::setTarget, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<G3D::Vector3, 1> Rocket::prop_targetOffset("TargetOffset", "Goals", &Rocket::targetOffset,
	    &Rocket::onGoalChanged, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<float, 1> Rocket::prop_targetRadius("TargetRadius", "Goals", &Rocket::targetRadius,
	    &Rocket::onGoalChanged, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<float, 1> Rocket::prop_MaxSpeed(
	    "MaxSpeed", "Thrust", &Rocket::maxSpeed, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<float, 1> Rocket::prop_MaxThrust(
	    "MaxThrust", "Thrust", &Rocket::maxThrust, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<float, 1> Rocket::prop_ThrustP(
	    "ThrustP", "Thrust", &Rocket::kThrustP, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<float, 1> Rocket::prop_ThrustD(
	    "ThrustD", "Thrust", &Rocket::kThrustD, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<float, 1> Rocket::prop_TurnP(
	    "TurnP", "Turn", &Rocket::kTurnP, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<float, 1> Rocket::prop_TurnD(
	    "TurnD", "Turn", &Rocket::kTurnD, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<G3D::Vector3, 1> Rocket::prop_MaxTorque(
	    "MaxTorque", "Turn", &Rocket::maxTorque, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<float, 1> Rocket::prop_CartoonFactor(
	    "CartoonFactor", "Goals", &Rocket::cartoonFactor, Reflection::PropertyDescriptor::STANDARD);

	Reflection::BoundFuncDesc<Rocket, void(void), 0> Rocket::func_Fire(
	    &Rocket::fire, "Fire", Reflection::FunctionDescriptor::NeedTrustedCaller);
	Reflection::BoundFuncDesc<Rocket, void(void), 0> Rocket::func_Abort(
	    &Rocket::abort, "Abort", Reflection::FunctionDescriptor::NeedTrustedCaller);

	Reflection::SignalDesc<Rocket, void(void)> Rocket::event_ReachedTarget("ReachedTarget");

	Rocket::Rocket()
	    : Base(sRocket),
	      active(false),
	      target(),
	      targetOffset(),
	      targetRadius(4.0f),
	      firedEvent(false),
	      maxThrust(4000.0f),
	      kThrustP(5.0f),
	      kThrustD(0.001f),
	      maxSpeed(30.0f),
	      kTurnP(3000.0f),
	      kTurnD(500.0f),
	      maxTorque(400000.0f, 400000.0f, 0.0f),
	      cartoonFactor(0.7f)
	{
	}

	// Activates the rocket; only allowed in the Workspace and not from a client.
	void Rocket::fire()
	{
		if (!Workspace::findWorkspace(this))
			throw std::runtime_error("Rocket:Fire may only be called when the Rocket is in the Workspace");
		if (Network::Players::clientIsPresent(this, true))
			throw std::runtime_error("Rocket:Fire may not be called from a client");
		active = true;
	}

	// Sets the target part and rearms the reached-target event.
	void Rocket::setTarget(PartInstance* value)
	{
		if (target.get() != value)
		{
			target = shared_from<PartInstance>(value);
			firedEvent = false;
			raisePropertyChanged(Rocket::prop_Target);
		}
	}

	const char sWeld[] = "Weld";

	const char sRotateP[] = "RotateP";

	const char sRotate[] = "Rotate";
}

extern const float toleranceScale;
const float toleranceScale = 0.03490658504f; // 0083f6d4, 2 degrees in radians

namespace RBX
{
	const char sJointInstance[] = "JointInstance";

	const char sMotor[] = "Motor";

	const char sRotateV[] = "RotateV";

	const char sGlue[] = "Glue";

	// reads PartInstance::showSpanningTree.
	bool JointInstance::shouldRender3dAdorn() const
	{
		return PartInstance::showSpanningTree;
	}

	PartInstance* JointInstance::getPart0() const
	{
		return part[0].lock().get();
	}

	// the same for part[1] (+0x148).
	PartInstance* JointInstance::getPart1() const
	{
		return part[1].lock().get();
	}

	bool JointInstance::askSetParent(const Instance* instance) const
	{
		return instance->getDescriptor() == Instance::classDescriptor() ||
		       instance->getDescriptor() == PartInstance::classDescriptor();
	}

	// Assembly joints draw a 20-wide line between the two part positions, green when active and red otherwise.
	void JointInstance::render3dAdorn(Adorn* adorn)
	{
		if (Joint::getJointType(joint) >= Joint::ANCHOR_JOINT)
		{
			G3D::Color3 color3;

			Primitive* prim0 = getPart0() ? getPart0()->getPrimitive() : NULL;
			Primitive* prim1 = getPart1() ? getPart1()->getPrimitive() : NULL;

			G3D::Vector3 vec0 = prim0 ? prim0->getCoordinateFrame().translation : G3D::Vector3::zero();

			G3D::Vector3 vec1 = prim1 ? prim1->getCoordinateFrame().translation : G3D::Vector3::zero();

			if (joint->getActive())
				color3 = G3D::Color3::green();
			else
				color3 = G3D::Color3::red();

			adorn->setObjectToWorldMatrix(G3D::CoordinateFrame());

			G3D::Color4 color4(color3);
			adorn->lineSegment(G3D::LineSegment::fromTwoPoints(vec0, vec1), color4, 20.0);
		}
	}

	// Wraps a physics joint, taking ownership of it and remembering the two connected parts.
	JointInstance::JointInstance(Joint* joint) : joint(joint)
	{
		joint->setJointOwner(this);

		PartInstance* part0 = PartInstance::fromPrimitive(joint->getPrimitive(0));
		PartInstance* part1 = PartInstance::fromPrimitive(joint->getPrimitive(1));

		part[0] = shared_from(part0);
		part[1] = shared_from(part1);
	}

	JointInstance::~JointInstance()
	{
		setPart(0, NULL);
		setPart(1, NULL);

		joint->setJointOwner(NULL);
		delete joint;
		joint = NULL;
	}

	void JointInstance::setPart(int i, PartInstance* value)
	{
		if (part[i].lock().get() != value)
		{
			Primitive* ptr;

			part[i] = shared_from(value);

			if (value)
				ptr = value->getPrimitive();
			else
				ptr = NULL;

			joint->setPrimitive(i, ptr);
		}
	}

	void JointInstance::onAncestorChanged(const AncestorChanged& event)
	{
		Instance::onAncestorChanged(event);

		World* oldWorld = joint->getWorld();
		World* wsWorld;

		Instance* parent = getParent();

		if (parent && parent->getDescriptor() == Instance::classDescriptor())
		{
			Workspace* workspace = ServiceProvider::find<Workspace>(this);

			if (workspace)
				wsWorld = workspace->getWorld();
			else
				wsWorld = NULL;
		}
		else
		{
			wsWorld = Workspace::getWorldIfInWorkspace(this);
		}

		if (oldWorld != wsWorld)
		{
			if (oldWorld)
				oldWorld->removeJoint(joint);

			if (wsWorld)
				wsWorld->insertJoint(joint);
		}
	}

	static Reflection::RefPropDescriptor<JointInstance, PartInstance> prop_Part0("Part0", "Data",
	    &JointInstance::getPart0, &JointInstance::setPart0, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::RefPropDescriptor<JointInstance, PartInstance> prop_Part1("Part1", "Data",
	    &JointInstance::getPart1, &JointInstance::setPart1, Reflection::PropertyDescriptor::STANDARD);

	template<>
	const Name& NonFactoryProduct<Instance, sJointInstance>::getClassName() const
	{
		return Name::declare<sJointInstance>();
	}

	void JointInstance::setPart0(PartInstance* value)
	{
		setPart(0, value);
		raisePropertyChanged(prop_Part0);
	}

	void JointInstance::setPart1(PartInstance* value)
	{
		setPart(1, value);
		raisePropertyChanged(prop_Part1);
	}

	// Template base follows the JointInstance.h declaration (binary RTTI binds DescribedCreatable<Snap, JointInstance,
	// sSnap>).
	Weld::Weld(Joint* joint) : DescribedCreatable<Weld, JointInstance, sWeld>(joint)
	{
		setName(sWeld);
	}

	Weld::Weld() : DescribedCreatable<Weld, JointInstance, sWeld>(new WeldJoint())
	{
		setName(sWeld);
	}

	Snap::Snap(Joint* joint) : DescribedCreatable<Snap, JointInstance, sSnap>(joint)
	{
		setName(sSnap);
	}

	Snap::Snap() : DescribedCreatable<Snap, JointInstance, sSnap>(new SnapJoint())
	{
		setName(sSnap);
	}

	const float toleranceBase = 1.0f;

	float Motor::getCurrentAngle() const { return static_cast<const MotorJoint*>(joint)->getCurrentAngle(); }
	float Motor::getDesiredAngle() const { return static_cast<MotorJoint*>(joint)->desiredAngle; }

	static Reflection::PropDescriptor<Motor, float> prop_CurrentAngle("CurrentAngle", "Data", &Motor::getCurrentAngle,
	    &Motor::setCurrentAngle, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<Motor, float> prop_DesiredAngle("DesiredAngle", "Data", &Motor::getDesiredAngle,
	    &Motor::setDesiredAngle, Reflection::PropertyDescriptor::STANDARD);

	// Sets the motor's current angle.
	void Motor::setCurrentAngle(float value)
	{
		MotorJoint* mj = static_cast<MotorJoint*>(joint);
		if (value != static_cast<const MotorJoint*>(joint)->getCurrentAngle())
		{
			mj->setCurrentAngle(value);
			raisePropertyChanged(prop_CurrentAngle);
		}
	}

	// Sets the desired angle, ignoring changes within a small tolerance.
	void Motor::setDesiredAngle(float value)
	{
		MotorJoint* mj = static_cast<MotorJoint*>(joint);
		float previous = mj->desiredAngle;
		if (value != previous && !(fabs(value - previous) <= (fabs(value) + toleranceBase) * toleranceScale))
		{
			mj->desiredAngle = value;
			raisePropertyChanged(prop_DesiredAngle);
		}
	}

	static Reflection::PropDescriptor<Motor, float> prop_MaxVelocity("MaxVelocity", "Data",
	    &Motor::getMaxVelocity, &Motor::setMaxVelocity, Reflection::PropertyDescriptor::STANDARD);

	Motor::Motor(Joint* joint) : DescribedCreatable<Motor, JointInstance, sMotor>(joint) {}
	float Motor::getMaxVelocity() const { return static_cast<MotorJoint*>(joint)->maxVelocity; }

	// Sets the motor's maximum velocity.
	void Motor::setMaxVelocity(float value)
	{
		if (value != getMaxVelocity())
		{
			static_cast<MotorJoint*>(joint)->maxVelocity = value;
			raisePropertyChanged(prop_MaxVelocity);
		}
	}

	Glue::Glue(Joint* joint) : DescribedCreatable<Glue, JointInstance, sGlue>(joint) {}

	Glue::Glue() : DescribedCreatable<Glue, JointInstance, sGlue>(new GlueJoint()) {}

	Rotate::Rotate(Joint* joint) : DescribedCreatable<Rotate, JointInstance, sRotate>(joint) {}

	Rotate::Rotate() : DescribedCreatable<Rotate, JointInstance, sRotate>(new RotateJoint()) {}

	Motor::Motor() : DescribedCreatable<Motor, JointInstance, sMotor>(new MotorJoint())
	{
		setName(sMotor);
	}

	RotateV::RotateV(Joint* joint) : DescribedCreatable<RotateV, JointInstance, sRotateV>(joint) {}

	RotateV::RotateV() : DescribedCreatable<RotateV, JointInstance, sRotateV>(static_cast<Joint*>(new RotateVJoint()))
	{
	}

	RotateP::RotateP(Joint* joint) : DescribedCreatable<RotateP, JointInstance, sRotateP>(joint) {}

	RotateP::RotateP() : DescribedCreatable<RotateP, JointInstance, sRotateP>(static_cast<Joint*>(new RotatePJoint()))
	{
	}

	static Reflection::PropDescriptor<JointInstance, G3D::CoordinateFrame>
		prop_C1("C1", "Data", &JointInstance::getC1, &JointInstance::setC1,
	    Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<JointInstance, G3D::CoordinateFrame>
		prop_C0("C0", "Data", &JointInstance::getC0, &JointInstance::setC0,
	    Reflection::PropertyDescriptor::STANDARD);

	void JointInstance::setC0(const G3D::CoordinateFrame& value)
	{
		joint->setJointCoord(0, value);
		raisePropertyChanged(prop_C0);
	}

	void JointInstance::setC1(const G3D::CoordinateFrame& value)
	{
		joint->setJointCoord(1, value);
		raisePropertyChanged(prop_C1);
	}

	const G3D::CoordinateFrame& JointInstance::getC0() const
	{
		return joint->getJointCoord(0);
	}

	const G3D::CoordinateFrame& JointInstance::getC1() const
	{
		return joint->getJointCoord(1);
	}

	// no assertion code in 2008; the owner is cast back to its JointInstance and unparented.
	void JointsService::onEvent(const World* source, AutoDestroy event)
	{
		IJointOwner* jointOwner = event.joint->getJointOwner();

		if (jointOwner)
			static_cast<JointInstance*>(jointOwner)->setParent(NULL);
	}

	// jump table on getJointType() (vtable +0x14); ANCHOR_JOINT and others fall through. The joint is read
	// once into a local (esi holds it across all six create calls; this is spilled instead).
	void JointsService::onEvent(const World* source, AutoJoin event)
	{
		Joint* joint = event.joint;
		boost::shared_ptr<JointInstance> ji;

		switch (joint->getJointType())
		{
		case Joint::SNAP_JOINT:
			ji = Creatable<Instance>::create<Snap>(joint);
			break;
		case Joint::WELD_JOINT:
			ji = Creatable<Instance>::create<Weld>(joint);
			break;
		case Joint::GLUE_JOINT:
			ji = Creatable<Instance>::create<Glue>(joint);
			break;
		case Joint::ROTATE_JOINT:
			ji = Creatable<Instance>::create<Rotate>(joint);
			break;
		case Joint::ROTATE_P_JOINT:
			ji = Creatable<Instance>::create<RotateP>(joint);
			break;
		case Joint::ROTATE_V_JOINT:
			ji = Creatable<Instance>::create<RotateV>(joint);
			break;
		}

		ji->setParent(this);
	}

	// Moves the auto-join and auto-destroy listeners to the new provider's world.
	void JointsService::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
	{
		Notifier<World, AutoJoin>::disconnect(world, this);
		Notifier<World, AutoDestroy>::disconnect(world, this);
		world = NULL;
		if (newProvider)
		{
			Workspace* workspace = ServiceProvider::create<Workspace>(newProvider);
			if (workspace)
				world = workspace->getWorld();
		}
		Notifier<World, AutoJoin>::connect(world, this);
		Notifier<World, AutoDestroy>::connect(world, this);
	}

	// Starts drawing a newly added descendant if it is renderable.
	void JointsService::onDescendentAdded(Instance* instance)
	{
		Instance::onDescendentAdded(instance);

		IRenderable* renderable = dynamic_cast<IRenderable*>(instance);
		if (renderable)
			onAdded(renderable);
	}

	// Stops drawing a descendant before it is removed.
	void JointsService::onDescendentRemoving(const boost::shared_ptr<Instance>& instance)
	{
		IRenderable* renderable = dynamic_cast<IRenderable*>(instance.get());
		if (renderable)
			onRemoving(renderable);

		Instance::onDescendentRemoving(instance);
	}

	// ServiceProvider find (unsplit; uses explicit name since JointsService is NonFactoryProduct<Instance,NULL>)

	bool Unlocked::unlocked(const Primitive* testMe)
	{
		return !PartInstance::fromPrimitiveConst(testMe)->getPartLocked();
	}

	FilterCharacterOcclusion::FilterCharacterOcclusion(int) {}

	// Counts only solid, mostly opaque parts.
	HitTestFilter::Result FilterCharacterOcclusion::filterResult(const Primitive* testMe) const
	{
		const PartInstance* part = PartInstance::fromPrimitiveConst(testMe);
		if (part->getCanCollide() && !(part->getTransparencyXml() > 0.95f))
			return HitTestFilter::INCLUDE_PRIM;
		return HitTestFilter::IGNORE_PRIM;
	}

	// Skips the local character when its head is hidden, otherwise stops the ray on it.
	HitTestFilter::Result PartByLocalCharacter::filterResult(const Primitive* testMe) const
	{
		if (character && head)
		{
			const PartInstance* part = PartInstance::fromPrimitiveConst(testMe);
			if (part->isDescendentOf(character.get()))
				return head->getIsTransparent() ? HitTestFilter::IGNORE_PRIM : HitTestFilter::STOP_TEST;
		}
		return HitTestFilter::INCLUDE_PRIM;
	}

	// Like the character filter, but also stops at locked parts.
	HitTestFilter::Result UnlockedPartByLocalCharacter::filterResult(const Primitive* testMe) const
	{
		HitTestFilter::Result result = PartByLocalCharacter::filterResult(testMe);
		if (result == HitTestFilter::INCLUDE_PRIM)
			result = Unlocked::unlocked(testMe) ? HitTestFilter::INCLUDE_PRIM : HitTestFilter::STOP_TEST;
		return result;
	}

	// Ignores the given model and non-colliding parts.
	HitTestFilter::Result FilterStairs::filterResult(const Primitive* testMe) const
	{
		if (model)
		{
			const PartInstance* part = PartInstance::fromPrimitiveConst(testMe);
			if (part->isDescendentOf(model.get()) || !part->getCanCollide())
				return HitTestFilter::IGNORE_PRIM;
		}
		return HitTestFilter::INCLUDE_PRIM;
	}

	PartByLocalCharacter::PartByLocalCharacter(Instance* root)
	{
		character = shared_from(Network::Players::findLocalCharacter(root));
		head = shared_from(Humanoid::getHeadFromCharacter(character.get()));
	}

	FilterStairs::FilterStairs(Instance* model)
	{
		this->model = shared_from(model);
	}
}

#include "v8datamodel/PartInstance.h"
#include "humanoid/HumanoidStates.h"
namespace RBX
{
	namespace HUMAN
	{
		G3D::Vector3 maxMoveForce();
		G3D::Vector3 minMoveForce();
		float kRunBaseTurnTorqueScale = 7500.0f;

		static G3D::Vector3 clampMove(
		    const G3D::Vector3& low, const G3D::Vector3& high, const G3D::Vector3& value)
		{
			return value.clamp(low, high);
		}

		static void accumulateReaction(
		    SimBody* simBody, const G3D::Vector3& force, const G3D::Vector3& position)
		{
			if (simBody)
				simBody->accumulateForce(force, position);
		}

		RunningBase::RunningBase(Humanoid* humanoid)
		    : Balancing(humanoid, 300.0f, 50.0f),
		      floorVelocity(0.0f, 0.0f, 0.0f),
		      floorRotationalVelocity(0.0f),
		      desiredVelocity(0.0f, 0.0f, 0.0f),
		      desiredYRotation(0.0f),
		      desiredAltitude(0.0f)
		{
			Humanoid::event_Running.fire(humanoid, 0.0f);
		}

		RunningBase::~RunningBase() {}

		float RunningBase::getIntendedRotationAboutYAxis() const
		{
			return desiredYRotation;
		}

		// Applies turn torque, height support and walk force, scaled down on low-friction floors.
		void RunningBase::onComputeForce(float dt)
		{
			Balancing::onComputeForce(dt);
			Body* torso = getHumanoid()->getTorsoBody();
			if (!torso)
				return;
			Body* root = getHumanoid()->getRootBody();
			if (!root)
				return;
			const Velocity& vel = root->getVelocity();
			float walkRotation = getHumanoid()->getWalkRotationalVelocity();
			float turnTorque = ((walkRotation * 4.0f + desiredYRotation) + floorRotationalVelocity - vel.rotational.y) *
			    root->getBranchIBodyV3().y * kRunBaseTurnTorqueScale;
			turnTorque -= root->getBranchTorque().y;
			float maxTorque = root->getBranchIBodyV3().y * 160000.0f;
			turnTorque = G3D::clamp(turnTorque, -maxTorque, maxTorque);
			root->accumulateTorque(G3D::Vector3(0, turnTorque, 0));
			Primitive* floor = getFloorPrimitive();
			float moveMass;
			if (!floor)
				moveMass = root->getBranchMass();
			else
			{
				float floorMass = floor->getBody()->getRoot()->getBranchMass();
				moveMass = std::min(root->getBranchMass(), floorMass);
				if (desiredAltitude != 0.0f)
				{
					const G3D::CoordinateFrame& torsoFrame = torso->getCoordinateFrame();
					const Velocity& rootVelocity = root->getVelocity();
					float altitudeAcceleration =
					    (desiredAltitude - torsoFrame.translation.y) * 10000.0f - rootVelocity.linear.y * 1250.0f;
					if (altitudeAcceleration > 0.0f)
					{
						const float currentAcceleration = root->getBranchForce().y / root->getBranchMass();
						if (currentAcceleration < altitudeAcceleration)
						{
							float upwardForce =
							    std::min(altitudeAcceleration - currentAcceleration, maxMoveForce().y) * moveMass;
							root->accumulateForceAtBranchCofm(G3D::Vector3(0, upwardForce, 0));
							SimBody* floorSimBody = floor->getBody()->getRootSimBody();
							accumulateReaction(floorSimBody, G3D::Vector3(0, -upwardForce, 0), floorTouchInWorld);
						}
					}
				}
			}
			float desiredX = desiredVelocity.x + floorVelocity.x;
			float desiredZ = desiredVelocity.z + floorVelocity.z;
			const Velocity& branchVelocity = root->getBranchVelocity();
			G3D::Vector3 currentAcceleration = root->getBranchForce() / root->getBranchMass();
			float accelX = (desiredX - branchVelocity.linear.x) * 1250.0f;
			float accelY = desiredVelocity.y > 0.0f ? (desiredVelocity.y - branchVelocity.linear.y) * 1250.0f
			                                        : currentAcceleration.y;
			float accelZ = (desiredZ - branchVelocity.linear.z) * 1250.0f;
			G3D::Vector3 limitedAcceleration =
			    clampMove(minMoveForce(), maxMoveForce(), G3D::Vector3(accelX, accelY, accelZ) - currentAcceleration);
			G3D::Vector3 force = limitedAcceleration * moveMass;
			if (floor)
			{
				float friction = floor->getFriction();
				if (friction < 0.3f)
				{
					float scale = friction * friction;
					force.x *= scale;
					force.z *= scale;
				}
			}
			root->accumulateForceAtBranchCofm(force);
			if (floor)
			{
				SimBody* floorSimBody = floor->getBody()->getRootSimBody();
				accumulateReaction(floorSimBody, -force, floorTouchInWorld);
			}
		}

		// Reads floor motion and walk input, setting target velocity and heading for the next force pass.
		void RunningBase::onStep(float dt, Controller* controller)
		{
			desiredAltitude = getDesiredAltitude();
			Velocity floor = getFloorVelocity(dt);
			floorVelocity = floor.linear;
			floorRotationalVelocity = floor.rotational.y;
			desiredVelocity = computeWalkVelocity();
			desiredYRotation = 0.0f;
			if (!desiredVelocity.isZero())
			{
				Humanoid* humanoid = getHumanoid();
				desiredYRotation =
				    Math::radWrap(Math::getHeading(desiredVelocity) - humanoid->getTorsoHeading()) * 8.0f;
				if (floorFound)
				{
					float speed = desiredVelocity.length();
					desiredVelocity.x *= 0.7f;
					desiredVelocity.y = speed * 0.7f;
					desiredVelocity.z *= 0.7f;
				}
			}
		}

		// Computes a damped corrective torque from torso tilt and spin and applies it to the root body.
		void Balancing::onComputeForce(float)
		{
			// INFERRED: three unused locals.
			float unused0 = 0;
			float unused1 = 0;
			float unused2 = 0;
			Body* torso = getHumanoid()->getTorsoBody();
			if (!torso)
				return;
			Body* root = getHumanoid()->getRootBody();
			if (!root)
				return;
			G3D::Vector3 yAxis = torso->getCoordinateFrame().rotation.getColumn(1);
			G3D::Vector3 tilt = G3D::Vector3::unitY().cross(yAxis);
			G3D::Vector3 angularVelocity = torso->getVelocity().rotational;
			G3D::Vector3 torque = root->getBranchTorque();
			const G3D::CoordinateFrame& rootFrame = root->getCoordinateFrame();
			const G3D::Vector3 localTilt = rootFrame.vectorToObjectSpace(tilt);
			G3D::Vector3 localAngularVelocity = rootFrame.vectorToObjectSpace(angularVelocity);
			G3D::Vector3 localTorque = rootFrame.vectorToObjectSpace(torque);
			G3D::Vector3 desiredTorque = (-kP * root->getBranchIBody()) * localTilt;
			G3D::Vector3 totalTorque = localTorque + desiredTorque;
			G3D::Vector3 inertia = RBX::Math::toDiagonal(root->getBranchIBody());
			for (int i = 0; i < 3; i += 2)
			{
				if (fabs(desiredTorque[i] - localTorque[i]) < inertia[i] * 4000.0f)
					totalTorque[i] = desiredTorque[i];
			}
			totalTorque -= kD * inertia * localAngularVelocity;
			G3D::Vector3 torqueWorld = root->getPVUnsafe().position.vectorToWorldSpace(totalTorque);
			G3D::Vector3 addedTorque = torqueWorld;
			addedTorque -= torque;
			root->accumulateTorque(addedTorque);
		}

// INFERRED: a separate file in the original; Jumping (00667c40, 00667a40) calls both of these small bodies instead of
// inlining them.

		const char sFlying[] = "Flying";

		Flying::Flying(Humanoid* humanoid) : Base(humanoid, 300.0f, 50.0f) {}

		void Flying::onComputeForce(float dt) {}
	}
}
