// Unit:      unsorted/tState_Namespace_LoadSave__tState_Load.cpp
// Functions: 0x0046b477 to 0x0046b600, 7 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tState_Namespace_LoadSave__tState_Load.h"
#include "unsorted/c_0046aa10_msg.h"

void fn_0046aa58();

// HYPOTHESIS: the state's name, a writable character array in the original's data.
extern char g_00846bac[];

// FUNCTION: STARFLEETOP 0x0046b477
char *tState_Namespace_LoadSave::tState_Load::vfunction13()
{
	return g_00846bac;
}

// HYPOTHESIS: the empty body at 0x005d80e0, which the linker shares among many functions, is here
// a free function taking one address (the caller removes the argument).
void fn_005d80e0(void *);
// HYPOTHESIS: an object in the original's data whose type is not recovered.
extern char g_0090e08c[];

// FUNCTION: STARFLEETOP 0x0046b47d
bool tState_Namespace_LoadSave::tState_Load::vfunction2()
{
	fn_005d80e0(g_0090e08c);
	return true;
}

// FUNCTION: STARFLEETOP 0x0046b48b
void tState_Namespace_LoadSave::tState_Load::vfunction3()
{
	c_0046aa10_message msg;
	while (fn_0046aa10(&msg))
	{
		if (msg.id == 0x102)
		{
			fn_0046aa58();
			return;
		}
	}
	fn_00469e0c("Tactical");
}

// FUNCTION: STARFLEETOP 0x0046b600
tState_Namespace_LoadSave::tState_Load::tState_Load()
{
}
