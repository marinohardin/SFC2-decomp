#define DATASTORE_OUT_OF_LINE_BUFFER_GET	// MATCH-ONLY: tBuffer::Get is the out-of-line copy in fn_0042A000.cpp (0x0042a31c)
#define DATASTORE_OUT_OF_LINE_BUFFER_READ	// MATCH-ONLY: tBuffer::Read is the out-of-line copy in nDataStore__tBuffer_00428313.cpp (0x00428313)
// Unit:      unsorted/nStoredProcedureArguments__tKillShipsRequest.cpp
// Functions: 0x00559258 to 0x005593bc, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nStoredProcedureArguments__tKillShipsRequest.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/tMissionProfile.h"
#include "unsorted/tPreparedMissions.h"
#include "unsorted/nSwitch__tAddress.h"

// Defined in unsorted/fn_0053E000.cpp (0x0053e07f).
template<> std::vector< nDatabase::tID >::vector( const std::vector< nDatabase::tID >& x );

// MATCH-ONLY: declared only, so that the destructor is called out of line (0x0053d691).
template<> std::vector< nDatabase::tID >::~vector();

namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x00559258
tKillShipsRequest::tKillShipsRequest()
{
}

// FUNCTION: STARFLEETOP 0x005592a2
// MATCH-ONLY: the scalar deleting destructor is compiler-generated and has no source line, so
// it is written out as a member.
tKillShipsRequest* tKillShipsRequest::scalar_deleting_destructor( unsigned char flags )
{
	this->tKillShipsRequest::~tKillShipsRequest();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

// FUNCTION: STARFLEETOP 0x005592be ??1tKillShipsRequest@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x00559302
tKillShipsRequest::tKillShipsRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, nDatabase::tID param_3, const std::vector<nDatabase::tID>& param_4 )
	: nSwitch::tRequestWithResponse( replyAddress, param_2 ), m_18( param_3 ), m_28( param_4 )
{
}

// HYPOTHESIS: both functions stream a tStreamable at +0x18 and then a vector at +0x28, which does
// not fit the header's members; they are reached by offset.
// FUNCTION: STARFLEETOP 0x00559391
void tKillShipsRequest::StreamOut( nDataStore::tOutput& output ) const
{
	tRequestWithResponse::StreamOut( output );
	fn_0053d6fe( output << *(const nDataStore::tStreamable*)( (const char*)this + 0x18 ),
		*(const fn_0042b0fd_owner*)( (const char*)this + 0x28 ) );
}

// FUNCTION: STARFLEETOP 0x005593bc
void tKillShipsRequest::StreamIn( nDataStore::tInput& input )
{
	tRequestWithResponse::vfunction3( input );
	nDataStore::operator>>( input, *(nDataStore::tStreamable*)( (char*)this + 0x18 ) )
		>> *(std::vector<tMissionProfile::tMissionInfo>*)( (char*)this + 0x28 );
}

}
