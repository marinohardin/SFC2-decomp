//	nAsyncNewsProcedures__tTurnBreak.h
//
//	Name from the exe's RTTI (.?AVtTurnBreak@nAsyncNewsProcedures@@), vftable 0x007b3a74. The constructor is 0x005a5a7a;
//	0x005a60e9 allocates 0x84 bytes for one.
//
#if !defined( nAsyncNewsProcedures__tTurnBreak_h )
#define nAsyncNewsProcedures__tTurnBreak_h

#include "Switch/AsyncProcedure.h"
#include "unsorted/nStoredProcedureArguments__tTurnAnnouncement.h"

namespace nAsyncNewsProcedures { class tTurnBreak : public nSwitch::tAsyncProcedure
	{
	public:
		tTurnBreak();
		virtual ~tTurnBreak();
		virtual void vfunction5();
		// HYPOTHESIS: the callback the constructor registers for message 1.
		void fn_005a5b55( const nDataStore::tBuffer* buffer );
		void fn_005a5baf();

	protected:
		nStoredProcedureArguments::tTurnAnnouncement field_44;
	};
}

typedef char nAsyncNewsProcedures_tTurnBreak_size_is_0x84[ sizeof( nAsyncNewsProcedures::tTurnBreak ) == 0x84 ? 1 : -1 ];

#endif
