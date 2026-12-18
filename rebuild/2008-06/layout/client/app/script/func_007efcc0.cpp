// INFERRED: no Name.h excerpt was provided, so a minimal local RBX::Name declaration is used.
// The mangled callee name ?declare@Name@RBX@@SAABV12@PBDH@Z means
// static const Name& Name::declare(const char*, int).
namespace RBX {
    class Name {
    public:
        static const Name& declare(const char* name, int index);
    };
}

// INFERRED: global at 0x96ee48 is a reference to the declared Name. extern keeps external linkage
// so the dynamic initializer is emitted as ??__Etag_roblox_part@@YAXXZ.
extern const RBX::Name& tag_roblox_part;
// removed: tag_roblox_part is initialized by its gated unit.


// INFERRED: global reference to the declared Name at 0x96ee54
extern RBX::Name& tag_size_vect3;
