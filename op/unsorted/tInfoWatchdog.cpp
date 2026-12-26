// Unit:      unsorted/tInfoWatchdog.cpp
// Functions: 0x005d266a to 0x005d275b, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tServerWatchdog.h"

#include <typeinfo.h>

#include "unsorted/fn_005d23c3_owner.h"

// The class is in unsorted/tInfoRelayS.cpp; the constructor needs only its typeid.
class tInfoRelayS;

// Name from the exe's RTTI (.?AVtInfoWatchdog@@, derived from tServerWatchdog). It adds no member.
class tInfoWatchdog : public tServerWatchdog
{
public:
	tInfoWatchdog();
	virtual ~tInfoWatchdog();
	// MATCH-ONLY: the compiler's deleting destructor, written out as a member.
	tInfoWatchdog* scalar_deleting_destructor( unsigned char flags );
	// HYPOTHESIS: the signature of the base's pure slot 2, which 0x005d275b fills.
	virtual void	vfunction3( void );
	// HYPOTHESIS: vtable slot 3, which makes the object; declared non-virtual, as only its
	// bytes are evidence.
	fn_005d23c3_owner *fn_005d275b();
};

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
