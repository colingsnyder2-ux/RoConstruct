// =============================================================================
// LocalBackpack_removeBackpackItem.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/LocalBackpack_removeBackpackItem.cpp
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

extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo();

namespace RBX
{
	class Instance;
}

namespace boost
{
	template<class T> class shared_ptr {
	public:
		T* px;
		void* pn;
		void reset();
	};
}

namespace RBX
{
	class BackpackItem;

	class Instance {
	public:
		char padding0[0x108];
		struct ChildrenVec {
			char padding[0x0C];
			boost::shared_ptr<Instance>* first;
			boost::shared_ptr<Instance>* last;
		};
		ChildrenVec* children;
		unsigned numChildren() const;
		void setParent(Instance* parent);
	};

	class LocalBackpackItem : public Instance {
	public:
		char padding1[0x148 - 0x10C];
		BackpackItem* key;
	};

	class LocalBackpack : public Instance {
	public:
		char padding1[0x1A0 - 0x10C];
		boost::shared_ptr<Instance> selected;
		unsigned index;
	private:
		void removeBackpackItem(BackpackItem* item);
	};

	void LocalBackpack::removeBackpackItem(BackpackItem* key)
	{
		do {
			for (unsigned i = 0; i < numChildren(); ++i) {
				ChildrenVec* list = children;
				if (i >= static_cast<unsigned>(list->last - list->first))
					_invalid_parameter_noinfo();

				LocalBackpackItem* item = static_cast<LocalBackpackItem*>(list->first[i].px);
				if (item->key == key) {
					index = i;
					item->setParent(0);
					if (static_cast<void*>(key) == static_cast<void*>(selected.px))
						selected.reset();
					return;
				}
			}
		} while (0);
	}
}
