// BROWSER DEVIATION: the receiver's donor Assembly layout does not match the
// 2008 Clump that backs Primitive::getAssembly. Use the native assembly bridge.
#include "Network/PhysicsSenders2008.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/ModelInstance.h"
#include "v8world/Primitive.h"
#include "Network/ClientProxy2008.h"
#include "humanoid/Humanoid2008.h"
#include <G3D/g3dmath.h>
#include <cmath>

extern "C" unsigned int rbxBrowserAssemblyMotorCount(const void* assembly);
extern "C" void rbxBrowserAssemblySetMotor(void* assembly, unsigned int index, float angle);

// Friend of RBX::Humanoid (Humanoid2008.h); BrowserPlatformCompat.cpp defines its other static member.
struct NativeHumanoid2008Layout {
	static void stopWalkDrive(RBX::Humanoid* humanoid) { humanoid->walkDirection = G3D::Vector3::zero(); }
};

namespace RBX { namespace Network {
	// BROWSER DEVIATION (explode lane 12-13): setPhysics writes the frame only, but the local kernel keeps
	// simulating a played-back part between pins, so its body velocity piles up the gravity and contact
	// impulses of every step it is pinned against. Measured in MP with server-side bomb debris at rest:
	// the client copies carried 200+ studs/s and 13000 rad/s, and a character touching one was flung
	// or went NaN (camera focus NaN). Give a pinned part the velocity of the playback itself.
	// Through the out-of-line Primitive::setPV (005e85b0): the inline donor getBody() reads the
	// donor Primitive layout, not the 2008 one (+0xa0), and faults on the client.
	static void setPlaybackVelocity(PartInstance* part, const G3D::CoordinateFrame& frame, const G3D::Vector3& linear)
	{
		part->getPrimitive()->setPV(PV(frame, Velocity(linear, G3D::Vector3::zero())));
	}

	void InterpolatingPhysicsReceiver::PartItem::setPosition(const History& sample)
	{
		part->setPhysics(sample.frame);
		setPlaybackVelocity(part.get(), sample.frame, G3D::Vector3::zero());
		if (sample.motorAngles.empty()) return;
		Assembly* assembly = part->getPrimitive()->getAssembly();
		if (assembly && rbxBrowserAssemblyMotorCount(assembly) == sample.motorAngles.size())
			for (unsigned int i = 0; i < sample.motorAngles.size(); ++i)
				rbxBrowserAssemblySetMotor(assembly, i, sample.motorAngles[i]);
	}

	void InterpolatingPhysicsReceiver::PartItem::interpolate(const History& from, const History& to, float alpha)
	{
		G3D::CoordinateFrame frame = from.frame.lerp(to.frame, alpha);
		part->setPhysics(frame);
		int segMs = (int)(to.timestamp - from.timestamp);
		setPlaybackVelocity(part.get(), frame, segMs > 0 ? (to.frame.translation - from.frame.translation) * (1000.0f / segMs) : G3D::Vector3::zero());
		if (from.motorAngles.empty() || from.motorAngles.size() != to.motorAngles.size()) return;
		Assembly* assembly = part->getPrimitive()->getAssembly();
		if (assembly && rbxBrowserAssemblyMotorCount(assembly) == from.motorAngles.size())
			for (unsigned int i = 0; i < from.motorAngles.size(); ++i)
				rbxBrowserAssemblySetMotor(assembly, i, G3D::lerp(from.motorAngles[i], to.motorAngles[i], alpha));
	}

	// Keep playback and traversal in this translation unit: the original
	// compiler can inline the donor-layout helpers into both callers.
	bool InterpolatingPhysicsReceiver::PartItem::step(unsigned int time)
	{
		if (part->getDragging() || !part->getPrimitive()->getAssembly()) return false;
		if (!count) return true;
		if (count == 1) { setPosition(history[head]); return true; }
		double t = time - interval;
		const History* newer = NULL;
		for (int i = 0; i < count; ++i) {
			const History& item = history[(head + 8 - i) % 8];
			if (!(item.timestamp > t)) {
				if (newer) {
					int denom = (int)(newer->timestamp - item.timestamp);
					if (denom <= 0) setPosition(*newer);
					else interpolate(item, *newer, (float)(t - item.timestamp) / (float)denom);
					return true;
				}
				newer = &item;
				break;
			}
			newer = &item;
		}
		if (count >= 2 && !(newer->timestamp > t)) {
			const History& prev = history[(head + 7) % 8];
			int segMs = (int)(newer->timestamp - prev.timestamp);
			bool consistent = true;
			if (count >= 3 && segMs > 0) {
				const History& prev2 = history[(head + 6) % 8];
				int segMs2 = (int)(prev.timestamp - prev2.timestamp);
				if (segMs2 > 0) {
					G3D::Vector3 v = (newer->frame.translation - prev.frame.translation) * (1000.0f / segMs);
					G3D::Vector3 old = (prev.frame.translation - prev2.frame.translation) * (1000.0f / segMs2);
					float dot = v.x * old.x + v.y * old.y + v.z * old.z;
					if (dot <= 0.0f || (old.magnitude() > 1.0f && v.magnitude() < 0.5f * old.magnitude())) consistent = false;
				}
			}
			double extraMs = t - newer->timestamp;
			double capMs = 300.0;
			if (segMs > 0 && 3.0 * segMs < capMs) capMs = 3.0 * segMs;
			if (consistent && segMs > 0 && extraMs > 0) {
				if (extraMs > capMs) extraMs = capMs;
				G3D::Vector3 disp = (newer->frame.translation - prev.frame.translation) * (float)(extraMs / segMs);
				float taxi = fabsf(disp.x) + fabsf(disp.y) + fabsf(disp.z);
				if (taxi > 25.0f) disp = disp * (25.0f / taxi);
				History extrapolated = *newer;
				extrapolated.frame.translation = newer->frame.translation + disp;
				setPosition(extrapolated);
				return true;
			}
		}
		setPosition(*newer);
		return true;
	}

