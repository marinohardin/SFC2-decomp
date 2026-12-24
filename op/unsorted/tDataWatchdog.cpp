// Unit:      unsorted/tDataWatchdog.cpp
// Functions: 0x005a4d65 to 0x005a4e56, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tServerWatchdog.h"

#include <typeinfo.h>

#include "unsorted/tDataValidatorS.h"

// Name from the exe's RTTI (.?AVtDataWatchdog@@, derived from tServerWatchdog). It adds no member.
class tDataWatchdog : public tServerWatchdog
{
public:
	tDataWatchdog();
	virtual ~tDataWatchdog();
	// HYPOTHESIS: the signature of the base's pure slot 2, which 0x005a4e56 fills.
	virtual void	vfunction3( void );
	// HYPOTHESIS: the body in slot 2 returns the new object, which slot 1 hands back, but the base
	// declares the slot void; so it is defined here under its address.
	void*			fn_005a4e56( void );
};

// FUNCTION: STARFLEETOP 0x005a4d65
tDataWatchdog::tDataWatchdog()
	: tServerWatchdog( "DataServer", typeid( tDataValidatorS ) )
{
}

// FUNCTION: STARFLEETOP 0x005a4e2f
// FUNCTION: STARFLEETOP 0x005a4e4b
tDataWatchdog::~tDataWatchdog()
{
}

// FUNCTION: STARFLEETOP 0x005a4e56
void* tDataWatchdog::fn_005a4e56( void )
{
	return new tDataValidatorS;
}
