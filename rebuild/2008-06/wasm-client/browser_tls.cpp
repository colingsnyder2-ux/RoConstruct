#include "browser_types.h"
#include <pthread.h>

extern "C" DWORD TlsAlloc()
{
    pthread_key_t key;
    return pthread_key_create(&key, nullptr) == 0 ? static_cast<DWORD>(key) : UINT32_MAX;
}

extern "C" void* TlsGetValue(DWORD index)
{
    return pthread_getspecific(static_cast<pthread_key_t>(index));
}

extern "C" int TlsSetValue(DWORD index, void* value)
{
    return pthread_setspecific(static_cast<pthread_key_t>(index), value) == 0;
}
