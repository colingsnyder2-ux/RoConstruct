// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
// 2008-06 native defs for callees that /alternatename bound to a wrong-ABI or wrong-body function (alias-audit "abi" rows).
// Inactive. Each body is read from the original at the address named; no donor/analog names are reused.

// 004b3dd0 calls 005a8200 (thiscall, ret 8): [ecx] = a; [ecx+4] = b. The alias to Guid::assign (005a83b0, 140 bytes) was wrong.
// INFERRED: the owner is a Guid::Data-like pair at this+8 of the BoundFuncDesc; only the two stores are observable.
struct Key {
	unsigned int first;
	unsigned int second;
	void Set(int, int);
};
void Key::Set(int a, int b)
{
	first = a;
	second = b;
}

// 005b03b0 (ScriptContext::execute) binds two no-op callbacks: 00416690 (xor eax,eax; ret) and 0047d410 (ret).
// INFERRED names noArguments/noResults from the existing 005b03b0 unit; bodies are exactly the original bytes' behavior.
unsigned int noArguments() { return 0; }
void noResults() {}

// 0055db60 (called from 0055e270): ctor taking (first, second, boost::function-like by value). It stores the table at +0 and
// clones the stored functor into +8 through table->manage(src, dst, 0); the by-value parameter is destroyed on exit
// (manage(data, data, 1)). The two leading pointers are unused by the body.
// The alias to ??0S@@QAE@UArgument@@@Z bound this to 004af9d0 (a 0x14-byte-pop ctor), a collision of analog names.
struct Table {
	void (__cdecl* manage)(const void*, void*, int);
};
struct Function {
	Table* table;
	unsigned char padding[4];
	unsigned char data[24];
	Function(const Function&);
	~Function();
};
inline Function::Function(const Function& other) : table(0)
{
	if (other.table) {
		table = other.table;
		other.table->manage(other.data, data, 0);
	}
}
inline Function::~Function()
{
	if (table) {
		void (__cdecl* manage)(const void*, void*, int) = table->manage;
		if (manage)
			manage(data, data, 1);
	}
}
struct Base {
	Table* table;
	unsigned char padding[4];
	unsigned char data[24];
	Base(void*, void*, Function);
};
Base::Base(void*, void*, Function function) : table(0)
{
	if (function.table) {
		table = function.table;
		function.table->manage(function.data, data, 0);
	}
}
