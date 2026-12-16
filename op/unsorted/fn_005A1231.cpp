//	unsorted/fn_005A1231.cpp
//
//	Functions of the page at 0x005a1000, original file unknown.

#include <map>

#include "unsorted/tShip.h"

// The destructor of a map's value, a key of 4 bytes and a tShip; the compiler generates it.
// HYPOTHESIS: the map is std::map<long, tShip>, whose operator[] is 0x005a1a01 (two
// temporaries to unwind, as that function has two funclets). The key type is not recovered.
// FUNCTION: STARFLEETOP 0x005a1abb ??1?$pair@$$CBJVtShip@@@std@@QAE@XZ

template class std::map<long, tShip>;
