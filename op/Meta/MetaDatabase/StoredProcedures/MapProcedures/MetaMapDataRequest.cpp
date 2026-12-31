//	MetaMapDataRequest.cpp
#define DATASTORE_OUT_OF_LINE_BUFFER_READ	// MATCH-ONLY: no unit defines tBuffer::Read (0x00428313) yet; a consumer keeps the original code until one does
//	The map data request: the hexes of the meta map as the client receives them.
//
#include "Meta/MetaDatabase/StoredProcedures/MapProcedures/MetaMapDataRequest.h"
#include "Common/Exceptions/Validate.h"
#include "unsorted/tMetaMapHex.h"
#include "Common/DataStore/DataStoreOutput.h"
#define DATASTORE_OUT_OF_LINE_GET	// MATCH-ONLY: the original calls the out-of-line copy of tInput::Get (0x0042a309)
#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/fn_0053aa7a_find.h"
#include <stdlib.h>
void fn_004bd431();
// The blank lines below keep the original's line numbers, which the assertions carry. The vector writer is in unsorted/fn_0054C000.cpp.
namespace nDataStore
{
template<> tOutput& operator<<( tOutput& output, const std::vector< nStoredProcedureArguments::tMetaMapDataRequest::tResponse::tClientHex >& value );
}
#include "unsorted/fn_0054c6bb_vector.h"
// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431; nothing names it.
// FUNCTION: STARFLEETOP 0x0054bd67
void fn_0054bd67() { atexit( fn_004bd431 ); }
namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x0054bd73
tMetaMapDataRequest::tResponse::tClientHex::tClientHex( tMetaMapHex& hex, int32 maxEconomyValue, int32 maxVictoryValue ) :
	tStreamable( 1 ),
	// MATCH-ONLY: the original copies the map's values as integers; the value type is probably
	// not the float tMetaMapHex.h guesses.
	m_0c( *(int32*)&hex.fn_0053a2fc().find( 0 )->second ),
	m_0d( *(int32*)&hex.fn_0053a2fc().find( 1 )->second ),
	m_10( hex.fn_0053a31c() ),
	m_14( hex.fn_0053a33c() != 0 ),
	m_15( hex.fn_0053a35c() != 0 )
{
	validate( maxEconomyValue == kMaxPointValue && maxVictoryValue == kMaxPointValue );

	m_24 = hex.fn_0053a46f();

	// MATCH-ONLY: validate() written out: the assertion strings name the hex's accessors
	// GetCurrentVictoryPoints and GetCurrentEconomicPoints, which tMetaMapHex.h still calls
	// fn_0053a414 and fn_0053a39c.
	if( !(0 <= hex.fn_0053a414( 0 ) && hex.fn_0053a414( 0 ) <= (int8u)kMax8BitNum) ) { nException::tValidationFailed failed( "0 <= hex.GetCurrentVictoryPoints( nMetaMap::eEmpire ) && hex.GetCurrentVictoryPoints( nMetaMap::eEmpire ) <= (int8u)kMax8BitNum", __FILE__, __LINE__ ); failed.ReportException(); }
	if( !(0 <= hex.fn_0053a414( 1 ) && hex.fn_0053a414( 1 ) <= (int8u)kMax8BitNum) ) { nException::tValidationFailed failed( "0 <= hex.GetCurrentVictoryPoints( nMetaMap::eOrion ) && hex.GetCurrentVictoryPoints( nMetaMap::eOrion ) <= (int8u)kMax8BitNum", __FILE__, __LINE__ ); failed.ReportException(); }
	if( !(0 <= hex.fn_0053a39c() && hex.fn_0053a39c() <= (int8u)kMax8BitNum) ) { nException::tValidationFailed failed( "0 <= hex.GetCurrentEconomicPoints() && hex.GetCurrentEconomicPoints() <= (int8u)kMax8BitNum", __FILE__, __LINE__ ); failed.ReportException(); }

	m_28 = hex.fn_0053a414( 0 );
	m_29 = hex.fn_0053a414( 1 );
	m_2a = hex.fn_0053a39c();

	dc_ComputeFractions();
}

