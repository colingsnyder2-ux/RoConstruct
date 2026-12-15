// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
// PARKED: 2281B vs 2275B target (extra callee-saved ebx: zero hoisted before the Level new); register-allocation diff only, ~99.7%.
// hand-written: RBX::ViewNew::BrickMesh::buildPlain 004e2c80 (INFERRED name; 2275 bytes, ctor helper of BrickMesh 004e53c0).
// Body = the server-exact unit roc_espclaude_f7a520dca9a7cb3a (mined byte-exact) on the native headers; the six face builders
// 004de360..004e2040 are Fn_004de360.cpp .. Fn_004e2040.cpp (buildBevelFace<NormalId>). meshBevel 972758 is the mutable bevel global.
// roc-sym: ?buildPlain@BrickMesh@ViewNew@RBX@@QAEXABVVector3@G3D@@VRenderSurfaceTypes@23@VBrickColor@3@@Z
#include "ViewNew/QuadVolume.h"
#include "ViewNew/BrickMesh.h"
#include "v8datamodel/BrickColor.h"

extern const G3D::Vector2 flatTextureOrigin;
extern float meshBevel;   // 00972758 (OneBuildDataZero)

namespace RBX { namespace ViewNew {
template<NormalId id>
void buildBevelFace(const G3D::Vector3& size,float inset,RenderSurfaceTypes surfaceTypes,float color,
                    G3D::ReferenceCountedPointer<RenderBase::Mesh::Level>& level,unsigned* corners);   // Fn_004de360.cpp ..

void BrickMesh::buildPlain(const G3D::Vector3& size, RenderSurfaceTypes surfaceTypes, BrickColor color)
{
 using namespace G3D;
  ReferenceCountedPointer<Level> level=new Level(RenderDevice::QUADS);
 Level* nativeLevel=level.getPointer();
 levels.append(level);
 Vector3 half=size*0.5f;
 float palette=static_cast<float>(color.getClosestPaletteIndex());
 unsigned face[24];
 buildBevelFace<NORM_X>(half,meshBevel,surfaceTypes,palette,level,face);
 buildBevelFace<NORM_Y>(half,meshBevel,surfaceTypes,palette,level,face+4);
 buildBevelFace<NORM_Z>(half,meshBevel,surfaceTypes,palette,level,face+8);
 buildBevelFace<NORM_X_NEG>(half,meshBevel,surfaceTypes,palette,level,face+12);
 buildBevelFace<NORM_Y_NEG>(half,meshBevel,surfaceTypes,palette,level,face+16);
 buildBevelFace<NORM_Z_NEG>(half,meshBevel,surfaceTypes,palette,level,face+20);
 if(meshBevel>0) {
 Vector2 uv;
  uv.y=flatTextureOrigin.y;
  uv.x=palette*(1.0f/32.0f)+flatTextureOrigin.x;
  unsigned copies[24];
  for(int i=0;i<24;++i)copies[i]=allocVertex(visibleGeometry.vertexArray[face[i]],visibleGeometry.normalArray[face[i]],uv,true);
  nativeLevel->indexArray.append(copies[3],copies[2],copies[4],copies[7]);
  nativeLevel->indexArray.append(copies[11],copies[10],copies[7],copies[6]);
  nativeLevel->indexArray.append(copies[6],copies[5],copies[15],copies[14]);
  nativeLevel->indexArray.append(copies[5],copies[4],copies[23],copies[22]);
  nativeLevel->indexArray.append(copies[10],copies[9],copies[0],copies[3]);
  nativeLevel->indexArray.append(copies[2],copies[1],copies[20],copies[23]);
  nativeLevel->indexArray.append(copies[12],copies[15],copies[22],copies[21]);
  nativeLevel->indexArray.append(copies[14],copies[13],copies[8],copies[11]);
  nativeLevel->indexArray.append(copies[17],copies[16],copies[21],copies[20]);
  nativeLevel->indexArray.append(copies[13],copies[12],copies[16],copies[19]);
  nativeLevel->indexArray.append(copies[9],copies[8],copies[19],copies[18]);
  nativeLevel->indexArray.append(copies[1],copies[0],copies[18],copies[17]);
  nativeLevel->indexArray.append(copies[7],copies[10],copies[3],copies[3]);
  nativeLevel->indexArray.append(copies[4],copies[2],copies[23],copies[23]);
  nativeLevel->indexArray.append(copies[5],copies[22],copies[15],copies[15]);
  nativeLevel->indexArray.append(copies[11],copies[6],copies[14],copies[14]);
  nativeLevel->indexArray.append(copies[16],copies[12],copies[21],copies[21]);
  nativeLevel->indexArray.append(copies[13],copies[19],copies[8],copies[8]);
  nativeLevel->indexArray.append(copies[0],copies[9],copies[18],copies[18]);
  nativeLevel->indexArray.append(copies[17],copies[20],copies[1],copies[1]);
  allocVertex(copies[3],1);
  allocVertex(copies[2],1);
  allocVertex(copies[4],1);
  allocVertex(copies[7],1);
  allocVertex(copies[11],1);
  allocVertex(copies[10],1);
  allocVertex(copies[7],1);
  allocVertex(copies[6],1);
  allocVertex(copies[6],1);
  allocVertex(copies[5],1);
  allocVertex(copies[15],1);
  allocVertex(copies[14],1);
  allocVertex(copies[5],1);
  allocVertex(copies[4],1);
  allocVertex(copies[23],1);
  allocVertex(copies[22],1);
  allocVertex(copies[10],1);
  allocVertex(copies[9],1);
  allocVertex(copies[0],1);
  allocVertex(copies[3],1);
  allocVertex(copies[2],1);
  allocVertex(copies[1],1);
  allocVertex(copies[20],1);
  allocVertex(copies[23],1);
  allocVertex(copies[12],1);
  allocVertex(copies[15],1);
  allocVertex(copies[22],1);
  allocVertex(copies[21],1);
  allocVertex(copies[14],1);
  allocVertex(copies[13],1);
  allocVertex(copies[8],1);
  allocVertex(copies[11],1);
  allocVertex(copies[17],1);
  allocVertex(copies[16],1);
  allocVertex(copies[21],1);
  allocVertex(copies[20],1);
  allocVertex(copies[13],1);
  allocVertex(copies[12],1);
  allocVertex(copies[16],1);
  allocVertex(copies[19],1);
  allocVertex(copies[9],1);
  allocVertex(copies[8],1);
  allocVertex(copies[19],1);
  allocVertex(copies[18],1);
  allocVertex(copies[1],1);
  allocVertex(copies[0],1);
  allocVertex(copies[18],1);
  allocVertex(copies[17],1);
  allocVertex(copies[7],1);
  allocVertex(copies[10],1);
  allocVertex(copies[3],1);
  allocVertex(copies[3],1);
  allocVertex(copies[4],1);
  allocVertex(copies[2],1);
  allocVertex(copies[23],1);
  allocVertex(copies[23],1);
  allocVertex(copies[5],1);
  allocVertex(copies[22],1);
  allocVertex(copies[15],1);
  allocVertex(copies[15],1);
  allocVertex(copies[11],1);
  allocVertex(copies[6],1);
  allocVertex(copies[14],1);
  allocVertex(copies[14],1);
  allocVertex(copies[16],1);
  allocVertex(copies[12],1);
  allocVertex(copies[21],1);
  allocVertex(copies[21],1);
  allocVertex(copies[13],1);
  allocVertex(copies[19],1);
  allocVertex(copies[8],1);
  allocVertex(copies[8],1);
  allocVertex(copies[0],1);
  allocVertex(copies[9],1);
  allocVertex(copies[18],1);
  allocVertex(copies[18],1);
  allocVertex(copies[17],1);
  allocVertex(copies[20],1);
  allocVertex(copies[1],1);
  allocVertex(copies[1],1);
  for(int i=0;i<24;++i)allocVertex(copies[i],static_cast<unsigned>(-1));
 }
}
}}
