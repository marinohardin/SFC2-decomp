// Unit:      unsorted/tAIHeavyPhaserOfficer.cpp
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tAIWeaponOfficer.h"

// HYPOTHESIS: the base is tAIWeaponOfficer, from slot 18's call to its version; only the
// override 0x00512711 needs is declared.
class tAIHeavyPhaserOfficer : public tAIWeaponOfficer
{
public:
	virtual float vfunction18(int8u param_1, tObject_00429103 *param_2, tObject_005142b3_entry *param_3);
};

// FUNCTION: STARFLEETOP 0x00512711
// HYPOTHESIS: passes the weapon entry's index and the fields of param_3 to param_2 before
// the base computes the value; what fn_00428ce4 records is not known.
float tAIHeavyPhaserOfficer::vfunction18(int8u param_1, tObject_00429103 *param_2,
	tObject_005142b3_entry *param_3)
{
	param_2->fn_00428ce4(fEntries[param_1].fIndex, param_3->field_0x0, param_3->field_0x4);
	return tAIWeaponOfficer::vfunction18(param_1, param_2, param_3);
}
