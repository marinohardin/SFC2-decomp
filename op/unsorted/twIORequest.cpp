// Unit:      unsorted/twIORequest.cpp
// Functions: 0x006352c0 to 0x006352c0, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)
#include <windows.h>
#include "unsorted/twIORequest.h"

// FUNCTION: STARFLEETOP 0x006352c0
twIORequest::twIORequest( twIORequestType type, tPath path, void *buffer, unsigned long offset, unsigned long size, tPathCallback *callback )
{
	f_00 = type;
	f_04 = path;
	f_14 = buffer;
	f_18 = offset;
	f_1c = size;
	f_20 = callback;
}
