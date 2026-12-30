// Team.cpp
// Team instance and ScriptMouseCommand.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/Workspace.h"
#include "v8world/ContactManager.h"
#include "v8datamodel/Filters.h" // FilterCharacterOcclusion 00660210 (testOcclusion)
#include "v8tree/ServiceFind.h"
#include "humanoid/Humanoid.h"
#include "Network/Players.h"
#include "v8datamodel/Decal.h"
#include "v8datamodel/BodyColors.h"
#include "v8datamodel/Accoutrement.h"
#include "v8datamodel/Flag.h"
#include "v8datamodel/Seat.h"
#include "util/Color.h"
#include "v8datamodel/Value.h"
#include "util/Sound.h"
#include "LuaHtmlBinder.h" // first: MFC/ATL before windows.h; CLuaFunction
#include "script/ScriptContext.h"
#include "util/MeshId.h"
#include "reflection/signal.inl"
#include <atlsafe.h>
#include "v8datamodel/ScriptMouseCommand.h"
#include "v8datamodel/Mouse.h"
#include "v8datamodel/Teams.h"


namespace RBX
{

	ScriptMouseCommand::~ScriptMouseCommand()
	{
		mouse->setCommand(NULL);

		mouse->disconnect_all_slots();
	}

	TextureId ScriptMouseCommand::getCursorId() const
	{
		return mouse->getIcon();
	}

	void ScriptMouseCommand::onMouseHover(const UIEvent& uiEvent)
	{
		mouse->update(uiEvent);
	}

	void ScriptMouseCommand::onMouseIdle(const UIEvent& uiEvent)
	{
		mouse->update(uiEvent);
	}

	MouseCommand* ScriptMouseCommand::onMouseDown(const UIEvent& uiEvent)
	{
		mouse->update(uiEvent);
		return this;
	}

	MouseCommand* ScriptMouseCommand::onMouseUp(const UIEvent& uiEvent)
	{
		mouse->update(uiEvent);
		return this;
	}

	MouseCommand* ScriptMouseCommand::onPeekKeyDown(const UIEvent& uiEvent)
	{
		mouse->update(uiEvent);
		return this;
	}

	ScriptMouseCommand::ScriptMouseCommand(Workspace* workspace) : MouseCommand(workspace)
	{
		mouse = Creatable<Instance>::create<Mouse>();
		mouse->setCommand(this);
	}

	const Name& ScriptMouseCommand::getName() const
	{
		return Name::declare<sMouse>();
	}

	const char sTeam[] = "Team";

	static Reflection::PropDescriptor<Team, int> prop_Score(
	    "Score", "Data", &Team::getScore, &Team::setScore, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<Team, BrickColor> prop_Color(
	    "TeamColor", "Data", &Team::getTeamColor, &Team::setTeamColor, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<Team, bool> prop_AutoAssignable("AutoAssignable", "Data",
	    &Team::getAutoAssignable, &Team::setAutoAssignable, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<bool, 1> Team::prop_AutoColorCharacters(
	    "AutoColorCharacters", "Data", &Team::autoColorCharacters, Reflection::PropertyDescriptor::STANDARD);

	Team::Team() : score(0), autoAssignable(true), autoColorCharacters(true)
	{
		setName(sTeam);
		color = BrickColor::lego_1;
	}

	bool Team::askSetParent(const Instance* instance) const
	{
		return dynamic_cast<const Teams*>(instance) != 0;
	}

	int Team::getScore() const
	{
		return score;
	}

	// Sets the score and notifies on change.
	void Team::setScore(int newScore)
	{
		if (score != newScore)
		{
			score = newScore;
			raisePropertyChanged(prop_Score);
		}
	}

	BrickColor Team::getTeamColor() const
	{
		return color;
	}

	// Sets the team colour and notifies on change.
	void Team::setTeamColor(BrickColor newColor)
	{
		if (color != newColor)
		{
			color = newColor;
			raisePropertyChanged(prop_Color);
		}
	}

	bool Team::getAutoAssignable() const
	{
		return autoAssignable;
	}

	// Sets whether players are auto-assigned and notifies on change.
	void Team::setAutoAssignable(bool value)
	{
		if (autoAssignable != value)
		{
			autoAssignable = value;
			raisePropertyChanged(prop_AutoAssignable);
		}
	}
}
