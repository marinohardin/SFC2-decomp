// HYPOTHESIS: the global is a string object defined in fn_00600208.cpp (a hand-written
// basic_string copy); only its address is used here.
#include "unsorted/g_00c39e48_Owner.h"

// FUNCTION: STARFLEETOP 0x006003c2
char* fn_006003c2()
{
	return (char*)&g_00c39e48_Owner::g_00c39e48;
}

// HYPOTHESIS: same string object as above (defined in fn_00600208.cpp); only its address is used.
#include "unsorted/g_00c39e30_Owner.h"

// FUNCTION: STARFLEETOP 0x006003c8
char* fn_006003c8()
{
	return (char*)&g_00c39e30_Owner::g_00c39e30;
}

// HYPOTHESIS: same string object family as above (defined in fn_00600208.cpp); only its address is used.
#include "unsorted/g_00c39e20_Owner.h"

// FUNCTION: STARFLEETOP 0x006003ce
char* fn_006003ce()
{
	return (char*)&g_00c39e20_Owner::g_00c39e20;
}

// HYPOTHESIS: same string object family as above (defined in fn_00600208.cpp); only its address is used.
#include "unsorted/g_00c39e10_Owner.h"

// FUNCTION: STARFLEETOP 0x006003d4
char* fn_006003d4()
{
	return (char*)&g_00c39e10_Owner::g_00c39e10;
}
