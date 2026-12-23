//	tFusionPanel.cpp: tFusionPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tBaseWeapon.h"

#include "unsorted/tArea6Panel.h"
#include "unsorted/tPlayerShadow.h"

// HYPOTHESIS: the panel's name, a pointer to "A6_FUSION" (as tPPDPanel's g_0084d174).
extern const char *g_0084d178;
// HYPOTHESIS: the player object (tActualPlayer, through its base's slot 6).
extern tPlayerShadow *g_00917cdc;

// vtable 0x007a05a4: tArea6Panel's slots 4 and 6 overridden (slot 4 0x004903b3).
class tFusionPanel : public tArea6Panel
{
public:
	tFusionPanel( tBaseWeapon *weapon );				// 0x004902ed
	virtual void vfunction7();							// slot 6
};

// FUNCTION: STARFLEETOP 0x004902ed
tFusionPanel::tFusionPanel( tBaseWeapon *weapon )
{
	field_08 = g_0084d178;
	g_00917cdc->vfunction7( weapon );
	field_04 = weapon;
	if( weapon->vfunction64() )
	{
		char m = weapon->vfunction66();
		if( m == 1 )
			fn_004d3564( "A6_FUSION", "FusionRadio", 3 );
		else if( m == 7 )
			fn_004d3564( "A6_FUSION", "FusionRadio", 4 );
		else
			fn_004d3564( "A6_FUSION", "FusionRadio", 2 );
	}
	else
		fn_004d3564( "A6_FUSION", "FusionRadio", 1 );
}



// FUNCTION: STARFLEETOP 0x0049037a
void tFusionPanel::vfunction7()
{
	switch ( field_04->vfunction104() )
	{
	case 0:
		fn_004d3340( "fusiongauge2" );
	case 1:
		fn_004d3340( "fusiongauge3" );
	case 2:
		fn_004d3340( "fusiongauge4" );
	}
}
