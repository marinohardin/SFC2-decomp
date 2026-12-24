//	tAIDefensiveOfficer.h: tAIDefensiveOfficer, the AI officer that rates headings for defence.
// Evidence:  class (RTTI; original file unknown)

#ifndef tAIDefensiveOfficer_h
#define tAIDefensiveOfficer_h 1

#include "tAIShieldReinforcementOfficer.h"

class tObject_00528a11;
struct fn_005249c5_List;

// Derives from tAIShieldReinforcementOfficer (RTTI; the constructor 0x00514ea1 calls its
// constructor 0x0051aa59 and the destructor 0x00514ef4 its destructor), so it also has the
// tExtraEnergyRequest base at +0x14. Size 0x68: tAICaptain holds it at 0x37a8 and its next
// member at 0x3810.
// HYPOTHESIS: declared only as far as tAICaptain uses it; its constructor takes the ship ID.
class tAIDefensiveOfficer : public tAIShieldReinforcementOfficer
{
public:
	tAIDefensiveOfficer(int aShipID);
	virtual ~tAIDefensiveOfficer();
	// HYPOTHESIS: rates a selector against the target's ID; 0x0051e613 weighs the offensive and
	// defensive officers' answers. Not slot 6 of tAIOfficer, which returns nothing
	// (0x0051f9e9), so taken as the first slot after tAIOfficer's.
	virtual float vfunction15(int *param_1, int param_2);
	// HYPOTHESIS: slot 2: on the first call, calls slot 105 of the ship's object from slot 94;
	// then keeps the target ID.
	void fn_00514f06(int *param_1, int param_2);
	// HYPOTHESIS: a mode 0x0051e613 tests for 0 to 5 and hands to the helm officer.
	int fn_00515288();
	// HYPOTHESIS: a value 0x0051e613 hands to the helm officer with the mode.
	int fn_005152ae();
	// HYPOTHESIS: fills the table at 0x3c for the selector; the byte at 0x38 then voids it.
	void fn_0051503d(tObject_00528a11 aSelector);

	// tAIShieldReinforcementOfficer's two members, not declared in that class yet (see there).
	char field_0x1c[0x4];                   // +0x1c
	// HYPOTHESIS: the list of ranges 0x00515288 and 0x005152ae search.
	fn_005249c5_List *field_0x20;           // +0x20
	// HYPOTHESIS: a flag; the constructor clears it and slot 2 (0x00514f06) sets it.
	char field_0x24;                        // +0x24
	char field_0x25[0x3];                   // +0x25
	// HYPOTHESIS: the target ID; 0x0051e613 sets it to the captain's.
	int field_0x28;                         // +0x28
	char field_0x2c[0x4];                   // +0x2c
	// HYPOTHESIS: the time 0x0051503d last filled the table; it runs once per clock value.
	double field_0x30;                      // +0x30
	char field_0x38;                        // +0x38
	char field_0x39[0x3];                   // +0x39
	// HYPOTHESIS: indexed by the selector's values at +0x4 and +0x8; 0x0051503d
	// fills one row.
	float field_0x3c[1][4];                 // +0x3c
	// HYPOTHESIS: the ship's six shield strengths, all but the first in reverse order; 0x00514fc8
	// rates one of them with its neighbours.
	int field_0x4c[6];                      // +0x4c
	char field_0x64[0x4];                   // +0x64

	// MATCH-ONLY: the scalar deleting destructor, written out as a member.
	tAIDefensiveOfficer* scalar_deleting_destructor( unsigned char flags );
};

typedef char tAIDefensiveOfficer_size_is_0x68[sizeof(tAIDefensiveOfficer) == 0x68 ? 1 : -1];

#endif	// tAIDefensiveOfficer_h
