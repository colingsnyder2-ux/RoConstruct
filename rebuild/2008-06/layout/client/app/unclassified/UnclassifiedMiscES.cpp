// INFERRED: the target is only an import thunk (jmp [__imp_...]) into rgmain's
// Ogre::MovableObject::_notifyManager. Reproduce it as a tail call through a
// dllimport thiscall member with identical signature, which /O2 turns into a jmp.

namespace Ogre {

class SceneManager;

struct NotifyManagerImport
{
    __declspec(dllimport) void notifyManagerImpl(SceneManager* man);
};

class MovableObject
{
public:
    virtual void _notifyManager(SceneManager* man);

protected:
    SceneManager* mManager;
};

void MovableObject::_notifyManager(SceneManager* man)
{
    reinterpret_cast<NotifyManagerImport*>(this)->notifyManagerImpl(man);
}

} // namespace Ogre

#include <vector>

namespace Ogre
{
    class Light;

    class Node
    {
    public:
        virtual const std::vector<Light*>& getLights() const;
    };

    // INFERRED: This is a thunk/import that jumps to the actual implementation
    // The disassembly shows jmp dword ptr [0x80414c] which is an import table entry
    extern "C" const std::vector<Light*>& (__thiscall *g_0080414c)(const Node*);

    const std::vector<Light*>& Node::getLights() const
    {
        // INFERRED: Call through the import table pointer
        return g_0080414c(this);
    }
}

// INFERRED: no class header was provided. Instead of hand-writing the thunk, I model the
// layout that makes the compiler emit it: Player has a primary base of 0x14 bytes
// (vptr + 16 bytes) and a second polymorphic base at offset 0x14 with a virtual destructor.
// Player's destructor overrides the second base's, so the compiler generates the
// `vector deleting destructor'`adjustor{20}' thunk (sub ecx,0x14 ; jmp primary) in the vtable.
namespace RBX {
namespace Network {

// INFERRED: placeholder for whatever the real first base is; 4-byte vptr + 16 bytes = 0x14
struct PlayerBase0 {
    virtual ~PlayerBase0();
    char pad[16];
};

// INFERRED: placeholder for the real second base (at offset 0x14) with a virtual destructor
struct PlayerBase1 {
    virtual ~PlayerBase1();
};

class Player : public PlayerBase0, public PlayerBase1 {
public:
    Player();
    virtual ~Player();
};

// Defining the constructor forces the vtable (and its adjustor thunks) to be emitted here.
Player::Player()
{
}

} // namespace Network
} // namespace RBX
