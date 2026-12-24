// Unit:      unsorted/fn_005E1CFB.cpp
// Functions: 0x005e1cfb to 0x005e1df2, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_005e1cfb_owner.h"







// FUNCTION: STARFLEETOP 0x005e1cfb
fn_005e1cfb_owner * fn_005e1cfb_owner::fn_005e1cfb(int a1)
{
	fn_005e1d0d(a1);
	return this;
}

// FUNCTION: STARFLEETOP 0x005e1d0d
int fn_005e1cfb_owner::fn_005e1d0d(int a1)
{
	const fn_005e1cfb_owner& other = *(const fn_005e1cfb_owner*)a1;
	field_04 = other.field_04;
	field_14 = other.field_14;
	field_28 = other.field_28;
	field_2c = other.field_2c;
	field_34 = other.field_34;
	return (int)( field_30 = new tWinClock );
}

// FUNCTION: STARFLEETOP 0x005e1d92
int fn_005e1cfb_owner::fn_005e1d92()
{
	if( !field_28 )
		return 0;
	unsigned long now = field_30->GetCurrentSystemTime();
	if( now - field_2c > field_34 )
	{
		tOscillatingAnimationIterator* iterator = &field_14;
		iterator->fn_005e1eb6();
		field_2c = now;
	}
	return fn_005e1df2();
}

// FUNCTION: STARFLEETOP 0x005e1dc8
void fn_005e1cfb_owner::fn_005e1dc8()
{
	field_14.fn_005e1e97( field_04.size() - 1, 0, 0 );
	field_28 = true;
}
