// INFERRED: no class headers were available, so every type here is a local stand-in.
// Ptr is a one-dword by-value argument whose copy constructor takes ownership
// and zeroes the source (matches the zeroing of arg6 in the disassembly).
struct Ptr {
    void* p;
    Ptr() : p(0) {}
    Ptr(Ptr& o) : p(o.p) { o.p = 0; }
};

struct Accessor {      // the 0x18-byte heap object built in the middle of the function
    void* vtbl;
    void* owner;
    int   a;
    int   unused;
    int   b;
    int   c;
};

struct PropDesc {      // INFERRED: base TypedPropertyDescriptor<BrickColor> is 0x18 bytes
    void* vtbl;
    char  base[0x14];
    Accessor* accessor;
};

extern "C" int fn_006a0920(int a1);
extern "C" int fn_00637190();   // Described<Value<BrickColor,...>>::classDescriptor()
// TypedPropertyDescriptor<BrickColor>::TypedPropertyDescriptor(ClassDescriptor&, name, category, X, arg6)
extern "C" void __fastcall fn_0048b180(PropDesc* self, int unusedEdx, int classDesc, int name, int category, Ptr x, Ptr y);

extern "C" void operator_delete_stub();
extern char g_0083c520[];
extern char g_00848370[];

extern "C" PropDesc* __fastcall fn_00637880(PropDesc* self, int unusedEdx, int a1, int a2, int a3, int a4, int a5, Ptr a6)
{
    fn_0048b180(self, 0, fn_00637190(), a1, a2, Ptr(), a6);
    self->vtbl = (void*)g_0083c520;

    Accessor* acc = (Accessor*)fn_006a0920(0x18);
    if (acc) {
        acc->vtbl  = (void*)g_00848370;
        acc->owner = self;
        acc->a     = a3;
        acc->b     = a4;
        acc->c     = a5;
    }

    Accessor* old = self->accessor;
    if (acc != old && old)
        ::operator delete(old);
    self->accessor = acc;
    return self;
}

#include <exception>
#include <string>
#include <boost/shared_ptr.hpp>

namespace RBX {
// INFERRED: minimal local declaration; matches mangled names in the disassembly comments
// INFERRED: exe ?print@StandardOut@RBX@@QAAXW4MessageType@2@PBDZZ: MessageType is RBX-scope, not nested
enum MessageType { MESSAGE_OUTPUT, MESSAGE_INFO, MESSAGE_WARNING, MESSAGE_ERROR };
class StandardOut {
public:
    static boost::shared_ptr<StandardOut> singleton();
    void print(MessageType type, const char* fmt, ...);
};
}

// INFERRED: two-dword by-value argument pair
struct EventArgs {
    int a;
    int b;
};

struct EventTarget;

// INFERRED: arg3 has a vtable whose slot 0 takes (adjusted this, EventArgs by value)
struct EventSlot {
    virtual void invoke(EventTarget* target, EventArgs args) = 0;
};

// INFERRED: this is a secondary base at offset 0xc4 of the owner; null-preserving adjust
extern "C" void __fastcall fn_0040a1c0(char* self, int unusedEdx, int arg1, int arg2, EventSlot* slot)
{
    EventTarget* target = self ? (EventTarget*)(self - 0xc4) : 0;
    EventArgs args;
    args.a = arg1;
    args.b = arg2;
    try {
        slot->invoke(target, args);
    } catch (std::exception& e) {
        std::string msg(e.what());
        boost::shared_ptr<RBX::StandardOut> out = RBX::StandardOut::singleton();
        out->print(RBX::MESSAGE_WARNING, "Exception caught in onEvent. %s", msg.c_str());
    }
}

// INFERRED: no headers were provided, so every type below is declared locally to match the disassembly offsets.

namespace RBX {
class GuidRegistryMutex {
public:
    void lock();
    void unlock();
private:
    char pad[12];
};
}

namespace G3D {
class System {
public:
    static void* alignedMalloc(unsigned int bytes, unsigned int alignment);
    static void memset(void* dst, unsigned char value, unsigned int n);
};
}

namespace boost {
void call_once(void (*f)(), long& flag);
}

struct TreeNode {
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
};

// INFERRED: std::map-like tree layout; the head pointer is at +0x18 and the size at +0x1c.
struct TreeMap {
    char pad[0x18];
    TreeNode* head;
    unsigned int size;
};

// INFERRED: the singleton object whose address is stored at 0x972728.
struct GuidRegistryLike {
    int pad0;
    int f4;
    void* buffer;
    int capacity;
    RBX::GuidRegistryMutex mutex;
    TreeMap mapA;   // +0x1c
    TreeMap mapB;   // +0x3c
};

extern "C" void fn_004d97b0();
extern "C" int __fastcall fn_004d8e30(void* self, int unusedEdx);
// _Tree::_Erase(node), __thiscall
extern "C" void __fastcall fn_004d83e0(void* self, int unusedEdx, TreeNode* node);
extern "C" void __fastcall fn_004d8470(void* self, int unusedEdx, TreeNode* node);

// INFERRED: globals at fixed addresses, named by address.
extern "C" long g_00972740;
extern "C" GuidRegistryLike* g_00972728;

namespace {
struct ScopedMutexLock {
    RBX::GuidRegistryMutex* m;
    explicit ScopedMutexLock(RBX::GuidRegistryMutex* mm) : m(mm) { m->lock(); }
    ~ScopedMutexLock() { m->unlock(); }
};
}

extern "C" void fn_004db040()
{
    boost::call_once(fn_004d97b0, g_00972740);
    GuidRegistryLike* reg = g_00972728;

    ScopedMutexLock guard(&reg->mutex);

    fn_004d8e30(reg, 0);
    reg->capacity = 0x14;
    reg->f4 = 0;
    reg->buffer = G3D::System::alignedMalloc(0x50, 0x10);
    G3D::System::memset(reg->buffer, 0, reg->capacity * 4);

    TreeMap* a = &reg->mapA;
    fn_004d83e0(a, 0, a->head->parent);
    a->head->parent = a->head;
    a->size = 0;
    a->head->left = a->head;
    a->head->right = a->head;

    TreeMap* b = &reg->mapB;
    fn_004d8470(b, 0, b->head->parent);
    b->head->parent = b->head;
    b->size = 0;
    b->head->left = b->head;
    b->head->right = b->head;
}
