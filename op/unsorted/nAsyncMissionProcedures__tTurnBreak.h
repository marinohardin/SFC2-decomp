//	nAsyncMissionProcedures__tTurnBreak.h
//
//	Name from the exe's RTTI (.?AVtTurnBreak@nAsyncMissionProcedures@@), vftable 0x007b30ac. The constructor is 0x0057e639;
//	0x00586496 allocates 0x8c bytes for one.
//
#if !defined( nAsyncMissionProcedures__tTurnBreak_h )
#define nAsyncMissionProcedures__tTurnBreak_h

#include "Switch/AsyncProcedure.h"
#include "unsorted/nStoredProcedureArguments__tTurnAnnouncement.h"

namespace nAsyncMissionProcedures { class tTurnBreak : public nSwitch::tAsyncProcedure
	{
	public:
		// HYPOTHESIS: the first parameter's meaning and both types; the constructor stores the
		// second, which its check names "relay", at +0x44 and the first at +0x48.
		tTurnBreak( void* param_1, void* relay );
		virtual ~tTurnBreak();
		virtual void vfunction5();
		// HYPOTHESIS: the callbacks for the two messages the constructor registers, 1 and 2.
		void fn_0057e7a1( const nDataStore::tBuffer* buffer );
		void fn_0057e899( const nDataStore::tBuffer* buffer );

	protected:
		// HYPOTHESIS: the relay the procedure belongs to (the constructor stores its second argument).
		void* field_44;
		// HYPOTHESIS: the constructor's first argument, the builder's member at +0xd0.
		void* field_48;
		nStoredProcedureArguments::tTurnAnnouncement field_4c;
	};
}

typedef char nAsyncMissionProcedures_tTurnBreak_size_is_0x8c[ sizeof( nAsyncMissionProcedures::tTurnBreak ) == 0x8c ? 1 : -1 ];

#endif
