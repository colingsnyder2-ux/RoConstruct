// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)

// INFERRED: no native header for FactoryProduct/Instance/Script was provided. The

namespace RBX
{
	extern char* sScript;

	class GlobalSettings
	{
	public:
		class Item
		{
		public:
			Item(); // 0x00409e00, defined elsewhere

			virtual ~Item() {}

			char itemData[0x10 - sizeof(void*)];
		};
	};

	// INFERRED: interface bases occupying the secondary vtable slots (tenth vtable store at +0xc4 requires a ninth interface)
	struct IfaceA
	{
		virtual void a() {}
	};

	struct IfaceB
	{
		virtual void b() {}

		char pad[8];
	};

	struct IfaceC
	{
		virtual void c() {}
	};

	struct IfaceD
	{
		virtual void d() {}

		char pad[0x20 - sizeof(void*)];
	};

	struct IfaceE
	{
		virtual void e() {}

		char pad[0x20 - sizeof(void*)];
	};

	struct IfaceF
	{
		virtual void f() {}

		char pad[0x20 - sizeof(void*)];
	};

	struct IfaceG
	{
		virtual void g() {}

		char pad[0x20 - sizeof(void*)];
	};

	struct IfaceH
	{
		virtual void h() {}

		char pad[0x20 - sizeof(void*)];
	};

	struct IfaceI
	{
		virtual void i() {}
	};

	class Instance : public GlobalSettings::Item,
	                 public IfaceA,
	                 public IfaceB,
	                 public IfaceC,
	                 public IfaceD,
	                 public IfaceE,
	                 public IfaceF,
	                 public IfaceG,
	                 public IfaceH,
	                 public IfaceI
	{
	public:
		Instance();
		virtual ~Instance();
	};

	class Script : public Instance
	{
	};

	template<class Product, class Base, char** Name>
	class FactoryProduct : public Base
	{
	protected:
		FactoryProduct();
	};

	template<class Product, class Base, char** Name>
	FactoryProduct<Product, Base, Name>::FactoryProduct() : Base()
	{
	}

	// Explicit instantiation emits the target constructor.
	template class FactoryProduct<Script, Instance, &sScript>;

} // namespace RBX
