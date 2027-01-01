//	tStoresState__tMissileInfo.cpp: tStoresState::tMissileInfo (RTTI).
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#define DATASTORE_OUT_OF_LINE_GET	// MATCH-ONLY: the original calls the out-of-line copy of tInput::Get (0x0042a309)

#include "unsorted/tStoresState.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/DataStoreInput.h"

// FUNCTION: STARFLEETOP 0x004514fd
tStoresState::tMissileInfo::tMissileInfo()
	: m0c( false ), m0d( false ), m0e( 0 ), m0f( 0 ), m10( 0 ), m12( 0 ), m14( 0 ), m16( 0 ), m18( 0 )
{
	for( long i = 0; i < 25; i++ )
	{
		m1a[i] = 0;
		m4c[i] = 0;
		m7e[i] = 0;
		mb0[i] = 0;
	}
}

// FUNCTION: STARFLEETOP 0x0045154e
tStoresState::tMissileInfo& tStoresState::tMissileInfo::fn_0045154e( tMissileInfo *info )
{
	for( long i = 0; i < 25; i++ )
	{
		m1a[i] = info->m1a[i];
		m4c[i] = info->m4c[i];
		m7e[i] = info->m7e[i];
		mb0[i] = info->mb0[i];
	}
	m0c = info->m0c;
	m0d = info->m0d;
	m0e = info->m0e;
	m0f = info->m0f;
	m10 = info->m10;
	m12 = info->m12;
	m14 = info->m14;
	m16 = info->m16;
	m18 = info->m18;
	return *this;
}

// FUNCTION: STARFLEETOP 0x004515db
void tStoresState::tMissileInfo::StreamOut( nDataStore::tOutput& output ) const
{
	// HYPOTHESIS: the members are signed (the supply dock's switches and arithmetic read them so),
	// but the bytes are written with the int8u operator and the shorts with operator<<( int16u ).
	output << m0c << m0d << (int8u) m0e << (int8u) m0f;
	output << (int16u) m10 << (int16u) m12 << (int16u) m14 << (int16u) m16 << (int16u) m18;

	for( long i = 0; i < 25; i++ )
	{
		output << (int16u) m1a[i] << (int16u) m4c[i] << (int16u) m7e[i] << (int16u) mb0[i];
	}
}

// FUNCTION: STARFLEETOP 0x004516b7
void tStoresState::tMissileInfo::StreamIn( nDataStore::tInput& input )
{
	// HYPOTHESIS: read back with the unsigned operators StreamOut writes with.
	input >> m0c >> m0d >> (int8u&) m0e >> (int8u&) m0f;
	input >> (int16u&) m10 >> (int16u&) m12 >> (int16u&) m14 >> (int16u&) m16 >> (int16u&) m18;

	for( long i = 0; i < 25; i++ )
	{
		input >> (int16u&) m1a[i] >> (int16u&) m4c[i] >> (int16u&) m7e[i] >> (int16u&) mb0[i];
	}
}
