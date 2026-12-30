// Backpack.cpp
// Backpack, LocalBackpack, and LocalBackpackItem.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "Network/Players.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/Mouse.h"
#include "v8datamodel/Backpack.h"
#include "v8datamodel/ScriptMouseCommand.h"
#include "v8datamodel/LocalBackpack.h"
#include "v8datamodel/DataModel.h"

namespace RBX
{
	LocalBackpack::LocalBackpack() : lastRemovedIndex(-1)
	{
		yLocation = Rect::BOTTOM;
	}

	const char sLocalBackpackItem[] = "LocalBackpackItem";
	const char sLocalBackpack[] = "LocalBackpack";

	LocalBackpackItem::LocalBackpackItem() {}

	G3D::Vector2 LocalBackpackItem::getSize() const
	{
		float width = GuiRoot::toPixelSize(G3D::Vector2(10.0f, 10.0f)).x;
		return G3D::Vector2(width, width);
	}

	// Draws a local backpack slot with its number and tool image.
	void LocalBackpackItem::render2d(Adorn* adorn)
	{
		int fontSize = GuiRoot::normalizedFontSize(12);
		Rect rect = getMyRect();
		float side = rect.size().x * 0.2f;
		Rect numberRect =
		    Rect::fromLowSize(G3D::Vector2(rect.low.x + 2.0f, rect.high.y - 2.0f - side), G3D::Vector2(side, side));
		adorn->rect2d(rect.toRect2D(), translucentBackdrop());
		adorn->rect2d(numberRect.toRect2D(), G3D::Color3::gray());
		{
			G3D::Color4 fontColor(G3D::Color3::white());
			int number = getParent()->findChildIndex(this) + 1;
			adorn->drawFont2D(StringConverter<int>::convertToString(number), numberRect.center(), fontSize, fontColor,
			    G3D::Color4::clear(), Adorn::XALIGN_CENTER, Adorn::YALIGN_CENTER, Adorn::PROPORTIONAL_SPACING);
		}
		if (myItem.get())
		{
			if (myItem->drawSelected())
				adorn->outlineRect2d(rect.toRect2D(), 3.0f, G3D::Color3::green());
			if (guiImageDraw.setImage(adorn, myItem->getTextureId()))
			{
				Rect imageRect(rect);
				imageRect.low.x = rect.low.x + fontSize;
				imageRect.low.y = rect.low.y + fontSize;
				imageRect.high.x = rect.high.x - fontSize;
				imageRect.high.y = rect.high.y - fontSize;
				guiImageDraw.render2d(adorn, myItem->drawEnabled(), imageRect, widgetState);
			}
			else
			{
				setName(myItem->getName());
				Widget::render2d(adorn);
			}
		}
		else
		{
			Widget::render2d(adorn);
		}
	}

	void LocalBackpackItem::onClick(const GuiEvent& event)
	{
		static_cast<LocalBackpack*>(getParent())->onClick(this);
	}

	void LocalBackpackItem::setItem(BackpackItem* item)
	{
		myItem = shared_from(item);
	}

	LocalBackpack::~LocalBackpack()
	{
		clearAll();
	}

	void LocalBackpack::onClick(LocalBackpackItem* clickedItem)
	{
		pendingClick = shared_from(clickedItem->getItem());
	}

	// Clicks the backpack item for a number key.
	bool LocalBackpack::onKey(int key)
	{
		if (key <= numChildren())
		{
			onClick(static_cast<LocalBackpackItem*>(getChild(key - 1)));
			return true;
		}
		return false;
	}

	// Processes a pending click by updating the matching backpack items.
	void LocalBackpack::onHeartbeat()
	{
		if (pendingClick.get())
		{
			boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > c = children.read();
			if (c)
			{
				for (std::vector<boost::shared_ptr<Instance> >::const_iterator iter = c->begin(); iter != c->end();
				    ++iter)
				{
					LocalBackpackItem* item = static_cast<LocalBackpackItem*>(iter->get());
					if (item->getItem() != pendingClick.get())
						item->getItem()->onLocalOtherClicked();
				}
			}
			pendingClick->onLocalClicked();
			pendingClick.reset();
		}
	}

	// Stops watching the local character.
	void LocalBackpack::clearLocalCharacter()
	{
		if (localCharacter)
		{
			Notifier<Instance, DescendantAdded>::disconnect(localCharacter, this);
			Notifier<Instance, DescendantRemoving>::disconnect(localCharacter, this);
			localCharacter.reset();
		}
	}

	// Clears the slots and stops watching the local player.
	void LocalBackpack::clearLocalPlayer()
	{
		removeAllChildren();
		if (localPlayer)
		{
			Notifier<Instance, ChildAdded>::disconnect(localPlayer, this);
			Notifier<Instance, ChildRemoved>::disconnect(localPlayer, this);
			Notifier<Network::Player, Network::CharacterAdded>::disconnect(localPlayer, this);
			Notifier<Network::Player, Network::CharacterRemoving>::disconnect(localPlayer, this);
			localPlayer.reset();
		}
	}

	// Clears the slots and stops watching the backpack.
	void LocalBackpack::clearLocalBackpack()
	{
		removeAllChildren();
		if (localBackpack)
		{
			Notifier<Instance, ChildAdded>::disconnect(localBackpack, this);
			Notifier<Instance, ChildRemoved>::disconnect(localBackpack, this);
			localBackpack.reset();
		}
		lastRemovedIndex = -1;
	}

