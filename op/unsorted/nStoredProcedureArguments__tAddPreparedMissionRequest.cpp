#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/Streamable.h"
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

using namespace nStoredProcedureArguments;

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
