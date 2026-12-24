//	tWeaponButton.cpp: tWeaponButton.
// Evidence:  class (RTTI: tWeaponButton; original file unknown)

#include <math.h>
#include "unsorted/tWeaponButton.h"
#include "unsorted/tSurface.h"
#include "unsorted/tShadowBase.h"
#include "unsorted/tListBox_Base.h"
#include "unsorted/tUIStage.h"
#include "unsorted/fn_004D3143.h"

extern tUIStage g_0092e4a0;
extern int g_008558c4;	// HYPOTHESIS: the id of the first image of the "SELECT_BORDER" control

// FUNCTION: STARFLEETOP 0x004d5948
tWeaponButton::tWeaponButton()
	: field_200( 0 )
{
	// Not matched: the original computes the member's address before its first load through it; here
	// the first load goes through the object, and the two callee-saved registers swap.
	int **images = &g_00c69100.fn_00677060( (int)g_0092e4a0.fn_004d4687( (long)"SELECT_BORDER" ) )->field_128;
	g_008558c4 = ( *images )[ 0 ];
	field_204 = (c_tObjBase_Field4C *)g_00c69100.fn_00677380( g_008558c4 );
	field_1d0 = g_00c69100.fn_00677380( ( *images )[ 1 ] );
	field_1b8 = 1.0f;
}

// FUNCTION: STARFLEETOP 0x004d59df
void tWeaponButton::vfunction8( const tRect *area )
{
	if (!field_17c && field_14 != 0 && area != 0 && (field_40 & 1))
	{
		tObjBase::vfunction8( area );
		if (field_1cc != 0)
			field_14->fn_00675280( field_1cc, field_3C.x, field_3C.y, area, 0, 1 );
		if (field_1c8 != 0 && vfunction20() != 1 && field_1bc > 0.0f)
		{
			int full;
			if (vfunction20() == 2)
				full = (int)(field_1c0 * field_1bc);
			else
			{
				// MATCH-ONLY: the casts; without them the compiler shares the product of both branches.
				double value = (float)field_1c0 * (double)field_1bc;
				double whole = floor( value );
				full = (int)(value - whole >= 0.5 ? whole + 1.0 : whole);
			}
			for (int i = 1; i <= field_1c0; i++)
			{
				float max = field_1b8;
				tRect r( field_34 );
				float share;
				if (max < 0.0001f)
					share = 0.0f;
				else
					share = field_1a4[i] / max;
				int step = (field_1c0 / 2 - r.top + r.bottom) / field_1c0;
				if (i <= full || (i == full + 1 && vfunction20() == 2))
				{
					share *= field_19c;
					r.right = r.left + share;
				}
				r.top += (i - 1) * step;
				r.bottom = r.top + step;
				r.mClip( area );
				// HYPOTHESIS: the image at +0x4c and the images 0x00675280 takes are one type in the
				// original; the headers declare it twice, hence the casts here and below.
				if (i <= full)
					field_14->fn_00675280( field_1c8, field_3C.x, field_3C.y, &r, 0, 1 );
				else if (i != full + 1 || vfunction20() != 2)
				{
					int state = vfunction20();
					vfunction21( 1 );
					field_14->fn_00675280( (c_tScrollBar_FieldA8 *)field_4C, field_3C.x, field_3C.y, &r, 0, 1 );
					vfunction21( state );
				}
			}
		}
		if (field_200 != 0)
		{
			if (field_184 != 0)
				return;
			field_14->fn_00675280( field_200, field_3C.x, field_3C.y, area, 0, 1 );
		}
		if (field_184 == 0 && field_188 != 0)
		{
			if (field_204 != 0 && field_18c)
				field_14->fn_00675280( (c_tScrollBar_FieldA8 *)field_204, field_3C.x, field_3C.y, area, 0, 1 );
			if (field_1d0 != 0 && field_1c4)
				field_14->fn_00675280( field_1d0, field_3C.x, field_3C.y, area, 0, 1 );
		}
	}
	else if (field_17c == true)
	{
		tControl::vfunction18();
		tObjBase::vfunction8( area );
	}
}

// FUNCTION: STARFLEETOP 0x004d5cc7
void tWeaponButton::vfunction48( int arg )
{
	tWeaponButtonBase::vfunction48( arg );
	if (field_184 == 1)
	{
		if ((field_1bc > 0.8 && !field_17c) || field_1bc == 1.0)
		{
			vfunction49( true );
			field_190 = 0xd;
		}
		else
		{
			vfunction49( false );
			field_190 = 0;
		}
	}
	if (arg != 0 && field_204 != 0)
	{
		tRect area;
		area.left = field_3C.x - field_204->field_04;
		area.top = field_3C.y - field_204->field_06;
		area.right = area.left + field_204->field_00;
		area.bottom = area.top + field_204->field_02;
		field_34.fn_004c000f( &area );
		fn_0045f4c2();
	}
}

// FUNCTION: STARFLEETOP 0x004d5d9a
void tWeaponButton::vfunction1( long param_1 )
{
	switch (param_1)
	{
	case 1:
		vfunction15( false );
		break;
	case 2:
		vfunction15( true );
		return;
	case 3:
		break;
	default:
		return;
	}
	tValueWeaponStat *stat = dynamic_cast<tValueWeaponStat *>( field_0x4 );
	int level = 0xd;
	if (stat)
		level = stat->m18.m04;
	if (field_184 == 1)
	{
		if ((stat->m18.m2c > 0.8 && !field_17c) || stat->m18.m2c == 1.0)
		{
			vfunction49( true );
			level = 0xd;
		}
		else
		{
			vfunction49( false );
			level = 0;
		}
	}
	if (stat)
	{
		tWeaponStat *value = &stat->m18;
		vfunction55( value->m00 );
		vfunction62( stat->m18.m08 );
		vfunction60( stat->m18.m09 );
		vfunction21( ( (tWeaponStat)*stat ).m0c );
		vfunction56( stat->m18.m28 );
		for (int i = 0; i <= stat->m18.m28; i++)
		{
			float share = stat->m18.m10[i];
			vfunction57( i, share );
		}
		float full = stat->m18.m2c;
		vfunction58( full );
		float max = stat->m18.m24;
		vfunction59( max );
		vfunction63( stat->m18.m34 );
		vfunction54( level );
		fn_0045f4c2();
	}
}

// FUNCTION: STARFLEETOP 0x004d5f3f
void tWeaponButton::vfunction62( char state )
{
	if ((char)field_18c != state && !field_17c)
	{
		tVarButtonGroup *group = dynamic_cast<tVarButtonGroup *>( (tObjBase *)field_0C );
		if (group)
			((tControl *)group)->vfunction42();
		fn_0045f4c2();
	}
	field_18c = state;
}

// FUNCTION: STARFLEETOP 0x004d5f91
void tWeaponButton::vfunction63( int n )
{
	if (n != field_1fc)
	{
		field_1fc = n;
		if (field_1fc >= 3 && field_1fc < 0x30)
		{
			field_200 = g_00c69100.fn_00677380(
				g_00c69100.fn_00677060( (int)g_0092e4a0.fn_004d4687( (long)"A3_WEAPONARC" ) )->field_128[field_1fc] );
		}
		else
			field_200 = 0;
		fn_0045f4c2();
	}
}
