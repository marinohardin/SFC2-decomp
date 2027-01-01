#include "unsorted/tWeaponMgr__tWeaponCreator.h"
#include "unsorted/tPhotonTube.h"

// Slot 134 of tPhotonTube's vftable and of tDisruptorTube's; the address lies among tPhotonTube's
// functions.
// FUNCTION: STARFLEETOP 0x004e7027
bool tPhotonTube::vfunction134()
{
	return field_3c >= field_38 && vfunction106() > 0 && vfunction64();
}

// FUNCTION: STARFLEETOP 0x004e7078
// FUNCTION: STARFLEETOP 0x004e706c
// FUNCTION: STARFLEETOP 0x004e7062
tStandard_Photon_Creator g_Standard_Photon_Creator;
