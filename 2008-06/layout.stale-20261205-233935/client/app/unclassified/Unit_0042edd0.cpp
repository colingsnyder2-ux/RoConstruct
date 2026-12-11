// =============================================================================
// Unit_0042edd0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/Unit_0042edd0.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

struct String {
    char storage[28];
    ~String() throw();
    const char *c_str() const;
};

struct Format {
    char storage[4];
    Format();
    __declspec(dllimport) ~Format() throw();
    const char *text() const;
};

extern void (__thiscall *string_destroy)(String *);
extern const char *(__thiscall *string_c_str)(const String *);
extern void (__thiscall *format_construct)(Format *);
extern void (__thiscall *format_destroy)(Format *);
extern const char *(__thiscall *format_text)(const Format *);
extern void (__cdecl *format_print)(Format *, const char *, ...);

String::~String() throw()
{
    string_destroy(this);
}

const char *String::c_str() const
{
    return string_c_str(this);
}

Format::Format()
{
    format_construct(this);
}

const char *Format::text() const
{
    return format_text(this);
}

extern unsigned int texture_count;
extern String __cdecl sub_5a6bc0(unsigned int);

struct Target;
typedef void (__thiscall *TargetMethod)(Target *, const char *);

struct Target {
    TargetMethod *vtable;
};

struct CWrapperView {
    void func_42edd0(Target *);
};

void CWrapperView::func_42edd0(Target *target)
{
    String value = sub_5a6bc0(texture_count);
    Format output;
    format_print(&output, "TEX %s", value.c_str());
    TargetMethod *table = target->vtable;
    const char *text = output.text();
    table[3](target, text);
}
