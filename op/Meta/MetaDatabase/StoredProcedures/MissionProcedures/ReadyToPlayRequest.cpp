//	ReadyToPlayRequest.cpp
//
//	The request that says a character is ready to play, and its response.
//
#define DATASTORE_OUT_OF_LINE_BUFFER_GET	// MATCH-ONLY: tBuffer::Get is the out-of-line copy in fn_0042A000.cpp (0x0042a31c)
#define DATASTORE_OUT_OF_LINE_BUFFER_READ	// MATCH-ONLY: tBuffer::Read is the copy in unsorted/fn_00428313.cpp (0x00428313)
#include <string>
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/Streamable.h"
#include "Common/Exceptions/Validate.h"
#include "Common/Database/DatabaseID.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/tMissionCompleteResults.h"
#include "unsorted/tMissionProfile.h"
#include "Meta/MetaDatabase/StoredProcedures/MissionProcedures/ReadyToPlayRequest.h"
#include "unsorted/nStoredProcedureArguments__tReadyToPlayRequest__tResponse.h"

// MATCH-ONLY: declared only; unsorted/fn_0053D000.cpp holds the element's _Construct (0x0053d1bd).
namespace std { template<> void _Construct( tObject_0053d20b* _P, const tObject_0053d20b& _V ); }

#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431; nothing names it.
// FUNCTION: STARFLEETOP 0x00551413
void fn_00551413() { atexit( fn_004bd431 ); }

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

// FUNCTION: STARFLEETOP 0x005516ca
nStoredProcedureArguments::tReadyToPlayRequest::tReadyToPlayRequest()
{
	fObjectVersion = 1;
}

// FUNCTION: STARFLEETOP 0x005516f4 ??_GtReadyToPlayRequest@nStoredProcedureArguments@@UAEPAXI@Z

// The implicit destructor: the original's stores no vtable, so the class declares none.
// FUNCTION: STARFLEETOP 0x00551710 ??1tReadyToPlayRequest@nStoredProcedureArguments@@UAE@XZ

// HYPOTHESIS: the parameter names; param_2 is passed on to the base as it is.
// FUNCTION: STARFLEETOP 0x00551745
nStoredProcedureArguments::tReadyToPlayRequest::tReadyToPlayRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, int32u a, const std::vector< nDatabase::tID >& b ) :
	tRequestWithResponse( replyAddress, param_2 ),
	fA( a ),
	fB( b )
{
	fObjectVersion = 1;
}

// FUNCTION: STARFLEETOP 0x005517de
void nStoredProcedureArguments::tReadyToPlayRequest::vfunction3( nDataStore::tInput& input )
{
	tRequestWithResponse::vfunction3( input );
	int8u c = fObjectVersion;
	fObjectVersion = 1;
	switch( c )
	{
	case 0:
		input >> fA;
		break;
	case 1:
		input >> fA >> fB;
		break;
	default:
#line 145
		validate( 0 );
	}
}
