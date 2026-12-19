// Placeholder written by tools/units.py. Delete this block when the unit's first
// function lands; the generator never touches a file with content.
// Unit:      unsorted/fn_00555541.cpp
// Functions: 0x00555541 to 0x00555575, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>
#include "unsorted/fn_0042b0fd_owner.h"

// HYPOTHESIS: the container at +0x18 under the member that assigns it whole (0x0053e0e7).
class fn_00555541_part
{
public:
	void fn_0053e0e7( const std::vector< nDatabase::tID > &other );
};

// HYPOTHESIS: the owner is unknown; it holds a container of tIDs at +0x18.
class fn_00555541_owner
{
public:
	void fn_00555541( std::vector< nDatabase::tID > param_1 );
	void fn_00555575( const nDatabase::tID *first, const nDatabase::tID *last );

	char				pad00[0x18];
	fn_0042b0fd_owner	m_18;
};

// FUNCTION: STARFLEETOP 0x00555541
void fn_00555541_owner::fn_00555541( std::vector< nDatabase::tID > param_1 )
{
	( (fn_00555541_part *)&m_18 )->fn_0053e0e7( param_1 );
}

// FUNCTION: STARFLEETOP 0x00555575
void fn_00555541_owner::fn_00555575( const nDatabase::tID *first, const nDatabase::tID *last )
{
	m_18.fn_0053f46d( first, last );
}
