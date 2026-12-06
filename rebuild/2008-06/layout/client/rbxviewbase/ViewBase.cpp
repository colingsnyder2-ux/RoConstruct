// RenderSceneViewBase2008.cpp
// 2008-06 native RBX::ViewBase constructor 004d8a20.
#include "RenderLib/ViewBase2008.h"

namespace RBX
{
	ViewBase::ViewBase(boost::shared_ptr<DataModel> dataModel)
		: dataModel(dataModel),
		  lightingValid(false)
	{
	}
}

// 2008-06 native RBX::ViewBase (inactive; document-swap flags, /O2). Rows: ctor 004d8a20, dtor 004d8920 and ??_G
// 004d8ac0 (emitted with the vtable, calls the dtor out of line). The dtor deletes the materialFactory auto_ptr through
// the out-of-line ~MaterialFactory 004d7460 (ViewNew/MaterialFactory2008.h declares only that destructor).

namespace RBX
{

	ViewBase::~ViewBase()
	{
	}
}

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class G3D::ReferenceCountedPointer<G3D::Texture>;
template class std::auto_ptr<G3D::TextureManager>;
template class std::auto_ptr<RBX::RenderBase::SceneManager>;
template class std::auto_ptr<RBX::ViewNew::MaterialFactory>;

// 004d8760: boost machinery instantiated for the functor whose typeid the binary names here (functor_lane.py, no model)
#include <string>
#include <vector>
#include <boost/shared_ptr.hpp>
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <boost/signals/slot.hpp>
#include <boost/thread/tss.hpp>
#include "RenderLib/ViewNew2008.h"
#include "v8tree/Instance.h"

typedef boost::_bi::bind_t<void,boost::_mfi::mf1<void,RBX::ViewNew::ViewRbxGfx,boost::shared_ptr<RBX::Instance> >,boost::_bi::list2<boost::_bi::value<RBX::ViewNew::ViewRbxGfx *>,boost::arg<1> > > F;
template boost::slot<boost::function<void (boost::shared_ptr<RBX::Instance>), std::allocator<void> > >::slot(const F&);
