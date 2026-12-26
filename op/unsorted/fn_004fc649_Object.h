//	fn_004fc649_Object.h: a moving point of the ion storm effect.
// Evidence:  callers (tFx_IonStorm's constructor sets up three; the class has no recovered name)

#ifndef fn_004fc649_Object_h
#define fn_004fc649_Object_h 1

#include "Tiger/tvectormath.h"

float *__fastcall fn_004fc595(float *p);

// HYPOTHESIS: the object fn_004fc595 sets up; neither its name nor its members' names are known.
struct fn_004fc649_Object
{
	tPoint3 pos;
	tPoint3 vel;
	float lastTime;
	float nextTime;

	// MATCH-ONLY: 0x004fc595 is this constructor; it is claimed as a free function, so the call
	// in tFx_IonStorm's constructor (0x004fc73c) reaches it through this inline one.
	inline fn_004fc649_Object()
	{
		fn_004fc595((float *)this);
	}

	void fn_004fc649();
};

#endif	// fn_004fc649_Object_h
