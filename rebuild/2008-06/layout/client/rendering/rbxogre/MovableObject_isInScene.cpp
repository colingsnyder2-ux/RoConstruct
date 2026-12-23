// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// INFERRED: the original at 0x0069ffea is only an import thunk (jmp [IAT]) to

namespace Imp
{
	struct MO
	{
		__declspec(dllimport) virtual bool isInScene(void) const;
	};
}

namespace Ogre
{
	class MovableObject
	{
	public:
		virtual bool isInScene(void) const;
	};

	// removed: MovableObject::isInScene comes from the rgmain.dll import.
} // namespace Ogre
