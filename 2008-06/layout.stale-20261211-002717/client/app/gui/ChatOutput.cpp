// 2008-06 native RBX::ChatOutput::render2d (0064fe90) and ChatOutput::ParseCommand (00650660), rows of the ChatOutput
// unit 0064fb60..00651000 (inactive). Class in the read-only native gui/ChatOutput.h: fifo std::deque<ChatLine*> +0x174
// (offset +0x18c, size +0x190), time +0x194; ChatLine user +0x0c, message +0x28, profane +0x48.
//   render2d: getMyRect 00573310; font size 12.0 (double 0084bbf0); Adorn::get2DStringBounds (slot 0x30) and
//     drawFont2D (slot 0x34, XALIGN_LEFT / YALIGN_TOP / PROPORTIONAL_SPACING); separator "; " 00820f94; minimum
//     width 20.0f 008222f0, padding 4.0f 00826e6c, 2.0f 0081c434, line step 14.0f 0084bbe8; Rect2D::xyxy 004f35d0,
//     translucentBackdrop 00573290, Color3::white 00514a60 / red 005148b0 (folded with Vector3::unitX), Color4::clear
//     007baf10. The deque is indexed through operator[] (checked iterator deref 00436420) for each use.
//   ParseCommand: boost::char_separator(" -_/,") 0084bbfc over chat.message; parts std::vector<std::string>; empty
//     -> false; to_lower(parts[0]) with std::locale() (0064fd00); parts[0] == "sc" 0084bbf8; SafeChat::singleton
//     00658880, getMessage 006584e0 (vector by value), new ChatLine (0x4c) 00650560 with time + 60, push_back.
#include "gui/ChatOutput.h"
#include "v8datamodel/SafeChat.h"
#include <boost/tokenizer.hpp>
#include <boost/algorithm/string/case_conv.hpp>
#include <algorithm>

namespace RBX
{
	// 0064fe90 (exact, batch 24). The backdrop is an RBX::Rect built from two named corner Vector2s (evaluated low
	// first: the target x87 computes position.x - 2 and position.y + 1 before the high corner) and passed through the
	// inline Rect::toRect2D -> Rect2D::xyxy(low, high) 004f35d0, which is why the corners sit adjacent at +0xac/+0xb4
	// (the Rect members). lineWidth = width + messageSize.x is its own statement (target: fld width; fst; fadd
	// messageSize.x before position.x is loaded). Same shape as the Aug 2007 analog (rbxgs
	// roc_espeon_aug2007_chat_output_render_low_high_order). Rejected earlier: direct xyxy(Vector2, Vector2) temporaries
	// (1453 B), named low/high passed straight to xyxy (1455 B), Rect(Vector2(..), Vector2(..)) temporaries (1450 B;
	// right-to-left argument evaluation computes the high corner first).
	void ChatOutput::render2d(Adorn* adorn)
	{
		Rect rect = getMyRect();
		G3D::Vector2 position = rect.low;
		position.y -= fifo.size() * 12;

		for (size_t i = 0; i < fifo.size(); ++i)
		{
			std::string user = fifo[i]->user + "; ";
			G3D::Vector2 userSize = adorn->get2DStringBounds(user, 12, Adorn::PROPORTIONAL_SPACING);
			G3D::Vector2 messageSize = adorn->get2DStringBounds(fifo[i]->message, 12, Adorn::PROPORTIONAL_SPACING);
			float width = std::max(userSize.x + 4.0f, 20.0f);
			float lineWidth = width + messageSize.x;

			G3D::Vector2 low(position.x - 2.0f, position.y + 1.0f);
			G3D::Vector2 high(position.x + lineWidth + 2.0f, position.y + userSize.y - 1.0f);
			Rect backdrop(low, high);
			adorn->rect2d(backdrop.toRect2D(), GuiItem::translucentBackdrop());

			G3D::Color3 messageColor = G3D::Color3::white();
			if (fifo[i]->profane)
				messageColor = G3D::Color3::red();

			adorn->drawFont2D(user, position, 12, G3D::Color4(fifo[i]->userColor, 1.0f), G3D::Color4::clear(),
							  Adorn::XALIGN_LEFT, Adorn::YALIGN_TOP, Adorn::PROPORTIONAL_SPACING);
			adorn->drawFont2D(fifo[i]->message, G3D::Vector2(position.x + width, position.y), 12,
							  G3D::Color4(messageColor, 1.0f), G3D::Color4::clear(), Adorn::XALIGN_LEFT, Adorn::YALIGN_TOP,
							  Adorn::PROPORTIONAL_SPACING);

			position.y += 14.0f;
		}
	}

