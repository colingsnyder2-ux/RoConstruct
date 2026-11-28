// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
namespace std {
    class type_info {
        unsigned long data[2];
    };
}

struct Placeholder {
    virtual void destroy();
    virtual const std::type_info &type() const;
};

struct Any {
    Placeholder *content;
};

struct Vector3 {
    float x, y, z;
};

// INFERRED: imported MSVCR90 type_info::operator== and std::bad_cast ctor, called through the IAT
extern bool (__thiscall *equal_type)(const std::type_info *,
                                    const std::type_info *);
extern void (__thiscall *construct_bad_cast)(void *, const char *);

// boost::throw_exception<boost::bad_any_cast>(const bad_any_cast&) at 0x0040a3f0
extern "C" __declspec(noreturn) void __cdecl fn_0040a3f0(const void *);

struct BadCast {
    unsigned long data[3];
    BadCast(const char *);
    ~BadCast();
};

__forceinline BadCast::BadCast(const char *message)
{
    construct_bad_cast(this, message);
    // INFERRED: vtable of boost::bad_any_cast
    data[0] = 0x0080BA2CUL;
}

// INFERRED: boost::any_cast<Vector3*>-style pointer cast, returns pointer to held value
extern "C" Vector3 *__cdecl fn_0059a910(Any *value)
{
    if (value) {
        const std::type_info *type =
            value->content ? &value->content->type()
                           : reinterpret_cast<const std::type_info *>(0x00929614UL);
        if (equal_type(type,
                       reinterpret_cast<const std::type_info *>(0x00946364UL))) {
            Vector3 *result =
                reinterpret_cast<Vector3 *>(value->content + 1);
            if (result)
                return result;
        }
    }

    BadCast error("bad cast");
    fn_0040a3f0(&error);
}
