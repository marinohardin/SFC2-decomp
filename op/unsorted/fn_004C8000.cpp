// tScrollBar's members from 0x004c8a57 on: original source file unknown.

#include "unsorted/tScrollBar.h"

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
