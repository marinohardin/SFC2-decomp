//	nStoredProcedureArguments__tEconomicStatusRequest.h
//
//	Names from the exe's RTTI: the request (vftable 0x007b0e44, constructors 0x0054b556 and
//	0x0054b584, destructor 0x0054b5de) and its response (vftable 0x007b0e34, constructors
//	0x0054b40e and 0x0054b4a0, destructor 0x0054b46b).
//
#if !defined( nStoredProcedureArguments__tEconomicStatusRequest_h )
#define nStoredProcedureArguments__tEconomicStatusRequest_h

#pragma once

#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/nSwitch__tResponse.h"
#include "unsorted/tEmpireEconomicStatus.h"

namespace nStoredProcedureArguments
{

	// The response's destructor is the implicit one, which tTurnBreak's destructor inlines.
	// The request's stream slots 0x0054ee75 and 0x0054b5e9 are shared with
	// tGetStartLocationRequest and tRequestEmpireStatus; its one member is at +0x18.
	// The request's base is the one its destructor 0x0054b5de ends in (0x00716400).
	class tEconomicStatusRequest : public nSwitch::tRequestWithResponse
	{
	public:
		// 0x0054b556 calls tRequestWithResponse's default constructor (0x00716320). 0x0054b584
		// (ret 0xc) stores its first argument at +0x18 and hands the other two to
		// tRequestWithResponse's second constructor (0x00716370).
		// HYPOTHESIS: the first and third arguments' meanings are not recovered.
		tEconomicStatusRequest();
		tEconomicStatusRequest( long param_1, tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_3 );
		virtual ~tEconomicStatusRequest();
		// Slot 1 (0x0054ee75): tRequestWithResponse's StreamOut, then field_18 through
		// operator<<( int32u ) (0x00535919).
		virtual void StreamOut( nDataStore::tOutput& output ) const;
		virtual void vfunction3( nDataStore::tInput& input );
		// MATCH-ONLY: tStreamable's slot 2 under its own name, so that a request can be built on
		// the stack (0x005ab700). In the original 0x0054b5e9 itself is this override; the base
		// still names it vfunction3.
		virtual void StreamIn( nDataStore::tInput& input ) { vfunction3( input ); }

		class tEconomicStatusResponse : public nSwitch::tResponse
		{
		public:
			tEconomicStatusResponse();
			tEconomicStatusResponse( const tEmpireEconomicStatus& status, int32u param_2, int32u param_3 );
			virtual void StreamOut( nDataStore::tOutput& output ) const;
			virtual void StreamIn( nDataStore::tInput& input );

			// 0x0054b4ea streams the status at +0x10, then the dwords at +0x3c and +0x40.
			tEmpireEconomicStatus field_10;
			// Unsigned: StreamOut writes both through operator<<( int32u ) (0x00535919).
			int32u field_3c;
			int32u field_40;
			// 0x44 in all: both constructors (0x0054b40e, 0x0054b4a0) end at +0x40 after the
			// status. The dword at +0x98 of nAsyncEconomyProcedures::tTurnBreak, right after the
			// response it holds at +0x54, is the procedure's own (0x005a7358 stores another
			// response's value there).
		};

		// HYPOTHESIS: 0x0054b5e9 reads it with operator>>( long& ) (0x00535998).
		long field_18;
	};

}

typedef char nStoredProcedureArguments_tEconomicStatusRequest_size_is_0x1c[ sizeof( nStoredProcedureArguments::tEconomicStatusRequest ) == 0x1c ? 1 : -1 ];
typedef char nStoredProcedureArguments_tEconomicStatusResponse_size_is_0x44[ sizeof( nStoredProcedureArguments::tEconomicStatusRequest::tEconomicStatusResponse ) == 0x44 ? 1 : -1 ];

#endif
