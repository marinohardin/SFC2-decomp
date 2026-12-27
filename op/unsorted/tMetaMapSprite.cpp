#include "unsorted/tMetaMapControl.h"

// FUNCTION: STARFLEETOP 0x005e46a9
tMetaMapSprite::tMetaMapSprite()
{
	fn_005e4777();
}

// HYPOTHESIS: the last parameter's type follows the callers' declaration; the bytes store the
// argument itself, not what it refers to, as the word vfunction0 returns.
// FUNCTION: STARFLEETOP 0x005e46ee
tMetaMapSprite::tMetaMapSprite( nDatabase::tID id, int type, const tHexPoint &position, const tPoint &point, const tPoint &offset )
	: field_4( id ),
	  field_14( type ),
	  field_18( position ),
	  field_2c( point.x ),
	  field_2e( point.y ),
	  field_48( (int)&offset )
{
	fn_005e4777();
}

// FUNCTION: STARFLEETOP 0x005e4777
void tMetaMapSprite::fn_005e4777()
{
	field_40 = false;
	field_44 = 2;
}

// HYPOTHESIS: the argument, unread here, is the control's +0x1c8 that 0x005e3935 passes.
// FUNCTION: STARFLEETOP 0x005e4783
int tMetaMapSprite::vfunction0( int param_1 )
{
	return field_48;
}
