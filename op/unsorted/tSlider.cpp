#define TOBJBASE_OUT_OF_LINE_DESTRUCTOR	// MATCH-ONLY: this unit only calls the destructors
#define TVISOBJECT_OUT_OF_LINE_DESTRUCTOR
#include "unsorted/tSlider.h"
#include "unsorted/tMinMaxInt.h"
#include "unsorted/tListBox_Base.h"	// g_00c69100
#include "unsorted/tRectShape.h"
#include "unsorted/tSliderAsset.h"
#include "unsorted/tSliderThumb.h"

// FUNCTION: STARFLEETOP 0x00687ba0
tSlider::tSlider()
{
	field_114 = field_118 = field_11C = 0;
}

// HYPOTHESIS: an inline function of the original, without an address; its name and class are not
// known. Expanded, it puts x and y in the slots of the arguments, as the original does.
inline void fn_PlaceThumb( tSliderThumb *thumb )
{
	int x = thumb->field_3C.x;
	int y = thumb->field_3C.y;
	thumb->fn_006878c0( &x, &y );
	thumb->vfunction7( x, y );
}

// Builds the slider from its asset, as tDragBar's 0x004bfde4 does: the track's rectangle, a shape
// of the same size, and the thumb.
// FUNCTION: STARFLEETOP 0x00687c30
void tSlider::fn_00687c30( tAsset *asset, tSliderThumb *param_2 )
{
	tControl::vfunction37( asset );
	tSliderAsset *slider = dynamic_cast< tSliderAsset * >( asset );
	if ( slider == 0 )
		return;

	tRect track;
	if ( slider->field_B0 > slider->field_B2 )
		track.mSet( 0, 0, slider->field_B0, 0 );
	else
		track.mSet( 0, 0, 0, slider->field_B2 );
	m08 = slider->field_B8;
	field_34 = track;

	tRectShape *shape = new tRectShape;
	shape->field_34 = track;
	vfunction5( shape );

	tSliderThumb *thumb = param_2 ? param_2 : new tSliderThumb;
	c_00677060_Result *found = g_00c69100.fn_00677060( fn_0067cc50( slider->field_B4 ) );
	if ( found )
	{
		thumb->vfunction37( (tAsset *)found );
		thumb->fn_006849d0( found->field_04 );
	}
	vfunction5( thumb );

	fn_PlaceThumb( thumb );

	tPoint origin( thumb->field_3C.x, thumb->field_3C.y );
	tRect area = thumb->field_34;
	field_34.left += area.left - origin.x;
	field_34.top += area.top - origin.y;
	field_34.right += area.right - origin.x;
	field_34.bottom += area.bottom - origin.y;

	if ( field_24 )
	{
		const tRect &rect = field_24->field_04->field_34;
		field_120 = rect.mWidth() > rect.mHeight();
	}
	else
		field_120 = true;

	if ( m08.mStrLen() )
		fn_00684920( m08 );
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

// FUNCTION: STARFLEETOP 0x00687fc0
void tSlider::vfunction21( int n )
{
	int old = field_114;
	vfunction51( n );
	if ( field_114 != old )
	{
		tNotifier *notifier = field_0x4;
		if ( notifier != 0 )
		{
			tMinMaxInt *value = dynamic_cast<tMinMaxInt *>( notifier );
			if ( value != 0 )
				value->vfunction2( n );
		}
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

// FUNCTION: STARFLEETOP 0x00688160
void tSlider::vfunction48()
{
	tMinMaxInt *value = dynamic_cast<tMinMaxInt *>( field_0x4 );
	if ( value != 0 )
	{
		vfunction55( value->m20 );
		vfunction56( value->m1c );
		vfunction51( value->m18 );
	}
}

// FUNCTION: STARFLEETOP 0x006881c0
void tSlider::vfunction1( long code )
{
	switch ( code )
	{
	case 3:
		vfunction48();
		break;
	case 2:
		vfunction51( 0 );
		vfunction56( 0 );
		vfunction15( 1 );
		break;
	case 1:
		vfunction15( 0 );
		vfunction48();
		break;
	}
}
