#define DATASTORE_OUT_OF_LINE_BUFFER_GET	// MATCH-ONLY: tBuffer::Get is the out-of-line copy at 0x0042a31c
#define DATASTORE_OUT_OF_LINE_BUFFER_READ	// MATCH-ONLY: tBuffer::Read is kept out of this unit

#include "unsorted/tIdiom.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/Exceptions/Validate.h"

namespace nDataStore
{
// Defined in unsorted/fn_00544000.cpp (0x00544970).
template<> tInput& operator>>( tInput& input, std::vector< std::string >& value );
}

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: shared shutdown callback registered at startup; its original name is unknown.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005d37c6
void fn_005d37c6()
{
	atexit(fn_004bd431);
}

// FUNCTION: STARFLEETOP 0x005d37d2
tIdiom::tIdiom()
	: nDataStore::tStreamable( 0 )
{
}

// FUNCTION: STARFLEETOP 0x005d37fb
// FUNCTION: STARFLEETOP 0x005d3817
tIdiom::~tIdiom()
{
	return;
}

// FUNCTION: STARFLEETOP 0x005d3852
tIdiom::tIdiom( const std::string& text )
{
	fn_005d3a6a( text );
}

// FUNCTION: STARFLEETOP 0x005d38a4
tIdiom::tIdiom( const tIdiom& other )
{
	fObjectID = other.fObjectID;
	fObjectVersion = other.fObjectVersion;
	field_0c = other.field_0c;
}

// FUNCTION: STARFLEETOP 0x005d3906
void tIdiom::StreamOut( nDataStore::tOutput& output ) const
{
	output << field_0c;
}

// FUNCTION: STARFLEETOP 0x005d3918
void tIdiom::StreamIn( nDataStore::tInput& input )
{
	input >> field_0c;
}

// FUNCTION: STARFLEETOP 0x005d392a
const std::string& tIdiom::fn_005d392a( int language ) const
{
	const int kLanguageLimit = 2;
	if ( !(language < kLanguageLimit) ) {
		nException::tValidationFailed failed( "language < kLanguageLimit", __FILE__, 73 );
		failed.ReportException();
	}

	if ( language >= field_0c.size() ) {
		language = 0;
	}
	if ( field_0c.size() == 0 ) {
		throw nException::tBaseException( "tIdiom had no language text", __FILE__, 81 );
	}
	return field_0c[language];
}

// FUNCTION: STARFLEETOP 0x005d39b7
void tIdiom::fn_005d39b7( int language, const std::string& text )
{
	const int kLanguageLimit = 2;
	if ( !(language < kLanguageLimit) ) {
		{
			nException::tValidationFailed failed( "language < kLanguageLimit", __FILE__, 91 );
			failed.ReportException();
		}
		language = kLanguageLimit - 1;
	}
	if ( language >= field_0c.size() ) {
		field_0c.resize( language + 1 );
	}
	field_0c[language] = text;
}

// FUNCTION: STARFLEETOP 0x005d3a6a
void tIdiom::fn_005d3a6a( const std::string& text )
{
	fn_005d39b7( 0, text );
}

// FUNCTION: STARFLEETOP 0x005d3a78
void std::vector< std::string >::resize( size_type count, const std::string& value )
{
	if( size() < count )
		insert( end(), count - size(), value );
	else if( count < size() )
		erase( begin() + count, end() );
}
