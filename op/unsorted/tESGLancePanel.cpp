//	tESGLancePanel.cpp: tESGLancePanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tBaseWeapon.h"

#include "unsorted/tArea6Panel.h"
#include "unsorted/tPlayerShadow.h"
#include "unsorted/tObject_0040ce21.h"

// The panel's name.
extern const char *g_0084d1b0;
// HYPOTHESIS: the player object (tActualPlayer, through its base's slot 19).
extern tPlayerShadow *g_00917cdc;

// vtable 0x007a06e4: tArea6Panel's slots 4 and 6 overridden (slot 4 0x004913c2).
class tESGLancePanel : public tArea6Panel
{
public:
	tESGLancePanel( tBaseWeapon *weapon );				// 0x00491324
	virtual void vfunction7();							// slot 6
};
// FUNCTION: STARFLEETOP 0x00491324
tESGLancePanel::tESGLancePanel( tBaseWeapon *weapon )
{
	field_08 = g_0084d1b0;
	g_00917cdc->vfunction20( weapon );
	if( weapon->vfunction64() )
		fn_004d3564( "A6_ESGLANCE", "ESGLanceRadio", 2 );
	else
		fn_004d3564( "A6_ESGLANCE", "ESGLanceRadio", 1 );
	field_04 = weapon;
	static tObject_0040ce21 marker( "A6 ESGLance" );
}


// FUNCTION: STARFLEETOP 0x00491464
void tESGLancePanel::vfunction7()
{
	switch ( field_04->vfunction104() )
	{
	case 0:
		fn_004d3340( "ESGLancegauge2" );
	case 1:
		fn_004d3340( "ESGLancegauge3" );
	case 2:
		fn_004d3340( "ESGLancegauge4" );
	}
}
