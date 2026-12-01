extern "C" int __fastcall fn_005fbff0(void* self, int unusedEdx, int a1);
extern "C" void __cdecl _invalid_parameter_noinfo(void);

// INFERRED: layout from disassembly; vector-like container of 8-byte elements (begin +0xc, end +0x10).
struct PairVec {
    char pad[0xc];
    struct Elem { int first; int second; } *begin;
    Elem* end;
};

struct Target {
    char pad[0x108];
    PairVec* vec;
};

extern "C" bool __fastcall fn_005fc0a0(Target* self, int unusedEdx, unsigned int index)
{
    PairVec* v = self->vec;
    unsigned int size = v ? (unsigned int)(v->end - v->begin) : 0;
    if (index > size)
        return false;
    unsigned int i = index - 1;
    if (i >= (unsigned int)(v->end - v->begin))
        _invalid_parameter_noinfo();
    fn_005fbff0(self, 0, v->begin[i].first);
    return true;
}

namespace RBX {
class Name {
public:
    static const Name& declare(const char* name, int index);
};
}

// INFERRED: global reference to the declared Name at 0x96ee54
const RBX::Name& tag_size_vect3 = RBX::Name::declare("size_vect3", -1);

// INFERRED: global is a const Name& stored as a pointer
static const RBX::Name& tag_y_offset = RBX::Name::declare("y_offset", -1);


// INFERRED: tag_name is a namespace-scope reference initialised from Name::declare("name", -1).
// The compiler emits this dynamic initializer, which stores the returned address in the global.
const RBX::Name& tag_name = RBX::Name::declare("name", -1);


// INFERRED: a file-static reference, which is what produces a plain dynamic initializer
// that stores the returned address into a global (0x96ee3c).
static const RBX::Name& tag_description = RBX::Name::declare("description", -1);


// INFERRED: the global at 0x96ee40 holds the returned reference, so it is a reference to Name.
// Its initializer is the dynamic initializer this file defines.
const RBX::Name& tag_ldraw_filename = RBX::Name::declare("ldraw_filename", -1);
