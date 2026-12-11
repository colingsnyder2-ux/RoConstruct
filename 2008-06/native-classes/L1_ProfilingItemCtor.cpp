// L1 queue batch (inactive): 005c9ac0 NonFactoryProduct<Stats::Item, sProfilingItem>::NonFactoryProduct() (Item() 0045ebe0
// then the ten vtable stores). INFERRED: global `const char sProfilingItem[]` from the mangled template argument
// ($1?sProfilingItem@@3QBDB = const char array in the global namespace).
#include "stats/Stats.h"
#include "util/Object.h"

extern const char sProfilingItem[];
const char sProfilingItem[] = "ProfilingItem";
template RBX::NonFactoryProduct<RBX::Stats::Item, sProfilingItem>::NonFactoryProduct();
