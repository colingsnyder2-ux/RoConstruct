// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}
// Z3: boost::shared_ptr<T>::shared_ptr<T, Creatable<Instance>::Deleter>(T*, Deleter) function instances forced by call sites
// (explicit instantiation ICEs cl; same technique as W2_SharedPtrInst2.cpp). Rows: 0042d2c0 (ScriptContext), 004ad560 (TypedStatsItem<bool>), 005a1470 (FilteredSelection<?>).
#include "LuaHtmlBinder2008/LuaHtmlBinder2008.h"
#include "v8datamodel/DataModel.h"
#include "script/ScriptContext.h"
#include "v8datamodel/Stats.h"
#include "v8datamodel/Selection.h"
typedef RBX::Creatable<RBX::Instance>::Deleter D_;
template<class T> boost::shared_ptr<T> mk_(T* s) { return boost::shared_ptr<T>(s, D_()); }
#define MK(T, N) boost::shared_ptr<T> mkA##N(T* s) { return mk_<T>(s); } boost::shared_ptr<T> mkB##N(T* s) { return mk_<T>(s); } boost::shared_ptr<T> mkC##N(T* s) { return mk_<T>(s); }
MK(RBX::ScriptContext, 1)
MK(RBX::Stats::TypedStatsItem<bool>, 2)
MK(RBX::FilteredSelection<RBX::Instance>, 3)
