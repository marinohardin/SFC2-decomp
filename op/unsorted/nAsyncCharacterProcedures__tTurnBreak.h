//	nAsyncCharacterProcedures__tTurnBreak.h
//
//	Name from the exe's RTTI (.?AVtTurnBreak@nAsyncCharacterProcedures@@), vftable 0x007b3754. The constructor is 0x005981fe;
//	0x0059aa4c allocates 0x8c bytes for one.
//
#if !defined( nAsyncCharacterProcedures__tTurnBreak_h )
#define nAsyncCharacterProcedures__tTurnBreak_h

#include "Switch/AsyncProcedure.h"
#include "unsorted/nStoredProcedureArguments__tTurnAnnouncement.h"

namespace nAsyncCharacterProcedures { class tTurnBreak : public nSwitch::tAsyncProcedure
	{
	public:
		// HYPOTHESIS: the types; the constructor's checks name the parameters "relay" and "ctlr".
		tTurnBreak( void* relay, void* ctlr );
		virtual ~tTurnBreak();
		virtual void vfunction5();
		// The callback the constructor registers for message 1.
		void fn_0059833f( const nDataStore::tBuffer* pBuffer );

	protected:
		// HYPOTHESIS: the relay the procedure belongs to (the constructor stores its first argument).
		void* field_44;
		// HYPOTHESIS: the constructor's second argument, the builder's member at +0xd0.
		void* field_48;
		nStoredProcedureArguments::tTurnAnnouncement field_4c;
	};
}

typedef char nAsyncCharacterProcedures_tTurnBreak_size_is_0x8c[ sizeof( nAsyncCharacterProcedures::tTurnBreak ) == 0x8c ? 1 : -1 ];

#endif
