// Unit:      unsorted/fn_0045D908.cpp
// Functions: 0x0045d908 to 0x0045d942, 2 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#define tvectormath_destructor
#include "Tiger/tvectormath.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/s_00844ed0_entry.h"

int fn_0046a5ac();
int fn_0046a5cd();

// HYPOTHESIS: a table of control names registered with fn_004d35e3, like those of the network states.
extern s_00844ed0_entry g_00843e70[12];

#include "unsorted/fn_0045d908_Object.h"
// The class is in unsorted/fn_0045d908_Object.h; empty lines keep the line numbers.








// HYPOTHESIS: a global tMatrix at 0x0090d110; its name is not known.
// FUNCTION: STARFLEETOP 0x0045d8e5
// FUNCTION: STARFLEETOP 0x0045d8f6
tMatrix g_0090d110;

// FUNCTION: STARFLEETOP 0x0045d908
void fn_0045d908_Object::fn_0045d908()
{
	m1128 = fn_0046a5ac();
	m112c = fn_0046a5cd();
	for (int i = 0; i < 12; i++) {
		fn_004d35e3(g_00843e70[i].name, g_00843e70[i].group, 0);
	}
}

// FUNCTION: STARFLEETOP 0x0045d942
void fn_0045d942()
{
	for (int i = 0; i < 12; i++) {
		fn_004d35fa(g_00843e70[i].group);
	}
}
