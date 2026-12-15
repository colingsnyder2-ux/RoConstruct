// native-flags: /O2 /GS- /EHsc /MD /fp:fast /I{headers}/../../../tools/libs/g3d-6.09/source /I{headers}/../../../tools/libs/g3d-6.09/source /I{headers}/../../../tools/rbxgs/Client/App
#include "G3D/Vector3.h"
#include "G3D/Color3.h"
#include "G3D/Color4.h"
#include "G3D/CoordinateFrame.h"
#include "G3D/Ray.h"
#include "G3D/LineSegment.h"
#include <string>
namespace G3D { class Rect2D; class AABox; class Sphere; class Vector2; template<class T> class ReferenceCountedPointer; }
template<class T> inline T roc_val(T v){return v;}
namespace RBX {
class TextureProxyBase;
class __declspec(novtable) Adorn {
public:
 enum Spacing {PROPORTIONAL_SPACING,FIXED_SPACING};enum XAlign{XALIGN_RIGHT,XALIGN_LEFT,XALIGN_CENTER};enum YAlign{YALIGN_TOP,YALIGN_BASELINE,YALIGN_CENTER,YALIGN_BOTTOM};
 virtual ~Adorn();
 virtual void createTextureProxy()=0;
 virtual void prepareRenderPass()=0;virtual void finishRenderPass()=0;virtual void getViewport()const=0;virtual int getWidth()const=0;virtual int getHeight()const=0;
 virtual void setTexture()=0;virtual void getTextureSize()const=0;
 virtual void line2d()const=0;virtual void outlineRect2d()const=0;virtual void rect2d()const=0;
 virtual void get2DStringBounds()const=0;virtual void drawFont2D()const=0;
 virtual void setObjectToWorldMatrix(const G3D::CoordinateFrame&)=0;virtual void setColor(const G3D::Color4&)=0;
 virtual void box()=0;virtual void sphere()=0;virtual void explosion()=0;
 virtual void cylinderAlongX(float,float,const G3D::Color4&,const G3D::Color4&)=0;virtual void ray(const G3D::Ray&,const G3D::Color4&,float)=0;virtual void lineSegment(const G3D::LineSegment&,const G3D::Color4&,float)=0;
};
class Instance {public: virtual ~Instance();char opaque[0x104-4];Instance*parent; Instance* getParent() const { return parent; }};
class Body {public: char opaque[0x94];G3D::CoordinateFrame frame;void updatePV()const;const G3D::CoordinateFrame&getCoordinateFrame()const{updatePV();return frame;}};
class Humanoid:public Instance {public: Body*getTorsoBody();};
class RayQuery {public: G3D::Vector3 raycast(Instance*,G3D::Ray);};
RayQuery* __cdecl findRayQuery(Instance*);
G3D::LineSegment __cdecl segmentFrom(const G3D::Vector3&,const G3D::Vector3&);
class DrawAdorn {public: static void cylinder(Adorn*,const G3D::CoordinateFrame&,int,float,float,const G3D::Color3&);};
class Name;class Primitive;
class INamed {public: virtual const Name&getName()const=0;};
class HitTestFilter {public: enum Result{STOP_TEST,IGNORE_PRIM,INCLUDE_PRIM};virtual Result filterResult(const Primitive*)const=0;};
class Part;
class PartInstance:public Instance {public: const Part&getPart()const;bool isDescendantOf(const Instance*a)const{if(a==parent)return true;if(!parent)return false;return parent->isDescendantOf(a);}};
class PartArray {public: PartInstance**data;int count,capacity;void resize(int,bool);int size()const{return count;}PartInstance**getCArray(){return data;}};
struct Extents {G3D::Vector3 low,high;Extents(const G3D::Vector3&l,const G3D::Vector3&h):low(l),high(h){}};
class Query {public: void collect(const Extents&,PartInstance*,PartArray*);};
Query* __cdecl findQuery(Instance*);
void __cdecl selectionBox(const Part&,Adorn*,const G3D::Color4&);
namespace HUMAN {
class HumanoidState:public INamed,public HitTestFilter {public: Humanoid*humanoid;char reserved[8];PartArray parts;bool checkNearObstruction(Adorn*);};
bool HumanoidState::checkNearObstruction(Adorn*adorn){
 const G3D::CoordinateFrame&frame=humanoid->getTorsoBody()->getCoordinateFrame();
 Query*query=findQuery(humanoid);
 G3D::Vector3 center=frame.translation+frame.lookVector()*2.0f*0.5f;
 Extents bounds(center-G3D::Vector3(1,2.7f,1),center+G3D::Vector3(1,0,1));
 parts.resize(0,false);
 query->collect(bounds,0,&parts);
 Instance*character=humanoid->parent;
 int count=parts.size();
 for(int i=0;i<count;++i){
  PartInstance*part=parts.getCArray()[i];
  if(!part->isDescendantOf(character)){
   if(adorn)selectionBox(part->getPart(),adorn,G3D::Color4(G3D::Vector3::unitX(),1));
   return true;
  }
 }
 if(adorn){
  adorn->setObjectToWorldMatrix(G3D::CoordinateFrame());
  adorn->box(G3D::AABox(bounds.low,bounds.high),G3D::Color4(1,.2f,.2f,.5f),G3D::Color4::zero());
 }
 return false;
}
}
}
