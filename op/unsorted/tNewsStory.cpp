//	tNewsStory.cpp: tNewsStory, a news story as the server's database holds it.

// MATCH-ONLY: the reads call the out-of-line copies (0x0042a309, 0x0042a397).
#define DATASTORE_OUT_OF_LINE_GET
#define DATASTORE_OUT_OF_LINE_READ_STRING
// MATCH-ONLY: the two SQL functions destroy the buffer's vector through the folded 0x00571a7a,
// claimed as fn_005717f7_vector's destructor. The buffer's member is declared as that type, which
// has none of the vector's functions, so the buffer's functions that use them are left out.
#include "unsorted/fn_005717f7_vector.h"
#define DATASTORE_FOLDED_BUFFER_VECTOR
#define DATASTORE_OUT_OF_LINE_WRITE
#define DATASTORE_OUT_OF_LINE_BUFFER_GET
#define DATASTORE_OUT_OF_LINE_BUFFER_READ
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/DataStoreInput.h"

#include "unsorted/fn_00402fe2_sstream.h"

#define TNEWSSTORY_IMPLICIT_DESTRUCTOR
#include "unsorted/fn_0046090a_assign.h"
#include "unsorted/tNewsStory.h"
#include "unsorted/fn_00573a8a_Object.h"

// The SDK's inline destructors of the buffer and its writer, expanded into the SQL functions
// below as in the original.
inline nDataStore::tOutput::~tOutput()
{
	Close( fCleanUpBuffer );
}

inline nDataStore::tBuffer::~tBuffer()
{
}

inline nDataStore::tInput& nDataStore::tInput::operator>>( int8s& value )
{
	value = (int8s)Get();

	return *this;
}

// MATCH-ONLY: the byte writes call the vector's out-of-line push_back (0x0042adc1). This unit's
// buffer holds the folded vector type, so the SDK's Put reaches the vector through a cast.
template<> void std::vector< byte >::push_back( const byte& value );

inline void nDataStore::tBuffer::Put( byte data )
{
	reinterpret_cast< std::vector< byte >& >( fBuffer ).push_back( data );
}

inline nDataStore::tOutput& nDataStore::tOutput::operator<<( int8s value )
{
	Put( (byte)value );

	return *this;
}

// MATCH-ONLY: never called; with inlining off it makes VC6 emit the implicit destructor.
#pragma inline_depth(0)
void fn_00546a0c_use( tNewsStory* story )
{
	story->tNewsStory::~tNewsStory();
}
#pragma inline_depth()

// MATCH-ONLY: taking its address makes VC6 emit the implicit assignment (0x00546b9c).
tNewsStory& (tNewsStory::*gEmitNewsStoryAssign)( const tNewsStory& ) = &tNewsStory::operator=;

// FUNCTION: STARFLEETOP 0x005469a4
tNewsStory::tNewsStory()
	: tDatabaseObject( 3 )
{
}

// FUNCTION: STARFLEETOP 0x005469f0 ??_GtNewsStory@@UAEPAXI@Z

// The destructor is implicit.
// FUNCTION: STARFLEETOP 0x00546a0c ??1tNewsStory@@UAE@XZ

// FUNCTION: STARFLEETOP 0x00546a50
tNewsStory::tNewsStory( const std::string& text, int8s category, int8s urgency, int8s persistence, unsigned int color )
	: tDatabaseObject( 3 ),
	  fField48( persistence ),
	  fField49( urgency ),
	  fField4a( category ),
	  fIdiom( text ),
	  fDetailTime( 0, 0 ),
	  fField7c( color )
{
	fn_0054710c();
}

// FUNCTION: STARFLEETOP 0x00546ac8
tNewsStory::tNewsStory( const tIdiom& idiom, int8s category, int8s urgency, int8s persistence, unsigned int color )
	: tDatabaseObject( 3 ),
	  fField48( persistence ),
	  fField49( urgency ),
	  fField4a( category ),
	  fIdiom( idiom ),
	  fDetailTime( 0, 0 ),
	  fField7c( color )
{
	fn_0054710c();
}

// FUNCTION: STARFLEETOP 0x00546b40
tNewsStory::tNewsStory( const tNewsStory& other )
	: tDatabaseObject( 3 )
{
	*this = other;
}

// The assignment is implicit.
// FUNCTION: STARFLEETOP 0x00546b9c ??4tNewsStory@@QAEAAV0@ABV0@@Z

