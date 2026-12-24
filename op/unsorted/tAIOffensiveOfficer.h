//	tAIOffensiveOfficer.h: tAIOffensiveOfficer, the AI officer that rates headings for attack.
// Evidence:  class (RTTI; original file unknown)

#ifndef tAIOffensiveOfficer_h
#define tAIOffensiveOfficer_h 1

#include "Common/BaseTypes.h"
#include "tAIOfficer.h"

class tObject_005237dc;
class tObject_00413ac3_arg;
class fn_004afa40_Array;
class fn_00428cb5_owner;
struct fn_00519915_List;

// HYPOTHESIS: declared only as far as tAICaptain uses it; tAICaptain's constructor passes its
// ship ID and its power object at 0xd4.
class tAIOffensiveOfficer : public tAIOfficer
{
public:
	tAIOffensiveOfficer(int aShipID, tObject_005237dc *aPower);
	virtual ~tAIOffensiveOfficer();
	// HYPOTHESIS: as tAIDefensiveOfficer's vfunction15: rates a selector against the target's ID.
	virtual float vfunction15(int *param_1, int param_2);
	void fn_0051e275_inline(const int &param_1, const int &param_2);
	// HYPOTHESIS: 0x0051e613 passes the captain's target ID; the address lies far from the
	// officer's other methods, so it may belong to a base.
	void fn_00420f2f(int aID);
	// HYPOTHESIS: a virtual in the original (found through the vtable), its slot not yet fitted to
	// tAIOfficer's; the second argument is unused.
	float fn_00518f59(int *param_1, int param_2);
	void fn_00518f89();
	// HYPOTHESIS: takes a value; tAICaptain's 0x0051f0e1 passes 0 before ordering a disengage.
	void fn_00519130(int param_1);
	// HYPOTHESIS: reads six floats of the target's shields into the table at 0x0096e41c.
	void fn_00519895();
	// HYPOTHESIS: fills the list with the entries the first argument gives for this ship and the
	// ID in the second.
	void fn_00519915(fn_00428cb5_owner *param_1, int param_2, int param_3, fn_00519915_List *aList);
	// HYPOTHESIS: these return the counts 0x0051e613 turns into ratios; those taking a float
	// get 0.3.
	short fn_00519a88();
	short fn_00519ac3(float param_1);
	short fn_00519b08();
	short fn_00519b43(float param_1);
	short fn_00519b88();
	short fn_00519bc3();
	// HYPOTHESIS: draws what the officer knows through the object given; tAICaptain's 0x005200c8
	// ends with it.
	void fn_00519c02(tObject_00413ac3_arg *aObject);

	char field_0x14[0x88];
	// HYPOTHESIS: -1 while there is nothing to rate; 0x00518f59 then returns zero.
	int field_0x9c;                         // +0x9c
	int field_0xa0;                         // +0xa0
	int field_0xa4;                         // +0xa4
	char field_0xa8[0x28];
	// HYPOTHESIS: the first length; the second is the stride 0x00518f59 indexes with.
	float field_0xd0[2][4];                 // +0xd0
	char field_0xf0[0x4];
	// The destructor deletes it, calling 0x004afa40 as its destructor.
	fn_004afa40_Array *field_0xf4;          // +0xf4
	int8u field_0xf8;                       // +0xf8
	char field_0xf9[0x3];
	// HYPOTHESIS: the element type and the length: the destructor deletes the first field_0xf8
	// entries through a virtual destructor, and the room up to +0x178 holds 31.
	tAIOfficer *field_0xfc[0x1f];           // +0xfc
	// HYPOTHESIS: 0x0051e454 sets it to 3 for a ship standing still outside a larger formation.
	short field_0x178;                      // +0x178
	char field_0x17a[0x22];
	// HYPOTHESIS: a flag 0x0051e613 copies to the captain's 0x3a44 once.
	char field_0x19c;                       // +0x19c
	char field_0x19d[0x3];
};

#endif	// tAIOffensiveOfficer_h
