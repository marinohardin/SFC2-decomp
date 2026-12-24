//	tPoliticalTensionMatrix.cpp

#include "unsorted/tPoliticalTensionMatrix.h"
#include "Common/DataStore/DataStoreOutput.h"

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
