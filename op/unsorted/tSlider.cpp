#include "unsorted/tSlider.h"

// FUNCTION: STARFLEETOP 0x00687ba0
tSlider::tSlider()
{
	field_114 = field_118 = field_11C = 0;
}

// FUNCTION: STARFLEETOP 0x00687ea0
void tSlider::vfunction49()
{
	int range = field_11C - field_118;
	tVisObject *child = field_24;
	if ( child != 0 && range != 0 )
	{
		tRect rect = child->field_04->field_34;
		tPoint pt = child->field_3C;
		if ( field_120 )
			pt.x = (short)( ( field_114 - field_118 ) * rect.mWidth() / range + rect.left );
		else
			pt.y = (short)( ( field_114 - field_118 ) * rect.mHeight() / range + rect.top );
		child->vfunction7( pt.x, pt.y );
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
		int value;
		if ( field_120 )
		{
			int range = rect.mWidth();
			if ( range != 0 )
				value = ( child->field_3C.x - rect.left ) * ( field_11C - field_118 ) / range + field_118;
			else
				value = field_118;
		}
		else
		{
			int range = rect.mHeight();
			if ( range != 0 )
				value = ( child->field_3C.y - rect.top ) * ( field_11C - field_118 ) / range + field_118;
			else
				value = field_118;
		}
		vfunction21( value );
	}
}
