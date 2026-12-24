// Unit:      unsorted/nStoredProcedureArguments__tUpdateCharactersRequest__tUpdateCharactersResponse.cpp
// Functions: 0x0055393d to 0x00553a03, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DateAndTime.h"
#include "unsorted/nStoredProcedureArguments__tUpdateCharactersRequest.h"
#include "unsorted/nSwitch__tResponse.h"
#include "unsorted/tPreparedMissions.h"
#include "unsorted/fn_0054340c_owner.h"

// The element class of the stream operators (0x0053fece, 0x0053ffd7), declared as
// tCreateAICharactersResponse's header declares it.
namespace nDataStore
{
tInput& operator>>( tInput& input, std::vector< fn_0054340c_owner >& value );
}

// HYPOTHESIS: the input twin of fn_0053d6fe, declared as tKillCharactersRequest declares it.
nDataStore::tInput& fn_0053d754( nDataStore::tInput& input, fn_0042b0fd_owner& value );

#include "unsorted/nStoredProcedureArguments__tUpdateCharactersRequest__tUpdateCharactersResponse.h"













using namespace nStoredProcedureArguments;

// FUNCTION: STARFLEETOP 0x0055393d
nStoredProcedureArguments::tUpdateCharactersRequest::tUpdateCharactersResponse::tUpdateCharactersResponse( int32 param_1 )
	: tResponse( param_1 )
{
}

// MATCH-ONLY: the compiler's deleting destructor, written out as a member.
// FUNCTION: STARFLEETOP 0x00553978
nStoredProcedureArguments::tUpdateCharactersRequest::tUpdateCharactersResponse* nStoredProcedureArguments::tUpdateCharactersRequest::tUpdateCharactersResponse::scalar_deleting_destructor( unsigned char flags )
{
	this->tUpdateCharactersResponse::~tUpdateCharactersResponse();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

// The implicit destructor; the constructor above makes this unit emit it with the vtable.

// FUNCTION: STARFLEETOP 0x00553994 ??1tUpdateCharactersResponse@tUpdateCharactersRequest@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x005539d8
void nStoredProcedureArguments::tUpdateCharactersRequest::tUpdateCharactersResponse::fn_005539d8( nDataStore::tOutput& output ) const
{
	// MATCH-ONLY: the call goes to tDateAndTime::StreamOut, as in 0x00557a4e.
	static_cast<const tDateAndTime*>( static_cast<const nDataStore::tStreamable*>( this ) )->tDateAndTime::StreamOut( output );

	fn_0053d6fe( output, (const fn_0042b0fd_owner&)field_10 ) << (const std::vector< fn_0054340c_owner >&)field_20;
}

// FUNCTION: STARFLEETOP 0x00553a03
void nStoredProcedureArguments::tUpdateCharactersRequest::tUpdateCharactersResponse::fn_00553a03( nDataStore::tInput& input )
{
	tResponse::StreamIn( input );
	fn_0053d754( input, (fn_0042b0fd_owner&)field_10 ) >> (std::vector< fn_0054340c_owner >&)field_20;
}
