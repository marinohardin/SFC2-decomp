//	tMissilePanel.cpp: tMissilePanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tDroneRack.h"

// HYPOTHESIS: only what 0x0049086e needs is declared; the base classes (tArea6Panel among them)
// are not established here.
class tMissilePanel
{
public:
	virtual void fn_0049086e();

	// HYPOTHESIS: the weapon at +4, as in the other panels; a drone rack, whose long at +0x474
	// is the one read.
	tDroneRack* m_pWeapon;
};

// FUNCTION: STARFLEETOP 0x0049086e
void tMissilePanel::fn_0049086e()
{
	switch ( m_pWeapon->field_474 )
	{
	case 1:
		fn_004d3340( "A6_Missilegauge2" );
	case 2:
		fn_004d3340( "A6_Missilegauge3" );
	case 3:
		fn_004d3340( "A6_Missilegauge4" );
	}
}
