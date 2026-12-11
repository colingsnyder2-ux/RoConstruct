// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
struct TypeInfo {};
extern const TypeInfo g_00929614;
extern const TypeInfo g_00935980;
extern bool (__thiscall *g_00802878)(const TypeInfo*, const TypeInfo&);

struct Placeholder {
    virtual ~Placeholder();
    virtual const TypeInfo& type() const;
};

struct Any {
    Placeholder* content;
};

extern void (__thiscall *g_00802864)(void*, const char*);
extern const char g_0080ba34[];

// INFERRED: boost::throw_exception<boost::bad_any_cast>, declared with the fn_ convention
extern "C" __declspec(noreturn) void __cdecl fn_0040a3f0(const void*);

struct BadCast {
    unsigned long table;
    unsigned long data[2];

    BadCast();
    ~BadCast();
};

inline BadCast::BadCast()
{
    g_00802864(this, g_0080ba34);
    table = 0x0080BA2CUL;
}

extern "C" void* __cdecl fn_005ab120(Any* value)
{
    if (value) {
        const TypeInfo& type = value->content
            ? value->content->type()
            : g_00929614;
        if (g_00802878(&type, g_00935980)) {
            void* result = reinterpret_cast<char*>(value->content) + 4;
            if (result)
                return result;
        }
    }

    BadCast error;
    fn_0040a3f0(&error);
}
