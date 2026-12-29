// Unit:      unsorted/tCharacterLogOnCtlrC_005F0F42.cpp
// Functions: 0x005f0f42 to 0x005f0fcf, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tCharacterLogOnCtlrC.h"
#include "unsorted/tCharacterLogOnRelayC.h"
#include "unsorted/tCharacterLogOnRelayCreator.h"

// MATCH-ONLY: inline in the SDK, as in unsorted/tClientCharacter.cpp, which claims its
// out-of-line copy (0x00429a18); the header cannot define it while that unit does.
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// Both make the relay on first use and send the server a character request through it.
// HYPOTHESIS: the casts: the controller declares its relay as a tRelay, and the creator's slot 1
// returns the object it makes as a void*.
// FUNCTION: STARFLEETOP 0x005f0f42
void tCharacterLogOnCtlrC::fn_005f0f42( const std::string& a1, const std::string& a2, const std::string& a3, const std::string& a4, double a5 )
{
	tOptex::tGuard guard( &field_118 );

	if( !field_8 )
	{
		tCharacterLogOnRelayCreator creator( this );
		field_8 = (tRelay*)creator.vfunction2();
	}

	fn_005f113b( a5 );
	( (tCharacterLogOnRelayC*)field_8 )->fn_005f1491( a1, a2, a3, a4 );

	guard.Leave();
}

// FUNCTION: STARFLEETOP 0x005f0fcf
void tCharacterLogOnCtlrC::fn_005f0fcf( const std::string& a1, const std::string& a2, const std::string& a3, int a4, double a5 )
{
	tOptex::tGuard guard( &field_118 );

	if( !field_8 )
	{
		tCharacterLogOnRelayCreator creator( this );
		field_8 = (tRelay*)creator.vfunction2();
	}

	fn_005f119f( a5 );
	( (tCharacterLogOnRelayC*)field_8 )->fn_005f15a5( a1, a2, a3, a4 );

	guard.Leave();
}
