# Alias audit (exe dev-datafix-20261205-playsolo9, canonical.rsp)

Rerun: `python alias_audit.py` -> report.json. See report.json counts.

Method: collect /alternatename from rsp + .drectve of every listed obj/lib; an alias is effective only if FROM is undefined in the map
and referenced by some obj; LIVE if referenced from a symbol present in the linked map. Verified by address encoded in FROM
(func_/fn_XXXXXXXX), call-site alignment against the original function (rel32 calls), and body similarity vs original.

Counts: 1932 rsp pairs + 32128 drectve pairs = 9994 unique pairs, 9276 unique FROM, 195 conflicting FROM (different TO), 325 chains.
Effective 406, live 29 (the rest are dormant: FROM defined in the image, or referencing code stripped).
Live: 5 verified correct (4 scalar-deleting-dtor slots + 1 call), 22 unresolved (TO not in image; /FORCE:UNRESOLVED binds to 0), 2 other unverifiable.
Dormant wrong: @fn_005773c0@4/@8 -> Profiling::Mark::~Mark (orig body is 005773c0, ours is 005c42d0).
Caveat: canonical.rsp mtime is 3 min after the exe; libs system .lib files not scanned.
