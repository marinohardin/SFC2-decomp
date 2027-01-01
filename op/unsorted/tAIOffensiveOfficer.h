//	tAIOffensiveOfficer.h: tAIOffensiveOfficer, the AI officer that rates headings for attack.
// Evidence:  class (RTTI; original file unknown)

#ifndef tAIOffensiveOfficer_h
#define tAIOffensiveOfficer_h 1

#include "Common/BaseTypes.h"
#include "tAIOfficer.h"
#include "unsorted/tObject_00528a11.h"

class tObject_005237dc;
class tObject_00413ac3_arg;
class fn_004afa40_Array;
class fn_00428cb5_owner;
struct fn_00519915_List;

// HYPOTHESIS: one of five pairs of shorts the constructor clears; 0x00518cf0 fills them with the
// two ends of a range of angles and passes them on as fn_005248f5_Range.
struct tAIOffensiveOfficer_Pair
{
	tAIOffensiveOfficer_Pair()
	{
		field_0x0 = 0;
		field_0x2 = 0;
	}

	short field_0x0;
	short field_0x2;
};

// HYPOTHESIS: declared only as far as tAICaptain uses it; tAICaptain's constructor passes its
// ship ID and its power object at 0xd4.
class tAIOffensiveOfficer : public tAIOfficer
{
public:
	tAIOffensiveOfficer(int aShipID, tObject_005237dc *aPower);
	virtual ~tAIOffensiveOfficer();
	// 0x00518cf0, in the vftable: takes a selector and the target's ID, and hands them to every
	// officer in the list.
	virtual void vfunction2(int *param_1, int param_2);
	// 0x00519854, in the vftable: keeps the formation and hands it to every officer in the list.
	virtual void vfunction5(tObject_00525081 *param_1);
	// HYPOTHESIS: as tAIDefensiveOfficer's vfunction15: rates a selector against the target's ID.
	virtual float vfunction15(int *param_1, int param_2);
	void fn_0051e275_inline(const int &param_1, const int &param_2);
	// HYPOTHESIS: a virtual in the original (found through the vtable), its slot not yet fitted to
	// tAIOfficer's; the second argument is unused.
	float fn_00518f59(int *param_1, int param_2);
	// HYPOTHESIS: takes a new officer and says whether it was kept; the constructor deletes one
	// for which it is false.
	bool fn_00518cbc(tAIOfficer *aOfficer);
	void fn_00518f89();
	// HYPOTHESIS: 0x00518cf0 calls it on itself without arguments; a result would not be used.
	void fn_005191f9();
	// HYPOTHESIS: 0x005191f9 calls these three on itself without arguments; it tests only the byte
	// the second returns.
	void fn_0051932c();
	bool fn_0051949d();
	void fn_0051959f();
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
	int field_0xa8;                         // +0xa8, the constructor sets 1
	tObject_00528a11 field_0xac;            // +0xac
	// HYPOTHESIS: the first length, as the constructor clears a double at +0xe0; the second is the
	// stride 0x00518f59 indexes with.
	float field_0xd0[1][4];                 // +0xd0
	double field_0xe0;                      // +0xe0
	char field_0xe8;                        // +0xe8
	char field_0xe9[0xb];
	// The destructor deletes it, calling 0x004afa40 as its destructor.
	fn_004afa40_Array *field_0xf4;          // +0xf4
	int8u field_0xf8;                       // +0xf8
	char field_0xf9[0x3];
	// HYPOTHESIS: the element type: the destructor deletes the first field_0xf8 entries through a
	// virtual destructor. The constructor clears 15 here and 15 at +0x138.
	tAIOfficer *field_0xfc[15];             // +0xfc
	// The officers of the ship's heavy weapons, and the phaser officer first, in the order the
	// constructor makes them.
	tAIOfficer *field_0x138[15];            // +0x138
	tAIOfficer *field_0x174;                // +0x174, the phaser officer
	// HYPOTHESIS: 0x0051e454 sets it to 3 for a ship standing still outside a larger formation.
	// 0x00518cf0 reads it as an unsigned count of the pairs at 0x182.
	unsigned short field_0x178;             // +0x178
	tObject_00525081 *field_0x17c;          // +0x17c
	char field_0x180[0x2];
	tAIOffensiveOfficer_Pair field_0x182[5];	// +0x182
	float field_0x198;                      // +0x198, the constructor copies fField0c
	// HYPOTHESIS: a flag 0x0051e613 copies to the captain's 0x3a44 once; the constructor sets it
	// for a ship that can use the mauler officer.
	char field_0x19c;                       // +0x19c
	char field_0x19d[0x3];
};

typedef char tAIOffensiveOfficer_size_check[ sizeof( tAIOffensiveOfficer ) == 0x1a0 ? 1 : -1 ];

#endif	// tAIOffensiveOfficer_h
