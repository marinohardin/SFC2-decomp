//	tActionBase.h: tActionBase, the base of the actions a control runs, and tEventAction.
// Evidence:  class (RTTI: constructor 0x004bf5ef, destructor 0x004bf654; tEventAction's
// constructor 0x004bf5c8 stores its vftable; original file unknown)

#ifndef tActionBase_h
#define tActionBase_h 1

// HYPOTHESIS: only the members and virtuals the constructor in fn_004BF505.cpp needs; the base's
// size follows from the first member tEventAction stores to.
class tActionBase
{
public:
	tActionBase();
	virtual ~tActionBase();

	char m04[0x14];
};

typedef char tActionBase_size_is_0x18[ sizeof( tActionBase ) == 0x18 ? 1 : -1 ];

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

typedef char tEventAction_size_is_0x28[ sizeof( tEventAction ) == 0x28 ? 1 : -1 ];

#endif	// tActionBase_h
