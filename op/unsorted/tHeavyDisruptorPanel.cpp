//	tHeavyDisruptorPanel.cpp: tHeavyDisruptorPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tBaseWeapon.h"

// HYPOTHESIS: only what 0x00490de1 needs is declared; the base classes (tArea6Panel among them)
// are not established here.
class tHeavyDisruptorPanel
{
public:
	virtual void fn_00490de1();

	// HYPOTHESIS: the weapon at +4; the type rests on the slot at offset 0x19c returning an int.
	tBaseWeapon* m_pWeapon;
};

// FUNCTION: STARFLEETOP 0x00490de1
void tHeavyDisruptorPanel::fn_00490de1()
{
	switch ( m_pWeapon->vfunction104() )
	{
	case 0:
		fn_004d3340( "A6_DisruptorH_Gauge_2" );
	case 1:
		fn_004d3340( "A6_DisruptorH_Gauge_3" );
	case 2:
		fn_004d3340( "A6_DisruptorH_Gauge_4" );
	}
}
