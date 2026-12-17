#include "unsorted/tMetaMapControl.h"

// FUNCTION: STARFLEETOP 0x005e48d4
tMetaMapNormalIcon::tMetaMapNormalIcon( int flags, nDatabase::tID id, int type, const tHexPoint &position, const tPoint &point, const tPoint &offset )
	: tMetaMapSprite( id, type, position, point, offset ),
	  field_4c( flags )
{
}
