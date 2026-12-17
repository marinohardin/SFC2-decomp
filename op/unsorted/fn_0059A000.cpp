// Unit:      unsorted/fn_0059A000.cpp
// Functions: 0x0059a137 to 0x0059a416, 14 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <new>
#include "Common/Thread/Optex.h"

// HYPOTHESIS: the class is not named by the exe; only its first member, an unsigned value, is known.
class fn_0059a172_Object
{
public:
	bool fn_0059a172(unsigned long value) const;

	unsigned long m_00;
};

// HYPOTHESIS: the class is not named by the exe; an optex at +0x04, outliving the call to 0x0059a416.
class fn_0059a25d_Object
{
public:
	~fn_0059a25d_Object();
	void fn_0059a416();

	long m_00;
	tOptex m_04;
};

// FUNCTION: STARFLEETOP 0x0059a172
bool fn_0059a172_Object::fn_0059a172(unsigned long value) const
{
	bool below = m_00 < value;
	return below;
}

// HYPOTHESIS: the original stores no try state before ~tOptex, so it saw that destructor as throw().
// FUNCTION: STARFLEETOP 0x0059a25d
fn_0059a25d_Object::~fn_0059a25d_Object()
{
	fn_0059a416();
}

// HYPOTHESIS: the library allocator construct() instantiation for an element type whose copy constructor is at 0x0059a3cf.
struct fn_0059a3cf_elem
{
	fn_0059a3cf_elem(const fn_0059a3cf_elem&);
};

// FUNCTION: STARFLEETOP 0x0059a3a2
void fn_0059a3a2(fn_0059a3cf_elem* _P, const fn_0059a3cf_elem& _V)
{
	new ((void*)_P) fn_0059a3cf_elem(_V);
}
