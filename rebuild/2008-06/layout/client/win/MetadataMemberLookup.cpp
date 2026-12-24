// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "reflection/Metadata.h"
#include <afxpriv.h>
#include <shlwapi.h>
#include "v8xml/SerializerV2.h"
#include <fstream>

namespace RBX
{
	namespace Reflection
	{
		namespace Metadata
		{
			// The null check inside the helper is what keeps the caller's own test from being threaded.
			static __forceinline Instance* childOf(Instance* parent, const std::string& name)
			{
				if (parent)
					return parent->findFirstChildByName(name);
				return NULL;
			}

			RBX::Reflection::Metadata::Member* Reflection::lookup(
			    const RBX::Reflection::PropertyDescriptor& descriptor) const
			{
				Instance* item = classes ? childOf(classes, descriptor.owner.name.name) : NULL;
				if (item)
				{
					RBX::Reflection::Metadata::Properties* members =
					    item->findFirstChildOfType<RBX::Reflection::Metadata::Properties>();
					if (members)
						return static_cast<RBX::Reflection::Metadata::Member*>(childOf(members, descriptor.name.name));
				}
				return NULL;
			}

			RBX::Reflection::Metadata::Member* Reflection::lookup(
			    const RBX::Reflection::FunctionDescriptor& descriptor) const
			{
				Instance* item = classes ? childOf(classes, descriptor.owner.name.name) : NULL;
				if (item)
				{
					RBX::Reflection::Metadata::Functions* members =
					    item->findFirstChildOfType<RBX::Reflection::Metadata::Functions>();
					if (members)
						return static_cast<RBX::Reflection::Metadata::Member*>(childOf(members, descriptor.name.name));
				}
				return NULL;
			}

			RBX::Reflection::Metadata::Member* Reflection::lookup(
			    const RBX::Reflection::SignalDescriptor& descriptor) const
			{
				Instance* item = classes ? childOf(classes, descriptor.owner.name.name) : NULL;
				if (item)
				{
					RBX::Reflection::Metadata::Events* members =
					    item->findFirstChildOfType<RBX::Reflection::Metadata::Events>();
					if (members)
						return static_cast<RBX::Reflection::Metadata::Member*>(childOf(members, descriptor.name.name));
				}
				return NULL;
			}

		}
	}
}

namespace RBX
{
	namespace Reflection
	{
		namespace Metadata
		{
			boost::shared_ptr<Reflection> Reflection::singleton()
			{
				static boost::shared_ptr<Reflection> cached;
				if (!cached)
				{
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
		}
	}
}

namespace RBX
{
	namespace Reflection
	{
		namespace Metadata
		{
			void Reflection::load(std::string filename)
			{
				if (filename.size() == 0)
					return;
				std::ifstream stream(filename.c_str(), std::ios::in | std::ios::binary);
				TextXmlParser parser(stream.rdbuf());
				std::auto_ptr<XmlElement> root(parser.parse());
				MergeBinder binder;
				readChildren(root.get(), binder);
				binder.resolveRefs();
				classes = findFirstChildOfType<RBX::Reflection::Metadata::Classes>();
				if (classes)
				{
					classes->addClass(RBX::Reflection::ClassDescriptor::rootDescriptor());
					classes->addClass(Instance::classDescriptor());
					classes->addClass(Reflection::classDescriptor());
					classes->addClass(RBX::Reflection::Metadata::Classes::classDescriptor());
					classes->addClass(RBX::Reflection::Metadata::Item::classDescriptor());
					classes->addClass(RBX::Reflection::Metadata::Class::classDescriptor());
					classes->addClass(RBX::Reflection::Metadata::Member::classDescriptor());
					classes->addClass(RBX::Reflection::Metadata::Properties::classDescriptor());
					classes->addClass(RBX::Reflection::Metadata::Functions::classDescriptor());
					classes->addClass(RBX::Reflection::Metadata::Events::classDescriptor());
				}
			}
		}
	}
}

template class std::_Container_base_aux_alloc_real<std::allocator<RBX::MergeBinder::IDREFItem> >;
template class std::_Vector_val<RBX::MergeBinder::IDREFItem, std::allocator<RBX::MergeBinder::IDREFItem> >;
