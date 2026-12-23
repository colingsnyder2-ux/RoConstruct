// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// L2 queue: three tiny forwarders (unit-local stubs; layouts INFERRED from the asm, owner adds aliases/real headers).
namespace G3D { template<class T> struct Array; }
namespace RBX
{
	struct Primitive; class Assembly; class Kernel;

	struct SpatialHash { void step(const G3D::Array<Primitive*>& prims); };      // 0065abf0 (callee, defined elsewhere)
	struct ContactManager {
		SpatialHash* hash;                                                       // INFERRED: [this+0] is the callee's this (mov ecx,[ecx])
		void stepWorld(const G3D::Array<Primitive*>& prims);                     // 0060cc60
	};
	void ContactManager::stepWorld(const G3D::Array<Primitive*>& prims) { hash->step(prims); }

	struct PrimAssemblyHolder { char pad[0x24]; Assembly* assembly; };           // INFERRED: [x+0x24] read by 005e7560
	struct Primitive {
		char pad[0x5c]; PrimAssemblyHolder* holder;
		Assembly* getAssemblyNoCheck() const;                                    // 005e7560
	};
	Assembly* Primitive::getAssemblyNoCheck() const { return holder->assembly; }

	struct KernelOwner { virtual void v0(); virtual void v1(); virtual void v2(); virtual Kernel& getKernel(); }; // INFERRED: slot 3 (+0xc)
	struct World {
		char pad[0x88]; KernelOwner* owner;
		Kernel& getKernel();                                                     // 005e9150
	};
}
