#define DATASTORE_OUT_OF_LINE_BUFFER_GET	// MATCH-ONLY: tBuffer::Get is the out-of-line copy in fn_0042A000.cpp (0x0042a31c)
#define DATASTORE_OUT_OF_LINE_BUFFER_READ	// MATCH-ONLY: tBuffer::Read is the out-of-line copy in nDataStore__tBuffer_00428313.cpp (0x00428313)
// Unit:      unsorted/tPoliticalTensionMatrix__tPoliticalTensionVector.cpp
// Functions: 0x0053adef to 0x0053ae37, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tPoliticalTensionMatrix.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"

// Defined in unsorted/fn_0053C000.cpp.
namespace nDataStore
{
template<> tOutput& operator<<( tOutput& output, const std::vector< tPoliticalTensionMatrix::tPoliticalTensionVector::tPoliticalTension >& value );
}

// FUNCTION: STARFLEETOP 0x0053adef
tPoliticalTensionMatrix::tPoliticalTensionVector::tPoliticalTensionVector()
	: field_0xc( -1 )
{
}

// FUNCTION: STARFLEETOP 0x0053ae1c
void tPoliticalTensionMatrix::tPoliticalTensionVector::StreamOut( nDataStore::tOutput& output ) const
{
	output << field_0xc << field_0x10;
}

// FUNCTION: STARFLEETOP 0x0053ae37
void tPoliticalTensionMatrix::tPoliticalTensionVector::StreamIn( nDataStore::tInput& input )
{
	// HYPOTHESIS: the cast; the original calls the signed reader (0x00535998).
	input >> (int32s&)field_0xc >> field_0x10;
}
