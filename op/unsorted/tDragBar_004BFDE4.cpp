// Unit:      unsorted/tDragBar_004BFDE4.cpp
// Functions: 0x004bfde4 to 0x004bfde4, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tDragBar.h"
#include "unsorted/tListBox_Base.h"	// g_00c69100
#include "unsorted/tRectShape.h"
#include "unsorted/tSliderAsset.h"
#include "unsorted/tSliderThumb.h"

// HYPOTHESIS: two inline functions of the original; they have no address, and their names and
// classes are not known. Expanded, they give the stack slots the original has.
// MATCH-ONLY: __forceinline; with inline alone this unit calls them.
__forceinline void fn_Place( tSliderThumb *thumb )
{
	int x = thumb->field_3C.x;
	int y = thumb->field_3C.y;
	thumb->fn_006878c0( &x, &y );
	thumb->vfunction7( x, y );
}

__forceinline void fn_Cover( tRect *rect, const tRect &r, const tPoint &pt )
{
	tPoint origin( pt.x, pt.y );
	tRect area = r;
	area.mOffset( -origin.x, -origin.y );
	rect->fn_004c000f( &area );
}

// Builds the bar from its slider asset: the track's rectangle, a shape of the same size, and the
// thumb (the control given, or a new one).
// FUNCTION: STARFLEETOP 0x004bfde4
void tDragBar::fn_004bfde4( tAsset *asset, int param_3 )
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

	// HYPOTHESIS: the second argument is the thumb to use; the callers pass 0.
	tSliderThumb *thumb = (tSliderThumb *)param_3;
	if ( thumb == 0 )
		thumb = new tSliderThumb;
	c_00677060_Result *found = g_00c69100.fn_00677060( fn_0067cc50( slider->field_B4 ) );
	if ( found )
	{
		thumb->vfunction37( (tAsset *)found );
		thumb->fn_006849d0( found->field_04 );
	}
	vfunction5( thumb );

	fn_Place( thumb );
	fn_Cover( &field_34, thumb->field_34, thumb->field_3C );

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
