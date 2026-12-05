//	tAIDefensiveOfficer.h: tAIDefensiveOfficer, the AI officer that rates headings for defence.
// Evidence:  class (RTTI; original file unknown)

#ifndef tAIDefensiveOfficer_h
#define tAIDefensiveOfficer_h 1

#include "tAIOfficer.h"

class tObject_00528a11;

// HYPOTHESIS: declared only as far as tAICaptain uses it; its constructor takes the ship ID.
class tAIDefensiveOfficer : public tAIOfficer
{
public:
	tAIDefensiveOfficer(int aShipID);
	virtual ~tAIDefensiveOfficer();
	// HYPOTHESIS: rates a selector against the target's ID; 0x0051e613 weighs the offensive and
	// defensive officers' answers. Not slot 6 of tAIOfficer, which returns nothing
	// (0x0051f9e9), so taken as the first slot after tAIOfficer's.
	virtual float vfunction15(int *param_1, int param_2);
	// HYPOTHESIS: a mode 0x0051e613 tests for 0 to 5 and hands to the helm officer.
	int fn_00515288();
	// HYPOTHESIS: a value 0x0051e613 hands to the helm officer with the mode.
	int fn_005152ae();
	// HYPOTHESIS: fills the table at 0x3c for the selector; the byte at 0x38 then voids it.
	void fn_0051503d(tObject_00528a11 aSelector);

	char field_0x14[0x14];
	// HYPOTHESIS: the target ID; 0x0051e613 sets it to the captain's.
	int field_0x28;                         // +0x28
	char field_0x2c[0xc];                   // +0x2c
	char field_0x38;                        // +0x38
	char field_0x39[0x3];                   // +0x39
	// HYPOTHESIS: indexed by the selector's values at +0x4 and +0x8; the first bound is not known.
	float field_0x3c[2][4];                 // +0x3c
	char field_0x5c[0xc];                   // +0x5c
};

#endif	// tAIDefensiveOfficer_h
