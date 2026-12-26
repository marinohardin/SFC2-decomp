// Unit:      unsorted/fn_0043C91C.cpp
// Functions: 0x0043c91c to 0x0043c955, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tOfficerSystem.h"
#include "unsorted/fn_00510a85_object.h"
#include "unsorted/tScienceOfficerSystem.h"

// HYPOTHESIS: the class is unknown; its slot 34, +0x38 and +0x3c are a ship system's and the
// byte at +0xb0 is the first after an officer system.
class fn_0043c91c_owner : public tOfficerSystem
{
public:
	char fn_0043c91c();

	char field_b0;
};

// FUNCTION: STARFLEETOP 0x0043c91c
char fn_0043c91c_owner::fn_0043c91c()
{
	field_38 = 3.0f;
	field_b0 = 1;
	if (vfunction35())
		g_p0096d5d8->fn_00510a85(15);
	field_3c = 3.0f;
	return field_b0;
}

// FUNCTION: STARFLEETOP 0x0043c955
float tScienceOfficerSystem::fn_0043c955()
{
	if (field_b0)
		return field_bc;
	return 0.0f;
}
