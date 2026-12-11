// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// 004eb190 public: virtual class G3D::ReferenceCountedPointer<class RBX::RenderBase::MaterialBase> __thiscall RBX::ViewNew::Part::getMaterial(void) as its own unit (template mode, extract_fn.py; includes from Part.cpp), no afx prelude.
#undef OGRE_NONCLIENT_BUILD
#define NOMINMAX
#define NATIVE_HUMANOID2008_DONOR_CONNECTOR
#include <winsock2.h>
#include "util/NativeContentProvider.h"
#include "ViewNew/PartChunk.h"
#include "v8tree/Service.h"
#include "RenderLib/ViewBase2008.h"
#include "RenderLib/Material2008.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/ModelInstance.h"
#include "v8datamodel/Clothing.h"
#include "v8datamodel/custommesh.h"
#include "humanoid/Humanoid2008.h"
#include "RbxGraphics/TextureProxyBase2008.h"
#include "util/StandardOut.h"
#include <string>
#include <vector>
#include <boost/shared_ptr.hpp>
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <boost/signals/slot.hpp>
#include <boost/thread/tss.hpp>

template G3D::ReferenceCountedPointer<RBX::RenderBase::MaterialBase> RBX::ViewNew::Part::getMaterial(void);
