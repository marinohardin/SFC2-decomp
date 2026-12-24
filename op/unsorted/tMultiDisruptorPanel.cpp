//	tMultiDisruptorPanel.cpp: tMultiDisruptorPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tBaseWeapon.h"
#include "unsorted/tMultiplePanel.h"

// vtable 0x007a04b4: tMultiplePanel's slots 4, 6, 7 and 8 overridden.
class tMultiDisruptorPanel : public tMultiplePanel
{
public:
	virtual void vfunction5( int *p );					// 0x00493b19
	virtual void vfunction7();							// 0x00493af5
	virtual void vfunction8();							// 0x00493a24
	virtual tBaseWeapon* vfunction9( int param_1 );	// 0x00493abe
};

// HYPOTHESIS: points at "A6_DISRUPTOR", the panel's name.
extern const char *g_0084d168;

// FUNCTION: STARFLEETOP 0x00493a24
void tMultiDisruptorPanel::vfunction8()
{
	int mode = 0;
	field_08 = g_0084d168;
	tBaseWeapon *pWeapon = vfunction9( 0 );
	if ( pWeapon != 0 )
	{
		if ( pWeapon->vfunction64() )
			mode = pWeapon->vfunction66() == 1 ? 3 : 2;
		else
			mode = 1;
	}
	while ( ( pWeapon = vfunction9( (int)pWeapon ) ) != 0 && mode > 0 )
	{
		int other;
		if ( pWeapon->vfunction64() )
			other = pWeapon->vfunction66() == 1 ? 3 : 2;
		else
			other = 1;
		if ( mode != other )
			mode = 0;
	}
	fn_004d3564( "A6_DISRUPTOR", "DisruptRadio", mode );
}

// FUNCTION: STARFLEETOP 0x00493abe
tBaseWeapon* tMultiDisruptorPanel::vfunction9( int param_1 )
{
	tBaseWeapon* weapon = 0;

	while ( !weapon )
	{
		weapon = tMultiplePanel::vfunction9( param_1 );

		if ( !weapon )
		{
			return 0;
		}

		// HYPOTHESIS: the type ids 3 to 6 are the disruptors.
		int type = weapon->vfunction13();

		if ( type < 3 || type > 6 )
		{
			weapon = 0;
		}
	}

	return weapon;
}

// FUNCTION: STARFLEETOP 0x00493af5
void tMultiDisruptorPanel::vfunction7()
{
	fn_004d3340( "A6_Disruptor_Gauge_2" );
	fn_004d3340( "A6_Disruptor_Gauge_3" );
	fn_004d3340( "A6_Disruptor_Gauge_4" );
}
