// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
// q2 batch (inactive): NonFactoryProduct<ServiceProvider, sGlobalSettings>::NonFactoryProduct() 00568d70.
#include "v8datamodel/GlobalSettings.h"
#include "util/Name.h"
namespace RBX
{
	template NonFactoryProduct<ServiceProvider, sGlobalSettings>::NonFactoryProduct();
}
