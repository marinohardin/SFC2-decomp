//	tFx_Drone.h: tFx_Drone, a drone's effect.
// Evidence:  class (RTTI: base tFx_Base, vftable 0x007aa050; original file unknown)

#ifndef tFx_Drone_h
#define tFx_Drone_h 1

#include "unsorted/tFx_Base.h"
#include "Source/entity/entity_physical.h"

// The constructor is 0x004ef0bd and the destructor 0x004ef17c (deleting: 0x004ef160). The vftable
// overrides slots 1, 11 and 12 (0x004efa4a, 0x005040b7, 0x004f0760), adds slot 15 (0x004efec1)
// and shares slots 8 and 10 with tFx_Disruptor (0x005040b3, 0x004ef15b), so the flag at +0x3c is
// tFx_Disruptor's. Slot 11 (shared with tFx_Probe) stores its points at +0x20 and +0x2c and its
// value at +0x38.
class tFx_Drone : public tFx_Base
{
public:
	tFx_Drone(int a);	// HYPOTHESIS: the argument type (a kind the constructor switches on)
	virtual ~tFx_Drone();
	virtual void vfunction2(void *a);
	virtual bool vfunction9();
	virtual void vfunction11();
	virtual void vfunction12(const tPoint3 &p, const tPoint3 &p2, float a);
	virtual void vfunction13();
	virtual void vfunction16(void *a);	// 0x004efec1 receives a view and returns with ret 4

	tPoint3	field_20;
	tPoint3	field_2c;
	float	field_38;
	bool	field_3c;	// HYPOTHESIS: the type (slot 8 returns it as the base slot's bool)
	bool	field_3d;
	char	pad_3e[2];
	float	field_40;
	long	field_44;	// HYPOTHESIS: the type (the constructor stores 0 to 4 by its argument)
	tPoint3	field_48[64];	// 0x004f0760 writes 64 points, with the index masked to 63
	long	field_348;	// HYPOTHESIS: the type (the constructor stores -1)
	float	field_34c;	// HYPOTHESIS: the type (copies the float global at 0x0092f61c)
	// HYPOTHESIS: the model the constructor loads by name (missile/missile.mod), of the kind
	// fn_0042f39a returns; the destructor disposes of it through slot 1 as tPhysicalEntity's does.
	tObject_00413a8d_arg	*field_350;
};

// HYPOTHESIS: RTTI's estimate (852 bytes); no allocation of the class has been read yet.
typedef char tFx_Drone_size_is_0x354[sizeof(tFx_Drone) == 0x354 ? 1 : -1];

#endif	// tFx_Drone_h
