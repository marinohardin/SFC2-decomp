//	tKlingonOutlinedRedicle.h: tKlingonOutlinedRedicle, the outlined Klingon reticle.
// Evidence:  class (RTTI: base tTargetRedicle, vftable 0x007a0b94 with one slot; original file unknown)

#ifndef tKlingonOutlinedRedicle_h
#define tKlingonOutlinedRedicle_h 1

#include "unsorted/tTargetRedicle.h"

// No constructor or destructor is declared: the initializer of the global at 0x009177c8 expands the
// base's constructor and stores this vftable, and registers no destructor. The function uses no
// member past the base's.
class tKlingonOutlinedRedicle : public tTargetRedicle
{
public:
	virtual void fn_00498ebf( tEntity *entity, tView3D *view, int value );	// 0x0049bf84
};

#endif	// tKlingonOutlinedRedicle_h
