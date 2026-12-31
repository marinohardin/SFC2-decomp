// Unit:      unsorted/nStoredProcedureArguments__tAllMetaMapHexesStore.cpp
// Functions: 0x0054b29a to 0x0054b396, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>

#include "Common/SmartPtr.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/nSwitch__tAddress.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/tMetaMapHex.h"
#include "unsorted/fn_0054b3b5_Vec.h"

// MATCH-ONLY: the original destroys the member through 0x0054b3b5, claimed on a stand-in type.
template<> inline std::vector<tMetaMapHex>::~vector()
{
	((fn_0054b3b5_Vec*)this)->fn_0054b3b5();
}

namespace nDataStore
{
	tInput& operator>>( tInput& input, std::vector<tMetaMapHex>& hexes );
	tOutput& operator<<( tOutput& output, const std::vector<tMetaMapHex>& hexes );
};

#include "unsorted/nStoredProcedureArguments__tAllMetaMapHexesStore.h"




















using namespace nStoredProcedureArguments;

#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431;
// no code names the object or its class.
// FUNCTION: STARFLEETOP 0x0054b28e
void fn_0054b28e()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x0054b29a
tAllMetaMapHexesStore::tAllMetaMapHexesStore()
{
}

// FUNCTION: STARFLEETOP 0x0054b2c0 ??_GtAllMetaMapHexesStore@nStoredProcedureArguments@@UAEPAXI@Z

// The implicit destructor; the constructor below makes this unit emit it with the vtable.
// FUNCTION: STARFLEETOP 0x0054b2dc ??1tAllMetaMapHexesStore@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x0054b311
tAllMetaMapHexesStore::tAllMetaMapHexesStore( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2 )
	: tRequestWithResponse( replyAddress, param_2 )
{
}

// FUNCTION: STARFLEETOP 0x0054b377
void tAllMetaMapHexesStore::StreamIn( nDataStore::tInput& input )
{
	tRequestWithResponse::vfunction3( input );
	input >> m_18;
}

// FUNCTION: STARFLEETOP 0x0054b396
void tAllMetaMapHexesStore::StreamOut( nDataStore::tOutput& output ) const
{
	tRequestWithResponse::StreamOut( output );
	output << m_18;
}
