// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD /D_SECURE_SCL=0
#include <vector>
#include <memory>
struct E { char pad[0x54]; E(const E&); ~E(); E& operator=(const E&); };
void f(void* p, const std::vector<E>& b) { new (p) std::vector<E>(b); }
