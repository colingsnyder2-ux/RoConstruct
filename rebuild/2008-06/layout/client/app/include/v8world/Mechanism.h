// Mechanism.h
// Declares Mechanism, MechanismTracker.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
// INFERRED: stub for missing v8world/Mechanism.h; used as const Mechanism* / Mechanism& in Replicator::JobSender
class Mechanism {
public:
    Mechanism();
    ~Mechanism();
};

class MechanismTracker {
public:
    MechanismTracker(const Mechanism* mechanism = NULL);
    ~MechanismTracker();
    void stopTracking();
    void setMechanism(const Mechanism* mechanism);
    void transferTrackers(MechanismTracker& other);
private:
    const Mechanism* mechanism;
};
