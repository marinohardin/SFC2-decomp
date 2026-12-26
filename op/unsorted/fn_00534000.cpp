// Unit:      unsorted/fn_00534000.cpp
// Functions: 0x00534040 to 0x00534040, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// The tree's _Insert (0x00534040) is in this header.
#include "unsorted/fn_00534040_insert.h"

// MATCH-ONLY: never read; the address taken makes VC6 emit the member above out of line. The class
// is only there to reach the protected member.
struct fn_00534040_use : public fn_00533e61_tree
{
	typedef iterator (fn_00533e61_tree::*tInsert)( _Nodeptr, _Nodeptr, const value_type& );
	static tInsert g_fn_00534040;
};
fn_00534040_use::tInsert fn_00534040_use::g_fn_00534040 = &fn_00534040_use::_Insert;
