// Unit:      unsorted/nStoredProcedureArguments__tUpdateShipsRequest__tUpdateShipsResponse.cpp

#define DATASTORE_OUT_OF_LINE_BUFFER_READ	// tBuffer::Read is in unsorted/fn_00428313.cpp
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DateAndTime.h"
#include "unsorted/nStoredProcedureArguments__tUpdateShipsRequest.h"
#include "unsorted/tMissionProfile.h"
#include "unsorted/tPreparedMissions.h"
#include "unsorted/tSupplyDockInfo.h"
#include "unsorted/tTeamMissionCompleteResults.h"

// MATCH-ONLY: declared only, so that the destructors are called out of line (0x0053d691 and
// 0x0048333e).
template<> std::vector<nDatabase::tID>::~vector();
template<> std::vector<tShip>::~vector();

#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431; nothing names it.
// FUNCTION: STARFLEETOP 0x0055c644
void fn_0055c644() { atexit( fn_004bd431 ); }

using namespace nStoredProcedureArguments;

// FUNCTION: STARFLEETOP 0x0055c650
tUpdateShipsRequest::tUpdateShipsResponse::tUpdateShipsResponse( int32 param_1 )
	: tResponse( param_1 )
{
}

// The destructor is the compiler's own; the deleting destructor is written out.
// FUNCTION: STARFLEETOP 0x0055c68b
tUpdateShipsRequest::tUpdateShipsResponse* tUpdateShipsRequest::tUpdateShipsResponse::scalar_deleting_destructor( unsigned char flags )
{
	this->tUpdateShipsResponse::~tUpdateShipsResponse();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

// The implicit destructor, emitted with the vftable the constructor above stores.
// FUNCTION: STARFLEETOP 0x0055c6a7 ??1tUpdateShipsResponse@tUpdateShipsRequest@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x0055c6eb
void tUpdateShipsRequest::tUpdateShipsResponse::StreamOut( nDataStore::tOutput& output ) const
{
	// MATCH-ONLY: the call goes to tDateAndTime::StreamOut, as in 0x00557a4e.
	static_cast<const tDateAndTime*>( static_cast<const nDataStore::tStreamable*>( this ) )->tDateAndTime::StreamOut( output );

	// HYPOTHESIS: 0x0053e8db is declared on the input stream; its real types are not known.
	fn_0053e8db( (nDataStore::tInput&)fn_0053d6fe( output, (const fn_0042b0fd_owner&)field_10 ), (void*)&field_20 );
}

// FUNCTION: STARFLEETOP 0x0055c716
void tUpdateShipsRequest::tUpdateShipsResponse::StreamIn( nDataStore::tInput& input )
{
	tResponse::StreamIn( input );
	// MATCH-ONLY: the cast; the symbol table names 0x0053d754 on this element type, as in
	// tMissionProfile::StreamIn.
	nDataStore::operator>>( nDataStore::operator>>( input, (std::vector<tMissionProfile::tMissionInfo>&)field_10 ), field_20 );
}
