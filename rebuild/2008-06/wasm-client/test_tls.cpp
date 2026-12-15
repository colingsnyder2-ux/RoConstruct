#include "browser_types.h"
#include <pthread.h>
#include <cstdio>

static DWORD threadKey;
static int workerValue;
static void* checkThread(void*)
{
    if (TlsGetValue(threadKey)) return reinterpret_cast<void*>(1);
    if (!TlsSetValue(threadKey, &workerValue)) return reinterpret_cast<void*>(2);
    return TlsGetValue(threadKey) == &workerValue ? nullptr : reinterpret_cast<void*>(3);
}

int main()
{
    DWORD a = TlsAlloc();
    DWORD b = TlsAlloc();
    int first = 1, second = 2;
    if (a == UINT32_MAX || b == UINT32_MAX || a == b) return 1;
    if (TlsGetValue(a) || TlsGetValue(b)) return 2;
    if (!TlsSetValue(a, &first) || !TlsSetValue(b, &second)) return 3;
    if (TlsGetValue(a) != &first || TlsGetValue(b) != &second) return 4;
    threadKey = a;
    pthread_t thread;
    void* result;
    if (pthread_create(&thread, nullptr, checkThread, nullptr)) return 6;
    if (pthread_join(thread, &result) || result || TlsGetValue(a) != &first) return 7;
    if (!TlsSetValue(a, nullptr) || TlsGetValue(a) || TlsGetValue(b) != &second) return 5;
    std::puts("TLS_WORKER_ISOLATION_PASS");
    return 0;
}
