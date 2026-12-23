// Unit:      unsorted/fn_0054B3B5.cpp
// Functions: 0x0054b3b5 to 0x0054b3b5, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
// The vector is in unsorted/fn_0054b3b5_Vec.h; empty lines keep the line numbers.
#include "unsorted/fn_0054b3b5_Vec.h"
















// FUNCTION: STARFLEETOP 0x0054b3b5
void fn_0054b3b5_Vec::fn_0054b3b5()
{
	fn_0054b3b5_Elem* last = m8;
	for (fn_0054b3b5_Elem* it = m4; it != last; ++it)
		it->~fn_0054b3b5_Elem();
	operator delete(m4);
	m4 = 0;
	m8 = 0;
	mc = 0;
}
