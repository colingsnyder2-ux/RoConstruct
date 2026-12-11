// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
struct TypeInfo {};

// MSVCR90 imports (type_info::operator== and std::bad_cast::bad_cast(const char*))
extern bool (__thiscall *type_info_equal)(const TypeInfo *, const TypeInfo *);
extern void (__thiscall *construct_bad_cast)(void *, const char *);

// boost::throw_exception<boost::bad_any_cast>(const bad_any_cast&)
extern "C" __declspec(noreturn) void __cdecl fn_0040a3f0(const void *);

struct BadCast {
    unsigned long words[3];
    BadCast();
    ~BadCast();
};

inline BadCast::BadCast()
{
    construct_bad_cast(this, reinterpret_cast<const char *>(0x0080BA34UL));
    words[0] = 0x0080BA2CUL;
}

struct Placeholder {
    virtual ~Placeholder();
    virtual const TypeInfo &type() const = 0;
};

struct Any {
    Placeholder *content;
};

// INFERRED: boost::any_cast<CoordinateFrame>-style reference cast
extern "C" void *__cdecl fn_00584590(Any *value)
{
    if (value) {
        const TypeInfo *type = value->content
            ? &value->content->type()
            : reinterpret_cast<const TypeInfo *>(0x00929614UL);

        if (type_info_equal(type,
                reinterpret_cast<const TypeInfo *>(0x00946380UL))) {
            void *result = reinterpret_cast<char *>(value->content) + 4;
            if (result)
                return result;
        }
    }

    BadCast error;
    fn_0040a3f0(&error);
}
