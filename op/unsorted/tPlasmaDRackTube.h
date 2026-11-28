//	tPlasmaDRackTube.h: tPlasmaDRackTube, the plasma-D rack, a plasma launcher.
// Evidence:  class (RTTI; original file unknown). It derives from tPlasmaLauncher and is the
//            same size (0x4b0); 0x004ea379 is its member.

#ifndef tPlasmaDRackTube_h
#define tPlasmaDRackTube_h 1

#include "unsorted/tPlasmaLauncher.h"

// HYPOTHESIS: tPlasmaDRackTube (RTTI) is the plasma-D rack, a plasma launcher; this unit's
// function sits among its vtable entries and reads the launcher's members at +0x478 and +0x488.
class tPlasmaDRackTube : public tPlasmaLauncher
{
public:
	void fn_004ea379(int param_1, int param_2);
};

#endif	// tPlasmaDRackTube_h
