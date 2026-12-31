// Unit:      unsorted/tInfoWatchdog.cpp
// Functions: 0x005d266a to 0x005d275b, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tServerWatchdog.h"

#include <typeinfo.h>

#include "unsorted/fn_005d23c3_owner.h"

// The class is in unsorted/tInfoRelayS.cpp; the constructor needs only its typeid.
class tInfoRelayS;

#include "unsorted/tInfoWatchdog.h"












// The class is in the header above; empty lines keep the line numbers.

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005d265e
void fn_005d265e()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x005d266a
tInfoWatchdog::tInfoWatchdog()
	: tServerWatchdog( "InfoServer", typeid( tInfoRelayS ) )
{
}

// FUNCTION: STARFLEETOP 0x005d2734
// MATCH-ONLY: the scalar deleting destructor is compiler-generated and has no source line, so
// it is written out as a member.
tInfoWatchdog* tInfoWatchdog::scalar_deleting_destructor( unsigned char flags )
{
	this->tInfoWatchdog::~tInfoWatchdog();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

// FUNCTION: STARFLEETOP 0x005d2750
tInfoWatchdog::~tInfoWatchdog()
{
}

// FUNCTION: STARFLEETOP 0x005d275b
fn_005d23c3_owner *tInfoWatchdog::fn_005d275b()
{
	return new fn_005d23c3_owner;
}
