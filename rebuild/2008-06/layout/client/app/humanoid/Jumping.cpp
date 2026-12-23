// =============================================================================
// Jumping.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/humanoid/Jumping.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "v8world/ClumpStage2008.h"
#include "v8world/SleepStage2008.h"

namespace RBX
{
	IStage::StageType ClumpStage::getStageType()
	{
		return CLUMP_STAGE;
	}

	IStage::StageType SleepStage::getStageType()
	{
		return SLEEP_STAGE;
	}
}

// ---- merged from Jumping_update.cpp ----
#pragma float_control(precise, off, push)

struct Vector3 {
	float x, y, z;
};

__forceinline const float& minimum(const float& a, const float& b)
{
	return b < a ? b : a;
}

struct ForceReceiver {
	void apply(const Vector3*, const Vector3*);
};

struct BodyLink {
	char reserved[0x2c];
	ForceReceiver* receiver;
};

struct MassSource {
	float getMass();
};

struct Body {
	char reserved0[0x10];
	BodyLink* link;
	char reserved1[0x14];
	MassSource* massSource;
	char reserved2[0x60];
	float mass;
	char reserved3[0x38];
	float height;

	const void* get();
	const Vector3* getVelocity();
	void apply(const Vector3*);
};

struct Owner {
	Body* getBody();
};

struct BodyHolder {
	char reserved[0x10];
	Body* body;
};

struct Character {
	char reserved[0xa0];
	BodyHolder* holder;
};

struct Jumping {
	char reserved0[0x11];
	unsigned char finished;
	char reserved1[0x1a];
	Vector3 position;

	void baseUpdate(float);
	Owner* getOwner();
	Character* getCharacter();
	void update(float);
};

void Jumping::update(float dt)
{
	baseUpdate(dt);
	if (finished)
		return;

	Body* body = getOwner()->getBody();
	float amount;
	if (!body)
		goto finish;

	body->get();
	amount = (50.0f - body->height) * 5000.0f;
	if (amount <= 0.0f) {
		finish:
		finished = 1;
		return;
	}

	if (!getCharacter())
		return;

	Body* other = getCharacter()->holder->body;
	dt = other->massSource
		? other->massSource->getMass()
		: other->mass;

	float mass = body->massSource
		? body->massSource->getMass()
		: body->mass;
	dt = minimum(mass, dt) * amount;

	const float& vertical = body->getVelocity()->y;
	if (dt > vertical) {
		dt -= vertical;
		Vector3 force;
		force.x = 0.0f;
		force.y = dt;
		force.z = 0.0f;
		body->apply(&force);

		ForceReceiver* receiver = other->link->receiver;
		force.x = 0.0f;
		force.y = -dt;
		force.z = 0.0f;
		if (receiver)
			receiver->apply(&force, &position);
	}
}
