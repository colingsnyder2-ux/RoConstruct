// =============================================================================
// FindContentProviderFromInstance.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/FindContentProviderFromInstance.cpp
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

namespace RBX
{
	class ContentProvider;
	class Instance { public: virtual ~Instance(); char pad[0x100]; Instance* next; };
	class ServiceProvider : public Instance { public: template<class T> T* find() const; };
	template<> ContentProvider* ServiceProvider::find<ContentProvider>() const;
}
RBX::ServiceProvider* func_00465210(RBX::Instance* p) {
	while (p) {
		if (RBX::ServiceProvider* q = dynamic_cast<RBX::ServiceProvider*>(p))
			return (RBX::ServiceProvider*)q->find<RBX::ContentProvider>();
		p = p->next;
	}
	return 0;
}
