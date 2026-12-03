// Unit:      unsorted/fn_0045D908.cpp
// Functions: 0x0045d908 to 0x0045d942, 2 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_004D3143.h"
#include "unsorted/s_00844ed0_entry.h"

int fn_0046a5ac();
int fn_0046a5cd();

// HYPOTHESIS: a table of control names registered with fn_004d35e3, like those of the network states.
extern s_00844ed0_entry g_00843e70[12];

// HYPOTHESIS: the symbol table gives this member function no class; only the members used here
// are declared, and their types are read from the accesses.
class fn_0045d908_Object {
public:
	void fn_0045d908();

	char m00[0x1128];
	int m1128;
	int m112c;
};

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
