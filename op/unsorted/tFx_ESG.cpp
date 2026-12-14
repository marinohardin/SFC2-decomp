#include "unsorted/tFx_Base.h"

// RTTI: base tFx_Base, vftable 0x007aa128 (slot 2 0x004f0f3d and slot 12 0x004f09d3 are this
// class's). Size 0x38 (RTTI's estimate). Member names are offsets; only the members this unit's
// function uses are declared. HYPOTHESIS: the third argument of slot 12 is the float the base
// declares; this override stores it whole.
class tFx_ESG : public tFx_Base
{
public:
	virtual void vfunction12(const tPoint3 &p, const tPoint3 &p2, float a);

	char	field_20[0x24 - 0x20];
	tPoint3	field_24;
	float	field_30;
	char	field_34[0x38 - 0x34];
};

typedef char tFx_ESG_size_is_0x38[sizeof(tFx_ESG) == 0x38 ? 1 : -1];
// The class was a stand-in with its own slots; empty lines keep the line numbers.









// FUNCTION: STARFLEETOP 0x004f09d3
void tFx_ESG::vfunction12(const tPoint3 &p, const tPoint3 &p2, float a)
{
	vfunction5();
	field_24 = p;
	field_14 = field_24;
	field_30 = a;
}
