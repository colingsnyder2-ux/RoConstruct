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
