// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
struct TypeInfo;

struct Placeholder
{
    virtual ~Placeholder();
    virtual const TypeInfo& type() const;
};

struct Any
{
    Placeholder* content;
};

struct BadCast
{
    unsigned long words[3];
    BadCast();
    ~BadCast();
};

// INFERRED: imports are MSVCR90 type_info::operator== (0x802878) and std::bad_cast ctor (0x802864)
extern bool (__thiscall *g_00802878)(const TypeInfo*, const TypeInfo&);
extern void (__thiscall *g_00802864)(void*, const char*);
extern "C" __declspec(noreturn) void __cdecl fn_0040a3f0(const void*);

__forceinline BadCast::BadCast()
{
    g_00802864(this, reinterpret_cast<const char*>(0x0080BA34UL));
    words[0] = 0x0080BA2CUL;
}

extern "C" void* __cdecl fn_005ab090(Any* value)
{
    void* result = 0;

    if (value)
    {
        const TypeInfo* type = value->content
            ? &value->content->type()
            : reinterpret_cast<const TypeInfo*>(0x00929614UL);

        if (g_00802878(type, *reinterpret_cast<const TypeInfo*>(0x0092C2D0UL)))
            result = reinterpret_cast<char*>(value->content) + 4;
    }

    if (!result)
    {
        BadCast error;
        fn_0040a3f0(&error);
    }

    return result;
}
