// Unit:      unsorted/fn_005E49E3.cpp
// Functions: 0x005e49e3 to 0x005e4a72, 7 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tHexPoint.h"

// HYPOTHESIS: the symbol table gives no class for this constructor; the four words' types are not
// known.
class fn_005e49e3_Object {
public:
	fn_005e49e3_Object();
	int m_00;
	int m_04;
	int m_08;
	int m_0c;
	tHexPoint m_10;
};

// FUNCTION: STARFLEETOP 0x005e49e3
fn_005e49e3_Object::fn_005e49e3_Object()
	: m_00(0), m_04(0), m_08(0), m_0c(0), m_10(0, 0)
{
}
