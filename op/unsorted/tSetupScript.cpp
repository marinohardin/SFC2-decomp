// Unit:      unsorted/tSetupScript.cpp

#include "unsorted/tSetupScript.h"
#include <stdlib.h>
#include "Tiger/tvectormath.h"

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global; 0x004bd431 is its destructor wrapper.
// FUNCTION: STARFLEETOP 0x00534e96
void fn_00534e96()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: a matrix that starts as identity; its name is not known.
// FUNCTION: STARFLEETOP 0x00534ea7
tMatrix g_00c31ed0;

// FUNCTION: STARFLEETOP 0x00534eb9
tSetupScript::tSetupScript()
{
}

// FUNCTION: STARFLEETOP 0x00534f05
// FUNCTION: STARFLEETOP 0x00534f21
tSetupScript::~tSetupScript()
{
}
