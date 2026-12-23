// =============================================================================
// FactoryProduct_Script_ctor.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/FactoryProduct_Script_ctor.cpp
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

// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.

// INFERRED: no native header for FactoryProduct/Instance/Script was provided. The

namespace RBX
{

	extern char* sScript;

	class GlobalSettings {
	public:
		class Item {
		public:
			Item(); // 0x00409e00, defined elsewhere
			virtual ~Item() {}
			char itemData[0x10 - sizeof(void*)];
		};
	};

	// INFERRED: interface bases occupying the secondary vtable slots (tenth vtable store at +0xc4 requires a ninth interface)
	struct IfaceA { virtual void a() {} };
	struct IfaceB { virtual void b() {} char pad[8]; };
	struct IfaceC { virtual void c() {} };
	struct IfaceD { virtual void d() {} char pad[0x20 - sizeof(void*)]; };
	struct IfaceE { virtual void e() {} char pad[0x20 - sizeof(void*)]; };
	struct IfaceF { virtual void f() {} char pad[0x20 - sizeof(void*)]; };
	struct IfaceG { virtual void g() {} char pad[0x20 - sizeof(void*)]; };
	struct IfaceH { virtual void h() {} char pad[0x20 - sizeof(void*)]; };
	struct IfaceI { virtual void i() {} };

	class Instance : public GlobalSettings::Item,
	public IfaceA, public IfaceB, public IfaceC, public IfaceD,
	public IfaceE, public IfaceF, public IfaceG, public IfaceH, public IfaceI {
	public:
		Instance();
		virtual ~Instance();
	};

	class Script : public Instance {
	};

	template<class Product, class Base, char** Name>
	class FactoryProduct : public Base {
	protected:
		FactoryProduct();
	};

	template<class Product, class Base, char** Name>
	FactoryProduct<Product, Base, Name>::FactoryProduct()
		: Base()
	{
	}

	// Explicit instantiation emits the target constructor.
	template class FactoryProduct<Script, Instance, &sScript>;

} // namespace RBX
