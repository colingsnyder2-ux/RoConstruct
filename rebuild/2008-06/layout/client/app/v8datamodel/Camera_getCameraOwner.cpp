// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
namespace RBX
{
	class ICameraOwner
	{
	public:
		virtual void f();
	};

	class Instance
	{
	public:
		virtual void g();
		char pad[0x100];
		Instance* parent;
	};

	class Camera : public Instance
	{
	public:
		ICameraOwner* getCameraOwner();
	};

	ICameraOwner* Camera::getCameraOwner()
	{
		for (Instance* p = parent; p; p = p->parent)
		{
			ICameraOwner* o = dynamic_cast<ICameraOwner*>(p);
			if (o)
				return o;
		}
		return 0;
	}
}

// native-flags: /O2 /GS- /EHsc /MD
// native-profile: vendor
