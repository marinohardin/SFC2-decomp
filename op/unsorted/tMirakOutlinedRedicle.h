//	tMirakOutlinedRedicle.h: tMirakOutlinedRedicle, the outlined Mirak reticle.
// Evidence:  class (RTTI, vftable 0x007a0c74; original file unknown)

#ifndef tMirakOutlinedRedicle_h
#define tMirakOutlinedRedicle_h 1

#include "unsorted/tTargetRedicle.h"

// No constructor or destructor is declared, as for tOrionOutlinedRedicle. The function uses no
// member past the base's.
class tMirakOutlinedRedicle : public tTargetRedicle
{
public:
	virtual void fn_00498ebf( tEntity *entity, tView3D *view, int value );	// 0x0049e18d
};

#endif	// tMirakOutlinedRedicle_h
