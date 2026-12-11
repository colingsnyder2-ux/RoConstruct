// from server: 100% by Xemicl
// roc-lang: cpp
// roc-cl: 30729
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
#include <stdexcept>
#include <string>
namespace FLog { extern unsigned char NetworkInstances; }
namespace RBX {
void FastLogV(int level, const char* fmt, ...);
class ModelInstance;
namespace Network {
class Player;
struct Players { static bool backendProcessing(const Player* context, bool def); };
class Player {
public:
    void setCharacter(ModelInstance* value);
    void removeCharacter();
};
void Player::removeCharacter()
{
    if (!Players::backendProcessing(this, true))
        throw std::runtime_error("RemoveCharacter can only be called by the backend server");
    if (FLog::NetworkInstances)
        FastLogV(FLog::NetworkInstances, "Player:removeCharacter", 0);
    setCharacter(0);
}
}
}
