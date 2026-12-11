// from server: 100% by Xemicl
// roc-lang: cpp
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
namespace RakNet {
class SimpleMutex {
public:
    void Lock();
    void Unlock();
    char cs[0x18];
};
}
namespace DataStructures {
template<class MemoryBlockType> class MemoryPool {
public:
    void Release(MemoryBlockType* m, const char* file, unsigned int line);
    char pad[0x14];
};
template<class queue_type> class Queue {
public:
    inline queue_type Pop(void);
    inline bool IsEmpty(void) const;
    queue_type* array;
    unsigned int head;
    unsigned int tail;
    unsigned int allocation_size;
};
template<class queue_type> inline bool Queue<queue_type>::IsEmpty(void) const
{
    return head == tail;
}
template<class queue_type> inline queue_type Queue<queue_type>::Pop(void)
{
    if (++head == allocation_size)
        head = 0;

    if (head == 0)
        return (queue_type)array[allocation_size - 1];

    return (queue_type)array[head - 1];
}
template<class structureType> class ThreadsafeAllocatingQueue {
public:
    structureType* Pop(void);
    void Deallocate(structureType* s, const char* file, unsigned int line);
    void Clear(const char* file, unsigned int line);
    MemoryPool<structureType> memoryPool;
    RakNet::SimpleMutex memoryPoolMutex;
    Queue<structureType*> queue;
    RakNet::SimpleMutex queueMutex;
};
template<class structureType> structureType* ThreadsafeAllocatingQueue<structureType>::Pop(void)
{
    structureType* s;
    queueMutex.Lock();
    if (queue.IsEmpty())
    {
        queueMutex.Unlock();
        return 0;
    }
    s = queue.Pop();
    queueMutex.Unlock();
    return s;
}
template<class structureType> void ThreadsafeAllocatingQueue<structureType>::Deallocate(structureType* s, const char* file, unsigned int line)
{
    s->~structureType();
    memoryPoolMutex.Lock();
    memoryPool.Release(s, file, line);
    memoryPoolMutex.Unlock();
}
}
namespace RakNet {
struct RecvFromStruct { char data[8]; };
class RakPeer {
public:
    char pad[0x360];
    DataStructures::ThreadsafeAllocatingQueue<RecvFromStruct> bufferedPackets;
    void ClearBufferedPackets(void);
};
void RakPeer::ClearBufferedPackets(void)
{
    RecvFromStruct* bcs;
    while ((bcs = bufferedPackets.Pop()) != 0)
    {
#line 4059 "C:\\TeamCity\\buildAgent\\work\\8348b47e373515f7\\Client\\Network\\raknet\\Source\\RakPeer.cpp"
        bufferedPackets.Deallocate(bcs, __FILE__, __LINE__);
    }
#line 4061
    bufferedPackets.Clear(__FILE__, __LINE__);
}
}