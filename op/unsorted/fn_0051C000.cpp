// Unit:      unsorted/fn_0051C000.cpp
// Functions: 0x0051c5d1 to 0x0051cfa8, 17 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>

// The library vector's range assign, the game's copy; it calls the vector's range erase (0x0051cf20)
// and range insert (0x0051cc8b).
// FUNCTION: STARFLEETOP 0x0051cb7d ?assign@?$vector@PAXV?$allocator@PAX@std@@@std@@QAEXPBQAX0@Z

// MATCH-ONLY: never called; it makes VC6 emit the library's body, which nothing else in this unit
// calls.
void (std::vector<void*>::*g_fn_0051cb7d)(void* const*, void* const*) = &std::vector<void*>::assign;
