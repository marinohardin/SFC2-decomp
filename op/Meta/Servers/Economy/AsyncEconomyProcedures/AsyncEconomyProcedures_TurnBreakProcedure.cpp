//	AsyncEconomyProcedures_TurnBreakProcedure.cpp
//
#include <stdlib.h>
#include "Switch/AsyncProcedure.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Switch/Switch.h"
#include "unsorted/c_00546027.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/nSwitch__tResponse.h"
#include "unsorted/tCurrentTime.h"
#include "Common/Settings.h"
#include "Common/Database/DatabaseID.h"
#include "Meta/MetaDatabase/StoredProcedures/ShipProcedures/SellShipRequest.h"
// Name from the exe's RTTI; destructor 0x005b67cf.
// HYPOTHESIS: derived from tStreamable; the size follows the offsets in tTurnBreak.
class tEmpireEconomicStatus : public nDataStore::tStreamable
{
public:
	virtual ~tEmpireEconomicStatus();
	virtual void StreamOut( nDataStore::tOutput& output ) const;
	virtual void StreamIn( nDataStore::tInput& input );
	// HYPOTHESIS: 0x005a768d calls this on the status and consumes an x87 result.
	float fn_005b681f();
	int8u field_0c[0x2c];
};
namespace nStoredProcedureArguments
{

	// Names from the exe's RTTI. Both destructors are the implicit ones, which tTurnBreak's
	// destructor inlines.
	class tEconomicStatusRequest
	{
	public:
		class tEconomicStatusResponse : public nSwitch::tResponse
		{
		public:
			virtual void StreamOut( nDataStore::tOutput& output ) const;
			virtual void StreamIn( nDataStore::tInput& input );

			tEmpireEconomicStatus field_10;
		};
	};

	// HYPOTHESIS: the member at +0x0c is a tCurrentTime: 0x005a710e takes its address
	// (0x0055e60f) and calls 0x0055f269 on it.
	class tTurnAnnouncement : public nDataStore::tStreamable
	{
	public:
		virtual void StreamOut( nDataStore::tOutput& output ) const;
		virtual void StreamIn( nDataStore::tInput& input );

		tCurrentTime field_0c;
	};

	// Name from the exe's RTTI. The destructor is the implicit one.
	class tCloseBidsRequest : public nSwitch::tRequestWithResponse
	{
	public:
		tCloseBidsRequest( tSmartPtr<tObject_005d3679> replyAddress );

		virtual void StreamOut( nDataStore::tOutput& output ) const;
		virtual void StreamIn( nDataStore::tInput& input );
	};

	// Name from the exe's RTTI. The destructor is the implicit one.
	class tScrapShipsRequest : public nSwitch::tRequestWithResponse
	{
	public:
		// Name from the exe's RTTI. Its constructor is 0x0055769f; the destructor is the implicit
		// one, which 0x005a7296 inlines (the vector's destructor 0x0053d691, then tResponse's).
		class tScrapShipsResponse : public nSwitch::tResponse
		{
		public:
			// HYPOTHESIS: passed on to tResponse's constructor, whose argument is not used.
			tScrapShipsResponse( int32 param_1 );

			virtual void StreamOut( nDataStore::tOutput& output ) const;
			virtual void StreamIn( nDataStore::tInput& input );

			std::vector<nDatabase::tID> field_10;
		};

		tScrapShipsRequest( tSmartPtr<tObject_005d3679> replyAddress );

		virtual void StreamOut( nDataStore::tOutput& output ) const;
		virtual void StreamIn( nDataStore::tInput& input );

		// HYPOTHESIS: 0x005a71c4 stores the relay's value through the result.
		int32& fn_0055e877();

		// HYPOTHESIS: the size is the stack frame's of 0x005a71c4; member names are not recovered.
		int32 field_18;
		int32 field_1c;
	};

