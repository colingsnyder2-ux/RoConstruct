// =============================================================================
// DHTMLWindow__AppLeaves2008DHTMLWindowService.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/DHTMLWindow__AppLeaves2008DHTMLWindowService.cpp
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

#include "AppLeaves2008/DHTMLWindowService2008.h"

char sDHTMLWindowService[] = "HtmlService";   // 0092c1f8

namespace RBX
{
	// Template members the shared headers only declare (same definitions as Hopper.cpp).
	template<class C, class D, const char* N>
	FactoryProduct<C, D, N>::FactoryProduct() : D() {}

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::className() { return Name::declare<N>(); }

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::getClassName() const { return className(); }

	template<class C, class D, const char* N>
	DescribedCreatable<C, D, N>::DescribedCreatable()
		: Reflection::Described<C, N, FactoryProduct<C, D, N> >() {}
}

static std::map<DWORD, Marshaller*> marshallers;   // 0096cec4 (initializer 007eef40, atexit 007fa640)
static boost::recursive_mutex marshallersLock;     // 0096cee4 (initializer 007eef70, atexit 007fa610)

Marshaller* acquireMarshaller()
{
	boost::recursive_mutex::scoped_lock lock(marshallersLock);
	DWORD threadId = ::GetCurrentThreadId();
	std::map<DWORD, Marshaller*>::iterator iter = marshallers.find(threadId);
	if (iter != marshallers.end())
	{
		iter->second->useCount++;
		return iter->second;
	}
	Marshaller* marshaller = new Marshaller(threadId);
	marshallers[threadId] = marshaller;
	marshaller->useCount++;
	return marshaller;
}

void initializeHtmlMarshaller()
{
	htmlMarshaller = acquireMarshaller();
}

DHTMLWindowService::DHTMLWindowService()
{
	setName("WindowService");
}

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<unsigned long const ,Marshaller *> > >;
template class std::_Tmap_traits<unsigned long,Marshaller *,std::less<unsigned long>,std::allocator<std::pair<unsigned long const ,Marshaller *> >,0>;
template class std::_Tree<std::_Tmap_traits<unsigned long,Marshaller *,std::less<unsigned long>,std::allocator<std::pair<unsigned long const ,Marshaller *> >,0> >;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<unsigned long,Marshaller *,std::less<unsigned long>,std::allocator<std::pair<unsigned long const ,Marshaller *> >,0> >::_Node *>;
template class std::allocator<std::pair<unsigned long const ,Marshaller *> >;
template class std::deque<boost::function0<void,std::allocator<boost::function_base> >,std::allocator<boost::function0<void,std::allocator<boost::function_base> > > >;
