// 2008-06 native G3DGModule (inactive): upstream tools/libs/g3d-6.09/source/GLG3Dcpp/GModule.cpp, verbatim.
#line 1 ".\\glg3dcpp\\GModule.cpp"
/**
 @file GModule.cpp

 @maintainer Morgan McGuire, morgan3d@users.sourceforge.net

 @created 2006-04-22
 @edited  2006-04-22
*/

#include "GLG3D/GModule.h"
#include "GLG3D/RenderDevice.h"

namespace G3D {


GModuleManagerRef GModuleManager::create() {
    return new GModuleManager();
}


GModuleManager::GModuleManager() : m_locked(false), m_size(0), m_removeAll(false) {
}


int GModuleManager::size() const {
    return m_size;
}


const GModuleRef& GModuleManager::operator[](int i) const {
    debugAssert(i >= 0 && i < m_size);
    for (int p = NUM_PRIORITY - 1; p >= 0; --p) {
        if (i < m_moduleArray[p].size()) {
            return m_moduleArray[p][i];
        } else {
            // Look in the next array.  We are guaranteed
            // not to underflow by the assertion above.
            i -= m_moduleArray[p].size();
        }
    }

    static GModuleRef tmp;
    return tmp;
}


void GModuleManager::beginLock() {
    debugAssert(! m_locked);
    m_locked = true;
}


void GModuleManager::endLock() {
    debugAssert(m_locked);
    m_locked = false;

    // Process add list
    for (int i = 0; i < m_addList.size(); ++i) {
        add(m_addList[i].module, m_addList[i].priority);
    }
    m_addList.clear();

    // Process remove list
    for (int i = 0; i < m_removeList.size(); ++i) {
        remove(m_removeList[i]);
    }
    m_removeList.clear();

    if (m_removeAll) {
        clear();
        m_removeAll = false;
    }
}


void GModuleManager::remove(const GModuleRef& m) {
    if (m_locked) {
        m_removeList.append(m);
    } else {
        for (int p = 0; p < NUM_PRIORITY; ++p) {
            int j = m_moduleArray[p].findIndex(m);
            if (j != -1) {
                m_moduleArray[p].fastRemove(j);
                --m_size;
                return;
            }
        }
        debugAssertM(false, "Removed a GModule that was not in the manager.");
    }
}


void GModuleManager::add(const GModuleRef& m, EventPriority p) {
    debugAssert(p >= LOW_PRIORITY && p <= HIGH_PRIORITY);
    if (m_locked) {
        m_addList.append(Add(m, p));
    } else {
        ++m_size;
        m_moduleArray[p].append(m);
    }
}


void GModuleManager::clear() {
    if (m_locked) {
        m_removeAll = true;
    } else {
        for (int p = 0; p < NUM_PRIORITY; ++p) {
            m_moduleArray[p].clear();
        }
    }
}

// Iterate through all modules in priority order.
// This same iteration code is used to implement
// all GModule methods concisely.
#define ITERATOR(body)\
    beginLock();\
    for (int p = NUM_PRIORITY - 1; p >= 0; --p) {\
        Array<GModuleRef>& array = m_moduleArray[p];\
        for (int i = array.size() - 1; i >= 0; --i) {\
            body;\
        }\
    }\
    endLock();

void GModuleManager::getPosedModel(
    Array<PosedModelRef>& posedArray, 
    Array<PosedModel2DRef>& posed2DArray) {

    ITERATOR(array[i]->getPosedModel(posedArray, posed2DArray));
}


void GModuleManager::onSimulation(RealTime rdt, SimTime sdt, SimTime idt) {
    ITERATOR(array[i]->onSimulation(rdt, sdt, idt));
}

bool GModuleManager::onEvent(const GEvent& event) {
    // if the event is ever consumed, abort iteration
    ITERATOR(if (array[i]->onEvent(event)) { endLock(); return true; });
    return false;
}

void GModuleManager::onUserInput(UserInput* ui) {
    ITERATOR(array[i]->onUserInput(ui));
}

void GModuleManager::onNetwork() {
    ITERATOR(array[i]->onNetwork());
}

void GModuleManager::onLogic() {
    ITERATOR(array[i]->onLogic());
}

#undef ITERATOR


bool GModuleManager::onEvent(const GEvent& event, GModuleManagerRef& a, GModuleManagerRef& b) {
    a->beginLock();
    b->beginLock();

    for (int p = NUM_PRIORITY - 1; p >= 0; --p) {

        // Process each, interlaced
        for (int k = 0; k < 2; ++k) {
            Array<GModuleRef>& array = 
                (k == 0) ?
                    a->m_moduleArray[p] :
                    b->m_moduleArray[p];
                
            for (int i = array.size() - 1; i >= 0; --i) {
                if (array[i]->onEvent(event)) {
                    b->endLock();
                    a->endLock();
                    return true;
                }
            }
        }

    }
    
    b->endLock();
    a->endLock();

    return false;
}


} // G3D

// 2008-06 native G3DRenderbuffer (inactive): upstream tools/libs/g3d-6.09/source/GLG3Dcpp/Renderbuffer.cpp, verbatim.
#line 1 ".\\glg3dcpp\\Renderbuffer.cpp"
/**
@file Renderbuffer.cpp

@maintainer Daniel Hilferty, djhilferty@users.sourceforge.net

@cite http://oss.sgi.com/projects/ogl-sample/registry/EXT/framebuffer_object.txt

@created 2006-01-07
@edited  2006-02-14
*/