	// 00650660
	bool ChatOutput::ParseCommand(Network::ChatMessage chat)
	{
		std::vector<std::string> parts;
		boost::char_separator<char> separator(" -_/,");
		boost::tokenizer<boost::char_separator<char> > tokens(chat.message, separator);
		for (boost::tokenizer<boost::char_separator<char> >::iterator it = tokens.begin(); it != tokens.end(); ++it)
			parts.push_back(*it);

		if (parts.size() == 0)
			return false;

		boost::algorithm::to_lower(parts[0]);
		if (parts[0] == "sc")
		{
			std::string message = SafeChat::singleton().getMessage(parts);
			ChatLine* line = new ChatLine(chat.source.get(), message, time + 60.0f);
			fifo.push_back(line);
			return true;
		}

		return false;
	}
}

// 2008-06 native RBX::ChatOutput unit (inactive): 0064fb60..00651000.
// Layout and addresses in native-headers/gui/ChatOutput.h; verified by tests/record_native_hud.py.

namespace RBX
{
	ChatOutput::ChatOutput()
		: runService(NULL),
		  players(NULL),
		  time(0.0f)
	{
	}

	void ChatOutput::removeOldest()
	{
		ChatLine* line = fifo.front();
		fifo.pop_front();
		delete line;
	}

	bool ChatOutput::frontIsOld()
	{
		if (fifo.empty())
			return false;
		ChatLine* line = fifo.front();
		return line->dieTime < time;
	}

	void ChatOutput::onEvent(const RunService*, Heartbeat event)
	{
		time += event.step;
		while (frontIsOld())
			removeOldest();
	}

	ChatOutput::~ChatOutput()
	{
		while (!fifo.empty())
			removeOldest();
	}

	void ChatOutput::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
	{
		Notifier<RunService, Heartbeat>::disconnect(runService, this);
		Notifier<Network::Players, Network::ChatMessage>::disconnect(players, this);

		runService = ServiceProvider::create<RunService>(newProvider);
		players = ServiceProvider::create<Network::Players>(newProvider);

		Notifier<RunService, Heartbeat>::connect(runService, this);
		Notifier<Network::Players, Network::ChatMessage>::connect(players, this);
	}
}

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class std::_Container_base_aux_alloc_real<std::allocator<RBX::ChatLine *> >;
template class std::_Deque_const_iterator<RBX::ChatLine *,std::allocator<RBX::ChatLine *>,1>;
template class std::_Deque_iterator<RBX::ChatLine *,std::allocator<RBX::ChatLine *>,1>;
template class std::_Vector_const_iterator<RBX::Listener<RBX::Network::Players,RBX::Network::ChatMessage> *,std::allocator<RBX::Listener<RBX::Network::Players,RBX::Network::ChatMessage> *> >;
template class std::_Vector_const_iterator<RBX::Listener<RBX::RunService,RBX::Heartbeat> *,std::allocator<RBX::Listener<RBX::RunService,RBX::Heartbeat> *> >;
template class std::_Vector_iterator<RBX::Listener<RBX::Network::Players,RBX::Network::ChatMessage> *,std::allocator<RBX::Listener<RBX::Network::Players,RBX::Network::ChatMessage> *> >;
template class std::_Vector_iterator<RBX::Listener<RBX::RunService,RBX::Heartbeat> *,std::allocator<RBX::Listener<RBX::RunService,RBX::Heartbeat> *> >;
template class std::deque<RBX::ChatLine *,std::allocator<RBX::ChatLine *> >;
template class std::vector<RBX::Listener<RBX::Network::Players,RBX::Network::ChatMessage> *,std::allocator<RBX::Listener<RBX::Network::Players,RBX::Network::ChatMessage> *> >;

#include "v8datamodel/GameSettings.h"
#include "v8datamodel/Teams.h"
#include "v8datamodel/Team.h"
#include "util/Color.h"

namespace RBX {
unsigned int stringHash(const std::string&);
}
namespace RBX {
ChatLine::ChatLine(Network::Player* player, const std::string& text, float expiry)
		: message(text), dieTime(expiry), profane(false)
	{
		user = player->getName();
		Teams* teams = ServiceProvider::find<Teams>(player);
		if (teams && teams->isTeamGame()) {
			if (!player->getNeutral()) {
				Team* team = teams->getTeamFromPlayer(player);
				userColor = team ? team->getTeamColor().color3() : G3D::Color3::black();
			} else
				userColor = G3D::Color3::white();
		} else
			userColor = Color::colorFromIndex8(stringHash(user) % 8);
	}
}

