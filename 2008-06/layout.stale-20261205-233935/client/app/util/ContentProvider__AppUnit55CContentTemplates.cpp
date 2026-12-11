// =============================================================================
// ContentProvider__AppUnit55CContentTemplates.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/ContentProvider__AppUnit55CContentTemplates.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "content-cache-inline/util/NativeContentProvider.h"

namespace RBX
{
	template const Name& Name::declare<sContentProvider>();
	template NonFactoryProduct<Instance, sContentProvider>::NonFactoryProduct();
}

template class std::map<RBX::ContentId, RBX::ContentProvider::CachedContent>;
template class std::_Tree<std::_Tmap_traits<RBX::ContentId, RBX::ContentProvider::CachedContent,
	std::less<RBX::ContentId>,
	std::allocator<std::pair<const RBX::ContentId, RBX::ContentProvider::CachedContent> >, false> >;

template std::list<RBX::ContentProvider::FailedUrl>::list();
template void std::list<RBX::ContentProvider::FailedUrl>::push_front(const RBX::ContentProvider::FailedUrl&);
template std::list<RBX::ContentProvider::FailedUrl>::iterator std::list<RBX::ContentProvider::FailedUrl>::erase(
	std::list<RBX::ContentProvider::FailedUrl>::const_iterator, std::list<RBX::ContentProvider::FailedUrl>::const_iterator);
template void std::list<RBX::ContentProvider::FailedUrl>::clear();
template std::list<RBX::ContentProvider::FailedUrl>::~list();

template std::list<RBX::ContentRequest>::list();
template void std::list<RBX::ContentRequest>::push_back(const RBX::ContentRequest&);
template std::list<RBX::ContentRequest>::iterator std::list<RBX::ContentRequest>::erase(
	std::list<RBX::ContentRequest>::const_iterator);
template void std::list<RBX::ContentRequest>::clear();
template std::list<RBX::ContentRequest>::~list();

template class std::vector<RBX::RequestCallback>;

template class boost::detail::sp_counted_impl_p<std::string>;
template boost::shared_ptr<const std::string>::shared_ptr(std::string*);
template void boost::shared_ptr<const std::string>::reset(std::string*);
