//	AsyncEconomyProcedures_TurnBreakProcedure.cpp
//
#include "Switch/AsyncProcedure.h"
#include "Common/DateAndTime.h"
#include "unsorted/nSwitch__tResponse.h"

// Name from the exe's RTTI; destructor 0x005b67cf.
// HYPOTHESIS: derived from tStreamable; the size follows the offsets in tTurnBreak.
class tEmpireEconomicStatus : public nDataStore::tStreamable
{
public:
	virtual ~tEmpireEconomicStatus();
	virtual void StreamOut( nDataStore::tOutput& output ) const;
	virtual void StreamIn( nDataStore::tInput& input );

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

	// HYPOTHESIS: the member at +0x0c is a tDateAndTime; the destructor only shows a class
	// whose destructor is tStreamable's.
	class tTurnAnnouncement : public nDataStore::tStreamable
	{
	public:
		virtual void StreamOut( nDataStore::tOutput& output ) const;
		virtual void StreamIn( nDataStore::tInput& input );

		tDateAndTime field_0c;
	};

};

// Name from the exe's RTTI. Only the members tTurnBreak calls are declared.
// HYPOTHESIS: fn_005a7fee and fn_005a8000, which follow the relay's own functions, are members
// of it; their types follow how tTurnBreak uses them.
class tEconomyRelayS
{
public:
	int32 fn_005a7fee( int32 param_1 );
	int32 fn_005a8000();
};

namespace nAsyncEconomyProcedures
{

	class tTurnBreak : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tTurnBreak();

		// HYPOTHESIS: fn_005a744b and fn_005a75a2 are members; both are called with the procedure
		// in ecx.
		void fn_005a744b();
		void fn_005a75a2();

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
tTurnBreak::~tTurnBreak()
{
}

// FUNCTION: STARFLEETOP 0x005a75a2
void tTurnBreak::fn_005a75a2()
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
