// 0069fe6a is a linker import thunk (jmp [0x804228]) to rgmain.dll's
// ?getListener@Node@Ogre@@UBEPAVListener@12@XZ. It is not Roblox source code.
// INFERRED: a tail call through a dllimport function with the same register
// convention (ecx = this) compiles to `jmp dword ptr [__imp_...]`, which
// reproduces the thunk bytes.
// INFERRED: the layout below is a placeholder, not the Ogre 1.4.5 layout.
namespace Ogre
{
	class Node
	{
	public:
		class Listener;
		virtual Listener* getListener(void) const;
	protected:
		Listener* mListener;
	};

	extern "C" __declspec(dllimport) Node::Listener* __fastcall rgmain_Node_getListener(const Node* self);

	Node::Listener* Node::getListener(void) const
	{
		return rgmain_Node_getListener(this);
	}
}

// INFERRED: no headers were provided for this class. The target is a compiler-generated
// `vector deleting destructor'`adjustor{16}' thunk (sub ecx,16 ; jmp real vdtor).
// It cannot be written by hand, so this declares a layout whose virtual destructor
// overrides a secondary-base virtual destructor at offset 16, and the compiler then
// emits the thunk itself. The base names and sizes are guesses.

namespace RBX {

namespace Network {
    // Mangled as ?sPlayer@Network@RBX@@3PADA, i.e. a plain char*.
    extern char* sPlayer;
}

// INFERRED: primary base, 16 bytes (vptr + 3 dwords)
class Instance {
public:
    int pad0, pad1, pad2;
    Instance() : pad0(0), pad1(0), pad2(0) {}
    virtual ~Instance() {}
    virtual void instanceVirtual() {}
};

// INFERRED: secondary base at offset 16 with its own virtual destructor
class SecondaryBase {
public:
    SecondaryBase() {}
    virtual ~SecondaryBase() {}
    virtual void secondaryVirtual() {}
};

namespace Network {
    class Player : public Instance, public SecondaryBase {
    public:
        Player() {}
        virtual ~Player() {}
    };
}

// INFERRED: the third template parameter is a pointer to the name variable (char**),
// matching the $1?sPlayer@23@3PADA mangling.
template<class T, class Base, char** name>
class FactoryProduct : public T {
public:
    FactoryProduct() {}
protected:
    virtual ~FactoryProduct() {}
};

// Explicit instantiation emits the vtable and the adjustor{16} thunk at 0x00492850.
template class FactoryProduct<Network::Player, Instance, &Network::sPlayer>;

} // namespace RBX

#include "reflection/property.h"

namespace RBX {
namespace Reflection {
void RefPropertyDescriptor::setVariant(RBX::Reflection::DescribedBase* instance, const RBX::Reflection::Value& value) const
{
	boost::shared_ptr<RBX::Reflection::DescribedBase> ref = value.get<boost::shared_ptr<RBX::Reflection::DescribedBase> >();
	setRefValue(instance, ref.get());
}
}
}

// INFERRED: 0x0069fd0e is a linker import thunk (jmp [IAT]) into rgmain.dll, not compiled code.
// INFERRED: no class header was provided, so this declares a minimal Ogre::Renderable.
// The body tail-calls a dllimport symbol so /O2 emits "jmp dword ptr [__imp_...]".
// The real thunk comes from linking against rgmain's import library.
namespace Ogre
{
	class Renderable;
}

// INFERRED: stands in for the rgmain.dll export. A one-argument __fastcall passes `this` in ecx, as __thiscall does.
extern "C" __declspec(dllimport) unsigned short __fastcall rgmain_getNumWorldTransforms(const Ogre::Renderable* self);

namespace Ogre
{
	class Renderable
	{
	public:
		virtual unsigned short getNumWorldTransforms(void) const;
	};

	unsigned short Renderable::getNumWorldTransforms(void) const
	{
		return rgmain_getNumWorldTransforms(this);
	}
}
