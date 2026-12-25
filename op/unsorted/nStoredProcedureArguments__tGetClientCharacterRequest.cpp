//	nStoredProcedureArguments__tGetClientCharacterRequest.cpp
//
// Unit:      unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.cpp
// Functions: 0x00553d3b to 0x00553e1e, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"

// MATCH-ONLY: declared only, so that the destructor is called out of line (0x0053d691).
template<> std::vector<nDatabase::tID>::~vector();

using namespace nStoredProcedureArguments;

// FUNCTION: STARFLEETOP 0x00553d3b
tGetClientCharacterRequest::tGetClientCharacterRequest()
{
}

// FUNCTION: STARFLEETOP 0x00553d61 ??_GtGetClientCharacterRequest@nStoredProcedureArguments@@UAEPAXI@Z

// The implicit destructor, emitted with the vftable the constructor above stores.
// FUNCTION: STARFLEETOP 0x00553d7d ??1tGetClientCharacterRequest@nStoredProcedureArguments@@UAE@XZ

namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x00553db2
tGetClientCharacterRequest::tGetClientCharacterRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, bool param_3 )
	: tRequestWithResponse( replyAddress, param_2 ), field_28( param_3 )
{
}

// FUNCTION: STARFLEETOP 0x00553e1e
tGetClientCharacterRequest::tGetClientCharacterRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, const nDatabase::tID& characterID, bool param_4 )
	: tRequestWithResponse( replyAddress, param_2 ), field_28( param_4 )
{
	field_18.push_back( characterID );
}

}
