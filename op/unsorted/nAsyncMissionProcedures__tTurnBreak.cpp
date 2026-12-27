// Unit:      unsorted/nAsyncMissionProcedures__tTurnBreak.cpp
// Functions: 0x0057e732 to 0x0057e9db, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include <stdlib.h>
#include <vector>

#include "unsorted/nAsyncMissionProcedures__tTurnBreak.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Database/DatabaseID.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/c_00546027.h"
#include "unsorted/fn_0054f4d9_owner.h"
#include "unsorted/fn_0057e9e3_owner.h"
#include "unsorted/fn_00582dab_owner.h"
#include "unsorted/fn_00585d2f_owner.h"
#include "unsorted/fn_0058642c_owner.h"
#include "unsorted/fn_00598e8d_owner.h"
#include "unsorted/nStoredProcedureArguments__tGetLoggedOnCharacterIDsRequest.h"
#include "unsorted/nStoredProcedureArguments__tMissionMatchEvent.h"
#include "unsorted/tAddressMgr.h"
#include "unsorted/tCurrentTime.h"
#include "unsorted/tMetaClientMapPanel.h"	// tMetaClientMapQueue, whose name 0x0058c2e1 has
#include "unsorted/tObject_005d27f1.h"

// FUNCTION: STARFLEETOP 0x0057e732
// FUNCTION: STARFLEETOP 0x0057e74e
nAsyncMissionProcedures::tTurnBreak::~tTurnBreak()
{
}

// HYPOTHESIS: the callback for the turn announcement: hands the turn to the relay and the time to
// the controller, then asks for the IDs of the characters that are logged on.
// MATCH-ONLY: the casts reach the folded getters under the names the symbol table has (0x0055e60f,
// 0x0055f269, 0x00719490).
// FUNCTION: STARFLEETOP 0x0057e7a1
void nAsyncMissionProcedures::tTurnBreak::fn_0057e7a1( const nDataStore::tBuffer* buffer )
{
	nDataStore::tInput input( buffer );
	input >> field_4c;

	( (fn_0058642c_owner*)field_44 )->fn_005866b3( (void*)( (tCurrentTime*)( (c_00427db2*)&field_4c )->fn_0055e60f() )->fn_0055f269() );
	( (fn_00582dab_owner*)field_48 )->fn_00582d5d( *(tCurrentTime*)( (c_00427db2*)&field_4c )->fn_0055e60f() );

	nStoredProcedureArguments::tGetLoggedOnCharacterIDsRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 2 ), false );
	field_1c->fn_00714020( tAddressMgr::Instance()->fn_005d2d7e().Get(), 0x15, &request );
	fn_00719050();
}

// HYPOTHESIS: the callback for the answer: sends match events for characters picked at random, as
// many as the setting's share of the characters that are logged on.
// MATCH-ONLY: the casts reach the folded getter 0x0058c2e1 and the vector's index operator
// (0x0057e9e3) under the names they are claimed with.
// FUNCTION: STARFLEETOP 0x0057e899
void nAsyncMissionProcedures::tTurnBreak::fn_0057e899( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tGetLoggedOnCharacterIDsRequest::tGetLoggedOnCharacterIDsRequestResponse response;
	nDataStore::tInput input( buffer );
	input >> response;

	std::vector< nDatabase::tID >& ids = (std::vector< nDatabase::tID >&)( (tMetaClientMapQueue&)response ).fn_0058c2e1();
	int count = ids.size();
	int matches = ( (fn_00585d2f_owner*)( (fn_00598e8d_owner*)field_48 )->fn_00598e8d() )->fn_00585d2f() * count;

	for( int i = 0; i < matches; ++i )
	{
		int index = rand() % count;
		nStoredProcedureArguments::tMissionMatchEvent event( *(const nDatabase::tID*)( (fn_0057e9e3_owner&)ids ).fn_0057e9e3( index ), 2 );
		field_1c->fn_00714020( fn_005d27f1()->fn_005d2ff1().Get(), 2, &event );
	}

	fn_00719050();
}

// MATCH-ONLY: the cast names the class 0x0054f4d9 is claimed on.
// FUNCTION: STARFLEETOP 0x0057e9db
void nAsyncMissionProcedures::tTurnBreak::vfunction5()
{
	( (fn_0054f4d9_owner*)&field_4c )->fn_0054f4d9();
}
