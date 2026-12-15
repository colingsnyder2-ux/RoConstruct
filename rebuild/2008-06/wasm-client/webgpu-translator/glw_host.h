// glw_host.h — the host-side glwgpu API WITHOUT any GL types, so engine TUs
// that already include Ogre's GL headers (e.g. BrowserGL4ESSupport.cpp under
// -DGLW_WEBGPU) can call into glwgpu. Signatures must match glwgpu.h exactly
// (same C++ linkage -> same mangled names).
#pragma once
#include <functional>

bool glwInit(const char* canvasSelector);
bool glwReady();
bool glwFailed();
int glwUncapturedErrorCount();
void glwSetStatusCallback(std::function<void(const char*)> fn);
bool glwBeginFrame();
void glwEndFrame();
void glwPumpEvents();
extern "C" void* glwGetProcAddress(const char* name);
