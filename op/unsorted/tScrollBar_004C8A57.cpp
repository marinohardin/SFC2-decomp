// tScrollBar's members from 0x004c8a57 on: original source file unknown.

#include "unsorted/tScrollBar.h"
#include "unsorted/tScrollBarButton.h"
#include "unsorted/tEvtMgr.h"

// HYPOTHESIS: finds the object to scroll by a name (fn_004C7B45.cpp declares it with the button).
tObjBase *fn_004c7c18( fn_004c7b45_Object *button, unsigned char *target );

// HYPOTHESIS: sends the event to the object the bar scrolls, or to the event queue without one.
// FUNCTION: STARFLEETOP 0x004c8a57
void tScrollBar::fn_004c8a57( int part, int a )
{
	if ( !field_D4 && field_AC.mStrLen() )
	{
		if ( field_D8 > 0 )
		{
			field_D8--;
			field_D4 = fn_004c7c18( (fn_004c7b45_Object *)this, (unsigned char *)&field_AC );
		}
	}

	c_tListBox_Base_Event event;
	event.field_00 = 0xd;
	event.field_04 = 0;
	event.field_08 = 0;
	event.field_0C = field_48;
	event.field_10 = this;
	event.field_14 = part;
	event.field_18 = a;
	event.field_1C = field_D4;
	field_A0 = fn_00672870();
	if ( field_D4 )
		field_D4->vfunction31( &event );
	else
		g_00c69828.fn_006932f0( (fn_006932f0_Event *)&event );
}

// FUNCTION: STARFLEETOP 0x004c8afe
void tScrollBar::fn_004c8afe( tRect *rect )
{
	int width = field_72.mWidth() * 2;
	int height = field_72.mHeight() * 2;
	int margin = width > height ? width : height;
	*rect = field_34;
	// HYPOTHESIS: the SDK's inline tRect::mInset( -margin, -margin ), as in 0x004c8c6a.
	int deltaX = -margin;
	int deltaY = -margin;
	rect->left += (short)deltaX;  rect->right  -= (short)deltaX;
	rect->top  += (short)deltaY;  rect->bottom -= (short)deltaY;
}

// FUNCTION: STARFLEETOP 0x004c8b60
void tScrollBar::fn_004c8b60( int x, int y )
{
	int position;
	int top;
	tRect area;
	fn_004c8afe( &area );
	if ( !area.mPointInside( x, y ) )
	{
		position = field_6C;
		top = field_8E;
	}
	else
	{
		int track = field_34.mHeight() - field_72.mHeight();
		if ( track <= 0 )
			return;

		top = field_8E - field_96 + y;
		if ( top < field_34.top )
			top = field_34.top;
		else if ( top > field_34.top + track )
			top = field_34.top + track;

		double fraction = (double)( top - field_34.top ) / track;
		position = (int)( fraction * ( field_68 - field_64 ) + field_64 );
	}

	if ( position < field_64 )
		position = field_64;
	if ( position > field_68 )
		position = field_68;
	if ( position != field_98 )
	{
		field_98 = position;
		fn_004c8a57( 8, position );
	}
	if ( top != field_92 )
	{
		field_92 = top;
		fn_0045f4c2();
	}
}

// FUNCTION: STARFLEETOP 0x004c8c6a
void tScrollBar::fn_004c8c6a( int x, int y )
{
	int position;
	int left;
	// The drag goes on while the point stays within two thumb heights of the bar.
	int margin = field_72.mHeight() * 2;
	tRect area( field_34 );
	// HYPOTHESIS: the original calls the SDK's inline tRect::mInset( -margin, -margin ) here; the
	// shared tRect does not declare it yet, so its body is written out.
	int deltaX = -margin;
	int deltaY = -margin;
	area.left += (short)deltaX;  area.right  -= (short)deltaX;
	area.top  += (short)deltaY;  area.bottom -= (short)deltaY;
	if ( !area.mPointInside( x, y ) )
	{
		position = field_6C;
		left = field_8C;
	}
	else
	{
		int track = field_34.mWidth() - field_72.mWidth();
		if ( track <= 0 )
			return;

		left = field_8C - field_94 + x;
		if ( left < field_34.left )
			left = field_34.left;
		else if ( left > field_34.left + track )
			left = field_34.left + track;

		double fraction = (double)( left - field_34.left ) / track;
		position = (int)( fraction * ( field_68 - field_64 ) + field_64 );
	}

	if ( position < field_64 )
		position = field_64;
	if ( position > field_68 )
		position = field_68;
	if ( position != field_98 )
	{
		field_98 = position;
		fn_004c8a57( 8, position );
	}
	if ( left != field_90 )
	{
		field_90 = left;
		fn_0045f4c2();
	}
}

class tVisObject;
typedef tVisObject *(*fn_00683b30_factory)();
bool fn_00683b30( const char *name, fn_00683b30_factory factory );

tScrollBar* fn_004c8de0();
tScrollBarButton* fn_004c8e15();

// HYPOTHESIS: an object whose construction registers the scroll bar's two control factories once;
// its class's real name is not known. It has no destructor and stores nothing.
class fn_004c8da8_owner
{
public:
	fn_004c8da8_owner();	// 0x004c8da8
};

extern unsigned char g_00c81928;	// set once the two factories are registered

// FUNCTION: STARFLEETOP 0x004c8d9e
fn_004c8da8_owner g_009254a8;

// FUNCTION: STARFLEETOP 0x004c8da8
fn_004c8da8_owner::fn_004c8da8_owner()
{
	if ( !g_00c81928 )
	{
		g_00c81928 = 1;
		fn_00683b30( "scrollbar", (fn_00683b30_factory)fn_004c8de0 );
		fn_00683b30( "scrollbarbutton", (fn_00683b30_factory)fn_004c8e15 );
	}
}

// HYPOTHESIS: the factory of tScrollBar (the object is 0xdc bytes).
// FUNCTION: STARFLEETOP 0x004c8de0
tScrollBar* fn_004c8de0()
{
	return new tScrollBar;
}

// HYPOTHESIS: the factory of tScrollBarButton (the object is 0x190 bytes).
// FUNCTION: STARFLEETOP 0x004c8e15
tScrollBarButton* fn_004c8e15()
{
	return new tScrollBarButton;
}
