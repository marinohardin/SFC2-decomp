//	tFx_ADDBlast.h: tFx_ADDBlast, the effect an ADD blast entity keeps.
// Evidence:  class (RTTI; original file unknown)

#ifndef tFx_ADDBlast_h
#define tFx_ADDBlast_h 1

#include "Tiger/tvectormath.h"

// HYPOTHESIS: the base, tFx_Base, has no declaration yet, so the slots are declared here in
// vftable order (slot N is vfunctionN, the destructor slot 1) up to the last one any unit calls
// or defines. Slot 10 is the release call tEntity_ADDBlast's destructor makes; slots 11 and 12
// only keep the order. Only the members vfunction13 reads are placed.
class tFx_ADDBlast
{
public:
	virtual ~tFx_ADDBlast();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5();
	virtual void vfunction6();
	virtual void vfunction7();
	virtual void vfunction8();
	virtual void vfunction9();
	virtual void vfunction10();
	virtual void vfunction11();
	virtual void vfunction12();
	virtual void vfunction13();

	char	pad04[0x10 - 0x04];
	float	m10;
	char	pad14[0x28 - 0x14];
	tPoint3	m28;
	char	pad34[0x58 - 0x34];
	tPoint3	m58;
};

#endif	// tFx_ADDBlast_h
