// Unit:      unsorted/tFx_Explosion.cpp

#include "unsorted/tFx_Base.h"

// RTTI: base tFx_Base, vftable 0x007aa218. Size 0x30 (RTTI's estimate). Member names are offsets.
// HYPOTHESIS: the third argument of slot 12 is the float the base declares; this override stores
// it whole.
class tFx_Explosion : public tFx_Base
{
public:
	virtual void vfunction12(const tPoint3 &aPoint, const tPoint3 &anotherPoint, float a);

	tPoint3	field_20;
	float	field_2c;
};

typedef char tFx_Explosion_size_is_0x30[sizeof(tFx_Explosion) == 0x30 ? 1 : -1];
// The class was a stand-in with its own slots; empty lines keep the line numbers.










// FUNCTION: STARFLEETOP 0x004f2a10
void tFx_Explosion::vfunction12(const tPoint3 &aPoint, const tPoint3 &anotherPoint, float a)
{
	vfunction5();
	field_20 = aPoint;
	field_2c = a;
	field_14 = field_20;
}
