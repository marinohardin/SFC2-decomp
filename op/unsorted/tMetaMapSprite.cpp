#include "unsorted/tMetaMapControl.h"

// FUNCTION: STARFLEETOP 0x005e46a9
tMetaMapSprite::tMetaMapSprite()
{
	fn_005e4777();
}

// HYPOTHESIS: the argument, unread here, is the control's +0x1c8 that 0x005e3935 passes.
// FUNCTION: STARFLEETOP 0x005e4783
int tMetaMapSprite::vfunction0( int param_1 )
{
	return field_48;
}
