// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// INFERRED: the owner is a Guid::Data-like pair at this+8 of the BoundFuncDesc; only the two stores are observable.
struct Key
{
	unsigned int first;
	unsigned int second;
	void Set(int, int);
};

void Key::Set(int a, int b)
{
	first = a;
	second = b;
}

// INFERRED names noArguments/noResults from the existing 005b03b0 unit; bodies are exactly the original bytes' behavior.
unsigned int noArguments()
{
	return 0;
}

void noResults() {}

struct Table
{
	void(__cdecl* manage)(const void*, void*, int);
};

struct Function
{
	Table* table;
	unsigned char padding[4];
	unsigned char data[24];
	Function(const Function&);
	~Function();
};

inline Function::Function(const Function& other) : table(0)
{
	if (other.table)
	{
		table = other.table;
		other.table->manage(other.data, data, 0);
	}
}

inline Function::~Function()
{
	if (table)
	{
		void(__cdecl * manage)(const void*, void*, int) = table->manage;
		if (manage)
			manage(data, data, 1);
	}
}

struct Base
{
	Table* table;
	unsigned char padding[4];
	unsigned char data[24];
	Base(void*, void*, Function);
};

Base::Base(void*, void*, Function function) : table(0)
{
	if (function.table)
	{
		table = function.table;
		function.table->manage(function.data, data, 0);
	}
}
