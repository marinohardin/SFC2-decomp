// Unit:      unsorted/nStoredProcedureArguments__tRequestRemoveBase.cpp
// Functions: 0x0055e8bf to 0x0055e9c7, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

// MATCH-ONLY: the original calls the out-of-line copy of the 4-byte reader (0x00535998).
#define DATASTORE_OUT_OF_LINE_READ_INT32U

#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/tCompressedPosition.h"

// HYPOTHESIS: the member names and types; +0x20 and +0x24 are 4-byte integers as pushed by
// StreamOut, unsigned as the reader StreamIn calls takes them.
namespace nStoredProcedureArguments { class tRequestRemoveBase : public nDataStore::tStreamable
	{
	public:
		tRequestRemoveBase();
		tRequestRemoveBase( const tCompressedPosition& position, int32u param_2, int32u param_3 );
		virtual ~tRequestRemoveBase();
		virtual void StreamOut( nDataStore::tOutput& output ) const;
		virtual void StreamIn( nDataStore::tInput& input );

	protected:
		tCompressedPosition field_0c;
		int32u field_20;
		int32u field_24;
	};
}

// FUNCTION: STARFLEETOP 0x0055e8bf
nStoredProcedureArguments::tRequestRemoveBase::tRequestRemoveBase()
	: field_0c( -1, -1 )
{
}

// FUNCTION: STARFLEETOP 0x0055e918
nStoredProcedureArguments::tRequestRemoveBase::tRequestRemoveBase( const tCompressedPosition& position, int32u param_2, int32u param_3 )
	: field_0c( position ), field_20( param_2 ), field_24( param_3 )
{
}

// FUNCTION: STARFLEETOP 0x0055e966
nStoredProcedureArguments::tRequestRemoveBase::~tRequestRemoveBase()
{
}

// FUNCTION: STARFLEETOP 0x0055e9a1
void nStoredProcedureArguments::tRequestRemoveBase::StreamOut( nDataStore::tOutput& output ) const
{
	output << field_0c << field_20 << field_24;
}

// FUNCTION: STARFLEETOP 0x0055e9c7
void nStoredProcedureArguments::tRequestRemoveBase::StreamIn( nDataStore::tInput& input )
{
	input >> field_0c >> field_20 >> field_24;
}
