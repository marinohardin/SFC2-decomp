// Unit:      unsorted/tShipYard.cpp
// Functions: 0x0058fcdb to 0x0058fded, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: only the destructor is declared; the class's base and members are not recovered.
class tShipYard
{
public:
	virtual ~tShipYard();
	void* scalar_deleting_destructor( unsigned char flags );
};

// FUNCTION: STARFLEETOP 0x0058fd06
void* tShipYard::scalar_deleting_destructor( unsigned char flags )
{
	// MATCH-ONLY: spells out the compiler-generated deleting destructor, as
	// Common/DataStore/Streamable.cpp does; the destructor itself is not rebuilt.
	tShipYard::~tShipYard();
	if( flags & 1 )
	{
		::operator delete( this );
	}
	return this;
}
