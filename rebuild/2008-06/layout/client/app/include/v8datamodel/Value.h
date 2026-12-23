// =============================================================================
// Value.h
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/include/v8datamodel/Value.h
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

#pragma once
#include "v8tree/Instance.h"
#include "v8datamodel/BrickColor.h"
#include <G3D/CoordinateFrame.h>

namespace RBX
{
	extern char sIntValue[];
	extern char sBoolValue[];
	extern char sFloatValue[];
	extern char sColor3Value[];
	extern char sVector3Value[];
	extern char sBrickColorValue[];
	extern char sStringValue[];
	extern char sCFrameValue[];
	extern char sDoubleValue[];	// 0095d9f0 "NumberValue"; RTTI .?AV?$Value@N$1?sDoubleValue@RBX@@3PADA@RBX@@ (vtable 0084948c)

	template<typename ValueType, const char* ClassName>
	class Value : public DescribedCreatable<Value<ValueType, ClassName>, Instance, ClassName>
	{
	private:
		ValueType value;
	private:
		static const ValueType defaultValue;
	public:
		static Reflection::BoundProp<ValueType, 1> desc_Value;
		static Reflection::SignalDesc<Value, void(ValueType)> desc_ValueChanged;

	public:
		Value();
		const Value& getValue() const;
		void setValue(const Value&);
	protected:
		virtual bool askSetParent(const Instance*) const;
	private:
		void onValueChanged(const Reflection::PropertyDescriptor&);
	};

	typedef Value<int,			sIntValue>			IntValue;
	typedef Value<bool,			sBoolValue>		BoolValue;
	typedef Value<float,		sFloatValue>		FloatValue;
	typedef Value<G3D::Color3,	sColor3Value>		Color3Value;
	typedef Value<G3D::Vector3,	sVector3Value>		Vector3Value;
	typedef Value<BrickColor,	sBrickColorValue>	BrickColorValue;
	typedef Value<std::string,	sStringValue>		StringValue;
	typedef Value<G3D::CoordinateFrame, sCFrameValue> CFrameValue;
	typedef Value<double,		sDoubleValue>		DoubleValue;	// 2008-06: the only Value<double>; no Value<float> RTTI exists

	extern char sObjectValue[];

	class ObjectValue : public DescribedCreatable<ObjectValue, Instance, sObjectValue>
	{
	private:
		boost::shared_ptr<Instance> value;
	public:
		static Reflection::RefPropDescriptor<ObjectValue, Instance> desc_Value;
		static Reflection::SignalDesc<ObjectValue, void(boost::shared_ptr<Instance>)> desc_ValueChanged;

	public:
		ObjectValue();
		Instance* getValue() const;
		void setValue(Instance*);
	protected:
		virtual bool askSetParent(const Instance*) const;
	private:
		void onValueChanged(const Reflection::PropertyDescriptor&);
	};

	void registerValueClasses();
}
