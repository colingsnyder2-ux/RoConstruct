#pragma once
#include <cstdint>
#include "MsvcCrtRand.h"

// Browser platform must provide real per-thread storage before linking.
using DWORD = uint32_t;
extern "C" DWORD TlsAlloc();
extern "C" void* TlsGetValue(DWORD index);
extern "C" int TlsSetValue(DWORD index, void* value);
extern "C" int browserConfirm(const char* message);
