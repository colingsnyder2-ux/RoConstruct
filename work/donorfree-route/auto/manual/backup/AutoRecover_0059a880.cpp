// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS

struct TypeInfo {};

// INFERRED: imported MSVCR90 type_info::operator== and std::bad_cast ctor, called through IAT slots
typedef bool (__thiscall *TypeEqualFn)(const TypeInfo *, const TypeInfo &);
typedef void (__thiscall *BadCastCtorFn)(void *, const char *);
extern TypeEqualFn g_00802878;
extern BadCastCtorFn g_00802864;

struct BadCast {
    unsigned long table;
    unsigned long data[2];

    BadCast(const char *);
    ~BadCast();
};

inline BadCast::BadCast(const char *message)
{
    g_00802864(this, message);
    table = 0x0080BA2CUL;
}

// boost::throw_exception<boost::bad_any_cast>
extern "C" __declspec(noreturn) void __cdecl fn_0040a3f0(const void *);

struct Placeholder {
    virtual void destroy();
    virtual const TypeInfo &type() const;
};

struct Any {
    Placeholder *content;
};

extern "C" void *__cdecl fn_0059a880(Any *value)
{
    if (value) {
        const TypeInfo &actual = value->content
            ? value->content->type()
            : *reinterpret_cast<const TypeInfo *>(0x00929614UL);

        if (g_00802878(&actual,
                       *reinterpret_cast<const TypeInfo *>(0x009463A4UL))) {
            void *result = reinterpret_cast<char *>(value->content) + 4;
            if (result)
                return result;
        }
    }

    BadCast error("bad cast");
    fn_0040a3f0(&error);
}
