//	tObject_004b94dc.h: the object 0x00523574 returns, which the captains report to.
// Evidence:  0x0051c280 and 0x0051f1ed (original name and file unknown)

#ifndef tObject_004b94dc_h
#define tObject_004b94dc_h 1

class tObject_00525081;
class tObject_0042496f;
struct tObject_0051c81f_result;

// HYPOTHESIS: the object 0x00523574 (a method of the object at 0x0090bed4) returns for an ID;
// its method 0x004b94dc (7 bytes) returns an integer that 0x0051e275 compares with slot 0x84
// of the object at 0x0092deb4.
class tObject_004b94dc
{
public:
	int fn_004b94dc();
	// HYPOTHESIS: a truth value for a ship and a flag; 0x0051f1ed passes 0 for orders 30 and 31,
	// 1 for 35 and 45.
	bool fn_0051cb40(tObject_0042496f *aShip, int aValue);
	// HYPOTHESIS: takes the values 0x0051f559 fills by address.
	void fn_0051c280(struct tObject_0051c280_arg *aArg);
	// HYPOTHESIS: chooses a target for the ship with the ID and returns it, its ID first;
	// 0x0051f602 passes 1, 0 and whether the ship's kind at 0x870 is 0x16.
	tObject_0051c81f_result fn_0051c81f(int aID, int param_3, int param_4, bool param_5);

	char field_0x0[0x114];                  // +0x0
	// HYPOTHESIS: a formation; 0x0051f184 sets it when it is still empty.
	tObject_00525081 *field_0x114;          // +0x114
};

#endif	// tObject_004b94dc_h
