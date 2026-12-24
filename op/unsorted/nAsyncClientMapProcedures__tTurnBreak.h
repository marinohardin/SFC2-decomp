//	nAsyncClientMapProcedures__tTurnBreak.h
//
//	Name from the exe's RTTI (.?AVtTurnBreak@nAsyncClientMapProcedures@@), vftable 0x007b4f58. The constructor is 0x005e1606;
//	0x005e5430 allocates 0x84 bytes for one.
//
#if !defined( nAsyncClientMapProcedures__tTurnBreak_h )
#define nAsyncClientMapProcedures__tTurnBreak_h

#include "Switch/AsyncProcedure.h"
#include "unsorted/nStoredProcedureArguments__tTurnAnnouncement.h"

namespace nAsyncClientMapProcedures { class tTurnBreak : public nSwitch::tAsyncProcedure
	{
	public:
		// HYPOTHESIS: the parameter follows the sibling procedures of this namespace.
		tTurnBreak( void* relay );
		virtual ~tTurnBreak();

		void fn_005e16e3( const nDataStore::tBuffer* buffer );	// 0x005e16e3

	protected:
		nStoredProcedureArguments::tTurnAnnouncement field_44;
	};
}

typedef char nAsyncClientMapProcedures_tTurnBreak_size_is_0x84[ sizeof( nAsyncClientMapProcedures::tTurnBreak ) == 0x84 ? 1 : -1 ];

#endif
