// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast /I{headers}/g3d-image-2008
// 00473fc0 public: static class G3D::ReferenceCountedPointer<class G3D::Texture> __cdecl G3D::Texture::fromMemory(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &,class G3D::Array<class G3D::Array<void const *> > const &,class G3D::TextureFormat const *,int,int,int,class G3D::TextureFormat const *,enum G3D::Texture::WrapMode,enum G3D::Texture::InterpolateMode,enum G3D::Texture::Dimension,enum G3D::Texture::DepthReadMode,float,float) as its own unit (template mode, extract_fn.py; includes from G3DTexture.cpp), no afx prelude.
#include "G3D/Log.h"
#include "G3D/Matrix3.h"
#include "G3D/Rect2D.h"
#include "G3D/GImage.h"
#include "G3D/fileutils.h"
#include "GLG3D/glcalls.h"
#include "GLG3D/TextureFormat.h"
#include "GLG3D/Texture.h"
#include "GLG3D/getOpenGLState.h"
#include "GLG3D/GLCaps.h"

template G3D::ReferenceCountedPointer<G3D::Texture> G3D::Texture::fromMemory(std::basic_string<char,std::char_traits<char>,std::allocator<char> > const &,G3D::Array<G3D::Array<void const *> > const &,G3D::TextureFormat const *,int,int,int,G3D::TextureFormat const *,G3D::Texture::WrapMode,G3D::Texture::InterpolateMode,G3D::Texture::Dimension,G3D::Texture::DepthReadMode,float,float);
