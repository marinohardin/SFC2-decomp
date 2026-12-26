// Unit:      unsorted/fn_006CE000.cpp
// Functions: 0x006ce010 to 0x006cefc0, 22 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <winsock2.h>
#include "unsorted/WONAPI__SocketOp.h"

// HYPOTHESIS: the owner's class and the pointed-at class are unknown; the object is counted at +4.
class fn_006ced70_owner
{
public:
	WONAPI::SmartPtr< fn_0046de63_Object > fn_006ced70();

	char pad_00[0x68];
	fn_0046de63_Object* field_68;
};

// FUNCTION: STARFLEETOP 0x006ced70
WONAPI::SmartPtr< fn_0046de63_Object > fn_006ced70_owner::fn_006ced70()
{
	return field_68;
}
