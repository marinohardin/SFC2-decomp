// Unit:      Meta/Servers/Character/AsyncCharacterProcedures/AsyncCharacterProcedures_ConnectPlayer.cpp
// Functions: 0x00591c99 to 0x00591c99, 1 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"
#include "unsorted/nAsyncCharacterProcedures__tConnectPlayer.h"
// The class is in the header above; empty lines keep the line numbers.


















// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}
// The validates stay on the original's lines, 40 and 41.
// FUNCTION: STARFLEETOP 0x00591c99
nAsyncCharacterProcedures::tConnectPlayer::tConnectPlayer( void* relay, void* ctlr ) :
	field_44( relay ),
	field_48( ctlr )
{
	validate( relay );
	validate( ctlr );
	fn_00718f10( 2, new tMemberCallback<tConnectPlayer,const nDataStore::tBuffer*>( this, fn_00591de9 ) );
	fn_00718f10( 3, new tMemberCallback<tConnectPlayer,const nDataStore::tBuffer*>( this, fn_00591efe ) );
	fn_00719050();
}
