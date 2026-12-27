// Unit:      unsorted/fn_006D9000.cpp
// Functions: 0x006d96e0 to 0x006d9e60, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_006ed560_object.h"

// HYPOTHESIS: a counted pointer that starts empty; only its destructor makes the frame.
class fn_006d9a90_ref
{
public:
	fn_006d9a90_ref() : m00( 0 ) {}
	~fn_006d9a90_ref();

	void* m00;
};

// HYPOTHESIS: an object with two of the keyed objects; its name and the members' are unknown.
class fn_006d9a90_object
{
public:
	fn_006d9a90_object();
	void fn_006d9b10();

	fn_006d9a90_ref field_00;
	char m_04[ 0x4 ];
	fn_006ed560_object field_08;
	fn_006ed560_object field_10bc;
	char m_2170;
	bool field_2171;
	fn_006d9a90_ref field_2174;
	fn_006d9a90_ref field_2178;
};

// FUNCTION: STARFLEETOP 0x006d9a90
fn_006d9a90_object::fn_006d9a90_object()
{
	fn_006d9b10();
	field_2171 = true;
}
