#include "Source/MetaClient/MetaClientNews/MetaClientNewsPanel.h"
#include "unsorted/tMetaClientNewsCtlrC.h"
#include "Common/MemberCallback.h"

// The SDK's template constructor, which Common/MemberCallback.h leaves to the units that
// instantiate it; the original inlines it in 0x005df17a.
template< typename tnMemberClass, typename tnResult >
inline tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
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

// FUNCTION: STARFLEETOP 0x005df04e
tMetaClientNewsPanel::tMetaClientNewsPanel()
{
	field_d8 = new tMetaClientNewsCtlrC( this );
}

// FUNCTION: STARFLEETOP 0x005df0a3
// FUNCTION: STARFLEETOP 0x005df0bf
tMetaClientNewsPanel::~tMetaClientNewsPanel()
{
	tOptex::tGuard guard( &field_b8 );
	delete field_d8;
	field_d8 = 0;
}

// FUNCTION: STARFLEETOP 0x005df134
bool tMetaClientNewsPanel::fn_slot3( void )
{
	tOptex::tGuard guard( &field_b8 );
	fn_005d3c14();
	guard.Leave();
	return false;
}

// FUNCTION: STARFLEETOP 0x005df17a
void tMetaClientNewsPanel::fn_slot4( void )
{
	tOptex::tGuard guard( &field_b8 );
	fn_0071b620( 0, new tMemberCallback< tMetaClientNewsPanel, nSwitch::tAsyncProcedure** >( this, fn_005df484 ) );
	fn_0071b620( 2, new tMemberCallback< tMetaClientNewsPanel, nSwitch::tAsyncProcedure** >( this, fn_005df4ee ) );
	fn_0071b620( 3, new tMemberCallback< tMetaClientNewsPanel, nSwitch::tAsyncProcedure** >( this, fn_005df557 ) );
	guard.Leave();
}

// FUNCTION: STARFLEETOP 0x005df479
void tMetaClientNewsPanel::fn_slot15( void )
{
	field_d8->fn_005dd4bb();
}