// FUNCTION: STARFLEETOP 0x0054bf43
tMetaMapDataRequest::tResponse::tClientHex::tClientHex() :
	tStreamable( 1 )
{
}

// FUNCTION: STARFLEETOP 0x0054bf57
void tMetaMapDataRequest::tResponse::tClientHex::StreamOut( nDataStore::tOutput& output ) const
{
	output << m_0c << m_0d << m_10 << m_14 << m_15 << m_28 << m_29 << m_2a << (int8u)(m_24 * 100.0f);
}

// FUNCTION: STARFLEETOP 0x0054c025
void tMetaMapDataRequest::tResponse::tClientHex::StreamIn( nDataStore::tInput& input )
{
	iObjectVersion version = fObjectVersion;
	fObjectVersion = 1;

	int8u value;

	switch( version )
	{
		case 0:
			input >> m_0c >> m_10 >> m_14 >> m_15 >> m_28 >> m_29 >> m_2a >> value;
			break;

		case 1:
			input >> m_0c >> m_0d >> m_10 >> m_14 >> m_15 >> m_28 >> m_29 >> m_2a >> value;
			break;
	}

	m_24 = value * 0.01f;

	dc_ComputeFractions();
}

// FUNCTION: STARFLEETOP 0x0054c0d5
void tMetaMapDataRequest::tResponse::tClientHex::dc_ComputeFractions()
{
	m_18 = m_28 * 0.01f;
	m_1c = m_29 * 0.01f;
	m_20 = m_2a * 0.01f;
}

// FUNCTION: STARFLEETOP 0x0054c110
tMetaMapDataRequest::tResponse::tResponse( int32 param_1, int32 param_2, bool param_3 ) :
	nSwitch::tResponse( 0 ),
	m_20( true ),
	m_24( param_1 ),
	m_28( param_2 )
{
	if( param_3 )
	{
		m_10.resize( m_24 * m_28, tClientHex() );
	}
}

// FUNCTION: STARFLEETOP 0x0054c19b
// MATCH-ONLY: the scalar deleting destructor is compiler-generated and has no source line, so
// it is written out as a member; tResponse declares no destructor, so the compiler's own
// (0x0054c1b7, which has no source line either) is called, then the object is deleted when
// bit 0 of the flag is set.
tMetaMapDataRequest::tResponse* tMetaMapDataRequest::tResponse::scalar_deleting_destructor( unsigned char flags )
{
	this->tResponse::~tResponse();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

// The implicit destructor, which the constructors above make the compiler emit.
// FUNCTION: STARFLEETOP 0x0054c1b7 ??1tResponse@tMetaMapDataRequest@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x0054c1ec
tMetaMapDataRequest::tResponse::tResponse( bool param_1 ) :
	nSwitch::tResponse( 0 ),
	m_20( false ),
	m_24( 1 ),
	m_28( 1 )
{
	if( param_1 )
	{
		m_10.resize( 1, tClientHex() );
	}
}

// FUNCTION: STARFLEETOP 0x0054c26d
void tMetaMapDataRequest::tResponse::StreamOut( nDataStore::tOutput& output ) const
{
	output << m_10 << m_20;

	if( !m_20 )
	{
		output << m_21 << m_22;
	}
}

}

namespace nDataStore
{

// The vector reader at 0x0054c9a1, defined in unsorted/fn_0054C000.cpp.

template<> tInput& operator>>( tInput& input, std::vector< nStoredProcedureArguments::tMetaMapDataRequest::tResponse::tClientHex >& value );

};

namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x0054c2d1
void tMetaMapDataRequest::tResponse::StreamIn( nDataStore::tInput& input )
{
	input >> m_10 >> m_20;

	if( !m_20 )
	{
		input >> m_21 >> m_22;
	}
}

