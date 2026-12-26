// Unit:      unsorted/fn_005FDB0F.cpp
// Functions: 0x005fdb0f to 0x005fdd82, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>

#include "unsorted/tShip.h"
#include "unsorted/fn_004859f4_tree.h"
#include "unsorted/fn_00485d7f_tree.h"
#define SUPPLY_DOCK_INFO_ASSIGN
#include "unsorted/tSupplyDockInfo.h"

template<> std::vector<tShip>& std::vector<tShip>::operator=( const std::vector<tShip>& _X );

// HYPOTHESIS: the compiler's implicit assignment of tSupplyDockInfo; its members' calls fit no
// other class.
// FUNCTION: STARFLEETOP 0x005fdd82 ??4tSupplyDockInfo@@QAEAAV0@ABV0@@Z

// MATCH-ONLY: never called; taking the address makes the compiler emit the assignment above.
typedef tSupplyDockInfo& (tSupplyDockInfo::*fn_005fdd82_assign)( const tSupplyDockInfo& );
fn_005fdd82_assign fn_005fdd82_use()
{
	return &tSupplyDockInfo::operator=;
}
