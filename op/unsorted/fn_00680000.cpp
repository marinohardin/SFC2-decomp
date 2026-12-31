// Unit:      unsorted/fn_00680000.cpp
// Functions: 0x00680100 to 0x00680120, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define XTREE_OUT_OF_LINE_ERASE_NODES	// MATCH-ONLY: the map's _Erase is 0x00682e90, claimed in unsorted/fn_00682000.cpp
#include <map>

// MATCH-ONLY: the constructor is 0x00682b80, claimed in unsorted/fn_00682000.cpp.
template<> std::map<char, long>::map( const std::less<char>& _Pred, const std::allocator<long>& _Al );

// HYPOTHESIS: a map at 0x00c692d8; its name is not known, its type is that of the constructor 0x00682b80.
// FUNCTION: STARFLEETOP 0x00680120
// FUNCTION: STARFLEETOP 0x00680100
std::map<char, long> g_00c692d8;
