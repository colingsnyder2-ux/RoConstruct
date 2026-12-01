// INFERRED: 0x0069fd32 is a linker import thunk (jmp [IAT]) for the rgmain.dll export.
// A tail call through a dllimport member with the same thiscall signature
// compiles to the same 6-byte "jmp dword ptr [__imp_...]".
namespace Ogre
{
	class GpuProgramParameters
	{
	public:
		class AutoConstantEntry;
	};

	// INFERRED: stand-in for the imported rgmain implementation (same signature).
	struct RenderableImport
	{
		__declspec(dllimport) void _updateCustomGpuParameter(const GpuProgramParameters::AutoConstantEntry& constantEntry, GpuProgramParameters* params) const;
	};

	class Renderable
	{
	public:
		virtual void _updateCustomGpuParameter(const GpuProgramParameters::AutoConstantEntry& constantEntry, GpuProgramParameters* params) const;
	};

	void Renderable::_updateCustomGpuParameter(const GpuProgramParameters::AutoConstantEntry& constantEntry, GpuProgramParameters* params) const
	{
		reinterpret_cast<const RenderableImport*>(this)->_updateCustomGpuParameter(constantEntry, params);
	}
}

// INFERRED: the target at 0x0069fed6 is a bare import thunk (jmp dword ptr [0x804294]) that
// forwards Ogre::SceneNode::isInSceneGraph to the implementation imported from the Ogre DLL.
// No headers were available, so a minimal SceneNode is declared here. The body tail-calls a
// dllimport __thiscall member (on a stand-in class), which makes the compiler emit
// "jmp dword ptr [__imp_...]" with ecx passed through untouched.

namespace Ogre
{
	// INFERRED: stand-in for the imported implementation; only the IAT jump matters.
	struct ImportedSceneNode
	{
		__declspec(dllimport) bool isInSceneGraphImpl(void) const;
	};

	class SceneNode
	{
	public:
		virtual bool isInSceneGraph(void) const;
	};

	bool SceneNode::isInSceneGraph(void) const
	{
		return reinterpret_cast<const ImportedSceneNode*>(this)->isInSceneGraphImpl();
	}
}

// INFERRED: no class header was available. The target is a compiler-generated
// adjustor thunk (this -= 16, then jump to the real vector deleting destructor).
// To make MSVC emit it, SoundServiceStatsItem needs a secondary polymorphic base
// at offset 16 whose virtual destructor it overrides. The layout below is a guess.

struct SoundStatsPrimaryBase {
    virtual ~SoundStatsPrimaryBase() {}
    int pad[3]; // INFERRED: fills the primary base to 16 bytes so the second base sits at +16
};

struct SoundStatsSecondaryBase {
    virtual ~SoundStatsSecondaryBase() {}
};

class SoundServiceStatsItem : public SoundStatsPrimaryBase, public SoundStatsSecondaryBase {
public:
    SoundServiceStatsItem();
    virtual ~SoundServiceStatsItem();
    int value; // INFERRED
};

// Out-of-line definitions force the vtable and the destructor thunks to be emitted.
SoundServiceStatsItem::SoundServiceStatsItem()
    : value(0)
{
}

SoundServiceStatsItem::~SoundServiceStatsItem()
{
}
