// Unit:      unsorted/tClockWatchdog.cpp
// Functions: 0x005c7c29 to 0x005c7d1a, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: only what the deleting destructor needs is declared.
class tClockWatchdog
{
public:
	virtual ~tClockWatchdog();
	// MATCH-ONLY: the compiler's deleting destructor, written out as a member.
	tClockWatchdog* scalar_deleting_destructor( unsigned char flags );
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
