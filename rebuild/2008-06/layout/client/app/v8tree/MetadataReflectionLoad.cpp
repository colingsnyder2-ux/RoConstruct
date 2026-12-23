// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.

#include "reflection/Metadata.h"
#include "v8xml/SerializerV2.h"
#include <fstream>
namespace RBX
{
	namespace Reflection
	{
		namespace Metadata
		{
			void Reflection::load(std::string filename)
			{
				if (filename.size() == 0) return;
				std::ifstream stream(filename.c_str(), std::ios::in | std::ios::binary);
				TextXmlParser parser(stream.rdbuf());
				std::auto_ptr<XmlElement> root(parser.parse());
				MergeBinder binder;
				readChildren(root.get(), binder);
				binder.resolveRefs();
				classes = findFirstChildOfType<RBX::Reflection::Metadata::Classes>();
				if (classes) {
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
}}}

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template class std::_Container_base_aux_alloc_real<std::allocator<RBX::MergeBinder::IDREFItem> >;
template class std::_Vector_val<RBX::MergeBinder::IDREFItem,std::allocator<RBX::MergeBinder::IDREFItem> >;
