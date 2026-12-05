//	tMultiDisruptorPanel.cpp: tMultiDisruptorPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tBaseWeapon.h"

// HYPOTHESIS: only the slot called directly here is declared; the class's bases and members
// are not established.  It belongs in a header of its own.
class tMultiplePanel
{
public:
	// HYPOTHESIS: returns a weapon system; the caller tests the result's slot at offset 0x30.
	virtual tBaseWeapon* fn_00493855( int param_1 );
};

class tMultiDisruptorPanel : public tMultiplePanel
{
public:
	// HYPOTHESIS: overrides the slot of tMultiplePanel::fn_00493855.
	virtual tBaseWeapon* fn_00493abe( int param_1 );
	virtual void fn_00493af5();
};

// FUNCTION: STARFLEETOP 0x00493abe
tBaseWeapon* tMultiDisruptorPanel::fn_00493abe( int param_1 )
{
	tBaseWeapon* weapon = 0;

	while ( !weapon )
	{
		weapon = tMultiplePanel::fn_00493855( param_1 );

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
void tMultiDisruptorPanel::fn_00493af5()
{
	fn_004d3340( "A6_Disruptor_Gauge_2" );
	fn_004d3340( "A6_Disruptor_Gauge_3" );
	fn_004d3340( "A6_Disruptor_Gauge_4" );
}
