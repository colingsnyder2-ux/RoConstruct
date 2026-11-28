// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// INFERRED: boost::any_cast<std::vector-like> pointer cast; types are placeholders.
struct Local_004459f0_TypeInfo {};
extern "C" const Local_004459f0_TypeInfo g_00929614;
extern "C" const Local_004459f0_TypeInfo g_00931034;

struct Local_004459f0_Placeholder {
    virtual void destroy() = 0;
    virtual const Local_004459f0_TypeInfo &type() const = 0;
};

struct Local_004459f0_Any {
    Local_004459f0_Placeholder *content;
};

extern bool (__thiscall *g_00802878)(const Local_004459f0_TypeInfo *, const Local_004459f0_TypeInfo *);
extern void (__thiscall *g_00802864)(void *, const char *);

extern "C" __declspec(noreturn) void __cdecl fn_0040a3f0(const void *);

struct Local_004459f0_BadCast {
    unsigned long data[3];
    Local_004459f0_BadCast();
    ~Local_004459f0_BadCast();
};

inline Local_004459f0_BadCast::Local_004459f0_BadCast()
{
    g_00802864(this, "bad cast");
    data[0] = 0x0080BA2CUL;
}

extern "C" short *__cdecl fn_004459f0(Local_004459f0_Any *value)
{
    if (value) {
        const Local_004459f0_TypeInfo &type = value->content
            ? value->content->type()
            : g_00929614;

        if (g_00802878(&type, &g_00931034)) {
            short *result = reinterpret_cast<short *>(
                reinterpret_cast<char *>(value->content) + 4);
            if (result)
                return result;
        }
    }

    Local_004459f0_BadCast error;
    fn_0040a3f0(&error);
}
