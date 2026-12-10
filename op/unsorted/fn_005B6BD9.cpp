// Unit:      unsorted/fn_005B6BD9.cpp
// Functions: 0x005b6bd9 to 0x005b6f26, 17 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Log/LogStream.h"

// FUNCTION: STARFLEETOP 0x005b6edd
// HYPOTHESIS: maps a ship class type to its bit flag; names of the types are not recovered.
long __stdcall fn_005b6edd( long classType )
{
	switch( classType )
	{
	case 0xd:
		return 0x10;
	case 0xe:
		return 4;
	case 0xf:
		return 2;
	case 0x10:
		return 1;
	case 0x13:
		return 8;
	default:
		nLog::error << "Unknown class type" << nLog::report;
		return 0;
	}
}
