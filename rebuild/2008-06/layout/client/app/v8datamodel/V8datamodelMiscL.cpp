// 00565ac0: 2008 RBX::DebugSettings ctor. Base GlobalSettingsItem ctor (005655b0) runs first,
// then vtables are set, then the members, then setName("Diagnostics") (0055af90).
#include "v8datamodel/DebugSettings.h"
#include <string>

namespace RBX
{
	DebugSettings::DebugSettings()
		: stackTracingEnabled(true), ioEnabled(false), soundWarnings(false), errorReporting(Prompt) // +0x130/+0x131/+0x133/+0x134
	{
		setName("Diagnostics");
	}
}

// 00565430: clone of exact 00401030 (rebuild/2008-06/native-classes/CAboutRobloxDialog.cpp), same masked bytes; callDoDeclare (clone_propagate.py, byte-proved standalone)
#include "tool/ToolsArrow.h"
#include "util/Name.h"

template void RBX::Name::callDoDeclare<RBX::sBoxSelectCommand>();

// 005654a0: clone of exact 00401030 (rebuild/2008-06/native-classes/CAboutRobloxDialog.cpp), same masked bytes; callDoDeclare (clone_propagate.py, byte-proved standalone)
#include "v8datamodel/Camera.h"

template void RBX::Name::callDoDeclare<RBX::sCamera>();

// INFERRED: RBX::Reflection::TypedPropertyDescriptor::sub_00564290 (placeholder name for 00564290 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "reflection/property.h"

template<>
void RBX::Reflection::TypedPropertyDescriptor<double>::sub_00564290(DescribedBase* instance, const Value& value) const
{
	double converted = value.get<double>();
	getset->setValue(instance, converted);
}

// 0056e200: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "reflection/reflection.h"

namespace RBX {
namespace Reflection {

template<>
std::string TypedPropertyDescriptor<double>::getStringValue(const DescribedBase* instance) const
{
	return StringConverter<double>::convertToString(getValue(instance));
}

}
}

// INFERRED: inline accessors from 004f0390 and 004f0605; Mesh member access from 004f0511.
#undef OGRE_NONCLIENT_BUILD
#define NOMINMAX
#include "ViewNew/PartChunk.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/SpecialShape.h"
#include "v8datamodel/Decal.h"
#include "ViewNew/SphereMesh.h"
#include "ViewNew/PBBMesh.h"
#include "ViewNew/CylinderMesh.h"
#include "ViewNew/HeadMesh.h"
#include "ViewNew/TorsoMesh.h"
#include "ViewNew/WedgeMesh.h"
#include <cmath>

namespace RBX { namespace ViewNew {
static inline float maxf(float a, float b) { return a > b ? a : b; }
void Decal::updateMesh() {
 if (!partInstance) return;
 G3D::Vector3 size = partInstance->getPartSizeXml();
 if (specialShape) { const G3D::Vector3& scale = specialShape->getScale(); size.x = scale.x * size.x; size.y = scale.y * size.y; size.z = scale.z * size.z; }
 if (!specialShape) {
  switch (partInstance->getPartType()) {
   case 0: mesh = SphereMesh::createDecal(size, decal->getFace()); break;
   case 1: mesh = PBBMesh::createDecal(size, decal->getFace()); break;
   case 2: mesh = CylinderAlongXMesh::createDecal(size, decal->getFace()); break;
  }
 } else {
  switch (specialShape->getMeshType()) {
   case 2: mesh = WedgeMesh::createDecal(size, decal->getFace()); break;
   case 0: mesh = HeadMesh::createDecal(size, decal->getFace()); break;
   case 1: mesh = TorsoMesh::createDecal(size, decal->getFace()); break;
   case 3: mesh = SphereMesh::createDecal(size, decal->getFace()); break;
   case 4: mesh = CylinderAlongXMesh::createDecal(size, decal->getFace()); break;
   case 6: mesh = PBBMesh::createDecal(size, decal->getFace()); break;
  }
 }
 float s2 = (float)sqrt(2.0);
 float ax = fabs(size.x), ay = fabs(size.y), az = fabs(size.z);
 float d = s2 * maxf(maxf(ax, ay), az);
 radius = d * 0.5f;
 if (mesh.getPointer()) mesh->meshKind = 4;
}
void Texture::updateMesh() {
 if (!partInstance) return;
 G3D::Vector3 size = partInstance->getPartSizeXml();
 if (specialShape) { const G3D::Vector3& scale = specialShape->getScale(); size.x = scale.x * size.x; size.y = scale.y * size.y; size.z = scale.z * size.z; }
 if (!specialShape) {
  switch (partInstance->getPartType()) {
   case 0: mesh = SphereMesh::createTexture(size, decal->getFace(), decal->getStudsPerTile()); break;
   case 1: mesh = PBBMesh::createTexture(size, decal->getFace(), decal->getStudsPerTile()); break;
   case 2: mesh = CylinderAlongXMesh::createTexture(size, decal->getFace(), decal->getStudsPerTile()); break;
  }
 } else {
  switch (specialShape->getMeshType()) {
   case 2: mesh = WedgeMesh::createTexture(size, decal->getFace(), decal->getStudsPerTile()); break;
   case 0: mesh = HeadMesh::createTexture(size, decal->getFace(), decal->getStudsPerTile()); break;
   case 1: mesh = TorsoMesh::createTexture(size, decal->getFace(), decal->getStudsPerTile()); break;
   case 3: mesh = SphereMesh::createTexture(size, decal->getFace(), decal->getStudsPerTile()); break;
   case 4: mesh = CylinderAlongXMesh::createTexture(size, decal->getFace(), decal->getStudsPerTile()); break;
   case 6: mesh = PBBMesh::createTexture(size, decal->getFace(), decal->getStudsPerTile()); break;
  }
 }
 float s2 = (float)sqrt(2.0);
 float ax = fabs(size.x), ay = fabs(size.y), az = fabs(size.z);
 float d = s2 * maxf(maxf(ax, ay), az);
 radius = d * 0.5f;
}

}}