	// Name from the exe's RTTI. Constructor 0x0055526b, destructor 0x005552f7.
	// HYPOTHESIS: the parameter types and the member follow how 0x005a7296 builds one.
	class tGetNumLoggedOnCharactersRequest : public nSwitch::tRequestWithResponse
	{
	public:
		tGetNumLoggedOnCharactersRequest( tSmartPtr<tObject_005d3679> replyAddress, int32 param_2 );
		virtual ~tGetNumLoggedOnCharactersRequest();

		virtual void StreamOut( nDataStore::tOutput& output ) const;
		virtual void StreamIn( nDataStore::tInput& input );

		int32 field_18;
	};

};

// HYPOTHESIS: fn_005d481f returns the server settings; name not known.
tSettings* fn_005d481f();

// Name from the exe's RTTI. Only the members tTurnBreak calls are declared.
// HYPOTHESIS: fn_005a7fee and fn_005a8000, which follow the relay's own functions, are members
// of it; their types follow how tTurnBreak uses them.
class tEconomyRelayS
{
public:
	int32 fn_005a7fee( int32 param_1 );
	int32 fn_005a8000();
	// HYPOTHESIS: 0x005a71c4 passes the result on in a tScrapShipsRequest.
	int32 fn_005a8004();
	// HYPOTHESIS: 0x005a710e calls 0x005a2b23 on the relay with the announced turn.
	void fn_005a2b23( int32 param_1 );
};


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

	protected:
		// HYPOTHESIS: the relay the procedure belongs to.
		tEconomyRelayS* field_44;
		tSmartPtr<tObject_005d3679> field_48;
		tSmartPtr<tObject_005d3679> field_4c;
		int32 field_50;
		nStoredProcedureArguments::tEconomicStatusRequest::tEconomicStatusResponse field_54;
		nStoredProcedureArguments::tTurnAnnouncement field_9c;
	};

};

using namespace nAsyncEconomyProcedures;

// FUNCTION: STARFLEETOP 0x005a7059
// FUNCTION: STARFLEETOP 0x005a7075
nAsyncEconomyProcedures::tTurnBreak::~tTurnBreak()
{
}

// FUNCTION: STARFLEETOP 0x005a710e
void nAsyncEconomyProcedures::tTurnBreak::fn_005a710e( const nDataStore::tBuffer* buffer )
{
	nDataStore::tInput input( buffer );
	input >> field_9c;

	fn_00719050();

	// HYPOTHESIS: 0x0055e60f and 0x0055f269 are folded accessors, known in the symbol table
	// under other classes; they return the announcement's clock and its turn.
	field_44->fn_005a2b23( reinterpret_cast<tCurrentTime*>( reinterpret_cast<c_00427db2*>( &field_9c )->fn_0055e60f() )->fn_0055f269() );

	// HYPOTHESIS: written with AsyncProcedure.h's declarations, as the client procedures do. The
	// symbol table has 0x00719490 as tThreadPool::GetThreadCount, a getter without arguments, so
	// fn_00719580's result is likely a second argument of the request's constructor instead.
	nStoredProcedureArguments::tCloseBidsRequest request( fn_00719490( fn_00719580( 2 ) ) );
	field_1c->fn_00714020( field_4c.Get(), 0x39, &request );
}

// FUNCTION: STARFLEETOP 0x005a71c4
void nAsyncEconomyProcedures::tTurnBreak::fn_005a71c4( const nDataStore::tBuffer* buffer )
{
	fn_00719050();

	// HYPOTHESIS: written with AsyncProcedure.h's declarations, as 0x005a710e is.
	nStoredProcedureArguments::tScrapShipsRequest request( fn_00719490( fn_00719580( 3 ) ) );
	request.fn_0055e877() = field_44->fn_005a8004();

	{
		std::string key( "Economy/Auction/Ship/MaximumAge" );
		// HYPOTHESIS: 0x0055e613 is a folded accessor, known in the symbol table under
		// tSellShipRequest.
		fn_005d481f()->GetValue( key, (long*)&reinterpret_cast<nStoredProcedureArguments::tSellShipRequest&>( request ).fn_0055e613() );
	}

	field_1c->fn_00714020( field_4c.Get(), 0x3a, &request );
}

