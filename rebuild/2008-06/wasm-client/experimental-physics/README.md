# Experimental physics backends

These probes do not change a running game or provide a physics selector. Run
`py -3.12 rebuild/2008-06/wasm-client/experimental-physics/build_probes.py` to
build the probes in a separate directory under `work/wasm-client`. The script uses
the existing Emscripten SDK, Node, Git and CMake, and downloads pinned source
revisions and Ninja if absent. Build processes run at below-normal priority.

To link these APIs into a private 2008 engine build, set `ROC_DIST` to an
absolute separate directory inside the checkout and run `build_browser_client.py
--fast --experimental-solvers`. This option refuses the normal browser, stable
and main build directories. It exports both solver APIs but does not change
the active game solver. After the build, `node
rebuild/2008-06/wasm-client/experimental-physics/test_embedded_solvers.cjs
<ROC_DIST>` checks the solver entry points and headless 2008 initialization:
the 2016 PGS solve, the replication-priority calculation, a Jolt contact, a
real workspace snapshot (per-primitive anchor, velocities, materials, hinge
pivot/axis and motor angles), a detached Jolt shadow stepping a real motor
joint, and write-back of the shadow pose into the real primitives.

Solver/networking mode selection (`solver_mode`, Settings > Physics &
networking in the page, persisted in `rc2008.settings`): physics 0 = 2008
(default), 1 = 2016 PGS, 2 = Jolt, 3 = Bullet (open-source Havok-class;
the proprietary Havok SDK cannot be embedded); networking 0 = 2008 relay over WebSocket
(default), 1 = 2016 replication priority, 2 = modern WebSocket. The setters
only exist in experimental builds (the page guards for them), and the Jolt
shadow/write-back refuse to run unless physics mode 2 is selected. Ownership:
Play Solo uses your own Settings; on a server the FIRST player to join owns
the modes for everyone — `mp_server.cjs` records each client's
`?netmode=&physmode=`, reports the owner modes in `/players`
(`physics`/`networking`/`owner`), and later joiners adopt them and print
the active modes to Output (solo prints its line on every solo load).
Mode 1 (2016 PGS) now also ticks live: snapshot bodies integrate gravity +
mover deltas, OBB face contacts and weld/hinge/motor rows go through the
original 2016 kernel (`rc_pgs2016_solve` via the contact-row builder, with
warm-start caching), and poses write back through the shared apply path.
In Jolt/Bullet mode `World::step` (WorldStepBrowserCompat) ticks the shadow
each substep instead of the 2008 kernel, with write-back, pose resync for
script teleports, topology-signature rebuilds (cached every 30 ticks), and
kernel fallback when the shadow cannot be built. Networking modes 1/2 do
change the live transport: the relay (`mp_server.cjs`) queues per-destination
with owner/game-server priority (mode 1 adds smallest-first; game-server
frames are never dropped by the cap), and the client sender sheds superseded
small datagrams under extreme backlog (`BrowserNetworkCompat.cpp`). Full
2016 packet formats/ownership/receiver remain unimplemented.

* `jolt_backend` wraps Jolt Physics 5.7.0 (MIT) for a single-threaded WASM
  world with boxes, spheres, velocities, poses, collision flags, fixed constraints and motorized
  hinges, assembly collision groups, per-body friction/restitution, and
  contact events (including non-collidable sensors for touch events). The
  smoke probe checks a falling box, a fixed joint and a
  motorized hinge.
* `world2008_snapshot` reads real 2008 primitives/joints (read-only);
  `world2008_jolt` builds a detached Jolt shadow from them (weld/snap ->
  fixed, rotate/motor -> hinge with a velocity motor toward `desiredAngle`
  capped at `maxVelocity`; glue joints and unsupported shapes are rejected).
  `rc_world2008_jolt_apply` writes shadow poses back the way the receiver
  does: root frames plus solved motor angles. Modes 2 (Jolt) and 3 (Bullet)
share the same tick/apply/mover machinery (`world2008_bullet` mirrors the
Jolt adapter; Bullet adds cylinder parts, geometry type 4). In multiplayer
the tick skips write-back for Humanoid character assemblies (the server
owns character physics; the receiver drives them). The tick also translates
  BodyMovers (BodyPosition/BodyVelocity/BodyAngularVelocity/BodyForce/
  BodyThrust/BodyGyro) from their kernel force laws into per-substep Jolt
  forces/torques — PD movers use the implicit form of the same law (the
  explicit form is unstable at these gains/dt in Jolt) — reading parameters
  through reflection property names. Still missing: cylinder/wedge shape
  distinction (2008 geometry reports them as ball/block), glue joints
  (shadow refuses → World::step falls back to the 2008 kernel that tick),
  Touched-event generation from Jolt contacts, mouse-drag forces, and mass
  (density) changes mid-game (not in the topology signature).
* `simd_2016_smoke` compiles the original 2016 SSE SIMD headers through
  Emscripten's WASM SIMD compatibility layer. It checks a vector operation,
  not the 2016 solver. The local `compat` directory only supplies the minimal
  assertions and unused MMX header required by this isolated probe.
* `pgs2016_backend` wraps the original 2016 `SolverKernel.cpp` and
  `SolverConfig.cpp` for standalone constraint batches, including collision
  friction and separate velocity/position stages. The `pgs` probe checks
  impulse clamping, contact friction, restitution and invalid-body rejection.
  A fixed-margin 2016-style contact builder generates normal and friction rows;
  variable-margin flags and world integration remain to be implemented. It generates
  a header containing the original `ConstraintVariables` declaration and uses
  isolated compatibility headers for types outside the numerical kernel.
  The adapter is not wired into the game: a production bridge still needs to
  construct real contact and joint rows, synchronize body state and ownership,
  preserve existing mechanics and connect matching settings to both peers.
* `replication2016_priority` ports the 2016 TopNErrors sender's error and detail
  selection into a standalone function. It does not yet implement 2016 packet
  formats, ownership, sender scheduling, time synchronization or the receiver.

2016 reference: https://github.com/Artifaqt/ROBLOX2016 at
`e0cfac59fea3a5b986843e65b0fda286e439f9fc`.
Jolt source and license: https://github.com/jrouwe/JoltPhysics at
`cf16769bb0ede9c45d57d06068ff0689e9702f5c`.
