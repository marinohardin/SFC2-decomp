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
	// 0x004e9aff: as tPlasmaLauncher's.
	tPlasmaDRackTube(int param_1, fn_004e1e99_arg* param_2);
	virtual unsigned mStreamOutSystemSpecificData(tSFCStream &s, unsigned aFlags, unsigned mode);
	virtual float vfunction79();
	virtual void vfunction100();
	virtual void vfunction102();
	virtual void vfunction105(int param_1);
	virtual float vfunction114(unsigned char param_1, int param_2, int param_3);
	virtual float vfunction118(unsigned char param_1);
	virtual bool vfunction134();
	virtual int vfunction136(char param_1);
	virtual void vfunction148();
	void fn_004ea379(int param_1, int param_2);
};

typedef char tPlasmaDRackTube_size_is_0x4b0[ sizeof( tPlasmaDRackTube ) == 0x4b0 ? 1 : -1 ];

#endif	// tPlasmaDRackTube_h
