//	Unit:      unsorted/tStoresState.cpp (original file unknown)

// MATCH-ONLY: the original calls the out-of-line copies of these inline members (0x0042a309,
// 0x0042a397).
#define DATASTORE_OUT_OF_LINE_GET
#define DATASTORE_OUT_OF_LINE_READ_STRING
#define DATASTORE_OUT_OF_LINE_BUFFER_GET
#define DATASTORE_OUT_OF_LINE_BUFFER_READ
#define DATASTORE_OUT_OF_LINE_PUT

#include "unsorted/tStoresState.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/fn_0045288b_write.h"

namespace nDataStore
{

// The reader of the transporter's hold is defined in unsorted/fn_0045275F.cpp (0x004528e4).
template<> tInput& operator>>( tInput& input, std::vector< tTransporterHoldItem >& value );

// MATCH-ONLY: the SDK's inline body, which Common/DataStore/DataStoreOutput.h does not define. With
// it (and the string write) in view, StreamOut below spends its inlining budget as the original
// does; both are still called out of line (0x0054ef79, 0x0042a116).
tOutput& tOutput::operator<<( int16u value )
{
	Write( (const byte*)&value, sizeof( value ) );

	return *this;
}

}

// HYPOTHESIS: only the name of std::string's default constructor closure differs: the original uses
// 0x00401fe6 (claimed in unsorted/fn_00401D61.cpp), the library matches put the name at 0x0052132e.
// FUNCTION: STARFLEETOP 0x00451e1f
tStoresState::tStoresState()
	: mf0( 0 ), mf1( 0 ), mf2( 0 ), mf3( 0 ), mf4( 0 ), mf5( 0 ), mf6( 0 ), mf7( 0 ),
	  mf8( 0 ), mf9( 0 ), mfa( 0 ), mfb( 0 )
{
	long i;

	for( i = 0; i < 25; i++ )
	{
		m116[i] = -1;
		m148[i] = 0;
	}

	for( i = 0; i < 3; i++ )
	{
		m10c[i] = 0;
		m10f[i] = 0;
		m112[i] = 0;
	}

	for( i = 0; i < 4; i++ )
	{
		m182[i] = 0;
		m17e[i] = 0;
		m17a[i] = 0;
		m186[i] = 0;
	}
}

// FUNCTION: STARFLEETOP 0x004280d5
// FUNCTION: STARFLEETOP 0x00451f47
tStoresState::~tStoresState()
{
	fn_004525bb();
}

// FUNCTION: STARFLEETOP 0x00451fce
void tStoresState::StreamOut( nDataStore::tOutput& output ) const
{
	// HYPOTHESIS: as in tMissileInfo, the bytes are written with the int8u operator and the shorts
	// with operator<<( int16u ).
	output << m0c
		<< (int8u) mf0 << (int8u) mf1 << (int8u) mf2 << (int8u) mf3
		<< (int8u) mf4 << (int8u) mf5 << (int8u) mf6 << (int8u) mf7
		<< (int8u) mf8 << (int8u) mf9 << (int8u) mfa << (int8u) mfb
		<< mfc;

	long i;

	for( i = 0; i < 25; i++ )
	{
		output << (int16u) m116[i] << (int16u) m148[i];
	}

	for( i = 0; i < 3; i++ )
	{
		output << (int8u) m10c[i] << (int8u) m10f[i] << (int8u) m112[i];
	}

	for( i = 0; i < 4; i++ )
	{
		output << (int8u) m182[i] << (int8u) m17e[i] << (int8u) m17a[i] << (int8u) m186[i];
		output << m18c[i] << m1cc[i];
	}
}

namespace nDataStore
{

// MATCH-ONLY: Put is declared inline in Common/DataStore, so the compiler emits its out-of-line
// copy (0x004521e6) only for a use it cannot inline; this pointer is that use.
void (tOutput::*gEmitOutputPut)( byte ) = &tOutput::Put;

// FUNCTION: STARFLEETOP 0x004521e6
void tOutput::Put( byte data )
{
	fBuffer->Put( data );
}

}

// FUNCTION: STARFLEETOP 0x00452202
void tStoresState::StreamIn( nDataStore::tInput& input )
{
	// HYPOTHESIS: read back with the unsigned operators StreamOut writes with.
	input >> m0c
		>> (int8u&) mf0 >> (int8u&) mf1 >> (int8u&) mf2 >> (int8u&) mf3
		>> (int8u&) mf4 >> (int8u&) mf5 >> (int8u&) mf6 >> (int8u&) mf7
		>> (int8u&) mf8 >> (int8u&) mf9 >> (int8u&) mfa >> (int8u&) mfb
		>> mfc;

	long i;

	for( i = 0; i < 25; i++ )
	{
		input >> (int16u&) m116[i] >> (int16u&) m148[i];
	}

	for( i = 0; i < 3; i++ )
	{
		input >> (int8u&) m10c[i] >> (int8u&) m10f[i] >> (int8u&) m112[i];
	}

	for( i = 0; i < 4; i++ )
	{
		input >> (int8u&) m182[i] >> (int8u&) m17e[i] >> (int8u&) m17a[i] >> (int8u&) m186[i];
		input >> m18c[i] >> m1cc[i];
	}
}

// FUNCTION: STARFLEETOP 0x00452381
bool tStoresState::vfunction4()
{
	long total = mf0 + mf1 + mf2 + mf3 + mf4 + mf5 + mf6 + mf7 + mf8 + mf9 + mfa + mfb;

	if( mf1 < mf2 || mf1 < mf0
		|| mf4 < mf5 || mf4 < mf3
		|| mf7 < mf8 || mf7 < mf6
		|| mfa < mfb || mfa < mf9 )
	{
		return false;
	}

	if( mf1 < 0 || mf1 > 1000 || mf2 < 0 || mf2 > 1000 || mf0 < 0 || mf0 > 1000
		|| mf4 < 0 || mf4 > 1000 || mf5 < 0 || mf5 > 1000 || mf3 < 0 || mf3 > 1000
		|| mf7 < 0 || mf7 > 1000 || mf8 < 0 || mf8 > 1000 || mf6 < 0 || mf6 > 1000
		|| mfa < 0 || mfa > 1000 || mfb < 0 || mfb > 1000 || mf9 < 0 || mf9 > 1000 )
	{
		return false;
	}

	for( long i = 0; i < 3; i++ )
	{
		if( m10c[i] < m10f[i] || m10c[i] < m112[i] )
		{
			return false;
		}

		total += m10c[i] + m10f[i] + m112[i];
	}

	return total != 0;
}
