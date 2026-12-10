#include "Common/Database/DatabaseID.h"
#include "Switch/AsyncProcedure.h"
#include "unsorted/tHexPoint.h"

namespace nStoredProcedureArguments
{

	// Name from the exe's RTTI (.?AVtMoveToNearestBaseRequest@nStoredProcedureArguments@@).
	// HYPOTHESIS: the procedure's member at +0x44 is this request; its implicit destructor
	// (a tID at +0xc over tStreamable) is what the procedure's destructor inlines.
	class tMoveToNearestBaseRequest : public nDataStore::tStreamable
	{
	public:
		virtual void StreamOut( nDataStore::tOutput& output ) const;
		virtual void StreamIn( nDataStore::tInput& input );

		nDatabase::tID m_0c;
	};

}

// Name from the exe's RTTI (.?AVtMoveToNearestBase@nAsyncCharacterProcedures@@).
namespace nAsyncCharacterProcedures
{

	class tMoveToNearestBase : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tMoveToNearestBase();

		nStoredProcedureArguments::tMoveToNearestBaseRequest m_44;
		tHexPoint m_60;
	};

	// FUNCTION: STARFLEETOP 0x00597ac6
	// FUNCTION: STARFLEETOP 0x00597ae2
	tMoveToNearestBase::~tMoveToNearestBase()
	{
	}

}
