//	tMultiPlasmaPanel.cpp: tMultiPlasmaPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tMultiplePanel.h"
#include "unsorted/tBaseWeapon.h"

// HYPOTHESIS: points at "A6_PLASMA", the panel's name.
extern const char *g_0084d158;
// HYPOTHESIS: the radio's name for each panel, indexed by the byte at +0x14.
extern const char *g_0084d1f4[];

void fn_004d357b( long arg1, long arg2, long arg3 );

// vtable 0x007a03ec: slots 3 0x00495804, 4 0x00495a69, 6, 7 0x0049584e and 8 0x00495a02.
class tMultiPlasmaPanel : public tMultiplePanel
{
public:
	virtual void vfunction7();							// slot 6
	virtual void vfunction8();							// slot 7

	unsigned char field_14;		// HYPOTHESIS: which of the plasma radios the panel uses
};

// The first weapon's torpedo type is numbered 1 to 4 and the other weapons' 4 to 1, as in the
// original.
// FUNCTION: STARFLEETOP 0x0049584e
void tMultiPlasmaPanel::vfunction8()
{
	int mode = 0;
	field_08 = g_0084d158;
	int size = 1;
	int type = 0;
	tBaseWeapon *pWeapon = vfunction9( 0 );
	if ( pWeapon != 0 )
	{
		if ( pWeapon->vfunction13() == 17 )
			field_14 = 1;
		else
			field_14 = 0;
		if ( pWeapon->vfunction64() )
		{
			char setting = pWeapon->vfunction66();
			mode = setting == 8 ? 3 : setting == 10 ? 4 : 2;
		}
		else
			mode = 1;
		switch ( pWeapon->fProjectileType )
		{
		case 0:
			type = 1;
			break;
		case 1:
			type = 2;
			break;
		case 2:
			type = 3;
			break;
		case 3:
		case 4:
			type = 4;
			break;
		}
	}
	while ( ( pWeapon = vfunction9( (int)pWeapon ) ) != 0 && mode > 0 )
	{
		int other;
		if ( pWeapon->vfunction64() )
		{
			char setting = pWeapon->vfunction66();
			other = setting == 8 ? 3 : setting == 10 ? 4 : 2;
		}
		else
			other = 1;
		if ( mode != other )
			mode = 0;
		int otherType = 0;
		switch ( pWeapon->fProjectileType )
		{
		case 0:
			otherType = 4;
			break;
		case 1:
			otherType = 3;
			break;
		case 2:
			otherType = 2;
			break;
		case 3:
		case 4:
			otherType = 1;
			break;
		}
		if ( type != otherType )
			type = 0;
		switch ( pWeapon->vfunction13() )
		{
		case 13:
			if ( size < 4 )
				size = 4;
			break;
		case 14:
			if ( size < 3 )
				size = 3;
			break;
		case 15:
			if ( size < 2 )
				size = 2;
			break;
		}
	}
	fn_004d357b( (long)"A6_PLASMA", (long)"PlasmaType", size );
	fn_004d3564( "A6_PLASMA", g_0084d1f4[field_14], mode );
	fn_004d3564( "A6_PLASMA", "PlasmaType", type );
}

// FUNCTION: STARFLEETOP 0x00495a39
void tMultiPlasmaPanel::vfunction7()
{
	fn_004d3340( "plasmagauge1" );
	fn_004d3340( "plasmagauge2" );
	fn_004d3340( "plasmagauge3" );
	fn_004d3340( "plasmagauge4" );
}
