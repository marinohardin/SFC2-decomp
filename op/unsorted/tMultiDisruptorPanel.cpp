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
