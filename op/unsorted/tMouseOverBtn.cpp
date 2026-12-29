// tMouseOverBtn.cpp

#include "unsorted/tMouseOverBtn.h"

#include "unsorted/c_tMouseOverBtn_00673ae0_Owner.h"






extern c_tMouseOverBtn_00673ae0_Owner *g_00c690d0;

#include "unsorted/tActionBase.h"
#include "unsorted/tUIActionBase.h"

// FUNCTION: STARFLEETOP 0x004c9bb6
void tMouseOverBtn::vfunction47()
{
	tPushBtnBase::vfunction47();

	tNotifier *action = field_0x4;
	if ( dynamic_cast< tUIActionBase * >( action ) == 0 )
	{
		// The button's tActionUser part, reached as tPushBtnBase::vfunction43 (0x00686640) does.
		tActionUser *user = (tActionUser *)( (unsigned char *)this + 0x110 );
		tNotifier *target = user->field_0x4;
		if ( target != 0 )
			( (tActionBase *)target )->vfunction2( user, 2 );
	}
}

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

// HYPOTHESIS: the factory of the class, as 0x004c9b6b is its neighbour's.
// FUNCTION: STARFLEETOP 0x004c9c86
tMouseOverBtn *fn_004c9c86()
{
	return new tMouseOverBtn;
}

// MATCH-ONLY: Only the two vftable stores and the base destructor remain.
// FUNCTION: STARFLEETOP 0x004c9cd1
// FUNCTION: STARFLEETOP 0x004c9ced
tMouseOverBtn::~tMouseOverBtn()
{
}

// The adjustor thunk of the deleting destructor, in another base's vftable.
// FUNCTION: STARFLEETOP 0x004cad5f ??_EtMouseOverBtn@@WBBA@AEPAXI@Z
