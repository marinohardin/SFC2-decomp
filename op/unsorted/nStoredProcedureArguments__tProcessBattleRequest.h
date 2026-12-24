//	nStoredProcedureArguments__tProcessBattleRequest.h
//
//	Names from the exe's RTTI: the request and its response.
//
#if !defined( nStoredProcedureArguments__tProcessBattleRequest_h )
#define nStoredProcedureArguments__tProcessBattleRequest_h

#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/nSwitch__tResponse.h"
#include "unsorted/tHexPoint.h"

// One line, so tools/manifest.py qualifies the class with its namespace.
namespace nStoredProcedureArguments { class tProcessBattleRequest : public nSwitch::tRequestWithResponse
	{
	public:
		class tProcessBattleRequestResponse;

		tProcessBattleRequest();
		// HYPOTHESIS: 0x0054e6d7 takes the members' values in member order, the hex by value;
		// the parameters' names are not known.
		tProcessBattleRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, tHexPoint param_3, long param_4, long param_5, long param_6, bool param_7 );
		virtual ~tProcessBattleRequest();
		// Vftable 0x007b117c: 0x0054e7f4 and 0x0054e84a.
		virtual void StreamOut( nDataStore::tOutput& output ) const;
		virtual void StreamIn( nDataStore::tInput& input );

	protected:
		// HYPOTHESIS: a map position, from the tHexPoint destroyed at +0x18.
		tHexPoint field_18;
		// HYPOTHESIS: the meaning of these four is not recovered. The stream functions
		// (0x0054e7f4, 0x0054e84a) move three dwords and a byte read as a bool.
		long field_2c;
		long field_30;
		long field_34;
		bool field_38;
	};

}

// HYPOTHESIS: 0x3c, the end of the last member; no allocation confirms it.
typedef char nStoredProcedureArguments_tProcessBattleRequest_size_is_0x3c[ sizeof( nStoredProcedureArguments::tProcessBattleRequest ) == 0x3c ? 1 : -1 ];

// Vftable 0x007b3888. The callbacks 0x0059d9a9 and 0x005aeb78 build one on the stack inline and
// destroy it through the base's destructor. The stream functions are shared with the response of
// tKillPreparedMission (0x0055f7f5, 0x0055f801).
namespace nStoredProcedureArguments { class tProcessBattleRequest::tProcessBattleRequestResponse : public nSwitch::tResponse
	{
	public:
		// HYPOTHESIS: inline, passing 0 to the base.
		tProcessBattleRequestResponse() : nSwitch::tResponse( 0 ) {}
		virtual void StreamOut( nDataStore::tOutput& output ) const;
		virtual void StreamIn( nDataStore::tInput& input );
	};

}

// HYPOTHESIS: 0x10, the base's size: no member of its own is known.
typedef char nStoredProcedureArguments_tProcessBattleRequest_tProcessBattleRequestResponse_size_is_0x10[ sizeof( nStoredProcedureArguments::tProcessBattleRequest::tProcessBattleRequestResponse ) == 0x10 ? 1 : -1 ];

#endif
