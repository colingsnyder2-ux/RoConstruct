// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /fp:fast /I{headers} /I{headers}/../../../tools/rbxgs/Client/App/include
// 2008-06 native boost::any_cast<G3D::Vector3>(const any&) 0056dfe0 (by-value cast: typeid compare against 00946364, bad_any_cast
// otherwise). The explicit instantiation of the boost 1.34 template; flags as ValueGetVector3_0059b650.cpp.
#include <boost/any.hpp>
#include "G3D/Vector3.h"

template G3D::Vector3 boost::any_cast<G3D::Vector3>(const boost::any&);   // 0056dfe0
