// Unit:      unsorted/tSecurityRelayCreator.cpp
// Functions: 0x0060700f to 0x006070a3, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tMetaClientCreator.h"

#include "unsorted/tSecurityRelayC.h"

// HYPOTHESIS: derives from tMetaClientCreator, whose constructor its constructor calls.
class tSecurityRelayCreator : public tMetaClientCreator
{
public:
	tSecurityRelayCreator();
	virtual ~tSecurityRelayCreator();
	virtual void vfunction3();
	// MATCH-ONLY: the compiler's deleting destructor, written out as a member.
	tSecurityRelayCreator* scalar_deleting_destructor( unsigned char flags );
	// HYPOTHESIS: vtable slot 3, which makes the object; declared non-virtual, as only its
	// bytes are evidence.
	tSecurityRelayC *fn_006070a3();
};

// FUNCTION: STARFLEETOP 0x0060700f
tSecurityRelayCreator::tSecurityRelayCreator()
	: tMetaClientCreator("SecurityRelayC")
{
}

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

// FUNCTION: STARFLEETOP 0x006070a3
tSecurityRelayC *tSecurityRelayCreator::fn_006070a3()
{
	return new tSecurityRelayC;
}
