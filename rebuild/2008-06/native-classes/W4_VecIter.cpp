// native-flags: /Ob0 /Oi /Ot /Oy /GF /GS- /EHsc /MD
// STOPGAP W4: Ogre-dll std::_Vector_iterator<T> ctor instance (flags per roc recipe ogre-1.4.5-dll, no /O2).
#include <vector>
template class std::_Vector_iterator<unsigned short, std::allocator<unsigned short> >;
