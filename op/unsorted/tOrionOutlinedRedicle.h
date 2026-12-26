//	tOrionOutlinedRedicle.h: tOrionOutlinedRedicle, the outlined Orion reticle.
// Evidence:  class (RTTI: base tTargetRedicle, vftable 0x007a0cac with one slot; original file unknown)

#ifndef tOrionOutlinedRedicle_h
#define tOrionOutlinedRedicle_h 1

#include "unsorted/tTargetRedicle.h"

// No constructor or destructor is declared: the initializer of the global at 0x00917bc8 expands the
// base's constructor and stores this vftable, and registers no destructor. The function uses no
// member past the base's.
class tOrionOutlinedRedicle : public tTargetRedicle
{
public:
	virtual void fn_00498ebf( tEntity *entity, tView3D *view, int value );	// 0x0049efcc
};

#endif	// tOrionOutlinedRedicle_h