// FUNCTION: STARFLEETOP 0x005a7296
void nAsyncEconomyProcedures::tTurnBreak::fn_005a7296( const nDataStore::tBuffer* buffer )
{
	nDataStore::tInput input( buffer );
	nStoredProcedureArguments::tScrapShipsRequest::tScrapShipsResponse response( 0 );
	input >> response;

	fn_00719050();

	// HYPOTHESIS: written with AsyncProcedure.h's declarations, as 0x005a710e is. If 0x00719490
	// takes no argument, as its symbol (tThreadPool::GetThreadCount) says, fn_00719580's result
	// is the request's second argument and the 1 its third.
	nStoredProcedureArguments::tGetNumLoggedOnCharactersRequest request( fn_00719490( fn_00719580( 4 ) ), 1 );
	field_1c->fn_00714020( field_4c.Get(), 0x1a, &request );
}

// FUNCTION: STARFLEETOP 0x005a75a2
void nAsyncEconomyProcedures::tTurnBreak::fn_005a75a2()
{
	field_50 = field_44->fn_005a7fee( field_50 );
	if ( field_50 != field_44->fn_005a8000() )
	{
		fn_005a744b();
	}
	else
	{
		vfunction3();
	}
}

// FUNCTION: STARFLEETOP 0x005a768d
int nAsyncEconomyProcedures::tTurnBreak::fn_005a768d()
{
	// HYPOTHESIS: the folded 0x0058c2e1 call returns the status at response +0x10.
	// Direct access represents that offset without reproducing the original call.
	return static_cast<int>( field_54.field_10.fn_005b681f() * 5.0f );
}

// FUNCTION: STARFLEETOP 0x005a76a7
int nAsyncEconomyProcedures::tTurnBreak::fn_005a76a7( int param_1 )
{
	if ( param_1 == 5 )
		return 5;
	// MATCH-ONLY: separate case bodies retain the original dense switch table in VC6.
	switch ( field_50 )
	{
	case 1:
		++param_1;
		break;
	case 2:
		--param_1;
		break;
	case 5:
		--param_1;
		break;
	case 6:
		--param_1;
		break;
	case 7:
		++param_1;
		break;
	case 8:
		--param_1;
		break;
	case 9:
		--param_1;
		break;
	case 10:
		--param_1;
		break;
	case 11:
		--param_1;
		break;
	case 12:
		--param_1;
		break;
	case 13:
		--param_1;
		break;
	case 14:
		--param_1;
		break;
	case 15:
		--param_1;
		break;
	}
	if ( param_1 > 5 )
		param_1 = 5;
	else if ( param_1 < 0 )
		param_1 = 0;
	return param_1;
}

// FUNCTION: STARFLEETOP 0x005a7924
int nAsyncEconomyProcedures::tTurnBreak::fn_005a7924( int param_1 )
{
	int result = 7;
	int value = rand() % 33;
	value += param_1;
	if ( value > 32 )
		value = 32;
	// MATCH-ONLY: descending cases retain the original switch block order in VC6.
	switch ( value )
	{
	case 32:
		result = 12;
		break;
	case 31:
	case 30:
		result = 11;
		break;
	case 29:
	case 28:
		result = 10;
		break;
	case 27:
	case 26:
		result = 9;
		break;
	case 25:
	case 24:
		result = 8;
		break;
	case 18:
	case 17:
	case 16:
	case 15:
	case 14:
		result = 6;
		break;
	case 13:
	case 12:
	case 11:
		result = 5;
		break;
	case 10:
	case 9:
	case 8:
		result = 4;
		break;
	case 7:
	case 6:
	case 5:
	case 4:
	case 3:
		result = 3;
		break;
	case 2:
	case 1:
	case 0:
		result = 2;
		break;
	}
	return result;
}
