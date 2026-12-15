// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// V1: FactoryProduct<ScriptContext,Instance,sScriptContext>::FactoryProduct() 005a8970 (explicit instantiation; the
// sibling unit only instantiated DescribedCreatable<>, where this ctor is inlined). Exe name list also has
// FactoryProduct<Script,...> (ICF).
#include <boost/thread/once.hpp>
#include "script/ScriptContext.h"

namespace RBX
{
	template<class C, class D, const char* N>
	FactoryProduct<C, D, N>::FactoryProduct() {}
}
template RBX::FactoryProduct<RBX::ScriptContext, RBX::Instance, RBX::sScriptContext>::FactoryProduct();
