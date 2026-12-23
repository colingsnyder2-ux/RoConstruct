// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <afxwin.h>
#include <atlbase.h>
#include <stdexcept>
#include <G3D/format.h>
#include "LuaArgs.h"

void LuaArgs::push(ATL::CComVariant value) {
	switch (value.vt) {
		case VT_R4: add(value.fltVal); break;
		case VT_R8: addv((float)value.dblVal); break;
		case VT_BSTR: add(std::string(CStringA(value.bstrVal))); break;
		case VT_BOOL: add(value.boolVal == VARIANT_TRUE); break;
		case VT_I2: addv((int)value.iVal); break;
		case VT_I4: addv((int)value.lVal); break;
		case VT_NULL: values.push_back(RBX::Reflection::Value()); break;
		case VT_EMPTY:
		case VT_ERROR: break;
		default:
		std::string msg = G3D::format("Invalid argument %d VT_TYPE=%d", values.size() + 1, value.vt);
		throw std::runtime_error(msg);
	}
}

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template class std::_Vector_const_iterator<RBX::Reflection::Value,std::allocator<RBX::Reflection::Value> >;
template class std::_Vector_iterator<RBX::Reflection::Value,std::allocator<RBX::Reflection::Value> >;
