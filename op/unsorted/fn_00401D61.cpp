// Unit:      unsorted/fn_00401D61.cpp
// Functions: 0x00401d61 to 0x00401ff6, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>

// The default constructor closure of std::string: VC6 generates it, with no source line, and
// hands it to the vector constructor iterator for an array of strings.
// FUNCTION: STARFLEETOP 0x00401fe6 ??_F?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEXXZ

// MATCH-ONLY: never called; it makes VC6 emit 0x00401fe6, which nothing else in this unit
// uses yet.
std::string* fn_00401fe6_emitter()
{
	return new std::string[4];
}
