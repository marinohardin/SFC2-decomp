//	fn_004C9677.cpp: functions of the 0x004c9000 page.
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)

#include "unsorted/tPushToggle.h"

// HYPOTHESIS: a class that adds nothing to tPushToggle's 0x184 bytes, with vftables 0x007a42fc
// and 0x007a42f0; its constructor is inline in the factory, as in 0x004c9b6b.
class fn_004c9677_object : public tPushToggle
{
public:
	fn_004c9677_object() {}
	virtual ~fn_004c9677_object();
};

// HYPOTHESIS: the factory of that class.
// FUNCTION: STARFLEETOP 0x004c9677
fn_004c9677_object *fn_004c9677()
{
	return new fn_004c9677_object;
}

// FUNCTION: STARFLEETOP 0x004c96c2
void tValueBtn::vfunction42()
{
	tControl::vfunction42();
	field_144.fn_00685fc0( this );
}
