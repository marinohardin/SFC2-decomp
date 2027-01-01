// Unit:      unsorted/tCharacterLogOnCtlrC.cpp
// Functions: 0x005f0e21 to 0x005f0ebb, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tCharacterLogOnCtlrC.h"
#include "unsorted/tRelay.h"

tThreadState *fn_005d4c97();

// MATCH-ONLY: inline in the SDK, as in unsorted/tClientCharacter.cpp, which claims its
// out-of-line copy (0x00429a18); the header cannot define it while that unit does.
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// FUNCTION: STARFLEETOP 0x005f0e21
tCharacterLogOnCtlrC::tCharacterLogOnCtlrC() :
	field_8( NULL ),
	field_104( 0 ),
	field_108( 0 ),
	field_10c( 0 ),
	field_110( 60.0 ),
	field_118( fn_005d4c97()->DefaultThreadObjectUse() )
{
}

// FUNCTION: STARFLEETOP 0x005f0e9f
// FUNCTION: STARFLEETOP 0x005f0ebb
tCharacterLogOnCtlrC::~tCharacterLogOnCtlrC()
{
	tOptex::tGuard guard( &field_118 );

	if( field_8 )
	{
		delete field_8;
		field_8 = NULL;
	}
}
