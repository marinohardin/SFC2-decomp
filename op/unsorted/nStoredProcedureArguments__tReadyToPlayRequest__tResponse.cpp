#define DATASTORE_OUT_OF_LINE_WRITE	// MATCH-ONLY: the original calls the out-of-line operator<<( const std::string& ) (0x0042a116)
#define DATASTORE_OUT_OF_LINE_READ_STRING	// MATCH-ONLY: the original calls the out-of-line operator>>( std::string& ) (0x0042a397)
#define DATASTORE_OUT_OF_LINE_GET	// MATCH-ONLY: the original calls the out-of-line copy of tInput::Get (0x0042a309)
#include <string>
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Database/DatabaseID.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/tMissionCompleteResults.h"

#include "Meta/MetaDatabase/StoredProcedures/MissionProcedures/ReadyToPlayRequest.h"
// The request is in ReadyToPlayRequest.h; empty lines keep the line numbers.

// MATCH-ONLY: declared only; unsorted/fn_0053D000.cpp holds the element's _Construct (0x0053d1bd).
namespace std { template<> void _Construct( tObject_0053d20b* _P, const tObject_0053d20b& _V ); }




#include "unsorted/nStoredProcedureArguments__tReadyToPlayRequest__tResponse.h"
// The response is in nStoredProcedureArguments__tReadyToPlayRequest__tResponse.h; empty lines
// keep the line numbers.
namespace nStoredProcedureArguments {



















// FUNCTION: STARFLEETOP 0x0055141f
nStoredProcedureArguments::tReadyToPlayRequest::tResponse::tResponse() :
	tStreamable( 0 )
{
}

// FUNCTION: STARFLEETOP 0x00551478
// MATCH-ONLY: the scalar deleting destructor is compiler-generated and has no source line, so
// it is written out as a member; tResponse declares no destructor, so the compiler's own
// (0x00551494, which has no source line either) is called, then the object is deleted when
// bit 0 of the flag is set.
nStoredProcedureArguments::tReadyToPlayRequest::tResponse* nStoredProcedureArguments::tReadyToPlayRequest::tResponse::scalar_deleting_destructor( unsigned char flags )
{
	this->tResponse::~tResponse();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

// The implicit destructor.
// FUNCTION: STARFLEETOP 0x00551494 ??1tResponse@tReadyToPlayRequest@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x005514e6
nStoredProcedureArguments::tReadyToPlayRequest::tResponse::tResponse( tMissionCompleteResults param_1, nDatabase::tID param_2, std::string param_3, bool param_4 ) :
	tStreamable( 0 ),
	m_0c( param_2 ),
	m_1c( param_3 ),
	m_2c( param_4 ),
	m_30( param_1 )
{
	fn_00551605();
}

}	// tMissionCompleteResults is not in the namespace.

// MATCH-ONLY: the compiler's own copy constructor of the response's mission results, written
// out so that it has a definition to carry its address.
// FUNCTION: STARFLEETOP 0x005515a6
tMissionCompleteResults::tMissionCompleteResults( const tMissionCompleteResults& other )
	: nDataStore::tStreamable( other ), m_0c( other.m_0c ), m_20( other.m_20 )
{
}

namespace nStoredProcedureArguments {

// FUNCTION: STARFLEETOP 0x00551605
void nStoredProcedureArguments::tReadyToPlayRequest::tResponse::fn_00551605()
{
	if( !m_2c )
	{
		std::vector< tObject_0053d20b >::iterator it = m_30.m_20.begin();
		while( it != m_30.m_20.end() )
		{
			// HYPOTHESIS: the element holds a tID at 0x10 (fPad_04[3]); the shared header does
			// not declare it yet.
			if( *reinterpret_cast< const nDatabase::tID* >( &it->fPad_04[3] ) != m_0c )
				it = m_30.m_20.erase( it );
			else
				++it;
		}
	}
}

// FUNCTION: STARFLEETOP 0x00551641
void nStoredProcedureArguments::tReadyToPlayRequest::tResponse::StreamOut( nDataStore::tOutput& output ) const
{
	output << m_0c << m_1c << m_2c << m_30;
}

// FUNCTION: STARFLEETOP 0x0055168a
void nStoredProcedureArguments::tReadyToPlayRequest::tResponse::StreamIn( nDataStore::tInput& input )
{
	input >> m_0c >> m_1c >> m_2c >> m_30;
}

};
