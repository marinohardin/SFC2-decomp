// Unit:      unsorted/fn_006076F0.cpp
// Functions: 0x006076f0 to 0x006076f6, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_0060a54d_class.h"
#include "unsorted/fn_0060a5d6_owner.h"
#include "unsorted/tCurrentTime.h"
#include "unsorted/tCompassRose.h"

// FUNCTION: STARFLEETOP 0x006076f0
long tCompassRose::vfunction2()
{
	return 800;
}

// HYPOTHESIS: its class is not known; it takes no argument and does not use this.
class fn_006076f6_owner
{
public:
	tCurrentTime fn_006076f6();
};

// HYPOTHESIS: answers the time the player info panel holds.
// FUNCTION: STARFLEETOP 0x006076f6
tCurrentTime fn_006076f6_owner::fn_006076f6()
{
	return ( (fn_0060a5d6_owner*)fn_00607d61() )->dc_GetPlayerInfoPanel()->fn_005fecdf();
}
