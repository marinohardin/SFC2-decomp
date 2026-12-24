//	tTargetRedicle.h: tTargetRedicle, the base of the empires' targeting reticles.
// Evidence:  class (RTTI name; original file unknown)

#ifndef tTargetRedicle_h
#define tTargetRedicle_h 1

#include "Tiger/tvectormath.h"

class tEntity;
class tView3D;

// HYPOTHESIS: the members are read from 0x00498b1f and 0x00498ebf only. The vftables of tGornRedicle and
// tGornOutlinedRedicle have three slots and share the second (0x004985c1); tTargetRedicle's
// has one.
class tTargetRedicle
{
public:
	// Inlined into the empires' constructors (0x0049b5c9).
	tTargetRedicle() : field_04(128.0f), field_08(-1) {}

	// Slot 0: the entity marked, the view and a value kept at 0x0091a234.
	virtual void fn_00498ebf(tEntity *entity, tView3D *view, int value);

	// 0x004bcaa7, called on the reticle; it scales the three colour values.
	float fn_004bcaa7();

	float	field_04;	// the largest radius on the screen
	int	field_08;	// the ID of the entity last marked
	tPoint3	field_0c;	// the entity's position on the screen
};

#endif	// tTargetRedicle_h
