// Unit:      unsorted/tAICalculation.cpp
// Functions: 0x0051d997 to 0x0051da42, 9 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/tAICalculation.h"
// HYPOTHESIS: the class of 0x0051d9ef is not known (no symbol, no vtable slot, no recorded
// caller); only the byte at +0x0d that it sets is declared, taken to be a flag.
// HYPOTHESIS: 0x0051d9f4, the getter that follows it, belongs to the same class and reads a
// second flag at +0x0e.
struct fn_0051d9ef_Object
{
	char m00[ 0x0d ];
	bool m0d;
	bool m0e;
	void fn_0051d9ef();
	bool fn_0051d9f4();
};

// FUNCTION: STARFLEETOP 0x0051d9ef
void fn_0051d9ef_Object::fn_0051d9ef()
{
	m0d = true;
}

// FUNCTION: STARFLEETOP 0x0051d9f4
bool fn_0051d9ef_Object::fn_0051d9f4()
{
	return m0e;
}
