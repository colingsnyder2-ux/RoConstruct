// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS

struct TypeInfo
{
    unsigned char storage[8];
};

// INFERRED: emptyType is the typeid(void)-like object at 0x929614, textureType at 0x949c78
extern TypeInfo g_00929614;
extern TypeInfo g_00949c78;

// MSVCR90 type_info::operator== (import at 0x802878)
extern bool (__thiscall *equalType)(const TypeInfo *, const TypeInfo &);

struct Holder
{
    virtual ~Holder();
    virtual const TypeInfo &type() const;
};

struct Any
{
    Holder *content;
};

struct TextureId;

// MSVCR90 std::bad_cast::bad_cast(const char*) (import at 0x802864)
extern void (__thiscall *constructBadCast)(void *, const char *);

namespace boost
{
    // INFERRED: layout of boost::bad_any_cast: vtable + std::bad_cast storage
    class bad_any_cast
    {
    public:
        unsigned long storage[3];
        bad_any_cast();
        ~bad_any_cast();
    };

    inline bad_any_cast::bad_any_cast()
    {
        constructBadCast(this, "bad cast");
        storage[0] = 0x0080BA2CUL;
    }

    template<class E>
    __declspec(noreturn) void __cdecl throw_exception(const E &);
}

extern "C" TextureId *__cdecl fn_00597a00(Any *value)
{
    TextureId *result = 0;
    if (value)
    {
        const TypeInfo &type = value->content
            ? value->content->type()
            : g_00929614;
        if (equalType(&type, g_00949c78))
            result = reinterpret_cast<TextureId *>(
                reinterpret_cast<unsigned char *>(value->content) + 4);
    }

    if (!result)
    {
        boost::bad_any_cast error;
        boost::throw_exception<boost::bad_any_cast>(error);
    }

    return result;
}
