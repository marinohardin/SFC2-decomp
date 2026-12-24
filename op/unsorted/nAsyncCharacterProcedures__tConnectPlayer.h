//	nAsyncCharacterProcedures__tConnectPlayer.h
//
#if !defined( nAsyncCharacterProcedures__tConnectPlayer_h )
#define nAsyncCharacterProcedures__tConnectPlayer_h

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

#endif
