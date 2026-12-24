//	nAsyncScoreProcedures__tTurnBreak.h
//
//	Name from the exe's RTTI (.?AVtTurnBreak@nAsyncScoreProcedures@@), vftable 0x007b3954. The constructor is 0x005a2708;
//	0x005a3067 allocates 0x88 bytes for one.
//
#if !defined( nAsyncScoreProcedures__tTurnBreak_h )
#define nAsyncScoreProcedures__tTurnBreak_h

#include "Switch/AsyncProcedure.h"
#include "unsorted/nStoredProcedureArguments__tTurnAnnouncement.h"

namespace nAsyncScoreProcedures { class tTurnBreak : public nSwitch::tAsyncProcedure
	{
	public:
		// HYPOTHESIS: the parameter follows the sibling procedures of this namespace.
		tTurnBreak( void* relay );
		virtual ~tTurnBreak();
		virtual void vfunction5();
		// HYPOTHESIS: the callback for the message the constructor registers, 1.
		void fn_005a2818( const nDataStore::tBuffer* buffer );

	protected:
		// HYPOTHESIS: the relay the procedure belongs to (the constructor stores its argument).
		void* field_44;
		nStoredProcedureArguments::tTurnAnnouncement field_48;
	};
}

typedef char nAsyncScoreProcedures_tTurnBreak_size_is_0x88[ sizeof( nAsyncScoreProcedures::tTurnBreak ) == 0x88 ? 1 : -1 ];

#endif
