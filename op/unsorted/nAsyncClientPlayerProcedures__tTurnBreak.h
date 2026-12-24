//	nAsyncClientPlayerProcedures__tTurnBreak.h
//
//	Name from the exe's RTTI (.?AVtTurnBreak@nAsyncClientPlayerProcedures@@), vftable 0x007b5b58. The constructor is 0x005fe544;
//	0x005ff745 allocates 0x88 bytes for one.
//
#if !defined( nAsyncClientPlayerProcedures__tTurnBreak_h )
#define nAsyncClientPlayerProcedures__tTurnBreak_h

#include "Switch/AsyncProcedure.h"
#include "unsorted/nStoredProcedureArguments__tTurnAnnouncement.h"

namespace nAsyncClientPlayerProcedures { class tTurnBreak : public nSwitch::tAsyncProcedure
	{
	public:
		// HYPOTHESIS: the parameter follows the sibling procedures of this namespace.
		tTurnBreak( void* relay );
		virtual ~tTurnBreak();
		virtual void vfunction5();
		// HYPOTHESIS: the callback for the message the constructor registers, 1.
		void fn_005fe654( const nDataStore::tBuffer* buffer );

	protected:
		// HYPOTHESIS: the relay the procedure belongs to (the constructor stores its argument).
		void* field_44;
		nStoredProcedureArguments::tTurnAnnouncement field_48;
	};
}

typedef char nAsyncClientPlayerProcedures_tTurnBreak_size_is_0x88[ sizeof( nAsyncClientPlayerProcedures::tTurnBreak ) == 0x88 ? 1 : -1 ];

#endif
