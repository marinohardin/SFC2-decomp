#include "unsorted/tControl.h"
#include "unsorted/tDisableToggle.h"
#include "unsorted/tActionBase.h"

// FUNCTION: STARFLEETOP 0x004c93a4
// FUNCTION: STARFLEETOP 0x004c93c0
tDisableToggle::~tDisableToggle()
{
}

// FUNCTION: STARFLEETOP 0x004c9510
void tDisableToggle::vfunction8( const tRect *area )
{
	tValueBtn::vfunction8( area );
	// MATCH-ONLY: the cast, as in tPushToggle.
	if ( field_1e0 )
		field_1e4.fn_004cca05( field_14, area, &field_34, 0 );
	else
		field_1e4.fn_004cca05( field_14, area, &field_34, ((tControl *)(tVisObject *)this)->field_70 );
}

// FUNCTION: STARFLEETOP 0x004c9546
void tDisableToggle::vfunction49( const char *text )
{
	if ( text )
	{
		field_1b8 = text;
		field_1e0 = 1;
		field_1e4.fn_004cc96a( 0, 8, &field_1b8 );
	}
	else
	{
		// HYPOTHESIS: 0x004cc845 is the member's destructor, called here to reset it.
		field_1e4.~fn_004cc845_Member();
		field_1e0 = 0;
	}
}

// FUNCTION: STARFLEETOP 0x004c9592
void tDisableToggle::vfunction48( const tString &text )
{
	field_1b8 = text;
	field_1e0 = 1;
	field_1e4.fn_004cc96a( 0, 8, &field_1b8 );
}
// FUNCTION: STARFLEETOP 0x004c963b
void tDisableToggle::vfunction43( tPoint pt )
{
	// MATCH-ONLY: the cast, as in vfunction8.
	((tControl *)(tVisObject *)this)->field_70 = -((tControl *)(tVisObject *)this)->field_70;
	tValueBtn::vfunction43( pt );
	// The notifier is a tActionBase: its slot 1 takes the sender and a code.
	if ( field_0x4 )
		((tActionBase *)field_0x4)->vfunction2( this, 1 );
}
