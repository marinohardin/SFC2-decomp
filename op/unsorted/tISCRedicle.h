//	tISCRedicle.h: tISCRedicle, the ISC reticle.
// Evidence:  class (RTTI: base tTargetRedicle, vftable 0x007a0b08 with one slot; original file unknown)

#ifndef tISCRedicle_h
#define tISCRedicle_h 1

#include "unsorted/tTargetRedicle.h"

// No constructor or destructor is declared: the initializer of the global at 0x00917710 expands the
// base's constructor and stores this vftable, and registers no destructor. The function uses no
// member past the base's.
class tISCRedicle : public tTargetRedicle
{
public:
	virtual void fn_00498ebf( tEntity *entity, tView3D *view, int value );	// 0x0049a8c2
};

#endif	// tISCRedicle_h
