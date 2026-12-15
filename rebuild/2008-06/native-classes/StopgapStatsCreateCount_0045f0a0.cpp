// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast
// STOPGAP 0045f0a0 createCount helper (125 B): server-exact mined analog src/2008-06/0045f0a0.cpp with unit-local stubs. X7
// from server: 100% by king_originala
#define Object Object_0045f0a0
#define Shared Shared_0045f0a0
#define Tag Tag_0045f0a0
#define create createCount_0045f0a0
extern "C" __declspec(dllimport) void* __cdecl newimp(unsigned int);
#pragma comment(linker, "/alternatename:__imp__newimp=__imp_??2@YAPAXI@Z")
extern "C" void __cdecl free(void*);

struct Object
{
    unsigned char storage[0x178];

    Object(int);
    static void* operator new(unsigned int) throw();
    static void operator delete(void*);
};

__forceinline void* Object::operator new(unsigned int size) throw()
{
    return newimp(size);
}

__forceinline void Object::operator delete(void* memory)
{
    free(memory);
}

struct Shared
{
    Object* object;
    void* control;

    Shared(Object*, int);
};

union Tag
{
    int value;
    unsigned char byte;
};

Shared create(int argument)
{
    volatile Tag tag;
    tag.value = 0;
    tag.byte = 0;
    return Shared(new Object(argument), tag.value);
}
