//	tFx_IonStorm.h: tFx_IonStorm, the effect an ion storm entity keeps.
// Evidence:  class (RTTI: base tFx_Base; original file unknown)

#ifndef tFx_IonStorm_h
#define tFx_IonStorm_h 1

#include "unsorted/tFx_Base.h"

// The vftable 0x007aa65c extends tFx_Base's: slot 12 is 0x004f3c55, slot 14 0x004fc7ff (this
// class's). Size 0x98 (RTTI's estimate). Member names are offsets; the padding stands for
// whatever lies between tFx_Base's members and +0x94.
class tFx_IonStorm : public tFx_Base
{
public:
	virtual float vfunction14();

	unsigned char m_pad20[0x94 - 0x20];
	float m_94;
};

typedef char tFx_IonStorm_size_is_0x98[sizeof(tFx_IonStorm) == 0x98 ? 1 : -1];

#endif	// tFx_IonStorm_h
