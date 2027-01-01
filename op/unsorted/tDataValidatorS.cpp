// Unit:      unsorted/tDataValidatorS.cpp
// Functions: 0x005a28ad to 0x005a29f8, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tMapRelayS.h"

#include "unsorted/tDataValidatorS.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
inline tMemberCallback<tnMemberClass,tnResult>::tMemberCallback( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}


inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}























#include "unsorted/fn_004bd431_Object.h"
// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x005a28a1 _$E22
fn_004bd431_Object g_005a28a1_object;

// FUNCTION: STARFLEETOP 0x005a28ad
tDataValidatorS::tDataValidatorS()
{
	tOptex::tGuard guard( &field_b8 );

	field_d8.fn_005a37c3();
}

// FUNCTION: STARFLEETOP 0x005a292c
// FUNCTION: STARFLEETOP 0x005a2948
tDataValidatorS::~tDataValidatorS()
{
	field_b8.Enter();
	field_b8.Leave();
}

// FUNCTION: STARFLEETOP 0x005a29b2
bool tDataValidatorS::fn_slot3( void )
{
	tOptex::tGuard guard( &field_b8 );

	fn_005d3c14();
	guard.Leave();
	return false;
}

typedef tMemberCallback<tDataValidatorS,nSwitch::tAsyncProcedure**> tDataValidatorS_callback;

// FUNCTION: STARFLEETOP 0x005a29f8
void tDataValidatorS::fn_slot4( void )
{
	tOptex::tGuard guard( &field_b8 );

	fn_0071b620( 0, new tDataValidatorS_callback( this, &tDataValidatorS::fn_005a3003 ) );
	fn_0071b620( 1, new tDataValidatorS_callback( this, &tDataValidatorS::fn_005a3067 ) );
	fn_0071b620( 2, new tDataValidatorS_callback( this, &tDataValidatorS::fn_005a30ce ) );
	fn_0071b620( 3, new tDataValidatorS_callback( this, &tDataValidatorS::fn_005a3135 ) );
	fn_0071b620( 4, new tDataValidatorS_callback( this, &tDataValidatorS::fn_005a3197 ) );
	fn_0071b620( 5, new tDataValidatorS_callback( this, &tDataValidatorS::fn_005a31fe ) );
	guard.Leave();
}
