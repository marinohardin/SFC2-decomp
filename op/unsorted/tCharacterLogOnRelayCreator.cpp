// Unit:      unsorted/tCharacterLogOnRelayCreator.cpp
// Functions: 0x005f1766 to 0x005f17ad, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: a reduced declaration: the destructor and the deleting destructor only.
class tCharacterLogOnRelayCreator
{
public:
	virtual ~tCharacterLogOnRelayCreator();
	tCharacterLogOnRelayCreator* scalar_deleting_destructor( unsigned char flags );
};

// MATCH-ONLY: the scalar deleting destructor is compiler-generated and has no source line, so
// it is written out as a member.
// FUNCTION: STARFLEETOP 0x005f1786
tCharacterLogOnRelayCreator* tCharacterLogOnRelayCreator::scalar_deleting_destructor( unsigned char flags )
{
	this->tCharacterLogOnRelayCreator::~tCharacterLogOnRelayCreator();
	if( flags & 1 )
		::operator delete( this );
	return this;
}
