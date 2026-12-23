// =============================================================================
// VertexProgram.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/g3d/glg3dcpp/VertexProgram.cpp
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

#line 1 ".\\glg3dcpp\\VertexProgram.cpp"
/**
  @file VertexProgram.cpp

  @maintainer Morgan McGuire, matrix@graphics3d.com

  @created 2003-04-10
  @edited  2003-09-09
*/

#include "GLG3D/VertexProgram.h"

namespace G3D
{

VertexProgram::VertexProgram(const std::string& name, const std::string& filename) :
    GPUProgram(name, filename) {
}

VertexProgramRef VertexProgram::fromFile(const std::string& _filename) {
    VertexProgram* v = new VertexProgram(_filename, _filename);
    v->reload(std::string(""));
    return v;
}

VertexProgramRef VertexProgram::fromCode(const std::string& name, const std::string& code) {
    VertexProgram* v = new VertexProgram(name, std::string(""));
    v->reload(code);
    return v;
}

}
