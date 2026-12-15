// Unit:      unsorted/tState_Namespace_LoadSave__tState_Load.cpp
// Functions: 0x0046b477 to 0x0046b600, 7 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tState_Namespace_LoadSave__tState_Load.h"

// HYPOTHESIS: the state's name, a writable character array in the original's data.
extern char g_00846bac[];

// FUNCTION: STARFLEETOP 0x0046b477
char *tState_Namespace_LoadSave::tState_Load::vfunction13()
{
	return g_00846bac;
}
