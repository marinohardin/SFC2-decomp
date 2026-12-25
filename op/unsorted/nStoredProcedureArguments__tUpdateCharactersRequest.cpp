//	nStoredProcedureArguments__tUpdateCharactersRequest.cpp
//
// Unit:      unsorted/nStoredProcedureArguments__tUpdateCharactersRequest.cpp
// Functions: 0x00553a2e to 0x00553b0b, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nStoredProcedureArguments__tUpdateCharactersRequest.h"
#include "unsorted/fn_0054d279_owner.h"

// MATCH-ONLY: declared only, so that the destructor is called out of line (0x0054d244).
template<> std::vector<nDatabase::tDatabaseObjectUpdate>::~vector();

using namespace nStoredProcedureArguments;

// FUNCTION: STARFLEETOP 0x00553a2e
tUpdateCharactersRequest::tUpdateCharactersRequest()
{
}

// FUNCTION: STARFLEETOP 0x00553a54 ??_GtUpdateCharactersRequest@nStoredProcedureArguments@@UAEPAXI@Z

// The implicit destructor, emitted with the vftable the constructor above stores.
// FUNCTION: STARFLEETOP 0x00553a70 ??1tUpdateCharactersRequest@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x00553aa5
tUpdateCharactersRequest::tUpdateCharactersRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2 )
	: tRequestWithResponse( replyAddress, param_2 )
{
}

namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x00553b0b
tUpdateCharactersRequest::tUpdateCharactersRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, const nDatabase::tDatabaseObject& object )
	: tRequestWithResponse( replyAddress, param_2 )
{
	nDatabase::tDatabaseObjectUpdate update( object );
	// MATCH-ONLY: push_back, called as the claim of its body (0x0054d279) declares it.
	((fn_0054d279_owner*)&m_18)->fn_0054d279( (int)&update );
}

};
