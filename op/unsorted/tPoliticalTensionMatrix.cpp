//	tPoliticalTensionMatrix.cpp

#include "unsorted/tPoliticalTensionMatrix.h"

// FUNCTION: STARFLEETOP 0x0053ae53
tPoliticalTensionMatrix::tPoliticalTensionMatrix()
	: nDatabase::tDatabaseObject( 1 ),
	field_0x58( 0.0f ),
	field_0x5c( 0.0f )
{
	fObjectVersion = 1;
}
