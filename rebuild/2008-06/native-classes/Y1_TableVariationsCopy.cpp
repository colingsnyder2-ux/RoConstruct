// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
// G3D::Table<Vector3, MeshFactory<Mesh, n>::Variations> copyFrom helpers (called by the copy constructors): 004e7810 (PBBMesh, node clone 004e6eb0) and 004e7880
// (CylinderAlongXMesh, node clone 004e6f50), the inner size tables of the MeshFactory caches. Inactive.
#include "ViewNew/CylinderMesh.h"
#include "ViewNew/PBBMesh.h"
#include "ViewNewPartMesh2008/MeshFactoryCache2008.h"

namespace G3D
{
	template void Table<Vector3, RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh, 4>::Variations>::copyFrom(const Table<Vector3, RBX::ViewNew::MeshFactory<RBX::ViewNew::PBBMesh, 4>::Variations>&);
	template void Table<Vector3, RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh, 1>::Variations>::copyFrom(const Table<Vector3, RBX::ViewNew::MeshFactory<RBX::ViewNew::CylinderAlongXMesh, 1>::Variations>&);
}
