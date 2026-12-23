//	tPhotonPanel.cpp: tPhotonPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tBaseWeapon.h"

#include "unsorted/tArea6Panel.h"
#include "unsorted/tPlayerShadow.h"

// HYPOTHESIS: points at "A6_PHOTON", the panel's name.
extern const char *g_0084d164;
// HYPOTHESIS: the player object (tActualPlayer, through its base's slot 11).
extern tPlayerShadow *g_00917cdc;

class tPhotonPanel : public tArea6Panel
{
public:
	tPhotonPanel( tBaseWeapon *weapon );
	virtual void vfunction5( int *p );					// slot 4
	virtual void vfunction7();							// slot 6
};

// FUNCTION: STARFLEETOP 0x0049149d
tPhotonPanel::tPhotonPanel( tBaseWeapon *weapon )
{
	field_08 = g_0084d164;
	g_00917cdc->vfunction12( weapon );
	field_04 = weapon;
	if( weapon->vfunction64() )
	{
		char m = weapon->vfunction66();
		if( m == 1 )
			fn_004d3564( "A6_PHOTON", "PhotonRadio", 3 );
		else if( m == 3 )
			fn_004d3564( "A6_PHOTON", "PhotonRadio", 4 );
		else
			fn_004d3564( "A6_PHOTON", "PhotonRadio", 2 );
	}
	else
		fn_004d3564( "A6_PHOTON", "PhotonRadio", 1 );
}
