// Ogre 1.4.5 GLSupport platform layer for the browser: the counterpart of Ogre's own
// GLXGLSupport / Win32GLSupport. It only creates the canvas WebGL context and hands Ogre's
// unmodified GL RenderSystem to gl4es, which provides desktop OpenGL fixed function on it.
#include "OgreGLSupport.h"
#include "OgreGLContext.h"
#include "OgreGLRenderSystem.h"
#include "OgreGLRenderTexture.h"
#include "OgreRenderWindow.h"
#include "OgreViewport.h"
#include "OgreException.h"
#include "OgreImage.h"
#include "OgreStringConverter.h"
#include <emscripten/html5.h>
#include <cstdlib>

#ifdef GLW_WEBGPU
// WebGPU backend (T5): glwgpu, the GL->WebGPU translator in webgpu-translator/.
// Host functions only here (no GL types) so this TU can keep Ogre's GL headers.
#include "glw_host.h"
#else
#include <gl4esinit.h>
extern "C" void gl4es_pre_swap(void);
extern "C" void gl4es_post_swap(void);
#endif

namespace Ogre {
class GLFrameBufferObject;

static int sCanvasWidth = 0, sCanvasHeight = 0;
static void canvasSize(int* width, int* height) { *width = sCanvasWidth; *height = sCanvasHeight; }

class BrowserContext : public GLContext {
public:
#ifdef GLW_WEBGPU
	int handle;   // always 1: glwgpu owns the single canvas context
	BrowserContext() : handle(1) {}
	void setCurrent() {}   // single context: already current
#else
	EMSCRIPTEN_WEBGL_CONTEXT_HANDLE handle;
	BrowserContext() : handle(0) {}
	void setCurrent() {
		if (emscripten_webgl_make_context_current(handle) != EMSCRIPTEN_RESULT_SUCCESS)
			OGRE_EXCEPT(Exception::ERR_RENDERINGAPI_ERROR, "Cannot activate canvas GL context", "BrowserContext");
	}
#endif
	void endCurrent() {}
	GLContext* clone() const {
		OGRE_EXCEPT(Exception::ERR_NOT_IMPLEMENTED, "The canvas has one GL context", "BrowserContext::clone");
	}
};

class BrowserWindow : public RenderWindow {
	BrowserContext context;
	bool closed;
public:
	BrowserWindow() : closed(true) {}
	~BrowserWindow() { destroy(); }
	void create(const String& name, unsigned width, unsigned height, bool fullscreen, const NameValuePairList*) {
#ifdef GLW_WEBGPU
		glwSetStatusCallback([](const char* m) { printf("[glwgpu] %s\n", m ? m : ""); });
		if (!glwInit("#canvas") || glwFailed())
			OGRE_EXCEPT(Exception::ERR_RENDERINGAPI_ERROR, "WebGPU context creation failed", "BrowserWindow::create");
		mName = name;
		mColourDepth = 32;
		mLeft = mTop = 0;
		mIsFullScreen = fullscreen;
		mActive = true;
		closed = false;
		resize(width, height);
		glwBeginFrame();
		return;
#else
		EmscriptenWebGLContextAttributes attributes;
		emscripten_webgl_init_context_attributes(&attributes);
		attributes.majorVersion = 1;   // GLES2 == gl4es DEFAULT_ES=2 backend
		attributes.depth = true;
		attributes.stencil = true;     // stencil shadows
		attributes.alpha = false;
		attributes.antialias = false;
		attributes.preserveDrawingBuffer = true;
		context.handle = emscripten_webgl_create_context("#canvas", &attributes);
		if (context.handle <= 0)
			OGRE_EXCEPT(Exception::ERR_RENDERINGAPI_ERROR, "WebGL context creation failed", "BrowserWindow::create");
		context.setCurrent();
		mName = name;
		mColourDepth = 32;
		mLeft = mTop = 0;
		mIsFullScreen = fullscreen;
		mActive = true;
		closed = false;
		resize(width, height);
		set_getmainfbsize(canvasSize);
		setenv("LIBGL_LOGSHADERERROR", "1", 0);  // gl4es: report shader compile/link failures
		// The reference GL driver exposes GL_ARB_texture_non_power_of_two, so Ogre GLPixelUtil::optionalPO2 (rggl.dll
		// 10016be0) keeps NPOT sizes (24x24 HUD buttons stay 24, TextureProxy::getSize 007adb70). gl4es still emulates
		// NPOT on the WebGL1 backend internally.
		setenv("LIBGL_NPOT", "2", 0);
		initialize_gl4es();
#endif
	}
	void destroy() {
#ifndef GLW_WEBGPU
		if (!closed) emscripten_webgl_destroy_context(context.handle);
		context.handle = 0;
#endif
		closed = true;
		mActive = false;
	}
	bool isClosed() const { return closed; }
	bool requiresTextureFlipping() const { return false; }
	void resize(unsigned width, unsigned height) {
		mWidth = sCanvasWidth = width;
		mHeight = sCanvasHeight = height;
		emscripten_set_canvas_element_size("#canvas", width, height);
		for (ViewportList::iterator i = mViewportList.begin(); i != mViewportList.end(); ++i)
			i->second->_updateDimensions();
	}
	void reposition(int left, int top) { mLeft = left; mTop = top; }
	// The browser presents the canvas after the animation callback returns.
	void swapBuffers(bool) {
#ifdef GLW_WEBGPU
		glwEndFrame();   // submit this frame's commands
		glwBeginFrame(); // start the next one
#else
		gl4es_pre_swap(); gl4es_post_swap();
#endif
	}
	void getCustomAttribute(const String& name, void* output) {
		if (name == "GLCONTEXT") *static_cast<GLContext**>(output) = &context;
		else if (name == "FBO") *static_cast<GLFrameBufferObject**>(output) = 0;
		else if (name == "TARGET") {
			GLSurfaceDesc& surface = *static_cast<GLSurfaceDesc*>(output);
			surface.buffer = 0;
			surface.zoffset = 0;
		}
		else OGRE_EXCEPT(Exception::ERR_INVALIDPARAMS, "Unsupported render-window attribute: " + name,
		                 "BrowserWindow::getCustomAttribute");
	}
	void writeContentsToFile(const String& filename) {
		std::vector<unsigned char> pixels(mWidth * mHeight * 4);
		glReadPixels(0, 0, mWidth, mHeight, GL_RGBA, GL_UNSIGNED_BYTE, &pixels[0]);
		Image image;
		image.loadDynamicImage(&pixels[0], mWidth, mHeight, 1, PF_BYTE_RGBA);
		image.flipAroundX();
		image.save(filename);
	}
};

class BrowserGLSupport : public GLSupport {
	int width, height;
public:
	BrowserGLSupport() : width(1280), height(720) {}
	void addConfig() {
		emscripten_get_canvas_element_size("#canvas", &width, &height);
		if (width <= 0 || height <= 0) { width = 1280; height = 720; }
		ConfigOption mode;
		mode.name = "Video Mode";
		mode.currentValue = StringConverter::toString(width) + " x " + StringConverter::toString(height);
		mode.possibleValues.push_back(mode.currentValue);
		mode.immutable = true;
		mOptions[mode.name] = mode;
		ConfigOption rtt;
		rtt.name = "RTT Preferred Mode";
		rtt.currentValue = "FBO";
		rtt.possibleValues.push_back("FBO");
		rtt.immutable = true;
		mOptions[rtt.name] = rtt;
	}
	String validateConfig() { return ""; }
	void start() {}
	void stop() {}
	RenderWindow* createWindow(bool automatic, GLRenderSystem* renderer, const String& title) {
		return automatic ? renderer->createRenderWindow(title, width, height, false) : 0;
	}
	RenderWindow* newWindow(const String& name, unsigned w, unsigned h, bool fullscreen,
	                        const NameValuePairList* params) {
		BrowserWindow* window = new BrowserWindow;
		try { window->create(name, w, h, fullscreen, params); }
		catch (...) { delete window; throw; }
		return window;
	}
	void* getProcAddress(const String& name) {
#ifdef GLW_WEBGPU
		return glwGetProcAddress(name.c_str());   // null = Ogre logs "not supported"
#else
		return gl4es_GetProcAddress(name.c_str());
#endif
	}
};
GLSupport* getGLSupport() { return new BrowserGLSupport; }
}
