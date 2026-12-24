// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
typedef void(__cdecl* Manager)(const void*, void*, int);

struct Function
{
	Manager* manager;

	union Storage {
		double alignment[3];
		char bytes[24];
	} storage;

	Function(int, int, Function);
	Function(const Function&);
	~Function();
};

struct Result
{
	void* value;
	Function function;

	Result(void*, const Function&);
};

inline Function::Function(const Function& other) : manager(0)
{
	if (other.manager)
	{
		manager = other.manager;
		(*other.manager)(&other.storage, &storage, 0);
	}
}

inline Function::~Function()
{
	if (manager)
	{
		Manager m = *manager;
		if (m)
			m(&storage, &storage, 1);
		manager = 0;
	}
}

inline Result::Result(void* p, const Function& f) : value(p), function(f) {}

Result __cdecl bindCallback(void (*p)(), int a, int b, Function f)
{
	return Result((void*)p, Function(a, b, f));
}

struct Table
{
	void(__cdecl* manage)(void*, void*, int);
};

struct Base
{
	Base(void*, void*, Function);
};

struct S : Base
{
	S(void*, void*, Function);
};

S::S(void* first, void* second, Function function) : Base(first, second, function) {}

// native-flags: /O2 /GS- /EHsc /MD
// native-profile: vendor
