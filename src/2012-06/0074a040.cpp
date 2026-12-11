// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
#include <string>
struct path {
    std::string m_path;
    path(const char* s) : m_path() { operator/=(s); }
    path& operator/=(const char* s);
};
void* mk(void* p, const char* s) { return new (p) path(s); }