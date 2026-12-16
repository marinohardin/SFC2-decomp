//	tPPDPanel.cpp: tPPDPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tBaseWeapon.h"

#include "unsorted/tPPDPanel.h"


// FUNCTION: STARFLEETOP 0x0049152a
void tPPDPanel::vfunction7()
{
	switch ( field_04->vfunction104() )
	{
	case 0:
		fn_004d3340( "A6_Photon_Gauge_2" );
	case 1:
		fn_004d3340( "A6_Photon_Gauge_3" );
	case 2:
		fn_004d3340( "A6_Photon_Gauge_4" );
	}
}
