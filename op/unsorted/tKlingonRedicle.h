//	tKlingonRedicle.h: tKlingonRedicle, the Klingon reticle.
// Evidence:  class (RTTI: base tTargetRedicle, vftable 0x007a0b84; original file unknown)

#ifndef tKlingonRedicle_h
#define tKlingonRedicle_h 1

#include "unsorted/tTargetRedicle.h"

// HYPOTHESIS: the pulse of fn_0049674e_object (unsorted/fn_00496000.cpp) with its level at
// +0x14; the class is not identified and the members between are not recovered.
class fn_0049b67d_object
{
public:
	fn_0049b67d_object();
	void fn_0049b67d();

	unsigned char m00;
	float m04;
	float m08;
	// HYPOTHESIS: two values the reticle's constructor sets (0x0049b5c9).
	float m0c;
	float m10;
	float m14;
};

// The class name and its base come from RTTI (vtable 0x007a0b84).
class tKlingonRedicle : public tTargetRedicle
{
public:
	tKlingonRedicle();
	virtual void fn_00498ebf( tEntity *entity, tView3D *view, int value );

	fn_0049b67d_object field_18[3];
};

#endif	// tKlingonRedicle_h
