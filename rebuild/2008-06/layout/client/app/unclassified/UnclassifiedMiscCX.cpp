// INFERRED: the singleton layout and the class types below are guesses from the disassembly (offsets only).
#include <stddef.h>

namespace boost {
    void call_once(void (*f)(), long& flag);
}

namespace RBX {
    class GuidRegistryMutex {
    public:
        void lock();
        void unlock();
    };
}

namespace G3D {
    class System {
    public:
        static void* alignedMalloc(unsigned int bytes, unsigned int alignment);
        static void memset(void* dst, unsigned char value, unsigned int n);
    };
}

extern "C" void fn_004d9750();
extern "C" int __fastcall fn_004d8dc0(void* self, int unusedEdx);
extern "C" void __fastcall fn_004d83e0(void* self, int unusedEdx, void* node);
extern "C" void __fastcall fn_004d8470(void* self, int unusedEdx, void* node);

// INFERRED: globals at 0x972724 (instance pointer) and 0x97273c (call_once flag)
extern char* g_registryInstance;
extern long  g_registryOnceFlag;

namespace {
    struct TreeNode {
        TreeNode* left;
        TreeNode* parent;
        TreeNode* right;
    };

    struct MutexLock {
        RBX::GuidRegistryMutex* m;
        explicit MutexLock(RBX::GuidRegistryMutex* mm) : m(mm) { m->lock(); }
        ~MutexLock() { m->unlock(); }
    };

    inline void clearTree(char* map, void (__fastcall *erase)(void*, int, void*))
    {
        TreeNode* head = *(TreeNode**)(map + 0x18);
        erase(map, 0, head->parent);
        head = *(TreeNode**)(map + 0x18);
        head->parent = head;
        head = *(TreeNode**)(map + 0x18);
        *(int*)(map + 0x1c) = 0;
        head->left = head;
        head = *(TreeNode**)(map + 0x18);
        head->right = head;
    }
}

extern "C" void fn_004daf50()
{
    boost::call_once(fn_004d9750, g_registryOnceFlag);
    char* self = g_registryInstance;

    MutexLock guard((RBX::GuidRegistryMutex*)(self + 0x10));

    fn_004d8dc0(self, 0);
    *(int*)(self + 0xc) = 0x14;
    *(int*)(self + 4) = 0;
    void* buf = G3D::System::alignedMalloc(0x50, 0x10);
    *(void**)(self + 8) = buf;
    G3D::System::memset(buf, 0, *(int*)(self + 0xc) * 4);

    clearTree(self + 0x1c, fn_004d83e0);
    clearTree(self + 0x3c, fn_004d8470);
}

#include <typeinfo>

// INFERRED: boost::function-style functor manager; 8-byte small buffer, typeid at 0x941238 is the stored functor type.
struct FunctorBuf {
    const void* a;
    const void* b;
};

struct StoredFunctor {
    const void* a;
    const void* b;
};

extern "C" void fn_004db700(const FunctorBuf* in, FunctorBuf* out, int op)
{
    if (op == 3) {
        out->a = &typeid(StoredFunctor);
        return;
    }
    if (op == 0) {
        if (out) {
            out->a = in->a;
            out->b = in->b;
        }
        return;
    }
    if (op == 1)
        return;
    const std::type_info* t = (const std::type_info*)out->a;
    out->a = (*t == typeid(StoredFunctor)) ? (const void*)in : 0;
}

// INFERRED: small boost::function-style functor manager for an 8-byte trivially
// copyable functor stored in the function buffer. The real functor type is unknown,
// so a placeholder type stands in for the type_info at 0x9412d8.
struct fn_004db760_Functor {
    int a;
    int b;
};

struct fn_004db760_Buffer {
    union {
        const std::type_info* type;
        void* obj_ptr;
        int words[2];
    };
};

extern "C" void fn_004db760(const fn_004db760_Buffer* in, fn_004db760_Buffer* out, int op)
{
    if (op == 3) {
        // get_functor_type_tag
        out->type = &typeid(fn_004db760_Functor);
        return;
    }
    if (op == 0) {
        // clone
        if (out) {
            out->words[0] = in->words[0];
            out->words[1] = in->words[1];
        }
        return;
    }
    if (op == 1) {
        // destroy: trivial
        return;
    }
    // check_functor_type
    if (*out->type == typeid(fn_004db760_Functor))
        out->obj_ptr = (void*)in;
    else
        out->obj_ptr = 0;
}
