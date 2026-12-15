// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /D_MBCS
// 0045f730 Creatable<Instance>::create<Stats::Item,const char*> (125 B). STOPGAP: unit-local Item/Result stubs from the server-exact mined analog;
// operator new is the CRT import (dllimport) so this object defines NO operator new. Externals: Item::Item(const char*) 0045f340, Result ctor 0045c0f0.
// from server: 100% by king_originala
#define Empty Empty_0045f730
#define Item Item_0045f730
#define Result Result_0045f730
#define f create_StatsItem_0045f730
extern "C" __declspec(dllimport) void* __cdecl newimp(unsigned int);
#pragma comment(linker, "/alternatename:__imp__newimp=__imp_??2@YAPAXI@Z")

struct Empty
{
    unsigned int value;
};

struct Item
{
    unsigned char storage[0x178];
    Item(const char* name);
    static void* operator new(unsigned int size) { return newimp(size); }
    static void operator delete(void*) {}
};

struct Result
{
    Item* object;
    void* control;

    Result(Item* p, Empty tag);
};

Result f(const char* name)
{
    Empty tag = {0};
    *(volatile unsigned char*)&tag = 0;
    return Result(new Item(name), tag);
}
