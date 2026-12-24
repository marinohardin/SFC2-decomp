// Unit:      unsorted/fn_00568538.cpp
// Functions: 0x00568538 to 0x00568563, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>
#include "Common/Database/DatabaseID.h"

// HYPOTHESIS: the object KillShips hands its response to (nAsyncDatabaseProcedure's
// tObject_00568538); it has the response's layout, and this is its copy assignment.
class fn_00568538_object
{
public:
	fn_00568538_object& operator=( const fn_00568538_object& other );

	char							fField00[4];
	int								fField04;
	char							fField08;
	int								fField0c;
	std::vector< nDatabase::tID >	fField10;
};

// FUNCTION: STARFLEETOP 0x00568538
fn_00568538_object& fn_00568538_object::operator=( const fn_00568538_object& other )
{
	fField04 = other.fField04;
	fField08 = other.fField08;
	fField0c = other.fField0c;
	fField10 = other.fField10;
	return *this;
}
