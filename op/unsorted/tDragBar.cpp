//	tDragBar.cpp: members of tDragBar.
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#include "unsorted/tDragBar.h"
#include "unsorted/tValueBase.h"
#include "unsorted/tObject_0040ce21.h"

// FUNCTION: STARFLEETOP 0x004bf915
void tDragBar::vfunction50()
{
	tMinMaxFloat *value = dynamic_cast<tMinMaxFloat *>( field_0x4 );
	if (value)
	{
		vfunction56( value->get_m20() );
		vfunction57( value->get_m1c() );
		vfunction51( *value );
	}
}

// FUNCTION: STARFLEETOP 0x004bf971
void tDragBar::vfunction49()
{
	float range = field_11c - field_118;
	tVisObject *child = field_24;
	if ( child != 0 && range != 0 )
	{
		tRect rect = child->field_04->field_34;
		tPoint pt = child->field_3C;
		if ( field_120 )
			pt.x = (short)( ( field_114 - field_118 ) * rect.mWidth() / range + rect.left );
		else
			pt.y = (short)( rect.bottom - ( field_114 - field_118 ) * rect.mHeight() / range );
		child->vfunction7( pt.x, pt.y );
	}
}

// FUNCTION: STARFLEETOP 0x004bfa5b
void tDragBar::vfunction51( float value )
{
	if ( value < field_118 )
		value = field_118;
	if ( value > field_11c )
		value = field_11c;
	if ( value != field_114 )
	{
		field_114 = value;
		vfunction49();
	}
}

// FUNCTION: STARFLEETOP 0x004bfaab
void tDragBar::vfunction43( tPoint pt )
{
	// Without a child the original passes value unset (the bytes reload the argument's slot).
	float value;
	float range = field_11c - field_118;
	tVisObject *child = field_24;
	if ( child != 0 )
	{
		tRect rect = child->field_04->field_34;
		if ( field_120 )
			value = ( pt.x - rect.left ) * range / rect.mWidth() + field_118;
		else
			value = ( rect.bottom - pt.y ) * range / rect.mHeight() + field_118;
	}
	vfunction55( value );
}

// FUNCTION: STARFLEETOP 0x004bfb4f
void tDragBar::vfunction55( float value )
{
	float old = field_114;
	vfunction51( value );
	if ( field_114 != old && field_0x4 )
	{
		tMinMaxFloat *notifier = dynamic_cast<tMinMaxFloat *>( field_0x4 );
		if (notifier)
			notifier->vfunction3( value );
	}
}

// FUNCTION: STARFLEETOP 0x004bfbb8
void tDragBar::vfunction56( float value )
{
	if ( value > field_11c )
		value = field_11c;
	if ( value != field_118 )
	{
		field_118 = value;
		if ( field_114 < value )
			vfunction51( value );
		vfunction49();
	}
}

// FUNCTION: STARFLEETOP 0x004bfc16
void tDragBar::vfunction57( float value )
{
	if ( value < field_118 )
		value = field_118;
	if ( value != field_11c )
	{
		field_11c = value;
		if ( field_114 > value )
			vfunction51( value );
		vfunction49();
	}
}

// FUNCTION: STARFLEETOP 0x004bfc74
void tDragBar::vfunction48()
{
	tVisObject *child = field_24;
	if ( child != 0 )
	{
		tRect rect = child->field_04->field_34;
		float value;
		if ( field_120 )
		{
			float range = rect.mWidth();
			if ( range != 0 )
			{
				value = ( field_11c - field_118 ) * ( child->field_3C.x - rect.left ) / range;
				value += field_118;
			}
			else
				value = field_118;
		}
		else
		{
			float range = rect.mHeight();
			if ( range != 0 )
				// The negation keeps both reads of field_11c as memory operands.
				value = -( ( field_11c - field_118 ) * ( child->field_3C.y - rect.top ) / range ) + field_11c;
			else
				value = field_118;
		}
		vfunction55( value );
	}
	static tObject_0040ce21 marker("Wag the dog");
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004bfd71 _$E3

// FUNCTION: STARFLEETOP 0x004bfd72
void tDragBar::vfunction1( long param_1 )
{
	switch ( param_1 )
	{
	case 3:
		vfunction50();
		break;
	case 2:
		vfunction51( 0.0f );
		vfunction57( 0.0f );
		vfunction15( true );
		break;
	case 1:
		vfunction15( false );
		vfunction50();
		break;
	}
}
