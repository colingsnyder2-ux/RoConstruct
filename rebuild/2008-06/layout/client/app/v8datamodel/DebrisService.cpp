// DebrisService.cpp
// DebrisService, TimerService, GeometryService, PhysicsService, ForceField, Message, Hint, Flag.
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
}

// INFERRED: sScript decays to const char* here; empty body gets vtable
// stores, classDescriptor and FactoryProduct base from the implicit constructor.
template<>
RBX::DescribedCreatable<RBX::Script, RBX::Instance, RBX::sScript>::DescribedCreatable()
{
}

namespace RBX
{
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

// 00657c40 (file-local): resolves the SafeChat XML path. INFERRED: function name.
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

	Effect::Effect() {}

	Effect::~Effect() {}
}
