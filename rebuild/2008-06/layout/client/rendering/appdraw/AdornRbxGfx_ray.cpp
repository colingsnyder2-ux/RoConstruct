// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast (bare cl, no forced includes)
// AdornRbxGfx::ray (2008-06 006735a0): exact against the shipped binary.
// Local declarations below are the class layout this body was proved against (not the shared header's names).
#include "RbxGraphics/Adorn2008.h"
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>
#include <OgreEntity.h>
#include <OgreSubEntity.h>
#include <OgreManualObject.h>
#include <OgreMesh.h>
#include <OgreSubMesh.h>
#include <OgreStringConverter.h>
#include <OgreResourceGroupManager.h>
#include <OgreSphere.h>
#include <OgreMaterial.h>
namespace Ogre {
class AdornQuadric {
public:
    int normals;
    bool textureCoords;
    int orientation;
    int drawStyle;
    ColourValue colour;
    Vector3 offset;
    AdornQuadric(); 
    void setOffset(const Vector3&); 
    ManualObject* cylinder(SceneManager*,const String&,ManualObject*,float,float,float,int,int);
    ManualObject* disk(SceneManager*,const String&,ManualObject*,float,float,int,int);
};
}
namespace Ogre {
class VisualEngine;
class RbxSubEntity : public SubEntity, public ShadowCaster {
public:
    virtual ~RbxSubEntity();
    virtual void setFloat138(float);
    virtual float getFloat138() const;
    void setLodMesh(unsigned int, SubMesh*); 
    SubMesh* getLodMesh(unsigned int);       
    void setLod(unsigned int);              
};
class RbxSceneNode : public SceneNode {
    typedef std::map<unsigned long, Matrix4*> TransformMap;
    mutable TransformMap transforms;
public:
    RbxSceneNode(SceneManager*, const String&);
    virtual ~RbxSceneNode();
    virtual void setTransform(unsigned long, const Matrix4&);
    virtual const Matrix4& getTransform(unsigned long) const;
    virtual bool hasTransform(unsigned long) const;
    virtual void setSphere(unsigned long, const Sphere&);
    virtual const Sphere& getSphere(unsigned long) const;
};
class RbxEntityEntry; 
class RbxEntity : public Entity {
    void* field274;
    bool field278, field279, field27a;
    AxisAlignedBox field27c;
    float field29c;
    int field2a0;
    std::vector<RbxEntityEntry> field2a4;
public:
    RbxEntity();
    virtual ~RbxEntity();
    void setMesh(MeshPtr);                 
    void setContext18(void*);              
    RbxSubEntity* addSubEntity(SubMesh*, unsigned int); 
    void mergeBounds(AxisAlignedBox);      
};
}
namespace Ogre {
class RbxFont { public: ~RbxFont(); };
SharedPtr<RbxFont> loadRbxFont(const std::string&); 
}
namespace RBX {
class AdornContextView { public:
    Ogre::SceneManager* sceneManager() {return *(Ogre::SceneManager**)((char*)this+4);}
    Ogre::Camera* camera() {return *(Ogre::Camera**)((char*)this+8);}
    void* renderContext() {return (char*)this+0x18;}
};
extern Ogre::SharedPtr<Ogre::RbxFont> nativeAdornFont; 
extern int nativeAdornCount; 
std::string nativeResolveFile(const char*); 
class AdornRbxGfx : public Adorn {
public:
    AdornContextView* engine;                         
    std::string label;                    
    Ogre::MaterialPtr textureMaterial;    
    Ogre::SceneNode* root;                
    Ogre::RbxSceneNode* renderNode;        
    Ogre::MaterialPtr solidMaterial;      
    int particleCount;                    
    std::vector<Ogre::RbxSubEntity*> freeSubEntities; 
    std::vector<Ogre::RbxSubEntity*> activeSubEntities; 
    typedef std::map<std::string,Ogre::MeshPtr> MeshCache;
    MeshCache meshes;                     
    Ogre::RbxEntity* entity;               
    Ogre::SceneNode* explosionRoot;        
    std::vector<Ogre::SceneNode*> explosionNodes; 
    typedef std::map<std::string,Ogre::SceneNode*> NodeCache;
    NodeCache explosions;                 
    Ogre::SceneNode* sparkleRoot;          
    std::vector<Ogre::SceneNode*> sparkleNodes; 
    NodeCache sparkles;                    
    G3D::CoordinateFrame coordinateFrame; 
    AdornRbxGfx(AdornContextView*);
    virtual ~AdornRbxGfx();
		virtual G3D::ReferenceCountedPointer<TextureProxyBase> createTextureProxy(const std::string& filename);
		virtual void prepareRenderPass();
		virtual void finishRenderPass();
		virtual G3D::Rect2D getViewport() const;
		virtual int getWidth() const;
		virtual int getHeight() const;
		virtual void setTexture(int id, G3D::ReferenceCountedPointer<TextureProxyBase> _texture);
		virtual G3D::Rect2D getTextureSize(G3D::ReferenceCountedPointer<TextureProxyBase> _texture) const;
		virtual void line2d(const G3D::Vector2& p0, const G3D::Vector2& p1, const G3D::Color4& color) const;
		virtual void outlineRect2d(const G3D::Rect2D& rect, float thick, const G3D::Color4& color) const;
		virtual void rect2d(const G3D::Rect2D& rect, const G3D::Color4& color) const;
		virtual G3D::Vector2 get2DStringBounds(const std::string& s, double size, Spacing spacing) const;
		virtual G3D::Vector2 drawFont2D(const std::string& s, const G3D::Vector2& pos2d, double size, const G3D::Color4& color, const G3D::Color4& outline, XAlign xalign, YAlign yalign, Spacing spacing) const;
		virtual void setObjectToWorldMatrix(const G3D::CoordinateFrame& c);
		virtual void setColor(const G3D::Color4& color);
		virtual void box(const G3D::AABox& box, const G3D::Color4& solidColor, const G3D::Color4& wireColor);
		virtual void sphere(const G3D::Sphere& sphere, const G3D::Color4& solidColor, const G3D::Color4& wireColor);
		virtual void explosion(const G3D::Sphere& sph, const G3D::Color4& solidColor, const G3D::Color4& wireColor);
		virtual void sparkle(); 
		virtual void cylinderAlongX(float radius, float length, const G3D::Color4& solidColor, const G3D::Color4& wireColor);
		virtual void ray(const G3D::Ray& ray, const G3D::Color4& color, float scale);
		virtual void lineSegment(const G3D::LineSegment& lineSegment, const G3D::Color4& color, float scale);
		virtual void axes(const G3D::Color4& xColor, const G3D::Color4& yColor, const G3D::Color4& zColor, float scale);
		virtual void quad(const G3D::Vector3& v0, const G3D::Vector3& v1, const G3D::Vector3& v2, const G3D::Vector3& v3, const G3D::Color4& color);
    Ogre::MeshPtr findMesh(std::string); 
    void localMatrix(Ogre::Matrix4&,const Ogre::Vector3&,const Ogre::Vector3&,const Ogre::Quaternion&); 
    std::string uniqueName(); 
    void updateColor(const G3D::Color4&,bool); 
    void worldMatrix(Ogre::Matrix4&); 
    void drawMesh(const Ogre::MeshPtr&,const Ogre::Matrix4&,const Ogre::MaterialPtr&); 
    Ogre::SceneManager* sceneManager() {return engine->sceneManager();}
};
typedef char NativeAdornSize[sizeof(AdornRbxGfx)==0x144?1:-1];
typedef char NativeEntitySize[sizeof(Ogre::RbxEntity)==0x2bc?1:-1];
typedef char NativeSceneNodeSize[sizeof(Ogre::RbxSceneNode)==0x248?1:-1];
void AdornRbxGfx::ray(const G3D::Ray& value,const G3D::Color4& color,float) {
    updateColor(color,false);
    Ogre::AdornQuadric unusedQuadric;
    std::string key("ray0001");
    Ogre::MeshPtr mesh=findMesh(key);
    if(mesh.isNull()) {
        Ogre::AdornQuadric quadric;
        Ogre::ManualObject* object=quadric.cylinder(sceneManager(),uniqueName(),0,0.05f,0.05f,1,12,1);
        quadric.setOffset(Ogre::Vector3(0,0,1));
        quadric.cylinder(sceneManager(),uniqueName(),object,0.15f,0,0.3f,12,1);
        quadric.orientation=1;
        quadric.disk(sceneManager(),uniqueName(),object,0,0.15f,12,1);
        quadric.setOffset(Ogre::Vector3(0,0,0));
        quadric.disk(sceneManager(),uniqueName(),object,0,0.05f,12,1);
        for(int i=0;i<4;++i)
            object->setMaterialName(i,textureMaterial->getName());
        mesh=object->convertToMesh(sceneManager()->getName()+"amsh"+Ogre::StringConverter::toString(meshes.size()),Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);
        meshes[key]=mesh;
        Ogre::Mesh* rawMesh=mesh.getPointer();
        float radius=rawMesh->getBoundingSphereRadius();
        Ogre::Sphere parameter(rawMesh->getBounds().getCenter(),radius);
        for(int i=0;i<mesh->getNumSubMeshes();++i) {
            renderNode->setSphere(reinterpret_cast<unsigned long>(mesh->getSubMesh((unsigned short)i)),parameter);
        }
    }
    float length=std::sqrt(value.direction.x*value.direction.x+value.direction.y*value.direction.y+value.direction.z*value.direction.z)*0.7692307829856873f;
    Ogre::Quaternion rotation=Ogre::Vector3(0,0,1).getRotationTo(Ogre::Vector3(value.direction.x,value.direction.y,value.direction.z),Ogre::Vector3::ZERO);
    Ogre::Matrix4 world;
    localMatrix(world,Ogre::Vector3(value.origin.x,value.origin.y,value.origin.z),Ogre::Vector3(length*0.5f,length*0.5f,length),rotation);
    drawMesh(mesh,world,textureMaterial);
}
}

