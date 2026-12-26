// Unit:      unsorted/fn_00532000.cpp
// Functions: 0x005320ae to 0x005320b3, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <set>

#include "unsorted/fn_0052a30b_elem.h"

// The tree's destructor is claimed in unsorted/fn_0052A000.cpp (0x0052a30b).
template<> std::_Tree<fn_0052a30b_elem, fn_0052a30b_elem, std::set<fn_0052a30b_elem>::_Kfn, std::less<fn_0052a30b_elem>, std::allocator<fn_0052a30b_elem> >::~_Tree();

// HYPOTHESIS: the set's compiler-made destructor, a jump to the tree's.
// FUNCTION: STARFLEETOP 0x005320ae ??1?$set@Vfn_0052a30b_elem@@U?$less@Vfn_0052a30b_elem@@@std@@V?$allocator@Vfn_0052a30b_elem@@@3@@std@@QAE@XZ

// MATCH-ONLY: deleting an array takes the destructor's address, so VC6 emits it out of line.
void fn_emit_005320ae( std::set<fn_0052a30b_elem>* a ) { delete[] a; }
