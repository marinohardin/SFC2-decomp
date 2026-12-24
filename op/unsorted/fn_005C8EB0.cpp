// Unit:      unsorted/fn_005C8EB0.cpp
// Functions: 0x005c8eb0 to 0x005c8eb0, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>

#include "Meta/MetaDatabase/StoredProcedures/ShipProcedures/SellShipRequest.h"
#include "unsorted/c_00546027.h"

// The library's operator+ of two strings is defined and claimed in unsorted/fn_00461000.cpp.
namespace std
{
template<> string __cdecl operator+( const string& _L, const string& _R );
}

// HYPOTHESIS: an object with strings at +0xc and +0x1c; the two getters are folded with other
// classes' and are called by the names they are claimed with.
class fn_005c8eb0_owner
{
public:
	std::string fn_005c8eb0();
};

// FUNCTION: STARFLEETOP 0x005c8eb0
std::string fn_005c8eb0_owner::fn_005c8eb0()
{
	return *reinterpret_cast<const std::string*>( reinterpret_cast<c_00427db2*>( this )->fn_0055e60f() )
		+ reinterpret_cast<const std::string&>( reinterpret_cast<const nStoredProcedureArguments::tSellShipRequest*>( this )->fn_0055e613() );
}
