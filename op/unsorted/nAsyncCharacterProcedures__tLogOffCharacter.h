//	nAsyncCharacterProcedures__tLogOffCharacter.h
//
//	The character server's log-off procedure. Name and base from the exe's RTTI, vftable
//	0x007b36d0. Not the database procedure nAsyncDatabaseProcedure::tLogOffCharacter.
//
#if !defined( nAsyncCharacterProcedures__tLogOffCharacter_h )
#define nAsyncCharacterProcedures__tLogOffCharacter_h

#include "Switch/AsyncProcedure.h"

class tCharacterCtlrS;

namespace nAsyncCharacterProcedures { class tLogOffCharacter : public nSwitch::tAsyncProcedure
	{
	public:
		// 0x00596fed; 0x0059ac6d allocates 0x4c bytes for one.
		// HYPOTHESIS: the parameters' types and names, as in tConnectPlayer.
		tLogOffCharacter( void* relay, void* ctlr );
		virtual ~tLogOffCharacter();
		// The callbacks the constructor registers for messages 6 and 7.
		void fn_00597125( const nDataStore::tBuffer* pBuffer );
		void fn_00597259( const nDataStore::tBuffer* pBuffer );
		// HYPOTHESIS: the callback for the characters' answer; that it is this class's follows
		// from its place after the destructor (0x0059711a).
		void fn_0059737f( const nDataStore::tBuffer* pBuffer );

	protected:
		// HYPOTHESIS: the type; the constructor checks its parameter as "relay".
		void* field_44;
		// HYPOTHESIS: the type, from the place of the function called on it (0x0059942a).
		tCharacterCtlrS* field_48;
	};
}

#endif
