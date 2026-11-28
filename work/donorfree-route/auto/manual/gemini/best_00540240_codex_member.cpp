// native-flags: /Od /Ob0 /GS /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS
// INFERRED: server-verified analog shape from packet_00540240.md; unknown
// callees use the required fn_<addr> naming convention.
#pragma optimize("g", off)

extern "C" int __fastcall fn_00540fb0(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_00540b10(void* self, int unusedEdx, void* a1, void* a2);
extern "C" void __fastcall fn_00541030(void* self);

struct Local_00540240_Node;

struct Local_00540240_Handle
{
    Local_00540240_Node* pointer;
    void* control;

    explicit Local_00540240_Handle(int n)
    {
        ((int (__thiscall*)(void*, int))fn_00540fb0)(this, n);
    }
    ~Local_00540240_Handle()
    {
        fn_00541030(this);
    }
};

struct Local_00540240_Iterator
{
    Local_00540240_Node* node;
    void* owner;
};

struct Local_00540240_InsertResult
{
    Local_00540240_Iterator position;
    bool inserted;
};

struct Local_00540240_Bucket
{
    unsigned char storage[32];
};

struct Local_00540240_S
{
    unsigned char padding[40];
    Local_00540240_Bucket first;
    Local_00540240_Bucket second;
    void set(int arg1, unsigned char flag);
};

void Local_00540240_S::set(int arg1, unsigned char flag)
{
    if (flag)
    {
        {
            Local_00540240_Handle value(arg1);
            Local_00540240_InsertResult result;
            ((int (__thiscall*)(void*, void*, void*))fn_00540b10)(&this->first, &result, &value);
        }
        do {} while (0);
        do {} while (0);
    }
    else
    {
        {
            Local_00540240_Handle value(arg1);
            Local_00540240_InsertResult result;
            ((int (__thiscall*)(void*, void*, void*))fn_00540b10)(&this->second, &result, &value);
        }
        do {} while (0);
        do {} while (0);
    }
}
