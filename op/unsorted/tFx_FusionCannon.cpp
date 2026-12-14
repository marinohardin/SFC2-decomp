// Unit:      unsorted/tFx_FusionCannon.cpp

#include "unsorted/tFx_Base.h"

// RTTI: base tFx_Base, vftable 0x007aa33c. Size 0x44 (RTTI's estimate). Member names are offsets.
// HYPOTHESIS: the third argument of slot 12 is the float the base declares; this override stores
// it whole.
class tFx_FusionCannon : public tFx_Base
{
public:
	virtual void vfunction12(const tPoint3 &aPoint, const tPoint3 &anotherPoint, float a);

	char	field_20[0x24 - 0x20];
	tPoint3	field_24;
	tPoint3	field_30;
	float	field_3c;
	char	field_40[0x44 - 0x40];
};

typedef char tFx_FusionCannon_size_is_0x44[sizeof(tFx_FusionCannon) == 0x44 ? 1 : -1];
// The class was a stand-in with its own slots; empty lines keep the line numbers.







// FUNCTION: STARFLEETOP 0x004f46dc
void tFx_FusionCannon::vfunction12(const tPoint3 &aPoint, const tPoint3 &anotherPoint, float a)
{
	vfunction5();
	field_24 = aPoint;
	field_30 = anotherPoint;
	field_3c = a;
}
