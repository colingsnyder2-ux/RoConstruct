// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.

#include <afxwin.h>
#include <afxpriv.h>
#include <shlwapi.h>
#include "reflection/Metadata.h"
namespace RBX { namespace Reflection { namespace Metadata {
			boost::shared_ptr<Reflection> Reflection::singleton()
			{
				static boost::shared_ptr<Reflection> cached;
				if (!cached) {
					cached = Creatable<Instance>::create<Reflection>();
					CString filename;
					AfxGetModuleShortFileName(AfxGetApp()->m_hInstance, filename);
					CString directory((const char*)filename);
					PathRemoveFileSpecA(directory.GetBuffer(directory.GetLength()));
					directory.ReleaseBuffer();
					cached->load((const char*)(directory + "\\ReflectionMetadata.xml"));
				}
				return cached;
			}
}}}
