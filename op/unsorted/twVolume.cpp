// Unit:      unsorted/twVolume.cpp
// Functions: 0x006141b0 to 0x006141b0, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_0060f640_str.h"

// HYPOTHESIS: a class with three of the short strings; the symbol table calls it twVolume, a name
// another class in Tiger/tFSSession.h has. The other members are not recovered.
class fn_006141b0_class
{
public:
	~fn_006141b0_class();

	char			m00[0x04];
	fn_0060f640_str	m04;
	fn_0060f640_str	m10;
	char			m1c[0x28 - 0x1c];
	fn_0060f640_str	m28;
};

// FUNCTION: STARFLEETOP 0x006141b0
fn_006141b0_class::~fn_006141b0_class()
{
}
