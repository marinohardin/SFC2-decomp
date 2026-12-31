#include "unsorted/nStoredProcedureArguments__tRequestPlaceBase.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431; nothing names it.
// FUNCTION: STARFLEETOP 0x0055e4a6
void fn_0055e4a6() { atexit( fn_004bd431 ); }

namespace nStoredProcedureArguments
{

	// FUNCTION: STARFLEETOP 0x0055e4b2
	tRequestPlaceBase::tRequestPlaceBase()
	{
	}

	// FUNCTION: STARFLEETOP 0x0055e513
	tRequestPlaceBase::tRequestPlaceBase( const nDatabase::tID& first, const nDatabase::tID& second, long third )
		: field_0c( first ), field_1c( second ), field_2c( third )
	{
	}

	// FUNCTION: STARFLEETOP 0x0055e4f7
	// FUNCTION: STARFLEETOP 0x0055e574
	tRequestPlaceBase::~tRequestPlaceBase()
	{
	}

	// FUNCTION: STARFLEETOP 0x0055e5be
	void tRequestPlaceBase::StreamOut( nDataStore::tOutput& output ) const
	{
		output << field_0c << field_1c << (int32u)field_2c;
	}

	// FUNCTION: STARFLEETOP 0x0055e5e6
	void tRequestPlaceBase::StreamIn( nDataStore::tInput& input )
	{
		input >> field_0c >> field_1c >> field_2c;
	}

}
