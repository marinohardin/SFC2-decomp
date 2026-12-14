//	tFx_IonStorm.h: tFx_IonStorm, the effect an ion storm entity keeps.
// Evidence:  class (RTTI; original file unknown)

#ifndef tFx_IonStorm_h
#define tFx_IonStorm_h 1

#include "Tiger/tvectormath.h"

// HYPOTHESIS: the base, tFx_Base, has no declaration yet, so the slots are declared here in
// vftable order (slot N is vfunctionN, the destructor slot 1) up to the last one any unit calls
// or defines. Slot 12 (offset 0x2c) takes two points by reference and a float; the names and
// meanings are not known. Member names are offsets; the padding stands for whatever lies
// before +0x94.
class tFx_IonStorm
{
public:
	virtual ~tFx_IonStorm();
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
	virtual void vfunction12(const tPoint3 &aPos, const tPoint3 &aPos2, float aValue);
	virtual void vfunction13();
	virtual float vfunction14();

	unsigned char m_pad04[0x90];
	float m_94;
};

#endif	// tFx_IonStorm_h
