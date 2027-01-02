//	tMultiESGPanel.cpp: tMultiESGPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tMultiplePanel.h"
#include "unsorted/tBaseWeapon.h"
#include "unsorted/tESG2.h"
#include "unsorted/tObject_0040ce21.h"

long fn_004d3551( long arg1, long arg2 );

// HYPOTHESIS: points at "A6_ESG", the panel's name.
extern const char *g_0084d170;

#include "unsorted/tMultiESGPanel.h"









// The mode the weapons share is worked out and then not used, as in the original.
// FUNCTION: STARFLEETOP 0x00493c58
void tMultiESGPanel::vfunction8()
{
	int mode = 0;
	field_08 = g_0084d170;
	tESG2 *esg = (tESG2 *)vfunction9( 0 );
	if( esg )
		mode = (char)esg->vfunction64() ? esg->vfunction151() + 1 : 1;
	while( (esg = (tESG2 *)vfunction9( (int)esg )) != 0 && mode > 0 )
	{
		int other = (char)esg->vfunction64() ? esg->vfunction151() + 1 : 1;
		if( mode != other )
			mode = 0;
	}
}

// The next ESG weapon from the index on.
// FUNCTION: STARFLEETOP 0x00493ccf
tBaseWeapon *tMultiESGPanel::vfunction9( int n )
{
	tBaseWeapon *weapon = 0;
	while( !weapon )
	{
		weapon = tMultiplePanel::vfunction9( n );
		if( !weapon )
			return 0;
		if( weapon->vfunction13() != 0x15 )
			weapon = 0;
	}
	return weapon;
}

// FUNCTION: STARFLEETOP 0x00493d01
void tMultiESGPanel::vfunction7()
{
	fn_004d3340( "esggauge1" );
	fn_004d3340( "esggauge2" );
}

// FUNCTION: STARFLEETOP 0x00493d19
void tMultiESGPanel::vfunction5( int *p )
{
	if( *p != 0x1009f )
		return;
	int mode = fn_004d3551( (long)"A6_ESG", (long)"ESGRadius" ) - 1;
	tESG2 *esg = 0;
	if( mode == 4 )
	{
		static tObject_0040ce21 marker( "Blast" );
		while( (esg = (tESG2 *)vfunction9( (int)esg )) != 0 )
			esg->vfunction63();
	}
	else
	{
		while( (esg = (tESG2 *)vfunction9( (int)esg )) != 0 )
		{
			vfunction2( 2 );
			// HYPOTHESIS: the slot answers a byte; the shared headers type it int.
			if( (char)esg->vfunction64() != true )
				esg->vfunction62();
			esg->vfunction153( mode );
		}
	}
	static tObject_0040ce21 marker( "A6 Multi ESG Radius Radio" );
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00493dff _$E4

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00493e00 _$E3
