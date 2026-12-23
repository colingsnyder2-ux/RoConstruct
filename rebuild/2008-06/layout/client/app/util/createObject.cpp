// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
extern "C" void* (__cdecl *_imp__malloc)(unsigned int);
extern "C" void __cdecl free(void*);

struct Object {
    char storage[0x178];

    Object(unsigned int);
    static void* operator new(unsigned int n) { return _imp__malloc(n); }
    static void operator delete(void* p) { free(p); }
};

struct Empty {};

struct Result {
    Object* object;
    void* control;

    Result(Object*, Empty = Empty());
    ~Result();
};

Result create(unsigned int argument)
{
    return Result(new Object(argument));
}
// native-flags: /O2 /GS- /EHsc /MD
// native-profile: vendor
