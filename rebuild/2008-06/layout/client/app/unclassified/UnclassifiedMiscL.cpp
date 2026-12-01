// INFERRED: This function is a thunk that jumps through a function pointer table.
// The disassembly shows: jmp dword ptr [0x804168]
// This is a typical pattern for virtual function implementations that are redirected
// through a table, possibly for DLL boundary crossing or dynamic dispatch.

extern "C" void (__thiscall *g_00804168)(const void*);

namespace Ogre
{
    class Node
    {
    protected:
        virtual void _updateFromParent() const;
    };
}

void Ogre::Node::_updateFromParent() const
{
    // INFERRED: Call through the function pointer stored in the global table
    g_00804168(this);
}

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
