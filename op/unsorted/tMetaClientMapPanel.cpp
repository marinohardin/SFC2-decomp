// Unit:      unsorted/tMetaClientMapPanel.cpp
// Functions: 0x005e5041 to 0x005e57b2, 17 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tMetaClientMapPanel.h"

// HYPOTHESIS: 0x005e505d is the destructor of a class whose only member with a destructor is a
// tHexPoint at +0x10; the class is not identified.
class fn_005e505d_class
{
public:
	~fn_005e505d_class();
	unsigned char field_0[ 0x10 ];
	tHexPoint field_10;
};

// MATCH-ONLY: the original most likely let the compiler generate this destructor; it is written
// out so that the claim has a line of its own.
// FUNCTION: STARFLEETOP 0x005e505d
fn_005e505d_class::~fn_005e505d_class()
{
}
