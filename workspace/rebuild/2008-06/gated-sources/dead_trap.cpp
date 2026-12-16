// Trap for references that only /OPT:REF-discarded code makes (stand-in names, no real source).
// Breaks if ever reached, so a wrong classification fails the probe instead of running on.
void roc_dead_trap() { __debugbreak(); }
