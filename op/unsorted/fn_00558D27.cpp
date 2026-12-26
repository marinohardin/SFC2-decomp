//	fn_00558D27.cpp
// Evidence:  page (original file unknown)

#include <map>
#include <string>

#include "unsorted/tSupplyDockInfo.h"
#include "unsorted/tShip.h"

// The destructor is the compiler's.
// FUNCTION: STARFLEETOP 0x00558d27 ??1tSupplyDockInfo@@UAE@XZ

// FUNCTION: STARFLEETOP 0x00558d83 ??_GtSupplyDockInfo@@UAEPAXI@Z

// MATCH-ONLY: never called; the implicit copy constructor makes this unit emit the vftable.
tSupplyDockInfo* fn_00558d27_use( const tSupplyDockInfo& info )
{
	return new tSupplyDockInfo( info );
}

#include "unsorted/tGetNearestBaseResponse.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DateAndTime.h"

// FUNCTION: STARFLEETOP 0x00558d9f
void nStoredProcedureArguments::tGetNearestBaseRequest::tGetNearestBaseResponse::fn_00558d9f( nDataStore::tOutput& output ) const
{
	// MATCH-ONLY: the linker shares tDateAndTime::StreamOut with nSwitch::tResponse::StreamOut.
	static_cast<const tDateAndTime*>( static_cast<const nDataStore::tStreamable*>( this ) )->tDateAndTime::StreamOut( output );
	output << m_10;
}

// FUNCTION: STARFLEETOP 0x00558dbe
void nStoredProcedureArguments::tGetNearestBaseRequest::tGetNearestBaseResponse::fn_00558dbe( nDataStore::tInput& input )
{
	tResponse::StreamIn( input );
	input >> m_10;
}

#include "unsorted/c_00546027.h"
#include "Meta/MetaDatabase/StoredProcedures/ShipProcedures/SellShipRequest.h"
#include "unsorted/tServerWatchdog.h"

#include "unsorted/fn_00558ddd_Object.h"












// FUNCTION: STARFLEETOP 0x00558ddd
c_004280f1* fn_00558ddd_Object::fn_00558ddd()
{
	return reinterpret_cast<c_00427db2*>(m_10)->fn_0055e60f();
}

// FUNCTION: STARFLEETOP 0x00558de5
const nDatabase::tID& fn_00558ddd_Object::fn_00558de5() const
{
	return reinterpret_cast<const nStoredProcedureArguments::tSellShipRequest*>(m_10)->fn_0055e613();
}

#include "unsorted/fn_00591764_owner.h"

// HYPOTHESIS: the owner is unknown; the shape is the only evidence.
class fn_00558ded_owner
{
public:
	char m_00[0x10];
	fn_00591764_owner m_10;

	int * fn_00558ded();
};

// FUNCTION: STARFLEETOP 0x00558ded
int * fn_00558ded_owner::fn_00558ded()
{
	return m_10.fn_00591764();
}

// FUNCTION: STARFLEETOP 0x00558df5
char* fn_00558ddd_Object::fn_00558df5()
{
	return reinterpret_cast<tServerWatchdog*>(m_10)->tServerWatchdog::vfunction7();
}
