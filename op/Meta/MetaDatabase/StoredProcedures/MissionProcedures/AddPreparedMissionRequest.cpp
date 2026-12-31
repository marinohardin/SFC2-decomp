//	AddPreparedMissionRequest.cpp
//
//	The request that adds a character's prepared missions, and its response.
//
#define DATASTORE_OUT_OF_LINE_BUFFER_GET	// MATCH-ONLY: tBuffer::Get is the out-of-line copy in fn_0042A000.cpp (0x0042a31c)
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/Streamable.h"
#include "Common/Exceptions/Validate.h"
#include "Meta/MetaDatabase/StoredProcedures/MissionProcedures/AddPreparedMissionRequest.h"
#include "unsorted/fn_0053f491_elem.h"
#include "unsorted/fn_0054340c_owner.h"
#include "unsorted/nSwitch__tAddress.h"

// Defined in unsorted/fn_0054FAE2.cpp (0x0054fae2, 0x0054fb4d) and unsorted/fn_0053E000.cpp
// (0x0053e07f).
template<> std::vector< tMissionProfile >::vector( const std::vector< tMissionProfile >& _X );
template<> std::vector< tServCharacter >::vector( const std::vector< tServCharacter >& _X );
template<> std::vector< nDatabase::tID >::vector( const std::vector< nDatabase::tID >& x );

typedef std::vector< tMissionProfile > fn_0054fae2_vector;
typedef std::vector< tServCharacter > fn_0054fb4d_vector;
typedef std::vector< nDatabase::tID > fn_0053e07f_vector;

// MATCH-ONLY: the original copies these two vectors through the copy constructors of the vectors of
// tMissionProfile and tServCharacter; the element classes here are placeholders for those two.
template<> inline std::vector< fn_0053f491_elem >::vector( const std::vector< fn_0053f491_elem >& _X )
{
	( (fn_0054fae2_vector*)this )->fn_0054fae2_vector::vector( (const fn_0054fae2_vector&)_X );
}

template<> inline std::vector< fn_0054340c_owner >::vector( const std::vector< fn_0054340c_owner >& _X )
{
	( (fn_0054fb4d_vector*)this )->fn_0054fb4d_vector::vector( (const fn_0054fb4d_vector&)_X );
}

#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431;
// nothing names the object or its class.
// FUNCTION: STARFLEETOP 0x0054f7d1
void fn_0054f7d1()
{
	atexit( fn_004bd431 );
}

using namespace nStoredProcedureArguments;

// FUNCTION: STARFLEETOP 0x0054f7dd
tAddPreparedMissionRequest::tAddPreparedMissionResponse::tAddPreparedMissionResponse( int32 param_1 ) :
	nSwitch::tResponse( param_1 )
{
}

// 0x0054f835 is the class's implicit destructor: the original stores no vtable in it, so the
// original declares none and it has no source line of its own.

// FUNCTION: STARFLEETOP 0x0054f819 ??_GtAddPreparedMissionResponse@tAddPreparedMissionRequest@nStoredProcedureArguments@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x0054f835 ??1tAddPreparedMissionResponse@tAddPreparedMissionRequest@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x0054f86a
tAddPreparedMissionRequest::tAddPreparedMissionRequest() :
	fFlag( false )
{
	fObjectVersion = 0;
}

// FUNCTION: STARFLEETOP 0x0054f8ac ??_GtAddPreparedMissionRequest@nStoredProcedureArguments@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x0054f8fd
tAddPreparedMissionRequest::tAddPreparedMissionRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, const tPreparedMissions& missions, bool flag ) :
	nSwitch::tRequestWithResponse( replyAddress, param_2 ),
	fPreparedMissions( missions ),
	fFlag( flag )
{
	fObjectVersion = 0;
}

// MATCH-ONLY: fNearbyHumanIDs is a vector of tIDs whose class here is a placeholder without a copy
// constructor, so the vector's is called on it, in its place in the member order.
// FUNCTION: STARFLEETOP 0x0054f971
tPreparedMissions::tPreparedMissions( const tPreparedMissions& other ) :
	nDatabase::tDatabaseObject( other ),
	fCharacterID( other.fCharacterID ),
	fMissionProfiles( other.fMissionProfiles ),
	fHaveTriggeredMission( other.fHaveTriggeredMission ),
	fNearbyCharacters( other.fNearbyCharacters ),
	fNumHumanPlayers( ( ( (fn_0053e07f_vector*)&fNearbyHumanIDs )->fn_0053e07f_vector::vector( (const fn_0053e07f_vector&)other.fNearbyHumanIDs ), other.fNumHumanPlayers ) ),
	fX( other.fX ),
	fY( other.fY )
{
}

// FUNCTION: STARFLEETOP 0x0054fa29
void tAddPreparedMissionRequest::StreamOut( nDataStore::tOutput& output ) const
{
	tRequestWithResponse::StreamOut( output );
	output << fPreparedMissions << fFlag;
}

// FUNCTION: STARFLEETOP 0x0054fa6d
void tAddPreparedMissionRequest::vfunction3( nDataStore::tInput& input )
{
	tRequestWithResponse::vfunction3( input );
	char c = fObjectVersion;
	fObjectVersion = 0;
	if( c != 0 )
	{
#line 128
		validate( 0 );
	}
	else
	{
		fFlag = ( input >> fPreparedMissions ).Get() != 0;
	}
}
