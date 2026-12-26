// Unit:      unsorted/fn_00689000.cpp
// Functions: 0x00689030 to 0x00689590, 9 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define TCONTROL_SLOT46_TAKES_POINT 1	// MATCH-ONLY: see tControl.h
#include "unsorted/tControl.h"

// The class is in unsorted/tNavRect.h; empty lines keep the line numbers.
#include "unsorted/tNavRect.h"
#include "unsorted/tNavigatorBox.h"
#include "unsorted/tAsset.h"
#include "unsorted/tScrollNotifier.h"



// MATCH-ONLY: spells out the compiler-generated deleting destructor, so that the destructor
// is not defined here.
// FUNCTION: STARFLEETOP 0x00689040
tNavRect *tNavRect::fn_00689040( unsigned char flags )
{
	this->tNavRect::~tNavRect();
	if ( flags & 1 )
		::operator delete( this );
	return this;
}

// MATCH-ONLY: tObjBase's first slots as 0x006890e0 calls them. It sign-extends the four corners
// before the call through +0x20, as for int parameters (0x0046b776 and 0x004c5ad6 do too), while
// tObjBase::vfunction9 (0x0067cc70) is claimed with short ones.
class fn_006890e0_child
{
public:
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5();
	virtual void vfunction6();
	virtual void vfunction7();
	virtual void vfunction8();
	virtual void vfunction9( int left, int top, int right, int bottom );
};

// Places the frame over the part of the content the notifier says is visible, to scale.
// FUNCTION: STARFLEETOP 0x006890e0
void tNavigatorBox::fn_006890e0()
{
	if ( !field_0x4 )
		return;
	tScrollNotifier *notifier = dynamic_cast< tScrollNotifier * >( field_0x4 );
	if ( notifier )
	{
		tPoint size= notifier->m20;
		tPoint pos = notifier->get_m18();
		tPoint content = notifier->m1c;
		tRect rect;

		int height = field_34.mHeight();
		int range = content.y > size.y ? content.y : size.y;
		int y = -pos.y;
		rect.top = ( y * height + range / 2 ) / range + field_34.top;
		rect.bottom = ( ( y + size.y ) * height + range / 2 ) / range + field_34.top;

		int width = field_34.mWidth();
		range = content.x > size.x ? content.x : size.x;
		int x = -pos.x;
		rect.left = ( x * width + range / 2 ) / range + field_34.left;
		rect.right = ( ( x + size.x ) * width + range / 2 ) / range + field_34.left;

		if ( field_24->field_4C )
			field_24->vfunction7( rect.left, rect.top );
		else
			((fn_006890e0_child *)field_24)->vfunction9( rect.left, rect.top, rect.right, rect.bottom );
	}
}

// FUNCTION: STARFLEETOP 0x00689260
void tNavigatorBox::vfunction37( tAsset *asset )
{
	tNavigatorAsset *navigator = dynamic_cast< tNavigatorAsset * >( asset );
	tControl::vfunction37( asset );
	if ( navigator )
	{
		field_34.mSet( 0, 0, navigator->field_B0, navigator->field_B2 );
		m08 = navigator->field_B4;
		if ( navigator->field_DC )
		{
			int image = fn_0067cc50( navigator->field_DC );
			int height = field_34.mHeight();
			fn_006849d0( image );
			fn_0067cd70( 0, height - field_34.mHeight() );
		}
		if ( navigator->field_E0 )
		{
			field_24->fn_006849d0( fn_0067cc50( navigator->field_E0 ) );
			tVisObject *child = field_24;
			c_tObjBase_Field4C *shape = child->field_4C;
			child->field_34.mOffset( shape->field_04, shape->field_06 );
			shape->field_04 = shape->field_06 = 0;
		}
		if ( m08.mStrLen() )
			fn_00684920( m08 );
	}
}

// The counterpart of 0x006890e0: scrolls the content to where the frame was moved.
// FUNCTION: STARFLEETOP 0x006893c0
void tNavigatorBox::fn_006893c0()
{
	int dx = field_24->field_34.left - field_34.left;
	int dy = field_24->field_34.top - field_34.top;
	tScrollNotifier *notifier = dynamic_cast< tScrollNotifier * >( field_0x4 );
	if ( notifier )
	{
		tPoint content = notifier->get_m1c();
		int width = field_34.mWidth();
		int height = field_34.mHeight();
		field_114 = 1;
		notifier->fn_00688270( -( content.x * dx / width ), -( content.y * dy / height ), false );
		field_114 = 0;
	}
}
