extern "C" int __fastcall fn_005444a0(void* self, int unusedEdx, int a1, int a2);

// INFERRED: __thiscall, ecx = this; passes (this->field10, this) to helper with ecx = arg1, returns arg1.
extern "C" int __fastcall fn_0054c1d0(void* self, int unusedEdx, int arg1)
{
    int field10 = *(int*)((char*)self + 0x10);
    fn_005444a0((void*)arg1, 0, field10, (int)self);
    return arg1;
}

// INFERRED: identity function, returns first stack arg
extern "C" int fn_0054c630(int arg)
{
    return arg;
}

// INFERRED: returns arg + 4 (pointer to a sub-object at offset 4); target is unnamed so fixed fn_ name is used.
extern "C" char* fn_0054c640(char* self)
{
    return self + 4;
}

// INFERRED: unnamed class; callee takes 3 stack args per the convention note,
// but the target pushes only one (field at +0x18), so the others are unused here.
struct Fn54cec0Obj {
    char pad[0x18];
    int field18;
};

extern "C" char *fn_00541da0(char* self);

extern "C" int __fastcall fn_0054cec0(Fn54cec0Obj* self, int unusedEdx)
{
    // INFERRED: the callee is a plain cdecl-style call with one pushed arg and
    // caller-cleanup (add esp, 4), so it is declared separately here.
    return ((int (__cdecl*)(int))fn_00541da0)(self->field18);
}