namespace RBX {
void ChatOutput::onEvent(const Network::Players*, Network::ChatMessage event)
	{
		while (fifo.size() > GameSettings::singleton().chatScrollLength)
			removeOldest();
		if (event.message.size() > 0 && event.message[0] == '/' && ParseCommand(event) == true)
			return;
		Network::Player* localPlayer = players->getLocalPlayer();
		if (localPlayer && localPlayer->getSuperSafeChat())
			return;
		bool profane = filter.ContainsProfanity(event.message);
		if (localPlayer && event.source.get() != localPlayer && profane)
			return;
		ChatLine* line = new ChatLine(event.source.get(), event.message, time + 60.0f);
		line->profane = false;
		fifo.push_back(line);
	}
}

// 2008-06 native RBX::ChatLine constructor and ChatOutput::onEvent(ChatMessage), the ChatOutput half of the HUD unit in
// the application range 00650000..00654000 (inactive). Verified by tests/record_native_app_unit650.py (receipt
// app-unit650-working.json); needs /fp:fast like the owner's native-classes/ChatOutput.cpp.
//
// The classes are declared in the read-only native gui/ChatOutput.h (owner: ScoreHud / ChatOutput); the player-name
// hash stringHash 00669f60 is declared in the read-only native gui/ScoreHud.h.
//   ChatLine(Player*, const std::string&, float) 00650560: user (+0x0c) is default-constructed (std::string() import),
//     message (+0x28) copied, dieTime (+0x44), profane (+0x48) = false, then user = player->getName() (assign import
//     on Player +0x110); the colour comes from ServiceProvider::find<Teams> 0049ab50, Teams::isTeamGame 005d6070,
//     Player::neutral (+0x17c, read inline), Teams::getTeamFromPlayer 005d5ea0, Team::getTeamColor 00565e40 /
//     BrickColor::color3 005b6270, Color3::black 005149f0 / white 00514a60, or Color::colorFromIndex8 0064f830 of
//     stringHash(user) & 7.
//   ChatOutput::onEvent(const Players*, ChatMessage) 00650cc0 (NATIVE_APPUNIT650_PENDING) (Listener<Players, ChatMessage> slot 0, this = +0x144):
//     removeOldest 0064fd70 while fifo.size() (+0x190) > GameSettings::singleton() 0044bee0 chatScrollLength (+0x134);
//     a message starting with '/' goes to ParseCommand 00650660 first; then players (+0x150) localPlayer (+0x1a0)
//     superSafeChat (+0x1b1), ProfanityFilter::ContainsProfanity 0066a350 on filter (+0x154), new ChatLine (0x4c) with
//     dieTime = time (+0x194) + 60.0f (0083792c), profane = false, fifo.push_back.
#include "gui/ScoreHud.h"
#include "Network/Player.h"
#include "v8tree/Service.h"

namespace RBX
{

#ifdef NATIVE_APPUNIT650_PENDING
	// 00650cc0. The Player.h blocker is gone (inline getSuperSafeChat() reads +0x1b1, as 00650d65 does), and with the
	// guard defined this body is exact in this unit (batch 22 isolated trial). It stays guarded only because
	// native-classes/ChatOutput.cpp already defines the same ChatOutput::onEvent (exact there): one owner per body in a
	// linked set. Drop this copy once the owner confirms ChatOutput.cpp keeps it.
	void ChatOutput::onEvent(const Network::Players*, Network::ChatMessage event)
	{
		while (fifo.size() > (size_t)GameSettings::singleton().chatScrollLength)
			removeOldest();

		if (event.message.size() > 0 && event.message[0] == '/')
		{
			if (ParseCommand(event) == true)   // cmp al, 1 at 00650d50 (not test al, al)
				return;
		}

		Network::Player* localPlayer = players->getLocalPlayer();
		if (localPlayer && localPlayer->getSuperSafeChat())
			return;

		bool profane = filter.ContainsProfanity(event.message);
		if (localPlayer && event.source.get() != localPlayer && profane)
			return;

		ChatLine* line = new ChatLine(event.source.get(), event.message, time + 60.0f);
		line->profane = false;
		fifo.push_back(line);
	}
#endif
}
