// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /D_XTP_STATICLINK /D_XTPLIB_NOAUTOLINK /fp:fast /I{headers}-parent
// PARKED: 97.72; x87 order of the four +/-0.5 sums differs (orig computes x+.5,y+.5 first); tried decl swap + operator forms
// 00493da0 public: __thiscall RBX::Network::Player::Player(void) as its own unit (from NetworkPlayer.cpp), no afx prelude; body identical to the source unit. hand-written (needs kAdministrator2008)
#include "Network/Player.h"
#include "Network/Players.h"
#include "v8datamodel/ModelInstance.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/Camera.h"
#include "v8datamodel/TimerService.h"
#include "humanoid/Humanoid2008.h"
#include "v8tree/Service.h"
#include "security/SecurityContext.h"
#include "reflection/signal.h"
#include <G3D/System.h>
#include <G3D/Vector2.h>
using namespace RBX;
using namespace RBX::Network;
static const Security::Permissions kAdministrator2008 = static_cast<Security::Permissions>(3);

namespace RBX
{
namespace Network
{
		inline void Player::setName(const std::string& value)
		{
			Security::Context::current().requirePermission(kAdministrator2008, "set a Player's name");
			Instance::setName(value);
		}
		Player::Player()
			: teamColor(BrickColor::lego_1),
			  neutral(true),
			  under13(false),
			  superSafeChat(false),
			  userId(0),
			  lastActivityTime(0.0)
		{
			Security::Context::current().requirePermission(kAdministrator2008, "create a Player");
			setName(sPlayer);

			// 00493da0 converts Vector2::zero() +/- 0.5 to the six DPHYS regions (Vector2int16(const Vector2&)
			// 005122d0, each through its own stack temporary). Open: the x87 order of the four sums differs.
			const G3D::Vector2& center = G3D::Vector2::zero();
			G3D::Vector2 low = center - G3D::Vector2(0.5f, 0.5f);
			G3D::Vector2 high = center + G3D::Vector2(0.5f, 0.5f);
			{ G3D::Vector2int16 region(low); serverRequestLow = region; }
			{ G3D::Vector2int16 region(high); serverRequestHigh = region; }
			{ G3D::Vector2int16 region(low); serverDemandLow = region; }
			{ G3D::Vector2int16 region(high); serverDemandHigh = region; }
			{ G3D::Vector2int16 region(low); clientSimulateLow = region; }
			{ G3D::Vector2int16 region(high); clientSimulateHigh = region; }
		}
}
}

