// Unit:      unsorted/nAsyncClientMapProcedures__tUpdateFleetIcons_005E19F2.cpp
// Functions: 0x005e19f2 to 0x005e1b24, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreInput.h"
#include "Source/MetaClient/MetaClientMap/AsyncClientMapProcedures/nAsyncClientMapProcedures__tUpdateFleetIcons.h"
#include "unsorted/nStoredProcedureArguments__tGetFleetDataRequest__tGetFleetDataResponse.h"
#include "unsorted/tMetaClientMapPanel.h"

typedef nStoredProcedureArguments::tGetFleetDataRequest::tGetFleetDataResponse fn_005e19f2_Response;

// MATCH-ONLY: declared only, so that the destructor is called out of line (0x005547f6).
template<> std::vector< fn_005e19f2_Response::tFleetIconInfo >::~vector();

// Reads the fleets the server sent and puts an icon for each on the map panel.
// MATCH-ONLY: the cast reaches the response's icons (+0x10) through the folded getter 0x0058c2e1.
// FUNCTION: STARFLEETOP 0x005e19f2
void nAsyncClientMapProcedures::tUpdateFleetIcons::fn_005e19f2( const nDataStore::tBuffer* buffer )
{
	nDataStore::tInput input( buffer );
	fn_005e19f2_Response response;
	input >> response;

	fn_00719050();

	( (tMetaClientMapPanel*)field_44 )->fn_005e6a41();

	const std::vector< fn_005e19f2_Response::tFleetIconInfo >& icons = (const std::vector< fn_005e19f2_Response::tFleetIconInfo >&)( (tMetaClientMapQueue&)response ).fn_0058c2e1();
	for( std::vector< fn_005e19f2_Response::tFleetIconInfo >::const_iterator it = icons.begin(); it != icons.end(); ++it )
	{
		tMetaMapNormalIcon icon( it->field_44 ? 0x21 : 0x41, it->field_0c, fn_005e1b24( it->field_40 ), it->field_2c, tPoint( -1, -1 ), *(const tPoint*)it->field_4c );
		icon.field_54 = it->field_1c;
		( (tMetaClientMapPanel*)field_44 )->fn_005e66b7( (const fn_005ea9ce_elem&)icon );
	}
}

// HYPOTHESIS: what the two numberings are is not known.
// FUNCTION: STARFLEETOP 0x005e1b24
int nAsyncClientMapProcedures::tUpdateFleetIcons::fn_005e1b24( int param_1 )
{
	switch( param_1 )
	{
	case 0:
	case 2:
		return 6;
	case 3:
	case 5:
		return 7;
	case 4:
	case 6:
	case 8:
		return 8;
	case 7:
	case 9:
		return 9;
	case 10:
		return 10;
	case 11:
	case 12:
		return 11;
	case 14:
		return 12;
	case 15:
		return 13;
	case 16:
	case 17:
		return 14;
	default:
		return 14;
	}
}
