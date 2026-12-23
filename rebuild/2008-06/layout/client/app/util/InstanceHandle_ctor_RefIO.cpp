// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
inline void* operator new(unsigned, void* p)
{
	return p;
}

namespace RBX
{
	class Instance;

	struct InstanceHandle
	{
		char d[8];
		InstanceHandle(Instance*);
	};

	struct Local_RefIO_Handle
	{
		char d[8];
		Local_RefIO_Handle(Instance* i);
	};

	Local_RefIO_Handle::Local_RefIO_Handle(Instance* i)
	{
		new (this) InstanceHandle(i);
	}
}
