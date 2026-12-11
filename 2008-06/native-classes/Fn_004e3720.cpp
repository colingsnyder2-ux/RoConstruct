// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
// PARKED: 7278B vs 7135B target (score 22.00); regalloc cascade from the prologue (target keeps the Level* in ebx, saves ebp/edi after the append; ours saves all up front); nativeLevel/copies-hoist variants all worse.
// hand-written: RBX::ViewNew::BrickMesh::buildBevel 004e3720 (INFERRED name; 7 args). Body = server-exact unit roc_espclaude_2b8ffc226453802c
// on the native headers; face builders are Fn_004de360.cpp .. Fn_004e2040.cpp, cloneQuad is BrickMesh::appendBevelQuad 004dcaa0.
// roc-sym: ?buildBevel@BrickMesh@ViewNew@RBX@@QAEXABVVector3@G3D@@VRenderSurfaceTypes@23@VBrickColor@3@PBIPBVVector4@5@3M@Z
#include "ViewNew/QuadVolume.h"
#include "ViewNew/BrickMesh.h"
#include "v8datamodel/BrickColor.h"

extern const G3D::Vector2 flatTextureOrigin;
extern float meshBevel;   // 00972758

namespace RBX { namespace ViewNew {
template<NormalId id>
void buildBevelFace(const G3D::Vector3& size,float inset,RenderSurfaceTypes surfaceTypes,float color,
                    G3D::ReferenceCountedPointer<RenderBase::Mesh::Level>& level,unsigned* corners);   // Fn_004de360.cpp ..

static __forceinline void atlasFace(G3D::Array<G3D::Vector2>& tex,unsigned* corners,const G3D::Vector4* rectangles,const unsigned* atlasIndices,const unsigned* flags,int side,float margin)
{
    using namespace G3D;
    const Vector4& r=rectangles[atlasIndices[side]];
    Vector2 border(r.z*6.0f,r.w*6.0f); border*=margin;
    Vector2 a(r.x+border.x,r.y+border.y),b(r.x+r.z-border.x,r.y+border.y),c(r.x+r.z-border.x,r.y+r.w-border.y),d(r.x+border.x,r.y+r.w-border.y);
    if(flags[side]&1) {std::swap(a,b);std::swap(c,d);}
    if(flags[side]&2) {std::swap(a,d);std::swap(b,c);}
    if(flags[side]&4) {Vector2 t=a;a=b;b=c;c=d;d=t;}
    tex[corners[0]]=a; tex[corners[1]]=b; tex[corners[2]]=c; tex[corners[3]]=d;
}
static __forceinline void extendTexture(G3D::Array<G3D::Vector2>& tex,unsigned destination,unsigned base,unsigned other,float margin)
{
    G3D::Vector2 direction=tex[base]-tex[other];
    direction.unitize(1e-6f);
    float extent=margin*(2.0f/3.0f);
    tex[destination]=tex[base]+G3D::Vector2(direction.x*extent,direction.y*extent);
}

void BrickMesh::buildBevel(const G3D::Vector3& size, RenderSurfaceTypes surfaces, BrickColor color, const unsigned* atlasIndices, const G3D::Vector4* rectangles, const unsigned* flags, float margin)
{
    using namespace G3D;
    ReferenceCountedPointer<Level> level=new Level(RenderDevice::QUADS);
    levels.append(level);
    Vector3 half=size*0.5f;
    float palette=static_cast<float>(color.getClosestPaletteIndex());
    int quads[16];
    unsigned face[24];
    buildBevelFace<NORM_X>(half,meshBevel,surfaces,palette,level,face);
    {
    Vector2 border(rectangles[atlasIndices[3]].z*6.0f,rectangles[atlasIndices[3]].w*6.0f); border*=margin; const float& by=border.y;
    Vector2 a,b,c,d;
    a=Vector2(rectangles[atlasIndices[3]].x+border.x,rectangles[atlasIndices[3]].y+by);
    b=Vector2(rectangles[atlasIndices[3]].x+rectangles[atlasIndices[3]].z-border.x,rectangles[atlasIndices[3]].y+by);
    c=Vector2(rectangles[atlasIndices[3]].x+rectangles[atlasIndices[3]].z-border.x,rectangles[atlasIndices[3]].y+rectangles[atlasIndices[3]].w-by);
    d=Vector2(rectangles[atlasIndices[3]].x+border.x,rectangles[atlasIndices[3]].y+rectangles[atlasIndices[3]].w-by);
    if(flags[3]&1) {std::swap(a,b);std::swap(c,d);}
    if(flags[3]&2) {std::swap(a,d);std::swap(b,c);}
    if(flags[3]&4) {Vector2 t=a;a=b;b=c;c=d;d=t;}
    texCoordArray[(face)[0]]=a;
    texCoordArray[(face)[1]]=b;
    texCoordArray[(face)[2]]=c;
    texCoordArray[(face)[3]]=d;
    }
    buildBevelFace<NORM_Y>(half,meshBevel,surfaces,palette,level,face+4);
    {
    Vector2 border(rectangles[atlasIndices[4]].z*6.0f,rectangles[atlasIndices[4]].w*6.0f); border*=margin; const float& bx=border.x; const float& by=border.y;
    Vector2 a,b,c,d;
    a=Vector2(rectangles[atlasIndices[4]].x+bx,rectangles[atlasIndices[4]].y+by);
    b=Vector2(rectangles[atlasIndices[4]].x+rectangles[atlasIndices[4]].z-bx,rectangles[atlasIndices[4]].y+by);
    c=Vector2(rectangles[atlasIndices[4]].x+rectangles[atlasIndices[4]].z-bx,rectangles[atlasIndices[4]].y+rectangles[atlasIndices[4]].w-by);
    d=Vector2(rectangles[atlasIndices[4]].x+bx,rectangles[atlasIndices[4]].y+rectangles[atlasIndices[4]].w-by);
    if(flags[4]&1) {std::swap(a,b);std::swap(c,d);}
    if(flags[4]&2) {std::swap(a,d);std::swap(b,c);}
    if(flags[4]&4) {Vector2 t=a;a=b;b=c;c=d;d=t;}
    texCoordArray[(face+4)[0]]=a;
    texCoordArray[(face+4)[1]]=b;
    texCoordArray[(face+4)[2]]=c;
    texCoordArray[(face+4)[3]]=d;
    }
    buildBevelFace<NORM_Z>(half,meshBevel,surfaces,palette,level,face+8);
    {
    Vector2 border(rectangles[atlasIndices[0]].z*6.0f,rectangles[atlasIndices[0]].w*6.0f); border*=margin; const float& by=border.y;
    Vector2 a,b,c,d;
    a=Vector2(rectangles[atlasIndices[0]].x+border.x,rectangles[atlasIndices[0]].y+by);
    b=Vector2(rectangles[atlasIndices[0]].x+rectangles[atlasIndices[0]].z-border.x,rectangles[atlasIndices[0]].y+by);
    c=Vector2(rectangles[atlasIndices[0]].x+rectangles[atlasIndices[0]].z-border.x,rectangles[atlasIndices[0]].y+rectangles[atlasIndices[0]].w-by);
    d=Vector2(rectangles[atlasIndices[0]].x+border.x,rectangles[atlasIndices[0]].y+rectangles[atlasIndices[0]].w-by);
    if(flags[0]&1) {std::swap(a,b);std::swap(c,d);}
    if(flags[0]&2) {std::swap(a,d);std::swap(b,c);}
    if(flags[0]&4) {Vector2 t=a;a=b;b=c;c=d;d=t;}
    texCoordArray[(face+8)[0]]=a;
    texCoordArray[(face+8)[1]]=b;
    texCoordArray[(face+8)[2]]=c;
    texCoordArray[(face+8)[3]]=d;
    }
    buildBevelFace<NORM_X_NEG>(half,meshBevel,surfaces,palette,level,face+12);
    {const Vector4* rectangles_Cy=rectangles;const Vector4* rectangles_h=rectangles;
    Vector2 border(rectangles_h[atlasIndices[2]].z*6.0f,rectangles_h[atlasIndices[2]].w*6.0f); border*=margin; const float& bx=border.x; const float& by=border.y;
    Vector2 a,b,c,d;
    a=Vector2(rectangles[atlasIndices[2]].x+bx,rectangles_Cy[atlasIndices[2]].y+by);
    b=Vector2(rectangles[atlasIndices[2]].x+rectangles[atlasIndices[2]].z-bx,rectangles_Cy[atlasIndices[2]].y+by);
    c=Vector2(rectangles[atlasIndices[2]].x+rectangles[atlasIndices[2]].z-bx,rectangles_Cy[atlasIndices[2]].y+rectangles[atlasIndices[2]].w-by);
    d=Vector2(rectangles[atlasIndices[2]].x+bx,rectangles_Cy[atlasIndices[2]].y+rectangles[atlasIndices[2]].w-by);
    if(flags[2]&1) {std::swap(a,b);std::swap(c,d);}
    if(flags[2]&2) {std::swap(a,d);std::swap(b,c);}
    if(flags[2]&4) {Vector2 t=a;a=b;b=c;c=d;d=t;}
    texCoordArray[(face+12)[0]]=a;
    texCoordArray[(face+12)[1]]=b;
    texCoordArray[(face+12)[2]]=c;
    texCoordArray[(face+12)[3]]=d;
    }
    buildBevelFace<NORM_Y_NEG>(half,meshBevel,surfaces,palette,level,face+16);
    {const Vector4* rectangles_h=rectangles;
    Vector2 border(rectangles_h[atlasIndices[5]].z*6.0f,rectangles_h[atlasIndices[5]].w*6.0f); border*=margin;
    Vector2 a,b,c,d;
    a=Vector2(rectangles[atlasIndices[5]].x+border.x,rectangles[atlasIndices[5]].y+border.y);
    b=Vector2(rectangles[atlasIndices[5]].x+rectangles[atlasIndices[5]].z-border.x,rectangles[atlasIndices[5]].y+border.y);
    c=Vector2(rectangles[atlasIndices[5]].x+rectangles[atlasIndices[5]].z-border.x,rectangles[atlasIndices[5]].y+rectangles[atlasIndices[5]].w-border.y);
    d=Vector2(rectangles[atlasIndices[5]].x+border.x,rectangles[atlasIndices[5]].y+rectangles[atlasIndices[5]].w-border.y);
    if(flags[5]&1) {std::swap(a,b);std::swap(c,d);}
    if(flags[5]&2) {std::swap(a,d);std::swap(b,c);}
    if(flags[5]&4) {Vector2 t=a;a=b;b=c;c=d;d=t;}
    texCoordArray[(face+16)[0]]=a;
    texCoordArray[(face+16)[1]]=b;
    texCoordArray[(face+16)[2]]=c;
    texCoordArray[(face+16)[3]]=d;
    }
    buildBevelFace<NORM_Z_NEG>(half,meshBevel,surfaces,palette,level,face+20);
    {
    Vector2 border(rectangles[atlasIndices[1]].z*6.0f,rectangles[atlasIndices[1]].w*6.0f); border*=margin; const float& by=border.y;
    Vector2 a,b,c,d;
    a=Vector2(rectangles[atlasIndices[1]].x+border.x,rectangles[atlasIndices[1]].y+by);
    b=Vector2(rectangles[atlasIndices[1]].x+rectangles[atlasIndices[1]].z-border.x,rectangles[atlasIndices[1]].y+by);
    c=Vector2(rectangles[atlasIndices[1]].x+rectangles[atlasIndices[1]].z-border.x,rectangles[atlasIndices[1]].y+rectangles[atlasIndices[1]].w-by);
    d=Vector2(rectangles[atlasIndices[1]].x+border.x,rectangles[atlasIndices[1]].y+rectangles[atlasIndices[1]].w-by);
    if(flags[1]&1) {std::swap(a,b);std::swap(c,d);}
    if(flags[1]&2) {std::swap(a,d);std::swap(b,c);}
    if(flags[1]&4) {Vector2 t=a;a=b;b=c;c=d;d=t;}
    texCoordArray[(face+20)[0]]=a;
    texCoordArray[(face+20)[1]]=b;
    texCoordArray[(face+20)[2]]=c;
    texCoordArray[(face+20)[3]]=d;
    }
    if(meshBevel>0) {
        unsigned copies[24];
        for(int i=0;i<24;++i)
            copies[i]=allocVertex(visibleGeometry.vertexArray[face[i]],visibleGeometry.normalArray[face[i]],texCoordArray[face[i]],true);
        // UV extrapolation and join topology follow the native geometry API trace.
        extendTexture(texCoordArray,copies[3],copies[7],copies[6],margin);
        extendTexture(texCoordArray,copies[2],copies[4],copies[5],margin);
        extendTexture(texCoordArray,copies[23],copies[4],copies[7],margin);
        extendTexture(texCoordArray,copies[22],copies[5],copies[6],margin);
        extendTexture(texCoordArray,copies[15],copies[5],copies[4],margin);
        extendTexture(texCoordArray,copies[14],copies[6],copies[7],margin);
        extendTexture(texCoordArray,copies[11],copies[6],copies[5],margin);
        extendTexture(texCoordArray,copies[10],copies[7],copies[4],margin);
        extendTexture(texCoordArray,copies[1],copies[17],copies[16],margin);
        extendTexture(texCoordArray,copies[0],copies[18],copies[19],margin);
        extendTexture(texCoordArray,copies[9],copies[18],copies[17],margin);
        extendTexture(texCoordArray,copies[8],copies[19],copies[16],margin);
        extendTexture(texCoordArray,copies[13],copies[19],copies[18],margin);
        extendTexture(texCoordArray,copies[12],copies[16],copies[17],margin);
        extendTexture(texCoordArray,copies[21],copies[16],copies[19],margin);
        extendTexture(texCoordArray,copies[20],copies[17],copies[18],margin);
        level->indexArray.append(copies[3],copies[2],copies[4],copies[7]);
        level->indexArray.append(copies[11],copies[10],copies[7],copies[6]);
        level->indexArray.append(copies[6],copies[5],copies[15],copies[14]);
        level->indexArray.append(copies[5],copies[4],copies[23],copies[22]);
        appendBevelQuad(level,face[10],face[9],face[0],face[3],quads+0);
        extendTexture(texCoordArray,quads[0+3],face[10],face[11],margin);
        extendTexture(texCoordArray,quads[0+2],face[9],face[8],margin);
        appendBevelQuad(level,face[2],face[1],face[20],face[23],quads+4);
        extendTexture(texCoordArray,quads[4+3],face[2],face[3],margin);
        extendTexture(texCoordArray,quads[4+2],face[1],face[0],margin);
        appendBevelQuad(level,face[22],face[21],face[12],face[15],quads+8);
        extendTexture(texCoordArray,quads[8+3],face[22],face[23],margin);
        extendTexture(texCoordArray,quads[8+2],face[21],face[20],margin);
        appendBevelQuad(level,face[14],face[13],face[8],face[11],quads+12);
        extendTexture(texCoordArray,quads[12+3],face[14],face[15],margin);
        extendTexture(texCoordArray,quads[12+2],face[13],face[12],margin);
        level->indexArray.append(copies[17],copies[16],copies[21],copies[20]);
        level->indexArray.append(copies[13],copies[12],copies[16],copies[19]);
        level->indexArray.append(copies[9],copies[8],copies[19],copies[18]);
        level->indexArray.append(copies[1],copies[0],copies[18],copies[17]);
        level->indexArray.append(copies[7],copies[10],copies[3],copies[3]);
        level->indexArray.append(copies[4],copies[2],copies[23],copies[23]);
        level->indexArray.append(copies[5],copies[22],copies[15],copies[15]);
        level->indexArray.append(copies[11],copies[6],copies[14],copies[14]);
        level->indexArray.append(copies[16],copies[12],copies[21],copies[21]);
        level->indexArray.append(copies[13],copies[19],copies[8],copies[8]);
        level->indexArray.append(copies[0],copies[9],copies[18],copies[18]);
        level->indexArray.append(copies[17],copies[20],copies[1],copies[1]);
        // Each retained join index gains one reference; release the 24 temporary clones.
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
        for(int i=0;i<24;++i) allocVertex(copies[i],static_cast<unsigned>(-1));
    }
}
}}
