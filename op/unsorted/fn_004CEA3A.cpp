// Unit:      unsorted/fn_004CEA3A.cpp
// Functions: 0x004cea3a to 0x004cedb0, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/t2DMapControl.h"

// FUNCTION: STARFLEETOP 0x004cead2
bool t2DMapControl::fn_004cead2( tPoint3 *pos, tPoint *pt )
{
	tPoint3 d = *pos - *(tPoint3 *)&field_154;
	float scale = field_150 / ( field_3C.y - field_34.bottom );
	pt->y = d.y / scale + field_3C.y;
	pt->x = field_3C.x - d.x / scale;
	return vfunction36( pt->x, pt->y );
}

// FUNCTION: STARFLEETOP 0x004ceb50
void t2DMapControl::fn_004ceb50( int n )
{
	field_14c = n;
	if ( field_14c < 1 )
		field_14c = 1;
	else if ( field_14c > 3 )
		field_14c = 3;

	if ( field_70 != field_14c - 1 )
	{
		field_70 = field_14c - 1;
		vfunction42();
	}

	switch ( field_14c )
	{
	case 1:
		field_150 = 250.0f;
		break;
	case 2:
		field_150 = 500.0f;
		break;
	case 3:
		field_150 = 1000.0f;
		break;
	}
}
