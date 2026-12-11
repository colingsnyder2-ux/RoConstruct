// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG
// STOPGAP Z2: server-exact mined unit src/2008-06/005a0a30.cpp for 005a0a30 (unit-local names)
#define TypeInfo TypeInfo_5a0a30
#define Buffer Buffer_5a0a30
#define manage manage_5a0a30
#define expectedType expectedType_5a0a30
#define typeEqual typeEqual_5a0a30
// from server: 100% by king_originala
struct TypeInfo;

extern TypeInfo expectedType;
extern bool (__thiscall *typeEqual)(const TypeInfo *, const TypeInfo &);

union Buffer {
    unsigned int words[4];
    const TypeInfo *type;
    const Buffer *object;
};

void __cdecl manage(const Buffer *source, Buffer *destination, int operation)
{
    if (operation == 0) {
        if (destination)
            *destination = *source;
    } else if (operation != 1) {
        destination->object =
            typeEqual(destination->type, expectedType) ? source : 0;
    }
}
