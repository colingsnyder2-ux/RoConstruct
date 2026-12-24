// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <string>
struct String;
typedef void(__thiscall* DestroyStringFunction)(String*);

// __fastcall(ecx=this, edx unused) has the same register/stack contract as a one-argument __thiscall with no stack args
static void __fastcall destroyStringImpl(String* s, int)
{
	reinterpret_cast<std::string*>(s)->~basic_string();
}

DestroyStringFunction destroyString = (DestroyStringFunction)destroyStringImpl;
