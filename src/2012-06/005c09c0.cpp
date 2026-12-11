// from server: 100% by Xemicl
// roc-lang: cpp
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
namespace RakNet {
typedef unsigned short SystemIndex;
enum PacketPriority { IMMEDIATE_PRIORITY, HIGH_PRIORITY, MEDIUM_PRIORITY, LOW_PRIORITY };
struct SystemAddress {
    char address[0x10];
    unsigned short debugPort;
    SystemIndex systemIndex;
    SystemAddress();
    SystemAddress& operator=(const SystemAddress& input);
    bool operator==(const SystemAddress& right) const;
    bool operator!=(const SystemAddress& right) const;
    void FixForIPVersion(const SystemAddress& boundAddressToSocket);
};
struct RakNetGUID {
    unsigned __int64 g;
    SystemIndex systemIndex;
    bool operator==(const RakNetGUID& right) const;
    RakNetGUID& operator=(const RakNetGUID& input) { g = input.g; systemIndex = input.systemIndex; return *this; }
};
extern const SystemAddress UNASSIGNED_SYSTEM_ADDRESS;
extern const RakNetGUID UNASSIGNED_RAKNET_GUID;
struct AddressOrGUID {
    RakNetGUID rakNetGuid;
    SystemAddress systemAddress;
    bool IsUndefined() const { return rakNetGuid == UNASSIGNED_RAKNET_GUID && systemAddress == UNASSIGNED_SYSTEM_ADDRESS; }
    AddressOrGUID& operator=(const SystemAddress& input);
};
struct RakNetSocket { int a; int b; SystemAddress boundAddress; };
template<class T> struct RakNetSmartPtr {
    T* ptr;
    int* refCount;
    void SetNull();
    T* operator->() const { return ptr; }
};
struct ReliabilityLayer { void Reset(bool resetVariables, int MTUSize, bool useSecurity); };
struct BufferedCommandStruct {
    int numberOfBitsToSend;
    PacketPriority priority;
    int reliability;
    char orderingChannel;
    AddressOrGUID systemIdentifier;
    char pad38[0x14];
    int data;
    char pad50[0x1c];
    enum { BCS_SEND, BCS_CLOSE_CONNECTION } command;
};
template<class T> struct ThreadsafeAllocatingQueue {
    void Push(T* s);
    T* Allocate(const char* file, unsigned int line);
};
template<class T> struct List {
    T* listArray;
    T& operator[](unsigned int i) const { return listArray[i]; }
};
struct RemoteSystemStruct {
    bool isActive;
    char pad1[0xf7];
    ReliabilityLayer reliabilityLayer;
    char padf9[0x11e0 - 0xf9];
    RakNetGUID guid;
    int MTUSize;
    RakNetSmartPtr<RakNetSocket> rakNetSocket;
    char pad[0x1208 - 0x11fc];
};
class RakPeer {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50();
    virtual SystemAddress GetSystemAddressFromGuid(const RakNetGUID input) const;
    volatile bool endThreads;
    char pad5[0x22c - 5];
    RemoteSystemStruct* remoteSystemList;
    char pad230[0x30c - 0x230];
    ThreadsafeAllocatingQueue<BufferedCommandStruct> bufferedCommands;
    char pad30d[0x428 - 0x30d];
    List<RakNetSmartPtr<RakNetSocket> > socketList;
    void NotifyAndFlagForShutdown(const SystemAddress systemAddress, bool performImmediate, unsigned char orderingChannel, PacketPriority disconnectionNotificationPriority);
    unsigned int GetRemoteSystemIndex(const SystemAddress& sa) const;
    unsigned int RemoveFromActiveSystemList(const SystemAddress& sa);
    void CloseConnectionInternal(const AddressOrGUID& systemIdentifier, bool sendDisconnectionNotification, bool performImmediate, unsigned char orderingChannel, PacketPriority disconnectionNotificationPriority);
};
void RakPeer::CloseConnectionInternal(const AddressOrGUID& systemIdentifier, bool sendDisconnectionNotification, bool performImmediate, unsigned char orderingChannel, PacketPriority disconnectionNotificationPriority)
{
    if (systemIdentifier.IsUndefined())
        return;

    if (remoteSystemList == 0 || endThreads == true)
        return;

    SystemAddress target;
    if (systemIdentifier.systemAddress != UNASSIGNED_SYSTEM_ADDRESS)
    {
        target = systemIdentifier.systemAddress;
    }
    else
    {
        target = GetSystemAddressFromGuid(systemIdentifier.rakNetGuid);
    }

    if (target != UNASSIGNED_SYSTEM_ADDRESS && performImmediate)
        target.FixForIPVersion(socketList[0]->boundAddress);

    if (sendDisconnectionNotification)
    {
        NotifyAndFlagForShutdown(target, performImmediate, orderingChannel, disconnectionNotificationPriority);
    }
    else
    {
        if (performImmediate)
        {
            unsigned int index = GetRemoteSystemIndex(target);
            if (index != (unsigned int)-1)
            {
                if (remoteSystemList[index].isActive)
                {
                    RemoveFromActiveSystemList(target);
                    remoteSystemList[index].isActive = false;
                    remoteSystemList[index].guid = UNASSIGNED_RAKNET_GUID;
                    remoteSystemList[index].reliabilityLayer.Reset(false, remoteSystemList[index].MTUSize, false);
                    remoteSystemList[index].rakNetSocket.SetNull();
                }
            }
        }
        else
        {
            BufferedCommandStruct* bcs;
#line 3808 "C:\\TeamCity\\buildAgent\\work\\8348b47e373515f7\\Client\\Network\\raknet\\Source\\RakPeer.cpp"
            bcs = bufferedCommands.Allocate(__FILE__, __LINE__);
            bcs->command = BufferedCommandStruct::BCS_CLOSE_CONNECTION;
            bcs->systemIdentifier = target;
            bcs->data = 0;
            bcs->orderingChannel = orderingChannel;
            bcs->priority = disconnectionNotificationPriority;
            bufferedCommands.Push(bcs);
        }
    }
}
}