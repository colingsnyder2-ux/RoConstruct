// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS

typedef long HRESULT_;

#include <afx.h>

namespace ATL {

void __stdcall AtlThrowImpl(long hr);

} // namespace ATL

extern "C" char* __fastcall fn_00403ab0(ATL::CTempBuffer<char, 256, ATL::CCRTAllocator>* self, int unusedEdx, unsigned int nElements)
{
    return self->Allocate(nElements);
}
