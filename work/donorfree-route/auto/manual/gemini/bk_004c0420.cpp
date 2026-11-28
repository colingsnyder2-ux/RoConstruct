// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include <malloc.h>

// INFERRED: Layouts and declarations reconstructed from the disassembly.
// INFERRED: This candidate has not been verified byte-exact.
enum PacketPriority { SYSTEM_PRIORITY, HIGH_PRIORITY, MEDIUM_PRIORITY, LOW_PRIORITY };
enum PacketReliability { UNRELIABLE, UNRELIABLE_SEQUENCED, RELIABLE, RELIABLE_ORDERED, RELIABLE_SEQUENCED };

struct SystemAddress
{
    unsigned int binaryAddress;
    unsigned short port;
    bool operator!=(const SystemAddress&) const;
};

extern const SystemAddress UNASSIGNED_SYSTEM_ADDRESS;

namespace RakNet
{
class BitStream
{
public:
    BitStream(int);
    ~BitStream();

    int GetNumberOfBitsUsed() const { return numberOfBitsUsed; }
    int GetNumberOfBytesUsed() const { return (numberOfBitsUsed + 7) >> 3; }
    unsigned char* GetData() const { return data; }

private:
    int numberOfBitsUsed;
    int numberOfBitsAllocated;
    int readOffset;
    unsigned char* data;
    bool copyData;
    unsigned char stackData[256];
};
}

class HuffmanEncodingTree
{
public:
    void EncodeArray(unsigned char*, unsigned int, RakNet::BitStream*);
};

class ReliabilityLayer
{
public:
    bool Send(char*, int, PacketPriority, PacketReliability, unsigned char, bool, int, __int64);
};

struct RemoteSystemStruct
{
    bool isActive;
    SystemAddress systemAddress;
    char pad0[0x18 - 0xc];
    ReliabilityLayer reliabilityLayer;
    char pad1[0x818 - 0x19];
    unsigned int lastReliableSend;
    char pad2[0x844 - 0x81c];
    int MTUSize;
    int connectMode;
    char pad3[0x850 - 0x84c];
};

class ProfiledRakPeer
{
public:
    char pad0[8];
    unsigned short maximumNumberOfPeers;
    char pad1[0x22c - 0xa];
    RemoteSystemStruct* remoteSystemList;
    char pad2[0x2cc - 0x230];
    unsigned int frequencyTable[256];
    int pad3;
    HuffmanEncodingTree* outputTree;
    unsigned int rawBytesSent;
    unsigned int rawBytesReceived;
    unsigned int compressedBytesSent;
    char pad4[0x70c - 0x6e0];
    bool trackFrequencyTable;

    int GetIndexFromSystemAddress(SystemAddress, bool);
    bool SendImmediate(char*, int, PacketPriority, PacketReliability, char,
                       SystemAddress, bool, bool, __int64);
};

bool ProfiledRakPeer::SendImmediate(
    char* data, int numberOfBitsToSend, PacketPriority priority,
    PacketReliability reliability, char orderingChannel,
    SystemAddress systemAddress, bool broadcast,
    bool useCallerDataAllocation, __int64 currentTime)
{
    unsigned* sendList;
    unsigned sendListSize;
    bool callerDataAllocationUsed;
    unsigned remoteSystemIndex, sendListIndex;
    unsigned numberOfBytesUsed = (numberOfBitsToSend + 7) >> 3;
    callerDataAllocationUsed = false;
    sendListSize = 0;

    if (broadcast == false)
    {
        sendList = (unsigned*)_malloca(sizeof(unsigned));
        remoteSystemIndex = GetIndexFromSystemAddress(systemAddress, true);
        if (remoteSystemIndex != (unsigned)-1 &&
            remoteSystemList[remoteSystemIndex].isActive &&
            remoteSystemList[remoteSystemIndex].connectMode != 1 &&
            remoteSystemList[remoteSystemIndex].connectMode != 2 &&
            remoteSystemList[remoteSystemIndex].connectMode != 3)
        {
            sendList[0] = remoteSystemIndex;
            sendListSize = 1;
        }
    }
    else
    {
        sendList = (unsigned*)_malloca(sizeof(unsigned) * maximumNumberOfPeers);
        for (remoteSystemIndex = 0; remoteSystemIndex < maximumNumberOfPeers; remoteSystemIndex++)
        {
            if (remoteSystemList[remoteSystemIndex].isActive &&
                remoteSystemList[remoteSystemIndex].systemAddress != systemAddress &&
                remoteSystemList[remoteSystemIndex].systemAddress != UNASSIGNED_SYSTEM_ADDRESS)
                sendList[sendListSize++] = remoteSystemIndex;
        }
    }

    if (sendListSize == 0)
        return false;

    for (sendListIndex = 0; sendListIndex < sendListSize; sendListIndex++)
    {
        if (trackFrequencyTable)
        {
            unsigned i;
            for (i = 0; i < numberOfBytesUsed; i++)
                frequencyTable[(unsigned char)data[i]]++;
            rawBytesSent += numberOfBytesUsed;
        }

        if (outputTree)
        {
            RakNet::BitStream bitStreamCopy(numberOfBytesUsed);
            outputTree->EncodeArray((unsigned char*)data, numberOfBytesUsed, &bitStreamCopy);
            compressedBytesSent += bitStreamCopy.GetNumberOfBytesUsed();
            remoteSystemList[sendList[sendListIndex]].reliabilityLayer.Send(
                (char*)bitStreamCopy.GetData(), bitStreamCopy.GetNumberOfBitsUsed(),
                priority, reliability, orderingChannel, true,
                remoteSystemList[sendList[sendListIndex]].MTUSize, currentTime);
        }
        else
        {
            bool useData = useCallerDataAllocation && callerDataAllocationUsed == false &&
                           sendListIndex + 1 == sendListSize;
            remoteSystemList[sendList[sendListIndex]].reliabilityLayer.Send(
                data, numberOfBitsToSend, priority, reliability, orderingChannel,
                useData == false, remoteSystemList[sendList[sendListIndex]].MTUSize,
                currentTime);
            if (useData)
                callerDataAllocationUsed = true;
        }

        if (reliability == RELIABLE || reliability == RELIABLE_ORDERED ||
            reliability == RELIABLE_SEQUENCED)
            remoteSystemList[sendList[sendListIndex]].lastReliableSend =
                (unsigned int)(currentTime / (__int64)1000);
    }

    return callerDataAllocationUsed;
}
