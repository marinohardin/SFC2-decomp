// Unit:      unsorted/fn_005E1CFB.cpp
// Functions: 0x005e1cfb to 0x005e1df2, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_005e1cfb_owner.h"
#include "unsorted/tMetaClientMapPanel.h"

class fn_00534461_entry;
// MATCH-ONLY: defined in unsorted/fn_0053434B.cpp (0x00534e70).
template<> void std::vector< fn_00534461_entry* >::push_back( fn_00534461_entry* const& _X );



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

// HYPOTHESIS: the body matches a push_back of a pointer vector, so the member at +4 takes it.
// FUNCTION: STARFLEETOP 0x005e1d82
void fn_005e1cfb_owner::fn_005e1d82(long value)
{
	((std::vector< fn_00534461_entry* >*)&field_04)->push_back((fn_00534461_entry* const&)value);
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

// MATCH-ONLY: the cast reaches the iterator's getter under the name it is claimed with.
// FUNCTION: STARFLEETOP 0x005e1df2
int fn_005e1cfb_owner::fn_005e1df2()
{
	return field_04[ ( (tMetaClientMapQueue*)&field_14 )->fn_0055f269() ];
}
