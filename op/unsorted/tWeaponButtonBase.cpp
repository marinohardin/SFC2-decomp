//	tWeaponButtonBase.cpp: the shared base of the weapon buttons.
// Evidence:  class (RTTI: tWeaponButtonBase; original file unknown)

#include "unsorted/tA3WeaponButton.h"
#include "unsorted/tButtonAsset.h"
#include "unsorted/tScrollBar.h"
#include "unsorted/tUIStage.h"
#include "unsorted/tListBox_Base.h"	// g_00c69100
#include <string.h>

extern "C" char* __cdecl strcpy( char* aDest, const char* aSource );

extern tUIStage g_0092e4a0;
extern const char *g_008558c8[];

// FUNCTION: STARFLEETOP 0x004d542f
tWeaponButtonBase::tWeaponButtonBase()
	: field_1bc( 1.0f ), field_1c0( -1 )
{
	field_1c8 = field_1cc = 0;
	field_1d0 = 0;
}

// FUNCTION: STARFLEETOP 0x004d546e
void tWeaponButtonBase::vfunction48( int arg )
{
	// HYPOTHESIS: the argument is the weapon's image name; the slot is declared with an int.
	const char *name = (const char *)arg;
	if (name != 0)
		strncpy( field_1d4, name, 0x1e );
	else
		field_1d4[0] = 0;
	vfunction61();
	if (name != 0)
	{
		if (field_1c0 < 0)
			field_1c0 = 0;
		// HYPOTHESIS: 0x004d4687 takes the name and returns the asset's id; tUIStage.h declares
		// both with other types.
		tValueBtnAsset *asset = (tValueBtnAsset *)g_00c69100.fn_00677060( (unsigned int)g_0092e4a0.fn_004d4687( (long)g_008558c8[field_1c0] ) );
		// HYPOTHESIS: the sprite control's first vector holds image ids.
		field_1cc = (c_tScrollBar_FieldA8 *)g_00c69100.fn_00677380( (unsigned int)asset->field_11C.field_08.m_first[0] );
		if (field_1cc != 0)
		{
			tRect area;
			area.left = field_3C.x - field_1cc->field_04;
			area.top = field_3C.y - field_1cc->field_06;
			area.right = area.left + field_1cc->field_00;
			area.bottom = area.top + field_1cc->field_02;
			field_34.fn_004c000f( &area );
			fn_0045f4c2();
		}
	}
}

// FUNCTION: STARFLEETOP 0x004d554e
void tWeaponButtonBase::vfunction61()
{
	bool ranged = field_198 >= 0x2c && field_198 <= 0x32;
	bool usable;
	if (ranged)
		usable = field_190 <= 6;
	else
		usable = field_190 <= 7;

	if (field_1d4[0] && usable)
	{
		bool cut = false;
		if (ranged)
			cut = field_190 > 4;
		else if (field_198 >= 0xd && field_198 <= 0x11)
			cut = field_190 > 6;

		// The asset's name, without its last two characters in the higher states.
		char name[0x20];
		strcpy( name, field_1d4 );
		if (cut)
			name[strlen( field_1d4 ) - 2] = 0;

		tRect area = field_34;
		// HYPOTHESIS: 0x004d4687 takes the name and returns the asset's id; tUIStage.h declares
		// both with other types.
		int id = (int)g_0092e4a0.fn_004d4687( (long)name );
		tAsset *asset = (tAsset *)g_00c69100.fn_00677060( id );
		tValueBtnAsset *btn = dynamic_cast< tValueBtnAsset * >( asset );
		if (btn)
		{
			field_48 = id;
			vfunction15( false );
			field_140 = btn->field_118;
			field_144.fn_004c99f4( &btn->field_11C );
			field_144.fn_006860f0( this );
			field_144.fn_00685fc0( this );
			// HYPOTHESIS: the sprite control's first vector holds image ids.
			field_1c8 = (c_tScrollBar_FieldA8 *)g_00c69100.fn_00677380( (unsigned int)field_144.field_08.m_first[0] );
			field_19c = field_1c8->field_00;
			field_1a0 = field_1c8->field_02;
			field_34.fn_004c000f( &area );
			fn_0045f4c2();
		}
	}
	else
	{
		vfunction49( true );
		vfunction15( true );
	}
}

// FUNCTION: STARFLEETOP 0x004d56e5
void tWeaponButtonBase::vfunction60( bool state )
{
	if (field_1c4 != state)
	{
		field_1c4 = state;
		if (field_1d0 != 0)
			fn_0045f4c2();
	}
}

// FUNCTION: STARFLEETOP 0x004d5706
void tWeaponButtonBase::vfunction57( int index, float value )
{
	if (value != field_1a4[index])
	{
		field_1a4[index] = value;
		fn_0045f4c2();
	}
}

// FUNCTION: STARFLEETOP 0x004d572f
void tWeaponButtonBase::vfunction58( float value )
{
	if (value != field_1bc)
	{
		field_1bc = value;
		fn_0045f4c2();
	}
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
		fn_0045f4c2();
	}
}

// FUNCTION: STARFLEETOP 0x004d57ba
void tWeaponButtonBase::vfunction54( int n )
{
	int old = field_190;
	if ((n != old && field_184 != 1) || field_194 == 1)
	{
		if (field_194)
			field_194 = 0;
		field_190 = n;
		if (n > 7 || field_198 == -1)
		{
			vfunction49( true );
		}
		else
		{
			vfunction49( false );
			if (field_198 >= 0x2c && field_198 <= 0x32)
			{
				if ((old > 6 && field_190 <= 6) || (old > 4 && field_190 <= 4))
					vfunction61();
			}
			else if (field_198 >= 0xd && field_198 <= 0x11)
			{
				if (old > 7 || (old > 6 && field_190 <= 6))
					vfunction61();
			}
			else if (old > 7)
			{
				vfunction61();
			}
		}
	}
	fn_0045f4c2();
}

// FUNCTION: STARFLEETOP 0x004d5887
void tWeaponButtonBase::vfunction59( float value )
{
	if (value != field_1b8)
	{
		field_1b8 = value;
		fn_0045f4c2();
	}
}

// FUNCTION: STARFLEETOP 0x004d58aa
void tWeaponButtonBase::vfunction56( int n )
{
	if (n != field_1c0 && n >= 0 && n <= 4)
	{
		field_1c0 = n;
		if (field_1c8)
		{
			// HYPOTHESIS: 0x004d4687 takes the name and returns the asset's id; tUIStage.h declares
			// both with other types.
			tValueBtnAsset *asset = (tValueBtnAsset *)g_00c69100.fn_00677060( (unsigned int)g_0092e4a0.fn_004d4687( (long)g_008558c8[n] ) );
			// HYPOTHESIS: the sprite control's first vector holds image ids.
			field_1cc = (c_tScrollBar_FieldA8 *)g_00c69100.fn_00677380( (unsigned int)asset->field_11C.field_08.m_first[0] );
		}
		fn_0045f4c2();
	}
}
