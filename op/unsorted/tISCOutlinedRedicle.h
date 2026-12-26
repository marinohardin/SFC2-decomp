//	tISCOutlinedRedicle.h: tISCOutlinedRedicle, the outlined ISC reticle.
// Evidence:  class (RTTI: base tTargetRedicle, vftable 0x007a0b10 with one slot; original file unknown)

#ifndef tISCOutlinedRedicle_h
#define tISCOutlinedRedicle_h 1

#include "unsorted/tTargetRedicle.h"

// No constructor or destructor is declared: the initializer of the global at 0x009176f0 expands the
// base's constructor and stores this vftable, and registers no destructor. The function uses no
// member past the base's.
class tISCOutlinedRedicle : public tTargetRedicle
{
public:
	virtual void fn_00498ebf( tEntity *entity, tView3D *view, int value );	// 0x0049aeba
};

#endif	// tISCOutlinedRedicle_h
