//	tFx_Disruptor.h: tFx_Disruptor, a 0x40-byte effect.
// Evidence:  class name and base tFx_Base from the exe's RTTI (.?AVtFx_Disruptor@@), vftable 0x007a9930; original file unknown

#ifndef tFx_Disruptor_h
#define tFx_Disruptor_h 1

#include "unsorted/tFx_Base.h"

class tView3D;

// The factory 0x004ee92f allocates 0x40 bytes and calls the constructor 0x004ee046, which takes
// no argument: it builds the tFx_Base base, stores vftable 0x007a9930 and sets base members.
// The vftable overrides slots 1 (the destructor: 0x004ee0c6 stores the vftable and calls
// tFx_Base's, 0x004ee0aa is the deleting one), 2 (0x004ee864), 9 (0x005040b3), 11 (0x004ef15b),
// 12 (0x004f6ea7) and 13 (0x005d80e0, an empty body; not declared yet).
// Slot 12 calls slot 5, copies its first point to +0x20, its second to +0x2c and its value to
// +0x38, then the point at +0x20 to tFx_Base's +0x14. Slot 11 clears the byte at +0x3c and
// slot 9 returns it.
class tFx_Disruptor : public tFx_Base
{
public:
	tFx_Disruptor();
	virtual ~tFx_Disruptor();
	virtual void vfunction2(void *a);
	virtual bool vfunction9();
	virtual void vfunction11();
	virtual void vfunction12(const tPoint3 &p, const tPoint3 &p2, float a);
	// HYPOTHESIS: the types (0x004ee864 passes the matrix at 0x0092f5b8, the view and the points
	// at +0x20 and +0x2c by value)
	void fn_004ee0d1(const tMatrix &m, tView3D *view, tPoint3 p, tPoint3 p2);

	tPoint3		field_20;
	tPoint3		field_2c;
	float		field_38;	// HYPOTHESIS: the type (slot 12 stores its float argument)
	bool		field_3c;	// HYPOTHESIS: the type (slot 9 returns it as the base slot's bool)
};

typedef char tFx_Disruptor_size_is_0x40[sizeof(tFx_Disruptor) == 0x40 ? 1 : -1];

#endif
