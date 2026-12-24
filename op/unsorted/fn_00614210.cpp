// Unit:      unsorted/fn_00614210.cpp
// Functions: 0x00614210 to 0x00614f10, 31 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_0060f640_str.h"

// HYPOTHESIS: the class is not known; its destructor destroys two strings, at +0x04 and +0x10.
class fn_00614270_owner
{
public:
	~fn_00614270_owner();

	int				field_00;
	fn_0060f640_str	field_04;
	fn_0060f640_str	field_10;
};

// FUNCTION: STARFLEETOP 0x00614270
fn_00614270_owner::~fn_00614270_owner()
{
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_00614510_owner
{
public:
	void fn_00614510(char a1);

	char	pad00[0x4];
	char	m_4;
};

// FUNCTION: STARFLEETOP 0x00614510
void fn_00614510_owner::fn_00614510(char a1)
{
	m_4 = a1;
}
