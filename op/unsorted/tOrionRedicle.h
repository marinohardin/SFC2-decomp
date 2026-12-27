//	tOrionRedicle.h: tOrionRedicle, the Orion reticle.
// Evidence:  class (RTTI: base tTargetRedicle, vftable 0x007a0ca4 with one slot; original file unknown)

#ifndef tOrionRedicle_h
#define tOrionRedicle_h 1

#include "unsorted/tTargetRedicle.h"

// No constructor or destructor is declared: the initializer of the global at 0x00917be8 expands the
// base's constructor and stores this vftable, and registers no destructor. The function uses no
// member past the base's.
class tOrionRedicle : public tTargetRedicle
{
public:
	virtual void fn_00498ebf( tEntity *entity, tView3D *view, int value );	// 0x0049ea5f
};

#endif	// tOrionRedicle_h
