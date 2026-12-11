// from server: 100% by Xemicl
// roc-lang: cpp
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
namespace FLog { extern unsigned char Asserts; }
namespace RBX {
void FastLog(unsigned char level, const char* message);
extern bool (*assertionHook)(const char* expr, const char* file, int line);
#define RBXASSERT(expr, text) \
    if (FLog::Asserts != 0 && !(expr)) { \
        if (assertionHook == 0 || !assertionHook(#expr, "C:\\TeamCity\\buildAgent\\work\\8348b47e373515f7\\Client\\Base\\include\\RBX/Intrusive/Set.h", __LINE__)) \
            FastLog(FLog::Asserts, text); \
    }
namespace Intrusive {
struct Set {
    struct Hook {
        void* container;
        void* next;
        void* prev;
        bool is_linked() const;
    };
};
struct ItemBase { char pad[0xcc]; };
struct Item : ItemBase, Set::Hook {};
struct Iterator {
    Item* item;
    Item* get() const;
};
Item* Iterator::get() const
{
#line 129
    RBXASSERT(item, "item file: C:\\TeamCity\\buildAgent\\work\\8348b47e373515f7\\Client\\Base\\include\\RBX/Intrusive/Set.h line: 129");
    RBXASSERT(!item || item->Set::Hook::is_linked(), "!item || item->Set::Hook::is_linked() file: C:\\TeamCity\\buildAgent\\work\\8348b47e373515f7\\Client\\Base\\include\\RBX/Intrusive/Set.h line: 130");
    return item;
}
}
}