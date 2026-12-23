// =============================================================================
// PartByLocalCharacter_filterResult.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/PartByLocalCharacter_filterResult.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

namespace RBX
{
	class Instance {
	public:
		char padding[0x104];
		Instance* parent;
		bool isDescendentOf(const Instance* node) const;
	};

	class Primitive;

	class PartInstance : public Instance {
	public:
		char padding2[0x1e8 - 0x108];
		float transparency;
		char padding3[0x1f0 - 0x1ec];
		bool locked;
		char padding4[0x328 - 0x1f1];
		float alphaModifier;
		static PartInstance* fromPrimitive(Primitive* p);
		bool getIsTransparent() const;
	};

	class HitTestFilter {
	public:
		enum Result {
			STOP_TEST = 0,
				IGNORE_PRIM = 1,
				INCLUDE_PRIM = 2
		};
		virtual Result filterResult(const Primitive* testMe) const = 0;
	};

	class PartByLocalCharacter : public HitTestFilter {
	public:
		Instance* character;
		unsigned char padding8[4];
		PartInstance* head;
		virtual Result filterResult(const Primitive* testMe) const;
	};

	class UnlockedPartByLocalCharacter : public PartByLocalCharacter {
	public:
		virtual Result filterResult(const Primitive* testMe) const;
	};

	HitTestFilter::Result PartByLocalCharacter::filterResult(const Primitive* testMe) const
	{
		if (character != 0 && head != 0) {
			Instance* node = PartInstance::fromPrimitive(const_cast<Primitive*>(testMe));
			if (node->isDescendentOf(character))
				return static_cast<HitTestFilter::Result>(static_cast<unsigned char>(head->getIsTransparent()) != 0);
		}
		return INCLUDE_PRIM;
	}

	HitTestFilter::Result UnlockedPartByLocalCharacter::filterResult(const Primitive* testMe) const
	{
		int result = INCLUDE_PRIM;
		if (character && head) {
			PartInstance* instance = PartInstance::fromPrimitive(const_cast<Primitive*>(testMe));
			if (instance->isDescendentOf(character))
				result = (unsigned char)head->getIsTransparent() != 0;
		}

		if (result == INCLUDE_PRIM)
			result = PartInstance::fromPrimitive(const_cast<Primitive*>(testMe))->locked ? STOP_TEST : INCLUDE_PRIM;

		return static_cast<HitTestFilter::Result>(result);
	}

	bool PartInstance::getIsTransparent() const
	{
		return (1.0f - (1.0f - transparency) * alphaModifier) > 0.1f;
	}
}
