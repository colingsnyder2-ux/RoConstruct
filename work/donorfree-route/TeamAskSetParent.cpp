// Harness glue (NOT native source): the donor rbxgs Team.h inlines askSetParent as `return true`, so Insert Object
// lists Team. The authentic 2008 body (native-classes/Team.cpp, metadata: "The only valid location for a Team
// object is under the Teams service") is below. Minimal declarations: dynamic_cast matches RTTI by decorated name.
// Delete when the donor Team is replaced by the native class.
namespace RBX
{
	class Instance { public: virtual ~Instance(); };
	class Teams : public Instance {};
	class Team { public: virtual bool askSetParent(const Instance* instance) const; };

	bool Team::askSetParent(const Instance* instance) const
	{
		return dynamic_cast<const Teams*>(instance) != 0;
	}
}