// FUNCTION: STARFLEETOP 0x00546bf9
void tNewsStory::StreamOut( nDataStore::tOutput& output ) const
{
	tDatabaseObject::StreamOut( output );

	output << fField48 << fField49 << fField4a;

	// HYPOTHESIS: the original calls the write at 0x00535919 for the color, which the table names
	// for float; it copies the four bytes as they are, so the unsigned write is that folded body.
	output << fIdiom.fn_005d392a( 0 ) << fDetailTime << (int32u)fField7c;
}

// Older versions of the record are converted: version 0 holds the three levels as longs, and
// versions 1 and 3 hold one text, which version 3 stores for both languages.
// FUNCTION: STARFLEETOP 0x00546c77
void tNewsStory::StreamIn( nDataStore::tInput& input )
{
	tDatabaseObject::StreamIn( input );

	iObjectVersion version = fObjectVersion;
	fObjectVersion = 3;

	// HYPOTHESIS: the casts of the color; the original calls the signed reader (0x00535998),
	// which may be the folded body of the unsigned one.
	switch( version )
	{
	case 3:
		{
			std::string text;

			input >> fField48 >> fField49 >> fField4a;
			input >> text >> fDetailTime >> (int32s&)fField7c;

			fIdiom.fn_005d39b7( 0, text );
			fIdiom.fn_005d39b7( 1, text );
		}
		break;
	case 2:
		input >> fField48 >> fField49 >> fField4a;
		input >> fIdiom >> fDetailTime >> (int32s&)fField7c;
		break;
	case 1:
		{
			std::string text;

			input >> fField48 >> fField49 >> fField4a;
			input >> text >> fDetailTime >> (int32s&)fField7c;

			fIdiom.fn_005d3a6a( text );
		}
		break;
	case 0:
		{
			int32s persistence;
			int32s urgency;
			int32s category;

			input >> persistence >> urgency >> category >> fIdiom >> fDetailTime >> (int32s&)fField7c;

			fField48 = persistence;
			fField49 = urgency;
			fField4a = category;
		}
		break;
	}
}

// FUNCTION: STARFLEETOP 0x00546e56
void tNewsStory::SQLFillInsertStream( std::stringstream* SQL, bool lastOne )
{
	nDataStore::tBuffer buffer;
	nDataStore::tOutput output( &buffer );

	tDatabaseObject::SQLFillInsertStream( SQL );

	*SQL << (int)fField48 << ", " << (int)fField49 << ", " << (int)fField4a << ", ";

	output << fIdiom;
	fn_00573882()->fn_00573978( SQL, &buffer, 0 );

	*SQL << fDetailTime.fField0C << ", " << fDetailTime.fField10 << ", " << fField7c << " )";
}

// FUNCTION: STARFLEETOP 0x00546f7b
void tNewsStory::SQLFillUpdateStream( std::stringstream* SQL, bool lastOne )
{
	nDataStore::tBuffer buffer;
	nDataStore::tOutput output( &buffer );

	tDatabaseObject::SQLFillUpdateStream( SQL, lastOne );

	// The original writes the three levels as characters here and as numbers in the insert.
	*SQL << "Persistence=" << fField48 << ", Urgency=" << fField49 << ", Category=" << fField4a << ", ";

	output << fIdiom;
	fn_00573882()->fn_00573a8a( SQL, "IdiomSize", "Idiom", buffer, 0 );

	*SQL << "Time=" << fDetailTime.fField0C << ", TimeDetail=" << fDetailTime.fField10 << ", Color=" << fField7c;
}

// HYPOTHESIS: slot 9 of the table is SQLFieldNames, the virtual that follows SQLTableName in
// tDatabaseObject; the text it returns (at 0x0085c5bc) is a column list.
// FUNCTION: STARFLEETOP 0x00547100
const char* tNewsStory::SQLFieldNames() const
{
	return " ( ID, Locked, LockID, PersistenceLevel, UrgencyLevel, Category, IdiomSize, Idiom, NewsTime, TimeDetail, Color ) ";
}

// HYPOTHESIS: slot 8 of the table is SQLTableName; the text it returns (at 0x0085c630) is the
// table's name.
// FUNCTION: STARFLEETOP 0x00547106
const char* tNewsStory::SQLTableName() const
{
	return "NewsStory";
}

// The adjustor thunk of the deleting destructor, in the stream base's vftable.
// FUNCTION: STARFLEETOP 0x00547588 ??_EtNewsStory@@W7AEPAXI@Z
