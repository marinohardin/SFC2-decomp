// Unit:      unsorted/fn_005E08AA.cpp

#define TPOINT_CTOR_CLAIMED	// MATCH-ONLY: 0x005e0d3a is claimed on the constructor (unsorted/tVisObject.h)
#include <math.h>
#include "Common/Database/DatabaseID.h"
#include "unsorted/tHexPoint.h"
#define MAP_DATA_CHANNEL_VECTOR	// MATCH-ONLY: 0x005e08aa expands the response's destructor (MetaMapDataRequest.h)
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
				fn_005e09cd( response.dc_GetHex( x, y ), x, y );
	}
	else
	{
		int32 x;
		int32 y;
		nStoredProcedureArguments::tMetaMapDataRequest::tResponse::tClientHex* hex = response.dc_GetSingleHex( &x, &y );
		fn_005e09cd( *hex, x, y );
	}

	( (tMetaClientMapPanel*)field_44 )->fn_005e5edc();
}

// The windows.h macros; this unit does not include that header.
#define max( a, b ) ( ( (a) > (b) ) ? (a) : (b) )
#define min( a, b ) ( ( (a) < (b) ) ? (a) : (b) )
#define RGB( r, g, b ) ( (unsigned long)( ( (unsigned char)(r) | ( (unsigned short)( (unsigned char)(g) ) << 8 ) ) | ( ( (unsigned long)(unsigned char)(b) ) << 16 ) ) )

// Shows one hex on the map panel: its values, two icons it has or has not, and three icons
// coloured by its values.
// MATCH-ONLY: the casts pass the hex's first byte and the icons under the parameter types the
// callees are claimed with; the icon's constructor only stores the byte as a number (+0x48).
// FUNCTION: STARFLEETOP 0x005e09cd
void nAsyncClientMapProcedures::tReceiveMapData::fn_005e09cd( nStoredProcedureArguments::tMetaMapDataRequest::tResponse::tClientHex& hex, int32 x, int32 y )
{
	( (tMetaClientMapPanel*)field_44 )->fn_005e6131( hex.m_0c, hex.m_0d, x, y, hex.m_10, hex.m_18, hex.m_1c, hex.m_20, hex.m_24 );

	tMetaMapNormalIcon icon1( 2, nDatabase::tID( -1 ), 1, tHexPoint( x, y ), tPoint( -1, -1 ), *(const tPoint*)(int)hex.m_0c );
	if( hex.m_14 )
		( (tMetaClientMapPanel*)field_44 )->fn_005e62c4( (const fn_005ea9ce_elem&)icon1 );
	else
		( (tMetaClientMapPanel*)field_44 )->fn_005e63bd( (const fn_005ea9ce_elem&)icon1 );

	tMetaMapNormalIcon icon2( 4, nDatabase::tID( -1 ), 2, tHexPoint( x, y ), tPoint( -1, -1 ), *(const tPoint*)(int)hex.m_0c );
	if( hex.m_15 )
		( (tMetaClientMapPanel*)field_44 )->fn_005e62c4( (const fn_005ea9ce_elem&)icon2 );
	else
		( (tMetaClientMapPanel*)field_44 )->fn_005e63bd( (const fn_005ea9ce_elem&)icon2 );

	float value1 = fn_005e0dcb( hex.m_18, 1.0f );
	float value2 = fn_005e0dcb( hex.m_20, 1.0f );
	float value3 = fn_005e0dcb( 2.0f - hex.m_24, 2.0f );
	int color1 = (int)( value1 * 255.0f );
	int color2 = (int)( value2 * 255.0f );
	int color3 = (int)( value3 * 255.0f );

	tMetaMapNormalIcon icon3( 0x80, nDatabase::tID( -1 ), 0xf, tHexPoint( x, y ), tPoint( -1, -1 ), *(const tPoint*)(int)hex.m_0c );
	icon3.field_50 = max( 1, RGB( 0, color1, 0 ) );
	( (tMetaClientMapPanel*)field_44 )->fn_005e6469( (long)&icon3 );

	tMetaMapNormalIcon icon4( 0x100, nDatabase::tID( -1 ), 0x10, tHexPoint( x, y ), tPoint( -1, -1 ), *(const tPoint*)(int)hex.m_0c );
	icon4.field_50 = max( 1, RGB( color2, 0, 0 ) );
	( (tMetaClientMapPanel*)field_44 )->fn_005e6469( (long)&icon4 );

	tMetaMapNormalIcon icon5( 0x200, nDatabase::tID( -1 ), 0x11, tHexPoint( x, y ), tPoint( -1, -1 ), *(const tPoint*)(int)hex.m_0c );
	icon5.field_50 = max( 1, RGB( color3, color3, 0 ) );
	( (tMetaClientMapPanel*)field_44 )->fn_005e6469( (long)&icon5 );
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

// The value as a percentage of the largest one, on a logarithmic scale from 0 to 1.
// HYPOTHESIS: 0x0073a184 is the library's log10: half of it is 1 at 100 percent, the upper bound.
// FUNCTION: STARFLEETOP 0x005e0dcb
float nAsyncClientMapProcedures::tReceiveMapData::fn_005e0dcb( float value, float largest )
{
	float percent = 100.0f / largest * value;
	float result = 0.0f;
	if( percent != 0.0f )
		result = min( 1.0f, max( 0.0f, log10f( percent ) * 0.5f ) );
	return result;
}