	// BROWSER DEVIATION (sync lane 12-13): while the client stands still its held mirror is anchored.
	// A client pushing into a wall rests with its torso slightly inside it (held there by its walk force);
	// re-pinned into that pose without the force, the server's contact springs threw the copy 1.6 studs out
	// each step (speed ~48 studs/s) and now and then flung it (1000 studs/s). Primitive-level anchor on the
	// sampled assembly root (005e80d0): the assembly is not simulated, and no property change is raised.
	// (CanCollide off did not work: Humanoid::onEvent rewrites the torso flag every step.)
	// ponytail: a server script (or a late joiner) reads Anchored = true on a player who is standing still.
	void setMirrorAnchor(PartInstance* part, bool anchored)
	{
		part->getPrimitive()->setAnchor(anchored);
	}

	// BROWSER DEVIATION (sync lane 12-13): the server's mirror of a client-owned character (interval 0,
	// kept in the receiver by PhysicsReceiverClockBrowserCompat.cpp) is held on the client's track every
	// server step: the newest sample advanced by its age (at most 100 ms) at the velocity the samples
	// show over >= 100 ms, and given that velocity. Applied once per sample and left to the server's own
	// simulation, the mirror walked at the server Humanoid's full walk speed between samples (a client
	// below 30 Hz, a touch-stick magnitude < 1 or a client stopped at a wall all disagree), snapped back
	// on each sample (sawtooth seen by every other player, rockets spawned off the track) and was ejected
	// from walls the client stood against. Single-segment velocities (33 ms of sender clock) are too
	// noisy to extrapolate from: that version doubled the server-side speed jitter.
	static bool stepServerMirror(InterpolatingPhysicsReceiver::PartItem& item, unsigned int time)
	{
		if (item.part->getDragging() || !item.part->getPrimitive()->getAssembly()) return false;
		if (!item.count) return true;
		const InterpolatingPhysicsReceiver::History& newest = item.history[item.head];
		G3D::Vector3 v = G3D::Vector3::zero();
		for (int i = 1; i < item.count; ++i) {
			const InterpolatingPhysicsReceiver::History& old = item.history[(item.head + 8 - i) % 8];
			int dt = (int)(newest.timestamp - old.timestamp);
			if (dt <= 0 || dt > 400) break;
			v = (newest.frame.translation - old.frame.translation) * (1000.0f / dt);
			if (dt >= 100) break;
		}
		if (v.magnitude() > 150.0f) v = v.direction() * 150.0f;
		// Stop on the FIRST sample that shows no displacement (the client stopped, e.g. ran into a wall):
		// waiting for three extrapolated the mirror into that wall, and one server step of contact springs
		// kicked it ~5 studs before it was anchored.
		if (item.count >= 2 && (newest.frame.translation - item.history[(item.head + 7) % 8].frame.translation).magnitude() < 0.02f)
			v = G3D::Vector3::zero();
		if (v.magnitude() < 0.5f) v = G3D::Vector3::zero();   // client standing still: no drift, no push into walls
		// Lead = the sample's age on this clock (offset-normalized, so it excludes the fastest transit),
		// at most 100 ms. Adding half the RakNet ping (lead up to 200 ms) overshot: the mirror ran into
		// its own fresh rocket (self-kills on an open floor) and was pushed into walls again.
		int age = (int)(time - newest.timestamp);
		if (age < 0) age = 0;
		int lead = age;
		if (lead > 100) lead = 100;
		InterpolatingPhysicsReceiver::History target = newest;
		target.frame.translation += v * (lead * 0.001f);
		// The client simulates this character: stop the server Humanoid's own walk drive (its replicated
		// walk direction), which otherwise pushed the held mirror into walls every step (server-side
		// speed 8-10 studs/s while the client stood still, occasional ejection). Field write: no property
		// change, so nothing replicates back to the owner.
		if (ModelInstance* model = dynamic_cast<ModelInstance*>(item.part->getParent()))
			if (Humanoid* humanoid = model->findModifierOfType<Humanoid>()) {
				NativeHumanoid2008Layout::stopWalkDrive(humanoid);
				// a dead mirror is released, so its pieces fall
				setMirrorAnchor(item.part.get(), v == G3D::Vector3::zero() && humanoid->getHealth() > 0.0f);
			}
		item.setPosition(target);
		setPlaybackVelocity(item.part.get(), target.frame, v);
		return true;
	}

	void InterpolatingPhysicsReceiver::step(unsigned int time)
	{
		bool server = dynamic_cast<Server::ClientProxy*>(replicator) != NULL;
		PartItems::nth_index<0>::type& index = items.get<0>();
		PartItems::nth_index<0>::type::iterator it = index.begin();
		while (it != index.end()) {
			PartItem& item = const_cast<PartItem&>(*it);
			bool mirror = server && item.interval == 0.0 && dynamic_cast<ModelInstance*>(item.part->getParent());
			if (!(mirror ? stepServerMirror(item, time) : item.step(time))) it = index.erase(it);
			else ++it;
		}
	}
} }
