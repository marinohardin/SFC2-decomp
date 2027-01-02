//	tMultiHeavyPhotonPanel.cpp: tMultiHeavyPhotonPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tMultiplePanel.h"
#include "unsorted/tBaseWeapon.h"

#include "unsorted/tMultiHeavyPhotonPanel.h"









// HYPOTHESIS: points at "A6_PHOTONH", the panel's name.
extern const char *g_0084d1ac;

// FUNCTION: STARFLEETOP 0x00494913
void tMultiHeavyPhotonPanel::vfunction8()
{
	int mode = 0;
	field_08 = g_0084d1ac;
	tBaseWeapon *pWeapon = vfunction9( 0 );
	if ( pWeapon != 0 )
	{
		if ( pWeapon->vfunction64() )
		{
			char type = pWeapon->vfunction66();
			mode = type == 1 ? 3 : type == 3 ? 4 : 2;
		}
		else
			mode = 1;
	}
	while ( ( pWeapon = vfunction9( (int)pWeapon ) ) != 0 && mode > 0 )
	{
		int other;
		if ( pWeapon->vfunction64() )
		{
			char type = pWeapon->vfunction66();
			other = type == 1 ? 3 : type == 3 ? 4 : 2;
		}
		else
			other = 1;
		if ( mode != other )
			mode = 0;
	}
	fn_004d3564( "A6_PHOTONH", "PhotonHRadio", mode );
}

// FUNCTION: STARFLEETOP 0x004949c7
tBaseWeapon *tMultiHeavyPhotonPanel::vfunction9( int n )
{
	tBaseWeapon *pWeapon = 0;
	while ( pWeapon == 0 )
	{
		pWeapon = tMultiplePanel::vfunction9( n );
		if ( pWeapon == 0 )
			return 0;
		if ( pWeapon->vfunction13() != 2 )
			pWeapon = 0;
	}
	return pWeapon;
}

// FUNCTION: STARFLEETOP 0x004949f9
void tMultiHeavyPhotonPanel::vfunction7()
{
	fn_004d3340( "A6_PhotonH_Gauge_2" );
	fn_004d3340( "A6_PhotonH_Gauge_3" );
	fn_004d3340( "A6_PhotonH_Gauge_4" );
}

#include "unsorted/tObject_0040ce21.h"

long fn_004d3551( long arg1, long arg2 );

// FUNCTION: STARFLEETOP 0x00494a1d
void tMultiHeavyPhotonPanel::vfunction5( int *p )
{
	if( *p != 0x100b0 )
		return;
	switch( fn_004d3551( (long)"A6_PHOTONH", (long)"PhotonHRadio" ) )
	{
	case 1:
	{
		tBaseWeapon *weapon = 0;
		while( ( weapon = vfunction9( (int)weapon ) ) != 0 )
		{
			weapon->vfunction63();
		}
		static tObject_0040ce21 marker( "A6 multi photonH offline" );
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
		static tObject_0040ce21 marker( "A6 multi photonH online" );
		break;
	}
	case 3:
	{
		tBaseWeapon *weapon = 0;
		while( ( weapon = vfunction9( (int)weapon ) ) != 0 )
		{
			weapon->vfunction62();
			vfunction2( 2 );
			weapon->vfunction65( 1 );
		}
		static tObject_0040ce21 marker( "A6 multi photonH overload" );
		break;
	}
	case 4:
	{
		tBaseWeapon *weapon = 0;
		while( ( weapon = vfunction9( (int)weapon ) ) != 0 )
		{
			weapon->vfunction62();
			vfunction2( 2 );
			weapon->vfunction65( 3 );
		}
		static tObject_0040ce21 marker( "A6 multi photonH proximity" );
		break;
	}
	}
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00494bc0 _$E6

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00494bc1 _$E5

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00494bc2 _$E4

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00494bc3 _$E3
