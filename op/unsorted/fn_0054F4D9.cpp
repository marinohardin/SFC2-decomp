// Unit:      unsorted/fn_0054F4D9.cpp
// Functions: 0x0054f4d9 to 0x0054f4d9, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Switch/Switch.h"
#include "unsorted/tObject_005d27f1.h"

// HYPOTHESIS: 0x005d2b0b is a member of the object fn_005d27f1 returns, in the form of the three
// declared in unsorted/tObject_005d27f1.h; it is reached through this cast.
class fn_005d2b0b_Object
{
public:
	tSmartPtr<nSwitch::tAddress> fn_005d2b0b();
};

#include "unsorted/fn_0054f4d9_owner.h"
// The class is in the header above; empty lines keep the line numbers.









// FUNCTION: STARFLEETOP 0x0054f4d9
void fn_0054f4d9_owner::fn_0054f4d9()
{
	if ( field_3c )
		nSwitch::tSwitch::fn_00713b20()->fn_00714000( ( (fn_005d2b0b_Object *)fn_005d27f1() )->fn_005d2b0b().Get(), 5, 0 );
}
