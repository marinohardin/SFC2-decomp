// HYPOTHESIS: the global is a string object defined in fn_00600208.cpp (a hand-written
// basic_string copy); only its address is used here.
#include "unsorted/g_00c39e48_Owner.h"
#include "Tiger/tvectormath.h"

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

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x006003ef
void fn_006003ef()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: the object is a tMatrix, from the call to mIdentity and the flag stored at +0x41.
// FUNCTION: STARFLEETOP 0x00600400
tMatrix g_00c39eb0;

#include "unsorted/g_00c39ea0_Owner.h"
#include "unsorted/g_00c39e88_Owner.h"
#include "unsorted/g_00c39e78_Owner.h"
#include "unsorted/g_00c39e68_Owner.h"

// FUNCTION: STARFLEETOP 0x0060045b
// FUNCTION: STARFLEETOP 0x0060044f
// FUNCTION: STARFLEETOP 0x0060041c
fn_00600208_string g_00c39ea0_Owner::g_00c39ea0 = "General_Error";

// FUNCTION: STARFLEETOP 0x006004c1
// FUNCTION: STARFLEETOP 0x006004b5
// FUNCTION: STARFLEETOP 0x00600482
fn_00600208_string g_00c39e88_Owner::g_00c39e88 = "ErrorOk";

// FUNCTION: STARFLEETOP 0x00600527
// FUNCTION: STARFLEETOP 0x0060051b
// FUNCTION: STARFLEETOP 0x006004e8
fn_00600208_string g_00c39e78_Owner::g_00c39e78 = "ErrorMessage";

// FUNCTION: STARFLEETOP 0x0060058d
// FUNCTION: STARFLEETOP 0x00600581
// FUNCTION: STARFLEETOP 0x0060054e
fn_00600208_string g_00c39e68_Owner::g_00c39e68 = "ErrorTitle";
