//	tFx_Disruptor.h: tFx_Disruptor, a 0x40-byte effect.
// Evidence:  class name and base tFx_Base from the exe's RTTI (.?AVtFx_Disruptor@@), vftable 0x007a9930; original file unknown

#ifndef tFx_Disruptor_h
#define tFx_Disruptor_h 1

#include "unsorted/tFx_Base.h"

// The factory 0x004ee92f allocates 0x40 bytes and calls the constructor 0x004ee046, which takes
// no argument: it builds the tFx_Base base, stores vftable 0x007a9930 and sets base members.
// Only the members the claimed functions need are declared.
class tFx_Disruptor : public tFx_Base
{
public:
	tFx_Disruptor();
	virtual bool vfunction9();

	char		pad_20[0x1c];
	bool		field_3c;	// HYPOTHESIS: the type (slot 9 returns it as the base slot's bool)
};

typedef char tFx_Disruptor_size_is_0x40[sizeof(tFx_Disruptor) == 0x40 ? 1 : -1];

#endif
