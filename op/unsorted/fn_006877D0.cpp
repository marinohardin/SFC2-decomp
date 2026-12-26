// Unit:      unsorted/fn_006877D0.cpp
// Functions: 0x006877d0 to 0x00687b60, 16 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define TCONTROL_SLOT46_TAKES_POINT 1	// MATCH-ONLY: see tControl.h
#include "unsorted/tControl.h"
#include "unsorted/tGenericBitmap.h"
#include "unsorted/tSlider.h"

// The class is in unsorted/tSliderThumb.h; empty lines keep the line numbers.
#include "unsorted/tSliderThumb.h"







// The implicit destructor.
// FUNCTION: STARFLEETOP 0x006877d0 ??1tGenericBitmap@@UAE@XZ

// MATCH-ONLY: exists only to make this unit emit the destructor above; not a function of the
// original.
void fn_emit_006877d0( tGenericBitmap *p )
{
	p->tGenericBitmap::~tGenericBitmap();
}

// HYPOTHESIS: tDragObject (RTTI), the base of tSliderThumb and tNavRect, whose vftables both hold
// 0x00687950 and 0x00687920 in slots 43 and 44.
class tDragObject : public tControl
{
public:
	virtual void vfunction44( tPoint pt );
	virtual void vfunction45( tPoint pt );
	virtual void vfunction46( tPoint pt );
	virtual tRect vfunction48();
	virtual void vfunction49( int which );

	tPoint field_e4;	// HYPOTHESIS: the position when the drag began
	tPoint field_e8;	// HYPOTHESIS: the point the drag began at
};

// FUNCTION: STARFLEETOP 0x006878c0
void tSliderThumb::fn_006878c0( int *x, int *y )
{
	tRect rect = vfunction48();
	if ( *y > rect.bottom )
		*y = rect.bottom;
	if ( *y < rect.top )
		*y = rect.top;
	if ( *x > rect.right )
		*x = rect.right;
	if ( *x < rect.left )
		*x = rect.left;
}

// FUNCTION: STARFLEETOP 0x00687920
void tDragObject::vfunction45( tPoint pt )
{
	vfunction49( 2 );
	tControl::vfunction45( pt );
}

// FUNCTION: STARFLEETOP 0x00687950
void tDragObject::vfunction44( tPoint pt )
{
	field_e4 = field_3C;
	field_e8 = pt;
	vfunction49( 0 );
	tControl::vfunction44( pt );
}

// FUNCTION: STARFLEETOP 0x00687990
void tDragObject::vfunction46( tPoint pt )
{
	if ( (unsigned char)( (unsigned int)field_e0 >> 1 ) & 1 )
	{
		int x = field_e4.x - field_e8.x + pt.x;
		int y = field_e4.y - field_e8.y + pt.y;
		( (tSliderThumb *)this )->fn_006878c0( &x, &y );
		vfunction7( x, y );
		vfunction49( 1 );
	}
	tControl::vfunction46( pt );
}

// MATCH-ONLY: spells out the compiler-generated deleting destructor, so that the destructor
// is not defined here.
// FUNCTION: STARFLEETOP 0x00687a50
tSliderThumb *tSliderThumb::fn_00687a50( unsigned char flags )
{
	this->tSliderThumb::~tSliderThumb();
	if ( flags & 1 )
		::operator delete( this );
	return this;
}

// HYPOTHESIS: the rectangle is the one of the object before the thumb (+0x4), cut to nothing
// when the slider at +0xc has no range.
// FUNCTION: STARFLEETOP 0x00687af0
tRect tSliderThumb::fn_00687af0()
{
	tRect rect( field_04->field_34 );
	tSlider *slider = dynamic_cast<tSlider *>( (tObjBase *)field_0C );
	if ( slider && slider->field_11C <= slider->field_118 )
	{
		rect.bottom = rect.top;
		rect.right = rect.left;
	}
	return rect;
}

// HYPOTHESIS: the parent is the slider; 0, 1 and 2 pick its slots 52 to 54.
// FUNCTION: STARFLEETOP 0x00687b60
void tSliderThumb::fn_00687b60( int which )
{
	switch ( which )
	{
	case 0:
		((tSlider *)field_0C)->vfunction52();
		break;
	case 1:
		((tSlider *)field_0C)->vfunction53();
		break;
	case 2:
		((tSlider *)field_0C)->vfunction54();
		break;
	}
}
