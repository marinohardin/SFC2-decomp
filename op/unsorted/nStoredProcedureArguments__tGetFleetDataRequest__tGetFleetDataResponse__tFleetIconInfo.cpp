//	nStoredProcedureArguments__tGetFleetDataRequest__tGetFleetDataResponse__tFleetIconInfo.cpp
//
//	Name from the exe's RTTI
//	(.?AVtFleetIconInfo@tGetFleetDataResponse@tGetFleetDataRequest@nStoredProcedureArguments@@).

// MATCH-ONLY: the original calls the out-of-line tInput::Get (0x0042a309).
#define DATASTORE_OUT_OF_LINE_GET

#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/nStoredProcedureArguments__tGetFleetDataRequest__tGetFleetDataResponse.h"

#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431; nothing names it.
// FUNCTION: STARFLEETOP 0x005544af
void fn_005544af() { atexit( fn_004bd431 ); }

namespace nStoredProcedureArguments
{

	// FUNCTION: STARFLEETOP 0x005544bb
	tGetFleetDataRequest::tGetFleetDataResponse::tFleetIconInfo::tFleetIconInfo()
		: field_40( -1 ),
		  field_44( false ),
		  field_4c( 0 )
	{
	}

	// FUNCTION: STARFLEETOP 0x00554518
	// FUNCTION: STARFLEETOP 0x00554534
	tGetFleetDataRequest::tGetFleetDataResponse::tFleetIconInfo::~tFleetIconInfo()
	{
	}

	// FUNCTION: STARFLEETOP 0x0055458a
	void tGetFleetDataRequest::tGetFleetDataResponse::tFleetIconInfo::StreamOut( nDataStore::tOutput& output ) const
	{
		output << field_0c << field_1c << field_2c << (int32u)field_40 << field_44 << (int32u)field_4c;
	}

	// FUNCTION: STARFLEETOP 0x005545e8
	void tGetFleetDataRequest::tGetFleetDataResponse::tFleetIconInfo::StreamIn( nDataStore::tInput& input )
	{
		input >> field_0c >> field_1c >> field_2c >> field_40 >> field_44 >> field_4c;
	}

	// HYPOTHESIS: the class's implicit assignment operator, out of line; written memberwise as
	// the compiler generates it. The layout (two tIDs, the hex point, +0x40 to +0x4c) picks the class.
	// FUNCTION: STARFLEETOP 0x00554ce4
	tGetFleetDataRequest::tGetFleetDataResponse::tFleetIconInfo& tGetFleetDataRequest::tGetFleetDataResponse::tFleetIconInfo::operator=( const tFleetIconInfo& other )
	{
		(nDataStore::tStreamable&)*this = other;
		field_0c = other.field_0c;
		field_1c = other.field_1c;
		field_2c = other.field_2c;
		field_40 = other.field_40;
		field_44 = other.field_44;
		field_48 = other.field_48;
		field_4c = other.field_4c;
		return *this;
	}

	// FUNCTION: STARFLEETOP 0x00554d47
	tGetFleetDataRequest::tGetFleetDataResponse::tFleetIconInfo::tFleetIconInfo( const tFleetIconInfo& other )
		: nDataStore::tStreamable( other ),
		  field_0c( other.field_0c ),
		  field_1c( other.field_1c ),
		  field_2c( other.field_2c ),
		  field_40( other.field_40 ),
		  field_44( other.field_44 ),
		  field_48( other.field_48 ),
		  field_4c( other.field_4c )
	{
	}

};
