// Unit:      unsorted/fn_004CEA3A.cpp
// Functions: 0x004cea3a to 0x004cedb0, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/t2DMapControl.h"
#include "unsorted/tEntity_Astral_Edge_O_Space.h"

extern tEntityMgr g_008e1060;

// FUNCTION: STARFLEETOP 0x004cea3a
bool t2DMapControl::fn_004cea3a( tPoint *pt, tPoint3 *pos )
{
	bool inside = vfunction36( pt->x, pt->y );
	if ( inside )
	{
		tEntity *entity = g_008e1060.mGetPlayersControledEntity();
		if ( entity )
		{
			tPoint3 center = entity->fCurrPos;
			float scale = field_150 / ( field_3C.y - field_34.bottom );
			pos->y = ( pt->y - field_3C.y ) * scale + center.y;
			pos->x = ( field_3C.x - pt->x ) * scale + center.x;
			pos->z = 0.0f;
		}
		else
			return false;
	}
	return inside;
}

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

// Places the four border images: where each edge of the map crosses the control, then moved
// along by the corner that is in view.
// FUNCTION: STARFLEETOP 0x004cebc2
void t2DMapControl::fn_004cebc2()
{
	tPoint3 pos;
	tPoint pt;

	pos = g_008e08a8;
	pos.x = field_154;
	if ( fn_004cead2( &pos, &pt ) )
		field_404[ 0 ] = pt;

	pos = g_008e08a8;
	pos.y = field_158;
	if ( fn_004cead2( &pos, &pt ) )
		field_404[ 1 ] = pt;

	pos = g_008e08b8;
	pos.x = field_154;
	if ( fn_004cead2( &pos, &pt ) )
		field_404[ 2 ] = pt;

	pos = g_008e08b8;
	pos.y = field_158;
	if ( fn_004cead2( &pos, &pt ) )
		field_404[ 3 ] = pt;

	pos = g_008e08a8;
	if ( fn_004cead2( &pos, &pt ) )
	{
		field_404[ 0 ].x += pt.x - field_34.left;
		field_404[ 1 ].y += pt.y - field_34.top;
		return;
	}

	pos.y = g_008e08b8.y;
	if ( fn_004cead2( &pos, &pt ) )
	{
		field_404[ 1 ].y += pt.y - field_34.bottom;
		field_404[ 2 ].x += pt.x - field_34.left;
		return;
	}

	pos = g_008e08b8;
	if ( fn_004cead2( &pos, &pt ) )
	{
		field_404[ 2 ].x += pt.x - field_34.right;
		field_404[ 3 ].y += pt.y - field_34.bottom;
		return;
	}

	pos.y = g_008e08a8.y;
	if ( fn_004cead2( &pos, &pt ) )
	{
		field_404[ 3 ].y += pt.y - field_34.top;
		field_404[ 0 ].x += pt.x - field_34.right;
	}
}
