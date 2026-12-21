// tMouseOverBtn.cpp

#include "unsorted/tMouseOverBtn.h"

// HYPOTHESIS: the global object at 0x00c690d0; 0x00673ae0 takes the object the mouse is over,
// or 0 when it leaves.
class c_tMouseOverBtn_00673ae0_Owner
{
public:
	void fn_00673ae0( tObjBase *object );
};
extern c_tMouseOverBtn_00673ae0_Owner *g_00c690d0;

// FUNCTION: STARFLEETOP 0x004c9bf9
bool tMouseOverBtn::vfunction31( c_tListBox_Base_Event *event )
{
	if ( !vfunction14() || !( field_40 & 1 ) )
		return tControl::vfunction31( event );

	int x = event->field_04;
	int y = event->field_08;
	bool inside = vfunction36( x, y );
	if ( inside )
	{
		if ( !( field_e0 & 4 ) )
		{
			if ( g_00c690d0 )
				g_00c690d0->fn_00673ae0( this );
			field_e0 |= 4;
			vfunction47();
		}
	}
	else if ( ( field_e0 & 4 ) && g_00c690d0 )
	{
		g_00c690d0->fn_00673ae0( 0 );
	}
	return inside;
}

// MATCH-ONLY: Only the two vftable stores and the base destructor remain.
// FUNCTION: STARFLEETOP 0x004c9cd1
// FUNCTION: STARFLEETOP 0x004c9ced
tMouseOverBtn::~tMouseOverBtn()
{
}
