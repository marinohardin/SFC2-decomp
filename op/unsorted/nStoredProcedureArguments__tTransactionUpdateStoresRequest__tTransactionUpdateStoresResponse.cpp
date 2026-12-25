// Unit:      unsorted/nStoredProcedureArguments__tTransactionUpdateStoresRequest__tTransactionUpdateStoresResponse.cpp
// Functions: 0x0055abb1 to 0x0055ac2b, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Meta/MetaDatabase/StoredProcedures/ShipProcedures/TransactionUpdateStoresRequest.h"
#include "unsorted/tShip.h"

// MATCH-ONLY: declared only, so that the destructor is called out of line (0x0048333e).
template<> std::vector<tShip>::~vector();
// MATCH-ONLY: the copy constructor is written out in the unit that holds its copy (0x00427bb2).
template<> std::vector<tShip>::vector( const std::vector<tShip>& _X );

// MATCH-ONLY: never called; with inlining off it makes VC6 emit the implicit destructor.
typedef nStoredProcedureArguments::tTransactionUpdateStoresRequest::tTransactionUpdateStoresResponse fn_0055abf6_Response;

#pragma inline_depth(0)
void fn_0055abf6_use( fn_0055abf6_Response* response )
{
	response->fn_0055abf6_Response::~fn_0055abf6_Response();
}
#pragma inline_depth()

namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x0055abb1
tTransactionUpdateStoresRequest::tTransactionUpdateStoresResponse::tTransactionUpdateStoresResponse()
	: tResponse( 0 )
{
}

}

// FUNCTION: STARFLEETOP 0x0055abda ??_GtTransactionUpdateStoresResponse@tTransactionUpdateStoresRequest@nStoredProcedureArguments@@UAEPAXI@Z

// The destructor is implicit: it stores no vtable pointer.
// FUNCTION: STARFLEETOP 0x0055abf6 ??1tTransactionUpdateStoresResponse@tTransactionUpdateStoresRequest@nStoredProcedureArguments@@UAE@XZ

namespace nStoredProcedureArguments
{

// HYPOTHESIS: the base takes one argument it does not use; the original hands it the request's
// address.
// FUNCTION: STARFLEETOP 0x0055ac2b
tTransactionUpdateStoresRequest::tTransactionUpdateStoresResponse::tTransactionUpdateStoresResponse( const tTransactionUpdateStoresRequest& request, const std::vector<tShip>& ships )
	: tResponse( reinterpret_cast<int32>( &request ) ),
	  m_10( ships )
{
}

}
