// Unit:      unsorted/fn_00604930.cpp
// Functions: 0x00604930 to 0x00604e08, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>

// HYPOTHESIS: two strings at +0x04 and +0x14; the first four bytes are not destroyed.
class fn_00604930_object
{
public:
	~fn_00604930_object();

	long m00;
	std::string m04;
	std::string m14;
};

// FUNCTION: STARFLEETOP 0x00604930
fn_00604930_object::~fn_00604930_object()
{
}
