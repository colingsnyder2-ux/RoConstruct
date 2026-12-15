// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// 004abe40 public: void __thiscall G3D::Array<class RBX::IRenderable *>::resize(int,bool) as its own unit (template mode, extract_fn.py; includes from DataModelInitialize.cpp), no afx prelude.
#include <vector>
#include <string>
#include <memory>
#include <map>
#include <set>
#include <algorithm>
#include <boost/shared_ptr.hpp>
#include <boost/any.hpp>
#include "util/IRenderable.h"

template void G3D::Array<RBX::IRenderable *>::resize(int,bool);
