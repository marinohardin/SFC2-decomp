// Unit:      unsorted/fn_006877D0.cpp
// Functions: 0x006877d0 to 0x00687b60, 16 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tControl.h"
#include "unsorted/tGenericBitmap.h"
#include "unsorted/tSlider.h"

// HYPOTHESIS: tSliderThumb is a tControl, and 0x00687a70, which the symbol table lists as
// tControl::~tControl (a name it gives two addresses), is its own destructor.
class tSliderThumb : public tControl
{
public:
	virtual ~tSliderThumb();
	tSliderThumb *fn_00687a50( unsigned char flags );
	tRect fn_00687af0();
	void fn_00687b60( int which );
};

// The implicit destructor.
// FUNCTION: STARFLEETOP 0x006877d0 ??1tGenericBitmap@@UAE@XZ

// MATCH-ONLY: exists only to make this unit emit the destructor above; not a function of the
// original.
void fn_emit_006877d0( tGenericBitmap *p )
{
	p->tGenericBitmap::~tGenericBitmap();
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
