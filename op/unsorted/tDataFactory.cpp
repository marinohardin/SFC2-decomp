// Unit:      unsorted/tDataFactory.cpp
// Functions: 0x005b52bf to 0x005b566b, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#define XSTRING_OUT_OF_LINE_COPY_BUFFER	// MATCH-ONLY: _Copy of basic_string is called, never emitted here
#include <stdlib.h>
#include <istream>

#include "unsorted/tDataFactory.h"
#include "unsorted/fn_005b56d5_owner.h"
#include "unsorted/fn_00406003_append.h"

// The names of the four data sizes (unsorted/fn_005B5000.cpp).
extern const char* g_0086fea4[4];

// FUNCTION: STARFLEETOP 0x005b5190
tDataFactory::tDataFactory( const char* param_1 )
	: tGFSection( "" )
{
	fn_005b52db( param_1 );
}

// MATCH-ONLY: the body is empty on purpose; 0x005b52fe (11 bytes) only sets the vtable and calls
// tGFSection's destructor, and both addresses score 100% exact from this definition.
// FUNCTION: STARFLEETOP 0x005b52bf
// MATCH-ONLY: same empty body as above, exact for its own address.
// FUNCTION: STARFLEETOP 0x005b52fe
tDataFactory::~tDataFactory()
{
}

// HYPOTHESIS: clears the members ReadStream fills, then reads; the parameter goes on unchanged to the
// virtual at slot 4.
// FUNCTION: STARFLEETOP 0x005b52db
void tDataFactory::fn_005b52db( const char* param_1 )
{
	field_20 = 0;
	field_24 = 0;
	field_28 = 0;
	field_2c = 0;
	field_30 = 0;
	field_34 = 0;
	field_38 = 0;
	ReadStream( (std::istream*)param_1 );
}

// Reads the sections, then the data whose place and sizes the first one gives.
// MATCH-ONLY: the casts reach 0x005b5a9e and 0x005b56d5 by the names they are claimed under.
// FUNCTION: STARFLEETOP 0x005b5309
void tDataFactory::ReadStream( std::istream* stream )
{
	std::string unused1;
	std::string value;
	std::string prefix;
	std::string unused2;

	if ( stream != 0 )
	{
		tGFSection::ReadStream( stream );

		field_2c = FindSection( "Version" );
		field_30 = FindSection( "Classes" );
		field_34 = FindSection( "Declare" );
		field_38 = FindSection( "Objects" );

		if ( field_2c && field_30 && field_34 && field_38 )
		{
			field_2c->GetEntry( "Data/type", &value, NULL );
			if ( fn_005b50e0( value ) == 1 )
			{
				field_20 = 0;
				field_28 = 0;
				if ( field_2c->GetEntry( "Data/Offsets/Data", &value, NULL ) )
					field_20 = atoi( value.c_str() );
				if ( field_2c->GetEntry( "Data/Offsets/Text", &value, NULL ) )
					field_28 = atoi( value.c_str() );

				prefix = "Data/Sizes/";
				for ( int i = 0; i < 4; i++ )
				{
					if ( field_2c->GetEntry( prefix + g_0086fea4[i], &value, NULL ) )
						field_3c[i] = atoi( value.c_str() );
				}

				stream->seekg( field_20 );
				field_14c = field_4c;
				field_150 = field_4c;
				( (fn_005b56d5_owner*)this )->fn_005b5a9e( stream, field_34, field_38 );
				( (fn_005b56d5_owner*)this )->fn_005b56d5( 0 );
			}
		}
	}
}

// FUNCTION: STARFLEETOP 0x005b566b
void tDataFactory::WriteStream( std::ostream* stream, std::string prefix )
{
	if ( stream != 0 )
	{
		tGFSection::WriteStream( stream, prefix );
	}
}
