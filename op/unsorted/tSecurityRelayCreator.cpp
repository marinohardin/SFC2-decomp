// Unit:      unsorted/tSecurityRelayCreator.cpp
// Functions: 0x0060700f to 0x006070a3, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: only the destructor is declared; the rest of the class is not recovered.
class tSecurityRelayCreator
{
public:
	virtual ~tSecurityRelayCreator();
	// MATCH-ONLY: the compiler's deleting destructor, written out as a member.
	tSecurityRelayCreator* scalar_deleting_destructor( unsigned char flags );
};

// FUNCTION: STARFLEETOP 0x0060707c
// MATCH-ONLY: the scalar deleting destructor is compiler-generated and has no source line, so
// it is written out as a member.
tSecurityRelayCreator* tSecurityRelayCreator::scalar_deleting_destructor( unsigned char flags )
{
	this->tSecurityRelayCreator::~tSecurityRelayCreator();
	if( flags & 1 )
		::operator delete( this );
	return this;
}
