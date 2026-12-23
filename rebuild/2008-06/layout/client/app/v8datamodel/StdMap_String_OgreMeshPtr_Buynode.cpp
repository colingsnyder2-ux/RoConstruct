// =============================================================================
// StdMap_String_OgreMeshPtr_Buynode.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/StdMap_String_OgreMeshPtr_Buynode.cpp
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

#include "RbxGraphics/AdornRbxGfx2008.h"
#include "OgreRbx/VisualEngine2008.h"
#include "OgreRbx/RbxAdornState2008.h"
#include "OgreRbxNode/RbxSceneNode2008.h"
#include "OgreRbx/RbxEntity2008.h"
#include "AppUnit67C_2008/RbxSubEntity2008.h"
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>
#include <OgreTechnique.h>
#include <OgrePass.h>
#include <OgreManualObject.h>
#include <OgreMesh.h>
#include <OgreSubMesh.h>
#include <OgreStringConverter.h>
#include <OgreResourceGroupManager.h>
#include <OgreSphere.h>
#include <OgreMaterialManager.h>
#include <OgreQuaternion.h>
#include <OgreMatrix4.h>
#include <stdio.h>
#include <math.h>

template std::_Tree_nod<std::_Tmap_traits<std::string,Ogre::MeshPtr,std::less<std::string >,std::allocator<std::pair<std::string const ,Ogre::MeshPtr> >,0> >::_Node * std::_Tree<std::_Tmap_traits<std::string,Ogre::MeshPtr,std::less<std::string >,std::allocator<std::pair<std::string const ,Ogre::MeshPtr> >,0> >::_Buynode(
	std::_Tree_nod<std::_Tmap_traits<std::string,Ogre::MeshPtr,std::less<std::string >,std::allocator<std::pair<std::string const ,Ogre::MeshPtr> >,0> >::_Node *,
	std::_Tree_nod<std::_Tmap_traits<std::string,Ogre::MeshPtr,std::less<std::string >,std::allocator<std::pair<std::string const ,Ogre::MeshPtr> >,0> >::_Node *,
	std::_Tree_nod<std::_Tmap_traits<std::string,Ogre::MeshPtr,std::less<std::string >,std::allocator<std::pair<std::string const ,Ogre::MeshPtr> >,0> >::_Node *,
	std::pair<std::string const ,Ogre::MeshPtr> const &,
	char);
