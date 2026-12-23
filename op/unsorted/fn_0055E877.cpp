// Unit:      unsorted/fn_0055E877.cpp
// Functions: 0x0055e877 to 0x0055e89a, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include <vector>

#include "unsorted/tShip.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"

// MATCH-ONLY: the vector's copy constructor is the library's, written out in the unit that holds
// its copy (0x00427bb2); declared here so that it is called, not inlined.
template<>
std::vector< tShip >::vector( const std::vector< tShip >& _X );

// HYPOTHESIS: a class with a ship vector at +0x2c and a dword at +0x3c, which
// its getters return; its name and the fields' types are not recovered.
class fn_0055e87b_owner {
public:
	std::vector< tShip > fn_0055e87b();
	long& fn_0055e89a();
	char fn_0055e87b_pad0[0x2c];
	std::vector< tShip > fValue2c;
	long fValue3c;
};

// FUNCTION: STARFLEETOP 0x0055e87b
std::vector< tShip > fn_0055e87b_owner::fn_0055e87b()
{
	return fValue2c;
}

using namespace nStoredProcedureArguments;

// FUNCTION: STARFLEETOP 0x0055e896
bool tGetCharactersRequest::fn_0055e896() const
{
	return field_28;
}

// FUNCTION: STARFLEETOP 0x0055e89a
long& fn_0055e87b_owner::fn_0055e89a()
{
	return fValue3c;
}
