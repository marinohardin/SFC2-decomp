// Unit:      unsorted/tScrollBox.cpp
// Functions: 0x00688730 to 0x00688cf0, 13 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Tiger/tstring.h"
#include "unsorted/tScrollBox.h"

// FUNCTION: STARFLEETOP 0x00688880
void tScrollBox::vfunction8( const tRect *area )
{
	tRect rect = field_34;
	if ( rect.left < area->left )
		rect.left = area->left;
	if ( rect.top < area->top )
		rect.top = area->top;
	if ( rect.right > area->right )
		rect.right = area->right;
	if ( rect.bottom > area->bottom )
		rect.bottom = area->bottom;
	tObjBase::vfunction8( &rect );
}

// FUNCTION: STARFLEETOP 0x00688a40
tObjBase *tScrollBox::vfunction5( tObjBase *child )
{
	child->vfunction7( field_10C.m18 - child->field_34.left + child->field_3C.x + field_34.left,
		field_10C.m1a - child->field_34.top + child->field_3C.y + field_34.top );
	tObjBase::vfunction5( child );
	fn_006884c0();
	return child;
}

// FUNCTION: STARFLEETOP 0x00688b30
tObjBase *tScrollBox::vfunction6( tObjBase *child, char flag )
{
	tObjBase::vfunction6( child, flag );
	fn_006884c0();
	return child;
}

// FUNCTION: STARFLEETOP 0x00688b60
tRect tScrollBox::vfunction34( tRect r )
{
	tPoint offset = fn_006884c0();
	r.mOffset( offset.x, offset.y );
	return r;
}

// FUNCTION: STARFLEETOP 0x00688bb0
int tScrollBox::fn_00688bb0( const tString &name )
{
	return name == "scrollx" || name == "scrolly";
}
