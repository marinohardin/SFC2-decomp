//	tPoliticalTensionMatrix.cpp

#define DATASTORE_OUT_OF_LINE_GET	// MATCH-ONLY: the original calls the out-of-line copy of tInput::Get (0x0042a309)
#include "unsorted/tPoliticalTensionMatrix.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/fn_0053bc45_owner.h"
#include "unsorted/fn_0053bc56_owner.h"
#include "unsorted/fn_0053bf12_elem.h"

// Defined in unsorted/fn_0053B000.cpp (0x0053bc67) and unsorted/fn_00427382.cpp (0x004277ae).
template<> std::vector< fn_0053bf12_elem >::iterator std::vector< fn_0053bf12_elem >::erase( iterator first, iterator last );
template<> std::vector< tPoliticalTensionMatrix::tPoliticalTensionVector::tPoliticalTension >::~vector();

// HYPOTHESIS: the input operator of the matrix's vector of rows, as 0x0053c220 is of a row's.
nDataStore::tInput& fn_0053c2b4( nDataStore::tInput& input, std::vector< tPoliticalTensionMatrix::tPoliticalTensionVector >& value );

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
