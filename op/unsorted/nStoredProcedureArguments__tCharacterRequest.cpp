// Unit:      unsorted/nStoredProcedureArguments__tCharacterRequest.cpp
// Functions: 0x005557ba to 0x00555b7a, 8 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#define DATASTORE_OUT_OF_LINE_BUFFER_GET	// MATCH-ONLY: tBuffer::Get is the out-of-line copy (0x0042a31c)
#define DATASTORE_OUT_OF_LINE_BUFFER_READ	// MATCH-ONLY: tBuffer::Read is the out-of-line copy (0x00428313)
#include "unsorted/nAsyncCharacterProcedures__tLogOnCharacter.h"
#include "unsorted/nSwitch__tAddress.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/fn_0042a480_object.h"

// HYPOTHESIS: field_18 is a tClientCharacter; the members called on it are still declared on
// fn_0042a480_object, a second declaration of that class, hence the casts.

// FUNCTION: STARFLEETOP 0x005557ba
nStoredProcedureArguments::tCharacterRequest::tCharacterRequest()
	: field_110()
{
}

// MATCH-ONLY: the compiler's deleting destructor, written out as a member.
// FUNCTION: STARFLEETOP 0x00555808
nStoredProcedureArguments::tCharacterRequest* nStoredProcedureArguments::tCharacterRequest::scalar_deleting_destructor( unsigned char flags )
{
	this->tCharacterRequest::~tCharacterRequest();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

// The compiler's own destructor: it stores no vftable and has no source line.
// FUNCTION: STARFLEETOP 0x00555824 ??1tCharacterRequest@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x0055586b
nStoredProcedureArguments::tCharacterRequest::tCharacterRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, const std::string& param_3, const std::string& param_4, const std::string& param_5, int param_6, bool param_7 )
	: tRequestWithResponse( replyAddress, param_2 ), field_110( param_5 )
{
	fn_0042a480_object& character = reinterpret_cast< fn_0042a480_object& >( field_18 );
	character.FUN_0042a535( param_3 );
	character.FUN_0042a5ad( param_4 );
	character.FUN_0042a5ff( param_6 );
	character.FUN_0042a6fc( param_7 );
	character.FUN_0042a66b( -1 );
	character.FUN_0042a4f7( "" );
}

// FUNCTION: STARFLEETOP 0x0055596a
nStoredProcedureArguments::tCharacterRequest::tCharacterRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, const std::string& param_3, const std::string& param_4, const std::string& param_5, const std::string& param_6 )
	: tRequestWithResponse( replyAddress, param_2 ), field_110( param_5 )
{
	fn_0042a480_object& character = reinterpret_cast< fn_0042a480_object& >( field_18 );
	character.FUN_0042a535( param_3 );
	character.FUN_0042a5ad( param_4 );
	character.FUN_0042a5ff( 0 );
	character.FUN_0042a6fc( false );
	character.FUN_0042a66b( -1 );
	character.FUN_0042a4f7( param_6 );
}

// FUNCTION: STARFLEETOP 0x00555a64
nStoredProcedureArguments::tCharacterRequest::tCharacterRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, const std::string& param_3, const std::string& param_4, int param_5, bool param_6, int param_7 )
	: tRequestWithResponse( replyAddress, param_2 )
{
	fn_0042a480_object& character = reinterpret_cast< fn_0042a480_object& >( field_18 );
	character.FUN_0042a535( param_3 );
	character.FUN_0042a5ad( param_4 );
	character.FUN_0042a5ff( param_5 );
	character.FUN_0042a6fc( param_6 );
	character.FUN_0042a66b( param_7 );
	character.FUN_0042a4f7( "" );
}

// FUNCTION: STARFLEETOP 0x00555b4d
void nStoredProcedureArguments::tCharacterRequest::StreamOut( nDataStore::tOutput& output ) const
{
	tRequestWithResponse::StreamOut( output );
	output << field_18 << field_110;
}

// FUNCTION: STARFLEETOP 0x00555b7a
void nStoredProcedureArguments::tCharacterRequest::StreamIn( nDataStore::tInput& input )
{
	tRequestWithResponse::vfunction3( input );
	input >> field_18 >> field_110;
}
