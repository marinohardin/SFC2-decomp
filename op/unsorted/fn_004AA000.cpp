// Unit:      unsorted/fn_004AA000.cpp
// Functions: 0x004aa2ac to 0x004aa2ac, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tShuttleConversionBase.h"

// FUNCTION: STARFLEETOP 0x004aa2ac
tShuttleConversionBase *fn_004aa2ac( tEntity *pEntity, long n, long kind )
{
	switch( kind )
	{
	case 0:
		return new tShuttleConvertToAdmin( pEntity, n );
	case 1:
		return new tShuttleConvertToSuicide( pEntity, n );
	case 2:
		return new tShuttleConvertToScatterPack( pEntity, n );
	case 3:
		return new tShuttleConvertToSensorDecoy( pEntity, n );
	case 4:
		return new tShuttleConvertToAssault( pEntity, n );
	}
	return 0;
}
