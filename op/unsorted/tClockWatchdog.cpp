// Unit:      unsorted/tClockWatchdog.cpp
// Functions: 0x005c7c29 to 0x005c7d1a, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the object slot 3 below makes; only its size and the call of its constructor
// (0x005c64b0) are evidence.
class fn_005c64b0_owner
{
public:
	fn_005c64b0_owner();
	char field_00[0x1b0];
};

// HYPOTHESIS: only what the deleting destructor needs is declared.
class tClockWatchdog
{
public:
	virtual ~tClockWatchdog();
	// MATCH-ONLY: the compiler's deleting destructor, written out as a member.
	tClockWatchdog* scalar_deleting_destructor( unsigned char flags );
	// HYPOTHESIS: vtable slot 3, which makes the object; declared non-virtual, as only its
	// bytes are evidence.
	fn_005c64b0_owner *fn_005c7d1a();
};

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

// FUNCTION: STARFLEETOP 0x005c7d1a
fn_005c64b0_owner *tClockWatchdog::fn_005c7d1a()
{
	return new fn_005c64b0_owner;
}