// FUNCTION: STARFLEETOP 0x0054c311
void tMetaMapDataRequest::tResponse::dc_SetHex( tMetaMapHex& hex, int32 maxEconomyValue, int32 maxVictoryValue )
{
	tClientHex clientHex( hex, maxEconomyValue, maxVictoryValue );

	if( m_20 )
	{
		int32 index = fn_0054c4e3( hex.fn_00539f9c().fn_0055f269(), hex.fn_00539f9c().fn_005e8f21() );
		m_10[ index ] = clientHex;
	}
	else
	{
		m_21 = hex.fn_00539f9c().fn_0055f269();
		m_22 = hex.fn_00539f9c().fn_005e8f21();
		m_10[ 0 ] = clientHex;
	}
}

// FUNCTION: STARFLEETOP 0x0054c414
tMetaMapDataRequest::tResponse::tClientHex& tMetaMapDataRequest::tResponse::tClientHex::operator=( const tClientHex& other )
{
	fObjectID = other.fObjectID;
	fObjectVersion = other.fObjectVersion;
	m_0c = other.m_0c;
	m_0d = other.m_0d;
	m_10 = other.m_10;
	m_14 = other.m_14;
	m_15 = other.m_15;
	m_18 = other.m_18;
	m_1c = other.m_1c;
	m_20 = other.m_20;
	m_24 = other.m_24;
	m_28 = other.m_28;
	m_29 = other.m_29;
	m_2a = other.m_2a;
	return *this;
}

// FUNCTION: STARFLEETOP 0x0054c471
tMetaMapDataRequest::tResponse::tClientHex& tMetaMapDataRequest::tResponse::dc_GetHex( long x, long y )
{
	int32 index = fn_0054c4e3( x, y );
	return m_10[ index ];
}

// HYPOTHESIS: the single hex of a one-hex response, with its two coordinates.
// FUNCTION: STARFLEETOP 0x0054c48b
tMetaMapDataRequest::tResponse::tClientHex* tMetaMapDataRequest::tResponse::dc_GetSingleHex( int32* x, int32* y )
{
#line 245
	validate( x && y );

	// HYPOTHESIS: the coordinates are signed chars here, m_21 and m_22 are read as such.
	*x = (char)m_21;
	*y = (char)m_22;
	return &m_10[ 0 ];
}

// FUNCTION: STARFLEETOP 0x0054c4e3
int32 tMetaMapDataRequest::tResponse::fn_0054c4e3( long x, long y )
{
	unsigned int index = m_24 * y + x;

	if( (unsigned int)x >= (unsigned int)m_24 || (unsigned int)y >= (unsigned int)m_28 || index >= (unsigned int)m_10.size() )
	{
#line 257
		throw nException::tBaseException( "X/Y position not in bounds", __FILE__, __LINE__ );
	}

	return index;
}

#line 250
// FUNCTION: STARFLEETOP 0x0054c544
tMetaMapDataRequest::tMetaMapDataRequest()
{
}

// FUNCTION: STARFLEETOP 0x0054c572
tMetaMapDataRequest::tMetaMapDataRequest( tSmartPtr<tObject_005d3679> address, int32 param_2, int32 param_3, int32 param_4 )
	: tRequestWithResponse( address, param_2 ),
	  field_18( param_3 ),
	  field_19( param_4 )
{
}

// The body is empty in the original too: 0x0054c5d2 only restores the vftable and goes on to
// the base destructor.
// FUNCTION: STARFLEETOP 0x0054c556
// FUNCTION: STARFLEETOP 0x0054c5d2
tMetaMapDataRequest::~tMetaMapDataRequest()
{
}

// FUNCTION: STARFLEETOP 0x0054c5dd
void tMetaMapDataRequest::StreamOut( nDataStore::tOutput& output ) const
{
	tRequestWithResponse::StreamOut( output );

	output << field_18 << field_19;
}

// FUNCTION: STARFLEETOP 0x0054c61e
void tMetaMapDataRequest::StreamIn( nDataStore::tInput& input )
{
	tRequestWithResponse::vfunction3( input );

	input >> field_18;
	input >> field_19;
}

}
