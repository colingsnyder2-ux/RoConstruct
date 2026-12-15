#pragma once
// The 2008 client and its Ogre/G3D/Lua code link the MSVC CRT rand(): 15-bit results, RAND_MAX 0x7fff.
// Sources hard-code that range (BrickMesh face builders scale rand() by 0.1f/32767 to jitter normals), so the
// browser build supplies MSVC rand/srand (BrowserPlatformCompat.cpp) and the matching RAND_MAX.
#include <stdlib.h>
#undef RAND_MAX
#define RAND_MAX 0x7fff
