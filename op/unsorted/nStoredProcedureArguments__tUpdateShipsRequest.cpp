//	nStoredProcedureArguments__tUpdateShipsRequest.cpp
//
// Unit:      unsorted/nStoredProcedureArguments__tUpdateShipsRequest.cpp
// Functions: 0x0055c741 to 0x0055c830, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>

#include "unsorted/nStoredProcedureArguments__tUpdateShipsRequest.h"
#include "unsorted/nSwitch__tAddress.h"

// MATCH-ONLY: declared only, so that the destructor is called out of line (0x0054d244).
template<> std::vector<nDatabase::tDatabaseObjectUpdate>::~vector();

using namespace nStoredProcedureArguments;

// FUNCTION: STARFLEETOP 0x0055c741
tUpdateShipsRequest::tUpdateShipsRequest()
{
}

// FUNCTION: STARFLEETOP 0x0055c767 ??_GtUpdateShipsRequest@nStoredProcedureArguments@@UAEPAXI@Z

// The implicit destructor, emitted with the vftable the constructor above stores.
// FUNCTION: STARFLEETOP 0x0055c783 ??1tUpdateShipsRequest@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x0055c7b8
tUpdateShipsRequest::tUpdateShipsRequest( const std::vector<nDatabase::tDatabaseObjectUpdate>& updates, tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_3 )
	: tRequestWithResponse( replyAddress, param_3 )
{
	fn_0055c896( updates );
}

// FUNCTION: STARFLEETOP 0x0055c830
tUpdateShipsRequest::tUpdateShipsRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2 )
	: tRequestWithResponse( replyAddress, param_2 )
{
}
