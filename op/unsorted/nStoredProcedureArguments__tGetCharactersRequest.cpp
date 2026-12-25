//	nStoredProcedureArguments__tGetCharactersRequest.cpp
//
// Unit:      unsorted/nStoredProcedureArguments__tGetCharactersRequest.cpp
// Functions: 0x00553757 to 0x005538bb, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"

// MATCH-ONLY: declared only, so that the destructor is called out of line (0x0053d691).
template<> std::vector<nDatabase::tID>::~vector();

using namespace nStoredProcedureArguments;

// FUNCTION: STARFLEETOP 0x00553757
tGetCharactersRequest::tGetCharactersRequest()
	: field_28( false )
{
}

// FUNCTION: STARFLEETOP 0x00553780 ??_GtGetCharactersRequest@nStoredProcedureArguments@@UAEPAXI@Z

// The implicit destructor, emitted with the vftable the constructor above stores.
// FUNCTION: STARFLEETOP 0x0055379c ??1tGetCharactersRequest@nStoredProcedureArguments@@UAE@XZ

namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x005537d1
tGetCharactersRequest::tGetCharactersRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, bool param_3 )
	: tRequestWithResponse( replyAddress, param_2 ), field_28( param_3 )
{
}

// FUNCTION: STARFLEETOP 0x0055383d
tGetCharactersRequest::tGetCharactersRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, const nDatabase::tID& characterID, bool param_4 )
	: tRequestWithResponse( replyAddress, param_2 ), field_28( param_4 )
{
	field_18.push_back( characterID );
}

// FUNCTION: STARFLEETOP 0x005538bb
tGetCharactersRequest::tGetCharactersRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, const std::vector<nDatabase::tID>& characterIDs, bool param_4 )
	: tRequestWithResponse( replyAddress, param_2 ), field_18( characterIDs ), field_28( param_4 )
{
}

}
