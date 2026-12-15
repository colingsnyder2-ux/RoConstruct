#pragma once

// The difference between sender time and receive time is a lower bound on the
// clocks' offset because a packet cannot arrive before it was sent.
template <typename Rebase>
inline unsigned int browserPhysicsTime(unsigned int sent, unsigned int received,
                                       bool& synced, long long& offset, Rebase rebase)
{
    const long long candidate = (long long)sent - (long long)received;
    if (synced && candidate > offset)
        rebase(candidate - offset);
    if (!synced || candidate > offset)
        offset = candidate;
    synced = true;
    return (unsigned int)((long long)sent - offset);
}

inline unsigned int rebaseBrowserPhysicsTime(unsigned int timestamp, long long shift)
{
    return shift >= (long long)timestamp ? 0 : (unsigned int)(timestamp - shift);
}
