//	tMultiPPDPanel.cpp: tMultiPPDPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tMultiplePanel.h"
#include "unsorted/tBaseWeapon.h"

// vtable 0x007a034c: slots 4 0x00493f1a, 6, 7 0x00493e01 and 8 0x00493eb8 overridden.
class tMultiPPDPanel : public tMultiplePanel
{
public:
	virtual void vfunction5( int *p );					// slot 4
	virtual void vfunction7();							// slot 6
};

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
