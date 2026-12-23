// =============================================================================
// MetadataReflectionLoad.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8tree/MetadataReflectionLoad.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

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
