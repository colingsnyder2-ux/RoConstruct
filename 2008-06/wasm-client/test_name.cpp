#include "util/Name.h"
#include <pthread.h>
#include <cstdio>

static const RBX::Name* workerName;
static void* internWorker(void*)
{
    workerName = &RBX::Name::declare("Workspace", -1);
    return nullptr;
}

int main()
{
    const RBX::Name& name = RBX::Name::declare("Workspace", 42);
    if (name.toString() != "Workspace" || name.getDictionaryIndex() != 42) return 1;
    if (&name != &RBX::Name::declare("Workspace", -1)) return 2;
    if (&RBX::Name::declare(nullptr, -1) != &RBX::Name::getNullName()) return 3;
    pthread_t thread;
    if (pthread_create(&thread, nullptr, internWorker, nullptr)) return 4;
    if (pthread_join(thread, nullptr) || workerName != &name) return 5;
    std::puts("NAME_INTERNING_PASS");
    return 0;
}
