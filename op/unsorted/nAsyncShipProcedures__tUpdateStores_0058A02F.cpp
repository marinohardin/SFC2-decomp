// Unit:      unsorted/nAsyncShipProcedures__tUpdateStores_0058A02F.cpp
// Functions: 0x0058a02f to 0x0058a0b9, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <map>
#include <string>

#include "unsorted/nAsyncShipProcedures__tUpdateStores.h"
#include "Switch/Switch.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/tShip.h"

// MATCH-ONLY: declared only, so that the destructor is called out of line (0x0048333e).
template<> std::vector<tShip>::~vector();

namespace nAsyncShipProcedures
{

// HYPOTHESIS: ends the procedure and answers the request with an empty response.
// FUNCTION: STARFLEETOP 0x0058a02f
void tUpdateStores::fn_0058a02f()
{
	vfunction3();

	nStoredProcedureArguments::tTransactionUpdateStoresRequest::tTransactionUpdateStoresResponse response;
	field_1c->fn_00714020( field_4c.vfunction8().Get(), field_4c.vfunction9(), &response );
}

}

// HYPOTHESIS: a std::map<std::string, float>, from the _Init it calls (0x00485818).
typedef std::map<std::string, float>::_Imp fn_0058a0b9_tree;
template<> void fn_0058a0b9_tree::_Init();	// unsorted/fn_00485000.cpp

// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0058a0b9
template<> fn_0058a0b9_tree::_Tree( const std::less<std::string>& _Parg, bool _Marg, const std::allocator<float>& _Al )
	: allocator( _Al ), key_compare( _Parg ), _Multi( _Marg )
{
	_Init();
}

// MATCH-ONLY: never called; makes VC6 emit the constructor above out of line, and only that one of
// the tree's members.
#pragma inline_depth(0)
fn_0058a0b9_tree* fn_0058a0b9_use()
{
	return new fn_0058a0b9_tree( std::less<std::string>(), false, std::allocator<float>() );
}
#pragma inline_depth()