#include "GLG3D/Renderbuffer.h"
#include "GLG3D/glcalls.h"
#include "GLG3D/TextureFormat.h"

namespace G3D {


/////////////////////////////////////////////////////////////////////////////

Renderbuffer::Renderbuffer (	
    const std::string&			_name, 
    const GLuint				_imageID,
    const G3D::TextureFormat*	_format, 
    const int					_width, 
    const int					_height) : 
    mName(_name),
    mImageID(_imageID),
    mFormat(_format),
    mWidth(_width),
    mHeight(_height) {

    // Intentionally empty
}


Renderbuffer::~Renderbuffer () {
    glDeleteRenderbuffersEXT(1, &mImageID);
}


RenderbufferRef Renderbuffer::fromGLRenderbuffer(
    const std::string&			_name, 
    const GLuint				_imageID,
    const G3D::TextureFormat	*_format) {

    GLint w, h;

    // Extract the width and height
    glGetRenderbufferParameterivEXT (GL_RENDERBUFFER_EXT, GL_RENDERBUFFER_WIDTH_EXT, &w);
    glGetRenderbufferParameterivEXT (GL_RENDERBUFFER_EXT, GL_RENDERBUFFER_WIDTH_EXT, &h);
    debugAssertGLOk();

    // Create new renderbuffer
    return new Renderbuffer(_name, _imageID, _format, w, h);
}


RenderbufferRef Renderbuffer::createEmpty(
    const std::string&			_name, 
    const G3D::TextureFormat*   _format, 
    const int					_width, 
    const int					_height) {
    // New Renderbuffer ID
    GLuint _imageID;

    // Save old renderbuffer state
    GLint origBuffer;
    glGetIntegerv(GL_RENDERBUFFER_BINDING_EXT, &origBuffer);

    // Generate buffer
    glGenRenderbuffersEXT (1, &_imageID);
    debugAssertGLOk();

    // Bind the buffer
    glBindRenderbufferEXT (GL_RENDERBUFFER_EXT, _imageID);
    debugAssertGLOk();

    // Allocate storage for it
    glRenderbufferStorageEXT(GL_RENDERBUFFER_EXT, _format->OpenGLFormat, _width, _height);

    // Check for successful generation (ie, no INVALID_OPERATION)
    debugAssertGLOk();

    // Restore renderbuffer state
    glBindRenderbufferEXT (GL_RENDERBUFFER_EXT, origBuffer);
    debugAssertGLOk();

    // Create new renderbuffer
    return new Renderbuffer(_name, _imageID, _format, _width, _height);
}

} // End Namespace G3D

// 2008-06 native CylinderTransform (inactive): bodies of the server-exact analogs 004fdbd0.
#undef OGRE_NONCLIENT_BUILD
#include "OgreAuto/CylinderTransform2008.h"
#include <OgreVector2.h>
#include <OgreVector3.h>
#include "G3D/Vector2.h"
#include "G3D/Vector2int16.h"
#include "G3D/Vector3.h"
#include <stddef.h>
#include <cmath>



void CylinderTransform::operator()(G3D::Vector3& vertex,G3D::Vector3& normal,G3D::Vector2& tex,const G3D::Vector3& radius,const G3D::Vector2int16& index)const{
 float angleX=vertex.x/radius.x*0.7853981852531433f;
 float angleY=float(index.y-steps+1)*1.5707963705062866f/float(steps-1);
 vertex.x=(radius.x-(1-cosf(angleY))*bevel)*sinf(angleX);
 if(index.y>=steps)vertex.y=radius.y-(1-sinf(angleY))*bevel;
 else vertex.y=(sinf(angleY)+1)*bevel-radius.y;
 vertex.z=(radius.z-(1-cosf(angleY))*bevel)*cosf(angleX);
 normal.x=cosf(angleY)*sinf(angleX);
 normal.y=sinf(angleY);
 normal.z=cosf(angleY)*cosf(angleX);
 float arc=1.5707963705062866f*bevel;float factor=arc/(radius.y+arc-bevel);
 if(index.y>=steps)tex.y*=factor;
 else tex.y=2*radius.y-(1-(tex.y-radius.y)/radius.y)*radius.y*factor;
}

// 2008-06 PBBMesh surface constructor; shadow accessor profile inferred from 004f4cb0.
#include "ViewNew/PBBMesh.h"
#include "ViewNewBrickBuild2008/BrickMeshCache2008.h"
#include "RenderLib/ViewBase2008.h"

namespace RBX
{
	namespace ViewNew
	{
		PBBMesh::PBBMesh(const G3D::Vector3& size, RenderSurfaceTypes surfaceTypes)
		{
			{
				G3D::ReferenceCountedPointer<RenderBase::Mesh::Level> level = new RenderBase::Mesh::Level(G3D::RenderDevice::QUADS);
				levels.push_back(level);

				PBBBuilder builder(level, size, surfaceTypes);
				builder.build(LevelBuilder::Surface);
			}

			if (ViewBase::getShadowsEnabled())
				buildShadowBox(size * 0.5f, shadowVertices, shadowIndices);
		}
	}
}
