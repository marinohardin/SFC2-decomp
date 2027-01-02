//	tPhotonPanel.cpp: tPhotonPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tBaseWeapon.h"

#include "unsorted/tArea6Panel.h"
#include "unsorted/tPlayerShadow.h"

// HYPOTHESIS: points at "A6_PHOTON", the panel's name.
extern const char *g_0084d164;
// HYPOTHESIS: the player object (tActualPlayer, through its base's slot 11).
extern tPlayerShadow *g_00917cdc;

#include "unsorted/tPhotonPanel.h"







// FUNCTION: STARFLEETOP 0x0049149d
tPhotonPanel::tPhotonPanel( tBaseWeapon *weapon )
{
	field_08 = g_0084d164;
	g_00917cdc->vfunction12( weapon );
	field_04 = weapon;
	if( weapon->vfunction64() )
	{
		char m = weapon->vfunction66();
		if( m == 1 )
			fn_004d3564( "A6_PHOTON", "PhotonRadio", 3 );
		else if( m == 3 )
			fn_004d3564( "A6_PHOTON", "PhotonRadio", 4 );
		else
			fn_004d3564( "A6_PHOTON", "PhotonRadio", 2 );
	}
	else
		fn_004d3564( "A6_PHOTON", "PhotonRadio", 1 );
}

#include "unsorted/tObject_0040ce21.h"

long fn_004d3551( long arg1, long arg2 );

// FUNCTION: STARFLEETOP 0x00491563
void tPhotonPanel::vfunction5( int *p )
{
	if( *p != 0x100a8 )
		return;
	switch( fn_004d3551( (long)"A6_PHOTON", (long)"PhotonRadio" ) )
	{
	case 1:
	{
		field_04->vfunction63();
		static tObject_0040ce21 marker( "A6 photon offline" );
		break;
	}
	case 2:
	{
		vfunction2( 2 );
		field_04->vfunction62();
		field_04->vfunction65( 0 );
		static tObject_0040ce21 marker( "A6 photon online" );
		break;
	}
	case 3:
	{
		vfunction2( 2 );
		field_04->vfunction62();
		field_04->vfunction65( 1 );
		static tObject_0040ce21 marker( "A6 photon overload" );
		break;
	}
	case 4:
	{
		vfunction2( 2 );
		field_04->vfunction62();
		field_04->vfunction65( 3 );
		static tObject_0040ce21 marker( "A6 photon proximity" );
		break;
	}
	}
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004916b8 _$E6

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004916b9 _$E5

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004916ba _$E4

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004916bb _$E3
