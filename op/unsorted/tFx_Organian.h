//	tFx_Organian.h: tFx_Organian, the effect an Organian astral entity keeps.
// Evidence:  class (RTTI; original file unknown)

#ifndef tFx_Organian_h
#define tFx_Organian_h 1

// HYPOTHESIS: the base, tFx_Base, has no declaration yet, so the slots are declared here in
// vftable order (slot N is vfunctionN, the destructor slot 1) up to the last one any unit calls
// or defines. Slot 10 (offset 0x24) is the one tEntity_Astral_Organian calls; slots 11 to 13
// only keep the order.
class tFx_Organian
{
public:
	virtual ~tFx_Organian();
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
	virtual float vfunction14();
};

#endif	// tFx_Organian_h
