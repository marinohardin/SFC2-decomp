// Unit:      unsorted/tInfoWatchdog.cpp
// Functions: 0x005d266a to 0x005d275b, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_005d23c3_owner.h"

// HYPOTHESIS: only the destructor is declared; the rest of the class is not recovered.
class tInfoWatchdog
{
public:
	virtual ~tInfoWatchdog();
	// MATCH-ONLY: the compiler's deleting destructor, written out as a member.
	tInfoWatchdog* scalar_deleting_destructor( unsigned char flags );
	// HYPOTHESIS: vtable slot 3, which makes the object; declared non-virtual, as only its
	// bytes are evidence.
	fn_005d23c3_owner *fn_005d275b();
};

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

// FUNCTION: STARFLEETOP 0x005d275b
fn_005d23c3_owner *tInfoWatchdog::fn_005d275b()
{
	return new fn_005d23c3_owner;
}
