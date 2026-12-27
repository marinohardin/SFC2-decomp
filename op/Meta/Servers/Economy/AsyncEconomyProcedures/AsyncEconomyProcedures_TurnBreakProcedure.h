//	AsyncEconomyProcedures_TurnBreakProcedure.h
//
//	Name from the exe's RTTI (.?AVtTurnBreak@nAsyncEconomyProcedures@@): the economy server's
//	turn break procedure. Constructor 0x005a6ebf, vftable 0x007b3ba0; 0x005a7eb9 allocates 0xdc
//	bytes for one. Its members are defined in AsyncEconomyProcedures_TurnBreakProcedure.cpp.
//
#if !defined( AsyncEconomyProcedures_TurnBreakProcedure_h )
#define AsyncEconomyProcedures_TurnBreakProcedure_h

#pragma once

#include "Switch/AsyncProcedure.h"
#include "unsorted/nStoredProcedureArguments__tEconomicStatusRequest.h"
#include "unsorted/nStoredProcedureArguments__tTurnAnnouncement.h"

class tEconomyRelayS;

namespace nAsyncEconomyProcedures { class tTurnBreak : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tTurnBreak();

		// HYPOTHESIS: fn_005a744b and fn_005a75a2 are members; both are called with the procedure
		// in ecx.
		void fn_005a744b();
		void fn_005a75a2();
		// HYPOTHESIS: takes the procedure in ecx and returns through _ftol.
		int fn_005a768d();
		// HYPOTHESIS: the caller passes this procedure in ecx; reads field_50 and clamps 0..5.
		int fn_005a76a7( int param_1 );
		// HYPOTHESIS: the caller passes this procedure; the helper returns a random-offset band.
		int fn_005a7924( int param_1 );
		// HYPOTHESIS: a callback for the turn announcement, shaped like the client procedures'.
		void fn_005a710e( const nDataStore::tBuffer* buffer );
		// HYPOTHESIS: a callback with an unused argument; the body returns with ret 4.
		void fn_005a71c4( const nDataStore::tBuffer* buffer );
		// HYPOTHESIS: a callback taking the ship scrapping response.
		void fn_005a7296( const nDataStore::tBuffer* buffer );
		virtual void vfunction5();

	protected:
		// HYPOTHESIS: the relay the procedure belongs to.
		tEconomyRelayS* field_44;
		tSmartPtr<tObject_005d3679> field_48;
		tSmartPtr<tObject_005d3679> field_4c;
		int32 field_50;
		nStoredProcedureArguments::tEconomicStatusRequest::tEconomicStatusResponse field_54;
		// HYPOTHESIS: 0x005a7358 stores here what it reads from a response; 0x005a768d loads it
		// as an integer.
		int32 field_98;
		nStoredProcedureArguments::tTurnAnnouncement field_9c;
	};
}

typedef char nAsyncEconomyProcedures_tTurnBreak_size_is_0xdc[ sizeof( nAsyncEconomyProcedures::tTurnBreak ) == 0xdc ? 1 : -1 ];

#endif
