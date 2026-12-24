// Unit:      Meta/Servers/Map/AsyncMapProcedures/AsyncMapProcedures_CharacterLoggedOn.cpp
// Functions: 0x005aa306 to 0x005aa306, 1 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"
#include "Source/MetaClient/MetaClientCharacter/nAsyncClientCharacterProcedures__tCharacterLoggedOn.h"
#include "unsorted/tAddressMgr.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// Empty lines keep the validate on the original's line, 32.







// MATCH-ONLY: the header declares the controller's four bytes at 0x44 as padding, which no
// initializer can name; the comma stores it there before the address is asked for.
// FUNCTION: STARFLEETOP 0x005aa306
nAsyncMapProcedures::tCharacterLoggedOn::tCharacterLoggedOn( void* ctlr ) :
	field_48( ( *(void**)pad44 = ctlr, tAddressMgr::Instance() )->GetCharacterRelayAddress() )
{
	validate( ctlr );
	fn_00718f10( 8, new tMemberCallback<tCharacterLoggedOn,const nDataStore::tBuffer*>( this, fn_005aa434 ) );
	fn_00718f10( 9, new tMemberCallback<tCharacterLoggedOn,const nDataStore::tBuffer*>( this, fn_005aa525 ) );
	fn_00719050();
}
