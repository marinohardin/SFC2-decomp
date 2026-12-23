//	tHeavyPhotonPanel.cpp: tHeavyPhotonPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tBaseWeapon.h"

#include "unsorted/tArea6Panel.h"
#include "unsorted/tPlayerShadow.h"
// HYPOTHESIS: the panel's name, a pointer to "A6_PHOTONH" (as tFusionPanel's g_0084d178).
extern const char *g_0084d1ac;
// HYPOTHESIS: the player object (tActualPlayer, through its base's slot 22).
extern tPlayerShadow *g_00917cdc;
// vtable 0x007a0644: tArea6Panel's slots 4 and 6 overridden (slot 4 0x00490c03).
class tHeavyPhotonPanel : public tArea6Panel
{
public:
	tHeavyPhotonPanel( tBaseWeapon *weapon );			// 0x00490b3d
	virtual void vfunction7();							// slot 6
};
// FUNCTION: STARFLEETOP 0x00490b3d
tHeavyPhotonPanel::tHeavyPhotonPanel( tBaseWeapon *weapon )
{
	field_08 = g_0084d1ac;
	g_00917cdc->vfunction23( weapon );
	field_04 = weapon;
	if( weapon->vfunction64() )
	{
		char m = weapon->vfunction66();
		if( m == 1 )
			fn_004d3564( "A6_PHOTONH", "PhotonHRadio", 3 );
		else if( m == 3 )
			fn_004d3564( "A6_PHOTONH", "PhotonHRadio", 4 );
		else
			fn_004d3564( "A6_PHOTONH", "PhotonHRadio", 2 );
	}
	else
		fn_004d3564( "A6_PHOTONH", "PhotonHRadio", 1 );
}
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
