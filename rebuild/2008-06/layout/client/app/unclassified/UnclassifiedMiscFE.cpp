// =============================================================================
// AutoRecover_00540240.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00540240.cpp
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

#include <locale>

#pragma optimize("g", off)
#pragma strict_gs_check(on)

// INFERRED: Local layouts follow the supplied codegen analog.
struct Local_00540240_Node;

extern "C" int __fastcall fn_00540fb0(void* self, int unusedEdx, Local_00540240_Node* node);
extern "C" int __fastcall fn_00540b10(void* self, int unusedEdx, void* result, void* value);

struct Local_00540240_Ctype : std::ctype<char>
{
    static __forceinline void destroy(void* value)
    {
        static_cast<Local_00540240_Ctype*>(value)->std::ctype<char>::~ctype();
    }
};

struct Local_00540240_Handle
{
    Local_00540240_Node* pointer;
    void* control;

    __forceinline Local_00540240_Handle(Local_00540240_Node* node)
    {
        fn_00540fb0(this, 0, node);
    }

    __forceinline ~Local_00540240_Handle()
    {
        Local_00540240_Ctype::destroy(this);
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

struct Local_00540240
{
    unsigned char padding[40];
    Local_00540240_Bucket first;
    Local_00540240_Bucket second;
};

extern "C" void __fastcall fn_00540240(
    Local_00540240* self, int unusedEdx, Local_00540240_Node* node, bool flag)
{
    if (flag)
    {
        {
            Local_00540240_Handle value(node);
            Local_00540240_InsertResult result;
            fn_00540b10(&self->first, 0, &result, &value);
        }
        do {} while (0);
        do {} while (0);
    }
    else
    {
        {
            Local_00540240_Handle value(node);
            Local_00540240_InsertResult result;
            fn_00540b10(&self->second, 0, &result, &value);
        }
        do {} while (0);
        do {} while (0);
    }
}
