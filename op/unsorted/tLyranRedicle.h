//	tLyranRedicle.h: tLyranRedicle, the Lyran reticle.
// Evidence:  class (RTTI: base tLyranBaseRedicle, vftable 0x007a0bc4 with one slot; original file unknown)

#ifndef tLyranRedicle_h
#define tLyranRedicle_h 1

#include "unsorted/tLyranBaseRedicle.h"

// No constructor or destructor is declared: the initializer of the global at 0x00917928 expands the
// base's constructor and stores this vftable, and registers no destructor. The function uses no
// member past the base's.
class tLyranRedicle : public tLyranBaseRedicle
{
public:
	virtual void fn_00498ebf( tEntity *entity, tView3D *view, int value );	// 0x0049cb08
};

#endif	// tLyranRedicle_h
