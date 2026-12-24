// Unit:      unsorted/nStoredProcedureArguments__tToggleTimeRequest.cpp
// Functions: 0x0054f305 to 0x0054f37d, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

// MATCH-ONLY: tInput::Get is called out of line (0x0042a309).
#define DATASTORE_OUT_OF_LINE_GET
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/Streamable.h"

// HYPOTHESIS: one flag at +0x0c; its name is not recovered.
namespace nStoredProcedureArguments { class tToggleTimeRequest : public nDataStore::tStreamable
    {
    public:
        tToggleTimeRequest( bool param_1 );
        virtual ~tToggleTimeRequest();
        virtual void StreamOut( nDataStore::tOutput& output ) const;
        virtual void StreamIn( nDataStore::tInput& input );
        tToggleTimeRequest* scalar_deleting_destructor( unsigned char flags );
        bool field_0c;
    };
}

// FUNCTION: STARFLEETOP 0x0054f319
// MATCH-ONLY: the scalar deleting destructor is compiler-generated and nothing here defines a
// destructor to stack it on, so it is written out as a member.
nStoredProcedureArguments::tToggleTimeRequest* nStoredProcedureArguments::tToggleTimeRequest::scalar_deleting_destructor( unsigned char flags )
{
	this->tToggleTimeRequest::~tToggleTimeRequest();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

// FUNCTION: STARFLEETOP 0x0054f335
nStoredProcedureArguments::tToggleTimeRequest::tToggleTimeRequest( bool param_1 )
	: field_0c( param_1 )
{
}

// FUNCTION: STARFLEETOP 0x0054f35d
void nStoredProcedureArguments::tToggleTimeRequest::StreamOut( nDataStore::tOutput& output ) const
{
	output << field_0c;
}

// FUNCTION: STARFLEETOP 0x0054f37d
void nStoredProcedureArguments::tToggleTimeRequest::StreamIn( nDataStore::tInput& input )
{
	input >> field_0c;
}
