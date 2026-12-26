// Unit:      unsorted/tClockWatchdog.cpp
// Functions: 0x005c7c29 to 0x005c7d1a, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tServerWatchdog.h"

#include <typeinfo.h>

// HYPOTHESIS: the object slot 3 below makes; only its size and the call of its constructor
// (0x005c64b0) are evidence.
class fn_005c64b0_owner
{
public:
	fn_005c64b0_owner();
	char field_00[0x1b0];
};

// The class is in unsorted/tClockRelayS.cpp; the constructor needs only its typeid.
class tClockRelayS;

// Name from the exe's RTTI (.?AVtClockWatchdog@@, derived from tServerWatchdog). It adds no member.
class tClockWatchdog : public tServerWatchdog
{
public:
	tClockWatchdog();
	virtual ~tClockWatchdog();
	// MATCH-ONLY: the compiler's deleting destructor, written out as a member.
	tClockWatchdog* scalar_deleting_destructor( unsigned char flags );
	// HYPOTHESIS: the signature of the base's pure slot 2, which 0x005c7d1a fills.
	virtual void	vfunction3( void );
	// HYPOTHESIS: vtable slot 3, which makes the object; declared non-virtual, as only its
	// bytes are evidence.
	fn_005c64b0_owner *fn_005c7d1a();
};

// FUNCTION: STARFLEETOP 0x005c7c29
tClockWatchdog::tClockWatchdog()
	: tServerWatchdog( "ClockServer", typeid( tClockRelayS ) )
{
}

// FUNCTION: STARFLEETOP 0x005c7cf3
// MATCH-ONLY: the scalar deleting destructor is compiler-generated and has no source line, so
// it is written out as a member.
tClockWatchdog* tClockWatchdog::scalar_deleting_destructor( unsigned char flags )
{
	this->tClockWatchdog::~tClockWatchdog();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

// FUNCTION: STARFLEETOP 0x005c7d0f
tClockWatchdog::~tClockWatchdog()
{
}

// FUNCTION: STARFLEETOP 0x005c7d1a
fn_005c64b0_owner *tClockWatchdog::fn_005c7d1a()
{
	return new fn_005c64b0_owner;
}
