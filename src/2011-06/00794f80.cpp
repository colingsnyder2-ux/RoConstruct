// from server: 100% by lenkuti
// roc-lang: cpp
// roc-cl: 21022
// roc-flags: /O2 /Ob2 /Oi /Ot /Oy /GF /GS- /EHsc /MD
#define _SECURE_SCL 0
#include <list>
struct Value {
    int words[10];
};
template void std::list<Value>::_Incsize(size_type);



