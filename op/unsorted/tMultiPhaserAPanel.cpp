//	tMultiPhaserAPanel.cpp: tMultiPhaserAPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tMultiplePanel.h"
#include "unsorted/tBaseWeapon.h"
#include "unsorted/tObject_0040ce21.h"

// HYPOTHESIS: points at "A6_PHASERA", the panel's name.
extern const char *g_0084d1a0;

// HYPOTHESIS: slots as in tMultiPhaserBPanel: 4 0x00494ec8, 6, 7 0x00494df3 and 8 0x00494e8c
// overridden.
class tMultiPhaserAPanel : public tMultiplePanel
{
public:
	virtual void vfunction5( int *p );					// slot 4
	virtual void vfunction7();							// slot 6
	virtual void vfunction8();							// slot 7
	virtual tBaseWeapon *vfunction9( int n );			// slot 8
};

// FUNCTION: STARFLEETOP 0x00494df3
void tMultiPhaserAPanel::vfunction8()
{
	int mode = 0;
	field_08 = g_0084d1a0;
	tBaseWeapon *pWeapon = vfunction9( 0 );
	if ( pWeapon != 0 )
		mode = pWeapon->vfunction64() ? 2 : 1;
	while ( ( pWeapon = vfunction9( (int)pWeapon ) ) != 0 && mode > 0 )
	{
		int other =pWeapon->vfunction64() ? 2 : 1;
		if ( mode != other )
			mode = 0;
	}
	fn_004d3564( "A6_PHASERA", "PhaserARadio", mode );
	static tObject_0040ce21 marker( "A6 multi phaserA" );
}

// FUNCTION: STARFLEETOP 0x00494e8c
tBaseWeapon *tMultiPhaserAPanel::vfunction9( int n )
{
	tBaseWeapon *pWeapon = 0;
	int tries = 0;
	while ( pWeapon == 0 )
	{
		pWeapon = tMultiplePanel::vfunction9( n );
		if ( pWeapon == 0 )
			return 0;
		if ( pWeapon->vfunction13() != 0x19 )
			pWeapon = 0;
		if ( ++tries > 100 )
			break;
	}
	return pWeapon;
}

long fn_004d3551( long arg1, long arg2 );

// FUNCTION: STARFLEETOP 0x00494ec8
void tMultiPhaserAPanel::vfunction5( int *p )
{
	if( *p != 0x100ad )
		return;
	switch( fn_004d3551( (long)"A6_PHASERA", (long)"PhaserARadio" ) - 1 )
	{
	case 0:
	{
		tBaseWeapon *weapon = 0;
		while( ( weapon = vfunction9( (int)weapon ) ) != 0 )
		{
			weapon->vfunction63();
		}
		static tObject_0040ce21 marker( "A6 multi phaserA offline" );
		break;
	}
	case 1:
	{
		tBaseWeapon *weapon = 0;
		while( ( weapon = vfunction9( (int)weapon ) ) != 0 )
		{
			weapon->vfunction62();
			vfunction2( 1 );
		}
		static tObject_0040ce21 marker( "A6 multi phaserA online" );
		break;
	}
	}
}

// FUNCTION: STARFLEETOP 0x00494f96
void tMultiPhaserAPanel::vfunction7()
{
	fn_004d3340( "A6_PhaserA_Gauge_2" );
	fn_004d3340( "A6_PhaserA_Gauge_3" );
	fn_004d3340( "A6_PhaserA_Gauge_4" );
}
