//	tMultiPlasmaPanel.cpp: tMultiPlasmaPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tMultiplePanel.h"
#include "unsorted/tBaseWeapon.h"
#include "unsorted/fn_0040ce21_type.h"

// HYPOTHESIS: points at "A6_PLASMA", the panel's name.
extern const char *g_0084d158;
// HYPOTHESIS: the radio's name for each panel, indexed by the byte at +0x14.
extern const char *g_0084d1f4[];

void fn_004d357b( long arg1, long arg2, long arg3 );

#include "unsorted/tMultiPlasmaPanel.h"












// FUNCTION: STARFLEETOP 0x00495804
void tMultiPlasmaPanel::vfunction4()
{
	if ( field_08 )
	{
		fn_004d3331( field_08 );
		if ( field_14 )
		{
			fn_004d3340( "PlasmaRadio" );
			fn_004d3331( "PlasmaIRadio" );
		}
		else
		{
			fn_004d3340( "PlasmaIRadio" );
			fn_004d3331( "PlasmaRadio" );
		}
		vfunction7();
	}
}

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

// HYPOTHESIS: the original ends with a second `xor eax, eax` exit for no weapon after the return;
// this form leaves through the one return with the null already in eax.
// FUNCTION: STARFLEETOP 0x00495a02
tBaseWeapon *tMultiPlasmaPanel::vfunction9( int n )
{
	tBaseWeapon *pWeapon = 0;
	while ( pWeapon == 0 )
	{
		pWeapon = tMultiplePanel::vfunction9( n );
		if ( pWeapon == 0 )
			return 0;
		int type = pWeapon->vfunction13();
		if ( type < 13 || type > 20 )
			pWeapon = 0;
	}
	return pWeapon;
}

// FUNCTION: STARFLEETOP 0x00495a39
void tMultiPlasmaPanel::vfunction7()
{
	fn_004d3340( "plasmagauge1" );
	fn_004d3340( "plasmagauge2" );
	fn_004d3340( "plasmagauge3" );
	fn_004d3340( "plasmagauge4" );
}

long fn_004d3551( long arg1, long arg2 );

// FUNCTION: STARFLEETOP 0x00495a69
void tMultiPlasmaPanel::vfunction5( int *p )
{
	switch( *p )
	{
	case 0x100ab:
		switch( fn_004d3551( (long)"A6_PLASMA", (long)g_0084d1f4[field_14] ) )
		{
		case 1:
		{
			tBaseWeapon *weapon = 0;
			while( ( weapon = vfunction9( (int)weapon ) ) != 0 )
			{
				weapon->vfunction63();
			}
			static fn_0040ce21_type marker( "A6 multi plasma offline" );
			break;
		}
		case 2:
		{
			tBaseWeapon *weapon = 0;
			while( ( weapon = vfunction9( (int)weapon ) ) != 0 )
			{
				weapon->vfunction62();
				vfunction2( 2 );
				weapon->vfunction65( 0 );
			}
			static fn_0040ce21_type marker( "A6 multi plasma online" );
			break;
		}
		case 3:
		{
			tBaseWeapon *weapon = 0;
			while( ( weapon = vfunction9( (int)weapon ) ) != 0 )
			{
				weapon->vfunction62();
				vfunction2( 2 );
				weapon->vfunction65( 8 );
			}
			static fn_0040ce21_type marker( "A6 multi plasma enveloping" );
			break;
		}
		case 4:
		{
			tBaseWeapon *weapon = 0;
			while( ( weapon = vfunction9( (int)weapon ) ) != 0 )
			{
				weapon->vfunction62();
				vfunction2( 2 );
				weapon->vfunction65( 10 );
			}
			static fn_0040ce21_type marker( "A6 multi plasma fake" );
			break;
		}
		}
		vfunction8();
		break;
	case 0x100aa:
		switch( fn_004d3551( (long)"A6_PLASMA", (long)"PlasmaType" ) )
		{
		case 1:
		{
			tBaseWeapon *weapon = 0;
			while( ( weapon = vfunction9( (int)weapon ) ) != 0 )
			{
				weapon->vfunction125( 3 );
			}
			static fn_0040ce21_type marker( "A6 multi plasmaF" );
			break;
		}
		case 2:
		{
			tBaseWeapon *weapon = 0;
			while( ( weapon = vfunction9( (int)weapon ) ) != 0 )
			{
				weapon->vfunction125( 2 );
			}
			static fn_0040ce21_type marker( "A6 multi plasmaG" );
			break;
		}
		case 3:
		{
			tBaseWeapon *weapon = 0;
			while( ( weapon = vfunction9( (int)weapon ) ) != 0 )
			{
				weapon->vfunction125( 1 );
			}
			static fn_0040ce21_type marker( "A6 multi plasmaS" );
			break;
		}
		case 4:
		{
			tBaseWeapon *weapon = 0;
			while( ( weapon = vfunction9( (int)weapon ) ) != 0 )
			{
				weapon->vfunction125( 0 );
			}
			static fn_0040ce21_type marker( "A6 multi plasmaR" );
			break;
		}
		}
		vfunction8();
		break;
	case 0x100ac:
	{
		tBaseWeapon *weapon = 0;
		while( ( weapon = vfunction9( (int)weapon ) ) != 0 )
		{
			// The slot returns a pointer; the original compares it as unsigned with "> 0".
			if( weapon->vfunction139() > 0 )
				weapon->vfunction137();
		}
		break;
	}
	}
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00495db1 _$E10

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00495db2 _$E9

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00495db3 _$E8

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00495db4 _$E7

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00495db5 _$E6

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00495db6 _$E5

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00495db7 _$E4

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00495db8 _$E3
