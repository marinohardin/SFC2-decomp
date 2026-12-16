//	tFx_MineBlast.h: tFx_MineBlast, the effect a mine blast entity keeps.
// Evidence:  class (RTTI: base tFx_Base, vftable 0x007aa758; original file unknown)

#ifndef tFx_MineBlast_h
#define tFx_MineBlast_h 1

#include "unsorted/tFx_Base.h"

// HYPOTHESIS: the class and its size (0x40) come from the constructor's one use: the member at
// +0x20 is constructed by 0x004fe159 and has no destructor.
class fn_004fe159
{
public:
	fn_004fe159();

	char	pad_00[0x40];
};

// 0x004fe1f1, called by the constructor with no object (HYPOTHESIS: loads the textures).
void fn_004fe1f1();

// The constructor is 0x004fe28d. The vftable overrides slots 1, 11 and 12 (0x004fe513,
// 0x004fe2f1, 0x004fe32b) and adds slot 15 (0x004fe33e); slot 0 is the deleting destructor the
// effects without a destructor of their own share (0x004ed97d). Slot 11 stores its first point
// at +0x68 and its value at +0x74, the last member: 0x78 bytes, RTTI's estimate (120). Slot 12
// sets the base's field_10 from the time since the float at +0x64.
class tFx_MineBlast : public tFx_Base
{
public:
	tFx_MineBlast(float aScale);
	virtual void vfunction2(void *a);
	// HYPOTHESIS: tEntity_MineBlast passes the entity's position twice and its scale.
	virtual void vfunction12(const tPoint3 &aFrom, const tPoint3 &aTo, float aScale);
	virtual void vfunction13();
	virtual void vfunction16();	// HYPOTHESIS: the signature

	fn_004fe159	field_20;
	float	field_60;	// HYPOTHESIS: the type (copies the constructor's argument)
	float	field_64;	// HYPOTHESIS: a start time (slot 12 subtracts it from the global at 0x0092f61c)
	tPoint3	field_68;
	float	field_74;
};

typedef char tFx_MineBlast_size_is_0x78[sizeof(tFx_MineBlast) == 0x78 ? 1 : -1];

#endif	// tFx_MineBlast_h
