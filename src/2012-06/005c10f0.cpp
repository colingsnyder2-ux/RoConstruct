// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
typedef unsigned __int64 uint64_t;
typedef unsigned short SystemIndex;
typedef unsigned int BitSize_t;
struct sockaddr_in4 { short sin_family; unsigned short sin_port; unsigned int sin_addr; char sin_zero[8]; };
struct SystemAddress
{
	SystemAddress();
	union { sockaddr_in4 addr4; } address;
	unsigned short debugPort;
	SystemAddress& operator = ( const SystemAddress& input );
	bool operator==( const SystemAddress& right ) const;
	bool operator!=( const SystemAddress& right ) const;
	SystemIndex systemIndex;
};
struct RakNetGUID
{
	RakNetGUID();
	uint64_t g;
	RakNetGUID& operator = ( const RakNetGUID& input )
	{
		g=input.g;
		systemIndex=input.systemIndex;
		return *this;
	}
	SystemIndex systemIndex;
	bool operator==( const RakNetGUID& right ) const;
	bool operator!=( const RakNetGUID& right ) const;
};
extern const SystemAddress UNASSIGNED_SYSTEM_ADDRESS;
extern const RakNetGUID UNASSIGNED_RAKNET_GUID;
struct AddressOrGUID
{
	RakNetGUID rakNetGuid;
	SystemAddress systemAddress;
	AddressOrGUID() {}
	AddressOrGUID( const AddressOrGUID& input )
	{
		rakNetGuid=input.rakNetGuid;
		systemAddress=input.systemAddress;
	}
};
struct Packet
{
	SystemAddress systemAddress;
	RakNetGUID guid;
	unsigned int length;
	BitSize_t bitSize;
	unsigned char* data;
	bool deleteData;
	bool wasGeneratedLocally;
};
enum PacketPriority { IMMEDIATE_PRIORITY, HIGH_PRIORITY, MEDIUM_PRIORITY, LOW_PRIORITY };
enum ConnectionState { IS_PENDING, IS_CONNECTING, IS_CONNECTED, IS_DISCONNECTING };
struct SimpleMutex { char d[0x18]; void Lock(); void Unlock(); };
struct PacketQueue { void Push(Packet* const& p, const char* file, unsigned int line); };
extern unsigned char FLog_RakNet;
void __cdecl FastLog(unsigned char, const char*, int);
class RakPeer {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual ConnectionState GetConnectionState(const AddressOrGUID systemIdentifier);
    virtual void v28();
    virtual int GetIndexFromSystemAddress(const SystemAddress systemAddress) const;
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual const RakNetGUID& GetGuidFromSystemAddress(const SystemAddress input) const;
    virtual SystemAddress GetSystemAddressFromGuid(const RakNetGUID input) const;
    virtual void CloseConnection(const AddressOrGUID target, bool sendDisconnectionNotification, unsigned char orderingChannel, PacketPriority disconnectionNotificationPriority);
    char pad[0x59c];
    SimpleMutex packetReturnMutex;
    PacketQueue packetReturnQueue;
    void CloseConnectionInternal(const AddressOrGUID& systemIdentifier, bool sendDisconnectionNotification, bool performImmediate, unsigned char orderingChannel, PacketPriority disconnectionNotificationPriority);
    Packet* AllocPacket(unsigned dataSize, const char* file, unsigned int line);
    void AddPacketToProducer(Packet* p)
    {
        packetReturnMutex.Lock();
        packetReturnQueue.Push(p, "C:\\TeamCity\\buildAgent\\work\\8348b47e373515f7\\Client\\Network\\raknet\\Source\\RakPeer.cpp", 4089);
        packetReturnMutex.Unlock();
    }
};
void RakPeer::CloseConnection( const AddressOrGUID target, bool sendDisconnectionNotification, unsigned char orderingChannel, PacketPriority disconnectionNotificationPriority )
{
	CloseConnectionInternal(target, sendDisconnectionNotification, false, orderingChannel, disconnectionNotificationPriority);
	if (sendDisconnectionNotification==false && GetConnectionState(target)==IS_CONNECTED)
	{
		if (FLog_RakNet) FastLog(FLog_RakNet, "RakNet: CloseConnection", 0);
		Packet *packet=AllocPacket(sizeof( char ), "C:\\TeamCity\\buildAgent\\work\\8348b47e373515f7\\Client\\Network\\raknet\\Source\\RakPeer.cpp",1462);
		packet->data[ 0 ] = 22;
		packet->guid = target.rakNetGuid==UNASSIGNED_RAKNET_GUID ? GetGuidFromSystemAddress(target.systemAddress) : target.rakNetGuid;
		packet->systemAddress = target.systemAddress==UNASSIGNED_SYSTEM_ADDRESS ? GetSystemAddressFromGuid(target.rakNetGuid) : target.systemAddress;
		packet->systemAddress.systemIndex = (SystemIndex) GetIndexFromSystemAddress(packet->systemAddress);
		packet->guid.systemIndex=packet->systemAddress.systemIndex;
		packet->wasGeneratedLocally=true;
		AddPacketToProducer(packet);
	}
}