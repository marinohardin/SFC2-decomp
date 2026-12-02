// Unit:      unsorted/fn_004BF505.cpp
// Functions: 0x004bf505 to 0x004bf5c8, 7 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: only the members and virtuals the constructor below needs; the base's size follows
// from the first member tEventAction stores to.
class tActionBase
{
public:
	tActionBase();
	virtual ~tActionBase();

	char m04[0x14];
};

// HYPOTHESIS: member types and names; the class name is the RTTI name of the vtable stored.
class tEventAction : public tActionBase
{
public:
	tEventAction(long param_1);

	short m18;
	long m1c;
	long m20;
	long m24;
};

// FUNCTION: STARFLEETOP 0x004bf5c8
tEventAction::tEventAction(long param_1)
{
	m1c = param_1;
	m18 = 0;
	m20 = 0;
	m24 = 0;
}
