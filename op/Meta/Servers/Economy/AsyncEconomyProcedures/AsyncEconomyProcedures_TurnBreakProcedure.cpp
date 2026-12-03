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

namespace nAsyncEconomyProcedures
{

	class tTurnBreak : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tTurnBreak();

	protected:
		// HYPOTHESIS: the relay the procedure belongs to.
		int8u field_44[0x4];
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
