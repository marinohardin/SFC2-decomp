//	tMultiPhotonPanel.cpp: tMultiPhotonPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tMultiplePanel.h"
#include "unsorted/tBaseWeapon.h"

// HYPOTHESIS: points at "A6_PHOTON", the panel's name.
extern const char *g_0084d164;

// vtable 0x007a0464: slots 4 0x0049565d, 6, 7 0x00495548 and 8 0x004955fc overridden.
class tMultiPhotonPanel : public tMultiplePanel
{
public:
	virtual void vfunction5( int *p );					// slot 4
	virtual void vfunction7();							// slot 6
	virtual void vfunction8();							// slot 7
	virtual tBaseWeapon *vfunction9( int n );			// slot 8
};

// FUNCTION: STARFLEETOP 0x00495548
void tMultiPhotonPanel::vfunction8()
{
	int mode = 0;
	field_08 = g_0084d164;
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
	fn_004d3564( "A6_PHOTON", "PhotonRadio", mode );
}

// HYPOTHESIS: the original ends with a second `xor eax, eax` exit for no weapon after the return;
// this form leaves through the one return with the null already in eax.
// FUNCTION: STARFLEETOP 0x004955fc
tBaseWeapon *tMultiPhotonPanel::vfunction9( int n )
{
	tBaseWeapon *pWeapon;
	while ( ( pWeapon = tMultiplePanel::vfunction9( n ) ) != 0 )
	{
		if ( pWeapon->vfunction13() )
			pWeapon = 0;
		if ( pWeapon )
			break;
	}
	return pWeapon;
}

// FUNCTION: STARFLEETOP 0x0049562d
void tMultiPhotonPanel::vfunction7()
{
	fn_004d3340( "A6_Photon_Gauge_1" );
	fn_004d3340( "A6_Photon_Gauge_2" );
	fn_004d3340( "A6_Photon_Gauge_3" );
	fn_004d3340( "A6_Photon_Gauge_4" );
}

#include "unsorted/tObject_0040ce21.h"

long fn_004d3551( long arg1, long arg2 );

// FUNCTION: STARFLEETOP 0x0049565d
void tMultiPhotonPanel::vfunction5( int *p )
{
	if( *p != 0x100a8 )
		return;
	switch( fn_004d3551( (long)"A6_PHOTON", (long)"PhotonRadio" ) )
	{
	case 1:
	{
		tBaseWeapon *weapon = 0;
		while( ( weapon = vfunction9( (int)weapon ) ) != 0 )
		{
			weapon->vfunction63();
		}
		static tObject_0040ce21 marker( "A6 multi photon offline" );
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
		static tObject_0040ce21 marker( "A6 multi photon online" );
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
		static tObject_0040ce21 marker( "A6 multi photon overload" );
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
		static tObject_0040ce21 marker( "A6 multi photon proximity" );
		break;
	}
	}
}
