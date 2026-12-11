// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_MBCS
// Recovered: 0040a310 Reflection::Value::~Value (16 B): `if (holder) delete holder` through the holder's virtual deleting destructor (slot 0). INFERRED: Value layout (holder at +4) from asm only.
namespace RBX { namespace Reflection {
struct ValueHolder { virtual ~ValueHolder(); };
class Value { void* base; ValueHolder* holder; public: ~Value(); };
Value::~Value() { delete holder; }
} }
