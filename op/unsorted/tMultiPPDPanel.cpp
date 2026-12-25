//	tMultiPPDPanel.cpp: tMultiPPDPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tMultiplePanel.h"
#include "unsorted/tBaseWeapon.h"

// The panel's name: a pointer to "A6_PPD" (as in tPPDPanel.cpp).
extern const char *g_0084d174;

// vtable 0x007a034c: slots 4 0x00493f1a, 6, 7 0x00493e01 and 8 0x00493eb8 overridden.
class tMultiPPDPanel : public tMultiplePanel
{
public:
	virtual void vfunction5( int *p );					// slot 4
	virtual void vfunction7();							// slot 6
	virtual void vfunction8();							// slot 7
	virtual tBaseWeapon *vfunction9( int n );			// slot 8
};

// FUNCTION: STARFLEETOP 0x00493e01
void tMultiPPDPanel::vfunction8()
{
	int mode = 0;
	field_08 = g_0084d174;
	tBaseWeapon *pWeapon = vfunction9( 0 );
	if ( pWeapon != 0 )
	{
		if ( pWeapon->vfunction64() )
		{
			char type = pWeapon->vfunction66();
			mode = type == 1 ? 3 : type == 2 ? 4 : 2;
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
			other = type == 1 ? 3 : type == 2 ? 4 : 2;
		}
		else
			other = 1;
		if ( mode != other )
			mode = 0;
	}
	fn_004d3564( "A6_PPD", "PPDRadio", mode );
}

// FUNCTION: STARFLEETOP 0x00493eb8
tBaseWeapon *tMultiPPDPanel::vfunction9( int n )
{
	tBaseWeapon *pWeapon;
	pWeapon = 0;
	while ( pWeapon == 0 )
	{
		pWeapon = tMultiplePanel::vfunction9( n );
		if ( pWeapon == 0 )
			return 0;
		if ( pWeapon->vfunction13() != 0x17 )
			pWeapon = 0;
	}
	return pWeapon;
}

// FUNCTION: STARFLEETOP 0x00493eea
void tMultiPPDPanel::vfunction7()
{
	fn_004d3340( "A6_PPD_Gauge_1" );
	fn_004d3340( "A6_PPD_Gauge_2" );
	fn_004d3340( "A6_PPD_Gauge_3" );
	fn_004d3340( "A6_PPD_Gauge_4" );
}

#include "unsorted/tObject_0040ce21.h"

long fn_004d3551( long arg1, long arg2 );

// FUNCTION: STARFLEETOP 0x00493f1a
void tMultiPPDPanel::vfunction5( int *p )
{
	if( *p != 0x100a9 )
		return;
	switch( fn_004d3551( (long)"A6_PPD", (long)"PPDRadio" ) )
	{
	case 1:
	{
		tBaseWeapon *weapon = 0;
		while( ( weapon = vfunction9( (int)weapon ) ) != 0 )
		{
			weapon->vfunction63();
		}
		static tObject_0040ce21 marker( "A6 multi PPD offline" );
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
		static tObject_0040ce21 marker( "A6 multi PPD online" );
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
		static tObject_0040ce21 marker( "A6 multi PPD overload" );
		break;
	}
	case 4:
	{
		tBaseWeapon *weapon = 0;
		while( ( weapon = vfunction9( (int)weapon ) ) != 0 )
		{
			weapon->vfunction62();
			vfunction2( 2 );
			weapon->vfunction65( 2 );
		}
		static tObject_0040ce21 marker( "A6 multi PPD proximity" );
		break;
	}
	}
}
