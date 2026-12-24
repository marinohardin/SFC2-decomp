// Unit:      Meta/Servers/Character/AsyncCharacterProcedures/AsyncCharacterProcedures_ConnectPlayer.cpp
// Functions: 0x00591c99 to 0x00591c99, 1 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"
#include "unsorted/nAsyncCharacterProcedures__tLogOnCharacter.h"

// Name from the exe's RTTI; vftable 0x007b3410, destructor 0x00591dae.
namespace nAsyncCharacterProcedures { class tConnectPlayer : public nSwitch::tAsyncProcedure
	{
	public:
		tConnectPlayer( void* relay, void* ctlr );
		virtual ~tConnectPlayer();
		// HYPOTHESIS: the callbacks for the two messages the constructor registers, 2 and 3.
		void fn_00591de9( const nDataStore::tBuffer* buffer );
		void fn_00591efe( const nDataStore::tBuffer* buffer );

	protected:
		// HYPOTHESIS: the types; the constructor checks both as "relay" and "ctlr".
		void* field_44;
		void* field_48;
		nStoredProcedureArguments::tCharacterRequest field_4c;
	};
}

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
