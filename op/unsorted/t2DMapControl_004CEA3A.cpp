// Unit:      unsorted/t2DMapControl_004CEA3A.cpp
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

extern tUIStage g_0092e4a0;

// Finds the point and the images of the marker of every entity the map shows. An entity keeps the
// marker it was given (field_2c4 holds the IDs) for as long as it is inside the map.
// FUNCTION: STARFLEETOP 0x004cedb0
void t2DMapControl::fn_004cedb0()
{
	if ( !vfunction14() && ( field_40 & 1 ) )
	{
		int i;
		for ( i = 0; i < 0x50; i++ )
		{
			field_404[ i ].x = -1;
			field_404[ i ].y = -1;
		}

		tEntity *player = g_008e1060.mGetPlayersControledEntity();
		if ( player )
			*(tPoint3 *)&field_154 = player->fCurrPos;

		tEntity *entity = g_008e1060.fn_0055f269();
		fn_004cebc2();

		for ( ; entity; entity = entity->fPrev )
		{
			bool hasHeading = false;
			int heading = -1;
			int frame = 0;
			const char *name = "SHIPDOT";

			if ( entity->fClassification & 8 )
			{
				name = "PLANDOT";
				frame = 0;
			}
			else if ( entity->fClassification & 0x200 )
			{
				name = "PLANDOT";
				frame = 1;
			}
			else if ( entity->fClassification & 2 )
			{
				tEntityShip *ship = (tEntityShip *)g_008e1060.fn_004249c0( entity );
				if ( !ship )
					continue;

				int kind = ship->field_870;
				if ( kind >= 0x18 && kind != 0x2b )
				{
					name = "PLANDOT";
					switch ( kind )
					{
					case 0x18:
					case 0x19:
						frame = 0;
						break;
					case 0x1a:
						frame = 1;
						break;
					default:
						frame = 0;
						break;
					}
				}
				else
				{
					if ( ship->vfunction70() == 0xd )
						continue;

					int size = ship->field_86c;
					if ( size > 0x10 )
						size = 0x10;
					frame = size;

					if ( kind >= 6 && kind <= 0xc )
						name = "BASEDOT";
					else
					{
						hasHeading = true;
						heading = ( ship->field_0x90 * ( 360.0 / 8192.0 ) + 22.0 ) * ( 1.0 / 45.0 );
					}
				}
			}
			else if ( entity->fClassification & 0x10 )
				name = "ASTDOT";
			else if ( entity->fClassification & 0x100 )
				name = "WAYPTDOT";
			else if ( entity->fClassification & 0x8000 )
			{
				name = "ASTDOT";
				frame = 1;
			}
			else
				continue;

			tPoint3 pos = entity->fCurrPos;
			int id = entity->fID;
			int index = -1;
			for ( i = 0; i < 0x50 && index == -1; i++ )
			{
				if ( field_2c4[ i ] == id )
					index = i;
			}
			if ( index == -1 )
			{
				for ( i = 0; i < 0x50 && index == -1; i++ )
				{
					if ( field_2c4[ i ] == -1 )
					{
						index = i;
						field_2c4[ i ] = id;
					}
				}
			}
			if ( index == -1 )
				continue;

			if ( fn_004cead2( &pos, &field_404[ index ] ) )
			{
				if ( !field_160[ index ] )
				{
					int assetId = (int)g_0092e4a0.fn_004d4687( (long)name );
					c_00677060_Result *asset = g_00c69100.fn_00677060( assetId );
					int imageId = asset->field_128[ frame ];
					field_160[ index ] = g_00c69100.fn_00677380( imageId );
				}
				if ( hasHeading )
				{
					if ( !field_2a0[ heading ] )
					{
						int assetId = (int)g_0092e4a0.fn_004d4687( (long)"HEADING" );
						c_00677060_Result *asset = g_00c69100.fn_00677060( assetId );
						int imageId = asset->field_128[ heading ];
						field_2a0[ heading ] = g_00c69100.fn_00677380( imageId );
					}
					field_544[ index ] = heading;
				}
				else
					field_544[ index ] = -1;
			}
			else
			{
				field_2c4[ index ] = -1;
				field_160[ index ] = 0;
			}
		}

		fn_0045f4c2();
	}
}
