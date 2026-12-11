// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS

// INFERRED: minimal local declaration of RBX::Name (no header excerpt was provided).
namespace RBX {
    class Name {
    public:
        static const Name& declare(const char* text, int sortOrder);
    };
}

// INFERRED: the string constant at 0x80b716 is a literal in .rdata; referenced as an extern.
extern const char g_0080b716[];

// INFERRED: global holding the address of the declared null Name (at 0x9739d0).
extern const RBX::Name* g_009739d0;

void __cdecl initNullName(void)
{
    g_009739d0 = &RBX::Name::declare(g_0080b716, 0);
}
