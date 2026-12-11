// from server: 83% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
#include <string>
bool f(std::string* str) { std::string tmp(*str); str->assign(tmp); return true; }

