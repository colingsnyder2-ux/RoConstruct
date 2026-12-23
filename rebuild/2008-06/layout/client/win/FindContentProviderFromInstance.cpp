// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
namespace RBX
{
	class ContentProvider;

	class Instance
	{
	public:
		virtual ~Instance();
		char pad[0x100];
		Instance* next;
	};

	class ServiceProvider : public Instance
	{
	public:
		template<class T>
		T* find() const;
	};

	template<>
	ContentProvider* ServiceProvider::find<ContentProvider>() const;
}

RBX::ServiceProvider* func_00465210(RBX::Instance* p)
{
	while (p)
	{
		if (RBX::ServiceProvider* q = dynamic_cast<RBX::ServiceProvider*>(p))
			return (RBX::ServiceProvider*)q->find<RBX::ContentProvider>();
		p = p->next;
	}
	return 0;
}
