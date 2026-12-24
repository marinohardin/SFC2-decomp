// Unit:      unsorted/fn_0052BE16.cpp
// Functions: 0x0052be16 to 0x0052bf92, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>

// HYPOTHESIS: the class is not known; only the two strings its destructor destroys, at +0x04 and
// +0x18, are declared.
class fn_0052be16_owner
{
public:
	~fn_0052be16_owner();

	long		field_00;
	std::string	field_04;
	long		field_14;
	std::string	field_18;
};

// FUNCTION: STARFLEETOP 0x0052be16
fn_0052be16_owner::~fn_0052be16_owner()
{
}
