// ViewG3D.h
// Declares ViewG3D.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
//                pointer-sized INFERRED placeholders: pair 8 bytes, value trivially destructible, 4-aligned, exactly what
#include "RenderLib/ViewBase.h"
#include <G3D/ReferenceCount.h>
#include <GLG3D/Sky.h>
#include <map>

struct NativeViewG3D2008Layout;
struct fn_004db760_Buffer;
extern "C" void fn_004db760(const fn_004db760_Buffer* in, fn_004db760_Buffer* out, int op);

namespace RBX
{
	namespace ViewNew
	{
		class ViewG3D : public ViewBase
		{
			friend struct ::NativeViewG3D2008Layout;
			friend void ::fn_004db760(const fn_004db760_Buffer* in, fn_004db760_Buffer* out, int op);
		private:
			G3D::ReferenceCountedPointer<G3D::Sky> sky;                     // +0x48
			// INFERRED: key / mapped types are NOT derived; declared as pointer-sized placeholders (pair 8 bytes,
			// value trivially destructible, _Tree 0x20 bytes) so the ctor/dtor can own the +0x4c member. Never named.
			std::map<void*, void*> map;                                     // +0x4c (INFERRED: layout from _Tree dtor 00553d80 call site)

		public:
			ViewG3D(boost::shared_ptr<DataModel> dataModel);                // 004dbbe0
			virtual ~ViewG3D();                                             // 004dc270 (??_G 004dc340)
			virtual void render(G3D::RenderDevice* rd);                    // 004db690
			virtual float getShadingQuality() const;                        // 0064a390 (ICF, ViewRbxGfx)
			virtual float getMeshDetail() const;                            // 004d76d0 (ICF, ViewRbxGfx)
			virtual void updateSettings(float shadingQuality, float meshDetail, bool shadows, float cameraDistance); // 004db660 (ICF)
			virtual void suppressSkybox();                                  // 004dbf00
			virtual Instance* getWorkspace();                               // 004d7370 (ICF, ViewRbxGfx)
			virtual RenderStats& getRenderStats();                          // 004db6f0 (ICF, ViewRbxGfx)
		private:
			virtual void onWorkspaceDescendentAdded(boost::shared_ptr<Instance> descendent); // 004db7c0 (ICF)
			virtual void updateLighting();                                  // 004dc040
			virtual void invalidateLighting(bool updateSkybox);             // 004db610
		};
	}
}
