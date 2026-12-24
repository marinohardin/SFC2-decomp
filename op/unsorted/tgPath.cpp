// Unit:      unsorted/tgPath.cpp
// Functions: 0x006214a0 to 0x006214b0, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <windows.h>
#include "Tiger/tsay.h"
#include "Tiger/tstring.h"
#include "Tiger/tFSSession.h"

// FUNCTION: STARFLEETOP 0x006214a0
tString &tgPath::mGetName( void )
{
	return f_14;
}

// FUNCTION: STARFLEETOP 0x006214b0
tDir tgPath::mGetParentDir( void )
{
	return f_04;
}
