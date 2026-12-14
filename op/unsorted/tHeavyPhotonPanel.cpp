//	tHeavyPhotonPanel.cpp: tHeavyPhotonPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tBaseWeapon.h"

#include "unsorted/tArea6Panel.h"

// vtable 0x007a0644: tArea6Panel's slots 4 and 6 overridden (slot 4 0x00490c03).
class tHeavyPhotonPanel : public tArea6Panel
{
public:
	virtual void vfunction7();							// slot 6
};



// FUNCTION: STARFLEETOP 0x00490bca
void tHeavyPhotonPanel::vfunction7()
{
	switch ( field_04->vfunction104() )
	{
	case 0:
		fn_004d3340( "A6_PhotonH_Gauge_2" );
	case 1:
		fn_004d3340( "A6_PhotonH_Gauge_3" );
	case 2:
		fn_004d3340( "A6_PhotonH_Gauge_4" );
	}
}
