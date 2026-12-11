// =============================================================================
// V4_004b8970.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/V4_004b8970.cpp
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

#define _CPPUNWIND 1
#include "security/SecurityContext.h"
struct Reader { bool read(unsigned char*,int,bool); };
struct ClientProxy {
 char pad[0x2d5c]; int lastType;
 void process(Reader&);
 void readDelete(Reader&);void readNew(Reader&);void readChange(Reader&);void readMarker(Reader&);
};
void ClientProxy::process(Reader& stream) {
 RBX::Security::Impersonator impersonate(RBX::Security::Replicator);
 bool done=false;
 do {
  int value=0;
  stream.read((unsigned char*)&value,2,true);
  if(value<1 || value>3) stream.read((unsigned char*)&value,32,true);
  switch(value) {
  case 1:readDelete(stream);break;
  case 2:readNew(stream);break;
  case 3:readChange(stream);break;
  case 4:readMarker(stream);break;
  case 0:done=true;break;
  }
  lastType=value;
 } while(!done);
}
