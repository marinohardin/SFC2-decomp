// Unit:      unsorted/fn_005E08AA.cpp

#include "Common/Database/DatabaseID.h"
#include "unsorted/tHexPoint.h"
#include "unsorted/nAsyncClientMapProcedures__tReceiveMapData.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Log/LogStream.h"
#include "unsorted/fn_0090db88_owner.h"
#include "unsorted/tMetaClientMapPanel.h"

// Reads the map server's hexes, all of them or a single one, and shows each on the map panel.
// The relay is the map panel (0x005e54fb passes itself to the constructor).
// HYPOTHESIS: 0x0046995a is the response's getter of a flag, folded with a member of the object at
// 0x0090db88.
// MATCH-ONLY: the cast calls it under that member's name.
// FUNCTION: STARFLEETOP 0x005e08aa
void nAsyncClientMapProcedures::tReceiveMapData::fn_005e08aa( const nDataStore::tBuffer* pBuffer )
{
	nLog::info << "MetaClient: kReceiveMapData" << nLog::report;

	nDataStore::tInput input( pBuffer );
	nStoredProcedureArguments::tMetaMapDataRequest::tResponse response( ( (tMetaClientMapPanel*)field_44 )->fn_005e5dde(),
		( (tMetaClientMapPanel*)field_44 )->fn_005e5e01(), false );
	input >> response;

	fn_00719050();

	if( ( (fn_0090db88_owner&)response ).fn_0046995a() )
	{
		for( int32 x = 0; x < ( (tMetaClientMapPanel*)field_44 )->fn_005e5dde(); x++ )
			for( int32 y = 0; y < ( (tMetaClientMapPanel*)field_44 )->fn_005e5e01(); y++ )
				fn_005e09cd( response.fn_0054c471( x, y ), x, y );
	}
	else
	{
		int32 x;
		int32 y;
		nStoredProcedureArguments::tMetaMapDataRequest::tResponse::tClientHex* hex = response.fn_0054c48b( &x, &y );
		fn_005e09cd( *hex, x, y );
	}

	( (tMetaClientMapPanel*)field_44 )->fn_005e5edc();
}

// HYPOTHESIS: the owner is unknown; the destructor shows an ID at +4 and a point at +0x18.
class fn_005e0d95_class
{
public:
	~fn_005e0d95_class();

	int m_00;
	nDatabase::tID m_04;
	int m_14;
	tHexPoint m_18;
};

// FUNCTION: STARFLEETOP 0x005e0d95
fn_005e0d95_class::~fn_005e0d95_class()
{
}
