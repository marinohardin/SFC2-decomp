//	tHeavyPhotonPanel.cpp: tHeavyPhotonPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tBaseWeapon.h"

// HYPOTHESIS: only what 0x00490bca needs is declared; the base classes (tArea6Panel among them)
// are not established here.
class tHeavyPhotonPanel
{
public:
	virtual void fn_00490bca();

	// HYPOTHESIS: the weapon at +4; the type rests on the slot at offset 0x19c returning an int.
	tBaseWeapon* m_pWeapon;
};

// FUNCTION: STARFLEETOP 0x00490bca
void tHeavyPhotonPanel::fn_00490bca()
{
	switch ( m_pWeapon->vfunction104() )
	{
	case 0:
		fn_004d3340( "A6_PhotonH_Gauge_2" );
	case 1:
		fn_004d3340( "A6_PhotonH_Gauge_3" );
	case 2:
		fn_004d3340( "A6_PhotonH_Gauge_4" );
	}
}
