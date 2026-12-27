// LocalBackpackItems.cpp
// Removes an item from the local player's backpack display.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo();

namespace boost
{
	template<class T>
	class shared_ptr
	{
	public:
		T* px;
		void* pn;
		void reset();
	};
}

namespace RBX
{
	class BackpackItem;

	class Instance
	{
	public:
		char padding0[0x108];

		struct ChildrenVec
		{
			char padding[0x0C];
			boost::shared_ptr<Instance>* first;
			boost::shared_ptr<Instance>* last;
		};

		ChildrenVec* children;
		unsigned numChildren() const;
		void setParent(Instance* parent);
	};

	class LocalBackpackItem : public Instance
	{
	public:
		char padding1[0x148 - 0x10C];
		BackpackItem* key;
	};

	class LocalBackpack : public Instance
	{
	public:
		char padding1[0x1A0 - 0x10C];
		boost::shared_ptr<Instance> selected;
		unsigned index;

	private:
		void removeBackpackItem(BackpackItem* item);
	};

	// Detaches the child entry for an item and clears the selection if it was selected.
	void LocalBackpack::removeBackpackItem(BackpackItem* key)
	{
		do
		{
			for (unsigned i = 0; i < numChildren(); ++i)
			{
				ChildrenVec* list = children;
				if (i >= static_cast<unsigned>(list->last - list->first))
					_invalid_parameter_noinfo();

				LocalBackpackItem* item = static_cast<LocalBackpackItem*>(list->first[i].px);
				if (item->key == key)
				{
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

// native-flags: /O2 /GS- /EHsc /MD
// native-profile: vendor
