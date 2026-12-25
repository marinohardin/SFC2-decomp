#include "unsorted/tSlider.h"

// FUNCTION: STARFLEETOP 0x00687ba0
tSlider::tSlider()
{
	field_114 = field_118 = field_11C = 0;
}

// FUNCTION: STARFLEETOP 0x00687ea0
void tSlider::vfunction49()
{
	int minimum = field_118;
	int range = field_11C - minimum;
	tVisObject *child = field_24;
	if ( child != 0 && range != 0 )
	{
		short x = child->field_3C.x;
		short y = child->field_3C.y;
		tRect rect = child->field_04->field_34;
		if ( field_120 )
		{
			int width = rect.right - rect.left;
			int offset = field_114 - minimum;
			x = (short)(offset * (width >= 0 ? width : 0) / range + rect.left);
		}
		else
		{
			int height = rect.bottom - rect.top;
			int offset = field_114 - minimum;
			y = (short)(offset * (height >= 0 ? height : 0) / range + rect.top);
		}
		child->vfunction7( x, y );
	}
}

// FUNCTION: STARFLEETOP 0x00687f80
void tSlider::vfunction51( int value )
{
	if ( value < field_118 )
		value = field_118;
	if ( value > field_11C )
		value = field_11C;
	if ( value != field_114 )
	{
		field_114 = value;
		vfunction49();
	}
}

// FUNCTION: STARFLEETOP 0x00688020
void tSlider::vfunction56( int value )
{
	if ( value < field_118 )
		value = field_118;
	if ( value != field_11C )
	{
		field_11C = value;
		if ( field_114 > value )
			vfunction51( value );
		vfunction49();
	}
}

// FUNCTION: STARFLEETOP 0x00688070
void tSlider::vfunction55( int value )
{
	if ( value > field_11C )
		value = field_11C;
	if ( value != field_118 )
	{
		field_118 = value;
		if ( field_114 < value )
			vfunction51( value );
		vfunction49();
	}
}

// FUNCTION: STARFLEETOP 0x006880c0
void tSlider::vfunction50()
{
	tVisObject *child = field_24;
	if ( child != 0 )
	{
		tRect rect = child->field_04->field_34;
		int start, position, length;
		if ( field_120 )
		{
			start = rect.left;
			length = rect.mWidth();
			position = child->field_3C.x;
		}
		else
		{
			start = rect.top;
			length = rect.mHeight();
			position = child->field_3C.y;
		}
		if ( length != 0 )
			vfunction21( field_118 + (position - start) * (field_11C - field_118) / length );
		else
			vfunction21( field_118 );
	}
}
