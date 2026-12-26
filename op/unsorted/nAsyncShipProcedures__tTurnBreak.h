//	nAsyncShipProcedures__tTurnBreak.h
//
//	Name from the exe's RTTI (.?AVtTurnBreak@nAsyncShipProcedures@@), vftable 0x007b32e0. The constructor is 0x00589515;
//	0x0058dda5 allocates 0xb8 bytes for one.
//
#if !defined( nAsyncShipProcedures__tTurnBreak_h )
#define nAsyncShipProcedures__tTurnBreak_h

#include "Switch/AsyncProcedure.h"
#include "unsorted/tCurrentTime.h"
#include "unsorted/nStoredProcedureArguments__tTurnAnnouncement.h"

namespace nAsyncShipProcedures { class tTurnBreak : public nSwitch::tAsyncProcedure
	{
	public:
		// HYPOTHESIS: the parameter follows the sibling procedures of this namespace.
		tTurnBreak( void* relay );
		virtual ~tTurnBreak();
		virtual void vfunction5();
		// HYPOTHESIS: the callback the constructor registers for message 1.
		void fn_00589610( const nDataStore::tBuffer* buffer );
		// HYPOTHESIS: 0x00589610 calls these two on itself; what they return is not known.
		void fn_005896a0();
		void fn_005897d4();

	protected:
		// HYPOTHESIS: the relay the procedure belongs to (the constructor stores its argument).
		void* field_44;
		tCurrentTime field_48;
		nStoredProcedureArguments::tTurnAnnouncement field_78;
	};
}

typedef char nAsyncShipProcedures_tTurnBreak_size_is_0xb8[ sizeof( nAsyncShipProcedures::tTurnBreak ) == 0xb8 ? 1 : -1 ];

#endif
