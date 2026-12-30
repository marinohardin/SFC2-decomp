//	tPoliticalTensionMatrix.cpp

#define DATASTORE_OUT_OF_LINE_GET	// MATCH-ONLY: the original calls the out-of-line copy of tInput::Get (0x0042a309)
#include "unsorted/tPoliticalTensionMatrix.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/fn_0053bc45_owner.h"
#include "unsorted/fn_0053bc56_owner.h"
#include "unsorted/fn_0053bf12_elem.h"
#include "unsorted/fn_005717f7_vector.h"
#include "unsorted/fn_00573a8a_Object.h"
#include "unsorted/tStoresState.h"
#include "unsorted/fn_0053baaf.h"
// MATCH-ONLY: never called; VC6 emits the library string's _Tidy here, so that it is known not to
// throw when this unit's copy of num_put's do_put( bool ) (0x0041a8b2) is compiled.
void fn_0053ae53_tidy_use( std::string* text )
{
	text->~basic_string();
}

// Defined in unsorted/fn_0053B000.cpp (0x0053bc67) and unsorted/fn_00427382.cpp (0x004277ae).
template<> std::vector< fn_0053bf12_elem >::iterator std::vector< fn_0053bf12_elem >::erase( iterator first, iterator last );
template<> std::vector< tPoliticalTensionMatrix::tPoliticalTensionVector::tPoliticalTension >::~vector();

// HYPOTHESIS: the input operator of the matrix's vector of rows, as 0x0053c220 is of a row's.
nDataStore::tInput& fn_0053c2b4( nDataStore::tInput& input, std::vector< tPoliticalTensionMatrix::tPoliticalTensionVector >& value );

namespace nDataStore
{
// Defined in unsorted/fn_00550000.cpp (0x005500fa).
tOutput& operator<<( tOutput& output, const std::vector<tStoresState::tFighterInfo>& value );
}

// MATCH-ONLY: the linker folded this destructor with the one claimed on fn_005717f7_vector
// (0x00571a7a); the SQL function calls it under that name.
template<> inline std::vector< byte >::~vector()
{
	( (fn_005717f7_vector*)this )->fn_005717f7_vector::~fn_005717f7_vector();
}

// The SDK's inline destructors of the buffer and its writer, expanded into the SQL function below.
inline nDataStore::tBuffer::~tBuffer()
{
}

inline nDataStore::tOutput::~tOutput()
{
	Close( fCleanUpBuffer );
}

// Inline in the SDK's DataStoreInput.cpp.
inline nDataStore::tInput& nDataStore::tInput::operator>>( int8s& value )
{
	value = (int8s)Get();

	return *this;
}

// FUNCTION: STARFLEETOP 0x0053ae53
tPoliticalTensionMatrix::tPoliticalTensionMatrix()
	: nDatabase::tDatabaseObject( 1 ),
	field_0x58( 0.0f ),
	field_0x5c( 0.0f )
{
	fObjectVersion = 1;
}

// FUNCTION: STARFLEETOP 0x0053ae90 ??_GtPoliticalTensionMatrix@@UAEPAXI@Z

// The implicit destructor: the original's stores no vftable, so the class declares none.
// FUNCTION: STARFLEETOP 0x0053aeac ??1tPoliticalTensionMatrix@@UAE@XZ

// FUNCTION: STARFLEETOP 0x0053aee1
void tPoliticalTensionMatrix::StreamOut( nDataStore::tOutput& output ) const
{
	tDatabaseObject::StreamOut( output );

	output << (int32u)field_0x48.size();

	for( std::vector< tPoliticalTensionVector >::const_iterator row = field_0x48.begin();
		 row != field_0x48.end();
		 row++ )
	{
		for( std::vector< tPoliticalTensionVector::tPoliticalTension >::const_iterator entry = row->field_0x10.begin();
			 entry != row->field_0x10.end();
			 entry++ )
		{
			output << (int16u)entry->field_0x10 << (int8u)( entry->field_0x14 * 100.0f );
		}
	}

	output << (int8u)( field_0x58 * 100.0f )
		   << (int8u)( field_0x5c * 100.0f );
}

// Version 0 holds the vectors themselves; version 1 holds one count for both dimensions, then a
// party and a percentage for each entry.
// FUNCTION: STARFLEETOP 0x0053afa8
void tPoliticalTensionMatrix::StreamIn( nDataStore::tInput& input )
{
	tDatabaseObject::StreamIn( input );

	iObjectVersion version = fObjectVersion;
	fObjectVersion = 1;

	switch( version )
	{
		case 1:
		{
			// MATCH-ONLY: the casts here and at the two push_backs name the library copies the
			// original calls, which are claimed under other elements' names.
			std::vector< fn_0053bf12_elem >& rows = *(std::vector< fn_0053bf12_elem >*)&field_0x48;

			// HYPOTHESIS: read through the float operator, the name the shared 4-byte reader
			// (0x00535998) has beside the int32u one; the count itself is compared signed.
			int32 count = 0;
			rows.erase( rows.begin(), rows.end() );
			input >> (float&)count;

			for( int32 i = 0; i < count; i++ )
			{
				tPoliticalTensionVector row;
				row.field_0xc = i;

				for( int32 j = 0; j < count; j++ )
				{
					tPoliticalTensionVector::tPoliticalTension tension;
					int16s party;
					int8s percent;

					tension.field_0xc = j;
					input >> (int16u&)party >> percent;
					tension.field_0x10 = party;
					tension.field_0x14 = percent * 0.01f;
					( (fn_0053bc45_owner*)&row.field_0x10 )->fn_0053bc45( (int)&tension );
				}

				( (fn_0053bc56_owner*)&field_0x48 )->fn_0053bc56( (int)&row );
			}

			int8s percent1;
			int8s percent2;
			input >> percent1 >> percent2;
			field_0x58 = percent1 * 0.01f;
			field_0x5c = percent2 * 0.01f;
			break;
		}

		case 0:
			fn_0053c2b4( input, field_0x48 ) >> field_0x58 >> field_0x5c;
			break;
	}
}

// FUNCTION: STARFLEETOP 0x0053b120
void tPoliticalTensionMatrix::SQLFillInsertStream( std::stringstream* SQL, bool lastOne )
{
	nDataStore::tBuffer buffer;
	nDataStore::tOutput output( &buffer );

	tDatabaseObject::SQLFillInsertStream( SQL );

	// MATCH-ONLY: the cast names the vector writer the original calls, which is claimed under
	// another element's name (0x005500fa); it writes any 0x20-byte streamable.
	output << (const std::vector< tStoresState::tFighterInfo >&)field_0x48;
	fn_00573882()->fn_00573978( SQL, &buffer, 1 );

	*SQL << ", " << field_0x58 * 100.0f << ", " << field_0x5c * 100.0f << ")";
}

// The adjustor thunk of the deleting destructor, in the stream base's vftable.
// FUNCTION: STARFLEETOP 0x0053c5b7 ??_EtPoliticalTensionMatrix@@W7AEPAXI@Z