	// Drops every listener on character, player, backpack and player list.
	void LocalBackpack::clearAll()
	{
		clearLocalCharacter();
		clearLocalPlayer();
		clearLocalBackpack();
		if (players)
		{
			players->Notifier<Instance, ChildAdded>::removeListener(this);
			Notifier<Instance, ChildRemoved>::disconnect(players, this);
			players.reset();
		}
	}

	// Watches the new character for tools added or removed.
	void LocalBackpack::onLocalCharacterAdded(Instance* added)
	{
		localCharacter = shared_from(added);
		Notifier<Instance, DescendantAdded>::connect(localCharacter, this);
		Notifier<Instance, DescendantRemoving>::connect(localCharacter, this);
	}

	// Watches the local player for children and character changes.
	void LocalBackpack::onLocalPlayerAdded(Network::Player* added)
	{
		localPlayer = shared_from(added);
		Notifier<Instance, ChildAdded>::connect(localPlayer, this);
		Notifier<Instance, ChildRemoved>::connect(localPlayer, this);
		Notifier<Network::Player, Network::CharacterAdded>::connect(localPlayer, this);
		Notifier<Network::Player, Network::CharacterRemoving>::connect(localPlayer, this);
	}

	// Watches the backpack for items.
	void LocalBackpack::onLocalBackpackAdded(Backpack* added)
	{
		localBackpack = shared_from(added);
		Notifier<Instance, ChildAdded>::connect(localBackpack, this);
		Notifier<Instance, ChildRemoved>::connect(localBackpack, this);
	}

	// Rebuilds listeners when the object moves between service providers.
	void LocalBackpack::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
	{
		if (oldProvider)
			clearAll();
		if (newProvider)
		{
			players = shared_from(ServiceProvider::create<Network::Players>(this));
			Notifier<Instance, ChildAdded>::connect(players, this);
			Notifier<Instance, ChildRemoved>::connect(players, this);
		}
	}

	// Removes the slot that shows an item and forgets a pending click on it.
	void LocalBackpack::removeBackpackItem(BackpackItem* item)
	{
		for (size_t i = 0; i < numChildren(); ++i)
			{
				LocalBackpackItem* localItem = static_cast<LocalBackpackItem*>(getChild(i));
				if (localItem->getItem() == item)
				{
					lastRemovedIndex = i;
					localItem->setParent(NULL);
					if (item == pendingClick.get())
						pendingClick.reset();
					return;
				}
			}
		RBXASSERT(false); // every item has a slot
	}

	// Adds a slot for an item, reusing the position of the last removed one.
	void LocalBackpack::insertBackpackItem(BackpackItem* item)
	{
		boost::shared_ptr<LocalBackpackItem> localItem = Creatable<Instance>::create<LocalBackpackItem>();
		localItem->setParent(this);
		int last = (int)numChildren() - 1;
		int insertAt = lastRemovedIndex >= 0 ? std::min(lastRemovedIndex, last) : last;
		for (int i = last; i > insertAt; --i)
		{
			LocalBackpackItem* previous = static_cast<LocalBackpackItem*>(getChild(i - 1));
			LocalBackpackItem* current = static_cast<LocalBackpackItem*>(getChild(i));
			current->setItem(previous->getItem());
		}
		static_cast<LocalBackpackItem*>(getChild(insertAt))->setItem(item);
		lastRemovedIndex = -1;
	}

	// Hooks up the local player, backpack or item when a child is added.
	void LocalBackpack::onEvent(const Instance* source, ChildAdded event)
	{
		if (Network::Player* player = dynamic_cast<Network::Player*>(event.child.get()))
		{
			if (player == Network::Players::findLocalPlayer(this))
				onLocalPlayerAdded(player);
		}
		else if (Backpack* backpack = dynamic_cast<Backpack*>(event.child.get()))
		{
			onLocalBackpackAdded(backpack);
		}
		else if (BackpackItem* item = dynamic_cast<BackpackItem*>(event.child.get()))
		{
			insertBackpackItem(item);
		}
	}

	// Unhooks the player or backpack, or removes the item's slot.
	void LocalBackpack::onEvent(const Instance* source, ChildRemoved event)
	{
		if (Network::Player* player = dynamic_cast<Network::Player*>(event.child.get()))
		{
			if (player == localPlayer.get())
				clearLocalPlayer();
		}
		else if (dynamic_cast<Backpack*>(event.child.get()))
		{
			clearLocalBackpack();
		}
		else if (BackpackItem* item = dynamic_cast<BackpackItem*>(event.child.get()))
		{
			removeBackpackItem(item);
		}
	}

	void LocalBackpack::onEvent(const Instance* source, DescendantAdded event)
	{
		if (BackpackItem* item = dynamic_cast<BackpackItem*>(event.instance.get()))
			insertBackpackItem(item);
	}

	void LocalBackpack::onEvent(const Instance* source, DescendantRemoving event)
	{
		if (BackpackItem* item = dynamic_cast<BackpackItem*>(event.instance.get()))
			removeBackpackItem(item);
	}

	void LocalBackpack::onEvent(const Network::Player* source, Network::CharacterAdded event)
	{
		onLocalCharacterAdded(event.character.get());
	}

	void LocalBackpack::onEvent(const Network::Player* source, Network::CharacterRemoving event)
	{
		if (localCharacter)
			clearLocalCharacter();
	}
}
