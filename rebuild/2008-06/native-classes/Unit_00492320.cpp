// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast /I{headers}/../../../src/2008-06 /I{headers}/../../../tools/rbxgs/Client/App
// STOPGAP local-class-name server-exact unit copy of src/2008-06/00492320.cpp for 00492320
// from server: 100% by king_originala
struct Target {
    char padding[0x1d0];
    double timestamp;
};

struct Result {
    char padding[0x1a0];
    Target* target;
};

struct Input {
    Result* get();
};

extern "C" int __cdecl check(Target*);
extern "C" double __cdecl timeNow();

void __cdecl update(Input* input)
{
    Result* result = input->get();
    if (result) {
        Target* target = result->target;
        if (target && check(target))
            target->timestamp = timeNow();
    }
}
