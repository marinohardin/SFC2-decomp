//	tDisruptorPanel.cpp: tDisruptorPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tBaseWeapon.h"

#include "unsorted/tArea6Panel.h"
#include "unsorted/tPlayerShadow.h"

// HYPOTHESIS: the panel's name, a pointer to "A6_DISRUPTOR" (as tFusionPanel's g_0084d178).
extern const char *g_0084d168;
// HYPOTHESIS: the player object (tActualPlayer, through its base's slot 4).
extern tPlayerShadow *g_00917cdc;

// vtable 0x007a0504: tArea6Panel's slots 4 and 6 overridden (slot 4 0x0048fc4b).
class tDisruptorPanel : public tArea6Panel
{
public:
	tDisruptorPanel( tBaseWeapon *weapon );				// 0x0048fb8d
	virtual void vfunction7();							// slot 6
};

// FUNCTION: STARFLEETOP 0x0048fb8d
tDisruptorPanel::tDisruptorPanel( tBaseWeapon *weapon )
{
	field_08 = g_0084d168;
	g_00917cdc->vfunction5( weapon );
	field_04 = weapon;
	int mode = weapon->vfunction64() ? ( weapon->vfunction66() == 1 ) + 1 : 0;
	fn_004d3564( "A6_DISRUPTOR", "DisruptRadio", mode + 1 );
}

// FUNCTION: STARFLEETOP 0x0048fc12
void tDisruptorPanel::vfunction7()
{
	switch ( field_04->vfunction104() )
	{
	case 0:
		fn_004d3340( "A6_Disruptor_Gauge_2" );
	case 1:
		fn_004d3340( "A6_Disruptor_Gauge_3" );
	case 2:
		fn_004d3340( "A6_Disruptor_Gauge_4" );
	}
}
