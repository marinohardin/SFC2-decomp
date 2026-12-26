// Unit:      unsorted/fn_0054F4D9.cpp
// Functions: 0x0054f4d9 to 0x0054f4d9, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Switch/Switch.h"
#include "unsorted/tObject_005d27f1.h"
#include "unsorted/tAddressMgr.h"

// MATCH-ONLY: the object fn_005d27f1 returns is the tAddressMgr; this name reaches 0x005d2b0b,
// tAddressMgr::GetClockRelayAddress.
class fn_005d2b0b_Object
{
public:
	tSmartPtr<nSwitch::tAddress> fn_005d2b0b() { return ( (tAddressMgr*)this )->GetClockRelayAddress(); }
};

// HYPOTHESIS: the class is not known; it is the object at +0x4c of another (0x0057e9db adds 0x4c
// and jumps here) and sends a message to the address while its byte at +0x3c is set.
class fn_0054f4d9_owner
{
public:
	void fn_0054f4d9();

	char field_00[0x3c];
	bool field_3c;
};

// FUNCTION: STARFLEETOP 0x0054f4d9
void fn_0054f4d9_owner::fn_0054f4d9()
{
	if ( field_3c )
		nSwitch::tSwitch::fn_00713b20()->fn_00714000( ( (fn_005d2b0b_Object *)fn_005d27f1() )->fn_005d2b0b().Get(), 5, 0 );
}
