// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include "util/GuidRegistry.h"
#include <G3D/System.h>
#include <boost/thread/once.hpp>   // 00557330 boost::call_once (Boostonce.cpp exact)

// INFERRED: registry layout from offsets; globals named by address.
struct TreeNode { TreeNode* left; TreeNode* parent; TreeNode* right; };

extern "C" void __cdecl fn_004d9870();                                   // once initializer
extern "C" int __fastcall fn_004d8f10(void* self, int unusedEdx);
extern "C" void __fastcall fn_004d83e0(void* tree, int unusedEdx, TreeNode* root); // _Tree::_Erase (decal map)
extern "C" void __fastcall fn_004d8470(void* tree, int unusedEdx, TreeNode* root); // _Tree::_Erase (texture map)

extern char* g_registry_00972730;
extern long g_onceFlag_00972748;

namespace {
struct MutexGuard {
    void* m;
    explicit MutexGuard(void* mm) : m(mm) { ((RBX::GuidRegistryMutex*)m)->lock(); }
    ~MutexGuard() { ((RBX::GuidRegistryMutex*)m)->unlock(); }
};

inline void clearTree(char* tree, void (__fastcall *erase)(void*, int, TreeNode*))
{
    TreeNode* head = *(TreeNode**)(tree + 0x18);
    erase(tree, 0, head->parent);
    head = *(TreeNode**)(tree + 0x18);
    head->parent = head;
    head = *(TreeNode**)(tree + 0x18);
    *(int*)(tree + 0x1c) = 0;
    head->left = head;
    head = *(TreeNode**)(tree + 0x18);
    head->right = head;
}
}

extern "C" void fn_004db220()
{
    boost::call_once(fn_004d9870, g_onceFlag_00972748);
    char* reg = g_registry_00972730;
    MutexGuard lock(reg + 0x10);

    fn_004d8f10(reg, 0);
    *(int*)(reg + 0xc) = 0x14;
    *(int*)(reg + 4) = 0;
    void* buf = G3D::System::alignedMalloc(0x50, 0x10);
    *(void**)(reg + 8) = buf;
    G3D::System::memset(buf, 0, *(int*)(reg + 0xc) * 4);

    clearTree(reg + 0x1c, fn_004d83e0);
    clearTree(reg + 0x3c, fn_004d8470);
}
