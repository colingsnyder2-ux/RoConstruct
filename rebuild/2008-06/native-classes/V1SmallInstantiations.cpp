// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// V1: vector<unsigned>::push_back(const unsigned&) 004213a0 (explicit instantiation; _Insert_n 004c7c60 out of line).
#include <vector>
template void std::vector<unsigned int>::push_back(const unsigned int&);
