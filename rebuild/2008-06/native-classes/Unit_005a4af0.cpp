// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast /I{headers}/../../../src/2008-06 /I{headers}/../../../tools/rbxgs/Client/App
#define Deleter Deleter_005a4af0
#define Function Function_005a4af0
#define Object Object_005a4af0
#define Result Result_005a4af0
#define Table Table_005a4af0
// STOPGAP local-class-name server-exact unit copy of src/2008-06/005a4af0.cpp for 005a4af0
// from server: 100% by king_originala
extern "C" __declspec(dllimport) void* __cdecl newimp(unsigned int);
#pragma comment(linker, "/alternatename:__imp__newimp=__imp_??2@YAPAXI@Z")
extern "C" void __cdecl free(void*);

struct Function {
    typedef void (__cdecl *Manager)(const void*, void*, int);
    struct Table {
        Manager manage;
    };

    const Table* table;
    unsigned int reserved;
    unsigned char storage[24];

    Function(const Function&);
    ~Function();
};

inline Function::Function(const Function& other) : table(0) {
    if (other.table) {
        table = other.table;
        other.table->manage(other.storage, storage, 0);
    }
}

inline Function::~Function() {
    if (table) {
        Manager manager = table->manage;
        if (manager)
            manager(storage, storage, 1);
    }
}

struct Object {
    unsigned char storage[0x178];

    Object(Function);
    static void* operator new(unsigned int);
    static void operator delete(void*);
};

inline void* Object::operator new(unsigned int size) {
    return newimp(size);
}

inline void Object::operator delete(void* p) {
    free(p);
}

struct Deleter {
    unsigned char unused;
    Deleter();
};

inline Deleter::Deleter() : unused(0) {}

struct Result {
    Object* pointer;
    void* control;

    Result(Object*, Deleter);
    ~Result();
};

Result makeResult(Function function) {
    Deleter deleter;
    Result result(new Object(function), deleter);
    return result;
}
