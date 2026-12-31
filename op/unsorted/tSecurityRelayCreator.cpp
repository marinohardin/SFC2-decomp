// Unit:      unsorted/tSecurityRelayCreator.cpp
// Functions: 0x0060700f to 0x006070a3, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tMetaClientCreator.h"

#include "unsorted/tSecurityRelayC.h"

#include "unsorted/tSecurityRelayCreator.h"

extern "C" int atexit(void (*func)(void));
void fn_004bd431();
// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x00607003
void fn_00607003()
{
	atexit( fn_004bd431 );
}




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

// FUNCTION: STARFLEETOP 0x00607098
tSecurityRelayCreator::~tSecurityRelayCreator()
{
}

// FUNCTION: STARFLEETOP 0x006070a3
tSecurityRelayC *tSecurityRelayCreator::fn_006070a3()
{
	return new tSecurityRelayC;
}
