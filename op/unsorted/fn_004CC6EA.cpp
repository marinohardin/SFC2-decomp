// Unit:      unsorted/fn_004CC6EA.cpp
// Functions: 0x004cc6ea to 0x004ccb97, 10 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/tSFCStatic.h"

#include "unsorted/tSFCPushBtn.h"
#include "unsorted/tHKButton.h"
#include "unsorted/tHKEntry.h"

// 0x004cc7fa (ret 4) is the vector deleting destructor of the array the member holds: elements of
// 0x1c bytes, each ended by 0x004ce434. The element class is not known; it is declared only to make
// the call.
class fn_004cc7fa_Element
{
public:
	void *fn_004cc7fa( unsigned int flags );
};

// FUNCTION: STARFLEETOP 0x004cc845
fn_004cc845_Member::~fn_004cc845_Member()
{
	if ( m_field0 )
	{
		((fn_004cc7fa_Element *)m_field0)->fn_004cc7fa( 3 );
		m_field0 = 0;
	}
	m_field4 = 0;
}

// HYPOTHESIS: a factory for tSFCPushBtn; the symbol table gives it no name.
// FUNCTION: STARFLEETOP 0x004ccb2d
tSFCPushBtn *fn_004ccb2d()
{
	return new tSFCPushBtn;
}

// HYPOTHESIS: a free function that makes a tSFCStatic; the type it returns is a guess (no
// caller's use of the result has been read).
// FUNCTION: STARFLEETOP 0x004ccb62
tSFCStatic *fn_004ccb62()
{
	return new tSFCStatic;
}

// Moves the mark from the last entry to the one whose centre lies inside this button.
// FUNCTION: STARFLEETOP 0x004ccb97
void tHKButton::vfunction43( tPoint pt )
{
	if ( g_00925540 )
	{
		tHKEntry *last = g_00925540;
		last->field_bc = false;
		last->fn_0045f4c2();
	}
	if ( field_178 == 0 && field_0C )
	{
		for ( tObjBase *child = field_0C->field_24; child && field_178 == 0; child = child->field_04 )
		{
			tHKEntry *entry = dynamic_cast<tHKEntry *>( child );
			if ( entry )
			{
				int y = ( entry->field_34.bottom + entry->field_34.top ) / 2;
				int x = ( entry->field_34.right + entry->field_34.left ) / 2;
				if ( field_34.top < y && field_34.bottom > y && field_34.left < x && field_34.right > x )
					field_178 = entry;
			}
		}
	}
	tHKEntry *marked = field_178;
	if ( marked )
	{
		marked->field_bc = true;
		marked->fn_0045f4c2();
	}
	g_00925540 = field_178;
	tPushBtnBase::vfunction43( pt );
}
