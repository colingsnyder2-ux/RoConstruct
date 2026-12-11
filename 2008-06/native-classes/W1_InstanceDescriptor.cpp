// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// 0049e9a0 = RBX::Reflection::Described<Instance, sInstance, DescribedBase>::classDescriptor() (function-static ClassDescriptor).
#include "v8tree/Instance.h"
namespace RBX
{
	namespace Reflection
	{
		template class Described<Instance, sInstance, DescribedBase>;
	}
}
