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

// MATCH-ONLY: the original's destructor (0x0051d9b3) inlines tClientThread's empty destructor
// and only stores its vftable; here that call stays out of line until Tiger/tgthread.h defines
// it inline, so 0x0051d9b3 is not claimed yet.
// FUNCTION: STARFLEETOP 0x0051d997
tAICalculation::~tAICalculation()
{
}

// FUNCTION: STARFLEETOP 0x0051d9ba
void tAICalculation::fn_0051d9ba( long param_1 )
{
	field_20 = param_1;
	switch ( param_1 )
	{
		case 0:
			field_10 = g_007b0088;
			break;
		case 1:
			field_10 = g_007b008c;
			break;
		case 2:
			field_10 = g_007b0090;
			break;
		case 3:
			field_10 = g_007b0094;
			break;
	}
}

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

// FUNCTION: STARFLEETOP 0x0051d9f8
void tAICalculation::mUnknown_10( void )
{
	try
	{
		vfunction6();
		vfunction7();
	}
	catch ( ... )
	{
	}
	field_0e = true;
}

// FUNCTION: STARFLEETOP 0x0051da42
void tAICalculation::mUnknown_08( void )
{
	field_04 = true;
}
