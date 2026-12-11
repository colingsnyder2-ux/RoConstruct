// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
__declspec(dllimport) void* __cdecl operator new(unsigned int, int, const char*, int);
__declspec(dllimport) void __cdecl operator delete(void*, int, const char*, int);
struct Mgr;
struct Key { };
struct Obj { Obj(Mgr* m); __declspec(dllimport) const Key* getKey() const; char d[0x240]; };
struct Map { Obj** at(const Key* k); };
struct Mgr {
    char pad[0x88];
    Map map;
    Obj* create();
};
Obj* Mgr::create()
{
    Obj* o = new(0, (const char*)0, 0) Obj(this);
    *map.at(o->getKey()) = o;
    return o;
}
