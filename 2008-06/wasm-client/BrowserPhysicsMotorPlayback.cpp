// BROWSER DEVIATION: the receiver's donor Assembly layout does not match the
// 2008 Clump that backs Primitive::getAssembly. Use the native assembly bridge.
#include "Network/PhysicsSenders2008.h"
#include "v8datamodel/PartInstance.h"
#include <G3D/g3dmath.h>
#include <cmath>

extern "C" unsigned int rbxBrowserAssemblyMotorCount(const void* assembly);
extern "C" void rbxBrowserAssemblySetMotor(void* assembly, unsigned int index, float angle);

namespace RBX { namespace Network {
	void InterpolatingPhysicsReceiver::PartItem::setPosition(const History& sample)
	{
		part->setPhysics(sample.frame);
		if (sample.motorAngles.empty()) return;
		Assembly* assembly = part->getPrimitive()->getAssembly();
		if (assembly && rbxBrowserAssemblyMotorCount(assembly) == sample.motorAngles.size())
			for (unsigned int i = 0; i < sample.motorAngles.size(); ++i)
				rbxBrowserAssemblySetMotor(assembly, i, sample.motorAngles[i]);
	}

	void InterpolatingPhysicsReceiver::PartItem::interpolate(const History& from, const History& to, float alpha)
	{
		part->setPhysics(from.frame.lerp(to.frame, alpha));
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

	void InterpolatingPhysicsReceiver::step(unsigned int time)
	{
		PartItems::nth_index<0>::type& index = items.get<0>();
		PartItems::nth_index<0>::type::iterator it = index.begin();
		while (it != index.end()) {
			if (!const_cast<PartItem&>(*it).step(time)) it = index.erase(it);
			else ++it;
		}
	}
} }
